///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN0C.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.4.24 zhj 修改F167不判购电次数有效性、剩余金额与累计购电金额必须同时抄到才有效的BUG
//  2014.4.24 zhj 修改F177 F178 抄读组合有功
//	2014.5.04 zhj 增加安徽对于部分1类数据进行选择性透抄的处理，包括F27/F161/F162/F165/F166
//				  同步修改了ReadRealData函数，增加一个形参，引用此函数的其它Fn进行了同步修改
//				  修改了F168电能表结算信息中的格式错误
//	2014.7.21 zhj 修改F165中开尾盖数据上传的是开盖数据的错误（应为开端钮盒数据）
//	2014.8.14 zhj 修改GetMPHourFreeze函数，请求小时数据时以F104设置的冻结密度为准
//	2014.10.15 zhj 按13规范定义的参数Fn类型更新byParamMap数组，保证0C-F3查询状态正确
//	2015.01.20 zhj 为1类数据点抄增加连续执行次数判断，避免一次透传太多数据导致长时间执行不完
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN0C.h"
#include "GB2008.h"
#include "GB2008Funs.h"
#include "grpPara.h"
//
#define MAX_TRANS_NUM		5 //一次处理点抄数据项的最大个数

#if(MUSER == MAR_HU_BEI)
typedef struct DATA_0CFRM_STRT
{
	GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn;
	GB28_DATA_SHELL_BASE *pShBaseDwn;
	GB28_FULL_FRAME_AFN_BASE *pAfnBaseUp;
	GB28_DATA_SHELL_BASE *pShBaseUp;
	DATA_TYPE_AFN0C_UNION_UP *pDTUup;
//	DATA_TYPE_AFN0C_UNION_DWN *pDTUdwn;
	Fn_TYPE Fn; 
__packed	WORD pn;
	BYTE byCurFrm;		//当前帧数
	BYTE byMaxFrm;		//最大帧数
	BYTE byCurPointNum;	//当前帧曲线点数
	BYTE byLstPointNum;	//最后一帧曲线点数
}PACK DATA_0CFRM_STRT;
static void Make0CFirstFrm( DATA_0CFRM_STRT *pcfs );
static BOOL Make0CNextFrm( DATA_0CFRM_STRT *pcfs );
#endif
static void GetMPHourFreeze( WORD byMPNo, Fn_TYPE fn, DATA_TYPE_AFN0C_UNION_UP *pDtuUp );
static BYTE MPHaveFrz( WORD byMPNo, Fn_TYPE fn );
static void GetEventFlag( BYTE *pBuf );
extern void start(void);
extern BOOL ReadRealData(WORD wMPNo,WORD wFn,BYTE byItem,HPARA hPara,DWORD *pdwFlag);
extern BOOL IsZbMP(WORD wMPNo);
extern BOOL MeterIsOK(WORD wMPNo);

extern void MakeF27F35Up1( DWORD dwFlag, GB28_DATA_V_STAT *pVStat, DWORD *pdwValue );
extern void MakeF27F35Up2( DWORD dwFlag, GB28_DATA_V_STAT *pVStat, TMM *pMM );
extern void MakeF27F35Up3( DWORD dwFlag, GB28_DATA_V_STAT *pVStat, DWORD *pdwValue );
extern void ReadEventCount(DWORD *dwErcFlag,BYTE *pData);
extern BYTE readTmRecordTimes(WORD wNo);
extern BOOL readTmRecord(WORD wNo,BYTE byReDSCount,DWORD *pData);
extern DWORD DWSub33(DWORD dwData);
extern WORD WSub33(WORD wData);

extern TRouterInfo*  pRouterInfo;
//.extern BYTE gbySingnal;
extern TASK_1_LAST g_tl1Buf[];
signed int Singal[] = {-1130,-1110,-1090,-1070,-1050,-1030,-1010,-990,-970,-950,-930,-910,-890,-870,-850,-830,-810,-790,-770,-750,-730,-710,-690,-670,-650,-630,-610,-590,-570,-550,-530,-510};
void MoveNextAfn0Cdwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft )
{
}

void MoveNextAfn0Cup( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft )
{
	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pCursor = (void*)( (DWORD)pShBaseUp->_pCursor + GetAfn0CupSize( pShBaseUp, ft, 0 ,0) );
}

static FN_LEN s_FnLen[]=
{
	{FT_F1, sizeof(GB28_DATA_AFN0C_F1_UP)}, 
	{FT_F2, sizeof(GB28_DATA_AFN0C_F2_UP)},
	{FT_F3, sizeof(GB28_DATA_AFN0C_F3_UP)}, 
	{FT_F4, sizeof(GB28_DATA_AFN0C_F4_UP)}, 
	{FT_F5, INVALID_LEN}, 
	{FT_F6, INVALID_LEN}, 	
	{FT_F7, sizeof(GB28_DATA_AFN0C_F7_UP)}, 
	{FT_F8, sizeof(GB28_DATA_AFN0C_F8_UP)}, 
	{FT_F9, sizeof(GB28_DATA_AFN0C_F9_UP)}, 

	{FT_F10, sizeof(GB28_DATA_AFN0C_F10_UP)}, 

	{FT_F11, INVALID_LEN},
#if(MUSER == MAR_JIANG_SU)//zs修改2012.7.15
	{FT_F12, sizeof(GB28_DATA_AFN0C_F12_UP)},
#endif
	{FT_F13, INVALID_LEN},
	{FT_F14, sizeof(GB28_DATA_AFN0C_F14_UP)},
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
	{FT_F15, INVALID_LEN},
	{FT_F16, INVALID_LEN},
#endif	
	{FT_F17, sizeof(GB28_DATA_AFN0C_F17_UP)}, 
	{FT_F18, sizeof(GB28_DATA_AFN0C_F18_UP)}, 
	{FT_F19, sizeof(GB28_DATA_AFN0C_F19_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)},
	{FT_F20, sizeof(GB28_DATA_AFN0C_F20_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)}, 
	{FT_F21, sizeof(GB28_DATA_AFN0C_F21_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)},
	{FT_F22, sizeof(GB28_DATA_AFN0C_F22_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)}, 
	{FT_F23, sizeof(GB28_DATA_AFN0C_F23_UP)}, 
	{FT_F24, sizeof(GB28_DATA_AFN0C_F24_UP)}, 
	{FT_F25, sizeof(GB28_DATA_AFN0C_F25_UP)}, 
	{FT_F26, sizeof(GB28_DATA_AFN0C_F26_UP)},
	{FT_F27, sizeof(GB28_DATA_AFN0C_F27_UP)}, 	

	{FT_F28, sizeof(GB28_DATA_AFN0C_F28_UP)}, 	
	{FT_F29, sizeof(GB28_DATA_AFN0C_F29_UP)}, 	
	{FT_F30, sizeof(GB28_DATA_AFN0C_F30_UP)}, 	
	{FT_F31, sizeof(GB28_DATA_AFN0C_F31_UP)}, 	
	{FT_F32, sizeof(GB28_DATA_AFN0C_F32_UP)}, 	

	{FT_F33, sizeof(GB28_DATA_AFN0C_F33_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F34, sizeof(GB28_DATA_AFN0C_F34_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F35, sizeof(GB28_DATA_AFN0C_F35_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 
	{FT_F36, sizeof(GB28_DATA_AFN0C_F36_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 
	{FT_F37, sizeof(GB28_DATA_AFN0C_F37_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F38, sizeof(GB28_DATA_AFN0C_F38_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F39, sizeof(GB28_DATA_AFN0C_F39_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 
	{FT_F40, sizeof(GB28_DATA_AFN0C_F40_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 
	{FT_F41, sizeof(GB28_DATA_AFN0C_F41_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F42, sizeof(GB28_DATA_AFN0C_F42_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F43, sizeof(GB28_DATA_AFN0C_F43_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F44, sizeof(GB28_DATA_AFN0C_F44_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F45, sizeof(GB28_DATA_AFN0C_F45_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F46, sizeof(GB28_DATA_AFN0C_F46_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F47, sizeof(GB28_DATA_AFN0C_F47_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F48, sizeof(GB28_DATA_AFN0C_F48_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F49, sizeof(GB28_DATA_AFN0C_F49_UP)},
	{FT_F50, sizeof(GB28_DATA_AFN0C_F50_UP)},
	{FT_F57, sizeof(GB28_DATA_AFN0C_F57_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_07)*(XB_NUM-1)*3 + sizeof(GB28_DATA_TYPE_06)*(XB_NUM-1)*3}, 
	{FT_F58, sizeof(GB28_DATA_AFN0C_F58_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_05)*(XB_NUM)*3 + sizeof(GB28_DATA_TYPE_05)*(XB_NUM-1)*3}, 

#if(MAX_CAP_NUM)
	{FT_F65, sizeof(GB28_DATA_AFN0C_F65_UP)},
	{FT_F66, sizeof(GB28_DATA_AFN0C_F66_UP)},
	{FT_F67, sizeof(GB28_DATA_AFN0C_F67_UP)},
#endif//#if(MAX_CAP_NUM)
	
	{FT_F73, sizeof(GB28_DATA_AFN0C_F73_UP)}, 	

	{FT_F81, INVALID_LEN}, 	{FT_F82, INVALID_LEN}, 	{FT_F83, INVALID_LEN}, 	{FT_F84, INVALID_LEN}, 
	
	{FT_F89, INVALID_LEN}, 	{FT_F90, INVALID_LEN}, 	{FT_F91, INVALID_LEN}, 	{FT_F92, INVALID_LEN}, 
	{FT_F93, INVALID_LEN}, 	{FT_F94, INVALID_LEN}, 	{FT_F95, INVALID_LEN},	{FT_F96, INVALID_LEN},
	{FT_F97, INVALID_LEN}, 	{FT_F98, INVALID_LEN}, 	{FT_F99, INVALID_LEN}, 	{FT_F100, INVALID_LEN},
	{FT_F101, INVALID_LEN}, 	{FT_F102, INVALID_LEN}, 	{FT_F103, INVALID_LEN}, 	{FT_F104, INVALID_LEN}, 
	{FT_F105, INVALID_LEN}, 	{FT_F106, INVALID_LEN}, 	{FT_F107, INVALID_LEN}, 	{FT_F108, INVALID_LEN},
	{FT_F109, INVALID_LEN}, 	{FT_F110, INVALID_LEN},		{FT_F111, INVALID_LEN}, 	{FT_F112, INVALID_LEN},
	{FT_F113, INVALID_LEN}, 	{FT_F114, INVALID_LEN}, 	{FT_F115, INVALID_LEN}, 	{FT_F116, INVALID_LEN},
	{FT_F117, INVALID_LEN}, 	{FT_F118, INVALID_LEN}, 	{FT_F119, INVALID_LEN}, 	{FT_F120, INVALID_LEN},
	{FT_F121, INVALID_LEN},	
	{FT_F129, sizeof(GB28_DATA_AFN0C_F129_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F130, sizeof(GB28_DATA_AFN0C_F130_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 
	{FT_F131, sizeof(GB28_DATA_AFN0C_F131_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F132, sizeof(GB28_DATA_AFN0C_F132_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 

	{FT_F133, sizeof(GB28_DATA_AFN0C_F133_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F134, sizeof(GB28_DATA_AFN0C_F134_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 
	{FT_F135, sizeof(GB28_DATA_AFN0C_F135_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F136, sizeof(GB28_DATA_AFN0C_F136_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 
	{FT_F137, sizeof(GB28_DATA_AFN0C_F137_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F138, sizeof(GB28_DATA_AFN0C_F138_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 
	{FT_F139, sizeof(GB28_DATA_AFN0C_F139_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F140, sizeof(GB28_DATA_AFN0C_F140_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 
	{FT_F141, sizeof(GB28_DATA_AFN0C_F141_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F142, sizeof(GB28_DATA_AFN0C_F142_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 
	{FT_F143, sizeof(GB28_DATA_AFN0C_F143_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F144, sizeof(GB28_DATA_AFN0C_F144_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)}, 

	{FT_F145, sizeof(GB28_DATA_AFN0C_F145_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F146, sizeof(GB28_DATA_AFN0C_F146_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F147, sizeof(GB28_DATA_AFN0C_F147_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F148, sizeof(GB28_DATA_AFN0C_F148_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F149, sizeof(GB28_DATA_AFN0C_F149_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F150, sizeof(GB28_DATA_AFN0C_F150_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F151, sizeof(GB28_DATA_AFN0C_F151_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F152, sizeof(GB28_DATA_AFN0C_F152_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 

	{FT_F161, sizeof(GB28_DATA_AFN0C_F161_UP)}, 
	{FT_F162, sizeof(GB28_DATA_AFN0C_F162_UP)}, 
	{FT_F165, sizeof(GB28_DATA_AFN0C_F165_UP)}, 
	{FT_F166, sizeof(GB28_DATA_AFN0C_F166_UP)}, 
	{FT_F167, sizeof(GB28_DATA_AFN0C_F167_UP)}, 
	{FT_F168, sizeof(GB28_DATA_AFN0C_F168_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)*2},
	{FT_F169, INVALID_LEN},
	{FT_F170, sizeof(GB28_DATA_AFN0C_F170_UP)},
	{FT_F177, sizeof(GB28_DATA_AFN0C_F177_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F178, sizeof(GB28_DATA_AFN0C_F178_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},	
	{FT_F179, sizeof(GB28_DATA_AFN0C_F179_UP)},
	{FT_F180, sizeof(GB28_DATA_AFN0C_F180_UP)}, 

#if(GB2008_DEFINE_EX == BEI_JING_EX)
	{FT_F171, sizeof(GB28_DATA_AFN0C_F171_UP)},
	{FT_F172, INVALID_LEN},
	{FT_F176, INVALID_LEN},
//	{FT_F177, sizeof(GB28_DATA_AFN0C_F177_UP)},
	{FT_F208, sizeof(GB28_DATA_AFN0C_F208_UP)},
#endif
#if(MUSER == MAR_JIANG_SU)//zs修改2012.7.15
	{FT_F186, sizeof(GB28_DATA_AFN0C_F186_UP)},
#endif
	{FT_F199, INVALID_LEN}, //扩展读无线组网信息
#if(FUNC_POWERDWNCHK)//zdzh
	{FT_F245, INVALID_LEN},
	{FT_F246, sizeof(GB28_DATA_AFN0C_F246_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_15)*20},
	{FT_F247, sizeof(GB28_DATA_AFN0C_F247_UP)},
#endif
#if(MUSER==MAR_ZHE_JIANG)
	{FT_F249, sizeof(GB28_DATA_AFN0C_F249_UP)},
	{FT_F250, INVALID_LEN},
#endif
#if(MUSER == MAR_HU_BEI)
	{FT_F801, INVALID_LEN},
#endif
};

DWORD GetAfn0CupSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax ,WORD wNum)
{
	DWORD dwInd;
	DATA_TYPE_AFN0C_UNION_UP UnionUp;
	CHECKPTR( pShBaseUp, 0 );
	for ( dwInd=0; dwInd<ArraySize(s_FnLen); ++dwInd )
	{
		if( ft==s_FnLen[dwInd].Fn )
		{

			if (s_FnLen[dwInd].wLen != INVALID_LEN )
				return s_FnLen[dwInd].wLen;
			break;
		}
	}
	if ( dwInd == ArraySize(s_FnLen))
	{//
		Trace( "未定义结构 GetAfn0CupSize F%d", ft );
		return 0;
	}
	//需特殊处理的
	if (ft==FT_F5) 
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F5_UP) - sizeof(BYTE)
					+ 8*sizeof(GB28_DATA_AFN0C_F5_UP_ARRAY);
		}
		UnionUp.pAfn0CF5up = (GB28_DATA_AFN0C_F5_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F5_UP) - sizeof(BYTE)
					+ GetBit1Cnt( UnionUp.pAfn0CF5up->byGroupFlag )*sizeof(GB28_DATA_AFN0C_F5_UP_ARRAY);
	}
	if (ft==FT_F6)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F6_UP) - sizeof(BYTE)
						+ 8*sizeof(GB28_DATA_AFN0C_F6_UP_ARRAY);
		}
		UnionUp.pAfn0CF6up = (GB28_DATA_AFN0C_F6_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F6_UP) - sizeof(BYTE)
					+ GetBit1Cnt( UnionUp.pAfn0CF6up->byGroupFlag )*sizeof(GB28_DATA_AFN0C_F6_UP_ARRAY);
	}
	if (ft==FT_F11)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F11_UP) - sizeof(BYTE)
				+ 5*sizeof(GB28_DATA_AFN0C_F11_UP_ARRAY);
		}
		UnionUp.pAfn0CF11up = (GB28_DATA_AFN0C_F11_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F11_UP) - sizeof(BYTE)
			+  UnionUp.pAfn0CF11up->byNum *sizeof(GB28_DATA_AFN0C_F11_UP_ARRAY);
	}
	if(ft==FT_F13)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F13_UP) - sizeof(BYTE)
				+ 50*sizeof(GB28_DATA_AFN0C_F13_UP_ARRAY);
		}
		UnionUp.pAfn0CF13up = (GB28_DATA_AFN0C_F13_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F13_UP) - sizeof(BYTE)
			+  UnionUp.pAfn0CF13up->wNum *sizeof(GB28_DATA_AFN0C_F13_UP_ARRAY);
	}
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
	if (ft==FT_F15)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F15_UP) - sizeof(BYTE)
				+ 50*sizeof(GB28_DATA_AFN0C_F15_UP_ARRAY);
		}
		UnionUp.pAfn0CF15up = (GB28_DATA_AFN0C_F15_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F15_UP) - sizeof(BYTE)
			+  UnionUp.pAfn0CF15up->wMeterFailNum *sizeof(GB28_DATA_AFN0C_F15_UP_ARRAY);
	}
	if (ft==FT_F16)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F16_UP) - sizeof(BYTE)
				+ 50*sizeof(GB28_DATA_AFN0C_F16_UP_ARRAY);
		}
		UnionUp.pAfn0CF16up = (GB28_DATA_AFN0C_F16_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F16_UP) - sizeof(BYTE)
			+  UnionUp.pAfn0CF16up->wMeterAddNum *sizeof(GB28_DATA_AFN0C_F16_UP_ARRAY);
	}
#endif
	if (ft==FT_F81||ft==FT_F82)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F81_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_02);
		}
		UnionUp.pAfn0CF81up = (GB28_DATA_AFN0C_F81_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F81_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF81up->tdHour))*sizeof(GB28_DATA_TYPE_02);
	}
	if (ft==FT_F83||ft==FT_F84)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F83_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_03);
		}
		UnionUp.pAfn0CF83up = (GB28_DATA_AFN0C_F83_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F83_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF83up->tdHour))*sizeof(GB28_DATA_TYPE_03);
	}

	if (ft>=FT_F89&&ft<=FT_F96)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F89_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_09);
		}
		UnionUp.pAfn0CF89up = (GB28_DATA_AFN0C_F89_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F89_UP) - sizeof(BYTE)
			+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF89up->tdHour))*sizeof(GB28_DATA_TYPE_09);
	}	
	if (ft>=FT_F97&&ft<=FT_F99)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F97_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_07);
		}
		UnionUp.pAfn0CF97up = (GB28_DATA_AFN0C_F97_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F97_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF97up->tdHour))*sizeof(GB28_DATA_TYPE_07);
	}
	if (ft>=FT_F100&&ft<=FT_F103)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F100_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_25);
		}
		UnionUp.pAfn0CF100up = (GB28_DATA_AFN0C_F100_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F100_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF100up->tdHour))*sizeof(GB28_DATA_TYPE_25);
	}
	if (ft>=FT_F105&&ft<=FT_F108)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F105_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_13);
		}
		UnionUp.pAfn0CF105up = (GB28_DATA_AFN0C_F105_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F105_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF105up->tdHour))*sizeof(GB28_DATA_TYPE_13);
	}
	if (ft>=FT_F109&&ft<=FT_F112)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F109_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_11);
		}
		UnionUp.pAfn0CF109up = (GB28_DATA_AFN0C_F109_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F109_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF109up->tdHour))*sizeof(GB28_DATA_TYPE_11);
	}
	if (ft>=FT_F113&&ft<=FT_F116)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F113_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_05);
		}
		UnionUp.pAfn0CF113up = (GB28_DATA_AFN0C_F113_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F113_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF113up->tdHour))*sizeof(GB28_DATA_TYPE_05);
	}
	if (ft==FT_F121)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F121_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_02);
		}
		UnionUp.pAfn0CF121up = (GB28_DATA_AFN0C_F121_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F121_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF121up->tdHour))*sizeof(GB28_DATA_TYPE_02);
	}
	if (ft==FT_F169)
	{
		if ( byMax ) 
		{//取最大值
			return sizeof(GB28_DATA_AFN0C_F169_UP) - sizeof(BYTE)
					+ HOUR_FRZ_MAX_NUM*sizeof(GB28_DATA_TYPE_02);
		}
		UnionUp.pAfn0CF169up = (GB28_DATA_AFN0C_F169_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F169_UP) - sizeof(BYTE)
					+ GetFreezePointCnt(GetFreezeDen(&UnionUp.pAfn0CF121up->tdHour))*sizeof(GB28_DATA_TYPE_02);
	}
#if(GB2008_DEFINE_EX  == BEI_JING_EX)
    if(ft == FT_F172)
	{
		if(byMax)
			return sizeof(GB28_DATA_AFN0C_F172_UP) - sizeof(BYTE)
			        +MAX_F172_NUM*sizeof(GB28_DATA_AFN0C_F172_UP_ARRAY);
	    UnionUp.pAfn0CF172up = (GB28_DATA_AFN0C_F172_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F172_UP) - sizeof(BYTE)
			    + UnionUp.pAfn0CF172up->byNum*sizeof(GB28_DATA_AFN0C_F172_UP_ARRAY);
	}
    if(ft == FT_F176)
	{
		if(byMax)
			return sizeof(GB28_DATA_AFN0C_F176_UP) - sizeof(BYTE)
			        + 8*sizeof(GB28_DATA_AFN0C_F176_UP_ARRAY)+sizeof(BYTE);
	    UnionUp.pAfn0CF176up = (GB28_DATA_AFN0C_F176_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F176_UP) - sizeof(BYTE)
			    + UnionUp.pAfn0CF176up->byRoutNo*sizeof(GB28_DATA_AFN0C_F176_UP_ARRAY)+sizeof(BYTE);
	}
#endif
    if(ft == FT_F199) //扩展读无线组网信息
	{
		if(byMax)
			return sizeof(GB28_DATA_AFN0C_F199_UP) - sizeof(BYTE)
			        +100*sizeof(GB28_DATA_AFN0C_F199_UP_ARRAY);
	    UnionUp.pAfn0CF199up = (GB28_DATA_AFN0C_F199_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F199_UP) - sizeof(BYTE)
			    + UnionUp.pAfn0CF199up->byNum*sizeof(GB28_DATA_AFN0C_F199_UP_ARRAY);
	}
#if(FUNC_POWERDWNCHK)//zdzh
	if(ft==FT_F245)
	{
		UnionUp.pAfn0CF245up = (GB28_DATA_AFN0C_F245_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F245_UP)-sizeof(BYTE)+UnionUp.pAfn0CF245up->byERCTypeCnt*sizeof(GB28_DATA_AFN0C_F245_UP_ARRAY);
	}
#endif
#if(MUSER==MAR_ZHE_JIANG)
	if (ft==FT_F250)
	{//
		if ( byMax )
		{
			return sizeof(GB28_DATA_AFN0C_F250_UP)-sizeof(BYTE)+31*sizeof(GB28_DATA_AFN0C_F250_UP_ARRAY);
		}
		return sizeof(GB28_DATA_AFN0C_F250_UP)-sizeof(BYTE)
			+ sizeof(GB28_DATA_AFN0C_F250_UP_ARRAY)*( ((GB28_DATA_AFN0C_F250_UP*)Data(pShBaseUp))->dtDSCnt );;
	}
#endif
#if(MUSER == MAR_HU_BEI)
	if (ft==FT_F801)
	{
		if ( byMax ) 
		{//取最大值
 			if ( wNum ) 
 			{
 				return sizeof(GB28_DATA_AFN0C_F801_UP) - sizeof(BYTE)
						+wNum*(sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)+sizeof(BYTE)+sizeof(GB28_DATA_TYPE_12)+sizeof(WORD));
			}
			return sizeof(GB28_DATA_AFN0C_F801_UP) - sizeof(BYTE)
					+ GetAllMeterSum()*(sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)+sizeof(BYTE)+sizeof(GB28_DATA_TYPE_12)+sizeof(WORD));
		}
		UnionUp.pAfn0CF801up = (GB28_DATA_AFN0C_F801_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0C_F801_UP) - sizeof(BYTE)
					+ UnionUp.pAfn0CF801up->byNum*(sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)+sizeof(BYTE)+sizeof(GB28_DATA_TYPE_12)+sizeof(WORD));
	}
#endif
	Trace("不应该到此游荡GetAfn0CFnSize F%d", ft);
	return 0;
}
static BYTE byParamMap[31] = 
{
	0xFF,	//F1 终端通信参数设置 p0
			//F2 终端中继转发设置 p0
			//F3 主站IP 地址和端口 p0
			//F4 主站电话号码和短信中心号码 p0
			//F5 终端密码设置 p0
			//F6 终端组地址设置 p0
			//F7 终端抄表日设置 p0
			//F8 终端事件记录配置设置 p0
	0xFF,	//F9 终端配置数量表 p0
			//F10 终端电能表/交流采样装置配置参数 p0
			//F11 终端脉冲配置参数 p0
			//F12 终端状态量输入参数 p0
			//F13 终端电压/电流模拟量配置参数 p0
			//F14 终端总加组配置参数 p0
			//F15 有功总电能量差动越限事件参数设置 p0
			//F16 虚拟专网用户名、密码
	0xFF,	//F17 终端保安定值 p0
			//F18 终端功控时段 p0
			//F19 终端时段功控定值浮动系数 p0
			//F20 终端月电能量控定值浮动系数 p0
			//F21 终端电能量费率时段和费率数 p0
			//F22 终端电能量费率 p0
			//F23 终端催费告警参数 p0
			//F24 终端抄表间隔设置 p0
	0x7F,	//F25 测量点基本参数 测量点号
			//F26 测量点限值参数 测量点号
			//F27 测量点数据冻结参数 测量点号
			//F28 测量点功率因数分段限值 测量点号
			//F29 终端当地电能表显示号
			//F30 终端台区集中抄表停抄/投抄设置
			//F31 载波从节点附属节点地址
			//F32 备用

	0x7F,	//F33 终端抄表运行参数设置
			//F34 集中器下行通信模块参数设置
			//F35 终端台区集中抄表重点户设置
			//F36 终端上行通信流量限值设置
			//F37 终端级联通信参数设置
			//F38 1类数据配置设置
			//F39 2类数据配置设置
			//F40 备用
	0xFF,	//F41 时段功控定值 总加组号
			//F42 厂休功控参数 总加组号
			//F43 功率控制的功率计算滑差时间 总加组号
			//F44 营业报停控参数 总加组号
			//F45 功控轮次设定 总加组号
			//F46 月电量控定值 总加组号
			//F47 购电量（费）控参数 总加组号
			//F48 电控轮次设定 总加组号
	0x01,	//F49 功控告警时间 控制轮次
			//F50~F56 备用
	0x3F,	//F57 终端声音告警允许∕禁止设置 p0
			//F58 终端自动保电参数 p0
			//F59 电能表异常判别阈值设定 p0
			//F60 谐波限值 p0
			//F61 直流模拟量接入参数 p0
			//F62 虚拟专网工作方式
			//F63~F64 备用
	0x0F,	//F65 定时发送1 类数据任务设置 任务号
			//F66 定时发送2 类数据任务设置 任务号
			//F67 定时发送1 类数据任务启动/停止设置 任务号
			//F68 定时发送2 类数据任务启动/停止设置 任务号
			//F69~F72 备用
	0x0F,	//F73 电容器参数 测量点号
			//F74 电容器投切运行参数 测量点号
			//F75 电容器保护参数 测量点号
			//F76 电容器投切控制方式 测量点号
			//F77~F80 备用
	0x07,	//F81 直流模拟量变比 直流模拟量点号
			//F82 直流模拟量限值 直流模拟量点号
			//F83 直流模拟量冻结参数 直流模拟量点号
			//F84~F88 备用
	0x07,	//F89
			//F90
			//F91
			//F92~96 备用
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00,
	0x00
};
//处理AFN0C请求
void DealAfn0C( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE byTaskNo )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	Fn_TYPE FnArray[8];
	//WORD pnArray[MAX_MP_NUM];
	DWORD FnCnt, pnCnt;
	DWORD FnI, pnI;
	WORD wInd, wInd2, wInd3, wCnt;
	signed char cInd;

	//上行报文组装
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN0C_UNION_UP dtuUp;

	DATA_TYPE_AFN0C_UNION_UP_ARRAY dutUpArry; 	
	
	DATA_TYPE_DT_UNION dtuDTUp;
	GB28_DATA_SHELL_BASE shBaseUp;
	TGB2008	*p = (TGB2008*)GethApp();
	DWORD dwTime;
	TTime time;
	FLAG_UNION uFlag; //标志参数
	FLAG_UNION uFlagRet; //返回标志参数
	FLAG_ARRAY_UNION uValue; //数据参数数组
	DATA_ARRAY_UNION dau;
	TRouterInfo *pRInfo = (TRouterInfo*)GetRouterInfo();
	TMP *pMp = NULL;
	TMP *pMp2 = NULL;
#if(MUSER == MAR_HU_BEI)
	DATA_0CFRM_STRT cfs={0};
	BOOL bValid=FALSE;
	GB28_MET_CFG *pMet_Cfg=NULL;
#endif 
	DWORD dwERCFlag[2]={0};//zdzh
	memset(&uValue,0,sizeof(FLAG_ARRAY_UNION));
	p->byTransCnt = 0;
	CHECKPTR0( pRInfo );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0C ) )
	{
		return;
	}
	//组上行帧
	if ( byTaskNo ) 
	{//任务主动上报
		if ( WR_OK != SmockWriteAFNup( p->UpInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0C, NULLP ) )
		{//1、0E如果无需回答则不必处理，直接返回； 2、出现错误
			return;
		}
		p->UpInfo.byAfn = AT_AFN_0C;
		p->UpInfo.byRetryNum = 0;
		afnBaseUp.pFrame->Ctrl.byCtrl |= CC_PRM1_CLASS1; //功能码
		sys_GDWSysParaRead( BIT4, uValue.wArry );

		if( uValue.wArry[0]&BIT0 )//1类数据确认标志
			afnBaseUp.pFrame->dataHead.bySEQ |= CON; //需对方确认
		else
			afnBaseUp.pFrame->dataHead.bySEQ &= ~CON; //不需对方确认
		p->UpInfo.bySEQ = afnBaseUp.pFrame->dataHead.bySEQ;
	}
	else
	{
		if ( WR_OK != SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0C, pAfnBaseDwn ) )
		{//1、0c如果无需回答则不必处理，直接返回； 2、出现错误
			return;
		}
//			afnBaseUp.pFrame->dataHead.bySEQ |= CON; //需对方确认
	}
#if(MUSER == MAR_HU_BEI)
	cfs.pAfnBaseDwn = pAfnBaseDwn;
	cfs.pShBaseDwn = &shBaseDwn;
	cfs.pAfnBaseUp = &afnBaseUp;
	cfs.pShBaseUp = &shBaseUp;
//	cfs.pDTUdwn = &dtuDwn;
	cfs.pDTUup = &dtuUp;
#endif
	do
	{//循环多个数据单元标识
		pnCnt = GetCurpns( &shBaseDwn, p->pnArray );
		FnCnt = GetCurFnTypes( &shBaseDwn, FnArray );
		if ( pnCnt == 0 || FnCnt == 0 ) 
		{
			break;
		}
		if ( !MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL ) )
		{
			break;
		}	
		for ( pnI=0; pnI<pnCnt; ++pnI )
		{//多个pn
#if (MUSER==MAR_JIANG_SU)
{
			if (pnI==0 && (p->pnArray[pnI]>0)&&(!MeterIsOK(p->pnArray[pnI])) )
			{
				DWORD dwTmpSize=(DWORD)shBaseUp._pCursor - (DWORD)shBaseUp._pFullFrame->pFrame;
				memset(shBaseUp._pCursor,0xFE, GB28_BUF_SIZE-dwTmpSize );
			}
}
#endif
			for ( FnI=0; FnI<FnCnt; ++FnI )
			{//逐个解释Fn
				if ( Data(&shBaseDwn) == NULLP || Data(&shBaseUp) == NULLP )
				{//严重错误,无法继续
					Trace("AFN0C严重错误无法继续.Dwn[%x], Up[%x]", Data(&shBaseDwn), Data(&shBaseUp) );
					return;
				}
				if ( !Afn0CpnIsValid( FnArray[FnI], p->pnArray[pnI] ) )
				{
					if ( !MoveNext( &shBaseDwn, AT_AFN_0C, FnArray[FnI] ) )
					{
						goto ENDWHILE;
					}
					continue;
				}
				AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], p->pnArray[pnI], FnArray[FnI]==FT_F801?0:GetAfn0CupSize(&shBaseUp, FnArray[FnI], 1,0) );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_0C, FnArray[FnI] );
#if(MUSER == MAR_HU_BEI)
				cfs.Fn = FnArray[FnI];
				cfs.pn = p->pnArray[pnI];
#endif
				switch( FnArray[FnI] ) 
				{
				case FT_F1://终端版本信息 p0
					dtuUp.pAfn0CF1up = (GB28_DATA_AFN0C_F1_UP*)Data( &shBaseUp );
					memcpy( dtuUp.pAfn0CF1up->szDemo, "WSD", sizeof(dtuUp.pAfn0CF1up->szDemo) );
				#if(MT_MODULE == MT_DF6203_FK)
					memcpy( dtuUp.pAfn0CF1up->szDevNo, "DF6203", sizeof(dtuUp.pAfn0CF1up->szDevNo) );
				#elif(MT_MODULE == MT_DF6204)
					memcpy( dtuUp.pAfn0CF1up->szDevNo, "DF6204", sizeof(dtuUp.pAfn0CF1up->szDevNo) );				
				#endif
					DF_sprintf( dtuUp.pAfn0CF1up->szSSoftVer, "%d.%d%d", 
						MVER_SOFTWARE/100000, (MVER_SOFTWARE%100000)/1000, (MVER_SOFTWARE%1000)/10 );
					dwTime = 0; 
					dtuUp.pAfn0CF1up->dtSoftRelTime.byYear = Bin2Bcd((BYTE)(time.wYear%100));
					dtuUp.pAfn0CF1up->dtSoftRelTime.byMon = Bin2Bcd(time.Mon);
					dtuUp.pAfn0CF1up->dtSoftRelTime.byDay = Bin2Bcd(time.Day);
					DF_sprintf( dtuUp.pAfn0CF1up->szSCap, "%d%d%d", time.Hour, time.Min, time.Sec );
					break;
				case FT_F2://终端日历时钟 p0
					dtuUp.pAfn0CF2up = (GB28_DATA_AFN0C_F2_UP*)Data( &shBaseUp );
					if ( !GetTime( &time ) )
					{
						break;
					}
					GB28_DT01ToTime( &dtuUp.pAfn0CF2up->dtTime, &time, TD21 );
					break;
				case FT_F3://终端参数状态 p0
					dtuUp.pAfn0CF3up = (GB28_DATA_AFN0C_F3_UP*)Data( &shBaseUp );
					memcpy( dtuUp.pAfn0CF3up->byParamMap, byParamMap, 31 ); 
					break;
				case FT_F4://终端通信状态 p0
					dtuUp.pAfn0CF4up = (GB28_DATA_AFN0C_F4_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF4up->byComStat = sys_StatusIsOn(4) ? 1 : 2; //主动上报
					dtuUp.pAfn0CF4up->byComStat |= sys_StatusIsOn(2) ? 0x04 : 0x08; //主动通话
					break;
				case FT_F5://终端控制设置状态 p0
					dtuUp.pAfn0CF5up = (GB28_DATA_AFN0C_F5_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF5up->byStat = sys_StatusIsOn(0) ? 1 : 0;
					dtuUp.pAfn0CF5up->byStat |= sys_StatusIsOn(3) ? 0x02 : 0;
					dtuUp.pAfn0CF5up->byStat |= sys_StatusIsOn(1) ? 0x04 : 0;
					dtuUp.pAfn0CF5up->byGroupFlag = 0;
					/*
					dutUpArry.pAfn0CF5Arry = (GB28_DATA_AFN0C_F5_UP_ARRAY*)&dtuUp.pAfn0CF5up->_byArrayStartAddr;
					for ( wInd=1; wInd<=grp_NumRead(); ++wInd )
					{
						if ( grp_IsValid((BYTE)wInd) ) 
						{
							dtuUp.pAfn0CF5up->byGroupFlag |= 1<<(wInd-1);
							//uFlag.dwFlag = 0x3F; //bit0~5
							
							uFlagRet.dwFlag = 0x00;//grp_GetStatusInfo( (BYTE)wInd, 0x3F, uValue.dwArry );
							if ( uFlagRet.dwFlag != 0x3F ) 
							{
								dtuUp.pAfn0CF5up->byGroupFlag &= ~(1<<(wInd-1));
								break;
							}/*
							dutUpArry.pAfn0CF5Arry->byProjNo = (BYTE)uValue.dwArry[0];
							dutUpArry.pAfn0CF5Arry->byPerValdFlag = (BYTE)uValue.dwArry[1];
							dutUpArry.pAfn0CF5Arry->byGKStat = (BYTE)uValue.dwArry[2];
							dutUpArry.pAfn0CF5Arry->byDKStat = (BYTE)uValue.dwArry[3];
							dutUpArry.pAfn0CF5Arry->byGKLCStat = (BYTE)uValue.dwArry[4];
							dutUpArry.pAfn0CF5Arry->byDKLCStat = (BYTE)uValue.dwArry[5];
						
							++dutUpArry.pAfn0CF5Arry;
						}
					}
					*/
					break;
				case FT_F6://终端当前控制状态 p0
					dtuUp.pAfn0CF6up = (GB28_DATA_AFN0C_F6_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF6up->byRemotOutStat = 0;//(BYTE)sys_GetStatusInfo(0);
					dtuUp.pAfn0CF6up->byCFWarnStat = 0;//sys_StatusIsOn(1) ? 1 : 0;
					dtuUp.pAfn0CF6up->byGroupFlag = 0;
					GetTime( &time );
					/*
					dutUpArry.pAfn0CF6Arry = (GB28_DATA_AFN0C_F6_UP_ARRAY*)&dtuUp.pAfn0CF6up->_byArrayStartAddr;
					for ( wInd=1; wInd<=grp_NumRead(); ++wInd )
					{
						if ( grp_IsValid((BYTE)wInd) ) 
						{
							dtuUp.pAfn0CF6up->byGroupFlag |= 1<<(wInd-1);
							//功控定值
							if ( grp_GetPKFixVal( (BYTE)wInd, &time, &uValue.byArry[0], &uValue.nArry[5], &uValue.dwArry[6] ) )
							{
								GB28_DT02ToLong( &dutUpArry.pAfn0CF6Arry->dtGKConstant, &uValue.lArry[5], TD21, M_1 );//1W 
							}
							//浮动系数
							if ( grp_PKPDParaRead( (BYTE)wInd, BIT1, uValue.dwArry ) )
							{
								GB28_DT04ToDW( &dutUpArry.pAfn0CF6Arry->dtWDwnModulus, uValue.dwArry, TD21, M_1 );
							}
							//uFlag.dwFlag = 0x7C0; //bit6~10
							uFlagRet.dwFlag = grp_GetStatusInfo( (BYTE)wInd, 0x7C0, uValue.dwArry );
							if ( uFlagRet.dwFlag != 0x7C0 ) 
							{
								dtuUp.pAfn0CF6up->byGroupFlag &= ~(1<<(wInd-1));
								break;
							}
							dutUpArry.pAfn0CF6Arry->byGKOutStat = (BYTE)uValue.dwArry[0];
							dutUpArry.pAfn0CF6Arry->byMonDKOutStat = (BYTE)uValue.dwArry[1];
							dutUpArry.pAfn0CF6Arry->byBugDKOutStat = (BYTE)uValue.dwArry[2];
							dutUpArry.pAfn0CF6Arry->byGKOverWarnStat = (BYTE)uValue.dwArry[3];
							dutUpArry.pAfn0CF6Arry->byDKOverWarnStat = (BYTE)uValue.dwArry[4];
							++dutUpArry.pAfn0CF6Arry;
						}
					}*/
					break;
				case FT_F7://终端事件计数器当前值 p0
					dtuUp.pAfn0CF7up = (GB28_DATA_AFN0C_F7_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF7up->byEC1 = GetEventEC( 1 );
					dtuUp.pAfn0CF7up->byEC2 = GetEventEC( 0 );
					break;
				case FT_F8://终端事件标志状态 p0
					dtuUp.pAfn0CF8up = (GB28_DATA_AFN0C_F8_UP*)Data( &shBaseUp );
					GetEventFlag( dtuUp.pAfn0CF8up->szEventStat );
					break;
				case FT_F9://终端状态量及变位标志 p0
					dtuUp.pAfn0CF9up = (GB28_DATA_AFN0C_F9_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF9up->byST = 0xFF^(BYTE)sys_GetStatusInfo(3);
					dtuUp.pAfn0CF9up->byCD = (BYTE)sys_GetStatusInfo(4);
					break;

				case FT_F10:
					dtuUp.pAfn0CF10up = (GB28_DATA_AFN0C_F10_UP*)Data( &shBaseUp );
					sys_ReadRSta(8,0,uValue.dwArry);
					dtuUp.pAfn0CF10up->dwDayFlow	= uValue.dwArry[0];
					sys_ReadRSta(8,1,uValue.dwArry);
					dtuUp.pAfn0CF10up->dwMonFlow	= uValue.dwArry[0];
					break;

				case FT_F11:
					dtuUp.pAfn0CF11up = (GB28_DATA_AFN0C_F11_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF11up->byNum=2;
					dutUpArry.pAfn0CF11Arry = (GB28_DATA_AFN0C_F11_UP_ARRAY*)&dtuUp.pAfn0CF11up->_byArryStartAddr;
					dutUpArry.pAfn0CF11Arry->byPhyNo           = 31;
					//dutUpArry.pAfn0CF11Arry->byMeterStat       = pRInfo->byResult;
					dutUpArry.pAfn0CF11Arry->byMeterStat	= 0;
					if(pRInfo->byWork)
						dutUpArry.pAfn0CF11Arry->byMeterStat |= BIT0;
					if(pRInfo->byResult)
						dutUpArry.pAfn0CF11Arry->byMeterStat |= BIT1;
					dutUpArry.pAfn0CF11Arry->wMeterNum         = GetMPNum(MDW(MPT_SERIAL,PORT_ZB,1,0));
					dutUpArry.pAfn0CF11Arry->byMeterSucMainNum = (BYTE)pRInfo->dwVipOkNum;
					dutUpArry.pAfn0CF11Arry->wMeterSucNum      = (WORD)pRInfo->dwZBOkNum;
					Sec2Time(pRInfo->dwSTime,&time);
					GB28_DT01ToTime( &dutUpArry.pAfn0CF11Arry->dtCBStart, &time, TD21 );
					Sec2Time(pRInfo->dwETime,&time);
					GB28_DT01ToTime( &dutUpArry.pAfn0CF11Arry->dtCBEnd, &time, TD21 );
					++dutUpArry.pAfn0CF11Arry;
					dutUpArry.pAfn0CF11Arry->byPhyNo           = 2;
					dutUpArry.pAfn0CF11Arry->byMeterStat       = 0x3;
					dutUpArry.pAfn0CF11Arry->wMeterNum         = GetMPNum(MDW(MPT_SERIAL,1,1,0));
					dutUpArry.pAfn0CF11Arry->byMeterSucMainNum = (BYTE)GetMPNum(MDW(MPT_SERIAL,1,1,0));
					dutUpArry.pAfn0CF11Arry->wMeterSucNum      = GetMPNum(MDW(MPT_SERIAL,1,1,0));
					Sec2Time(pRInfo->dwSTime,&time);
					GB28_DT01ToTime( &dutUpArry.pAfn0CF11Arry->dtCBStart, &time, TD21 );
					Sec2Time(pRInfo->dwETime,&time);
					GB28_DT01ToTime( &dutUpArry.pAfn0CF11Arry->dtCBEnd, &time, TD21 );
					break;
				case FT_F13:
					dtuUp.pAfn0CF13up = (GB28_DATA_AFN0C_F13_UP*)Data( &shBaseUp );
					dutUpArry.pAfn0CF13Arry = (GB28_DATA_AFN0C_F13_UP_ARRAY*)&dtuUp.pAfn0CF13up->_byArryStartAddr;
					newMeterNum_Read(uValue.wArry);
					dtuUp.pAfn0CF13up->wTotalNum = uValue.wArry[0];
					wCnt=uValue.wArry[0];
					//Trace("共发现电表%d只",wCnt);
					dtuUp.pAfn0CF13up->wNum = 0;
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						if(0/*FoundMeterReadJS(wInd,&dutUpArry.pAfn0CF13Arry->byAddr[0],&dutUpArry.pAfn0CF13Arry->byCLLAddr[0],&dutUpArry.pAfn0CF13Arry->byStatus)*/)
						{
							++dutUpArry.pAfn0CF13Arry;
							dtuUp.pAfn0CF13up->wNum++;
						}
						if( (wInd%50 == 49) && ((wInd+1)<wCnt) )
						{
							MoveNext( &shBaseUp, AT_AFN_0A, FnArray[FnI] );
							AddEC( pAfnBaseDwn, &shBaseUp );
							AddTp( pAfnBaseDwn, &shBaseUp );
							Add(  &shBaseUp , ATE_TAIL, FT_NUL );
							//使用下一个缓冲区重新组帧
							_SmockWrite(  &afnBaseUp, &shBaseUp,  FO_MID);
							MoveFirst(  &shBaseUp  );
							AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], p->pnArray[pnI], GetAfn04FnSize(&shBaseUp, FnArray[FnI], 1,0 ) );
							MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
							Add( &shBaseUp, AT_AFN_0A, FnArray[FnI] );
							dtuUp.pAfn0CF13up = (GB28_DATA_AFN0C_F13_UP*)Data( &shBaseUp );
							dtuUp.pAfn0CF13up->wNum=0;	
							dutUpArry.pAfn0CF13Arry = (GB28_DATA_AFN0C_F13_UP_ARRAY*)&dtuUp.pAfn0CF13up->_byArryStartAddr;
						}
					}					
					break;
//				case FT_F13:
//					dtuUp.pAfn0CF13up = (GB28_DATA_AFN0C_F13_UP*)Data( &shBaseUp );
//					break;
				case FT_F14:
					{
						TSysCfgEx *pSysCfgEx=&gSysCfgEx;
						dtuUp.pAfn0CF14up = (GB28_DATA_AFN0C_F14_UP*)Data( &shBaseUp );
						dtuUp.pAfn0CF14up->wGroupNum = 0;
						memcpy(&dtuUp.pAfn0CF14up->byFileFlag[0],pSysCfgEx->byFileFlag,128);
					}
					break;
				case FT_F17://当前总加有功功率 总加组号
					dtuUp.pAfn0CF17up = (GB28_DATA_AFN0C_F17_UP*)Data( &shBaseUp );
					if ( BIT0 == ReadGRPYC( (BYTE)p->pnArray[pnI], 0, BIT0, uValue.nArry ) )
					{
						GB28_DT02ToLong( &dtuUp.pAfn0CF17up->dtGrpW, (long*)uValue.nArry, TD21, M_1 ); //1W
					}
					break;
				case FT_F18://当前总加无功功率 总加组号
					dtuUp.pAfn0CF18up = (GB28_DATA_AFN0C_F18_UP*)Data( &shBaseUp );
					if ( BIT1 == ReadGRPYC( (BYTE)p->pnArray[pnI], 0, BIT1, uValue.nArry ) )
					{
						GB28_DT02ToLong( &dtuUp.pAfn0CF18up->dtGrpVar, (long*)uValue.nArry, TD21, M_1 ); //1var
					}
					break;
				case FT_F19://当日总加有功电能量（总、费率1~M） 总加组号
					dtuUp.pAfn0CF19up = (GB28_DATA_AFN0C_F19_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF19up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F; //BIT0~BIT4
					uFlagRet.dwFlag = ReadGRPDayDD( (BYTE)p->pnArray[pnI], 0, 0x1F, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0CF19up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
				case FT_F20://当日总加无功电能量（总、费率1~M） 总加组号
					dtuUp.pAfn0CF20up = (GB28_DATA_AFN0C_F20_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF20up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F; //BIT0~BIT4
					uFlagRet.dwFlag = ReadGRPDayDD( (BYTE)p->pnArray[pnI], 5, 0x1F, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0CF20up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
				case FT_F21://当月总加有功电能量（总、费率1~M） 总加组号
					dtuUp.pAfn0CF21up = (GB28_DATA_AFN0C_F21_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF21up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F; //BIT0~BIT4
					uFlagRet.dwFlag = ReadGRPMonDD( (BYTE)p->pnArray[pnI], 0, 0x1F, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0CF21up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
				case FT_F22://当月总加无功电能量（总、费率1~M） 总加组号
					dtuUp.pAfn0CF22up = (GB28_DATA_AFN0C_F22_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF22up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F; //BIT0~BIT4
					uFlagRet.dwFlag = ReadGRPMonDD( (BYTE)p->pnArray[pnI], 5, 0x1F, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0CF22up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
				case FT_F23://终端当前剩余电量（费） 总加组号
					dtuUp.pAfn0CF23up = (GB28_DATA_AFN0C_F23_UP*)Data( &shBaseUp );
					//uFlag.dwFlag = BIT10;
					uFlagRet.dwFlag = ReadGRPMonDD( (BYTE)p->pnArray[pnI], 0, BIT10, uValue.nArry );
					if ( uFlagRet.dwFlag == BIT10 ) 
					{
						GB28_DT03ToLong( &dtuUp.pAfn0CF23up->dtRemainDL, (long*)&uValue.nArry[0], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
					}
					break;
#if(MFK_EK || MFK_PK)
				case FT_F24://当前功率下浮控控后总加有功功率冻结值 总加组号
					dtuUp.pAfn0CF24up = (GB28_DATA_AFN0C_F24_UP*)Data( &shBaseUp );
					//uFlag.dwFlag = BIT10;
					uFlagRet.dwFlag = grp_GetStatusInfo( p->pnArray[pnI], BIT10, uValue.dwArry );
					if ( uFlagRet.dwFlag == BIT10 ) 
					{
						GB28_DT02ToLong( &dtuUp.pAfn0CF24up->dtGrpWValue, (long*)&uValue.dwArry[0], TD21, M_1 );//1W
					}
					break;
#endif //(MFK_EK || MFK_PK)
				case FT_F25://当前三相及总有/无功功率、功率因数，三相电压、电流、零序电流 测量点号
					dtuUp.pAfn0CF25up = (GB28_DATA_AFN0C_F25_UP*)Data( &shBaseUp );
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI])
#if(MUSER == MAR_HU_NAN)
						&& FALSE //湖南仅表码点抄 zhj 2014.11.3
#endif
						) //即时抄表模式(用于电压监测)
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF25up->dtCBTime, &time, TD21 );
						//有功功率
						ReadRealData(p->pnArray[pnI],FT_F25,0,uValue.dwArry,&uFlagRet.dwFlag);
						for ( wInd=0; wInd<4; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{
								GB28_DT09ToLong( &dtuUp.pAfn0CF25up->dtW[wInd], (long*)&uValue.nArry[wInd], TD21, M_1 );
							}
						}
						//无功功率
						ReadRealData(p->pnArray[pnI],FT_F25,1,uValue.dwArry,&uFlagRet.dwFlag);
						for ( wInd=0; wInd<4; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{
								GB28_DT09ToLong( &dtuUp.pAfn0CF25up->dtVar[wInd], (long*)&uValue.nArry[wInd], TD21, M_1 );
							}
						}
						//功率因数
						ReadRealData(p->pnArray[pnI],FT_F25,2,uValue.dwArry,&uFlagRet.dwFlag);
						for ( wInd=0; wInd<4; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{
								GB28_DT05ToLong( &dtuUp.pAfn0CF25up->dtFact[wInd], (long*)&uValue.nArry[wInd], TD21, M_10 );
							}
						}
						//三相电压
						ReadRealData(p->pnArray[pnI],FT_F25,3,uValue.dwArry,&uFlagRet.dwFlag);
						for ( wInd=0; wInd<3; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{//ABC电压
								GB28_DT07ToDW( &dtuUp.pAfn0CF25up->dtV[wInd], (DWORD*)&uValue.nArry[wInd], TD21, M_10 );
							}
						}
						//三相电流
						ReadRealData(p->pnArray[pnI],FT_F25,4,uValue.dwArry,&uFlagRet.dwFlag);
						for ( wInd=0; wInd<3; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{
								GB28_DT25ToLong( &dtuUp.pAfn0CF25up->dtA[wInd], (DWORD*)&uValue.nArry[wInd], TD21, M_1 );
							}
						}
						//零序电流
						ReadRealData(p->pnArray[pnI],FT_F25,5,uValue.dwArry,&uFlagRet.dwFlag);
						if ( uFlagRet.dwFlag ) 
						{
							GB28_DT25ToLong( &dtuUp.pAfn0CF25up->dtA[3], (DWORD*)&uValue.nArry[0], TD21, M_10 );
						}
						//视在功率
						ReadRealData(p->pnArray[pnI],FT_F25,6,uValue.dwArry,&uFlagRet.dwFlag);
						for ( wInd=0; wInd<4; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{
								GB28_DT09ToLong( &dtuUp.pAfn0CF25up->dtVW[wInd], (long*)&uValue.nArry[wInd], TD21, M_1 );
							}
						}
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_AI,0,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF25up->dtCBTime, &time, TD21 );
					
						uFlag.dwFlag = 0x1E07FFFF; //BIT0~BIT18 BIT25~28

						uFlagRet.dwFlag = ReadMPYC( p->pnArray[pnI], 0, uFlag.dwFlag, uValue.nArry );
						for ( wInd=0, wInd2=0; wInd<3; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{//ABC电压
								GB28_DT07ToDW( &dtuUp.pAfn0CF25up->dtV[wInd], (DWORD*)&uValue.nArry[wInd2++], TD21, M_10 );
							}
						}
						for ( wInd=3; wInd<6; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{//ABC电流
								GB28_DT25ToLong( &dtuUp.pAfn0CF25up->dtA[wInd-3], (long*)&uValue.nArry[wInd2++], TD21, M_1 );
							}
						}
						for ( wInd=6; wInd<10; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{//总 ABC 有功功率
								GB28_DT09ToLong( &dtuUp.pAfn0CF25up->dtW[wInd-6], (long*)&uValue.nArry[wInd2++], TD21, M_1 );
							}
						}
						for ( wInd=10; wInd<14; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{//总 ABC 无功功率
								GB28_DT09ToLong( &dtuUp.pAfn0CF25up->dtVar[wInd-10], (long*)&uValue.nArry[wInd2++], TD21, M_1 );
							}
						}
						for ( wInd=14; wInd<18; ++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{//总 ABC 功率因数
								GB28_DT05ToLong( &dtuUp.pAfn0CF25up->dtFact[wInd-14], (long*)&uValue.nArry[wInd2++], TD21, M_10 );
							}
						}
						if ( uFlagRet.dwFlag&BIT18 ) 
						{//零序电流
							GB28_DT25ToLong( &dtuUp.pAfn0CF25up->dtA[3], (long*)&uValue.nArry[wInd2++], TD21, M_1 );
						}
						//总ABC视在功率
						for ( wInd=25; wInd<=28;++wInd )
						{
							if ( uFlagRet.dwFlag&(1<<wInd) ) 
							{//总 ABC 有功功率
								GB28_DT09ToLong( &dtuUp.pAfn0CF25up->dtVW[wInd-25], (long*)&uValue.nArry[wInd2++], TD21, M_1 );
							}
						}
					}
					break;
				case FT_F26://A、B、C 三相断相统计数据及最近一次断相记录 测量点号
					dtuUp.pAfn0CF26up = (GB28_DATA_AFN0C_F26_UP*)Data( &shBaseUp );
					if ( BIT2 != ReadMPOther( p->pnArray[pnI], 0, BIT2, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF26up->dtCBTime, &time, TD21 );
					//uFlag.dwFlag = 0xFFFF; //BIT0~BIT15
					uFlagRet.dwFlag = ReadMPDx( p->pnArray[pnI], 0, 0xFFFF, uValue.dwArry );
					for ( wInd=0, wInd2=0; wInd<4; ++wInd )
					{
						if ( uFlagRet.dwFlag&(1<<wInd) ) 
						{//总 ABC 断相次数
							GB28_DT10ToDW( &dtuUp.pAfn0CF26up->dtDXCnt[wInd], &uValue.dwArry[wInd2++], TD21, M_1 );
						}
					}
					for ( wInd=4; wInd<8; ++wInd )
					{
						if ( uFlagRet.dwFlag&(1<<wInd) ) 
						{//总 ABC 断相时间累计值
							GB28_DT10ToDW( &dtuUp.pAfn0CF26up->dtDXTm[wInd-4], &uValue.dwArry[wInd2++], TD21, M_1 );
						}
					}
					for ( wInd=8; wInd<12; ++wInd )
					{
						if ( uFlagRet.dwFlag&(1<<wInd) ) 
						{//最近一次断相起始时刻 ABC 
							GB28_DT17ToDW( &dtuUp.pAfn0CF26up->dtDXStartTm[wInd-8], &uValue.dwArry[wInd2++], TD21 );
						}
					}
					for ( wInd=12; wInd<16; ++wInd )
					{
						if ( uFlagRet.dwFlag&(1<<wInd) ) 
						{//最近一次断相结束时刻 ABC 
							GB28_DT17ToDW( &dtuUp.pAfn0CF26up->dtDXEndTm[wInd-12], &uValue.dwArry[wInd2++], TD21 );
						}
					}
					break;

				case FT_F27://电能表日历时钟、编程次数及其最近一次操作时间
#if(MUSER == MAR_AN_HUI)
					if(IsZbMP(p->pnArray[pnI]))
					{
						dtuUp.pAfn0CF27up = (GB28_DATA_AFN0C_F27_UP*)Data( &shBaseUp );
						GetTime( &time );
						//终端抄表时间
						GB28_DT15ToTime( &dtuUp.pAfn0CF27up->dtCBTime, &time, TD21 );
						//电能表日历时钟
						if(ReadRealData(p->pnArray[pnI],FT_F27,0,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							if(ReadRealData(p->pnArray[pnI],FT_F27,1,&uValue.dwArry[1],&uFlagRet.dwFlag))
							{
								uValue.dwArry[2] = uValue.dwArry[0] + uValue.dwArry[1];
								Sec2Time( uValue.dwArry[2], &time );
								GB28_DT01ToTime( &dtuUp.pAfn0CF27up->dtMeterTm, &time, TD21 );
							}
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF27up->dtMeterTm,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						//电池工作时间（不抄）

						//编程总次数
						if(ReadRealData(p->pnArray[pnI],FT_F27,2,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF27up->dtPromCnt, &uValue.dwArry[0], TD21, M_1 );
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF27up->dtPromCnt,0xFF,sizeof(GB28_DATA_TYPE_10));
						}
						//其它不抄
						break;
					}
#endif
					dtuUp.pAfn0CF27up = (GB28_DATA_AFN0C_F27_UP*)Data( &shBaseUp );
					if ( BIT2 != ReadMPOther( p->pnArray[pnI], 0, BIT2, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF27up->dtCBTime, &time, TD21 );
					uFlagRet.dwFlag = ReadMPOther( p->pnArray[pnI], 0, 0x1F81F20, uValue.dwArry );
					wInd2 = 0;
					if ( uFlagRet.dwFlag&BIT5 ) 
					{//电能表日历时钟
						Sec2Time( uValue.dwArry[wInd2++], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF27up->dtMeterTm, &time, TD21 );
					}
					if ( uFlagRet.dwFlag&BIT8 ) 
					{//最近一次编程时间
						Sec2Time( uValue.dwArry[wInd2++], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF27up->dtPromTm, &time, TD21 );
					}
					if ( uFlagRet.dwFlag&BIT9 ) 
					{//最近一次最大需量清零时间
						Sec2Time( uValue.dwArry[wInd2++], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF27up->dtXLTm, &time, TD21 );
					}
					if ( uFlagRet.dwFlag&BIT10 ) 
					{//编程次数
						GB28_DT10ToDW( &dtuUp.pAfn0CF27up->dtPromCnt, &uValue.dwArry[wInd2++], TD21, M_1 );
					}
					if ( uFlagRet.dwFlag&BIT11 ) 
					{//最大需量清零次数
						GB28_DT10ToDW( &dtuUp.pAfn0CF27up->dtXLCnt, &uValue.dwArry[wInd2++], TD21, M_1 );
					}
					if ( uFlagRet.dwFlag&BIT12 ) 
					{//电池工作时间
						GB28_DT27ToDW( &dtuUp.pAfn0CF27up->dtBatTm, &uValue.dwArry[wInd2++], TD21, M_1 );
					}
					if ( uFlagRet.dwFlag&BIT19 ) 
					{//最近一次电表清零发生时刻
						Sec2Time( uValue.dwArry[wInd2++], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF27up->dtMZerTm, &time, TD21 );
					}
					if ( uFlagRet.dwFlag&BIT20 ) 
					{//电表清零总次数
						GB28_DT10ToDW( &dtuUp.pAfn0CF27up->dtMZeroCnt, &uValue.dwArry[wInd2++], TD21, M_1 );
					}
					if ( uFlagRet.dwFlag&BIT21 ) 
					{//最近一次事件清零发生时刻
						Sec2Time( uValue.dwArry[wInd2++], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF27up->dtEZeroTm, &time, TD21 );
					}
					if ( uFlagRet.dwFlag&BIT22 ) 
					{//事件清零总次数
						GB28_DT10ToDW( &dtuUp.pAfn0CF27up->dtEZeroCnt, &uValue.dwArry[wInd2++], TD21, M_1 );
					}
					if ( uFlagRet.dwFlag&BIT23 ) 
					{//最近一次校时发生时刻
						Sec2Time( uValue.dwArry[wInd2++], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF27up->dtCorTmTm, &time, TD21 );
					}
					if ( uFlagRet.dwFlag&BIT24 ) 
					{//校时总次数
						GB28_DT10ToDW( &dtuUp.pAfn0CF27up->dtCorTmCnt, &uValue.dwArry[wInd2++], TD21, M_1 );
					}
					break;
				case FT_F28://电表运行状态字及其变位标志
					dtuUp.pAfn0CF28up = (GB28_DATA_AFN0C_F28_UP*)Data( &shBaseUp );
					if ( BIT2 != ReadMPOther( p->pnArray[pnI], 0, BIT2, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF28up->dtCBTime, &time, TD21 );
					uFlagRet.dwFlag = ReadMPOther( p->pnArray[pnI], 25, 0x3FFF, uValue.dwArry );
					if (uFlagRet.dwFlag==0x3FFF)
					{
						for ( wInd=0; wInd<7; ++wInd )
						{
							dtuUp.pAfn0CF28up->wStatCFlag[wInd] = (WORD)uValue.dwArry[wInd];
							dtuUp.pAfn0CF28up->wStat[wInd] = (WORD)uValue.dwArry[wInd+7];
						}
					}
					break;
				case FT_F29://当前铜损、铁损有功总电能示值
					dtuUp.pAfn0CF29up = (GB28_DATA_AFN0C_F29_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,52,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF29up->dtCBTime, &time, TD21 );

					uFlagRet.dwFlag = ReadMPDD(p->pnArray[pnI],52,0x3,uValue.dwArry);
					for(wInd=0,wInd2=0; wInd<2;++wInd )
					{
						if (uFlagRet.dwFlag&(1<<wInd))
						{//当前铜损/铁损有功总电能示值	数据格式14	kWh	5
							GB28_DT14ToDW( &dtuUp.pAfn0CF29up->dtYG[wInd], &uValue.dwArry[wInd2++], TD21 );
						}
					}
					break;
				case FT_F30://上一结算日铜损、铁损有功总电能示值
					dtuUp.pAfn0CF30up = (GB28_DATA_AFN0C_F30_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,52,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF30up->dtCBTime, &time, TD21 );
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 52,0x3, uValue.dwArry );
					for(wInd=0,wInd2=0; wInd<2;++wInd )
					{
						if (uFlagRet.dwFlag&(1<<wInd))
						{//当前铜损/铁损有功总电能示值	数据格式14	kWh	5
							GB28_DT14ToDW( &dtuUp.pAfn0CF30up->dtYG[wInd], &uValue.dwArry[wInd2++], TD21 );
						}
					}
					break;
				case FT_F31://当前A、B、C三相正/反向有功电能示值、组合无功1/2电能示值
					dtuUp.pAfn0CF31up = (GB28_DATA_AFN0C_F31_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,0x28,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF31up->dtCBTime, &time, TD21 );

					uFlagRet.dwFlag = ReadMPDD(p->pnArray[pnI],40,0x0FFF,uValue.dwArry);
					wInd2 = 0;
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<(wInd)))
						{//当前A相正向有功电能示值	数据格式14	kWh	5
							GB28_DT14ToDW( &dtuUp.pAfn0CF31up->arValue[wInd].dtZYG, &uValue.dwArry[wInd2++], TD21 );
						}
					}
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<(3+wInd)))
						{//当前A相反向有功电能示值	数据格式14	kWh	5
							GB28_DT14ToDW( &dtuUp.pAfn0CF31up->arValue[wInd].dtFYG, &uValue.dwArry[wInd2++], TD21 );
						}
					}
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<(6+wInd)))
						{//当前A相组合无功1电能示值	数据格式11	kvarh	4
							GB28_DT11ToDW( &dtuUp.pAfn0CF31up->arValue[wInd].dtWG1, &uValue.dwArry[wInd2++], TD21, M_10 );
						}
					}
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<(9+wInd)))
						{//当前A相组合无功2电能示值	数据格式11	kvarh	4
							GB28_DT11ToDW( &dtuUp.pAfn0CF31up->arValue[wInd].dtWG2, &uValue.dwArry[wInd2++], TD21, M_10 );	
						}
					}
					break;
				case FT_F32://上一结算日A、B、C三相正/反向有功电能示值、组合无功1/2电能示值
					dtuUp.pAfn0CF32up = (GB28_DATA_AFN0C_F32_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,40,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF32up->dtCBTime, &time, TD21 );

					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 40,0xFFFF, uValue.dwArry );
					wInd2 = 0;
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<wInd))
						{//当前A相正向有功电能示值	数据格式14	kWh	5
							GB28_DT14ToDW( &dtuUp.pAfn0CF32up->arValue[wInd].dtZYG, &uValue.dwArry[wInd2++], TD21 );
						}
					}
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<(wInd+3)))
						{//当前A相反向有功电能示值	数据格式14	kWh	5
							GB28_DT14ToDW( &dtuUp.pAfn0CF32up->arValue[wInd].dtFYG, &uValue.dwArry[wInd2++], TD21 );
						}
					}
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<(wInd+6)))
						{//当前A相组合无功1电能示值	数据格式11	kvarh	4
							GB28_DT11ToDW( &dtuUp.pAfn0CF32up->arValue[wInd].dtWG1, &uValue.dwArry[wInd2++], TD21, M_10 );
						}
					}
					for ( wInd=0; wInd<3;++wInd)
					{
						if (uFlagRet.dwFlag&(1<<(wInd+9)))
						{//当前A相组合无功2电能示值	数据格式11	kvarh	4
							GB28_DT11ToDW( &dtuUp.pAfn0CF32up->arValue[wInd].dtWG2, &uValue.dwArry[wInd2++], TD21, M_10 );	
						}
					}
					break;

				case FT_F33://当前正向有/无功电能示值、一/四象限无功电能示值（总、费率1~M）测量点号
					dtuUp.pAfn0CF33up = (GB28_DATA_AFN0C_F33_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,0,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF33up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF33up->byFLCnt = FL_NUM;
					//正向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF33up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//正向无功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 10, 0x1F, uValue.dwArry );
					//dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)dtuDTUp.pDT14;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//一象限无功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 20, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//四象限无功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 35, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F34://当前反向有/无功电能示值、二/三象限无功电能示值（总、费率1~M）测量点号
					dtuUp.pAfn0CF34up = (GB28_DATA_AFN0C_F34_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,5,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF34up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF34up->byFLCnt = FL_NUM;
					//反向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF34up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//反向无功
					//uFlag.dwFlag = 0x1F;
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 15, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//二象限无功
					//uFlag.dwFlag = 0x3FF; //bit0~9
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 25, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//三象限无功
					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 30, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F35://当月正向有/无功最大需量及发生时间（总、费率1~M） 测量点号
					dtuUp.pAfn0CF35up = (GB28_DATA_AFN0C_F35_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_XL,0,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF35up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF35up->byFLCnt = FL_NUM;
					//正向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF35up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//正向无功
					//uFlag.dwFlag = 0x1F;
					uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 10, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F36://当月反向有/无功最大需量及发生时间（总、费率1~M） 测量点号
					dtuUp.pAfn0CF36up = (GB28_DATA_AFN0C_F36_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_XL,5,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF36up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF36up->byFLCnt = FL_NUM;
					//反向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF36up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//反向无功
					//uFlag.dwFlag = 0x1F;
					uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 15, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F37://上月正向有/无功电能示值、一/四象限无功电能示值（总、费率1~M）测量点号
					dtuUp.pAfn0CF37up = (GB28_DATA_AFN0C_F37_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,0,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF37up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF37up->byFLCnt = FL_NUM;
					//正向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF37up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//正向无功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 10, 0x1F, uValue.dwArry );
					//dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)dtuDTUp.pDT14;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//一象限无功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 20, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//四象限无功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 35, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F38://上月反向有/无功电能示值、二/三象限无功电能示值（总、费率1~M）测量点号
					dtuUp.pAfn0CF38up = (GB28_DATA_AFN0C_F38_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,5,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF38up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF38up->byFLCnt = FL_NUM;
					//反向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF38up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//反向无功
					//uFlag.dwFlag = 0x1F;
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 15, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//二象限无功
					//uFlag.dwFlag = 0x3FF; //bit0~9
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 25, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//三象限无功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 30, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F39://上月正向有/无功最大需量及发生时间（总、费率1~M） 测量点号
					dtuUp.pAfn0CF39up = (GB28_DATA_AFN0C_F39_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MXL,0,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF39up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF39up->byFLCnt = FL_NUM;
					//正向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF39up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//正向无功
					//uFlag.dwFlag = 0x1F;
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 10, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F40://上月反向有/无功最大需量及发生时间（总、费率1~M） 测量点号
					dtuUp.pAfn0CF40up = (GB28_DATA_AFN0C_F40_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MXL,5,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF40up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF40up->byFLCnt = FL_NUM;
					//反向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF40up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//反向无功
					//uFlag.dwFlag = 0x1F;
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 15, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F41://当日正向有功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF41up = (GB28_DATA_AFN0C_F41_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF41up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDStepCI( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF41up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F42://当日正向无功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF42up = (GB28_DATA_AFN0C_F42_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF42up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDStepCI( p->pnArray[pnI], 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF42up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F43://当日反向有功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF43up = (GB28_DATA_AFN0C_F43_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF43up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDStepCI( p->pnArray[pnI], 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF43up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F44://当日反向无功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF44up = (GB28_DATA_AFN0C_F44_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF44up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPDStepCI( p->pnArray[pnI], 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF44up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F45://当月正向有功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF45up = (GB28_DATA_AFN0C_F45_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF45up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMStepCI( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF45up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F46://当月正向无功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF46up = (GB28_DATA_AFN0C_F46_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF46up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMStepCI( p->pnArray[pnI], 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF46up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F47://当月反向有功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF47up = (GB28_DATA_AFN0C_F47_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF47up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMStepCI( p->pnArray[pnI], 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF47up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F48://当月反向无功电能量（总、费率1~M） 测量点号
					dtuUp.pAfn0CF48up = (GB28_DATA_AFN0C_F48_UP*)Data( &shBaseUp );
					dtuUp.pAfn0CF48up->byFLCnt = FL_NUM;
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMStepCI( p->pnArray[pnI], 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0CF48up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F49://当前电压、电流相位角 测量点号
					dtuUp.pAfn0CF49up = (GB28_DATA_AFN0C_F49_UP*)Data( &shBaseUp );
					//uFlag.dwFlag = 0x3F;//BIT0~BIT5
					uFlagRet.dwFlag = ReadMPYC( p->pnArray[pnI], 19, 0x3F, uValue.nArry );
					for ( wInd=0, wInd2=0; wInd<6; ++wInd )
					{
						if ( uFlagRet.dwFlag&(1<<wInd) ) 
						{
							GB28_DT05ToLong( &dtuUp.pAfn0CF49up->dtAngle[wInd], (long*)&uValue.nArry[wInd2++], TD21, M_10 );
						}
					}
					break;
				case FT_F50://					
					break;
				case FT_F57://当前A、B、C 三相电压、电流2~N 次谐波有效值 测量点号
					dtuUp.pAfn0CF57up = (GB28_DATA_AFN0C_F57_UP*)Data( &shBaseUp );
					dtuDTUp.pDT07 = (GB28_DATA_TYPE_07*)&dtuUp.pAfn0CF57up->_byArrayStartAddr;
					dtuUp.pAfn0CF57up->dtXBCnt = XB_NUM;
					//uFlag.dwFlag = 0xFFFFC;//BIT2~19
					for ( wInd=0; wInd<3; ++wInd )
					{//ABC谐波电压
						uFlagRet.dwFlag = ReadMPXB( p->pnArray[pnI], wInd*20, 0xFFFFC, uValue.wArry );
						for ( wInd2=0, wInd3=0; wInd2<dtuUp.pAfn0CF57up->dtXBCnt-1; ++wInd2 )
						{
							if ( uFlagRet.dwFlag&(1<<(2+wInd2)) ) 
							{
								GB28_DT07ToW( dtuDTUp.pDT07, &uValue.wArry[wInd3++], TD21, M_10 );
							}
							++dtuDTUp.pDT07;
						}
					}
					for ( wInd=3; wInd<6; ++wInd )
					{//ABC次谐波电流
						uFlagRet.dwFlag = ReadMPXB( p->pnArray[pnI], wInd*20, 0xFFFFC, uValue.wArry );
						for ( cInd = 17; cInd >= 0; --cInd ) // 2-19
						{
							uValue.lArry[cInd] = uValue.wArry[cInd];
						}
						for ( wInd2=0, wInd3=0; wInd2<dtuUp.pAfn0CF57up->dtXBCnt-1; ++wInd2 )
						{
							if ( uFlagRet.dwFlag&(1<<(2+wInd2)) ) 
							{
								GB28_DT06ToLong( dtuDTUp.pDT06, &uValue.lArry[wInd3++], TD21, M_1 );
							}
							++dtuDTUp.pDT06;
						}
					}
					break;
				case FT_F58://当前A、B、C 三相电压、电流2~N 次谐波含有率 测量点号
					dtuUp.pAfn0CF58up = (GB28_DATA_AFN0C_F58_UP*)Data( &shBaseUp );
					dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0CF58up->_byArrayStartAddr;
					dtuUp.pAfn0CF58up->dtXBCnt = XB_NUM;
					//uFlag.dwFlag = 0xFFFFC;//BIT2~19
					for ( wInd=0; wInd<3; ++wInd )
					{//总、ABC谐波电压
						//总
						if ( ReadMPXBPer( p->pnArray[pnI], wInd*20, BIT0, uValue.wArry ) )
						{
							uValue.lArry[0] = uValue.wArry[0];
							GB28_DT05ToLong( dtuDTUp.pDT05, &uValue.lArry[0], TD21, M_10 );
						}
						++dtuDTUp.pDT05;

						uFlagRet.dwFlag = ReadMPXBPer( p->pnArray[pnI], wInd*20, 0xFFFFC, uValue.wArry );
						for ( cInd = 17; cInd >= 0; --cInd ) // 2-19
						{
							uValue.lArry[cInd] = uValue.wArry[cInd];
						}
						for ( wInd2=0, wInd3=0; wInd2<dtuUp.pAfn0CF58up->dtXBCnt-1; ++wInd2 )
						{
							if ( uFlagRet.dwFlag&(1<<(2+wInd2)) ) 
							{
								GB28_DT05ToLong( dtuDTUp.pDT05, &uValue.lArry[wInd3++], TD21, M_10 );
							}
							++dtuDTUp.pDT05;
						}
					}
					for ( wInd=3; wInd<6; ++wInd )
					{//ABC谐波电流含有率
						uFlagRet.dwFlag = ReadMPXBPer( p->pnArray[pnI], wInd*20, 0xFFFFC, uValue.wArry );
						for ( cInd = 17; cInd >= 0; --cInd ) // 2-19
						{
							uValue.lArry[cInd] = uValue.wArry[cInd];
						}
						for ( wInd2=0, wInd3=0; wInd2<dtuUp.pAfn0CF58up->dtXBCnt-1; ++wInd2 )
						{
							if ( uFlagRet.dwFlag&(1<<(2+wInd2)) ) 
							{
								GB28_DT05ToLong( dtuDTUp.pDT05, &uValue.lArry[wInd3++], TD21, M_10 );
							}
							++dtuDTUp.pDT05;
						}
					}
					break;
//				case FT_F59://
//					dtuUp.pAfn0CF59up = (GB28_DATA_AFN0C_F59_UP*)Data( &shBaseUp );
//					break;
//				case FT_F60:
//					dtuUp.pAfn0CF60up = (GB28_DATA_AFN0C_F60_UP*)Data( &shBaseUp );
//					break;
//				case FT_F61:
//					dtuUp.pAfn0CF61up = (GB28_DATA_AFN0C_F61_UP*)Data( &shBaseUp );
//					break;
//				case FT_F62:
//					dtuUp.pAfn0CF62up = (GB28_DATA_AFN0C_F62_UP*)Data( &shBaseUp );
//					break;
//				case FT_F63:
//					dtuUp.pAfn0CF63up = (GB28_DATA_AFN0C_F63_UP*)Data( &shBaseUp );
//					break;
//				case FT_F64:
//					dtuUp.pAfn0CF64up = (GB28_DATA_AFN0C_F64_UP*)Data( &shBaseUp );
//					break;
#if(MAX_CAP_NUM)
				case FT_F65://当前电容器投切状态 测量点号
// 					dtuUp.pAfn0CF65up = (GB28_DATA_AFN0C_F65_UP*)Data( &shBaseUp );
// 					if ( mp_GetCapStatus( p->pnArray[pnI], &dtuUp.pAfn0CF65up->byRunType, 
// 											&uValue.wArry[0] ) )
// 					{
// 						uValue.wArry[0] = 0;
// 						if (byPQ_IOStatus&BIT1 )
// 							uValue.wArry[0] |= BIT0;
// 						if (byPQ_IOStatus&BIT3 )
// 							uValue.wArry[0] |= BIT1;
// 						if (byPQ_IOStatus&BIT4 )
// 							uValue.wArry[0] |= BIT2;
// 						if (byPQ_IOStatus&BIT5 )
// 							uValue.wArry[0] |= BIT3;
// 
// 						uValue.wArry[0] |= (byPQ_IOStatus2<<4);
// 						uValue.wArry[0] |= 0xF000; //备用，设成1，取反为0
// 
// 						dtuUp.pAfn0CF65up->wTQStatus = ~uValue.wArry[0];
// 					}
					break;
				case FT_F66://当前电容器累计补偿投入时间和次数 测量点号
// 					dtuUp.pAfn0CF66up = (GB28_DATA_AFN0C_F66_UP*)Data( &shBaseUp );
// 					uFlag.dwFlag = 0x3FFFF;//bit0~17
// 					//uFlagRet.dwFlag = ReadMPCapData( p->pnArray[pnI], 0, 0x3FFFF, uValue.dwArry );
// 					for ( wInd=0, wInd2=0; wInd<9; ++wInd )
// 					{
// 						if ( uFlagRet.dwFlag&(1<<wInd) ) 
// 						{
// 							dtuUp.pAfn0CF66up->dwTmSum[wInd] = uValue.dwArry[wInd2++];
// 						}
// 					}
// 					for ( wInd=9; wInd<18; ++wInd )
// 					{
// 						if ( uFlagRet.dwFlag&(1<<wInd) ) 
// 						{
// 							dtuUp.pAfn0CF66up->dwCntSum[wInd-9] = uValue.dwArry[wInd2++];
// 						}
// 					}
					break;
				case FT_F67://当日、当月电容器累计补偿的无功电能量 测量点号
// 					dtuUp.pAfn0CF67up = (GB28_DATA_AFN0C_F67_UP*)Data( &shBaseUp );
// 					uFlag.dwFlag = 0x3;//bit0~17
// 					//uFlagRet.dwFlag = ReadMPCapData( p->pnArray[pnI], 18, 0x3, uValue.dwArry );
// 					for ( wInd=0, wInd2=0; wInd<2; ++wInd )
// 					{
// 						if ( uFlagRet.dwFlag&BIT0 ) 
// 						{
// 							GB28_DT13ToDW( &dtuUp.pAfn0CF67up->dtvarh[wInd], &uValue.dwArry[wInd2++], TD21, M_10 );
// 						}
// 					}
					break;
#endif//#if(MAX_CAP_NUM)
				case FT_F73://直流模拟量实时数据 直流模拟量点号
					dtuUp.pAfn0CF73up = (GB28_DATA_AFN0C_F73_UP*)Data( &shBaseUp );
					if ( !ReadAnalogData( (BYTE)p->pnArray[pnI], &uValue.wArry[10] ) )
					{
						break;
					}
					uValue.lArry[10] = uValue.wArry[10]*GetSimMulit((BYTE)p->pnArray[pnI]);
					GB28_DT02ToLong( &dtuUp.pAfn0CF73up->dtCurSimValue, &uValue.lArry[10], TD21, M_1 );
					break;
//				case FT_F74://
//					dtuUp.pAfn0CF74up = (GB28_DATA_AFN0C_F74_UP*)Data( &shBaseUp );
//					break;
//				case FT_F75:
//					dtuUp.pAfn0CF75up = (GB28_DATA_AFN0C_F75_UP*)Data( &shBaseUp );
//					break;
//				case FT_F76:
//					dtuUp.pAfn0CF76up = (GB28_DATA_AFN0C_F76_UP*)Data( &shBaseUp );
//					break;
//				case FT_F77:
//					dtuUp.pAfn0CF77up = (GB28_DATA_AFN0C_F77_UP*)Data( &shBaseUp );
//					break;
//				case FT_F78:
//					dtuUp.pAfn0CF78up = (GB28_DATA_AFN0C_F78_UP*)Data( &shBaseUp );
//					break;
//				case FT_F79:
//					dtuUp.pAfn0CF79up = (GB28_DATA_AFN0C_F79_UP*)Data( &shBaseUp );
//					break;
//				case FT_F80:
//					dtuUp.pAfn0CF80up = (GB28_DATA_AFN0C_F80_UP*)Data( &shBaseUp );
//					break;
				case FT_F81://小时冻结总加有功功率 总加组号
					dtuUp.pAfn0CF81up = (GB28_DATA_AFN0C_F81_UP*)Data( &shBaseUp );					
					uValue.dwArry[10] = indw(MREG_Y2KSECS);
					uValue.dwArry[10] -= 3600;//减1小时
					Sec2Time( uValue.dwArry[10], &time );
					time.Min = 0; time.Sec = 0; time.wMSec = 0;
					dtuUp.pAfn0CF81up->tdHour.byTm = Bin2Bcd( time.Hour );
#				if(CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG)
					dtuUp.pAfn0CF81up->tdHour.byDen = (BYTE)(uValue.dwArry[0]);
#				else
					dtuUp.pAfn0CF81up->tdHour.byTm |= (BYTE)(uValue.dwArry[0]<<6);
#				endif
					dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0CF81up->_byArrayStartAddr;
					wInd3 = GetFreezePointStep((BYTE)uValue.dwArry[0]);
					wCnt = GetFreezePointCnt( (BYTE)uValue.dwArry[0] );
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						GetCurveNextPoint( &time, wInd3, 1 );
						uFlagRet.dwFlag = ReadGRPHYC( (BYTE)p->pnArray[pnI], &time, 0, BIT0, uValue.nArry );
						if ( uFlagRet.dwFlag&BIT0 )
						{
							GB28_DT02ToLong( dtuDTUp.pDT02, (long*)&uValue.nArry[0], TD21, M_1 );
						}
						++dtuDTUp.pDT02;
					}
					break;
				case FT_F82://小时冻结总加无功功率 总加组号
					dtuUp.pAfn0CF82up = (GB28_DATA_AFN0C_F82_UP*)Data( &shBaseUp );
					uValue.dwArry[10] = indw(MREG_Y2KSECS);
					uValue.dwArry[10] -= 3600;//减1小时
					Sec2Time( uValue.dwArry[10], &time );
					time.Min = 0; time.Sec = 0; time.wMSec = 0;
					dtuUp.pAfn0CF82up->tdHour.byTm = Bin2Bcd( time.Hour );
#				if(CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG)
					dtuUp.pAfn0CF82up->tdHour.byDen = (BYTE)(uValue.dwArry[0]);
#				else
					dtuUp.pAfn0CF82up->tdHour.byTm |= (BYTE)(uValue.dwArry[0]<<6);
#				endif
					dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0CF82up->_byArrayStartAddr;
					wInd3 = GetFreezePointStep( (BYTE)uValue.dwArry[0] );
					wCnt = GetFreezePointCnt( (BYTE)uValue.dwArry[0] );
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						GetCurveNextPoint( &time, wInd3, 1 );
						uFlagRet.dwFlag = ReadGRPHYC( (BYTE)p->pnArray[pnI], &time, 0, BIT1, uValue.nArry );
						if ( uFlagRet.dwFlag&BIT1 )
						{
							GB28_DT02ToLong( dtuDTUp.pDT02, (long*)&uValue.nArry[0], TD21, M_1 );
						}
						++dtuDTUp.pDT02;
					}
					break;
				case FT_F83://小时冻结总加有功总电能量 总加组号
					dtuUp.pAfn0CF83up = (GB28_DATA_AFN0C_F83_UP*)Data( &shBaseUp );
					uValue.dwArry[10] = indw(MREG_Y2KSECS);
					uValue.dwArry[10] -= 3600;//减1小时
					Sec2Time( uValue.dwArry[10], &time );
					time.Min = 0; time.Sec = 0; time.wMSec = 0;
					dtuUp.pAfn0CF83up->tdHour.byTm = Bin2Bcd( time.Hour );

					dtuUp.pAfn0CF83up->tdHour.byDen = (BYTE)(uValue.dwArry[0]);

					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0CF83up->_byArrayStartAddr;
					wInd3 = GetFreezePointStep( (BYTE)uValue.dwArry[0] );
					wCnt = GetFreezePointCnt( (BYTE)uValue.dwArry[0] );
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						GetCurveNextPoint( &time, wInd3, 1 );
						uFlagRet.dwFlag = ReadGRPStepDD( (BYTE)p->pnArray[pnI], 0, BIT0, &time, (BYTE)wInd3, uValue.nArry );
						if ( uFlagRet.dwFlag&BIT0 )
						{
							GB28_DT03ToLong( dtuDTUp.pDT03, (long*)&uValue.nArry[0], DU_KWH_LI, TD21, M_1 );
						}
						++dtuDTUp.pDT03;
					}
					break;
				case FT_F84://小时冻结总加无功总电能量 总加组号
					dtuUp.pAfn0CF84up = (GB28_DATA_AFN0C_F84_UP*)Data( &shBaseUp );
					uValue.dwArry[10] = indw(MREG_Y2KSECS);
					uValue.dwArry[10] -= 3600;//减1小时
					Sec2Time( uValue.dwArry[10], &time );
					time.Min = 0; time.Sec = 0; time.wMSec = 0;
					dtuUp.pAfn0CF84up->tdHour.byTm = Bin2Bcd( time.Hour );
#				if(CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG)
					dtuUp.pAfn0CF84up->tdHour.byDen = (BYTE)(uValue.dwArry[0]);
#				else
					dtuUp.pAfn0CF84up->tdHour.byTm |= (BYTE)(uValue.dwArry[0]<<6);
#				endif
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0CF84up->_byArrayStartAddr;
					wInd3 = GetFreezePointStep( (BYTE)uValue.dwArry[0] );
					wCnt = GetFreezePointCnt( (BYTE)uValue.dwArry[0] );
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						GetCurveNextPoint( &time, wInd3, 1 );
						uFlagRet.dwFlag = ReadGRPStepDD( (BYTE)p->pnArray[pnI], 5, BIT0, &time, (BYTE)wInd3, uValue.nArry );
						if ( uFlagRet.dwFlag&BIT0 )
						{
							GB28_DT03ToLong( dtuDTUp.pDT03, (long*)&uValue.nArry[0], DU_KWH_LI, TD21, M_1 );
						}
						++dtuDTUp.pDT03;
					}
					break;

				case FT_F89://小时冻结有功功率 测量点号
				case FT_F90://小时冻结A 相有功功率 测量点号
				case FT_F91://小时冻结B 相有功功率 测量点号
				case FT_F92://小时冻结C 相有功功率 测量点号
				case FT_F93://小时冻结无功功率 测量点号
				case FT_F94://小时冻结A 相无功功率 测量点号
				case FT_F95://小时冻结B 相无功功率 测量点号
				case FT_F96://小时冻结C 相无功功率 测量点号
				case FT_F97://小时冻结A 相电压 测量点号
				case FT_F98://小时冻结B 相电压 测量点号
				case FT_F99://小时冻结C 相电压 测量点号
				case FT_F100://小时冻结A 相电流 测量点号
				case FT_F101://小时冻结B 相电流 测量点号
				case FT_F102://小时冻结C 相电流 测量点号
				case FT_F103://小时冻结零序电流 测量点号
//				case FT_F104://
				case FT_F105://小时冻结正向有功总电能量 测量点号
				case FT_F106://小时冻结正向无功总电能量 测量点号
				case FT_F107://小时冻结反向有功总电能量 测量点号
				case FT_F108://小时冻结反向无功总电能量 测量点号
				case FT_F109://小时冻结正向有功总电能示值 测量点号
				case FT_F110://小时冻结正向无功总电能示值 测量点号
				case FT_F111://小时冻结反向有功总电能示值 测量点号
				case FT_F112://小时冻结反向无功总电能示值 测量点号
				case FT_F113://小时冻结总功率因数 测量点号
				case FT_F114://小时冻结A 相功率因数 测量点号
				case FT_F115://小时冻结B 相功率因数 测量点号
				case FT_F116://小时冻结C 相功率因数 测量点号
					dtuUp.pAfn0CF89up = (GB28_DATA_AFN0C_F89_UP*)Data( &shBaseUp );
					GetMPHourFreeze( p->pnArray[pnI], FnArray[FnI], &dtuUp );
					break;
//				case FT_F117://
//					dtuUp.pAfn0CF117up = (GB28_DATA_AFN0C_F117_UP*)Data( &shBaseUp );
//					break;
//				case FT_F118://
//					dtuUp.pAfn0CF118up = (GB28_DATA_AFN0C_F118_UP*)Data( &shBaseUp );
//					break;
//				case FT_F119://
//					dtuUp.pAfn0CF119up = (GB28_DATA_AFN0C_F119_UP*)Data( &shBaseUp );
//					break;
//				case FT_F120://
//					dtuUp.pAfn0CF120up = (GB28_DATA_AFN0C_F120_UP*)Data( &shBaseUp );
//					break;
				case FT_F121://小时冻结直流模拟量 直流模拟量点号
					dtuUp.pAfn0CF121up = (GB28_DATA_AFN0C_F121_UP*)Data( &shBaseUp );
					if ( !sys_AnalogRead( (BYTE)p->pnArray[pnI], BIT3, uValue.dwArry ) )
					{
						break;
					}
					uValue.dwArry[10] = indw(MREG_Y2KSECS);
					uValue.dwArry[10] -= 3600;//减1小时
					Sec2Time( uValue.dwArry[10], &time );
					time.Min = 0; time.Sec = 0; time.wMSec = 0;
					dtuUp.pAfn0CF121up->tdHour.byTm = Bin2Bcd( time.Hour );
					dtuUp.pAfn0CF121up->tdHour.byDen = (BYTE)(uValue.dwArry[0]);
					dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0CF121up->_byArrayStartAddr;
					wInd3 = GetFreezePointStep( (BYTE)uValue.dwArry[0] );
					wCnt = GetFreezePointCnt( (BYTE)uValue.dwArry[0] );
					for ( wInd=0; wInd<wCnt; ++wInd )
					{
						GetCurveNextPoint( &time, wInd3, 1 );
						if ( ReadAnalogHData( (BYTE)p->pnArray[pnI], &time, uValue.wArry ) )
						{
							uValue.lArry[0] = uValue.wArry[0]*GetSimMulit( (BYTE)p->pnArray[pnI] );
							GB28_DT02ToLong( dtuDTUp.pDT02, &uValue.lArry[0], TD21, M_1 );
						}
						++dtuDTUp.pDT02;
					}
					break;

				case FT_F129://F129	当前正向有功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF129up = (GB28_DATA_AFN0C_F129_UP*)Data( &shBaseUp );
			#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
			#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI]))
			#endif
					{//即时抄表模式
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF129up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF129up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],FT_F129/*0x0001FF00*/,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF129up->_byArrayStartAddr;
						MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,0,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF129up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF129up->byFLCnt = FL_NUM;
						//正向有功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
						dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF129up->_byArrayStartAddr;
						MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
						break;
					}
				case FT_F130://F130	当前正向无功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF130up = (GB28_DATA_AFN0C_F130_UP*)Data( &shBaseUp );
			#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
			#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI]))
			#endif			
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF130up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF130up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0003FF00*/FT_F130,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF130up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,10,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF130up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF130up->byFLCnt = FL_NUM;
						//正向无功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 10, 0x1F, uValue.dwArry );						
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF130up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
				case FT_F131://F131	当前反向有功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF131up = (GB28_DATA_AFN0C_F131_UP*)Data( &shBaseUp );
				#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
				#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI]))
				#endif
					{//即时抄表模式
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF131up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF131up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0002FF00*/FT_F131,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF131up->_byArrayStartAddr;
						MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,5,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF131up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF131up->byFLCnt = FL_NUM;
						//反向有功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 5, 0x1F, uValue.dwArry );
						dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF131up->_byArrayStartAddr;
						MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
						break;
					}
				case FT_F132://F132	当前反向无功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF132up = (GB28_DATA_AFN0C_F132_UP*)Data( &shBaseUp );
				#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
				#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI])) 
				#endif
						
					{//即时抄表模式
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF132up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF132up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0004FF00*/FT_F132,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF132up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,15,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF132up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF132up->byFLCnt = FL_NUM;
						//反向无功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 15, 0x1F, uValue.dwArry );
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF131up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}

				case FT_F133://当前一象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF133up = (GB28_DATA_AFN0C_F133_UP*)Data( &shBaseUp );
				#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
				#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI])) //即时抄表模式
				#endif
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF133up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF133up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0005FF00*/FT_F133,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF133up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,20,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF133up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF133up->byFLCnt = FL_NUM;
						//一象限无功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 20, 0x1F, uValue.dwArry );
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF133up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
				case FT_F134://当前二象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF134up = (GB28_DATA_AFN0C_F134_UP*)Data( &shBaseUp );
				#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
				#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI])) //即时抄表模式
				#endif
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF134up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF134up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0006FF00*/FT_F134,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF134up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,25,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF134up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF134up->byFLCnt = FL_NUM;
						//二象限无功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 25, 0x1F, uValue.dwArry );
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF134up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
				case FT_F135://当前三象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF135up = (GB28_DATA_AFN0C_F135_UP*)Data( &shBaseUp );
				#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
				#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI])) //即时抄表模式
				#endif
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF135up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF135up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0007FF00*/FT_F135,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF135up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,30,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF135up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF135up->byFLCnt = FL_NUM;
						//三象限无功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 30, 0x1F, uValue.dwArry );
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF135up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
				case FT_F136://当前四象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF136up = (GB28_DATA_AFN0C_F136_UP*)Data( &shBaseUp );
				#if(MUSER == MAR_HU_NAN)
					if(IsZbMP(p->pnArray[pnI]))
				#else
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI])) //即时抄表模式
				#endif
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF136up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF136up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0008FF00*/FT_F136,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF136up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_CI,35,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF136up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF136up->byFLCnt = FL_NUM;
						//四象限无功
						uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 35, 0x1F, uValue.dwArry );
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF136up->_byArrayStartAddr;
						MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
						break;
					}
				case FT_F137://上月（上一结算日）正向有功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF137up = (GB28_DATA_AFN0C_F137_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,0,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF137up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF137up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF137up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;
				case FT_F138://上月（上一结算日）正向无功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF138up = (GB28_DATA_AFN0C_F138_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,10,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF138up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF138up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF138up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F139://上月（上一结算日）反向有功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF139up = (GB28_DATA_AFN0C_F139_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,5,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF139up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF139up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF139up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;
				case FT_F140://上月（上一结算日）反向无功电能示值（总、费率1~M）	测量点号
					dtuUp.pAfn0CF140up = (GB28_DATA_AFN0C_F140_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,15,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF140up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF140up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF140up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F141://上月（上一结算日）一象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF141up = (GB28_DATA_AFN0C_F141_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,20,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF141up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF141up->byFLCnt = FL_NUM;
					//一象限无功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 20, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF141up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F142://上月（上一结算日）二象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF142up = (GB28_DATA_AFN0C_F142_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,25,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF142up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF142up->byFLCnt = FL_NUM;
					//二象限无功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 25, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF142up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F143://上月（上一结算日）三象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF143up = (GB28_DATA_AFN0C_F143_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,30,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF143up->dtCBTime, &time, TD21 );
					//三象限无功
					dtuUp.pAfn0CF143up->byFLCnt = FL_NUM;
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 30, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF143up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F144://上月（上一结算日）四象限无功电能示值（总、费率1~M）
					dtuUp.pAfn0CF144up = (GB28_DATA_AFN0C_F144_UP*)Data( &shBaseUp );
					//if ( BIT1 != ReadMPOther( p->pnArray[pnI], 0, BIT1, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MCI,35,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF144up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF144up->byFLCnt = FL_NUM;
					//四象限无功
					uFlagRet.dwFlag = ReadMPMonDD( p->pnArray[pnI], 35, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0CF144up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F145://当月正向有功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF145up = (GB28_DATA_AFN0C_F145_UP*)Data( &shBaseUp );
					if(gSysCfg.byRouter&BIT0 && IsZbMP(p->pnArray[pnI])) //即时抄表模式
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF145up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF145up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0101FF00*/FT_F145,0,dau.xlArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF145up->_byArrayStartAddr;
						MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
						break;
					}
					else //定时抄表模式
					{
						//if ( BIT3 != ReadMPOther( p->pnArray[pnI], 0, BIT3, uValue.dwArry ) )
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_XL,0,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF145up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF145up->byFLCnt = FL_NUM;
						//正向有功
						uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 0, 0x1F, dau.xlArry );
						dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF145up->_byArrayStartAddr;
						MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
						break;
					}
				case FT_F146://当月正向无功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF146up = (GB28_DATA_AFN0C_F146_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_XL,10,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF146up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF146up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 10, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF146up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;
				case FT_F147://当月反向有功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF147up = (GB28_DATA_AFN0C_F147_UP*)Data( &shBaseUp );
					if(gSysCfg.byRouter&BIT0 && IsZbMP(p->pnArray[pnI])) //即时抄表模式
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF147up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF147up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],/*0x0102FF00*/FT_F147,0,dau.xlArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF147up->_byArrayStartAddr;
						MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
						break;
					}
					else //定时抄表模式
					{
						//if ( BIT3 != ReadMPOther( p->pnArray[pnI], 0, BIT3, uValue.dwArry ) )
						if(!mpReadFreshTime(p->pnArray[pnI],MTP_XL,5,uValue.dwArry))
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF147up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF147up->byFLCnt = FL_NUM;
						//反向有功
						uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 5, 0x1F, dau.xlArry );
						dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF147up->_byArrayStartAddr;
						MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
						break;
					}
				case FT_F148://当月反向无功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF148up = (GB28_DATA_AFN0C_F148_UP*)Data( &shBaseUp );
					//if ( BIT3 != ReadMPOther( p->pnArray[pnI], 0, BIT3, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_XL,15,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF148up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF148up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPXL( p->pnArray[pnI], 15, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF148up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;
				case FT_F149://上月（上一结算日）正向有功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF149up = (GB28_DATA_AFN0C_F149_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MXL,0,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF149up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF149up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF149up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;
				case FT_F150://上月（上一结算日）正向无功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF150up = (GB28_DATA_AFN0C_F150_UP*)Data( &shBaseUp );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MXL,10,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF150up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF150up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 10, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF150up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;
				case FT_F151://上月（上一结算日）反向有功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF151up = (GB28_DATA_AFN0C_F151_UP*)Data( &shBaseUp );
					//if ( BIT4 != ReadMPOther( p->pnArray[pnI], 0, BIT4, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MXL,5,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF151up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF151up->byFLCnt = FL_NUM;
					//反向有功
					//uFlag.dwFlag = 0x1F;//bit0~4
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF151up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;
				case FT_F152://上月（上一结算日）反向无功最大需量及发生时间（总、费率1~M）
					dtuUp.pAfn0CF152up = (GB28_DATA_AFN0C_F152_UP*)Data( &shBaseUp );
					//if ( BIT4 != ReadMPOther( p->pnArray[pnI], 0, BIT4, uValue.dwArry ) )
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_MXL,15,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF152up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF152up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPMonXL( p->pnArray[pnI], 15, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0CF152up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F161://电能表远程控制通断电状态及记录
#if(MUSER == MAR_AN_HUI)
					if(IsZbMP(p->pnArray[pnI]))
					{
						dtuUp.pAfn0CF161up = (GB28_DATA_AFN0C_F161_UP*)Data( &shBaseUp );
						GetTime( &time );
						//终端抄表时间
						GB28_DT15ToTime( &dtuUp.pAfn0CF161up->dtCBTime, &time, TD21 );
						//电能表通断电状态
						if(ReadRealData(p->pnArray[pnI],FT_F161,0,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							dtuUp.pAfn0CF161up->byMetStat=(BYTE)(uValue.dwArry[0]);
						}
						else
						{
							dtuUp.pAfn0CF161up->byMetStat = 0xFF;
						}
						//最近一次合闸发生时刻
						if(ReadRealData(p->pnArray[pnI],FT_F161,1,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF161up->dt11Time, &time, TD21 );
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF161up->dt11Time,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						//最近一次跳闸发生时刻
						if(ReadRealData(p->pnArray[pnI],FT_F161,2,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF161up->dt00Time, &time, TD21 );
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF161up->dt11Time,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						break;
					}
#endif
					dtuUp.pAfn0CF161up = (GB28_DATA_AFN0C_F161_UP*)Data( &shBaseUp );
					if ( BIT0 != ReadMetPrepaid( p->pnArray[pnI], 0x81, BIT0, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF161up->dtCBTime, &time, TD21 );
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],0, BIT0, uValue.dwArry );
					if(uFlagRet.dwFlag==BIT0)
						dtuUp.pAfn0CF161up->byMetStat=(BYTE)(uValue.dwArry[0]);
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],1, 0x03, uValue.dwArry );
					if(uFlagRet.dwFlag==0x03)
					{
						Sec2Time( uValue.dwArry[0], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF161up->dt11Time, &time, TD21 );
						Sec2Time( uValue.dwArry[1], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF161up->dt00Time, &time, TD21 );
					}
					break;
				case FT_F162:
#if(MUSER == MAR_AN_HUI)
					if(IsZbMP(p->pnArray[pnI]))
					{
						dtuUp.pAfn0CF162up = (GB28_DATA_AFN0C_F162_UP*)Data( &shBaseUp );		
						GetTime( &time );
						//终端抄表时间
						GB28_DT01ToTime( &dtuUp.pAfn0CF162up->dtCBTime, &time, TD21 );
						//电能表日历时钟
						if(ReadRealData(p->pnArray[pnI],FT_F27,0,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							if(ReadRealData(p->pnArray[pnI],FT_F27,1,&uValue.dwArry[1],&uFlagRet.dwFlag))
							{
								uValue.dwArry[2] = uValue.dwArry[0] + uValue.dwArry[1];
								Sec2Time( uValue.dwArry[2], &time );
								GB28_DT01ToTime( &dtuUp.pAfn0CF162up->dtMeterTime, &time, TD21 );
							}
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF162up->dtMeterTime,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						break;
					}
#endif
					dtuUp.pAfn0CF162up = (GB28_DATA_AFN0C_F162_UP*)Data( &shBaseUp );		
					if ( BIT2 != ReadMPOther( p->pnArray[pnI], 0, BIT2, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT01ToTime( &dtuUp.pAfn0CF162up->dtCBTime, &time, TD21 );
					uFlagRet.dwFlag = ReadMPOther( p->pnArray[pnI], 0, BIT5, uValue.dwArry );
					if ( uFlagRet.dwFlag&BIT5 ) 
					{//电能表日历时钟
						Sec2Time( uValue.dwArry[0], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF162up->dtMeterTime, &time, TD21 );
					}
					break;
				case FT_F165://电能表开关操作次数及时间
#if(MUSER == MAR_AN_HUI)
					if(IsZbMP(p->pnArray[pnI]))
					{
						dtuUp.pAfn0CF165up = (GB28_DATA_AFN0C_F165_UP*)Data( &shBaseUp );
						GetTime( &time );
						//终端抄表时间
						GB28_DT15ToTime( &dtuUp.pAfn0CF165up->dtCBTime, &time, TD21 );
						//电能表编程次数
						if(ReadRealData(p->pnArray[pnI],FT_F27,2,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtProgNum, &uValue.dwArry[0], TD21, M_1 );
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF165up->dtProgNum,0xFF,sizeof(GB28_DATA_TYPE_10));
						}
						//最近一次编程发生时刻
						if(ReadRealData(p->pnArray[pnI],FT_F27,3,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtProgLastTm, &time, TD21 );
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF165up->dtProgLastTm,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						//尾盖次数
						if(ReadRealData(p->pnArray[pnI],FT_F165,0,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtBoardOpenNum, &uValue.dwArry[0], TD21, M_1 );
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF165up->dtBoardOpenNum,0xFF,sizeof(GB28_DATA_TYPE_10));
						}
						//最近一次尾盖打开时刻
						if(ReadRealData(p->pnArray[pnI],FT_F165,1,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtBoardLastTm, &time, TD21 );
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF165up->dtBoardLastTm,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						break;
					}
#elif(MUSER == MAR_SHAN_XI) //zhj 2015.1.24
					if((gSysCfg.byRouter&BIT0) && IsZbMP(p->pnArray[pnI]))
					{
						dtuUp.pAfn0CF165up = (GB28_DATA_AFN0C_F165_UP*)Data( &shBaseUp );
						GetTime( &time );
						//终端抄表时间
						GB28_DT15ToTime( &dtuUp.pAfn0CF165up->dtCBTime, &time, TD21 );
						//电能表编程次数
						if(ReadRealData(p->pnArray[pnI],FT_F27,2,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtProgNum, &uValue.dwArry[0], TD21, M_1 );
						}
						//最近一次编程发生时刻
						if(ReadRealData(p->pnArray[pnI],FT_F27,3,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtProgLastTm, &time, TD21 );
						}
						//尾盖次数
						if(ReadRealData(p->pnArray[pnI],FT_F165,0,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtBoardOpenNum, &uValue.dwArry[0], TD21, M_1 );
						}
						//最近一次尾盖打开时刻
						if(ReadRealData(p->pnArray[pnI],FT_F165,1,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtBoardLastTm, &time, TD21 );
						}
						//开盖次数
						if(ReadRealData(p->pnArray[pnI],FT_F165,2,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtBoardOpenNum2, &uValue.dwArry[0], TD21, M_1 );
						}
						//最近一次开盖时刻
						if(ReadRealData(p->pnArray[pnI],FT_F165,3,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtBoardLastTm2, &time, TD21 );
						}
						break;
					}
#endif
					dtuUp.pAfn0CF165up = (GB28_DATA_AFN0C_F165_UP*)Data( &shBaseUp );
					if ( BIT0 != ReadMetPrepaid( p->pnArray[pnI], 0x82, BIT0, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF165up->dtCBTime, &time, TD21 );
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],25, 0x03, uValue.dwArry );	//zhj 2014.7.21
					if(uFlagRet.dwFlag==0x03)
					{
						GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtBoardOpenNum, &uValue.dwArry[0], TD21, M_1 );
						
						Sec2Time( uValue.dwArry[1], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtBoardLastTm, &time, TD21 );
					}
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],13, 0x03, uValue.dwArry );
					if(uFlagRet.dwFlag==0x03)
					{
						GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtProgNum, &uValue.dwArry[0], TD21, M_1 );

						Sec2Time( uValue.dwArry[1], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtProgLastTm, &time, TD21 );
					}
#if(MUSER == MAR_SHAN_XI)
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],8, 0x03, uValue.dwArry );	//zhj 2014.7.21
					if(uFlagRet.dwFlag==0x03)
					{
						GB28_DT10ToDW( &dtuUp.pAfn0CF165up->dtBoardOpenNum2, &uValue.dwArry[0], TD21, M_1 );

						Sec2Time( uValue.dwArry[1], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0CF165up->dtBoardLastTm2, &time, TD21 );
					}
#endif
					break;
				case FT_F166://电能表参数修改次数及时间
#if(MUSER == MAR_AN_HUI)
					if(IsZbMP(p->pnArray[pnI]))
					{
						dtuUp.pAfn0CF166up = (GB28_DATA_AFN0C_F166_UP*)Data( &shBaseUp );
						GetTime( &time );
						//终端抄表时间
						GB28_DT15ToTime( &dtuUp.pAfn0CF166up->dtCBTime, &time, TD21 );
						//校时总次数
						if(ReadRealData(p->pnArray[pnI],FT_F166,0,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF166up->dtTmChangeNum, &uValue.dwArry[0], TD21, M_1);
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF166up->dtTmChangeNum,0xFF,sizeof(GB28_DATA_TYPE_10));
						}
						//校时前后时间
						if(ReadRealData(p->pnArray[pnI],FT_F166,1,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtBefortTm, &time, TD21);
							Sec2Time( uValue.dwArry[1], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtEndLastTm, &time, TD21);
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF166up->dtBefortTm,0xFF,sizeof(GB28_DATA_TYPE_01));
							memset((BYTE*)&dtuUp.pAfn0CF166up->dtEndLastTm,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						//时段表编程总次数 
						if(ReadRealData(p->pnArray[pnI],FT_F166,2,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF166up->dtPerdChangeNum, &uValue.dwArry[0], TD21, M_1);
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF166up->dtPerdChangeNum,0xFF,sizeof(GB28_DATA_TYPE_10));
						}
						//最近一次时段表编程时刻
						if(ReadRealData(p->pnArray[pnI],FT_F166,3,&uValue.dwArry[0],&uFlagRet.dwFlag))
						{
							Sec2Time( uValue.dwArry[0], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtPerdLastTm, &time, TD21);
						}
						else
						{
							memset((BYTE*)&dtuUp.pAfn0CF166up->dtPerdLastTm,0xFF,sizeof(GB28_DATA_TYPE_01));
						}
						break;
					}
#endif
					dtuUp.pAfn0CF166up = (GB28_DATA_AFN0C_F166_UP*)Data( &shBaseUp );
					if( MP2PubDev(p->pnArray[pnI]) < MAX_MULTIMETER_NUM )
					{//考核表
						if ( BIT2 != ReadMPOther( p->pnArray[pnI], 0, BIT2, uValue.dwArry ) )
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF166up->dtCBTime, &time, TD21 );

						uFlag.dwFlag = ReadMPOther( p->pnArray[pnI], 23, 0x1F, uValue.dwArry );
						if (uFlag.dwFlag&BIT1)
						{//校时总次数
							GB28_DT10ToDW( &dtuUp.pAfn0CF166up->dtTmChangeNum, &uValue.dwArry[1], TD21, M_1);
						}
						if(uFlag.dwFlag&BIT2)
						{//校时前时间
							Sec2Time( uValue.dwArry[2], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtBefortTm, &time, TD21);
						}
						if (uFlag.dwFlag&BIT0)
						{//校时后时间
							Sec2Time( uValue.dwArry[0], &time);
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtEndLastTm, &time, TD21);
						}
						if(uFlag.dwFlag&BIT3)
						{//时段表编程总次数
							GB28_DT10ToDW( &dtuUp.pAfn0CF166up->dtPerdChangeNum, &uValue.dwArry[3], TD21, M_1);
						}
						if (uFlag.dwFlag&BIT4)
						{//最近一次时段表编程时间
							Sec2Time( uValue.dwArry[4], &time);
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtPerdLastTm, &time, TD21);
						}
					}
					else //户表
					{
						if ( BIT0 != ReadMetPrepaid( p->pnArray[pnI], 0x83, BIT0, uValue.dwArry ) )
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF166up->dtCBTime, &time, TD21 );
						
						uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],10, 0x03, uValue.dwArry );
						if(uFlagRet.dwFlag==0x03)
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF166up->dtPerdChangeNum, &uValue.dwArry[0], TD21, M_1 );
							Sec2Time( uValue.dwArry[1], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtPerdLastTm, &time, TD21 );
						}
						uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],21, 0x07, uValue.dwArry );
						if(uFlagRet.dwFlag==0x07)
						{
							GB28_DT10ToDW( &dtuUp.pAfn0CF166up->dtTmChangeNum, &uValue.dwArry[0], TD21, M_1 );
							Sec2Time( uValue.dwArry[1], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtBefortTm, &time, TD21 );
							Sec2Time( uValue.dwArry[2], &time );
							GB28_DT01ToTime( &dtuUp.pAfn0CF166up->dtEndLastTm, &time, TD21 );
						}
					}
					break;
				case FT_F167://电能表购、用电信息
					dtuUp.pAfn0CF167up = (GB28_DATA_AFN0C_F167_UP*)Data( &shBaseUp );
					if ( BIT0 != ReadMetPrepaid( p->pnArray[pnI], 0x80, BIT0, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF167up->dtCBTime, &time, TD21 );
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],3, BIT0, uValue.dwArry );
					if (uFlagRet.dwFlag==0x01)
					{
						GB28_DT08ToDW( &dtuUp.pAfn0CF167up->dtBugNum, uValue.dwArry, TD21, M_1 );
					}

					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],4, 0x01, uValue.dwArry );
					if (uFlagRet.dwFlag==0x01)
					{
						GB28_DT14ToDW( &dtuUp.pAfn0CF167up->dtRemainMoney, uValue.dwArry, TD21 );
					}
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],5, 0x01, uValue.dwArry );
					if (uFlagRet.dwFlag==0x01)
					{
						GB28_DT14ToDW( &dtuUp.pAfn0CF167up->dtLJMoney, uValue.dwArry, TD21 );
					}
					uFlagRet.dwFlag = ReadMetPrepaid( p->pnArray[pnI],6, BIT0, uValue.dwArry );
					if (uFlagRet.dwFlag==0x01)
					{
						GB28_DT11ToDW( &dtuUp.pAfn0CF167up->dtOverkWh, uValue.dwArry, TD21, M_10 );
					}
                    break;
				case FT_F168://电能表结算信息
					dtuUp.pAfn0CF168up = (GB28_DATA_AFN0C_F168_UP*)Data( &shBaseUp );
					if ( BIT4 != ReadMPOther( p->pnArray[pnI], 0, BIT4, uValue.dwArry ) )
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF168up->dtCBTime, &time, TD21 );
					//.uValue.dwArry[0]=FL_NUM;
					//.GB28_DT08ToDW( (GB28_DATA_TYPE_08*)&dtuUp.pAfn0CF168up->wFLCnt,uValue.dwArry, TD21, M_1 );
					dtuUp.pAfn0CF168up->byFLCnt = FL_NUM;
//					uFlagRet.dwFlag = ReadMPDD( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
// 					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF168up->_byArrayStartAddr;
// 					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
//					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;
                case FT_F169://集中抄表中继路由信息
					break;
				case FT_F170://集中抄表中继路由信息数据//zs 13.8.27
					dtuUp.pAfn0CF170up = (GB28_DATA_AFN0C_F170_UP*)Data( &shBaseUp);
					pMp = pGetMP(p->pnArray[pnI]);
					dtuUp.pAfn0CF170up->byPortNo = 31;//所属终端通信端口号
					dtuUp.pAfn0CF170up->byRoutNum = pMp->Cfg.Met.tMeterWork.byRelayDeep;//中继路由级数
					dtuUp.pAfn0CF170up->byXW = 0;//载波通信抄读相位
					switch(pMp->Cfg.Met.tMeterWork.byMFlag&0x0F)
					{
					case 1:
						dtuUp.pAfn0CF170up->byXW |= BIT0;//实测相位A
						break;
					case 2:
						dtuUp.pAfn0CF170up->byXW |= BIT1;//实测相位B
						break;
					case 3:
						dtuUp.pAfn0CF170up->byXW |= BIT2;//实测相位C
						break;
					default :
						break;
					}
					switch((pMp->Cfg.Met.tMeterWork.byMFlag&0xF0)>>4)
					{
					case 1:
						dtuUp.pAfn0CF170up->byXW |= BIT4;//抄表相位A
						break;
					case 2:
						dtuUp.pAfn0CF170up->byXW |= BIT5;//抄表相位B
						break;
					case 3:
						dtuUp.pAfn0CF170up->byXW |= BIT6;//抄表相位C
						break;
					default:
						break;
					}
					dtuUp.pAfn0CF170up->bySignal = pMp->Cfg.Met.tMeterWork.byCSQ;//载波信号品质
					dtuUp.pAfn0CF170up->byCBFlag = pMp->Cfg.Met.tMeterWork.bySuccFlag;//最近一次抄表成功/失败标志
					Sec2Time(pMp->Cfg.Met.tMeterWork.dwSuccTime,&time);
					GB28_DT01ToTime(&dtuUp.pAfn0CF170up->byCBSuceTime,&time,TD21);//最近一次抄表成功时间
					Sec2Time(pMp->Cfg.Met.tMeterWork.dwFailTime,&time);
					GB28_DT01ToTime(&dtuUp.pAfn0CF170up->byCBFailTime,&time,TD21);//最近一次抄表失败时间
					dtuUp.pAfn0CF170up->byFailSumNum = pMp->Cfg.Met.tMeterWork.byFailNum;//最近连续失败累积次数
					break;
				case FT_F177: //当前组合有功电能示值（总、费率1~M）
					dtuUp.pAfn0CF177up = (GB28_DATA_AFN0C_F177_UP*)Data( &shBaseUp );
					if(gSysCfg.byRouter&BIT0 && IsZbMP(p->pnArray[pnI])) //即时抄表模式
					{
						//抄表时间
						GetTime( &time );
						GB28_DT15ToTime( &dtuUp.pAfn0CF177up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF177up->byFLCnt = FL_NUM;
						ReadRealData(p->pnArray[pnI],FT_F177,0,uValue.dwArry,&uFlagRet.dwFlag);
						dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF177up->_byArrayStartAddr;
						MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
						break;
					}
					else //定时抄表模式
					{
						if((ReadMPSumDD(p->pnArray[pnI],0x80,BIT0,uValue.dwArry))!=BIT0 )
						{//抄表时间
							GetTime( &time );
						}
						else
						{
							Sec2Time( uValue.dwArry[0], &time );
						}
						GB28_DT15ToTime( &dtuUp.pAfn0CF177up->dtCBTime, &time, TD21 );
						dtuUp.pAfn0CF177up->byFLCnt = FL_NUM;
						//正向有功
						uFlagRet.dwFlag = ReadMPSumDD( p->pnArray[pnI], 0, 0x1F, uValue.dwArry );
						if(uFlagRet.dwFlag==0x1F)
						{
							dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF177up->_byArrayStartAddr;
							MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
						}
						break;
					}
				case FT_F178: //上1结算日组合有功电能示值（总、费率1~M）
					dtuUp.pAfn0CF178up = (GB28_DATA_AFN0C_F178_UP*)Data( &shBaseUp );
					if((ReadMPSumDD(p->pnArray[pnI],0x80,BIT0,uValue.dwArry))!=BIT0 )
					{//抄表时间
						GetTime( &time );
						CalcuTimeOfLate( &time, TL_MON );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					GB28_DT15ToTime( &dtuUp.pAfn0CF178up->dtCBTime, &time, TD21 );
					dtuUp.pAfn0CF178up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPSumDD( p->pnArray[pnI], 5, 0x1F, uValue.dwArry );
					if(uFlagRet.dwFlag==0x1F)
					{
						dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0CF178up->_byArrayStartAddr;
						MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					}
					break;
				case FT_F179:
					dtuUp.pAfn0CF179up = (GB28_DATA_AFN0C_F179_UP*)Data( &shBaseUp );
					//电压越限
					uFlagRet.dwFlag = ReadMPDMHg( p->pnArray[pnI], 1 ,MTP_STA, 11, 0x7FFF, uValue.dwArry );
					MakeF27F35Up1( uFlagRet.dwFlag, &dtuUp.pAfn0CF179up->dvNowDay, uValue.dwArry );
					//电压极值
					uFlagRet.dwFlag = ReadMPDMMM( p->pnArray[pnI], 1 ,MTP_MM, 0, 0x3F,dau.mmArry );
					MakeF27F35Up2( uFlagRet.dwFlag, &dtuUp.pAfn0CF179up->dvNowDay, dau.mmArry );
					//平均电压
					uFlagRet.dwFlag = ReadMPDMHg( p->pnArray[pnI], 1 ,MTP_STA, 39, 0x07, uValue.dwArry );
					MakeF27F35Up3( uFlagRet.dwFlag, &dtuUp.pAfn0CF179up->dvNowDay, uValue.dwArry );
					break;
				case FT_F180:
					dtuUp.pAfn0CF180up = (GB28_DATA_AFN0C_F180_UP*)Data( &shBaseUp );
					GetTime( &time );
					//电压越限
					uFlagRet.dwFlag = ReadMPDMHg( p->pnArray[pnI], 0 ,MTP_STA,11, 0x7FFF, uValue.dwArry );
					MakeF27F35Up1( uFlagRet.dwFlag, &dtuUp.pAfn0CF180up->dvNowMon, uValue.dwArry );
					//电压极值
					uFlagRet.dwFlag = ReadMPDMMM( p->pnArray[pnI], 0 ,MTP_MM, 0, 0x3F,dau.mmArry );
					MakeF27F35Up2( uFlagRet.dwFlag, &dtuUp.pAfn0CF180up->dvNowMon, dau.mmArry );
					//平均电压
					uFlagRet.dwFlag = ReadMPDMHg( p->pnArray[pnI], 0 ,MTP_STA,39, 0x07, uValue.dwArry );
					MakeF27F35Up3( uFlagRet.dwFlag, &dtuUp.pAfn0CF180up->dvNowMon, uValue.dwArry );
					break;
					
#if(GB2008_DEFINE_EX == BEI_JING_EX)//载波（无线）从节点数量
				case FT_F171:					
					dtuUp.pAfn0CF171up = (GB28_DATA_AFN0C_F171_UP*)Data( &shBaseUp);
					dtuUp.pAfn0CF171up->wIDNum = pRouterInfo->wIDNum;
					dtuUp.pAfn0CF171up->wMaxIDNum = pRouterInfo->wMaxIDNum;
					break;
				case FT_F172:
					dtuUp.pAfn0CF172up = (GB28_DATA_AFN0C_F172_UP*)Data( &shBaseUp);
					dtuUp.pAfn0CF172up->wIDNum = pRouterInfo->wIDNum;
                    dtuUp.pAfn0CF172up->byNum = 0;
					dutUpArry.pAfn0CF172Arry = (GB28_DATA_AFN0C_F172_UP_ARRAY*)&dtuUp.pAfn0CF172up->_byAddr;
					for(wInd=MP_STARTNO;wInd<MAX_MP_NUM;wInd++)
					{
						pMp = pGetMP(wInd);
						if(pMp == NULL || pMp->byValid == 0)
							continue;						
						if(pMp->byType == MP_SAMPLE)
							continue;
						if(pMp->Cfg.Met.byPortNo != PORT_ZB)
							continue;
						GB28_DT12ToDWW( &dutUpArry.pAfn0CF172Arry->Addr, &pMp->Cfg.Met.dwAddr, &pMp->Cfg.Met.wAddrEx, TD21 );
                        dutUpArry.pAfn0CF172Arry->wInfo = (BYTE)(pMp->Cfg.Met.tMeterWork.byRelayDeep);
						dutUpArry.pAfn0CF172Arry++;
                        dtuUp.pAfn0CF172up->byNum++;
						if(dtuUp.pAfn0CF172up->byNum > MAX_F172_NUM)
						{
							MoveNext( &shBaseUp, AT_AFN_0C, FnArray[FnI] );
							AddEC( pAfnBaseDwn, &shBaseUp );
							AddTp( pAfnBaseDwn, &shBaseUp );
							Add(  &shBaseUp , ATE_TAIL, FT_NUL );
							//使用下一个缓冲区重新组帧
							_SmockWrite(  &afnBaseUp, &shBaseUp,  FO_MID);
							MoveFirst(  &shBaseUp  );
							AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], p->pnArray[pnI], GetAfn0CupSize(&shBaseUp, FnArray[FnI], 1,0 ) );
							MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
							Add( &shBaseUp, AT_AFN_0C, FnArray[FnI] );
							dtuUp.pAfn0CF172up = (GB28_DATA_AFN0C_F172_UP*)Data( &shBaseUp);
							dtuUp.pAfn0CF172up->wIDNum = pRouterInfo->wIDNum;
							dtuUp.pAfn0CF172up->byNum = 0;
							dutUpArry.pAfn0CF172Arry = (GB28_DATA_AFN0C_F172_UP_ARRAY*)&dtuUp.pAfn0CF172up->_byAddr;
						}
					}
					break;
				case FT_F176:
					dtuUp.pAfn0CF176up = (GB28_DATA_AFN0C_F176_UP*)Data( &shBaseUp);  
					pMp = pGetMP(p->pnArray[pnI]);
                    if(pMp == NULL || pMp->byValid == 0)
						break;
					dtuUp.pAfn0CF176up->byPortNo = (pMp->Cfg.Met.byPortNo==PORT_ZB)?31:(pMp->Cfg.Met.byPortNo+1);
					dtuUp.pAfn0CF176up->byNum = 1; 
                    dtuUp.pAfn0CF176up->byRoutNo = 0;
					dutUpArry.pAfn0CF176Arry = (GB28_DATA_AFN0C_F176_UP_ARRAY*)&dtuUp.pAfn0CF176up->_byAddr;
					for(wInd=0;wInd<min(pMp->Cfg.Met.tMeterWork.byRelayDeep,8);wInd++)
					{
						pMp2 = pGetMP((WORD)(pMp->Cfg.Met.tMeterWork.byRelayAddr[0][wInd]-1));
						if(pMp2 == NULL || pMp2->byValid == 0)
							continue;
						GB28_DT12ToDWW( &dutUpArry.pAfn0CF176Arry->Addr, &pMp2->Cfg.Met.dwAddr, &pMp2->Cfg.Met.wAddrEx, TD21 );
						dutUpArry.pAfn0CF176Arry++;
						dtuUp.pAfn0CF176up->byRoutNo++;
					}
					dutUpArry.pAfn0CF176Arry->Addr.by1 = 30;//信任度
					break;
/*				case FT_F177:
					dtuUp.pAfn0CF177up = (GB28_DATA_AFN0C_F177_UP*)Data( &shBaseUp);
                    dtuUp.pAfn0CF177up->Address.by1 = pRouterInfo->szMainNet[5];
                    dtuUp.pAfn0CF177up->Address.by2 = pRouterInfo->szMainNet[4];
                    dtuUp.pAfn0CF177up->Address.by3 = pRouterInfo->szMainNet[3];
                    dtuUp.pAfn0CF177up->Address.by4 = pRouterInfo->szMainNet[2];                    
                    dtuUp.pAfn0CF177up->Address.by5 = pRouterInfo->szMainNet[1];
                    dtuUp.pAfn0CF177up->Address.by6 = pRouterInfo->szMainNet[0];					
//					memcpy(&dtuUp.pAfn0CF177up->Address,pRouterInfo->szMainNet,sizeof(GB28_DATA_TYPE_12));
					memcpy (dtuUp.pAfn0CF177up->RouDemo,pRouterInfo->szFactory,sizeof(dtuUp.pAfn0CF177up->RouDemo));
					memcpy (dtuUp.pAfn0CF177up->RouChip,pRouterInfo->szChip,sizeof(dtuUp.pAfn0CF177up->RouChip));
					dtuUp.pAfn0CF177up->VerTime.byYear=Bin2Bcd ((BYTE)((pRouterInfo->szPrgTime[2]-48)*10+(pRouterInfo->szPrgTime[3]-48)));
					dtuUp.pAfn0CF177up->VerTime.byMon=Bin2Bcd ((BYTE)((pRouterInfo->szPrgTime[5]-48)*10+(pRouterInfo->szPrgTime[6]-48)));
					dtuUp.pAfn0CF177up->VerTime.byDay=Bin2Bcd ((BYTE)((pRouterInfo->szPrgTime[8]-48)*10+(pRouterInfo->szPrgTime[9]-48)));
					dtuUp.pAfn0CF177up->Ver2=Bin2Bcd ((BYTE)((pRouterInfo->szVer[0]-48)*10+(pRouterInfo->szVer[1]-48)));
					dtuUp.pAfn0CF177up->Ver1=Bin2Bcd ((BYTE)((pRouterInfo->szVer[2]-48)*10+(pRouterInfo->szVer[3]-48)));
					break;*/
				case FT_F208:
                    dtuUp.pAfn0CF208up = (GB28_DATA_AFN0C_F208_UP*)Data(&shBaseUp);
					dtuUp.pAfn0CF208up->byReason = 0;
					dtuUp.pAfn0CF208up->byFlag = 0x55;
		            Sec2Time(pRouterInfo->dwNetBuildSTime,&time);
					GB28_DT15ToTime(&dtuUp.pAfn0CF208up->dtStartTM ,&time,TD21);
					dtuUp.pAfn0CF208up->byCycle = 1;
					dtuUp.pAfn0CF208up->wNum = pRouterInfo->wIDNum;
					dtuUp.pAfn0CF208up->wSucNum = pRouterInfo->wNetnum;
					dtuUp.pAfn0CF208up->wFlag = 0;
		            Sec2Time(pRouterInfo->dwNetBuildETime,&time);
					GB28_DT15ToTime(&dtuUp.pAfn0CF208up->dtEndTM ,&time,TD21);					
					dtuUp.pAfn0CF208up->byTotalCycle = 1;
					dtuUp.pAfn0CF208up->wBak = 0;
					break;
#endif
#if(MUSER == MAR_JIANG_SU)//zs修改2012.7.15
				case FT_F186:					
					dtuUp.pAfn0CF186up = (GB28_DATA_AFN0C_F186_UP*)Data( &shBaseUp);
					memcpy (dtuUp.pAfn0CF186up->RouDemo,pRInfo->szFactory,sizeof(dtuUp.pAfn0CF186up->RouDemo));
					memcpy (dtuUp.pAfn0CF186up->RouChip,pRInfo->szChip,sizeof(dtuUp.pAfn0CF186up->RouChip));
					dtuUp.pAfn0CF186up->VerTime.byYear=Bin2Bcd ((BYTE)((pRInfo->szPrgTime[2]-48)*10+(pRInfo->szPrgTime[3]-48)));
					dtuUp.pAfn0CF186up->VerTime.byMon=Bin2Bcd ((BYTE)((pRInfo->szPrgTime[5]-48)*10+(pRInfo->szPrgTime[6]-48)));
					dtuUp.pAfn0CF186up->VerTime.byDay=Bin2Bcd ((BYTE)((pRInfo->szPrgTime[8]-48)*10+(pRInfo->szPrgTime[9]-48)));
					dtuUp.pAfn0CF186up->Ver2=Bin2Bcd ((BYTE)((pRInfo->szVer[0]-48)*10+(pRInfo->szVer[1]-48)));
					dtuUp.pAfn0CF186up->Ver1=Bin2Bcd ((BYTE)((pRInfo->szVer[2]-48)*10+(pRInfo->szVer[3]-48)));
					break;
#endif
#if(FUNC_POWERDWNCHK)//zdzh
				case FT_F245:
					dtuUp.pAfn0CF245up = (GB28_DATA_AFN0C_F245_UP*)Data( &shBaseUp );
					dutUpArry.pAfn0CF245Arry = (GB28_DATA_AFN0C_F245_UP_ARRAY*)&dtuUp.pAfn0CF245up->byArryStartAddr;
					dtuUp.pAfn0CF245up->byERCTypeCnt = 0;
					wInd = 0;
					ReadEventCount( dwERCFlag, uValue.byArry );
					for( wInd2=0; wInd2<64; wInd2++ )
					{
						if( dwERCFlag[wInd2/32]&(1<<wInd2%32) )
						{
							dutUpArry.pAfn0CF245Arry[wInd].byERC = wInd2+1;
							dutUpArry.pAfn0CF245Arry[wInd].byCnt = (BYTE)uValue.byArry[wInd2];
							dtuUp.pAfn0CF245up->byERCTypeCnt++;
							wInd++;
						}
					}
					break;
				case FT_F246:
					dtuUp.pAfn0CF246up = (GB28_DATA_AFN0C_F246_UP*)Data( &shBaseUp );
					mpReadDTData(p->pnArray[pnI],&uValue.PWOffRec);
					if(uValue.PWOffRec.wFlag)
						GB28_DT10ToDW( &dtuUp.pAfn0CF246up->dtCnt, &uValue.PWOffRec.dwCnt, TD21, M_1 );
					dtuDTUp.pDT15 = (GB28_DATA_TYPE_15*)&dtuUp.pAfn0CF246up->byArrayAddress;
					for( wInd=0; wInd<MAX_TD_METER; wInd++ )
					{
						if( uValue.PWOffRec.wFlag & (1<<wInd))
						{
							GB28_DT15ToDW( dtuDTUp.pDT15, &uValue.PWOffRec.dwTDTm[wInd], TD21 );
							dtuDTUp.pDT15++;
							GB28_DT15ToDW( dtuDTUp.pDT15, &uValue.PWOffRec.dwSDTm[wInd], TD21 );
							dtuDTUp.pDT15++;
						}
						else
							dtuDTUp.pDT15	+= 2;
					}
					break;
				case FT_F247:
			#if 0  //.......		
					dtuUp.pAfn0CF247up = (GB28_DATA_AFN0C_F247_UP*)Data( &shBaseUp );
					if((Var.wVolt_Bat>=BAT_V_LOW)&&(Var.wVolt_Bat<=MAX_BATV))
						dtuUp.pAfn0CF247up->byBattState = 0x01;
					else
						dtuUp.pAfn0CF247up->byBattState = 0x00;
			#endif
					break;
#endif
#if(MUSER == MAR_ZHE_JIANG)
				case FT_F249:
					dtuUp.pAfn0CF249up = (GB28_DATA_AFN0C_F249_UP*)Data( &shBaseUp );
					//..sys_DSTimeRecRead(pnArray[pnI],uValue.dwArry);
					if(readTmRecord(p->pnArray[pnI],0,uValue.dwArry))
					{
						GB28_DT15ToDW( &dtuUp.pAfn0CF249up->dtDSRecTime, &uValue.dwArry[0], TD21 );
						dtuUp.pAfn0CF249up->wDSErrBefore = (WORD)uValue.dwArry[1];
						dtuUp.pAfn0CF249up->wDSErrAfter = (WORD)uValue.dwArry[2];
						dtuUp.pAfn0CF249up->byDSTimeResult = (BYTE)uValue.dwArry[3];
					}
					break;
				case FT_F250:
					dtuUp.pAfn0CF250up = (GB28_DATA_AFN0C_F250_UP*)Data( &shBaseUp );
					dutUpArry.pAfn0CF250Arry = (GB28_DATA_AFN0C_F250_UP_ARRAY*)&dtuUp.pAfn0CF250up->byDSTJArrayAddress;
					dtuUp.pAfn0CF250up->dtDSCnt = 0;
					//..读取电能表对时次数n
					dtuUp.pAfn0CF250up->dtDSCnt = readTmRecordTimes(p->pnArray[pnI]);
					for( wInd=0; wInd<dtuUp.pAfn0CF250up->dtDSCnt; wInd++ )
					{
						if(readTmRecord(p->pnArray[pnI],wInd,uValue.dwArry))
						{
							GB28_DT15ToDW( &dutUpArry.pAfn0CF250Arry->dtDSRecTime, &uValue.dwArry[0], TD21 );
							dutUpArry.pAfn0CF250Arry->wDSErrBefore = (WORD)uValue.dwArry[1];
							dutUpArry.pAfn0CF250Arry->wDSErrAfter = (WORD)uValue.dwArry[2];
							dutUpArry.pAfn0CF250Arry->byDSTimeResult = (BYTE)uValue.dwArry[3];
							dutUpArry.pAfn0CF250Arry++;
						}
					}
					break;
#endif
#if(MUSER == MAR_HU_BEI)
                case FT_F801://湖北抄读所有表正向有功电能示值
					dtuUp.pAfn0CF801up = (GB28_DATA_AFN0C_F801_UP*)Data( &shBaseUp );
					pMet_Cfg = (GB28_MET_CFG*)&dtuUp.pAfn0CF801up->_byArrayStartAddr;
					pMp = GetNextValidMp(MP_STARTNO-1);
					Make0CFirstFrm( &cfs );
					for ( wInd3=0; wInd3<cfs.byMaxFrm; ++wInd3 )
					{
						for ( wInd=0; wInd<dtuUp.pAfn0CF801up->byNum; ++wInd )
						{	//正向有功
 							if(!mpReadFreshTime(pMp->Cfg.Met.wNo,MTP_CI,0,uValue.dwArry))
 							{//抄表时间
								bValid = FALSE;
 								GetTime( &time );
 							}
 							else
 							{
								if(uValue.dwArry[0] != 0)
								{
									bValid = TRUE;
 									Sec2Time( uValue.dwArry[0], &time );				
									GB28_DT15ToTime( &dtuUp.pAfn0CF801up->dtCBTime, &time, TD21 );
								}
 							}

 							uFlagRet.dwFlag = ReadMPDD( pMp->Cfg.Met.wNo, 0, 0x1F, uValue.dwArry );	
                            pMet_Cfg->wMPNo = AddPn(pMp->Cfg.Met.wNo);
							if(bValid)
							{
								pMet_Cfg->dwAddr.by1 = LLBYTE(pMp->Cfg.Met.dwAddr);
								pMet_Cfg->dwAddr.by2 = LHBYTE(pMp->Cfg.Met.dwAddr);
								pMet_Cfg->dwAddr.by3 = HLBYTE(pMp->Cfg.Met.dwAddr);
								pMet_Cfg->dwAddr.by4 = HHBYTE(pMp->Cfg.Met.dwAddr);
								pMet_Cfg->dwAddr.by5 = LOBYTE(pMp->Cfg.Met.wAddrEx);
								pMet_Cfg->dwAddr.by6 = HIBYTE(pMp->Cfg.Met.wAddrEx);
							}
                            bValid = FALSE;
							pMet_Cfg->byFL = FL_NUM;
							dtuDTUp.pDT14 = (GB28_DATA_TYPE_14 *)&pMet_Cfg->byStartAddr;

							MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
							pMp = GetNextValidMp(pMp->Cfg.Met.wNo);	
							if(pMp == NULLP)
								break;
                            pMet_Cfg = (GB28_MET_CFG*)dtuDTUp.pDT14;
						}
						if ( !Make0CNextFrm( &cfs ) )
						{
							break;
						}
					    pMet_Cfg = (GB28_MET_CFG*)&dtuUp.pAfn0CF801up->_byArrayStartAddr;
					}
					break;
#endif
				default:
					MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Trace( "未知Fn处理, DealAfn0C F%d", FnArray[FnI] );
					goto ENDWHILE;
				}//switch
				MoveNext( &shBaseUp, AT_AFN_0C, FnArray[FnI] );
				if( ( !MoveNext( &shBaseDwn, AT_AFN_0C, FnArray[FnI] ) ) || (p->byTransCnt >= MAX_TRANS_NUM) )
				{
					goto ENDWHILE;
				}
			}//for ( FnI=0; FnI<FnCnt; ++FnI )
		}//for ( pnI=0; pnI<pnCnt; ++pnI )
	} while ( HaveData( &shBaseDwn ) );
ENDWHILE:	
	//此时结构为：帧头|数据单元标识|数据单元|数据单元标识|数据单元|...
	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
	if (byTaskNo)
	{//
		Task1LastWrite( byTaskNo, &shBaseUp._pFullFrame->pFrame->Head.byStart_1, GetFrameSize(&afnBaseUp) );
	}
}

/////////////////////////////////////////////////////////////////
//	函 数 名 : MPHaveFrz
//	函数功能 : 判断测量点是否有此FN的冻结
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月8日
//	返 回 值 : 没有返回0xFF;否则返回冻结密度
//	参数说明 :	WORD wMPNo 测量点号
//				Fn_TYPE fn 冻结标识
///////////////////////////////////////////////////////////////
BYTE MPHaveFrz( WORD wMPNo, Fn_TYPE fn )
{
WORD wNo=MP2PubDev(wMPNo);
if(wNo < MAX_MULTIMETER_NUM)
{
  return 1;
}
else
{
  return 3;
}
}
//
void GetMPHourFreeze( WORD byMPNo, Fn_TYPE fn, DATA_TYPE_AFN0C_UNION_UP *pDtuUp )
{
	BYTE byFrzDen; //冻结密度
	WORD wInd, byStep, byCnt;
	DATA_TYPE_DT_UNION dtuDTUp;
	FLAG_UNION uFlagRet; //返回标志参数
	FLAG_ARRAY_UNION uValue;
	TTime time;
/*
#if( GB2008_DEFINE_EX == BEI_JING_EX )
	BYTE wInd2=0, byJ=0, byStart=0;
#endif*/
	
	memset(&uValue,0,sizeof(FLAG_ARRAY_UNION));
	CHECKPTR0( pDtuUp );
	byFrzDen = MPHaveFrz( byMPNo, fn );
	if ( byFrzDen == 0xFF || byFrzDen == 0 )
	{//出错或不冻结
		pDtuUp->pAfn0CF89up->tdHour.byTm = 0;
/*#	if(CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG)*/
		pDtuUp->pAfn0CF89up->tdHour.byDen = 0;
/*#	endif*/
/*
#if( GB2008_DEFINE_EX == BEI_JING_EX )
		switch( fn )
		{
		case FT_F85://小时冻结正向有功费率电能量示值
		case FT_F86://小时冻结正向无功费率电能量示值
		case FT_F87://小时冻结反向有功费率电能量示值
		case FT_F88://小时冻结反向无功费率电能量示值
			pDtuUp->pAfn0CF88up->byFLCnt	= 0;
			break;
		}
#endif*/
		return;
	}
	//15分冻结，15 30 45 0
	uValue.dwArry[10] = indw(MREG_Y2KSECS);
	uValue.dwArry[10] -= 3600;//减1小时
	Sec2Time( uValue.dwArry[10], &time );
	time.Min = 0; time.Sec = 0; time.wMSec = 0;
	//F89之后到F121都是以typedef F89,所以在使用pAfn0CF89up不会出现问题，除非结构定义修改。
	pDtuUp->pAfn0CF89up->tdHour.byTm = Bin2Bcd( time.Hour );
	//由于冻结密度采用的是2类数据的Fn,1类数据和其相差8 -- zhj 2014.8.14
	pDtuUp->pAfn0CF89up->tdHour.byDen = mp_GDWGetFnFrzDen(byMPNo,(BYTE)(fn-8));//.byFrzDen;

	byStep = GetFreezePointStep( byFrzDen );
	byCnt = GetFreezePointCnt( byFrzDen );
	switch( fn )
	{
	default://.
		break;
	case FT_F89://小时冻结有功功率 测量点号
	case FT_F90://A小时冻结有功功率 测量点号
	case FT_F91://B小时冻结有功功率 测量点号
	case FT_F92://C小时冻结有功功率 测量点号
	case FT_F93://小时冻结无功功率 测量点号
	case FT_F94://A小时冻结无功功率 测量点号
	case FT_F95://B小时冻结无功功率 测量点号
	case FT_F96://C小时冻结无功功率 测量点号
		dtuDTUp.pDT09 = (GB28_DATA_TYPE_09*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHYC( byMPNo, &time, (fn-FT_F89+6), BIT0, uValue.nArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT09ToLong( dtuDTUp.pDT09, (long*)&uValue.nArry[0], TD21, M_1 );
			}
			++dtuDTUp.pDT09;
		}
		break;
	case FT_F97://小时冻结A 相电压
	case FT_F98://小时冻结B 相电压
	case FT_F99://小时冻结C 相电压
		dtuDTUp.pDT07 = (GB28_DATA_TYPE_07*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHYC( byMPNo, &time, (fn-FT_F97), BIT0, uValue.nArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT07ToDW( dtuDTUp.pDT07, (DWORD*)&uValue.nArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT07;
		}
		break;
	case FT_F100://小时冻结A 相电流
	case FT_F101://小时冻结B 相电流
	case FT_F102://小时冻结C 相电流
//#if(CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG)
		dtuDTUp.pDT25 = (GB28_DATA_TYPE_25*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHYC( byMPNo, &time, (fn-FT_F100+3), BIT0, uValue.nArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT25ToLong( dtuDTUp.pDT25, (long*)&uValue.nArry[0], TD21, M_1 );
			}
			++dtuDTUp.pDT25;
		}
/*
#else
		dtuDTUp.pDT06 = (GB28_DATA_TYPE_06*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHYC( byMPNo, &time, (fn-FT_F100+3), BIT0, uValue.nArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT06ToLong( dtuDTUp.pDT06, (long*)&uValue.nArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT06;
		}
#endif*/
		break;
	case FT_F103://小时冻结零序电流
//#if(CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG)
		dtuDTUp.pDT25 = (GB28_DATA_TYPE_25*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHYC( byMPNo, &time, 18, BIT0, uValue.nArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT25ToLong( dtuDTUp.pDT25, (long*)&uValue.nArry[0], TD21, M_1 );
			}
			++dtuDTUp.pDT25;
		}
/*
#else
		dtuDTUp.pDT06 = (GB28_DATA_TYPE_06*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHYC( byMPNo, &time, 18, BIT0, uValue.nArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT06ToLong( dtuDTUp.pDT06, (long*)&uValue.nArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT06;
		}
#endif*/
		break;
	case FT_F105://小时冻结正向有功总电能量
		dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPStepCI( byMPNo, &time, 0, BIT0, byStep, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT13;
		}
		break;
	case FT_F106://小时冻结正向无功总电能量
		dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPStepCI( byMPNo, &time, 10, BIT0, byStep, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT13;
		}
		break;
	case FT_F107://小时冻结反向有功总电能量
		dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPStepCI( byMPNo, &time, 5, BIT0, byStep, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT13;
		}
		break;
	case FT_F108://小时冻结反向无功总电能量
		dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPStepCI( byMPNo, &time, 15, BIT0, byStep, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT13;
		}
		break;
	case FT_F109://小时冻结正向有功总电能量示值
		dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHCI( byMPNo, &time, 0, BIT0, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT11;
		}
		break;
	case FT_F110://小时冻结正向无功总电能量示值
		dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHCI( byMPNo, &time, 10, BIT0, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT11;
		}
		break;
	case FT_F111://小时冻结反向有功总电能量示值
		dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHCI( byMPNo, &time, 5, BIT0, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT11;
		}
		break;
	case FT_F112://小时冻结反向无功总电能量示值
		dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHCI( byMPNo, &time, 15, BIT0, uValue.dwArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT11;
		}
		break;
	case FT_F113://小时冻结总功率因数
	case FT_F114://小时冻结A 相功率因数
	case FT_F115://小时冻结B 相功率因数
	case FT_F116://小时冻结C 相功率因数
		dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&pDtuUp->pAfn0CF89up->_byArrayStartAddr;
		for ( wInd=0; wInd<byCnt; ++wInd )
		{
			GetCurveNextPoint( &time, byStep, 1 );
			uFlagRet.dwFlag = ReadMPHYC( byMPNo, &time, (fn-FT_F113+14), BIT0, uValue.nArry );
			if ( uFlagRet.dwFlag&BIT0 )
			{
				GB28_DT05ToLong( dtuDTUp.pDT05, (long*)&uValue.nArry[0], TD21, M_10 );
			}
			++dtuDTUp.pDT05;
		}
		break;
	}
}

BOOL Afn0CpnIsValid( Fn_TYPE ft, WORD pn )
{
	if ( (ft>=FT_F17&&ft<=FT_F24) 
		|| (ft>=FT_F81&&ft<=FT_F84)
		) 
	{//总加组号
		return grp_IsValid( (BYTE)pn );
	}
	else if ((ft>=FT_F25&&ft<=FT_F27) 
//#if(CUR_RULE==DLT698_41_200X||CUR_RULE==DLT698_BPG)
		|| (ft>=FT_F28&&ft<=FT_F32)
//#endif
		|| (ft>=FT_F33&&ft<=FT_F49)
		|| (ft>=FT_F57&&ft<=FT_F58)
#if(MAX_CAP_NUM)
		|| (ft>=FT_F65&&ft<=FT_F67)
#endif//#if(MAX_CAP_NUM)
		|| (ft>=FT_F89&&ft<=FT_F103)
		|| (ft>=FT_F105&&ft<=FT_F116)
		|| (ft>=FT_F129&&ft<=FT_F152)
		|| (ft>=FT_F161&&ft<=FT_F170)
		|| (ft>=FT_F177&&ft<=FT_F180)
#if FUNC_POWERDWNCHK//zdzh
		|| (ft==FT_F246)
#endif
#if(MUSER==MAR_ZHE_JIANG)
		||(ft==FT_F249)
		||(ft==FT_F250)
#endif
	)
	{//测量点
#if(MUSER == MAR_ZHE_JIANG)
		if(((ft==FT_F249)
		||(ft==FT_F250))&&(pn==0))
		return pn==0;//p0
#endif
		return mp_IsValid( pn );
	}
	else if (ft==FT_F121||ft==FT_F73)
	{//直流模拟量点号
		return (sys_GetAnalogValid() & ( 1<<(BYTE)(pn-1) ));		
	}
#if(MUSER == MAR_HU_BEI)
	else if (ft==FT_F801)	
	{
		return pn == 0xFFFF;
	}
#endif
#if(GB2008_DEFINE_EX == BEI_JING_EX)
	else if(ft==FT_F177)
	{
		if(pn == 0)
			return pn == 0;
		return mp_IsValid( pn );
	}
#endif
	return pn==0; //p0
}
void GetEventFlag( BYTE *pBuf )
{
	TGBEvent2 Event;
	DWORD dwNo;
	DWORD byOffset1,byOffset2;

	memset(pBuf,0,8);
	for( dwNo=0; dwNo<256; ++dwNo ) 
	{
		if ( !ReadHisEvent( 0, (BYTE)dwNo, &Event ) )
		{
			break;
		}
		byOffset1	= (ERC_VALUE(Event.byERC)-1)/8;
		byOffset2	= (ERC_VALUE(Event.byERC)-1)%8;
		pBuf[byOffset1] |= 1<<byOffset2;
	}
	for( dwNo=0; dwNo<256; ++dwNo )
	{
		if ( !ReadHisEvent( 1, (BYTE)dwNo, &Event ) )
		{
			break;
		}
		byOffset1	= (ERC_VALUE(Event.byERC)-1)/8;
		byOffset2	= (ERC_VALUE(Event.byERC)-1)%8;
		pBuf[byOffset1] |= 1<<byOffset2;
	}
}
#if(MUSER == MAR_HU_BEI)
void Make0CFirstFrm(DATA_0CFRM_STRT *pcfs  )
{
WORD byWantPtNum;
BYTE byFirstEnter = 1;
WORD wNum = GetAllMeterSum();
    
	CHECKPTR0(pcfs);
	byWantPtNum = GetAllMeterSum();
	pcfs->byCurFrm = 0;
	pcfs->byMaxFrm = 1;
	while ( byWantPtNum != 0 )
	{
		if( GB28BufIsEnough( pcfs->pShBaseUp, GetAfn0CupSize(pcfs->pShBaseUp, pcfs->Fn, 1 ,wNum) ) )
		{//如果空间够了，退出
			break;
		}
		if (byFirstEnter)
		{//第一次进入此Fn且前面还有Fn，空间不足则重新组帧，不进行点数修改
			byFirstEnter = 0;
			if ( !IsFirstFn(pcfs->pShBaseUp) )
			{//前面还有Fn
				//结束重新组帧
				MovePrev( pcfs->pShBaseUp, ATE_UNIT_ID, FT_NUL );
				AddEC( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
				AddTp( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
				Add(  pcfs->pShBaseUp , ATE_TAIL, FT_NUL );
				//使用下一个缓冲区重新组帧
				_SmockWrite(  pcfs->pAfnBaseUp, pcfs->pShBaseUp, FO_MID );
				MoveFirst(  pcfs->pShBaseUp  );
				AddUnitID( pcfs->pAfnBaseDwn, pcfs->pShBaseUp, pcfs->Fn, pcfs->pn, 0 );//不判断长度
				MoveNext( pcfs->pShBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( pcfs->pShBaseUp, AT_AFN_0C, pcfs->Fn );
				continue;
			}
		}
		++pcfs->byMaxFrm; 
		wNum = byWantPtNum/pcfs->byMaxFrm + (byWantPtNum%pcfs->byMaxFrm);
	}
	pcfs->byCurPointNum = byWantPtNum/pcfs->byMaxFrm;
	pcfs->byLstPointNum = byWantPtNum-(byWantPtNum/pcfs->byMaxFrm*(pcfs->byMaxFrm-1) );
	if (pcfs->byMaxFrm == 1)
	{//一帧
		pcfs->pDTUup->pAfn0CF801up->byNum = pcfs->byLstPointNum;
	}
	else
	{
		pcfs->pDTUup->pAfn0CF801up->byNum = pcfs->byCurPointNum;
	}
}
//返回 TRUE-有下一帧， FALSE-最后一帧
BOOL Make0CNextFrm( DATA_0CFRM_STRT *pcfs  )
{
	CHECKPTR(pcfs, FALSE);
	if ( pcfs->byCurFrm >=pcfs->byMaxFrm-1 )
	{//最后一帧，由外部处理帧尾（与只有一帧相同）
		return FALSE;
	}
	++pcfs->byCurFrm;
	MoveNext( pcfs->pShBaseUp, AT_AFN_0C, pcfs->Fn );
	//结束组帧
	AddEC( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
	AddTp( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
	Add(  pcfs->pShBaseUp , ATE_TAIL, FT_NUL );
	//使用下一个缓冲区重新组帧
	_SmockWrite(  pcfs->pAfnBaseUp, pcfs->pShBaseUp, FO_MID );
	MoveFirst(  pcfs->pShBaseUp  );
	AddUnitID( pcfs->pAfnBaseDwn, pcfs->pShBaseUp, pcfs->Fn, pcfs->pn, 0 );//不判断长度
	MoveNext( pcfs->pShBaseUp, ATE_UNIT_ID, FT_NUL );
	Add( pcfs->pShBaseUp, AT_AFN_0C, pcfs->Fn );

	//上行帧曲线第一个结构为GB28_Td_c，不同的需特殊处理
	pcfs->pDTUup->pAfn0CF801up = (GB28_DATA_AFN0C_F801_UP*)Data( pcfs->pShBaseUp );
	memset( &pcfs->pDTUup->pAfn0CF801up->dtCBTime, GB28_NO_DATA, sizeof(GB28_DATA_TYPE_15) );
	if ( pcfs->byCurFrm >=pcfs->byMaxFrm-1 )
	{//最后一帧，由外部处理帧尾（与只有一帧相同）
		pcfs->pDTUup->pAfn0CF801up->byNum = pcfs->byLstPointNum;
	}
	else
	{
		pcfs->pDTUup->pAfn0CF801up->byNum = pcfs->byCurPointNum;
	}
	return TRUE;
}
#endif

typedef struct
{
	WORD  wFn;
	WORD  w97DI;
	DWORD dw07DI;
}TDI;

const TDI DI[] = 
{
	{129,   0x901F , 0x0001FF00},//正向有功
	{130,   0x911F , 0x0003FF00},//正向无功	
	{131,   0x902F , 0x0002FF00},//反向有功		
	{132,   0x912F , 0x0004FF00},//反向无功	
	{133,   0x913F , 0x0005FF00},//1无功	
	{134,   0x915F , 0x0006FF00},//2无功
	{135,   0x916F , 0x0007FF00},//3无功
	{136,   0x914F , 0x0008FF00},//4无功
	{145,   0xA01F , 0x0101FF00},//当月正向有功最大需量及发生时间
	{147,   0xA02F , 0x0102FF00},//当月反向有功最大需量及发生时间	
	{25,    0xB630 , 0x0203ff00},//有功功率	
	{25,    0xB640 , 0x0204ff00},//无功功率	
	{25,    0xB650 , 0x0206ff00},//功率因数	
	{25,    0xB611 , 0x0201ff00},//电压(用于电压监测)	
	{25,    0xB621 , 0x0202ff00},//三相电流	
	{25,    NULLP  , 0x02800001},//零序电流	
	{25,    NULLP  , 0x0205ff00},//视在功率	
	{177,   NULLP,   0x0000FF00},//组合有功
	{27,	0xc010,	 0x04000101},//日期
	{27,	0xc011,	 0x04000102},//时间
	{27,	0xB220,	 0x03300000},//编程总次数
	{27,	0xB221,	 0x03300001},//最近一次编程时间
	{161,   NULLP,   0x04000503},//运行状态字3（BIT4继电器状态）
	{161,   0xB680,	 0x1E000101},//最近一次合闸发生时刻
	{161,   0xB670,	 0x1D000101},//最近一次跳闸发生时刻
	{165,   NULLP,	 0x03300E00},//尾盖打开次数 zhj 2015.1.24
	{165,   NULLP,	 0x03300E01},//最近一次尾盖打开发生时刻
#if(MUSER == MAR_SHAN_XI) 
	{165,   NULLP,	 0x03300D00},//开盖次数     zhj 2015.1.24
	{165,   NULLP,	 0x03300D01},//最近一次开盖发生时刻
#endif
	{166,   0xB240,	 0x03300400},//校时次数
	{166,   0xB241,	 0x03300401},//最近一次校时前后时刻
	{166,   0xB250,	 0x03300500},//时段编程次数
	{166,   0xB251,	 0x03300501},//最近一次时段编程发生时刻
};

DWORD GetDI(WORD wFn,BYTE byItem,BOOL bRc)
{
BYTE byNo,byInd=0;

    for(byNo=0;byNo<ArraySize(DI);byNo++)
	{
		if(wFn == DI[byNo].wFn)
		{
			if(byInd == byItem)
			{
				if(bRc)
					return DI[byNo].dw07DI;
				else
					return DI[byNo].w97DI;
			}
			byInd ++;
		}
	}
	return 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadRealData
//	函数功能 : 读实时数据
//	处理过程 : 
//	备    注 : 用于点抄方式召测1类数据
//	作    者 : 
//	时    间 : 2011年1月7日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,WORD wFn,BYTE byItem, -Fn下的分项
//				HPARA hPara,DWORD *pdwFlag
///////////////////////////////////////////////////////////////
BOOL ReadRealData(WORD wMPNo,WORD wFn,BYTE byItem,HPARA hPara,DWORD *pdwFlag)
{
TGB2008	*p=(TGB2008*)GethApp();
BYTE byRxLen,i,byRule,byDLen,byNo=0;
BYTE* pbyRx=NULL,*pbyRx1=NULL;
BYTE pData[250],pData1[250];
TMP *pMP=pGetMP(wMPNo);
TTime Time={0};
DWORD *pValue,dwDI;
TXL *pXL=NULL;
WORD wVCV;

    CHECKPTR(pMP,FALSE);
	memset(pData,0,sizeof(pData));
	memset(pData1,0,sizeof(pData1));
	*pdwFlag = 0;
    dwDI = GetDI(wFn,byItem,pMP->Cfg.Met.wDrvID==28);
	if(dwDI == 0)
		return FALSE;
	byRule = (pMP->Cfg.Met.wDrvID==28)?1:0;
	//调用路由转发
	p->byTransCnt ++; //透传计数
	if(5 == DirectReadRouter(byRule,pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,dwDI,&pbyRx,&byRxLen))
	{
		byDLen = (byRule==1)?(byRxLen-16):(byRxLen-14);
#if(MUSER == MAR_AN_HUI)
		if(IsCll(((T645FmRx*)pbyRx)->dwAddr,((T645FmRx*)pbyRx)->wAddrEx) && IsNeedCllAddr())
		{
			if(byDLen>=6)
				byDLen -= 6;
			pbyRx += 6;
		}
#endif
		if(byDLen < 250)
		{
			if(byRule == 1)
				memcpy(pData,&pbyRx[14],byDLen);
			else
				memcpy(pData,&pbyRx[12],byDLen);
		}
		else
			byDLen	= 0;
		
		if(wFn == 25) //瞬时量
		{
			pValue = (DWORD *)hPara;
			if(byRule) //07规约
			{
				if((byItem<2)||(byItem==4)||(byItem==6)) //有功功率 无功功率 三相电流 视在功率
				{
					for(i=0;(i<(byDLen/3))&&(i<4);i++)
					{
						//无效数据
						if((BYTE)(pData[byNo+2]-0x33)==0xFF && (BYTE)(pData[byNo+1]-0x33)==0xFF && (BYTE)(pData[byNo]-0x33)==0xFF)
						{
							byNo += 3;
							pValue ++;
							continue;
						}
						//将BCD转化为二进制
						*pValue		= MDW(0,(BYTE)((pData[byNo+2]-0x33)&0x7f),(BYTE)(pData[byNo+1]-0x33),(BYTE)(pData[byNo]-0x33));
						*pValue		= DWBcd2Bin(*pValue);
						*pdwFlag |= (1<<i);
						//指向下一数据块
						byNo += 3;
						pValue ++;
					}
				}
				if(byItem == 2) //功率因数
				{
					for(i=0; i<4 && i<(byDLen/2); i++)
					{
						if((BYTE)(pData[byNo+1]-0x33)==0xFF && (BYTE)(pData[byNo]-0x33)==0xFF)
						{//无效数据
							byNo += 2;
							pValue ++;
							continue;
						}
						wVCV = WBcd2Bin(MW((BYTE)(pData[byNo+1]-0x33),(BYTE)(pData[byNo]-0x33)))*10;
						*pValue = wVCV;
						byNo += 2;
						pValue ++;
						*pdwFlag |= (1<<i);
					}
				}
				if(byItem == 3) //三相电压
				{
					for(i=0; i<3 && i<(byDLen/2); i++)
					{
						if((BYTE)(pData[byNo+1]-0x33)==0xFF && (BYTE)(pData[byNo]-0x33)==0xFF)
						{//无效数据
							byNo += 2;
							pValue ++;
							continue;
						}
						wVCV = WBcd2Bin(MW((BYTE)(pData[byNo+1]-0x33),(BYTE)(pData[byNo]-0x33)))*10;
						*pValue = wVCV;
						byNo += 2;
						pValue ++;
						*pdwFlag |= (1<<i);
					}
				}
				if(byItem == 5) //零序电流
				{
					//无效数据
					if((BYTE)(pData[byNo+2]-0x33)==0xFF && (BYTE)(pData[byNo+1]-0x33)==0xFF && (BYTE)(pData[byNo]-0x33)==0xFF)
					{
						byNo += 3;
						pValue ++;
					}
					//将BCD转化为二进制
					*pValue		= MDW(0,(BYTE)((pData[byNo+2]-0x33)&0x7f),(BYTE)(pData[byNo+1]-0x33),(BYTE)(pData[byNo]-0x33));
					*pValue		= DWBcd2Bin(*pValue);
					*pdwFlag |= (1<<i);
				}
			}
			else //97规约
			{
				if(byItem == 0) //有功功率
				{
					for(i=0;(i<(byDLen/3))&&(i<4);i++)
					{
						//将BCD转化为二进制
						*pValue		= MDW(0,(BYTE)((pData[byNo+2]-0x33)&0x7f),(BYTE)(pData[byNo+1]-0x33),(BYTE)(pData[byNo]-0x33));
						*pValue		= DWBcd2Bin(*pValue);
						*pdwFlag |= (1<<i);
						//指向下一数据块
						byNo += 3;
						pValue ++;
					}
				}
				if((byItem==1)||(byItem==2)) //无功功率 功率因数
				{
					for(i=0; i<4 && i<(byDLen/2); i++)
					{
						*pValue = WBcd2Bin(MW((BYTE)(pData[byNo+1]-0x33),(BYTE)(pData[byNo]-0x33)))*10;
						if(byItem==1)
							(*pValue) *= 10;
						byNo += 2;
						pValue ++;
						*pdwFlag |= (1<<i);
					}
				}
				if((byItem==3)||(byItem==4)) //三相电压 三相电流
				{
					for(i=0; i<3 && i<(byDLen/2); i++)
					{
						*pValue = WBcd2Bin(MW((BYTE)(pData[byNo+1]-0x33),(BYTE)(pData[byNo]-0x33)))*10;
						if(byItem==3)
							(*pValue) *= 10;
						byNo += 2;
						pValue ++;
						*pdwFlag |= (1<<i);
					}
				}
			}
			return TRUE;
		}
		if((wFn>=129 && wFn<=136 )|| (wFn == 177)) //电量
		{
			pValue = (DWORD *)hPara;
			for(i=0; i<5 && i<(byDLen/4) ;i++)
			{
				if((BYTE)(pData[byNo+3]-0x33)==0xFF && (BYTE)(pData[byNo+2]-0x33)==0xFF && (BYTE)(pData[byNo+1]-0x33)==0xFF && (BYTE)(pData[byNo]-0x33)==0xFF)
				{//无效数据
					byNo += 4;
					pValue ++;
					continue;
				}
				*pValue = DWBcd2Bin(DWSub33(MDW(pData[byNo+3],pData[byNo+2],pData[byNo+1],pData[byNo])))*10;
				byNo += 4;
				pValue ++;
				*pdwFlag |= (1<<i);
			}
			return TRUE;
		}
		if(wFn==145 || wFn==147) //需量及时间
		{
			pXL =  (TXL *)hPara;
			if(wFn == 145 && LOWORD(dwDI) == 0xA01F)
			{
	            if(5 == DirectReadRouter(byRule,pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,0xB01F,&pbyRx1,&byRxLen))
				{
					if(byRxLen > 14)
						memcpy(pData1,&pbyRx1[12],byRxLen-14);
				}
				p->byTransCnt ++; //透传计数
			}
			if(wFn == 147 && LOWORD(dwDI) == 0xA02F)
			{
	            if(5 == DirectReadRouter(byRule,pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,0xB02F,&pbyRx1,&byRxLen))
				{
					if(byRxLen > 14)
						memcpy(pData1,&pbyRx1[12],byRxLen-14);
				}
				p->byTransCnt ++; //透传计数
			}
			for(i=0;(i<5)&&(byRxLen > 14);i++)
			{
				if(byRule == 1)
				{
				    pXL->dwValue = DWBcd2Bin(DWSub33(MDW(0x33,pData[i*8+2],pData[i*8+1],pData[i*8])));	
				    Time.Min = Bcd2Bin((BYTE)(pData[i*8+3]-0x33));
					Time.Hour= Bcd2Bin((BYTE)(pData[i*8+4]-0x33));
					Time.Day = Bcd2Bin((BYTE)(pData[i*8+5]-0x33));
					Time.Mon = Bcd2Bin((BYTE)(pData[i*8+6]-0x33));
					Time.wYear = Bcd2Bin((BYTE)(pData[i*8+7]-0x33)) + 2000;
				}
				else
				{
				    pXL->dwValue = DWBcd2Bin(DWSub33(MDW(0x33,pData[i*3+2],pData[i*3+1],pData[i*3])));	
					Time.Min = Bcd2Bin((BYTE)(pData1[i*4]-0x33));
					Time.Hour= Bcd2Bin((BYTE)(pData1[i*4+1]-0x33));
					Time.Day = Bcd2Bin((BYTE)(pData1[i*4+2]-0x33));
					Time.Mon = Bcd2Bin((BYTE)(pData1[i*4+3]-0x33));
					Time.wYear = gSysTime.wYear;
				}
				Time.Sec = 0;
				Time.wMSec = 0;
				pXL->Time = Time;
				pXL ++;
			}
			*pdwFlag = 0x1F;
			return  TRUE;
		}
		if(wFn == 27) //电能表日历时钟、编程次数及最近一次操作时间
		{
			pValue = (DWORD *)hPara;
			if(byItem == 0) //电表日期
			{
				Time.wYear = 2000+Bcd2Bin((BYTE)(pData[3]-0x33));
				Time.Mon = Bcd2Bin((BYTE)(pData[2]-0x33));
				Time.Day = Bcd2Bin((BYTE)(pData[1]-0x33));
				*pValue = Time2Sec(&Time);
				*pdwFlag |= 1;
			}
			if(byItem == 1) //电表时间
			{
				Time.Hour	= Bcd2Bin((BYTE)(pData[2]-0x33));
				Time.Min	= Bcd2Bin((BYTE)(pData[1]-0x33));
				Time.Sec	= Bcd2Bin((BYTE)(pData[0]-0x33));
				*pValue = Time.Hour*3600+Time.Min*60+Time.Sec;
				*pdwFlag |= 1;
			}
			if(byItem == 2) //编程总次数
			{
				*pValue = DWBcd2Bin(DWSub33(MDW(0x33,pData[2],pData[1],pData[0])));
				*pdwFlag |= 1;
			}
			if(byItem == 3) //最近一次编程时间
			{
				Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
				Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
				Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
				Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
				Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
				Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
				*pValue = Time2Sec(&Time);
				*pdwFlag |= 1;
			}
			return TRUE;
		}
		if(wFn == 161) //电能表远程控制通断电状态及记录
		{
			pValue = (DWORD *)hPara;
			if(byItem == 0) //电能表通断电状态
			{
				*pValue = (WSub33(MW(pData[1],pData[0])) & BIT4) ? 0X11:0;
				*pdwFlag |= 1;
			}
			if((byItem == 1) || (byItem == 2)) //最近一次跳合闸发生时刻
			{
				Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
				Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
				Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
				Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
				Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
				Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
				*pValue = Time2Sec(&Time);
				*pdwFlag |= 1;
			}
			return TRUE;
		}
		if(wFn == 165) //电能表开关操作次数及时间
		{
			pValue = (DWORD *)hPara;
			if((byItem == 0) || (byItem == 2)) //尾盖或顶盖打开总次数 zhj 2015.1.24
			{
				*pValue = DWBcd2Bin(DWSub33(MDW(0x33,pData[2],pData[1],pData[0])));
				*pdwFlag |= 1;
			}
			if((byItem == 1) || (byItem == 3)) //最近一次尾盖或顶盖打开时间 zhj 2015.1.24
			{
				Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
				Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
				Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
				Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
				Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
				Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
				*pValue = Time2Sec(&Time);
				*pdwFlag |= 1;
			}
			return TRUE;
		}
		if(wFn == 166) //电能表参数修改次数及时间
		{
			pValue = (DWORD *)hPara;
			if(byItem == 0) //校时总次数
			{
				*pValue = DWBcd2Bin(DWSub33(MDW(0x33,pData[2],pData[1],pData[0])));
				*pdwFlag |= 1;
			}
			if(byItem == 1) //校时前时间
			{
				Time.Sec  = Bcd2Bin((BYTE)(pData[4]-0x33));
				Time.Min  = Bcd2Bin((BYTE)(pData[5]-0x33));
				Time.Hour = Bcd2Bin((BYTE)(pData[6]-0x33));
				Time.Day  = Bcd2Bin((BYTE)(pData[7]-0x33));
				Time.Mon  = Bcd2Bin((BYTE)(pData[8]-0x33));
				Time.wYear= Bcd2Bin((BYTE)(pData[9]-0x33)) + 2000;
				*pValue = Time2Sec(&Time);
				pValue ++;
				Time.Sec  = Bcd2Bin((BYTE)(pData[10]-0x33));
				Time.Min  = Bcd2Bin((BYTE)(pData[11]-0x33));
				Time.Hour = Bcd2Bin((BYTE)(pData[12]-0x33));
				Time.Day  = Bcd2Bin((BYTE)(pData[13]-0x33));
				Time.Mon  = Bcd2Bin((BYTE)(pData[14]-0x33));
				Time.wYear= Bcd2Bin((BYTE)(pData[15]-0x33)) + 2000;
				*pValue = Time2Sec(&Time);
				*pdwFlag |= 1;
			}
			if(byItem == 2) //时段编程总次数
			{
				*pValue = DWBcd2Bin(DWSub33(MDW(0x33,pData[2],pData[1],pData[0])));
				*pdwFlag |= 1;
			}
			if(byItem == 3) //最近一次时段编程发生时间
			{
			    Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
				Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
				Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
				Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
				Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
				Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
				*pValue = Time2Sec(&Time);
				*pdwFlag |= 1;
			}
			return TRUE;
		}
	}
	*pdwFlag = 0;
	return FALSE;
}
#endif //#if(MD_GB2008==YES)
