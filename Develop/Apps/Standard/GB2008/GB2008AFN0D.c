///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN0D.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月3日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.6.26 zhj 为四川用户增加F220日冻结购用电信息（四川老规范扩展） 
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN0D.h"
#include "GB2008.h"
#include "GB2008Funs.h"
#include "gy.h"

typedef struct CURVE_FRM_STRT
{
	GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn;
	GB28_DATA_SHELL_BASE *pShBaseDwn;
	GB28_FULL_FRAME_AFN_BASE *pAfnBaseUp;
	GB28_DATA_SHELL_BASE *pShBaseUp;
	DATA_TYPE_AFN0D_UNION_UP *pDTUup;
	DATA_TYPE_AFN0D_UNION_DWN *pDTUdwn;
	Fn_TYPE Fn; 
	WORD pn;
	BYTE byCurFrm;		//当前帧数
	BYTE byMaxFrm;		//最大帧数
	BYTE byCurPointNum;	//当前帧曲线点数
	BYTE byLstPointNum;	//最后一帧曲线点数
}CURVE_FRM_STRT;
static void MakeFirstCurveFrm( CURVE_FRM_STRT *pcfs );
static BOOL MakeNextCurveFrm( CURVE_FRM_STRT *pcfs );
#if(MUSER == MAR_HU_BEI)
static void Make0DFirstFrm( CURVE_FRM_STRT *pcfs );
static BOOL Make0DNextFrm( CURVE_FRM_STRT *pcfs );
#endif
DWORD GetAfn0DFnSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax, GB28_DATA_SHELL_BASE *pShBaseDwn ,WORD wNum);
static BOOL Afn0DpnIsValid( Fn_TYPE ft, WORD pn );
typedef enum PN_TYPE { PT_MP, PT_GRP, PT_SIM } PN_TYPE;
static BOOL GetDataDenAndNum(  PN_TYPE pt, GB28_Td_c *pTdc, Fn_TYPE ft, WORD pn, BYTE byR, TTime *pETm );
static void MakeF25F33Up1( DWORD dwFlag, GB28_DATA_MAX_W *pMaxW, TMM *pMM );
static void MakeF25F33Up2( DWORD dwFlag, GB28_DATA_MAX_W *pMaxW, DWORD *pdwValue );
static void MakeF26F34Up( DWORD dwFlag, GB28_DATA_MAX_XL *pMaxXL, TMM *pMM );
static void MakeF28F36Up( DWORD dwFlag, GB28_DATA_IMBALANCE_OVER *pIMB, DWORD *pdwValue );
#if(CUR_RULE==DLT698_BPG)
static void MakeF28Up2( DWORD dwFlag, GB28_DATA_IMBALANCE_OVER_D *pIMB, TMM *pMM );
static void MakeF36Up2( DWORD dwFlag, GB28_DATA_IMBALANCE_OVER_M *pIMB, TMM *pMM );
#endif
static void MakeF29F37Up1( DWORD dwFlag, GB28_DATA_A_OVER *pAOver, DWORD *pdwValue );
static void MakeF29F37Up2( DWORD dwFlag, GB28_DATA_A_OVER *pAOver, TMM *pMM );
static void MakeF30F38Up( DWORD dwFlag, GB28_DATA_SZW_OVER_TIME *pOTime, DWORD *pdwValue );
static void MakeF49F51Up( DWORD dwFlag, GB28_DATA_POWER_TIME *pPT, DWORD *pdwValue );
//.#if(MFK_EK || MFK_PK)
static void MakeF50F52Up( DWORD dwFlag, GB28_DATA_TIAOZHA_CNT *pTC, DWORD *pdwValue );
//.#endif//#if(MFK_EK || MFK_PK)
static void MakeF31Up( WORD wMpNo, DWORD dwFlag, GB28_DATA_SZW_MM *pszwMM, TMM *pMM );
static void MakeF39Up( WORD wMpNo, DWORD dwFlag, GB28_DATA_SZW_MM1 *pszwMM, TMM *pMM );

//afn0D下行报文移动当前指针
void MoveNextAfn0Ddwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft )
{
	switch( GetAfn0DTD(pShBaseDwn, ft ) ) 
	{
	case TT_D:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0D_F1_DWN) );
		break;
	case TT_M:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0D_F17_DWN) );
		break;
	case TT_C:
		pShBaseDwn->_pCursor = (void*)( (DWORD)pShBaseDwn->_pCursor
					+ sizeof(GB28_DATA_AFN0D_F73_DWN) );
		break;
	default:
		pShBaseDwn->_pCursor = pShBaseDwn->_pDataEnd; //下行结束
		Trace( "未定义结构 Afn0Ddwn F%d", ft );
		break;
	}
}


FN_DTD_LEN s_DTD[]=
{
	{FT_F1,TT_D, sizeof(GB28_DATA_AFN0D_F1_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3 }, 
	{FT_F2,TT_D, sizeof(GB28_DATA_AFN0D_F2_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3 },
	{FT_F3,TT_D, sizeof(GB28_DATA_AFN0D_F3_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 
	{FT_F4,TT_D, sizeof(GB28_DATA_AFN0D_F4_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 
	{FT_F5,TT_D, sizeof(GB28_DATA_AFN0D_F5_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)}, 
	{FT_F6,TT_D, sizeof(GB28_DATA_AFN0D_F5_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)}, 	
	{FT_F7,TT_D, sizeof(GB28_DATA_AFN0D_F5_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)}, 
	{FT_F8,TT_D, sizeof(GB28_DATA_AFN0D_F5_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)}, 
	{FT_F9,TT_D, sizeof(GB28_DATA_AFN0D_F9_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F10,TT_D, sizeof(GB28_DATA_AFN0D_F10_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F11,TT_D, sizeof(GB28_DATA_AFN0D_F11_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 
	{FT_F12,TT_D, sizeof(GB28_DATA_AFN0D_F12_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2}, 	

	{FT_F17,TT_M, sizeof(GB28_DATA_AFN0D_F17_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F18,TT_M, sizeof(GB28_DATA_AFN0D_F18_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)*3}, 
	{FT_F19,TT_M, sizeof(GB28_DATA_AFN0D_F19_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2},
	{FT_F20,TT_M, sizeof(GB28_DATA_AFN0D_F20_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_17)*(FL_NUM+1)*2 + sizeof(GB28_DATA_TYPE_23)*(FL_NUM+1)*2}, 
	{FT_F21,TT_M, sizeof(GB28_DATA_AFN0D_F21_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)},
	{FT_F22,TT_M, sizeof(GB28_DATA_AFN0D_F22_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)}, 
	{FT_F23,TT_M, sizeof(GB28_DATA_AFN0D_F23_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)}, 
	{FT_F24,TT_M, sizeof(GB28_DATA_AFN0D_F24_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_13)*(FL_NUM+1)}, 
	{FT_F25,TT_D, sizeof(GB28_DATA_AFN0D_F25_UP)}, 
	{FT_F26,TT_D, sizeof(GB28_DATA_AFN0D_F26_UP)},
	{FT_F27,TT_D, sizeof(GB28_DATA_AFN0D_F27_UP)}, 	
	{FT_F28,TT_D, sizeof(GB28_DATA_AFN0D_F28_UP)}, 
	{FT_F29,TT_D, sizeof(GB28_DATA_AFN0D_F29_UP)}, 
	{FT_F30,TT_D, sizeof(GB28_DATA_AFN0D_F30_UP)}, 
	{FT_F31,TT_D, sizeof(GB28_DATA_AFN0D_F31_UP)}, 
	{FT_F32,TT_D, sizeof(GB28_DATA_AFN0D_F32_UP)}, 
	{FT_F33,TT_M, sizeof(GB28_DATA_AFN0D_F33_UP)}, 
	{FT_F34,TT_M, sizeof(GB28_DATA_AFN0D_F34_UP)}, 	
	{FT_F35,TT_M, sizeof(GB28_DATA_AFN0D_F35_UP)}, 
	{FT_F36,TT_M, sizeof(GB28_DATA_AFN0D_F36_UP)}, 
	{FT_F37,TT_M, sizeof(GB28_DATA_AFN0D_F37_UP)}, 
	{FT_F38,TT_M, sizeof(GB28_DATA_AFN0D_F38_UP)}, 

	{FT_F39,TT_M, sizeof(GB28_DATA_AFN0D_F39_UP)}, 


	{FT_F41,TT_D, sizeof(GB28_DATA_AFN0D_F41_UP)},
	{FT_F42,TT_D, sizeof(GB28_DATA_AFN0D_F42_UP)},

	{FT_F43,TT_D, sizeof(GB28_DATA_AFN0D_F43_UP)},
	{FT_F44,TT_M, sizeof(GB28_DATA_AFN0D_F44_UP)},
	{FT_F45,TT_D, sizeof(GB28_DATA_AFN0D_F45_UP)},
	{FT_F46,TT_M, sizeof(GB28_DATA_AFN0D_F46_UP)},

	{FT_F49,TT_D, sizeof(GB28_DATA_AFN0D_F49_UP)},
//#if(MFK_EK || MFK_PK)
	{FT_F50,TT_D, sizeof(GB28_DATA_AFN0D_F50_UP)}, 
	{FT_F52,TT_M, sizeof(GB28_DATA_AFN0D_F52_UP)},
//#endif//#if(MFK_EK || MFK_PK)
	{FT_F51,TT_M, sizeof(GB28_DATA_AFN0D_F51_UP)}, 

	{FT_F53,TT_D, sizeof(GB28_DATA_AFN0D_F53_UP)},
	{FT_F54,TT_M, sizeof(GB28_DATA_AFN0D_F54_UP)}, 
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
	{FT_F55,TT_D, INVALID_LEN},
	{FT_F56,TT_D, sizeof(GB28_DATA_AFN0D_F56_UP)}, 	
#endif
	{FT_F57,TT_D, sizeof(GB28_DATA_AFN0D_F57_UP)}, 
	{FT_F58,TT_D, sizeof(GB28_DATA_AFN0D_F58_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)}, 
	{FT_F59,TT_D, sizeof(GB28_DATA_AFN0D_F59_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)}, 
	{FT_F60,TT_M, sizeof(GB28_DATA_AFN0D_F60_UP)}, 
	{FT_F61,TT_M, sizeof(GB28_DATA_AFN0D_F61_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)},
	{FT_F62,TT_M, sizeof(GB28_DATA_AFN0D_F62_UP) - sizeof(BYTE)	+ sizeof(GB28_DATA_TYPE_03)*(FL_NUM+1)},
	
	{FT_F65,TT_M, sizeof(GB28_DATA_AFN0D_F65_UP)},
	{FT_F66,TT_M, sizeof(GB28_DATA_AFN0D_F66_UP)},
	
	{FT_F73,TT_C, INVALID_LEN}, 	{FT_F74,TT_C, INVALID_LEN}, 	{FT_F75,TT_C, INVALID_LEN}, 	{FT_F76,TT_C, INVALID_LEN}, 
	{FT_F81,TT_C, INVALID_LEN}, 	{FT_F82,TT_C, INVALID_LEN}, 	{FT_F83,TT_C, INVALID_LEN}, 	{FT_F84,TT_C, INVALID_LEN}, 
	{FT_F85,TT_C, INVALID_LEN}, 	{FT_F86,TT_C, INVALID_LEN}, 	{FT_F87,TT_C, INVALID_LEN}, 	{FT_F88,TT_C, INVALID_LEN},
	{FT_F89,TT_C, INVALID_LEN}, 	{FT_F90,TT_C, INVALID_LEN}, 	{FT_F91,TT_C, INVALID_LEN}, 	{FT_F92,TT_C, INVALID_LEN}, 
	{FT_F93,TT_C, INVALID_LEN}, 	{FT_F94,TT_C, INVALID_LEN}, 	{FT_F95,TT_C, INVALID_LEN},
	{FT_F97,TT_C, INVALID_LEN}, 	{FT_F98,TT_C, INVALID_LEN}, 	{FT_F99,TT_C, INVALID_LEN}, 	{FT_F100,TT_C, INVALID_LEN},
	{FT_F101,TT_C, INVALID_LEN}, 	{FT_F102,TT_C, INVALID_LEN}, 	{FT_F103,TT_C, INVALID_LEN}, 	{FT_F104,TT_C, INVALID_LEN}, 
	{FT_F105,TT_C, INVALID_LEN}, 	{FT_F106,TT_C, INVALID_LEN}, 	{FT_F107,TT_C, INVALID_LEN}, 	{FT_F108,TT_C, INVALID_LEN},
	{FT_F109,TT_C, INVALID_LEN}, 	{FT_F110,TT_C, INVALID_LEN}, 
	
	{FT_F113,TT_D, sizeof(GB28_DATA_AFN0D_F113_UP)}, 
	{FT_F114,TT_D, sizeof(GB28_DATA_AFN0D_F114_UP)}, 
	{FT_F115,TT_D, sizeof(GB28_DATA_AFN0D_F115_UP)}, 
	{FT_F116,TT_D, sizeof(GB28_DATA_AFN0D_F116_UP)}, 
	{FT_F117,TT_D, sizeof(GB28_DATA_AFN0D_F117_UP)}, 
	{FT_F118,TT_D, sizeof(GB28_DATA_AFN0D_F118_UP)},

	{FT_F121,TT_D, sizeof(GB28_DATA_AFN0D_F121_UP)/* - sizeof(BYTE) + sizeof(WORD)*XB_NUM*2*/},
	{FT_F122,TT_D, sizeof(GB28_DATA_AFN0D_F122_UP)/* - sizeof(BYTE) + sizeof(WORD)*XB_NUM*2*/}, 
	{FT_F123,TT_D, sizeof(GB28_DATA_AFN0D_F123_UP)/* - sizeof(BYTE) + sizeof(WORD)*XB_NUM*2*/}, 
	{FT_F124,TT_D, sizeof(GB28_DATA_AFN0D_F124_UP)},
	{FT_F125,TT_D, sizeof(GB28_DATA_AFN0D_F125_UP)},
	{FT_F126,TT_D, sizeof(GB28_DATA_AFN0D_F126_UP)},
	{FT_F129,TT_D, sizeof(GB28_DATA_AFN0D_F129_UP)},
	{FT_F130,TT_M, sizeof(GB28_DATA_AFN0D_F130_UP)}, 

	{FT_F138,TT_C, INVALID_LEN},
	

	{FT_F145,TT_C, INVALID_LEN}, {FT_F146,TT_C, INVALID_LEN}, {FT_F147,TT_C, INVALID_LEN}, {FT_F148,TT_C, INVALID_LEN}, 
	

	{FT_F153,TT_D, sizeof(GB28_DATA_AFN0D_F153_UP)}, 
	{FT_F154,TT_D, sizeof(GB28_DATA_AFN0D_F154_UP)}, 
	{FT_F155,TT_D, sizeof(GB28_DATA_AFN0D_F155_UP)}, 
	{FT_F156,TT_D, sizeof(GB28_DATA_AFN0D_F156_UP)}, 
	{FT_F157,TT_M, sizeof(GB28_DATA_AFN0D_F157_UP)}, 
	{FT_F158,TT_M, sizeof(GB28_DATA_AFN0D_F158_UP)}, 
	{FT_F159,TT_M, sizeof(GB28_DATA_AFN0D_F159_UP)}, 
	{FT_F160,TT_M, sizeof(GB28_DATA_AFN0D_F160_UP)}, 

	{FT_F161,TT_D, sizeof(GB28_DATA_AFN0D_F161_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F162,TT_D, sizeof(GB28_DATA_AFN0D_F162_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F163,TT_D, sizeof(GB28_DATA_AFN0D_F163_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F164,TT_D, sizeof(GB28_DATA_AFN0D_F164_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F165,TT_D, sizeof(GB28_DATA_AFN0D_F165_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F166,TT_D, sizeof(GB28_DATA_AFN0D_F166_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F167,TT_D, sizeof(GB28_DATA_AFN0D_F167_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F168,TT_D, sizeof(GB28_DATA_AFN0D_F168_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	
	{FT_F169,TT_D, sizeof(GB28_DATA_AFN0D_F169_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F170,TT_D, sizeof(GB28_DATA_AFN0D_F170_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F171,TT_D, sizeof(GB28_DATA_AFN0D_F171_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F172,TT_D, sizeof(GB28_DATA_AFN0D_F172_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F173,TT_D, sizeof(GB28_DATA_AFN0D_F173_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F174,TT_D, sizeof(GB28_DATA_AFN0D_F174_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F175,TT_D, sizeof(GB28_DATA_AFN0D_F175_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F176,TT_D, sizeof(GB28_DATA_AFN0D_F176_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	
	{FT_F177,TT_M, sizeof(GB28_DATA_AFN0D_F177_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F178,TT_M, sizeof(GB28_DATA_AFN0D_F178_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F179,TT_M, sizeof(GB28_DATA_AFN0D_F179_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)},
	{FT_F180,TT_M, sizeof(GB28_DATA_AFN0D_F180_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F181,TT_M, sizeof(GB28_DATA_AFN0D_F181_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F182,TT_M, sizeof(GB28_DATA_AFN0D_F182_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F183,TT_M, sizeof(GB28_DATA_AFN0D_F183_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	{FT_F184,TT_M, sizeof(GB28_DATA_AFN0D_F184_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_11)*(FL_NUM+1)},
	
	{FT_F185,TT_D, sizeof(GB28_DATA_AFN0D_F185_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F186,TT_D, sizeof(GB28_DATA_AFN0D_F186_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F187,TT_D, sizeof(GB28_DATA_AFN0D_F187_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F188,TT_D, sizeof(GB28_DATA_AFN0D_F188_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F189,TT_D, sizeof(GB28_DATA_AFN0D_F189_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F190,TT_D, sizeof(GB28_DATA_AFN0D_F190_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F191,TT_D, sizeof(GB28_DATA_AFN0D_F191_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F192,TT_D, sizeof(GB28_DATA_AFN0D_F192_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	
	{FT_F193,TT_M, sizeof(GB28_DATA_AFN0D_F193_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)},
	{FT_F194,TT_M, sizeof(GB28_DATA_AFN0D_F194_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 	
	{FT_F195,TT_M, sizeof(GB28_DATA_AFN0D_F195_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
	{FT_F196,TT_M, sizeof(GB28_DATA_AFN0D_F196_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_23)+sizeof(GB28_DATA_TYPE_17))*(FL_NUM+1)}, 
    {FT_F209,TT_D, sizeof(GB28_DATA_AFN0D_F209_UP)},
	{FT_F210,TT_D, sizeof(GB28_DATA_AFN0D_F210_UP)},
	{FT_F211,TT_D,sizeof(GB28_DATA_AFN0D_F211_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_05))*2},
	{FT_F212,TT_M,sizeof(GB28_DATA_AFN0D_F212_UP) - sizeof(BYTE) + (sizeof(GB28_DATA_TYPE_05))*2},	{FT_F213,TT_M, sizeof(GB28_DATA_AFN0D_F213_UP)},
	{FT_F214,TT_M, sizeof(GB28_DATA_AFN0D_F214_UP)},
	{FT_F215,TT_M, sizeof(GB28_DATA_AFN0D_F215_UP)},
	{FT_F216,TT_M, sizeof(GB28_DATA_AFN0D_F216_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)*2+sizeof(GB28_DATA_TYPE_14)},
	{FT_F217,TT_C, INVALID_LEN}, 
	{FT_F218,TT_C, INVALID_LEN}, 
	{FT_F219,TT_C, INVALID_LEN}, 
#if(MUSER == MAR_SI_CHUAN)	//zhj 2014.6.26
	{FT_F220,TT_D, sizeof(GB28_DATA_AFN0D_F220_UP)},
#else
	{FT_F220,TT_C, INVALID_LEN}, 
#endif
#if FUNC_POWERDWNCHK//zdzh
	{FT_F246,TT_D, sizeof(GB28_DATA_AFN0D_F246_UP) - sizeof(BYTE) + sizeof(GB28_DATA_TYPE_15)*20},
#endif
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
	{FT_F221,TT_D, sizeof(GB28_DATA_AFN0D_F221_UP)}, 
#endif
#if(MUSER == MAR_HU_BEI)
	{FT_F801,TT_D, INVALID_LEN},
#endif
};
TD_TYPE GetAfn0DTD( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft )
{
	DWORD dwInd;
	CHECKPTR( pShBaseDwn, TT_UNKNW );
	for ( dwInd=0; dwInd<FT_F222; ++dwInd )
	{
		if( ft== s_DTD[dwInd].Fn )
		{
			return s_DTD[dwInd].DTD;
		}
	}
	return TT_UNKNW;
}
//afn0D上行报文移动当前指针
void MoveNextAfn0Dup( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft )
{
	CHECKPTR0( pShBaseUp );
	pShBaseUp->_pCursor = (void*)( (DWORD)pShBaseUp->_pCursor
					+ GetAfn0DFnSize( pShBaseUp, ft, 0, NULLP ,0) );
}


DWORD GetAfn0DFnSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax, GB28_DATA_SHELL_BASE *pShBaseDwn, WORD wNum)
{
	DATA_TYPE_AFN0D_UNION_UP UnionUp;
	DATA_TYPE_AFN0D_UNION_DWN uDwn;
	DWORD dwInd;
	DWORD DW_SIZE = 0;

	CHECKPTR( pShBaseUp, 0 );

	for ( dwInd=0; dwInd<ArraySize(s_DTD); ++dwInd )
	{
		if( ft==s_DTD[dwInd].Fn )
		{

			if (s_DTD[dwInd].wLen != INVALID_LEN )
				return s_DTD[dwInd].wLen;
			break;
		}
	}
	if ( dwInd == ArraySize(s_DTD))
	{//
		Trace( "未定义结构 GetAfn0DFnSize F%d", ft );
		return 0;
	}
	//需特殊处理的
	if (ft==FT_F73||ft==FT_F74) 
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF73dwn = (GB28_DATA_AFN0D_F73_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F73_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_02)*uDwn.pAfn0DF73dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F73_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_02)*255;
		}
		UnionUp.pAfn0DF73up = (GB28_DATA_AFN0D_F73_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F73_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_02)*UnionUp.pAfn0DF73up->tdCurve.byPointNum;
	}
	else if (ft==FT_F75||ft==FT_F76)
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF75dwn = (GB28_DATA_AFN0D_F75_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F75_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_03)*uDwn.pAfn0DF75dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F75_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_03)*255;
		}
		UnionUp.pAfn0DF75up = (GB28_DATA_AFN0D_F75_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F75_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_03)*UnionUp.pAfn0DF75up->tdCurve.byPointNum;
	}
	else if ( ft>=FT_F81&&ft<=FT_F88 )
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF81dwn = (GB28_DATA_AFN0D_F81_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F81_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_09)*uDwn.pAfn0DF81dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F81_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_09)*255;
		}
		UnionUp.pAfn0DF81up = (GB28_DATA_AFN0D_F81_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F81_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_09)*UnionUp.pAfn0DF81up->tdCurve.byPointNum;
	}
	else if ( ft>=FT_F89&&ft<=FT_F91 )
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF89dwn = (GB28_DATA_AFN0D_F89_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F89_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_07)*uDwn.pAfn0DF89dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F89_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_07)*255;
		}
		UnionUp.pAfn0DF89up = (GB28_DATA_AFN0D_F89_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F89_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_07)*UnionUp.pAfn0DF89up->tdCurve.byPointNum;
	}
	else if ( ft>=FT_F92&&ft<=FT_F95 )
	{
		DW_SIZE = sizeof(GB28_DATA_TYPE_25);
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF92dwn = (GB28_DATA_AFN0D_F92_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F92_UP) - sizeof(BYTE)
						+ DW_SIZE*uDwn.pAfn0DF92dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F92_UP) - sizeof(BYTE)
					+ DW_SIZE*255;
		}
		UnionUp.pAfn0DF92up = (GB28_DATA_AFN0D_F92_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F92_UP) - sizeof(BYTE)
					+ DW_SIZE*UnionUp.pAfn0DF92up->tdCurve.byPointNum;
	}
	else if ( ft>=FT_F97&&ft<=FT_F100 )
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF97dwn = (GB28_DATA_AFN0D_F97_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F97_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_13)*uDwn.pAfn0DF97dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F97_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_13)*255;
		}
		UnionUp.pAfn0DF97up = (GB28_DATA_AFN0D_F97_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F97_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_13)*UnionUp.pAfn0DF97up->tdCurve.byPointNum;
	}
	else if ( ft>=FT_F101&&ft<=FT_F104 )
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF101dwn = (GB28_DATA_AFN0D_F101_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F101_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_11)*uDwn.pAfn0DF101dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F101_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_11)*255;
		}
		UnionUp.pAfn0DF101up = (GB28_DATA_AFN0D_F101_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F101_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_11)*UnionUp.pAfn0DF101up->tdCurve.byPointNum;
	}
	else if ( ft>=FT_F105&&ft<=FT_F108 )
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF105dwn = (GB28_DATA_AFN0D_F105_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F105_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_05)*uDwn.pAfn0DF105dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F105_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_05)*255;
		}
		UnionUp.pAfn0DF105up = (GB28_DATA_AFN0D_F105_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F105_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_05)*UnionUp.pAfn0DF105up->tdCurve.byPointNum;
	}

	else if ( ft>=FT_F109&&ft<=FT_F110 )
	{		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF109dwn = (GB28_DATA_AFN0D_F109_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F109_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_05)*3*uDwn.pAfn0DF109dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F109_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_05)*3*255;
		}
		UnionUp.pAfn0DF109up = (GB28_DATA_AFN0D_F109_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F109_UP) - sizeof(BYTE)
			+ sizeof(GB28_DATA_TYPE_05)*3*UnionUp.pAfn0DF109up->tdCurve.byPointNum;
	}


	if (ft>=FT_F145&&ft<=FT_F148) 
	{
		if ( byMax )
		{
			if ( pShBaseDwn ) 
			{
				uDwn.pAfn0DF145dwn = (GB28_DATA_AFN0D_F145_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F145_UP) - sizeof(BYTE)
						+ sizeof(GB28_DATA_TYPE_11)*uDwn.pAfn0DF145dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F145_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_11)*255;
		}
		UnionUp.pAfn0DF145up = (GB28_DATA_AFN0D_F145_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F145_UP) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_11)*UnionUp.pAfn0DF145up->tdCurve.byPointNum;
	}
	else if ( ft==FT_F219 )
	{
		if ( byMax )
		{
			if ( pShBaseDwn )
			{
				uDwn.pAfn0DF219dwn = (GB28_DATA_AFN0D_F219_DWN*)Data( pShBaseDwn );
				return sizeof(GB28_DATA_AFN0D_F219_UP) - sizeof(BYTE)
					     + sizeof(GB28_DATA_AFN0D_F219_UP_ARRAY)*uDwn.pAfn0DF219dwn->tdCurve.byPointNum;
			}
			return sizeof(GB28_DATA_AFN0D_F219_UP) - sizeof(BYTE)
				     +sizeof(GB28_DATA_AFN0D_F219_UP_ARRAY)*255;
		}
		UnionUp.pAfn0DF219up = (GB28_DATA_AFN0D_F219_UP*)Data(pShBaseUp);
		return sizeof(GB28_DATA_AFN0D_F219_UP) - sizeof(BYTE)
			     + sizeof(GB28_DATA_AFN0D_F219_UP_ARRAY)*UnionUp.pAfn0DF219up->tdCurve.byPointNum;
	}
#if (GB2008_DEFINE_EX==CHONG_QING_EX)
	if (ft==FT_F55)
		{
			if ( byMax ) 
			{//取最大值
				return sizeof(GB28_DATA_AFN0D_F55_UP) - sizeof(BYTE)
					+ 50*sizeof(GB28_DATA_AFN0D_F55_UP_ARRAY);
			}
			UnionUp.pAfn0DF55up = (GB28_DATA_AFN0D_F55_UP*)Data( pShBaseUp );
			return sizeof(GB28_DATA_AFN0D_F55_UP) - sizeof(BYTE)
				+  UnionUp.pAfn0DF55up->wMeterFailNum *sizeof(GB28_DATA_AFN0D_F55_UP_ARRAY);
		}
#endif
#if(MUSER == MAR_HU_BEI)
	if (ft==FT_F801)
	{
		if ( byMax ) 
		{//取最大值
 			if ( wNum ) 
 			{
 				return sizeof(GB28_DATA_AFN0D_F801_UP) - sizeof(BYTE)
						+wNum*(sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)+sizeof(BYTE)+sizeof(GB28_DATA_TYPE_12)+sizeof(WORD));
			}
			return sizeof(GB28_DATA_AFN0D_F801_UP) - sizeof(BYTE)
					+ GetAllMeterSum()*(sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)+sizeof(BYTE)+sizeof(GB28_DATA_TYPE_12)+sizeof(WORD));
		}
		UnionUp.pAfn0DF801up = (GB28_DATA_AFN0D_F801_UP*)Data( pShBaseUp );
		return sizeof(GB28_DATA_AFN0D_F801_UP) - sizeof(BYTE)
					+ UnionUp.pAfn0DF801up->byNum*(sizeof(GB28_DATA_TYPE_14)*(FL_NUM+1)+sizeof(BYTE)+sizeof(GB28_DATA_TYPE_12)+sizeof(WORD));
	}
#endif
	Trace("不应该到此游荡GetAfn0DFnSize F%d", ft);
	return 0;
}

//处理AFN0D请求

void DealAfn0D( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE bIsZDSB, BYTE byR, TTime *pETm )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	DATA_TYPE_AFN0D_UNION_DWN dtuDwn;
	Fn_TYPE FnArray[8];
	//WORD p->pnArray[MAX_MP_NUM];
	DWORD FnCnt, pnCnt;
	DWORD FnI, pnI;
	TMP *pMP;
	TGDWCJCfg PortRunCfg;
	TGB2008	*p = (TGB2008*)GethApp();

	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	DATA_TYPE_AFN0D_UNION_UP dtuUp;
#if (GB2008_DEFINE_EX==CHONG_QING_EX)
	DATA_TYPE_AFN0D_UNION_ARRAY dtuUpArry; //用来存放ARRAY指针
#endif
	DATA_TYPE_AFN0D_UNION_UP_ARRAY dtuArryUp;
	GB28_DATA_SHELL_BASE shBaseUp; 
	DATA_TYPE_DT_UNION dtuDTUp;

	DWORD byInd3;
	TTime time = {0};
	FLAG_UNION uFlagRet; //返回标志参数
	FLAG_ARRAY_UNION uValue; //数据参数数组
	DATA_ARRAY_UNION dau;
	DWORD byInd, byInd1, byInd2;

	DWORD dwStart=0;
	BYTE byStep;
#if(MUSER == MAR_HU_BEI)
	BOOL bValid=FALSE;
	GB28_MET_CFG *pMet_Cfg=NULL;
	TMP *pMp = NULL;
#endif
	CURVE_FRM_STRT cfs={0};
	
	memset(&uValue,0,sizeof(FLAG_ARRAY_UNION));
//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0D ) )
	{
		return;
	}
	if ( bIsZDSB ) 
	{//任务主动上报
		//组上行帧
		if ( WR_OK != SmockWriteAFNup( p->UpInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0D, NULLP ) )
		{//1、0E如果无需回答则不必处理，直接返回； 2、出现错误
			return;
		}
		p->UpInfo.byAfn = AT_AFN_0D;
		p->UpInfo.byRetryNum = 0;
		afnBaseUp.pFrame->Ctrl.byCtrl |= CC_PRM1_LINK; //功能码
		sys_GDWSysParaRead( BIT4, uValue.wArry );

		if( uValue.wArry[0]&BIT1 )//2类数据确认标志
			afnBaseUp.pFrame->dataHead.bySEQ |= CON;	//需对方确认
		else
			afnBaseUp.pFrame->dataHead.bySEQ &= ~CON;	//不需对方确认
		p->UpInfo.bySEQ = afnBaseUp.pFrame->dataHead.bySEQ;
	}
	else
	{
		//组上行帧
		if ( WR_OK != SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0D, pAfnBaseDwn ) )
		{//1、0E如果无需回答则不必处理，直接返回； 2、出现错误
			return;
		}
	}
	cfs.pAfnBaseDwn = pAfnBaseDwn;
	cfs.pShBaseDwn = &shBaseDwn;
	cfs.pAfnBaseUp = &afnBaseUp;
	cfs.pShBaseUp = &shBaseUp;
	cfs.pDTUdwn = &dtuDwn;
	cfs.pDTUup = &dtuUp;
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
			for ( FnI=0; FnI<FnCnt; ++FnI )
			{//逐个解释Fn
				if ( Data(&shBaseDwn) == NULLP || Data(&shBaseUp) == NULLP )
				{//严重错误,无法继续
					Trace("AFN0D严重错误无法继续.Dwn[%x], Up[%x]", Data(&shBaseDwn), Data(&shBaseUp) );
					return;
				}
				if ( !Afn0DpnIsValid( FnArray[FnI], p->pnArray[pnI] ) ) 
				{
					if ( !MoveNext( &shBaseDwn, AT_AFN_0D, FnArray[FnI] ) )
					{
						goto ENDWHILE;
					}
 					continue;
				}
				//组上行报文,如果为曲线，此处不判断长度，在具体Fn中判断
				AddUnitID( pAfnBaseDwn, &shBaseUp, FnArray[FnI], p->pnArray[pnI], 
					(TT_C==GetAfn0DTD( &shBaseDwn,FnArray[FnI])||FnArray[FnI]==FT_F801)?0:GetAfn0DFnSize(&shBaseUp, FnArray[FnI], 1, &shBaseDwn ,0) );
				
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_0D, FnArray[FnI] );
				cfs.Fn = FnArray[FnI];
				cfs.pn = p->pnArray[pnI];
				//Trace("单元标识个数%d,%d",cfs.Fn,cfs.pn);
				switch( FnArray[FnI] ) 
				{
				case FT_F1://正向有/无功电能示值、一/四象限无功电能示值（总、费率1~M）测量点号 3 日冻结
					dtuDwn.pAfn0DF1dwn = (GB28_DATA_AFN0D_F1_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF1up = (GB28_DATA_AFN0D_F1_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF1up->tdDay = dtuDwn.pAfn0DF1dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF1dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF1up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF1up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF1up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF1up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//正向无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//一象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 20, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//四象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 35, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F2: //反向有/无功电能示值、二/三象限无功电能示值（总、费率1~M）测量点号 3 日冻结
					dtuDwn.pAfn0DF2dwn = (GB28_DATA_AFN0D_F2_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF2up = (GB28_DATA_AFN0D_F2_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF2up->tdDay = dtuDwn.pAfn0DF2dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF2dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF2up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF2up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF2up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF2up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//反向无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//二象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 25, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					//三象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 30, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F3: //正向有/无功最大需量及发生时间（总、费率1~M）测量点号 3 日冻结
					dtuDwn.pAfn0DF3dwn = (GB28_DATA_AFN0D_F3_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF3up = (GB28_DATA_AFN0D_F3_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF3up->tdDay = dtuDwn.pAfn0DF3dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF3dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_XL,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF3up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF3up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF3up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF3up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//正向无功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 10, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F4: //反向有/无功最大需量及发生时间（总、费率1~M）测量点号 3 日冻结
					dtuDwn.pAfn0DF4dwn = (GB28_DATA_AFN0D_F4_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF4up = (GB28_DATA_AFN0D_F4_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF4up->tdDay = dtuDwn.pAfn0DF4dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF4dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_XL,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF4up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF4up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF4up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF4up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//反向无功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 15, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F5://正向有功电能量（总、费率1~M） 测量点号 3 日冻结
					dtuDwn.pAfn0DF5dwn = (GB28_DATA_AFN0D_F5_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF5up = (GB28_DATA_AFN0D_F5_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF5up->tdDay = dtuDwn.pAfn0DF5dwn->tdDay;
					dtuUp.pAfn0DF5up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF5dwn->tdDay.dtTime, &time, TD12 );
					
					uFlagRet.dwFlag = ReadMPDStepHCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF5up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F6://正向无功电能量（总、费率1~M） 测量点号 3 日冻结
					dtuDwn.pAfn0DF6dwn = (GB28_DATA_AFN0D_F6_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF6up = (GB28_DATA_AFN0D_F6_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF6up->tdDay = dtuDwn.pAfn0DF6dwn->tdDay;
					dtuUp.pAfn0DF6up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF6dwn->tdDay.dtTime, &time, TD12 );

					uFlagRet.dwFlag = ReadMPDStepHCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF6up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F7://反向有功电能量（总、费率1~M） 测量点号 3 日冻结
					dtuDwn.pAfn0DF7dwn = (GB28_DATA_AFN0D_F7_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF7up = (GB28_DATA_AFN0D_F7_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF7up->tdDay = dtuDwn.pAfn0DF7dwn->tdDay;
					dtuUp.pAfn0DF7up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF7dwn->tdDay.dtTime, &time, TD12 );
					
					uFlagRet.dwFlag = ReadMPDStepHCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF7up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F8://反向无功电能量（总、费率1~M） 测量点号 3 日冻结
					dtuDwn.pAfn0DF8dwn = (GB28_DATA_AFN0D_F8_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF8up = (GB28_DATA_AFN0D_F8_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF8up->tdDay = dtuDwn.pAfn0DF8dwn->tdDay;
					dtuUp.pAfn0DF8up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF8dwn->tdDay.dtTime, &time, TD12 );

					uFlagRet.dwFlag = ReadMPDStepHCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF8up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F9://正向有/无功电能示值、一/四象限无功电能示值（总、费率1~M）测量点号 3 抄表日冻结
					dtuDwn.pAfn0DF9dwn = (GB28_DATA_AFN0D_F9_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF9up = (GB28_DATA_AFN0D_F9_UP*)Data( &shBaseUp );
					dtuUp.pAfn0DF9up->tdDay = dtuDwn.pAfn0DF9dwn->tdDay;
					pMP = pGetMP(p->pnArray[pnI]);
					if(NULL==pMP)
					{
						dtuUp.pAfn0DF9up->byFLCnt = FL_NUM;
						break;
					}
					if(pMP->Cfg.Met.byPortNo == PORT_ZB) //载波表
					{
						if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
						{
						dtuUp.pAfn0DF9up->byFLCnt = FL_NUM;
							break;
						}
						if ( (uValue.dwArry[0]&(1<<(Bcd2Bin(dtuUp.pAfn0DF9up->tdDay.dtTime.byDay)-1))) == 0  ) 
						{//没有设置此抄表日
						dtuUp.pAfn0DF9up->byFLCnt = FL_NUM;
							break;
						}
						GB28_DT20ToTime( &dtuDwn.pAfn0DF9dwn->tdDay.dtTime, &time, TD12 );
						time.Hour = LHBYTE(uValue.dwArry[1]);
						time.Min = LLBYTE(uValue.dwArry[1]);
					}
					else //485表
					{						
						if( !sys_GDWCjCfgRead( pMP->Cfg.Met.byPortNo, &PortRunCfg ) )
						{
							dtuUp.pAfn0DF9up->byFLCnt = FL_NUM;
							break;
						}
						if ( (DWX86(PortRunCfg.dwCBTimeFlag)&(1<<(Bcd2Bin(dtuUp.pAfn0DF9up->tdDay.dtTime.byDay)-1))) == 0  ) 
						{//没有设置此抄表日
							dtuUp.pAfn0DF9up->byFLCnt = FL_NUM;
							break;
						}
						GB28_DT20ToTime( &dtuDwn.pAfn0DF9dwn->tdDay.dtTime, &time, TD12 );
						time.Hour = PortRunCfg.wCBStartTime/60;
						time.Min = PortRunCfg.wCBStartTime%60;
					}

					dtuUp.pAfn0DF9up->byFLCnt = FL_NUM;
					GB28_DT15ToTime( &dtuUp.pAfn0DF9up->dtCBTime, &time, TD21 );
					//正向有功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF9up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//正向无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//一象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 20, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//四象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 35, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F10://反向有/无功电能示值、二/三象限无功电能示值（总、费率1~M）测量点号 3 抄表日冻结
					dtuDwn.pAfn0DF10dwn = (GB28_DATA_AFN0D_F10_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF10up = (GB28_DATA_AFN0D_F10_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF10up->tdDay = dtuDwn.pAfn0DF10dwn->tdDay;
					pMP = pGetMP(p->pnArray[pnI]);
					if(NULL==pMP)
					{
						dtuUp.pAfn0DF10up->byFLCnt = FL_NUM;
						break;
					}
					if(pMP->Cfg.Met.byPortNo == PORT_ZB) //载波表
					{
						if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
						{
							dtuUp.pAfn0DF10up->byFLCnt = FL_NUM;
							break;
						}
						if ( (uValue.dwArry[0]&(1<<(Bcd2Bin(dtuUp.pAfn0DF10up->tdDay.dtTime.byDay)-1))) == 0  ) 
						{//没有设置此抄表日
							dtuUp.pAfn0DF10up->byFLCnt = FL_NUM;
							break;
						}
						GB28_DT20ToTime( &dtuDwn.pAfn0DF10dwn->tdDay.dtTime, &time, TD12 );
						time.Hour = LHBYTE(uValue.dwArry[1]);
						time.Min = LLBYTE(uValue.dwArry[1]);
					}
					else //485表
					{
						if( !sys_GDWCjCfgRead( pMP->Cfg.Met.byPortNo, &PortRunCfg ) )
						{
							dtuUp.pAfn0DF10up->byFLCnt = FL_NUM;
							break;
						}
						if ( (DWX86(PortRunCfg.dwCBTimeFlag)&(1<<(Bcd2Bin(dtuUp.pAfn0DF10up->tdDay.dtTime.byDay)-1))) == 0  ) 
						{//没有设置此抄表日
							dtuUp.pAfn0DF10up->byFLCnt = FL_NUM;
							break;
						}
						GB28_DT20ToTime( &dtuDwn.pAfn0DF10dwn->tdDay.dtTime, &time, TD12 );
						time.Hour = PortRunCfg.wCBStartTime/60;
						time.Min  = PortRunCfg.wCBStartTime%60;
					}

					dtuUp.pAfn0DF10up->byFLCnt = FL_NUM;
					GB28_DT15ToTime( &dtuUp.pAfn0DF10up->dtCBTime, &time, TD21 );
					//反向有功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF10up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//反向无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//二象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 25, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					//三象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 30, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F11://正向有/无功最大需量及发生时间（总、费率1~M）测量点号 3 抄表日冻结
					dtuDwn.pAfn0DF11dwn = (GB28_DATA_AFN0D_F11_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF11up = (GB28_DATA_AFN0D_F11_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF11up->tdDay = dtuDwn.pAfn0DF11dwn->tdDay;
					pMP = pGetMP(p->pnArray[pnI]);
					if(NULL==pMP)
					{
						dtuUp.pAfn0DF11up->byFLCnt = FL_NUM;
						break;
					}
					if(pMP->Cfg.Met.byPortNo == PORT_ZB) //载波表
					{
						if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
						{
							dtuUp.pAfn0DF11up->byFLCnt = FL_NUM;
							break;
						}
						if ( (uValue.dwArry[0]&(1<<(Bcd2Bin(dtuUp.pAfn0DF11up->tdDay.dtTime.byDay)-1))) == 0  ) 
						{//没有设置此抄表日
							dtuUp.pAfn0DF11up->byFLCnt = FL_NUM;
							break;
						}
						GB28_DT20ToTime( &dtuDwn.pAfn0DF11dwn->tdDay.dtTime, &time, TD12 );
						time.Hour = LHBYTE(uValue.dwArry[1]);
						time.Min = LLBYTE(uValue.dwArry[1]);
					}
					else //485表
					{
						if( !sys_GDWCjCfgRead( pMP->Cfg.Met.byPortNo, &PortRunCfg ) )
						{
							dtuUp.pAfn0DF11up->byFLCnt = FL_NUM;
							break;
						}
						if ( (DWX86(PortRunCfg.dwCBTimeFlag)&(1<<(Bcd2Bin(dtuUp.pAfn0DF11up->tdDay.dtTime.byDay)-1))) == 0  ) 
						{//没有设置此抄表日
							dtuUp.pAfn0DF11up->byFLCnt = FL_NUM;
							break;
						}
						GB28_DT20ToTime( &dtuDwn.pAfn0DF11dwn->tdDay.dtTime, &time, TD12 );
						time.Hour = PortRunCfg.wCBStartTime/60;
						time.Min  = PortRunCfg.wCBStartTime%60;
					}

					dtuUp.pAfn0DF11up->byFLCnt = FL_NUM;
					GB28_DT15ToTime( &dtuUp.pAfn0DF11up->dtCBTime, &time, TD21 );
					//正向有功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF11up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//正向无功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 10, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F12://反向有/无功最大需量及发生时间（总、费率1~M）测量点号 3 抄表日冻结
					dtuDwn.pAfn0DF12dwn = (GB28_DATA_AFN0D_F12_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF12up = (GB28_DATA_AFN0D_F12_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF12up->tdDay = dtuDwn.pAfn0DF12dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF12up->byFLCnt = FL_NUM;
						break;
					}
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF12up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF12up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF12up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF12dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//..time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF12up->dtCBTime, &time, TD21 );
					//反向有功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF12up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//反向无功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 15, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F17://正向有/无功电能示值、一/四象限无功电能示值（总、费率1~M）测量点号 2 月冻结
					dtuDwn.pAfn0DF17dwn = (GB28_DATA_AFN0D_F17_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF17up = (GB28_DATA_AFN0D_F17_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF17up->tdMon = dtuDwn.pAfn0DF17dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF17dwn->tdMon.dtTime, &time, TD12 );
					//if ( ReadMPHOther( p->pnArray[pnI], &time, 0, BIT1, uValue.dwArry ) )
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF17up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF17up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF17up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF17up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//正向无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//一象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 20, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//四象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 35, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F18://反向有/无功电能示值、二/三象限无功电能示值（总、费率1~M）测量点号 2 月冻结
					dtuDwn.pAfn0DF18dwn = (GB28_DATA_AFN0D_F18_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF18up = (GB28_DATA_AFN0D_F18_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF18up->tdMon = dtuDwn.pAfn0DF18dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF18dwn->tdMon.dtTime, &time, TD12 );
					//if ( ReadMPHOther( p->pnArray[pnI], &time, 0, BIT1, uValue.dwArry ) )
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF18up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF18up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF18up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF18up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					//反向无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					//二象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 25, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					//三象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 30, 0x1F, uValue.dwArry );
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F19://正向有/无功最大需量及发生时间（总、费率1~M）测量点号 2 月冻结
					dtuDwn.pAfn0DF19dwn = (GB28_DATA_AFN0D_F19_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF19up = (GB28_DATA_AFN0D_F19_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF19up->tdMon = dtuDwn.pAfn0DF19dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF19dwn->tdMon.dtTime, &time, TD12 );
					//if ( ReadMPHOther( p->pnArray[pnI], &time, 0, BIT6, uValue.dwArry ) )
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_XL,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF19up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF19up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF19up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF19up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//正向无功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 10, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F20://反向有/无功最大需量及发生时间（总、费率1~M）测量点号 2 月冻结
					dtuDwn.pAfn0DF20dwn = (GB28_DATA_AFN0D_F20_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF20up = (GB28_DATA_AFN0D_F20_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF20up->tdMon = dtuDwn.pAfn0DF20dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF20dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_XL,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF20up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF20up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF20up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF20up->_byArrayStartAddr;
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					//反向无功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 15, 0x1F, dau.xlArry );
					MakeDT23XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					MakeDT17XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT17, dau.xlArry );
					break;
				case FT_F21://正向有功电能量（总、费率1~M） 测量点号 2 月冻结
					dtuDwn.pAfn0DF21dwn = (GB28_DATA_AFN0D_F21_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF21up = (GB28_DATA_AFN0D_F21_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF21up->tdMon = dtuDwn.pAfn0DF21dwn->tdMon;
					dtuUp.pAfn0DF21up->byFLCnt = FL_NUM;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF21dwn->tdMon.dtTime, &time, TD12 );
					
					uFlagRet.dwFlag = ReadMPMStepHCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF21up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F22://正向无功电能量（总、费率1~M） 测量点号 2 月冻结
					dtuDwn.pAfn0DF22dwn = (GB28_DATA_AFN0D_F22_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF22up = (GB28_DATA_AFN0D_F22_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF22up->tdMon = dtuDwn.pAfn0DF22dwn->tdMon;
					dtuUp.pAfn0DF22up->byFLCnt = FL_NUM;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF22dwn->tdMon.dtTime, &time, TD12 );

					uFlagRet.dwFlag = ReadMPMStepHCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF22up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F23://反向有功电能量（总、费率1~M） 测量点号 2 月冻结
					dtuDwn.pAfn0DF23dwn = (GB28_DATA_AFN0D_F23_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF23up = (GB28_DATA_AFN0D_F23_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF23up->tdMon = dtuDwn.pAfn0DF23dwn->tdMon;
					dtuUp.pAfn0DF23up->byFLCnt = FL_NUM;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF23dwn->tdMon.dtTime, &time, TD12 );
					
					uFlagRet.dwFlag = ReadMPMStepHCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF23up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F24://反向无功电能量（总、费率1~M） 测量点号 2 月冻结
					dtuDwn.pAfn0DF24dwn = (GB28_DATA_AFN0D_F24_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF24up = (GB28_DATA_AFN0D_F24_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF24up->tdMon = dtuDwn.pAfn0DF24dwn->tdMon;
					dtuUp.pAfn0DF24up->byFLCnt = FL_NUM;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF24dwn->tdMon.dtTime, &time, TD12 );

					uFlagRet.dwFlag = ReadMPMStepHCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF24up->_byArrayStartAddr;
					MakeDataType13Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT13, uValue.dwArry );
					break;
				case FT_F25://日总及分相最大有功功率及发生时间、有功功率为零时间 测量点号 3 日冻结
					dtuDwn.pAfn0DF25dwn = (GB28_DATA_AFN0D_F25_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF25up = (GB28_DATA_AFN0D_F25_UP*)Data( &shBaseUp );
					
					dtuUp.pAfn0DF25up->tdDay = dtuDwn.pAfn0DF25dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF25dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPDMM( p->pnArray[pnI], &time, 10, 0x0F, dau.mmArry );
					MakeF25F33Up1( uFlagRet.dwFlag, &dtuUp.pAfn0DF25up->dmwDay, dau.mmArry );
					//功率为0时间
					uFlagRet.dwFlag = ReadMPDHg( p->pnArray[pnI], &time, 0, 0x0F, uValue.dwArry );
					MakeF25F33Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF25up->dmwDay, uValue.dwArry );

					break;
				case FT_F26://日总及分相最大需量及发生时间 测量点号 3 日冻结
					dtuDwn.pAfn0DF26dwn = (GB28_DATA_AFN0D_F26_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF26up = (GB28_DATA_AFN0D_F26_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF26up->tdDay = dtuDwn.pAfn0DF26dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF26dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPDMM( p->pnArray[pnI], &time, 14, 0x0F, dau.mmArry );
					MakeF26F34Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF26up->dmxDay, dau.mmArry );
					break;
				case FT_F27://日电压统计数据 测量点号 3 日冻结
					dtuDwn.pAfn0DF27dwn = (GB28_DATA_AFN0D_F27_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF27up = (GB28_DATA_AFN0D_F27_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF27up->tdDay = dtuDwn.pAfn0DF27dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF27dwn->tdDay.dtTime, &time, TD12 );
					//电压越限
					uFlagRet.dwFlag = ReadMPDHg( p->pnArray[pnI], &time, 11, 0x7FFF, uValue.dwArry );
					if( uFlagRet.dwFlag== 0x7FFF)
					{
						MakeF27F35Up1( uFlagRet.dwFlag, &dtuUp.pAfn0DF27up->dvsDay, uValue.dwArry );
					}
					//电压极值
					uFlagRet.dwFlag = ReadMPDMM( p->pnArray[pnI], &time, 0, 0x3F, dau.mmArry );
					MakeF27F35Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF27up->dvsDay, dau.mmArry );
					//平均电压
					uFlagRet.dwFlag = ReadMPDHg( p->pnArray[pnI], &time, 39, 0x07, uValue.dwArry );
					MakeF27F35Up3( uFlagRet.dwFlag, &dtuUp.pAfn0DF27up->dvsDay, uValue.dwArry );
					break;
				case FT_F28://日不平衡度越限累计时间 测量点号 3 日冻结
					dtuDwn.pAfn0DF28dwn = (GB28_DATA_AFN0D_F28_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF28up = (GB28_DATA_AFN0D_F28_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF28up->tdDay = dtuDwn.pAfn0DF28dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF28dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPDHg( p->pnArray[pnI], &time, 4, 0x03, uValue.dwArry );

					MakeF28F36Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF28up->dioDay.DIO, uValue.dwArry );
					uFlagRet.dwFlag = ReadMPDMM( p->pnArray[pnI], &time, 35, 0x03, dau.mmArry );
					MakeF28Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF28up->dioDay, dau.mmArry );
					break;
				case FT_F29://日电流越限统计 测量点号 3 日冻结
					dtuDwn.pAfn0DF29dwn = (GB28_DATA_AFN0D_F29_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF29up = (GB28_DATA_AFN0D_F29_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF29up->tdDay = dtuDwn.pAfn0DF29dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF29dwn->tdDay.dtTime, &time, TD12 );
					//越限
					uFlagRet.dwFlag = ReadMPDHg( p->pnArray[pnI], &time, 26, 0x7F, uValue.dwArry );
					MakeF29F37Up1( uFlagRet.dwFlag, &dtuUp.pAfn0DF29up->daoDay, uValue.dwArry );
					//极值
					uFlagRet.dwFlag = ReadMPDMM( p->pnArray[pnI], &time, 6, 0x0F, dau.mmArry );
					MakeF29F37Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF29up->daoDay, dau.mmArry );
					break;
				case FT_F30://日视在功率越限累计时间 测量点号 3 日冻结
					dtuDwn.pAfn0DF30dwn = (GB28_DATA_AFN0D_F30_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF30up = (GB28_DATA_AFN0D_F30_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF30up->tdDay = dtuDwn.pAfn0DF30dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF30dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPDHg( p->pnArray[pnI], &time, 6, 0x03, uValue.dwArry );
					MakeF30F38Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF30up->dsotDay, uValue.dwArry );
					break;
				case FT_F31://日负载率统计
					dtuDwn.pAfn0DF31dwn = (GB28_DATA_AFN0D_F31_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF31up = (GB28_DATA_AFN0D_F31_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF31up->tdDay = dtuDwn.pAfn0DF31dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF31dwn->tdDay.dtTime, &time, TD12 );
					//极值
					uFlagRet.dwFlag = ReadMPDMM( p->pnArray[pnI], &time, 37, 0x03, dau.mmArry );
					MakeF31Up( p->pnArray[pnI], uFlagRet.dwFlag, &dtuUp.pAfn0DF31up->mmDay, dau.mmArry );
					break;
				case FT_F32://日电能表断相数据 测量点号 3 日冻结
					dtuDwn.pAfn0DF32dwn = (GB28_DATA_AFN0D_F32_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF32up = (GB28_DATA_AFN0D_F32_UP*)Data( &shBaseUp );
					
					dtuUp.pAfn0DF32up->tdDay = dtuDwn.pAfn0DF32dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF32dwn->tdDay.dtTime, &time, TD12 );
					//if ( ReadMPHOther( p->pnArray[pnI], &time, 0, BIT0, uValue.dwArry ) )
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF32up->dtCBTime, uValue.dwArry, TD21 );
					}

					uFlagRet.dwFlag = ReadMPDayDx( p->pnArray[pnI], &time, 0, 0xFFFF, uValue.dwArry );
					for ( byInd=0, byInd2=0; byInd<4; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<byInd) ) 
						{//总 ABC 断相次数
							GB28_DT10ToDW( &dtuUp.pAfn0DF32up->dtDXCnt[byInd], &uValue.dwArry[byInd2++], TD21, M_1 );
						}
					}
					for ( byInd=4; byInd<8; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<byInd) ) 
						{//总 ABC 断相时间累计值
							GB28_DT10ToDW( &dtuUp.pAfn0DF32up->dtDXTm[byInd-4], &uValue.dwArry[byInd2++], TD21, M_1 );
						}
					}
					for ( byInd=8; byInd<12; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<byInd) ) 
						{//最近一次断相起始时刻 ABC 
							GB28_DT17ToDW( &dtuUp.pAfn0DF32up->dtDXStartTm[byInd-8], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					for ( byInd=12; byInd<16; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<byInd) ) 
						{//最近一次断相结束时刻 ABC 
							GB28_DT17ToDW( &dtuUp.pAfn0DF32up->dtDXEndTm[byInd-12], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					break;
				case FT_F33://月总及分相最大有功功率及发生时间、有功功率为零时间 测量点号 2 月冻结
					dtuDwn.pAfn0DF33dwn = (GB28_DATA_AFN0D_F33_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF33up = (GB28_DATA_AFN0D_F33_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF33up->tdMon = dtuDwn.pAfn0DF33dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF33dwn->tdMon.dtTime, &time, TD12 );
					//uFlagRet.dwFlag = ReadMPMMM( p->pnArray[pnI], &time, 10, 0x0F, dau.mmArry );
					if(!mpReadFreshTime(p->pnArray[pnI],MTP_AI,0,uValue.dwArry))
					{//抄表时间
						GetTime( &time );
					}
					else
					{
						Sec2Time( uValue.dwArry[0], &time );
					}
					uFlagRet.dwFlag = ReadMPYC( p->pnArray[pnI], 6, 0x0F, &uValue.nArry[1] );
					for ( byInd=0; byInd<4; ++byInd )
					{
						dau.mmArry[byInd].byAttr = (BYTE)byInd;
						dau.mmArry[byInd].dwValue=uValue.nArry[byInd+1];
						memcpy(&dau.mmArry[byInd].Time,&time,sizeof(TTime));
					}
					if(uFlagRet.dwFlag==0x0F)
						MakeF25F33Up1( uFlagRet.dwFlag, &dtuUp.pAfn0DF33up->dmwMon, dau.mmArry );
					//功率为0时间
					uFlagRet.dwFlag = ReadMPMHg( p->pnArray[pnI], &time, 0, 0x0F, uValue.dwArry );
					if (uFlagRet.dwFlag==0x0F)
					{
						MakeF25F33Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF33up->dmwMon, uValue.dwArry );
					}
					else
					{
						memset(uValue.dwArry,0,sizeof(DWORD)*20);
						MakeF25F33Up2( 0x0F, &dtuUp.pAfn0DF33up->dmwMon, uValue.dwArry );
					}
					break;
				case FT_F34://月总及分相有功最大需量及发生时间 测量点号 2 月冻结
					dtuDwn.pAfn0DF34dwn = (GB28_DATA_AFN0D_F34_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF34up = (GB28_DATA_AFN0D_F34_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF34up->tdMon = dtuDwn.pAfn0DF34dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF34dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPMMM( p->pnArray[pnI], &time, 14, 0x0F, dau.mmArry );
					MakeF26F34Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF34up->dmxMon, dau.mmArry );
					break;
				case FT_F35://月电压统计数据 测量点号 2 月冻结
					dtuDwn.pAfn0DF35dwn = (GB28_DATA_AFN0D_F35_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF35up = (GB28_DATA_AFN0D_F35_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF35up->tdMon = dtuDwn.pAfn0DF35dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF35dwn->tdMon.dtTime, &time, TD12 );
					//电压越限
					uFlagRet.dwFlag = ReadMPMHg( p->pnArray[pnI], &time, 11, 0x7FFF, uValue.dwArry );
					if( uFlagRet.dwFlag==0x7FFF )
					{
						MakeF27F35Up1( uFlagRet.dwFlag, &dtuUp.pAfn0DF35up->dvsMon, uValue.dwArry );
					}
					//电压极值
					uFlagRet.dwFlag = ReadMPMMM( p->pnArray[pnI], &time, 0, 0x3F, dau.mmArry );
					MakeF27F35Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF35up->dvsMon, dau.mmArry );
					//平均电压
					uFlagRet.dwFlag = ReadMPMHg( p->pnArray[pnI], &time, 39, 0x07, uValue.dwArry );
					MakeF27F35Up3( uFlagRet.dwFlag, &dtuUp.pAfn0DF35up->dvsMon, uValue.dwArry );
					break;
				case FT_F36://月不平衡度越限累计时间 测量点号 2 月冻结
					dtuDwn.pAfn0DF36dwn = (GB28_DATA_AFN0D_F36_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF36up = (GB28_DATA_AFN0D_F36_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF36up->tdMon = dtuDwn.pAfn0DF36dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF36dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPMHg( p->pnArray[pnI], &time, 4, 0x03, uValue.dwArry );
					MakeF28F36Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF36up->dioMon.DIO, uValue.dwArry );
					uFlagRet.dwFlag = ReadMPMMM( p->pnArray[pnI], &time, 35, 0x03, dau.mmArry );
					MakeF36Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF36up->dioMon, dau.mmArry );
					break;
				case FT_F37://月电流越限统计 测量点号 2 月冻结
					dtuDwn.pAfn0DF37dwn = (GB28_DATA_AFN0D_F37_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF37up = (GB28_DATA_AFN0D_F37_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF37up->tdMon = dtuDwn.pAfn0DF37dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF37dwn->tdMon.dtTime, &time, TD12 );
					//越限
					uFlagRet.dwFlag = ReadMPMHg( p->pnArray[pnI], &time, 26, 0x7F, uValue.dwArry );
					MakeF29F37Up1( uFlagRet.dwFlag, &dtuUp.pAfn0DF37up->daoMon, uValue.dwArry );
					//极值
					uFlagRet.dwFlag = ReadMPMMM( p->pnArray[pnI], &time, 6, 0x0F, dau.mmArry );
					MakeF29F37Up2( uFlagRet.dwFlag, &dtuUp.pAfn0DF37up->daoMon, dau.mmArry );
					break;
				case FT_F38://月视在功率越限累计时间 测量点号 2 月冻结
					dtuDwn.pAfn0DF38dwn = (GB28_DATA_AFN0D_F38_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF38up = (GB28_DATA_AFN0D_F38_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF38up->tdMon = dtuDwn.pAfn0DF38dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF38dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPMHg( p->pnArray[pnI], &time, 6, 0x03, uValue.dwArry );
					MakeF30F38Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF38up->dsotMon, uValue.dwArry );
					break;
				case FT_F39://月负载率统计
					dtuDwn.pAfn0DF39dwn = (GB28_DATA_AFN0D_F39_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF39up = (GB28_DATA_AFN0D_F39_UP*)Data( &shBaseUp );
					dtuUp.pAfn0DF39up->tdMon = dtuDwn.pAfn0DF39dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF39dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPMMM( p->pnArray[pnI], &time, 37, 0x03, dau.mmArry );
					MakeF39Up( p->pnArray[pnI], uFlagRet.dwFlag, &dtuUp.pAfn0DF39up->mmMon, dau.mmArry );
					break;

				case FT_F41://电容器投入累计时间和次数 测量点号 3 日冻结
					dtuDwn.pAfn0DF41dwn = (GB28_DATA_AFN0D_F41_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF41up = (GB28_DATA_AFN0D_F41_UP*)Data( &shBaseUp );

					memset( dtuUp.pAfn0DF41up, GB28_NO_DATA, sizeof(GB28_DATA_AFN0D_F41_UP) );
					dtuUp.pAfn0DF41up->tdDay = dtuDwn.pAfn0DF41dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF41dwn->tdDay.dtTime, &time, TD12 );
//					uFlag.dwFlag = 0x1FF; //bit0-bit8
//					uFlagRet.dwFlag = ReadMPDCapData( p->pnArray[pnI], &time, 0, 0x1FF, uValue.dwArry );
					//时间
					for ( byInd=0, byInd2=0; byInd<9; ++byInd )
					{
// 						if ( uFlagRet.dwFlag&(1<<byInd) ) 
// 						{
							dtuUp.pAfn0DF41up->dwTime[byInd] = 0;
//						}
//						else
//						{
//							memset( (void*)&dtuUp.pAfn0DF41up->dwTime[byInd], GB28_NO_DATA, sizeof(DWORD) );
//						}
					}
					//次数
//					uFlag.dwFlag = 0x1FF; //bit0-bit8
//					uFlagRet.dwFlag = ReadMPDCapData( p->pnArray[pnI], &time, 9, 0x1FF, uValue.dwArry );
					//时间
					for ( byInd=0, byInd2=0; byInd<9; ++byInd )
					{
//						if ( uFlagRet.dwFlag&(1<<byInd) ) 
						{
							dtuUp.pAfn0DF41up->dwCnt[byInd] = 0;
						}
// 						else
// 						{
// 							memset( (void*)&dtuUp.pAfn0DF41up->dwCnt[byInd], GB28_NO_DATA, sizeof(DWORD) );
// 						}
					}
					break;
				case FT_F42://日、月电容器累计补偿的无功电能量 测量点号 3 日冻结
					dtuDwn.pAfn0DF42dwn = (GB28_DATA_AFN0D_F42_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF42up = (GB28_DATA_AFN0D_F42_UP*)Data( &shBaseUp );

					memset( dtuUp.pAfn0DF42up, GB28_NO_DATA, sizeof(GB28_DATA_AFN0D_F42_UP) );
					dtuUp.pAfn0DF42up->tdDay = dtuDwn.pAfn0DF42dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF42dwn->tdDay.dtTime, &time, TD12 );
//					uFlag.dwFlag = 0x3; //bit0-bit1
//					uFlagRet.dwFlag = ReadMPDCapData( p->pnArray[pnI], &time, 18, 0x03, uValue.dwArry );
					byInd = 0;
					uValue.dwArry[0]=0;uValue.dwArry[1]=0;uValue.dwArry[2]=0;
//					if (uFlagRet.dwFlag&BIT0)
					{//日
						GB28_DT13ToDW( &dtuUp.pAfn0DF42up->dtDayVarh, &uValue.dwArry[byInd++], TD21, M_10 );
					}
//					if (uFlagRet.dwFlag&BIT1)
					{//月
						GB28_DT13ToDW( &dtuUp.pAfn0DF42up->dtMonVarh, &uValue.dwArry[byInd++], TD21, M_10 );
					}
					break;

				case FT_F43://日功率因数区段累计时间 测量点号 3 日冻结
					dtuDwn.pAfn0DF43dwn = (GB28_DATA_AFN0D_F43_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF43up = (GB28_DATA_AFN0D_F43_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF43up->tdDay = dtuDwn.pAfn0DF43dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF43dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPDHg( p->pnArray[pnI], &time, 8, 0x07, uValue.dwArry );
					for ( byInd=0, byInd2=0; byInd<3; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<byInd) ) 
						{
							dtuUp.pAfn0DF43up->fstDay.wSecTm[byInd] = (WORD)uValue.dwArry[byInd2++];
						}
					}

					break;
				case FT_F44://月功率因数区段累计时间 测量点号 2 月冻结
					dtuDwn.pAfn0DF44dwn = (GB28_DATA_AFN0D_F44_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF44up = (GB28_DATA_AFN0D_F44_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF44up->tdMon = dtuDwn.pAfn0DF44dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF44dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadMPMHg( p->pnArray[pnI], &time, 8, 0x07, uValue.dwArry );
					for ( byInd=0, byInd2=0; byInd<3; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<byInd) ) 
						{
							dtuUp.pAfn0DF44up->fstMon.wSecTm[byInd] = (WORD)uValue.dwArry[byInd2++];
						}
					}
					break;
				case FT_F45://
					dtuDwn.pAfn0DF45dwn = (GB28_DATA_AFN0D_F45_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF45up = (GB28_DATA_AFN0D_F45_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF45up->tdDay = dtuDwn.pAfn0DF45dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF45dwn->tdDay.dtTime, &time, TD12 );
					//铜损/铁损有功总电能示值
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 52, 0x03, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<2; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT14ToDW( &dtuUp.pAfn0DF45up->dtYG[byInd], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					break;
				case FT_F46://
					dtuDwn.pAfn0DF46dwn = (GB28_DATA_AFN0D_F46_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF46up = (GB28_DATA_AFN0D_F46_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF46up->tdMon = dtuDwn.pAfn0DF46dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF46dwn->tdMon.dtTime, &time, TD12 );
					//铜损/铁损有功总电能示值
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 52, 0x3, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<2; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT14ToDW( &dtuUp.pAfn0DF46up->dtYG[byInd], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					break;
//				case FT_F47://
//					dtuDwn.pAfn0DF47dwn = (GB28_DATA_AFN0D_F47_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF47up = (GB28_DATA_AFN0D_F47_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF47up->tdDay = dtuDwn.pAfn0DF47dwn->tdDay;
//					GB28_DT20ToTime( &dtuDwn.pAfn0DF47dwn->tdDay.dtTime, &time, TD12 );
//					break;
//				case FT_F48://
//					dtuDwn.pAfn0DF48dwn = (GB28_DATA_AFN0D_F48_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF48up = (GB28_DATA_AFN0D_F48_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF48up->tdDay = dtuDwn.pAfn0DF48dwn->tdDay;
//					GB28_DT20ToTime( &dtuDwn.pAfn0DF48dwn->tdDay.dtTime, &time, TD12 );
//					break;
				case FT_F49://终端日供电时间、日复位累计次数 p0 3 日冻结
					dtuDwn.pAfn0DF49dwn = (GB28_DATA_AFN0D_F49_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF49up = (GB28_DATA_AFN0D_F49_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF49up->tdDay = dtuDwn.pAfn0DF49dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF49dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadSysDaySta( &time, 0, BIT0|BIT1, uValue.dwArry );
					MakeF49F51Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF49up->ptDay, uValue.dwArry );
					break;
//.#if(MFK_EK || MFK_PK)
				case FT_F50://终端日控制统计数据 p0 3 日冻结
					dtuDwn.pAfn0DF50dwn = (GB28_DATA_AFN0D_F50_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF50up = (GB28_DATA_AFN0D_F50_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF50up->tdDay = dtuDwn.pAfn0DF50dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF50dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadSysDaySta( &time, 2, 0x0F, uValue.dwArry );
					MakeF50F52Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF50up->tcDay, uValue.dwArry );
					break;
				case FT_F52://终端月控制统计数据 p0 2 月冻结
					dtuDwn.pAfn0DF52dwn = (GB28_DATA_AFN0D_F52_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF52up = (GB28_DATA_AFN0D_F52_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF52up->tdMon = dtuDwn.pAfn0DF52dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF52dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadSysMonSta( &time, 2, 0x0F, uValue.dwArry );
					MakeF50F52Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF52up->tcMon, uValue.dwArry );
					break;
//.#endif//#if(MFK_EK || MFK_PK)
				case FT_F51://终端月供电时间、月复位累计次数 p0 2 月冻结
					dtuDwn.pAfn0DF51dwn = (GB28_DATA_AFN0D_F51_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF51up = (GB28_DATA_AFN0D_F51_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF51up->tdMon = dtuDwn.pAfn0DF51dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF51dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadSysMonSta( &time, 0, BIT0|BIT1, uValue.dwArry );
					MakeF49F51Up( uFlagRet.dwFlag, &dtuUp.pAfn0DF51up->ptMon, uValue.dwArry );
					break;
				case FT_F53://终端与主站日通信流量 BIN 4
					dtuDwn.pAfn0DF53dwn = (GB28_DATA_AFN0D_F53_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF53up = (GB28_DATA_AFN0D_F53_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF53up->tdDay = dtuDwn.pAfn0DF53dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF53dwn->tdDay.dtTime, &time, TD12 );
					ReadSysDaySta(&time,0,BIT8,uValue.dwArry);
					dtuUp.pAfn0DF53up->dwDayFlow = uValue.dwArry[0];
					break;
				case FT_F54://终端与主站月通信流量 BIN 4
					dtuDwn.pAfn0DF54dwn = (GB28_DATA_AFN0D_F54_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF54up = (GB28_DATA_AFN0D_F54_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF54up->tdMon = dtuDwn.pAfn0DF54dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF54dwn->tdMon.dtTime, &time, TD12 );
					ReadSysMonSta(&time,0,BIT8,uValue.dwArry);
					dtuUp.pAfn0DF54up->dwMonFlow = uValue.dwArry[0];
					break;
				case FT_F57://总加组日最大、最小有功功率及其发生时间，有功功率为零日累计时间 总加组号 3 日冻结
					dtuDwn.pAfn0DF57dwn = (GB28_DATA_AFN0D_F57_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF57up = (GB28_DATA_AFN0D_F57_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF57up->tdDay = dtuDwn.pAfn0DF57dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF57dwn->tdDay.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadGRPDayMM( (BYTE)p->pnArray[pnI], &time, 0, 0x03, dau.mmArry );
					byInd2 = 0;
					if ( uFlagRet.dwFlag&BIT0 )
					{//最大
						GB28_DT02ToLong( &dtuUp.pAfn0DF57up->gmwDay.dtMaxW, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_1 );
						GB28_DT18ToTime( &dtuUp.pAfn0DF57up->gmwDay.dtMaxWTm, &dau.mmArry[byInd2].Time, TD21 );
						++byInd2;
					}
					if ( uFlagRet.dwFlag&BIT1 )
					{//最小
						GB28_DT02ToLong( &dtuUp.pAfn0DF57up->gmwDay.dtMinW, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_1 );
						GB28_DT18ToTime( &dtuUp.pAfn0DF57up->gmwDay.dtMinWTm, &dau.mmArry[byInd2].Time, TD21 );
						++byInd2;
					}
					//为0时间
					uFlagRet.dwFlag = ReadGRPDaySta( (BYTE)p->pnArray[pnI], &time, 0, 0x01, uValue.dwArry );
					if ( uFlagRet.dwFlag&BIT0 )
					{
						dtuUp.pAfn0DF57up->gmwDay.wWIs0Tm = (WORD)uValue.dwArry[0];
					}

					break;
				case FT_F58://总加组日累计有功电能量（总、费率1~M） 总加组号 3 日冻结
					dtuDwn.pAfn0DF58dwn = (GB28_DATA_AFN0D_F58_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF58up = (GB28_DATA_AFN0D_F58_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF58up->tdDay = dtuDwn.pAfn0DF58dwn->tdDay;
					dtuUp.pAfn0DF58up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF58dwn->tdDay.dtTime, &time, TD12 );

					uFlagRet.dwFlag = ReadGRPStepDayDD( (BYTE)p->pnArray[pnI], 0, 0x1F, &time, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF58up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
				case FT_F59://总加组日累计无功电能量（总、费率1~M） 总加组号 3 日冻结
					dtuDwn.pAfn0DF59dwn = (GB28_DATA_AFN0D_F59_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF59up = (GB28_DATA_AFN0D_F59_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF59up->tdDay = dtuDwn.pAfn0DF59dwn->tdDay;
					dtuUp.pAfn0DF59up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF59dwn->tdDay.dtTime, &time, TD12 );

					uFlagRet.dwFlag = ReadGRPStepDayDD( (BYTE)p->pnArray[pnI], 5, 0x1F, &time, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF59up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
				case FT_F60://总加组月最大、最小有功功率及其发生时间，有功功率为零月累计时间 总加组号 2 月冻结
					dtuDwn.pAfn0DF60dwn = (GB28_DATA_AFN0D_F60_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF60up = (GB28_DATA_AFN0D_F60_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF60up->tdMon = dtuDwn.pAfn0DF60dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF60dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadGRPMonMM( (BYTE)p->pnArray[pnI], &time, 0, 0x03, dau.mmArry );
					byInd2 = 0;
					if ( uFlagRet.dwFlag&BIT0 )
					{//最大
						GB28_DT02ToLong( &dtuUp.pAfn0DF60up->gmwMon.dtMaxW, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_1 );
						GB28_DT18ToTime( &dtuUp.pAfn0DF60up->gmwMon.dtMaxWTm, &dau.mmArry[byInd2].Time, TD21 );
						++byInd2;
					}
					if ( uFlagRet.dwFlag&BIT1 )
					{//最小
						GB28_DT02ToLong( &dtuUp.pAfn0DF60up->gmwMon.dtMinW, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_1 );
						GB28_DT18ToTime( &dtuUp.pAfn0DF60up->gmwMon.dtMinWTm, &dau.mmArry[byInd2].Time, TD21 );
						++byInd2;
					}
					//为0时间
					uFlagRet.dwFlag = ReadGRPMonSta( (BYTE)p->pnArray[pnI], &time, 0, 0x01, uValue.dwArry );
					if ( uFlagRet.dwFlag&BIT0 )
					{
						dtuUp.pAfn0DF60up->gmwMon.wWIs0Tm = (WORD)uValue.dwArry[0];
					}
					break;
				case FT_F61://总加组月累计有功电能量（总、费率1~M） 总加组号 2 月冻结
					dtuDwn.pAfn0DF61dwn = (GB28_DATA_AFN0D_F61_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF61up = (GB28_DATA_AFN0D_F61_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF61up->tdMon = dtuDwn.pAfn0DF61dwn->tdMon;
					dtuUp.pAfn0DF61up->byFLCnt = FL_NUM;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF61dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadGRPStepMonDD( (BYTE)p->pnArray[pnI], 0, 0x1F, &time, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF61up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
				case FT_F62://总加组月累计无功电能量（总、费率1~M） 总加组号 2 月冻结
					dtuDwn.pAfn0DF62dwn = (GB28_DATA_AFN0D_F62_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF62up = (GB28_DATA_AFN0D_F62_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF62up->tdMon = dtuDwn.pAfn0DF62dwn->tdMon;
					dtuUp.pAfn0DF62up->byFLCnt = FL_NUM;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF62dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadGRPStepMonDD( (BYTE)p->pnArray[pnI], 5, 0x1F, &time, uValue.nArry );
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF62up->_byArrayStartAddr;
					MakeDataType03Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT03, uValue.nArry );
					break;
//				case FT_F63://
//					dtuDwn.pAfn0DF63dwn = (GB28_DATA_AFN0D_F63_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF63up = (GB28_DATA_AFN0D_F63_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF63up->tdMon = dtuDwn.pAfn0DF63dwn->tdMon;
//					dtuUp.pAfn0DF63up->byFLCnt = FL_NUM;
//					GB28_DT20ToTime( &dtuDwn.pAfn0DF63dwn->tdMon.dtTime, &time, TD12 );
//					break;
//				case FT_F64://
//					dtuDwn.pAfn0DF64dwn = (GB28_DATA_AFN0D_F64_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF64up = (GB28_DATA_AFN0D_F64_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF64up->tdMon = dtuDwn.pAfn0DF64dwn->tdMon;
//					dtuUp.pAfn0DF64up->byFLCnt = FL_NUM;
//					GB28_DT20ToTime( &dtuDwn.pAfn0DF64dwn->tdMon.dtTime, &time, TD12 );
//					break;
				case FT_F65://总加组超功率定值的月累计时间、月累计电能量 总加组号 2 月冻结
					dtuDwn.pAfn0DF65dwn = (GB28_DATA_AFN0D_F65_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF65up = (GB28_DATA_AFN0D_F65_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF65up->tdMon = dtuDwn.pAfn0DF65dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF65dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadGRPMonSta( (BYTE)p->pnArray[pnI], &time, 0, BIT1|BIT3, uValue.dwArry );
					byInd2 = 0;
					if ( uFlagRet.dwFlag&BIT1 )
					{
						dtuUp.pAfn0DF65up->wWOverMonTm = (WORD)uValue.dwArry[byInd2++];
					}
					if ( uFlagRet.dwFlag&BIT3 )
					{
						GB28_DT03ToLong( &dtuUp.pAfn0DF65up->dtWOverMonDL, (long*)&uValue.dwArry[byInd2++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
					}
					break;
				case FT_F66://总加组超月电能量定值的月累计时间、累计电能量 总加组号 2 月冻结
					dtuDwn.pAfn0DF66dwn = (GB28_DATA_AFN0D_F66_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF66up = (GB28_DATA_AFN0D_F66_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF66up->tdMon = dtuDwn.pAfn0DF66dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF66dwn->tdMon.dtTime, &time, TD12 );
					uFlagRet.dwFlag = ReadGRPMonSta( (BYTE)p->pnArray[pnI], &time, 0, BIT2|BIT4, uValue.dwArry );
					byInd2 = 0;
					if ( uFlagRet.dwFlag&BIT2 )
					{
						dtuUp.pAfn0DF66up->wDLOverMonTm = (WORD)uValue.dwArry[byInd2++];
					}
					if ( uFlagRet.dwFlag&BIT4 )
					{
						GB28_DT03ToLong( &dtuUp.pAfn0DF66up->dtDLOverMonDL, (long*)&uValue.dwArry[byInd2++], DU_KWH_LI, TD21, M_1 );//0.001kWh//1kWh
					}
					break;

				case FT_F73://总加组有功功率曲线 总加组号 7 曲线
					dtuDwn.pAfn0DF73dwn = (GB28_DATA_AFN0D_F73_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF73up = (GB28_DATA_AFN0D_F73_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_GRP, &dtuDwn.pAfn0DF73dwn->tdCurve, FnArray[FnI], (BYTE)p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF73up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF73up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF73dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF73up->tdCurve.dtTime, &time, TD12 );
					
					dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0DF73up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF73up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF73up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadGRPHYC( (BYTE)p->pnArray[pnI], &time, 0, BIT0, uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT02ToLong( dtuDTUp.pDT02, (long*)&uValue.nArry[0], TD21, M_1 );
							}
							++dtuDTUp.pDT02;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF73up->tdCurve.dtTime, &time, TD21 );
						dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0DF73up->_byArrayStartAddr;
					}
					break;
				case FT_F74://总加组无功功率曲线 总加组号 7 曲线
					dtuDwn.pAfn0DF74dwn = (GB28_DATA_AFN0D_F74_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF74up = (GB28_DATA_AFN0D_F74_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_GRP, &dtuDwn.pAfn0DF74dwn->tdCurve, FnArray[FnI], (BYTE)p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF74up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF74up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF74dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF74up->tdCurve.dtTime, &time, TD12 );
					dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0DF74up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF74up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF74up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadGRPHYC( (BYTE)p->pnArray[pnI], &time, 1, BIT0, uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT02ToLong( dtuDTUp.pDT02, (long*)&uValue.nArry[0], TD21, M_1 );
							}
							++dtuDTUp.pDT02;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF74up->tdCurve.dtTime, &time, TD21 );
						dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0DF74up->_byArrayStartAddr;
					}
					break;
				case FT_F75://总加组有功电能量曲线 总加组号 7 曲线
					dtuDwn.pAfn0DF75dwn = (GB28_DATA_AFN0D_F75_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF75up = (GB28_DATA_AFN0D_F75_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_GRP, &dtuDwn.pAfn0DF75dwn->tdCurve, FnArray[FnI], (BYTE)p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF75up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF75up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF75dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF75up->tdCurve.dtTime, &time, TD12 );
					
					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF75up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF75up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF75up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadGRPStepDD( (BYTE)p->pnArray[pnI], 0, BIT0, &time, (WORD)(byInd2*byR), uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT03ToLong( dtuDTUp.pDT03, (long*)&uValue.nArry[0], DU_KWH_LI, TD21, M_1 );//1kWh
							}
							++dtuDTUp.pDT03;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF75up->tdCurve.dtTime, &time, TD21 );
						dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF75up->_byArrayStartAddr;
					}
					break;
				case FT_F76://总加组无功电能量曲线 总加组号 7 曲线
					dtuDwn.pAfn0DF76dwn = (GB28_DATA_AFN0D_F76_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF76up = (GB28_DATA_AFN0D_F76_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_GRP, &dtuDwn.pAfn0DF76dwn->tdCurve, FnArray[FnI], (BYTE)p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF76up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF76up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF76dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF76up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF76up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF76up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF76up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadGRPStepDD( (BYTE)p->pnArray[pnI], 5, BIT0, &time, (WORD)(byInd2*byR), uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT03ToLong( dtuDTUp.pDT03, (long*)&uValue.nArry[0], DU_KWH_LI, TD21, M_1 );//1kWh
							}
							++dtuDTUp.pDT03;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF76up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT03 = (GB28_DATA_TYPE_03*)&dtuUp.pAfn0DF76up->_byArrayStartAddr;
					}
					break;
//				case FT_F77://
//					dtuDwn.pAfn0DF77dwn = (GB28_DATA_AFN0D_F77_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF77up = (GB28_DATA_AFN0D_F77_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF77up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF77dwn->tdCurve );
//					GB28_DT15ToTime( &dtuUp.pAfn0DF77up->tdCurve.dtTime, &time, TD12 );
//					break;
//				case FT_F78://
//					dtuDwn.pAfn0DF78dwn = (GB28_DATA_AFN0D_F78_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF78up = (GB28_DATA_AFN0D_F78_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF78up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF78dwn->tdCurve );
//					GB28_DT15ToTime( &dtuUp.pAfn0DF78up->tdCurve.dtTime, &time, TD12 );
//					break;
//				case FT_F79://
//					dtuDwn.pAfn0DF79dwn = (GB28_DATA_AFN0D_F79_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF79up = (GB28_DATA_AFN0D_F79_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF79up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF79dwn->tdCurve );
//					GB28_DT15ToTime( &dtuUp.pAfn0DF79up->tdCurve.dtTime, &time, TD12 );
//					break;
//				case FT_F80://
//					dtuDwn.pAfn0DF80dwn = (GB28_DATA_AFN0D_F80_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF80up = (GB28_DATA_AFN0D_F80_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF80up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF80dwn->tdCurve );
//					GB28_DT15ToTime( &dtuUp.pAfn0DF80up->tdCurve.dtTime, &time, TD12 );
//					break;
				case FT_F81://有功功率曲线 测量点号 7 曲线
				case FT_F82://A 相有功功率曲线 测量点号 7 曲线
				case FT_F83://B 相有功功率曲线 测量点号 7 曲线
				case FT_F84://C 相有功功率曲线 测量点号 7 曲线
				case FT_F85://无功功率曲线 测量点号 7 曲线
				case FT_F86://A 相无功功率曲线 测量点号 7 曲线
				case FT_F87://B 相无功功率曲线 测量点号 7 曲线
				case FT_F88://C 相无功功率曲线 测量点号 7 曲线
					dtuDwn.pAfn0DF81dwn = (GB28_DATA_AFN0D_F81_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF81up = (GB28_DATA_AFN0D_F81_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF81dwn->tdCurve, FnArray[FnI], (BYTE)p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF81up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF81up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF81dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF81up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT09 = (GB28_DATA_TYPE_09*)&dtuUp.pAfn0DF81up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF81up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF81up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHYC( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F81+6), BIT0, uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT09ToLong( dtuDTUp.pDT09, (long*)&uValue.nArry[0], TD21, M_1 );
							}
							++dtuDTUp.pDT09;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF81up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT09 = (GB28_DATA_TYPE_09*)&dtuUp.pAfn0DF81up->_byArrayStartAddr;
					}
					break;
				case FT_F89://A 相电压曲线 测量点号 7 曲线
				case FT_F90://B 相电压曲线 测量点号 7 曲线
				case FT_F91://C 相电压曲线 测量点号 7 曲线
					dtuDwn.pAfn0DF89dwn = (GB28_DATA_AFN0D_F89_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF89up = (GB28_DATA_AFN0D_F89_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF89dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF89up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF89up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF89dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF89up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT07 = (GB28_DATA_TYPE_07*)&dtuUp.pAfn0DF89up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF89up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF89up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHYC( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F89), BIT0, uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT07ToDW( dtuDTUp.pDT07, (DWORD*)&uValue.nArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT07;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF89up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT07 = (GB28_DATA_TYPE_07*)&dtuUp.pAfn0DF89up->_byArrayStartAddr;
					}
					break;
				case FT_F92://A 相电流曲线 测量点号 7 曲线
				case FT_F93://B 相电流曲线 测量点号 7 曲线
				case FT_F94://C 相电流曲线 测量点号 7 曲线
					dtuDwn.pAfn0DF92dwn = (GB28_DATA_AFN0D_F92_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF92up = (GB28_DATA_AFN0D_F92_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF92dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF92up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF92up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF92dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF92up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT25 = (GB28_DATA_TYPE_25*)&dtuUp.pAfn0DF92up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF92up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF92up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHYC( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F92+3), BIT0, uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT25ToLong( dtuDTUp.pDT25, (long*)&uValue.nArry[0], TD21, M_1 );
							}
							++dtuDTUp.pDT25;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF92up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT25 = (GB28_DATA_TYPE_25*)&dtuUp.pAfn0DF92up->_byArrayStartAddr;
					}
					break;
				case FT_F95://零序电流曲线 测量点号 7 曲线
					dtuDwn.pAfn0DF95dwn = (GB28_DATA_AFN0D_F95_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF95up = (GB28_DATA_AFN0D_F95_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF95dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF95up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF95up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF95dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF95up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT25 = (GB28_DATA_TYPE_25*)&dtuUp.pAfn0DF95up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF95up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF95up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHYC( p->pnArray[pnI], &time, 18, BIT0, uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT25ToLong( dtuDTUp.pDT25, (long*)&uValue.nArry[0], TD21, M_1 );
							}
							++dtuDTUp.pDT25;
								if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF95up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT25 = (GB28_DATA_TYPE_25*)&dtuUp.pAfn0DF95up->_byArrayStartAddr;
					}
					break;
//				case FT_F96://
//					dtuDwn.pAfn0DF96dwn = (GB28_DATA_AFN0D_F96_DWN*)Data( &shBaseDwn );
//					dtuUp.pAfn0DF96up = (GB28_DATA_AFN0D_F96_UP*)Data( &shBaseUp );
//
//					dtuUp.pAfn0DF96up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF96dwn->tdCurve );
//					GB28_DT15ToTime( &dtuUp.pAfn0DF96up->tdCurve.dtTime, &time, TD12 );
//					break;
				case FT_F97://正向有功总电能量 测量点号 7 曲线
					dtuDwn.pAfn0DF97dwn = (GB28_DATA_AFN0D_F97_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF97up = (GB28_DATA_AFN0D_F97_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF97dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF97up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF97up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF97dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF97up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF97up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF97up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF97up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPStepCI( p->pnArray[pnI], &time, 0, BIT0, (WORD)(byInd2*byR), uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT13;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF97up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF97up->_byArrayStartAddr;
					}
					break;
				case FT_F98://正向无功总电能量 测量点号 7 曲线
					dtuDwn.pAfn0DF98dwn = (GB28_DATA_AFN0D_F98_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF98up = (GB28_DATA_AFN0D_F98_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF98dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF98up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF98up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF98dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF98up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF98up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF98up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF98up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPStepCI( p->pnArray[pnI], &time, 10, BIT0, (WORD)(byInd2*byR), uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT13;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF98up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF98up->_byArrayStartAddr;
					}
					break;
				case FT_F99://反向有功总电能量 测量点号 7 曲线
					dtuDwn.pAfn0DF99dwn = (GB28_DATA_AFN0D_F99_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF99up = (GB28_DATA_AFN0D_F99_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF99dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF99up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF99up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF99dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF99up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF99up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF99up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF99up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPStepCI( p->pnArray[pnI], &time, 5, BIT0, (WORD)(byInd2*byR), uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT13;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF99up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF99up->_byArrayStartAddr;
					}
					break;
				case FT_F100://反向无功总电能量 测量点号 7 曲线
					dtuDwn.pAfn0DF100dwn = (GB28_DATA_AFN0D_F100_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF100up = (GB28_DATA_AFN0D_F100_UP*)Data( &shBaseUp );

					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF100dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF100up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF100up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF100dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF100up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF100up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF100up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF100up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPStepCI( p->pnArray[pnI], &time, 15, BIT0, (WORD)(byInd2*byR), uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT13ToDW( dtuDTUp.pDT13, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT13;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF100up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT13 = (GB28_DATA_TYPE_13*)&dtuUp.pAfn0DF100up->_byArrayStartAddr;
					}
					break;
				case FT_F101://正向有功总电能示值 测量点号 7 曲线
					dtuDwn.pAfn0DF101dwn = (GB28_DATA_AFN0D_F101_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF101up = (GB28_DATA_AFN0D_F101_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF101dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF101up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF101up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF101dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF101up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF101up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF101up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF101up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHCI( p->pnArray[pnI], &time, 0, BIT0, uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT11;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF101up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF101up->_byArrayStartAddr;
					}
					break;
				case FT_F102://正向无功总电能示值 测量点号 7 曲线
					dtuDwn.pAfn0DF102dwn = (GB28_DATA_AFN0D_F102_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF102up = (GB28_DATA_AFN0D_F102_UP*)Data( &shBaseUp );

					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF102dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF102up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF102up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF102dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF102up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF102up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF102up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF102up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHCI( p->pnArray[pnI], &time, 10, BIT0, uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT11;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF102up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF102up->_byArrayStartAddr;
					}
					break;
				case FT_F103://反向有功总电能示值 测量点号 7 曲线
					dtuDwn.pAfn0DF103dwn = (GB28_DATA_AFN0D_F103_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF103up = (GB28_DATA_AFN0D_F103_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF103dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF103up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF103up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF103dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF103up->tdCurve.dtTime, &time, TD12 );
			
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF103up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF103up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF103up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHCI( p->pnArray[pnI], &time, 5, BIT0, uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT11;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF103up->tdCurve.dtTime, &time, TD21 );
				
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF103up->_byArrayStartAddr;
					}
					break;
				case FT_F104://反向无功总电能示值 测量点号 7 曲线
					dtuDwn.pAfn0DF104dwn = (GB28_DATA_AFN0D_F104_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF104up = (GB28_DATA_AFN0D_F104_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF104dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF104up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF104up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF104dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF104up->tdCurve.dtTime, &time, TD12 );
				
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF104up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF104up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF104up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHCI( p->pnArray[pnI], &time, 15, BIT0, uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT11;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF104up->tdCurve.dtTime, &time, TD21 );
					
						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF104up->_byArrayStartAddr;
					}
					break;
				case FT_F105://总功率因数 测量点号 7 曲线
				case FT_F106://A 相功率因数 测量点号 7 曲线
				case FT_F107://B 相功率因数 测量点号 7 曲线
				case FT_F108://C 相功率因数 测量点号 7 曲线
					dtuDwn.pAfn0DF105dwn = (GB28_DATA_AFN0D_F105_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF105up = (GB28_DATA_AFN0D_F105_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF105dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF105up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF105up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF105dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF105up->tdCurve.dtTime, &time, TD12 );
	
					dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF105up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF105up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF105up->tdCurve.byPointNum; ++byInd )
						{
							uFlagRet.dwFlag = ReadMPHYC( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F105+14), BIT0, uValue.nArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT05ToLong( dtuDTUp.pDT05, (long*)&uValue.nArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT05;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF105up->tdCurve.dtTime, &time, TD21 );
		
						dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF105up->_byArrayStartAddr;
					}
					break;
				case FT_F109://电压相位角曲线	测量点号
					dtuDwn.pAfn0DF109dwn = (GB28_DATA_AFN0D_F109_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF109up = (GB28_DATA_AFN0D_F109_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF109dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF109up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF109up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF109dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF109up->tdCurve.dtTime, &time, TD12 );
	
					dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF109up->_byArrayStartAddr;
					byStep = GetFreezePointStep(dtuUp.pAfn0DF109up->tdCurve.byDensity);
					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( dwStart=0; dwStart<dtuUp.pAfn0DF109up->tdCurve.byPointNum; ++dwStart )
						{
							uFlagRet.dwFlag = ReadMPHYC( p->pnArray[pnI], &time, 19, 0x07, uValue.nArry );
							for ( byInd=0, byInd2=0; byInd<3; ++byInd )
							{
								if ( uFlagRet.dwFlag&(1<<byInd) )
								{
									GB28_DT05ToLong( &dtuDTUp.pDT05[byInd], (long*)&uValue.nArry[byInd2++], TD21, M_10 );
								}
							}
							dtuDTUp.pDT05 += 3;
							if( !GetCurveNextPoint( &time, byStep, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF109up->tdCurve.dtTime, &time, TD21 );
		
						dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF109up->_byArrayStartAddr;
					}
					break;
				case FT_F110://电流相位角曲线	测量点号
					dtuDwn.pAfn0DF110dwn = (GB28_DATA_AFN0D_F110_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF110up = (GB28_DATA_AFN0D_F110_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF110dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF110up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF110up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF110dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF110up->tdCurve.dtTime, &time, TD12 );
	
					dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF110up->_byArrayStartAddr;
					byStep = GetFreezePointStep(dtuUp.pAfn0DF110up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( dwStart=0; dwStart<dtuUp.pAfn0DF109up->tdCurve.byPointNum; ++dwStart )
						{
							uFlagRet.dwFlag = ReadMPHYC( p->pnArray[pnI], &time, 22, 0x07, uValue.nArry );
							for ( byInd=0, byInd2=0; byInd<3; ++byInd )
							{
								if ( uFlagRet.dwFlag&(1<<byInd) )
								{
									GB28_DT05ToLong( &dtuDTUp.pDT05[byInd], (long*)&uValue.nArry[byInd2++], TD21, M_10 );
								}
							}
							dtuDTUp.pDT05 += 3;
							if( !GetCurveNextPoint( &time, byStep, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF110up->tdCurve.dtTime, &time, TD21 );
		
						dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF110up->_byArrayStartAddr;
					}
					break;

				case FT_F113://A 相2~19 次谐波电流日最大值及发生时间 测量点号 3 日冻结
				case FT_F114://B 相2~19 次谐波电流日最大值及发生时间 测量点号 3 日冻结
				case FT_F115://C 相2~19 次谐波电流日最大值及发生时间 测量点号 3 日冻结
					dtuDwn.pAfn0DF113dwn = (GB28_DATA_AFN0D_F113_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF113up = (GB28_DATA_AFN0D_F113_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF113up->tdDay = dtuDwn.pAfn0DF113dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF113dwn->tdDay.dtTime, &time, TD12 );

					uFlagRet.dwFlag = ReadMPXBDayMM( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F113)*20, 0xFFFFD, dau.mmArry );
					byInd2 = 0;
					//总
					if ( uFlagRet.dwFlag&BIT0 ) 
					{
						GB28_DT06ToLong( &dtuUp.pAfn0DF113up->xiDayTotal.dtMaxVal, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_10 );//0.001A
						GB28_DT17ToTime( &dtuUp.pAfn0DF113up->xiDayTotal.dtMaxTm, &dau.mmArry[byInd2].Time, TD21 );
						++byInd2;
					}
					//2-19
					for ( byInd=0; byInd<XB_NUM-1; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<(2+byInd)) ) 
						{
							GB28_DT06ToLong( &dtuUp.pAfn0DF113up->xiDay[byInd].dtMaxVal, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_10 );//0.001A
							GB28_DT17ToTime( &dtuUp.pAfn0DF113up->xiDay[byInd].dtMaxTm, &dau.mmArry[byInd2].Time, TD21 );
							++byInd2;
						}
					}
					break;
				case FT_F116://A 相2~19 次谐波电压含有率及总畸变率日最大值及发生时间 测量点号 3 日冻结
				case FT_F117://B 相2~19 次谐波电压含有率及总畸变率日最大值及发生时间 测量点号 3 日冻结
				case FT_F118://C 相2~19 次谐波电压含有率及总畸变率日最大值及发生时间 测量点号 3 日冻结
					dtuDwn.pAfn0DF116dwn = (GB28_DATA_AFN0D_F116_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF116up = (GB28_DATA_AFN0D_F116_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF116up->tdDay = dtuDwn.pAfn0DF116dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF116dwn->tdDay.dtTime, &time, TD12 );
					
					uFlagRet.dwFlag = ReadMPXBDayMM( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F116)*20, 0xFFFFD, dau.mmArry );
					byInd2 = 0;
					//总
					if ( uFlagRet.dwFlag&BIT0 ) 
					{
						GB28_DT05ToLong( &dtuUp.pAfn0DF116up->xvDayTotal.dtMaxVal, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_10 );//0.001A
						GB28_DT17ToTime( &dtuUp.pAfn0DF116up->xvDayTotal.dtMaxTm, &dau.mmArry[byInd2].Time, TD21 );
						++byInd2;
					}
					//2-19
					for ( byInd=0; byInd<XB_NUM-1; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<(2+byInd)) ) 
						{
							GB28_DT05ToLong( &dtuUp.pAfn0DF116up->xvDay[byInd].dtMaxVal, (long*)&dau.mmArry[byInd2].dwValue, TD21, M_10 );//0.001A
							GB28_DT17ToTime( &dtuUp.pAfn0DF116up->xvDay[byInd].dtMaxTm, &dau.mmArry[byInd2].Time, TD21 );
							++byInd2;
						}
					}
					break;

				case FT_F121://A 相谐波越限日统计数据 测量点号 3 日冻结
				case FT_F122://B 相谐波越限日统计数据 测量点号 3 日冻结
				case FT_F123://C 相谐波越限日统计数据 测量点号 3 日冻结
					dtuDwn.pAfn0DF121dwn = (GB28_DATA_AFN0D_F121_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF121up = (GB28_DATA_AFN0D_F121_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF121up->tdDay = dtuDwn.pAfn0DF121dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF121dwn->tdDay.dtTime, &time, TD12 );
					dtuUp.pAfn0DF121up->byXBCnt = XB_NUM;

					//电压含有率
					uFlagRet.dwFlag = ReadMPXBDaySta( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F121)*20, 0xFFFFD, uValue.dwArry );

					byInd2 = 0;
					//总
					if ( uFlagRet.dwFlag&BIT0 ) 
					{
						dtuUp.pAfn0DF121up->wVPerTm[0] = (WORD)uValue.dwArry[byInd2++];
					}
					//2-19
					for ( byInd=0; byInd<XB_NUM-1; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<(2+byInd)) ) 
						{
							dtuUp.pAfn0DF121up->wVPerTm[1+byInd] = (WORD)uValue.dwArry[byInd2++];
						}
					}
					//谐波电流
					uFlagRet.dwFlag = ReadMPXBDaySta( p->pnArray[pnI], &time, (FnArray[FnI]-FT_F121+3)*20, 0xFFFFD, uValue.dwArry );
					byInd2 = 0;
					//总
					if ( uFlagRet.dwFlag&BIT0 ) 
					{
						dtuUp.pAfn0DF121up->wIPerTm[0] = (WORD)uValue.dwArry[byInd2++];
					}
					//2-19
					for ( byInd=0; byInd<XB_NUM-1; ++byInd )
					{
						if ( uFlagRet.dwFlag&(1<<(2+byInd)) ) 
						{
							dtuUp.pAfn0DF121up->wIPerTm[1+byInd] = (WORD)uValue.dwArry[byInd2++];
						}
					}
					break;
				case FT_F124:// A相谐波电压含有率、谐波电流95%概率值  测量点号 3 日冻结
				case FT_F125:// B相谐波电压含有率、谐波电流95%概率值  测量点号 3 日冻结
				case FT_F126:// C相谐波电压含有率、谐波电流95%概率值  测量点号 3 日冻结
					dtuDwn.pAfn0DF124dwn = (GB28_DATA_AFN0D_F124_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF124up = (GB28_DATA_AFN0D_F124_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF124up->tdDay = dtuDwn.pAfn0DF124dwn->tdDay; 
					GB28_DT20ToTime( &dtuDwn.pAfn0DF124dwn->tdDay.dtTime, &time, TD12 );
					dtuUp.pAfn0DF124up->byXBCnt = XB_NUM;

					//总畸变电压含有率95%概率值
					uFlagRet.dwFlag = ReadMPXBDay95Prob( p->pnArray[pnI], &time, (DWORD)(FnArray[FnI]-FT_F124), 0x3FFFF7, uValue.dwArry);
					for ( byInd1=0,byInd2=0; byInd1<3; byInd1++)
					{//总、奇、偶
						if ( uFlagRet.dwFlag&(1<<byInd1) )
						{
							GB28_DT05ToLong( &dtuUp.pAfn0DF124up->VHamContProbValue[byInd1].dtUHamony, (long*)&uValue.dwArry[byInd2++], TD21, M_10 );
						}
					}
					for ( byInd1=4; byInd1<XB_NUM+3; byInd1++)
					{//2~19次
						if ( uFlagRet.dwFlag&(1<<byInd1) )
						{
							GB28_DT05ToLong( &dtuUp.pAfn0DF124up->VHamContProbValue[byInd1-1].dtUHamony, (long*)&uValue.dwArry[byInd2++], TD21, M_10 );
						}
					}

					//电流95%概率值
					uFlagRet.dwFlag = ReadMPXBDay95Prob( p->pnArray[pnI], &time, (DWORD)(FnArray[FnI]-FT_F124)+9, 0x7FFFF, uValue.dwArry);
					for ( byInd=0,byInd2=0; byInd<XB_NUM; byInd++)
					{//总、2~19次
						if ( uFlagRet.dwFlag&(1<<byInd) )
						{
							GB28_DT06ToLong( &dtuUp.pAfn0DF124up->IHamProbValue[byInd].dtIHamony, (long*)&uValue.dwArry[byInd2++], TD21, M_10 );
						}
					}
					break;
				case FT_F129://直流模拟量越限日累计时间、最大/最小值及发生时间 直流模拟量点号 3 日冻结
					dtuDwn.pAfn0DF129dwn = (GB28_DATA_AFN0D_F129_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF129up = (GB28_DATA_AFN0D_F129_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF129up->tdDay = dtuDwn.pAfn0DF129dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF129dwn->tdDay.dtTime, &time, TD12 );
					break;
				case FT_F130://直流模拟量越限月累计时间、最大/最小值及发生时间 直流模拟量点号 2 月冻结
					dtuDwn.pAfn0DF130dwn = (GB28_DATA_AFN0D_F130_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF130up = (GB28_DATA_AFN0D_F130_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF130up->tdMon = dtuDwn.pAfn0DF130dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF130dwn->tdMon.dtTime, &time, TD12 );
					break;

				case FT_F138://直流模拟量数据曲线直流模拟量点号 7 曲线
					dtuDwn.pAfn0DF138dwn = (GB28_DATA_AFN0D_F138_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF138up = (GB28_DATA_AFN0D_F138_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_SIM, &dtuDwn.pAfn0DF138dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF138up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF138up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF138dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF138up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0DF138up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF138up->tdCurve.byDensity);

					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF138up->tdCurve.byPointNum; ++byInd )
						{
							if ( ReadAnalogHData( (BYTE)p->pnArray[pnI], &time, uValue.wArry ) )
							{
								uValue.lArry[0] = uValue.wArry[0]*GetSimMulit( (BYTE)p->pnArray[pnI] );
								GB28_DT02ToLong( dtuDTUp.pDT02, &uValue.lArry[0], TD21, M_1 );
							}
							++dtuDTUp.pDT02;
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF138up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT02 = (GB28_DATA_TYPE_02*)&dtuUp.pAfn0DF138up->_byArrayStartAddr;
					}
					break;

				case FT_F145://一象限无功总电能示值曲线	测量点号
				case FT_F146://四象限无功总电能示值曲线	测量点号
				case FT_F147://二象限无功总电能示值曲线	测量点号
				case FT_F148://三象限无功总电能示值曲线	测量点号
					dtuDwn.pAfn0DF145dwn = (GB28_DATA_AFN0D_F145_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF145up = (GB28_DATA_AFN0D_F145_UP*)Data( &shBaseUp );
					MakeFirstCurveFrm( &cfs );
					if ( bIsZDSB ) 
					{//主动上报,根据配置得到冻结密度和数据点数
						if ( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF145dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm ) )
						{
							dtuUp.pAfn0DF145up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF145up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF145dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF145up->tdCurve.dtTime, &time, TD12 );

					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF145up->_byArrayStartAddr;
					byInd2 = GetFreezePointStep(dtuUp.pAfn0DF145up->tdCurve.byDensity);
					if ( FnArray[FnI] == FT_F145 )
					{
						dwStart = 20;
					}
					else if ( FnArray[FnI] == FT_F146 )
					{
						dwStart = 35;
					}
					else if ( FnArray[FnI] == FT_F147 )
					{
						dwStart = 25;
					}
					else if ( FnArray[FnI] == FT_F148 )
					{
						dwStart = 30;
					}


					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF145up->tdCurve.byPointNum; ++byInd )
						{ 
							uFlagRet.dwFlag = ReadMPHCI( p->pnArray[pnI], &time, dwStart, BIT0, uValue.dwArry );
							if ( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT11ToDW( dtuDTUp.pDT11, &uValue.dwArry[0], TD21, M_10 );
							}
							++dtuDTUp.pDT11;
							
							if( !GetCurveNextPoint( &time, byInd2, byR ) )
							{
								break;
							}
						}
						if ( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}
						GB28_DT15ToTime( &dtuUp.pAfn0DF145up->tdCurve.dtTime, &time, TD21 );

						dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF145up->_byArrayStartAddr;
					}
					break;

				case FT_F153://日冻结测量点分相正向有功电能示值
					dtuDwn.pAfn0DF153dwn = (GB28_DATA_AFN0D_F153_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF153up = (GB28_DATA_AFN0D_F153_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF153up->tdDay = dtuDwn.pAfn0DF153dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF153dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,40, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF153up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF153up->dtCBTime,&time, TD21);
					}
					//正向有功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 40, 0x07, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT14ToDW( &dtuUp.pAfn0DF153up->dtYG[byInd], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					break;
				case FT_F154://日冻结测量点分相正向无功电能示值
					dtuDwn.pAfn0DF154dwn = (GB28_DATA_AFN0D_F154_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF154up = (GB28_DATA_AFN0D_F154_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF154up->tdDay = dtuDwn.pAfn0DF154dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF154dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,46, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF154up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF154up->dtCBTime,&time, TD21);
					}
					//正向无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 46, 0x07, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT11ToDW( &dtuUp.pAfn0DF154up->dtWG[byInd], &uValue.dwArry[byInd2++], TD21, M_10 );
						}
					}
					break;
				case FT_F155://日冻结测量点分相反向有功电能示值
					dtuDwn.pAfn0DF155dwn = (GB28_DATA_AFN0D_F155_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF155up = (GB28_DATA_AFN0D_F155_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF155up->tdDay = dtuDwn.pAfn0DF155dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF155dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,43, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF155up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF155up->dtCBTime,&time, TD21);
					}
					//反向有功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 43, 0x07, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT14ToDW( &dtuUp.pAfn0DF155up->dtYG[byInd], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					break;
				case FT_F156://日冻结测量点分相反向无功电能示值
					dtuDwn.pAfn0DF156dwn = (GB28_DATA_AFN0D_F156_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF156up = (GB28_DATA_AFN0D_F156_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF156up->tdDay = dtuDwn.pAfn0DF156dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF156dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,49, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF156up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF156up->dtCBTime,&time, TD21);
					}
					//反向无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 49, 0x07, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT11ToDW( &dtuUp.pAfn0DF156up->dtWG[byInd], &uValue.dwArry[byInd2++], TD21, M_10 );
						}
					}
					break;
				case FT_F157://月冻结测量点分相正向有功电能示值
					dtuDwn.pAfn0DF157dwn = (GB28_DATA_AFN0D_F157_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF157up = (GB28_DATA_AFN0D_F157_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF157up->tdMon = dtuDwn.pAfn0DF157dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF157dwn->tdMon.dtTime, &time, TD12 );
					//if ( ReadMPHOther( p->pnArray[pnI], &time, 0, BIT1, uValue.dwArry ) )
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,40, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF157up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF157up->dtCBTime,&time, TD21);
					}
					//正向有功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 40, 0x7, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT14ToDW( &dtuUp.pAfn0DF157up->dtYG[byInd], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					break;
				case FT_F158://月冻结测量点分相正向无功电能示值
					dtuDwn.pAfn0DF158dwn = (GB28_DATA_AFN0D_F158_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF158up = (GB28_DATA_AFN0D_F158_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF158up->tdMon = dtuDwn.pAfn0DF158dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF158dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,46, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF158up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF157up->dtCBTime,&time, TD21);
					}
					//正向无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 46, 0x7, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT11ToDW( &dtuUp.pAfn0DF158up->dtWG[byInd], &uValue.dwArry[byInd2++], TD21, M_10 );
						}
					}
					break;
				case FT_F159://月冻结测量点分相反向有功电能示值
					dtuDwn.pAfn0DF159dwn = (GB28_DATA_AFN0D_F159_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF159up = (GB28_DATA_AFN0D_F159_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF159up->tdMon = dtuDwn.pAfn0DF159dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF159dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,43, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF159up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF159up->dtCBTime,&time, TD21);
					}
					//正向有功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 43, 0x7, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT14ToDW( &dtuUp.pAfn0DF159up->dtYG[byInd], &uValue.dwArry[byInd2++], TD21 );
						}
					}
					break;
				case FT_F160://月冻结测量点分相反向无功电能示值
					dtuDwn.pAfn0DF160dwn = (GB28_DATA_AFN0D_F160_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF160up = (GB28_DATA_AFN0D_F160_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF160up->tdMon = dtuDwn.pAfn0DF160dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF160dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,49, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF160up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF160up->dtCBTime,&time, TD21);
					}
					//正向无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 49, 0x7, uValue.dwArry );
					for( byInd=0, byInd2=0; byInd<3; ++byInd)
					{
						if ( uFlagRet.dwFlag&(1<<byInd))
						{
							GB28_DT11ToDW( &dtuUp.pAfn0DF160up->dtWG[byInd], &uValue.dwArry[byInd2++], TD21, M_10 );
						}
					}
					break;

				case FT_F161://	正向有功电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF161dwn = (GB28_DATA_AFN0D_F161_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF161up = (GB28_DATA_AFN0D_F161_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF161up->tdDay = dtuDwn.pAfn0DF161dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF161dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF161up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF161up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF161up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF161up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;
				case FT_F162://	正向无功（组合无功1）电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF162dwn = (GB28_DATA_AFN0D_F162_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF162up = (GB28_DATA_AFN0D_F162_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF162up->tdDay = dtuDwn.pAfn0DF162dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF162dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,10, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF162up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF162up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF162up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF162up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F163://	反向有功电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF163dwn = (GB28_DATA_AFN0D_F163_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF163up = (GB28_DATA_AFN0D_F163_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF163up->tdDay = dtuDwn.pAfn0DF163dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF163dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF163up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF163up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF163up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF163up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;
				case FT_F164://	反向无功（组合无功1）电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF164dwn = (GB28_DATA_AFN0D_F164_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF164up = (GB28_DATA_AFN0D_F164_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF164up->tdDay = dtuDwn.pAfn0DF164dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF164dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,15, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF164up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF164up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF164up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF164up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F165://	一象限无功电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF165dwn = (GB28_DATA_AFN0D_F165_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF165up = (GB28_DATA_AFN0D_F165_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF165up->tdDay = dtuDwn.pAfn0DF165dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF165dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,20, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF165up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF165up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF165up->byFLCnt = FL_NUM;
					//一象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 20, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF165up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F166://	二象限无功电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF166dwn = (GB28_DATA_AFN0D_F166_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF166up = (GB28_DATA_AFN0D_F166_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF166up->tdDay = dtuDwn.pAfn0DF166dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF166dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,25, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF166up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF166up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF166up->byFLCnt = FL_NUM;
					//二象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 25, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF166up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F167://	三象限无功电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF167dwn = (GB28_DATA_AFN0D_F167_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF167up = (GB28_DATA_AFN0D_F167_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF167up->tdDay = dtuDwn.pAfn0DF167dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF167dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,30, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF167up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF167up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF167up->byFLCnt = FL_NUM;
					//三象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 30, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF167up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F168://	四象限无功电能示值（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF168dwn = (GB28_DATA_AFN0D_F168_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF168up = (GB28_DATA_AFN0D_F168_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF168up->tdDay = dtuDwn.pAfn0DF168dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF168dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_CI,&time,35, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF168up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF168up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF168up->byFLCnt = FL_NUM;
					//四象限无功
					uFlagRet.dwFlag = ReadMPDHCI( p->pnArray[pnI], &time, 35, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF168up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F169://	正向有功电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF169dwn = (GB28_DATA_AFN0D_F169_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF169up = (GB28_DATA_AFN0D_F169_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF169up->tdDay = dtuDwn.pAfn0DF169dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF169up->byFLCnt = 0;
						break;
					}
					if ( (uValue.dwArry[0]&(1<<(Bcd2Bin(dtuUp.pAfn0DF169up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF169up->byFLCnt = 0;
						break;
					}
					dtuUp.pAfn0DF169up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF169dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					//time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF169up->dtCBTime, &time, TD21 );
					//正向有功
					uFlagRet.dwFlag = /*ReadMPHLMCI*/ReadMPHCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF169up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;
				case FT_F170://	正向无功（组合无功1）电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF170dwn = (GB28_DATA_AFN0D_F170_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF170up = (GB28_DATA_AFN0D_F170_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF170up->tdDay = dtuDwn.pAfn0DF170dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF170up->byFLCnt = FL_NUM;
						break;
					}
					if ( (uValue.dwArry[0]&(1<<(Bcd2Bin(dtuUp.pAfn0DF170up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF170up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF170up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF170dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF170up->dtCBTime, &time, TD21 );
					//正向无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF170up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F171://	反向有功电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF171dwn = (GB28_DATA_AFN0D_F171_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF171up = (GB28_DATA_AFN0D_F171_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF171up->tdDay = dtuDwn.pAfn0DF171dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF171up->byFLCnt = FL_NUM;
						break;
					}
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF171up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF171up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF171up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF171dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF171up->dtCBTime, &time, TD21 );
					//反向有功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF171up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;

				case FT_F172://	反向无功（组合无功1）电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF172dwn = (GB28_DATA_AFN0D_F172_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF172up = (GB28_DATA_AFN0D_F172_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF172up->tdDay = dtuDwn.pAfn0DF172dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF172up->byFLCnt = FL_NUM;
						break;
					}
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF172up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF172up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF172up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF172dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF172up->dtCBTime, &time, TD21 );
					//反向无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF172up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F173://	一象限无功电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF173dwn = (GB28_DATA_AFN0D_F173_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF173up = (GB28_DATA_AFN0D_F173_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF173up->tdDay = dtuDwn.pAfn0DF173dwn->tdDay;
					if (0)//.!sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF173up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF173up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF173dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF173up->dtCBTime, &time, TD21 );
					if ( (uValue.dwArry[0]&(1<<(Bcd2Bin(dtuUp.pAfn0DF173up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF173up->byFLCnt = FL_NUM;
						break;
					}					
					//一象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 20, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF173up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F174://	二象限无功电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF174dwn = (GB28_DATA_AFN0D_F174_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF174up = (GB28_DATA_AFN0D_F174_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF174up->tdDay = dtuDwn.pAfn0DF174dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF174up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF174up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF174dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF174up->dtCBTime, &time, TD21 );
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF174up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF174up->byFLCnt =FL_NUM;
						break;
					}					
					//二象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 25, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF174up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F175://	三象限无功电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF175dwn = (GB28_DATA_AFN0D_F175_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF175up = (GB28_DATA_AFN0D_F175_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF175up->tdDay = dtuDwn.pAfn0DF175dwn->tdDay;
					if (0)//.!sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF175up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF175up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF175dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//.time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF175up->dtCBTime, &time, TD21 );
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF175up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF175up->byFLCnt = FL_NUM;
						break;
					}					
					//三象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 30, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF175up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F176://	四象限无功电能示值（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF176dwn = (GB28_DATA_AFN0D_F176_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF176up = (GB28_DATA_AFN0D_F176_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF176up->tdDay = dtuDwn.pAfn0DF176dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF176up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF176up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF176dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					//.time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					time.Min  = LLBYTE(uValue.dwArry[1]);
					GB28_DT15ToTime( &dtuUp.pAfn0DF176up->dtCBTime, &time, TD21 );
					if ( (uValue.dwArry[0]&(1<<(Bcd2Bin(dtuUp.pAfn0DF176up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF176up->byFLCnt = FL_NUM;
						break;
					}					
					//四象限无功
					uFlagRet.dwFlag = ReadMPHLMCI( p->pnArray[pnI], &time, 35, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF176up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F177://	正向有功电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF177dwn = (GB28_DATA_AFN0D_F177_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF177up = (GB28_DATA_AFN0D_F177_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF177up->tdMon = dtuDwn.pAfn0DF177dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF177dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF177up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF177up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF177up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 0, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF177up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;
				case FT_F178://	正向无功（组合无功1）电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF178dwn = (GB28_DATA_AFN0D_F178_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF178up = (GB28_DATA_AFN0D_F178_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF178up->tdMon = dtuDwn.pAfn0DF178dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF178dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,10, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF178up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF178up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF178up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 10, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF178up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F179://	反向有功电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF179dwn = (GB28_DATA_AFN0D_F179_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF179up = (GB28_DATA_AFN0D_F179_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF179up->tdMon = dtuDwn.pAfn0DF179dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF179dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF179up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF179up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF179up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 5, 0x1F, uValue.dwArry );
					dtuDTUp.pDT14 = (GB28_DATA_TYPE_14*)&dtuUp.pAfn0DF179up->_byArrayStartAddr;
					MakeDataType14Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT14, uValue.dwArry );
					break;

				case FT_F180://	反向无功（组合无功1）电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF180dwn = (GB28_DATA_AFN0D_F180_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF180up = (GB28_DATA_AFN0D_F180_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF180up->tdMon = dtuDwn.pAfn0DF180dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF180dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,15, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF180up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF180up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF180up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 15, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF180up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F181://	一象限无功电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF181dwn = (GB28_DATA_AFN0D_F181_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF181up = (GB28_DATA_AFN0D_F181_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF181up->tdMon = dtuDwn.pAfn0DF181dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF181dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,20, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF181up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF181up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF181up->byFLCnt = FL_NUM;
					//一象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 20, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF181up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F182://	二象限无功电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF182dwn = (GB28_DATA_AFN0D_F182_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF182up = (GB28_DATA_AFN0D_F182_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF182up->tdMon = dtuDwn.pAfn0DF182dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF182dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,25, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF182up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF182up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF182up->byFLCnt = FL_NUM;
					//二象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 25, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF182up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F183://	三象限无功电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF183dwn = (GB28_DATA_AFN0D_F183_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF183up = (GB28_DATA_AFN0D_F183_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF183up->tdMon = dtuDwn.pAfn0DF183dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF183dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,30, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF183up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF183up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF183up->byFLCnt = FL_NUM;
					//三象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 30, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF183up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, (FL_NUM+1), &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F184://	四象限无功电能示值（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF184dwn = (GB28_DATA_AFN0D_F184_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF184up = (GB28_DATA_AFN0D_F184_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF184up->tdMon = dtuDwn.pAfn0DF184dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF184dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,35, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF184up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF184up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF184up->byFLCnt = FL_NUM;
					//四象限无功
					uFlagRet.dwFlag = ReadMPMHCI( p->pnArray[pnI], &time, 35, 0x1F, uValue.dwArry );
					dtuDTUp.pDT11 = (GB28_DATA_TYPE_11*)&dtuUp.pAfn0DF184up->_byArrayStartAddr;
					MakeDataType11Up( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT11, uValue.dwArry );
					break;

				case FT_F185://	正向有功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF185dwn = (GB28_DATA_AFN0D_F185_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF185up = (GB28_DATA_AFN0D_F185_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF185up->tdDay = dtuDwn.pAfn0DF185dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF185dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_XL,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF185up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF185up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF185up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF185up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F186://	正向无功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF186dwn = (GB28_DATA_AFN0D_F186_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF186up = (GB28_DATA_AFN0D_F186_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF186up->tdDay = dtuDwn.pAfn0DF186dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF186dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_XL,&time,10, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF186up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF186up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF186up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 10, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF186up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F187://	反向有功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF187dwn = (GB28_DATA_AFN0D_F187_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF187up = (GB28_DATA_AFN0D_F187_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF187up->tdDay = dtuDwn.pAfn0DF187dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF187dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_XL,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF187up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF187up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF187up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF187up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F188://	反向无功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	日冻结
					dtuDwn.pAfn0DF188dwn = (GB28_DATA_AFN0D_F188_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF188up = (GB28_DATA_AFN0D_F188_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF188up->tdDay = dtuDwn.pAfn0DF188dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF188dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadHDayTimeData( p->pnArray[pnI],MTP_XL,&time,15, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF188up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF188up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF188up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPDHXL( p->pnArray[pnI], &time, 15, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF188up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F189://	正向有功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF189dwn = (GB28_DATA_AFN0D_F189_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF189up = (GB28_DATA_AFN0D_F189_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF189up->tdDay = dtuDwn.pAfn0DF189dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF189up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF189up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF189dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					GB28_DT15ToTime( &dtuUp.pAfn0DF189up->dtCBTime, &time, TD21 );
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF189up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF189up->byFLCnt = FL_NUM;
						break;
					}					
					//正向有功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF189up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;
				case FT_F190://	正向无功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF190dwn = (GB28_DATA_AFN0D_F190_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF190up = (GB28_DATA_AFN0D_F190_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF190up->tdDay = dtuDwn.pAfn0DF190dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF190up->byFLCnt = FL_NUM;
						break;
					}
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF190up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF190up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF190up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 10, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF190up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F191://	反向有功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF191dwn = (GB28_DATA_AFN0D_F191_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF191up = (GB28_DATA_AFN0D_F191_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF191up->tdDay = dtuDwn.pAfn0DF191dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF191up->byFLCnt = FL_NUM;
						break;
					}
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF191up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF191up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF191up->byFLCnt = FL_NUM;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF191dwn->tdDay.dtTime, &time, TD12 );
					time.Hour = LHBYTE(uValue.dwArry[1]);
					time.Min = (LLBYTE(uValue.dwArry[1])/15)*15; //取15的整数倍
					GB28_DT15ToTime( &dtuUp.pAfn0DF191up->dtCBTime, &time, TD21 );
					//反向有功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF191up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F192://	反向无功最大需量及发生时间（总、费率1~M）	测量点号	Td_d	抄表日冻结
					dtuDwn.pAfn0DF192dwn = (GB28_DATA_AFN0D_F192_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF192up = (GB28_DATA_AFN0D_F192_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF192up->tdDay = dtuDwn.pAfn0DF192dwn->tdDay;
					if (0)//. !sys_PwdAutoDayRead( BIT2|BIT3, uValue.dwArry ) )
					{
						dtuUp.pAfn0DF192up->byFLCnt = FL_NUM;
						break;
					}
					if ( (uValue.dwArry[0]&( 1<<(Bcd2Bin(dtuUp.pAfn0DF192up->tdDay.dtTime.byDay)-1))) == 0  ) 
					{//没有设置此抄表日
						dtuUp.pAfn0DF192up->byFLCnt = FL_NUM;
						break;
					}
					dtuUp.pAfn0DF192up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPAuotoDayHXL( p->pnArray[pnI], &time, 15, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF192up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F193://	正向有功最大需量及发生时间（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF193dwn = (GB28_DATA_AFN0D_F193_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF193up = (GB28_DATA_AFN0D_F193_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF193up->tdMon = dtuDwn.pAfn0DF193dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF193dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,0, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF193up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF193up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF193up->byFLCnt = FL_NUM;
					//正向有功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 0, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF193up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F194://	正向无功最大需量及发生时间（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF194dwn = (GB28_DATA_AFN0D_F194_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF194up = (GB28_DATA_AFN0D_F194_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF194up->tdMon = dtuDwn.pAfn0DF194dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF194dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,10, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF194up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF194up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF194up->byFLCnt = FL_NUM;
					//正向无功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 10, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF194up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F195://	反向有功最大需量及发生时间（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF195dwn = (GB28_DATA_AFN0D_F195_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF195up = (GB28_DATA_AFN0D_F195_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF195up->tdMon = dtuDwn.pAfn0DF195dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF195dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,5, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF195up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF195up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF195up->byFLCnt = FL_NUM;
					//反向有功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 5, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF195up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;

				case FT_F196://	反向无功最大需量及发生时间（总、费率1~M）	测量点号	Td_m	月冻结
					dtuDwn.pAfn0DF196dwn = (GB28_DATA_AFN0D_F196_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF196up = (GB28_DATA_AFN0D_F196_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF196up->tdMon = dtuDwn.pAfn0DF196dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF196dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadHMonTimeData( p->pnArray[pnI],MTP_CI,&time,15, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF196up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF196up->dtCBTime,&time, TD21);
					}
					dtuUp.pAfn0DF196up->byFLCnt = FL_NUM;
					//反向无功
					uFlagRet.dwFlag = ReadMPMHXL( p->pnArray[pnI], &time, 15, 0x1F, dau.xlArry );
					dtuDTUp.pDT23 = (GB28_DATA_TYPE_23*)&dtuUp.pAfn0DF196up->_byArrayStartAddr;
					MakeDT2317XLUp( uFlagRet.dwFlag, FL_NUM+1, &dtuDTUp.pDT23, dau.xlArry );
					break;
                case FT_F209:  //日冻结电能表远程控制通断电状态及记录
					dtuDwn.pAfn0DF209dwn = (GB28_DATA_AFN0D_F209_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF209up = (GB28_DATA_AFN0D_F209_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF209up->tdDay = dtuDwn.pAfn0DF209dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF209dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_MM_PAY,&time,0x81, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF209up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF209up->dtCBTime,&time, TD21);
					}
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_MM_PAY,&time, 0x01, uValue.dwArry ) )
						dtuUp.pAfn0DF209up->CTLSTUTS=(BYTE)uValue.dwArry[0];//zs14-11-4
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_MM_PAY,&time, 0x02, uValue.dwArry ) )
					{
						TTime ttTime;
						Sec2Time( uValue.dwArry[0], &ttTime );
						GB28_DT01ToTime(&dtuUp.pAfn0DF209up->LASTBREAKTIME,&ttTime,TD21);
					}
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_MM_PAY,&time, 0x03, uValue.dwArry ) )
					{
						TTime ttTime;
						Sec2Time( uValue.dwArry[0], &ttTime );
						GB28_DT01ToTime(&dtuUp.pAfn0DF209up->LASTPASSTIME,&ttTime,TD21);
					}
					break;
                case FT_F210:  //日冻结电能表购、用电信息
					dtuDwn.pAfn0DF210dwn = (GB28_DATA_AFN0D_F210_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF210up = (GB28_DATA_AFN0D_F210_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF210up->tdDay = dtuDwn.pAfn0DF210dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF210dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time,0x80, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF210up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF210up->dtCBTime,&time, TD21);
					}
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time,3,uValue.dwArry ) )
						GB28_DT08ToDW( &dtuUp.pAfn0DF210up->wBuyNum, uValue.dwArry, TD21, M_1 );
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time, 4,uValue.dwArry ) )
						GB28_DT14ToDW( &dtuUp.pAfn0DF210up->lastMoney, uValue.dwArry, TD21 );
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time,5,uValue.dwArry ) )
						GB28_DT14ToDW( &dtuUp.pAfn0DF210up->sumMoeny, uValue.dwArry, TD21 );
					break;
				case FT_F211://三相电压、电流不平衡度95%概率值  测量点  日冻结
					dtuDwn.pAfn0DF211dwn = (GB28_DATA_AFN0D_F211_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF211up   = (GB28_DATA_AFN0D_F211_UP*)Data( &shBaseUp );
					dtuUp.pAfn0DF211up->tdDay = dtuDwn.pAfn0DF211dwn->tdDay;

					GB28_DT20ToTime( &dtuDwn.pAfn0DF211dwn->tdDay.dtTime, &time, TD12);
					dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF211up->_byArrayStartAddr;
					uFlagRet.dwFlag = ReadMPDMM( p->pnArray[pnI], &time, 39, 0x03, dau.mmArry );
					for( byInd=0, byInd2=0; byInd<2; byInd++)
					{
						if( uFlagRet.dwFlag&(1<<byInd) )
						{
							GB28_DT05ToLong( dtuDTUp.pDT05, (long*)&dau.mmArry[byInd2++].dwValue, TD21, M_10 );
						}
						++dtuDTUp.pDT05;
					}
					break;
				case FT_F212://三相电压、电流不平衡度95%概率值  测量点  月冻结
					dtuDwn.pAfn0DF212dwn = (GB28_DATA_AFN0D_F212_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF212up   = (GB28_DATA_AFN0D_F212_UP*)Data( &shBaseUp );
					dtuUp.pAfn0DF212up->tdMon = dtuDwn.pAfn0DF212dwn->tdMon;

					GB28_DT21ToTime( &dtuDwn.pAfn0DF212dwn->tdMon.dtTime, &time, TD12);
					dtuDTUp.pDT05 = (GB28_DATA_TYPE_05*)&dtuUp.pAfn0DF212up->_byArrayStartAddr;
					uFlagRet.dwFlag = ReadMPMMM( p->pnArray[pnI], &time, 39, 0x03, dau.mmArry );
					for( byInd=0, byInd2=0; byInd<2; byInd++)
					{
						if( uFlagRet.dwFlag&(1<<byInd) )
						{
							GB28_DT05ToLong( dtuDTUp.pDT05, (long*)&dau.mmArry[byInd2++].dwValue, TD21, M_10 );
						}
						++dtuDTUp.pDT05;
					}
					break;
				case FT_F213: //月冻结电能表开关操作次数及时间
					dtuDwn.pAfn0DF213dwn = (GB28_DATA_AFN0D_F213_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF213up = (GB28_DATA_AFN0D_F213_UP*)Data( &shBaseUp );
					dtuUp.pAfn0DF213up->tdMon = dtuDwn.pAfn0DF213dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF213dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,0x82, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF213up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF213up->dtCBTime,&time, TD21);
					}
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,13,uValue.dwArry ) )
						GB28_DT10ToDW( &dtuUp.pAfn0DF213up->dtProgNum, uValue.dwArry, TD21, M_1 );
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,14,uValue.dwArry ) )
					{
						Sec2Time( uValue.dwArry[0], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0DF213up->dtProgLastTm, &time, TD21 );
					}
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,8,uValue.dwArry ) )
						GB28_DT10ToDW( &dtuUp.pAfn0DF213up->dtBoardOpenNum, uValue.dwArry, TD21, M_1 );
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,9,uValue.dwArry ) )
					{
						Sec2Time( uValue.dwArry[0], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0DF213up->dtBoardLastTm, &time, TD21 );
					}
					break;
				case FT_F214://月冻结电能表参数修改次数及时间
					dtuDwn.pAfn0DF214dwn = (GB28_DATA_AFN0D_F214_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF214up = (GB28_DATA_AFN0D_F214_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF214up->tdMon = dtuDwn.pAfn0DF214dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF214dwn->tdMon.dtTime, &time, TD12 );
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,21,uValue.dwArry ) )
						GB28_DT10ToDW( &dtuUp.pAfn0DF214up->dtTmChangeNum, uValue.dwArry, TD21, M_1 );
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,22,uValue.dwArry ) )
					{
						Sec2Time( uValue.dwArry[0], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0DF214up->dtBefortTm, &time, TD21 );
					}
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,23,uValue.dwArry ) )
					{
						Sec2Time( uValue.dwArry[0], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0DF214up->dtEndLastTm, &time, TD21 );
					}
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,10,uValue.dwArry ) )
						GB28_DT10ToDW( &dtuUp.pAfn0DF214up->dtPerdChangeNum, uValue.dwArry, TD21, M_1 );
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,11,uValue.dwArry ) )
					{
						Sec2Time( uValue.dwArry[0], &time );
						GB28_DT01ToTime( &dtuUp.pAfn0DF214up->dtPerdLastTm, &time, TD21 );
					}
					break;
				case FT_F215:  //月冻结电能表购、用电信息
					dtuDwn.pAfn0DF215dwn = (GB28_DATA_AFN0D_F215_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF215up = (GB28_DATA_AFN0D_F215_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF215up->tdMon = dtuDwn.pAfn0DF215dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF215dwn->tdMon.dtTime, &time, TD12 );
					if ( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,0x80, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF215up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF215up->dtCBTime,&time, TD21);
					}
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,3,uValue.dwArry ) )
						GB28_DT08ToDW( &dtuUp.pAfn0DF215up->wBuyNum, uValue.dwArry, TD21, M_1 );
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time, 4,uValue.dwArry ) )
						GB28_DT14ToDW( &dtuUp.pAfn0DF215up->lastMoney, uValue.dwArry, TD21 );
					if( mpReadPrepaidHisMData( p->pnArray[pnI],MTP_DCIEX,&time,5,uValue.dwArry ) )
						GB28_DT14ToDW( &dtuUp.pAfn0DF215up->sumMoeny, uValue.dwArry, TD21 );
					break;
				case FT_F216:  //月冻结电能表结算信息
					dtuDwn.pAfn0DF216dwn = (GB28_DATA_AFN0D_F216_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF216up = (GB28_DATA_AFN0D_F216_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF216up->tdMon = dtuDwn.pAfn0DF216dwn->tdMon;
					GB28_DT21ToTime( &dtuDwn.pAfn0DF216dwn->tdMon.dtTime, &time, TD12 );
					dtuUp.pAfn0DF216up->byFLCnt=FL_NUM;
					GB28_DT15ToTime( &dtuUp.pAfn0DF216up->dtCBTime,&time, TD21);
// 					if ( mpReadPrepaidHisMData( p->pnArray[pnI],0x80,&time,4, uValue.dwArry ) )
// 					{
// 						GB28_DT15ToDW( &dtuUp.pAfn0DF215up->dtCBTime, uValue.dwArry, TD21 );
// 					}
// 					uFlagRet.dwFlag = mpReadPrepaidHisMData( p->pnArray[pnI],MTP_CI,&time, 0x08, uValue.dwArry );
// 					GB28_DT08ToDW( &dtuUp.pAfn0DF215up->wBuyNum, uValue.dwArry, TD21, M_1 );
// 					uFlagRet.dwFlag = mpReadPrepaidHisMData( p->pnArray[pnI],MTP_CI,&time, 0x60, uValue.dwArry );
// 					MakeDataType14Up( uFlagRet.dwFlag, 2, &dtuDTUp.pDT14, uValue.dwArry );
				//	uFlagRet.dwFlag = mpReadPrepaidHisMData( p->pnArray[pnI],MTP_CI,&time, 0x03, uValue.dwArry );
				//	MakeDataType11Up( uFlagRet.dwFlag, 6, &dtuDTUp.pDT11, uValue.dwArry );
					break;
				case FT_F219://测量点组合数据曲线  测量点   Td_c  曲线
					dtuDwn.pAfn0DF219dwn = (GB28_DATA_AFN0D_F219_DWN*)Data( &shBaseDwn);
					dtuUp.pAfn0DF219up = (GB28_DATA_AFN0D_F219_UP*)Data( &shBaseUp);

					if( bIsZDSB )
					{//主动上报,根据配置得到冻结密度和数据点数
						if( !GetDataDenAndNum( PT_MP, &dtuDwn.pAfn0DF219dwn->tdCurve, FnArray[FnI], p->pnArray[pnI], byR, pETm) )
						{
							dtuUp.pAfn0DF219up->tdCurve.byPointNum = 0;
							break;
						}
					}
					dtuUp.pAfn0DF219up->tdCurve = GetStandTdc( &dtuDwn.pAfn0DF219dwn->tdCurve );
					GB28_DT15ToTime( &dtuUp.pAfn0DF219up->tdCurve.dtTime, &time, TD12 );

					MakeFirstCurveFrm( &cfs );
					dtuArryUp.pAfn0DF219upArry = (GB28_DATA_AFN0D_F219_UP_ARRAY*)&dtuUp.pAfn0DF219up->_byArrayStartAddr;
					byStep = GetFreezePointStep(dtuUp.pAfn0DF219up->tdCurve.byDensity);

					for( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for( byInd=0; byInd<dtuUp.pAfn0DF219up->tdCurve.byPointNum; ++byInd)
						{
							//有功功率
							uFlagRet.dwFlag = ReadMPHYC(p->pnArray[pnI],&time,6,BIT0,uValue.nArry);
							if( uFlagRet.dwFlag&BIT0)
							{
								GB28_DT09ToLong(&dtuArryUp.pAfn0DF219upArry->dtPA,(long*)&uValue.nArry[0],TD21,M_1);
							}
							//无功功率
							uFlagRet.dwFlag = ReadMPHYC(p->pnArray[pnI],&time,10,BIT0,uValue.nArry);
							if( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT09ToLong(&dtuArryUp.pAfn0DF219upArry->dtPR,(long*)&uValue.nArry[0],TD21,M_1);
							}
							//电压 ABC
							uFlagRet.dwFlag = ReadMPHYC(p->pnArray[pnI],&time,0,0x07,uValue.nArry);
							for(byInd2=0,byInd1=0;byInd2<3;++byInd2)
							{
								if( uFlagRet.dwFlag&(1<<byInd2) )
								{
									GB28_DT07ToDW(&dtuArryUp.pAfn0DF219upArry->dtV[byInd2],(DWORD*)&uValue.nArry[byInd1++],TD21,M_10);
								}
							}
							//电流 ABC
							uFlagRet.dwFlag = ReadMPHYC(p->pnArray[pnI],&time,3,0x07,uValue.nArry);
							for(byInd2=0,byInd1=0;byInd2<3;++byInd2)
							{
								if( uFlagRet.dwFlag&(1<<byInd2) )
								{
									GB28_DT25ToLong(&dtuArryUp.pAfn0DF219upArry->dtA[byInd2],(long*)&uValue.nArry[byInd1++],TD21,M_1);
								}
							}
							//正向有功电能示值  总
							uFlagRet.dwFlag = ReadMPHCI(p->pnArray[pnI],&time,0,BIT0,uValue.dwArry);
							if( uFlagRet.dwFlag&BIT0)
							{
								GB28_DT11ToDW(&dtuArryUp.pAfn0DF219upArry->dtAP,&uValue.dwArry[0],TD21,M_10);
							}
							//一象限无功电能示值 总
							uFlagRet.dwFlag = ReadMPHCI(p->pnArray[pnI],&time,20,BIT0,uValue.dwArry);
							if( uFlagRet.dwFlag&BIT0 )
							{
								GB28_DT11ToDW(&dtuArryUp.pAfn0DF219upArry->dtR1,&uValue.dwArry[0],TD21,M_10);
							}
							//四象限无功电能示值 总
							uFlagRet.dwFlag = ReadMPHCI(p->pnArray[pnI],&time,35,BIT0,uValue.dwArry);
							if( uFlagRet.dwFlag&BIT0)
							{
								GB28_DT11ToDW(&dtuArryUp.pAfn0DF219upArry->dtR4,&uValue.dwArry[0],TD21,M_10);
							}

							++dtuArryUp.pAfn0DF219upArry;
							if( !GetCurveNextPoint(&time,byStep,byR) )
							{
								break;
							}
						}
						if( !MakeNextCurveFrm( &cfs ) )
						{
							break;
						}

						GB28_DT15ToTime(&dtuUp.pAfn0DF219up->tdCurve.dtTime,&time,TD21);
						dtuArryUp.pAfn0DF219upArry = (GB28_DATA_AFN0D_F219_UP_ARRAY*)&dtuUp.pAfn0DF219up->_byArrayStartAddr;
					}
					break;
#if(MUSER == MAR_SI_CHUAN)	//zhj 2014.6.26
                case FT_F220:  //日冻结电能表购、用电信息
					dtuDwn.pAfn0DF220dwn = (GB28_DATA_AFN0D_F220_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF220up = (GB28_DATA_AFN0D_F220_UP*)Data( &shBaseUp );

					dtuUp.pAfn0DF220up->tdDay = dtuDwn.pAfn0DF220dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF220dwn->tdDay.dtTime, &time, TD12 );
					if ( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time,0x80, uValue.dwArry ) )
					{
						GB28_DT15ToDW( &dtuUp.pAfn0DF220up->dtCBTime, uValue.dwArry, TD21 );
					}
					else
					{
						GB28_DT15ToTime( &dtuUp.pAfn0DF220up->dtCBTime,&time, TD21);
					}
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time,3,uValue.dwArry ) )
						GB28_DT08ToDW( &dtuUp.pAfn0DF220up->wBuyNum, uValue.dwArry, TD21, M_1 );
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time, 4,uValue.dwArry ) )
						GB28_DT14ToDW( &dtuUp.pAfn0DF220up->lastMoney, uValue.dwArry, TD21 );
					if( mpReadPrepaidHisDData( p->pnArray[pnI],MTP_CI,&time,5,uValue.dwArry ) )
						GB28_DT14ToDW( &dtuUp.pAfn0DF220up->sumMoeny, uValue.dwArry, TD21 );
					break;
#endif
#if FUNC_POWERDWNCHK//zdzh
				case FT_F246:
					dtuDwn.pAfn0DF246dwn = (GB28_DATA_AFN0D_F246_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF246up = (GB28_DATA_AFN0D_F246_UP*)Data( &shBaseUp );
					dtuUp.pAfn0DF246up->tdDay = dtuDwn.pAfn0DF246dwn->tdDay;
					GB28_DT20ToTime( &dtuDwn.pAfn0DF246dwn->tdDay.dtTime, &time, TD12 );
					if(!mpReadDTDData(p->pnArray[pnI],&time,&uValue.PWOffRec))
					{
						memset(&uValue.PWOffRec,0,sizeof(TMPPWOffRec));
					}										
					else 
						GB28_DT10ToDW( &dtuUp.pAfn0DF246up->dtCnt, &uValue.PWOffRec.dwCnt, TD21, M_1 );
					dtuDTUp.pDT15 = (GB28_DATA_TYPE_15*)&dtuUp.pAfn0DF246up->byArrayAddr;
					for( byInd=0; byInd<10; byInd++ )
					{
						if(uValue.PWOffRec.wFlag & (1<<byInd))
						{
							GB28_DT15ToDW( dtuDTUp.pDT15, &uValue.PWOffRec.dwTDTm[byInd], TD21 );
							dtuDTUp.pDT15++;
							GB28_DT15ToDW( dtuDTUp.pDT15, &uValue.PWOffRec.dwSDTm[byInd], TD21 );
							dtuDTUp.pDT15++;
						}
						else
							dtuDTUp.pDT15	+= 2;
					}
					break;
#endif
#if(MUSER == MAR_HU_BEI)
                case FT_F801://湖北抄读所有表正向有功电能示值
					dtuDwn.pAfn0DF801dwn = (GB28_DATA_AFN0D_F801_DWN*)Data( &shBaseDwn );
					dtuUp.pAfn0DF801up = (GB28_DATA_AFN0D_F801_UP*)Data( &shBaseUp );
					dtuUp.pAfn0DF801up->tdDay = dtuDwn.pAfn0DF801dwn->tdDay;
					pMet_Cfg = (GB28_MET_CFG*)&dtuUp.pAfn0DF801up->_byArrayStartAddr;

                    GB28_DT20ToTime( &dtuDwn.pAfn0DF801dwn->tdDay.dtTime, &time, TD12 );
					pMp = GetNextValidMp(MP_STARTNO-1);
					Make0DFirstFrm( &cfs );
					for ( byInd3=0; byInd3<cfs.byMaxFrm; ++byInd3 )
					{
						for ( byInd=0; byInd<dtuUp.pAfn0DF801up->byNum; ++byInd )
						{	//正向有功
											
							if ( mpReadHDayTimeData( pMp->Cfg.Met.wNo,MTP_CI,&time,0, uValue.dwArry ) )
							{
								GB28_DT15ToDW( &dtuUp.pAfn0DF1up->dtCBTime, uValue.dwArry, TD21 );
								bValid = TRUE;
							}

 							uFlagRet.dwFlag = ReadMPDHCI( pMp->Cfg.Met.wNo, &time, 0, 0x1F, uValue.dwArry );	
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
						if ( !Make0DNextFrm( &cfs ) )
						{
							break;
						}
					    pMet_Cfg = (GB28_MET_CFG*)&dtuUp.pAfn0DF801up->_byArrayStartAddr;
                      // MySleep(100);
					}
					break;
#endif
				default:
					MovePrev( &shBaseUp, ATE_UNIT_ID, FT_NUL );
					Trace( "未知Fn处理，AFN0D F%d", FnArray[FnI] );
					goto ENDWHILE;
				}//switch
				MoveNext( &shBaseUp, AT_AFN_0D, FnArray[FnI] );
				if ( !MoveNext( &shBaseDwn, AT_AFN_0D, FnArray[FnI] ) )
				{
					goto ENDWHILE;
				}
			}//for ( FnI=0; FnI<FnCnt; ++FnI )
		}//for ( pnI=0; pnI<pnCnt; ++pnI )
	} while ( HaveData( &shBaseDwn ) );

ENDWHILE:
	AddEC( pAfnBaseDwn, &shBaseUp );
	AddTp( pAfnBaseDwn, &shBaseUp );
	AddTail( pAfnBaseDwn, &shBaseUp );
}


///////////////////////////////////////////////////////////////
//	函 数 名 : Afn0DpnIsValid
//	函数功能 : 判断pn是否有效
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年1月26日
//	返 回 值 : 
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////
BOOL Afn0DpnIsValid( Fn_TYPE ft, WORD pn )
{
	if ( (ft>=FT_F1 && ft<=FT_F12)
		||(ft>=FT_F17 && ft<=FT_F32)
		||(ft>=FT_F33 && ft<=FT_F39)
		||(ft>=FT_F41 && ft<=FT_F42)
		||(ft>=FT_F43 && ft<=FT_F44)

		||(ft>=FT_F45 && ft<=FT_F46)
		||(ft>=FT_F81 && ft<=FT_F95)
		||(ft>=FT_F97 && ft<=FT_F108)
		||(ft>=FT_F109 && ft<=FT_F110)
		||(ft>=FT_F113 && ft<=FT_F118)
		||(ft>=FT_F121 && ft<=FT_F126)
		||(ft>=FT_F145 && ft<=FT_F148) 
		|| (ft>=FT_F153&&ft<=FT_F196)
		|| (ft==FT_F209)
		|| (ft==FT_F215) 
		|| (ft>=FT_F210&&ft<=FT_F216)
		||(ft==FT_F219)
#if(MUSER == MAR_SI_CHUAN)	//zhj 2014.6.26
		||(ft==FT_F220)
#endif
#if FUNC_POWERDWNCHK//zdzh
		||(ft==FT_F246)
#endif

		) 
	{//测量点
		return mp_IsValid( pn );
	}
	else if ( (ft>=FT_F57 && ft<=FT_F62)
			||(ft>=FT_F65 && ft<=FT_F66)
			||(ft>=FT_F73 && ft<=FT_F76)
			) 
	{//总加组号
		return grp_IsValid( (BYTE)pn );
	}
	else if ( (ft>=FT_F129 && ft<=FT_F130)
			||(ft==FT_F38)
			) 
	{//直流模拟量点号
		return (sys_GetAnalogValid() & ( 1<<(BYTE)(pn-1) ));		
	}
#if(MUSER == MAR_HU_BEI)
	else if (ft==FT_F801)	
	{
		return pn == 0xFFFF;
	}
#endif
	return pn == 0;//p0
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetDataDenAndNum
//	函数功能 : 获取曲线数据得数据密度和数据点数，保存到pTdc
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月26日
//	返 回 值 : 
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////
BOOL GetDataDenAndNum(  PN_TYPE pt, GB28_Td_c *pTdc, Fn_TYPE ft, WORD pn, BYTE byR, TTime *pETm )
{
	return TRUE;
// 	DWORD byInd, byCnt;
// 	enum{ARRAY_SIZE=42};
// 	GB28_DATA_AFN04_F27_ARRAY array[ARRAY_SIZE];
// 	DWORD dwValue[4];
// 	CHECKPTR( pTdc, FALSE );
// 	switch( pt ) 
// 	{
// 	case PT_MP://测量点
// 		if ( !mp_CfgFrzRead( pn, (BYTE*)&byCnt, (BYTE*)&array[0].byFreezeFlag ) )
// 		{
// 			return FALSE;
// 		}
// 		for ( byInd=0; byInd<min(byCnt,ARRAY_SIZE); ++byInd )
// 		{
// 			if ( ft>=FT_F145 && ft<=FT_F148 )
// 			{
// 				if ( array[byInd].byFreezeFlag == (ft+8) || array[byInd].byFreezeFlag == ft  ) //0C和0D设置Fn相差8
// 				{//此Fn的冻结密度,华北在冻结时是冻结145还是153未知，在此特殊处理，两种都兼容
// 					pTdc->byDensity = array[byInd].byFreezeDensity;
// 					//计算点数
// 					pTdc->byPointNum = GetFreezePointNum( &pTdc->dtTime, pTdc->byDensity, byR, pETm );
// 					return TRUE;
// 				}
// 				continue;
// 			}
// 			if ( array[byInd].byFreezeFlag == (ft+8) ) //0C和0D设置Fn相差8
// 			{//此Fn的冻结密度
// 				pTdc->byDensity = array[byInd].byFreezeDensity;
// 				//计算点数
// 				pTdc->byPointNum = GetFreezePointNum( &pTdc->dtTime, pTdc->byDensity, byR, pETm );
// 				return TRUE;
// 			}
// 			//没有冻结，按照15分钟
// 			pTdc->byDensity = 1;
// 			//计算点数
// 			pTdc->byPointNum = GetFreezePointNum( &pTdc->dtTime, pTdc->byDensity, byR, pETm );
// 			return TRUE;
// 		}
// 		break;
// 	case PT_GRP://总加组
// 		if ( ft<FT_F73 || ft>FT_F76 ) 
// 		{
// 			return FALSE;
// 		}
// 		if ( !grp_ParaRead( (BYTE)pn, BIT0|BIT1|BIT2|BIT3, dwValue ) )
// 		{
// 			return FALSE;
// 		}
// 		pTdc->byDensity = (BYTE)dwValue[ft-FT_F73];
// 		//计算点数
// 		pTdc->byPointNum = GetFreezePointNum( &pTdc->dtTime, pTdc->byDensity, byR, pETm );
// 		return TRUE;
// 	case PT_SIM://直流模拟量
// 		if ( !sys_AnalogRead( (BYTE)pn, BIT3, dwValue ) )
// 		{
// 			return FALSE;
// 		}
// 		pTdc->byDensity = (BYTE)dwValue[0];
// 		//计算点数
// 		pTdc->byPointNum = GetFreezePointNum( &pTdc->dtTime, pTdc->byDensity, byR, pETm );
// 		return TRUE;
// 	}
// 	return FALSE;
}

//////////////////////////////////////////////////////////////////////////

void MakeF25F33Up1( DWORD dwFlag, GB28_DATA_MAX_W *pMaxW, TMM *pMM )
{
	DWORD byInd;
	CHECKPTR0( pMaxW );
	CHECKPTR0( pMM );
	for ( byInd=0; byInd<4; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT23ToDW( &pMaxW->MaxWArry[byInd].dtMaxW, &pMM->dwValue, TD21, M_1 );
			GB28_DT18ToTime( &pMaxW->MaxWArry[byInd].dtMaxWTm, &pMM->Time, TD21 );
			++pMM;
		}
	}
}
void MakeF25F33Up2( DWORD dwFlag, GB28_DATA_MAX_W *pMaxW, DWORD *pdwValue )
{
	DWORD byInd;
	CHECKPTR0( pMaxW );
	CHECKPTR0( pdwValue );
	for ( byInd=0; byInd<4; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			pMaxW->wWIs0Tm[byInd] = (WORD)(*pdwValue++);
		}
	}
}
//////////////////////////////////////////////////////////////////////////

void MakeF26F34Up( DWORD dwFlag, GB28_DATA_MAX_XL *pMaxXL, TMM *pMM )
{
	DWORD byInd;
	CHECKPTR0( pMaxXL );
	CHECKPTR0( pMM );
	for ( byInd=0; byInd<4; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT23ToDW( &pMaxXL->MaxXLArry[byInd].dtMaxXL, &pMM->dwValue, TD21, M_1 );
			GB28_DT18ToTime( &pMaxXL->MaxXLArry[byInd].dtMaxXLTm, &pMM->Time, TD21 );
			++pMM;
		}
	}
}
//////////////////////////////////////////////////////////////////////////

void MakeF27F35Up1( DWORD dwFlag, GB28_DATA_V_STAT *pVStat, DWORD *pdwValue )
{
	DWORD byInd;
	double f_tmp=0.0000;
	DWORD dwTmp1=0,dwTmp=0;
	CHECKPTR0( pVStat );
	CHECKPTR0( pdwValue );
	for ( byInd=0; byInd<3; ++byInd )
	{//上上限
		if ( dwFlag&(1<<byInd) ) 
		{
			pVStat->arry1[byInd].wVUp2LmtTm = (WORD)(*pdwValue++);
		}
	}
	for ( byInd=3; byInd<6; ++byInd )
	{//下下限
		if ( dwFlag&(1<<byInd) ) 
		{
			pVStat->arry1[byInd-3].wVLow2LmtTm = (WORD)(*pdwValue++);
		}
	}
	for ( byInd=6; byInd<9; ++byInd )
	{//上限
		if ( dwFlag&(1<<byInd) ) 
		{
			pVStat->arry1[byInd-6].wVUpLmtTm = (WORD)(*pdwValue++);
		}
	}
	for ( byInd=9; byInd<12; ++byInd )
	{//下限
		if ( dwFlag&(1<<byInd) ) 
		{
			pVStat->arry1[byInd-9].wVLowLmtTm = (WORD)(*pdwValue++);
		}
	}
	for ( byInd=12; byInd<15; ++byInd )
	{//合格
		if ( dwFlag&(1<<byInd) ) 
		{
			if ( (WORD)(*pdwValue)<(pVStat->arry1[byInd-12].wVLowLmtTm+pVStat->arry1[byInd-12].wVUpLmtTm) )
			{
				pVStat->arry1[byInd-12].wVHGTm = 0;
			}
			else
			{
				pVStat->arry1[byInd-12].wVHGTm = (WORD)(*pdwValue++)
												- pVStat->arry1[byInd-12].wVLowLmtTm
											//	- pVStat->arry1[byInd-12].wVLow2LmtTm 下限时间包含下下限时间
												- pVStat->arry1[byInd-12].wVUpLmtTm;
											//	- pVStat->arry1[byInd-12].wVUp2LmtTm;上限包含上上限
			}
		}
	}
	//合格率计算
	for (byInd=0; byInd<3; ++byInd)
	{
		dwTmp = pVStat->arry1[byInd].wVUpLmtTm+pVStat->arry1[byInd].wVLowLmtTm+pVStat->arry1[byInd].wVHGTm;
		if(dwTmp>0)
		{
			f_tmp =((pVStat->arry1[byInd].wVUpLmtTm*100.0)/dwTmp);
			dwTmp1 = (long)(f_tmp*1000);
			GB28_DT25ToLong( &pVStat->arry3[byInd].dtVUpRate,&dwTmp1,TD21,M_1 );
		
			f_tmp = ((pVStat->arry1[byInd].wVLowLmtTm*100.0)/dwTmp);
			dwTmp1 = (long)(f_tmp*1000);
			GB28_DT25ToLong( &pVStat->arry3[byInd].dtVDwnRate,&dwTmp1,TD21,M_1 );
			
			f_tmp = ((pVStat->arry1[byInd].wVHGTm*100.0)/dwTmp);
			dwTmp1 = (long)(f_tmp*1000);
			GB28_DT25ToLong( &pVStat->arry3[byInd].dtVHGRate,&dwTmp1,TD21,M_1 );		
		}		
	}

}
void MakeF27F35Up2( DWORD dwFlag, GB28_DATA_V_STAT *pVStat, TMM *pMM )
{
	DWORD byInd;
	CHECKPTR0( pVStat );
	CHECKPTR0( pMM );
	for ( byInd=0; byInd<3; ++byInd )
	{//最大
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT07ToDW( &pVStat->arry2[byInd].dtMaxV, &pMM->dwValue, TD21, M_10 );
			GB28_DT18ToTime( &pVStat->arry2[byInd].dtMaxVTm, &pMM->Time, TD21 );
			++pMM;
		}
	}
	for ( byInd=3; byInd<6; ++byInd )
	{//最小
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT07ToDW( &pVStat->arry2[byInd-3].dtMinV, &pMM->dwValue, TD21, M_10 );
			GB28_DT18ToTime( &pVStat->arry2[byInd-3].dtMinVTm, &pMM->Time, TD21 );
			++pMM;
		}
	}
}
void MakeF27F35Up3( DWORD dwFlag, GB28_DATA_V_STAT *pVStat, DWORD *pdwValue )
{
	DWORD byInd;
	CHECKPTR0( pVStat );
	CHECKPTR0( pdwValue );
	for ( byInd=0; byInd<3; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{
			GB28_DT07ToDW( &pVStat->dtAveV[byInd], pdwValue++, TD21, M_10 );
		}
	}
}

//////////////////////////////////////////////////////////////////////////
void MakeF28F36Up( DWORD dwFlag, GB28_DATA_IMBALANCE_OVER *pIMB, DWORD *pdwValue )
{
	CHECKPTR0( pIMB );
	CHECKPTR0( pdwValue );
	if ( dwFlag&BIT0 ) 
	{//电压
		pIMB->wVImbalOverTm = (WORD)(*pdwValue++);
	}
	if ( dwFlag&BIT1 ) 
	{//电流
		pIMB->wAImbalOverTm = (WORD)(*pdwValue++);
	}
}
void MakeF28Up2( DWORD dwFlag, GB28_DATA_IMBALANCE_OVER_D *pIMB, TMM *pMM )
{
	CHECKPTR0( pIMB );
	CHECKPTR0( pMM );
	if ( dwFlag&BIT0 ) 
	{
		GB28_DT05ToLong( &pIMB->dtAUnMax, (long*)&pMM->dwValue, TD21, M_10 );//0.01%
		GB28_DT18ToTime( &pIMB->dtAUnMaxTm, &pMM->Time, TD21 );
		++pMM;
	}
	if ( dwFlag&BIT1 ) 
	{
		GB28_DT05ToLong( &pIMB->dtVUnMax, (long*)&pMM->dwValue, TD21, M_10 );//0.01%
		GB28_DT18ToTime( &pIMB->dtVUnMaxTm, &pMM->Time, TD21 );
	}
}
void MakeF36Up2( DWORD dwFlag, GB28_DATA_IMBALANCE_OVER_M *pIMB, TMM *pMM )
{
	CHECKPTR0( pIMB );
	CHECKPTR0( pMM );
	if ( dwFlag&BIT0 ) 
	{
		GB28_DT05ToLong( &pIMB->dtAUnMax, (long*)&pMM->dwValue, TD21, M_10 );//0.01%
		GB28_DT17ToTime( &pIMB->dtAUnMaxTm, &pMM->Time, TD21 );
		++pMM;
	}
	if ( dwFlag&BIT1 ) 
	{
		GB28_DT05ToLong( &pIMB->dtVUnMax, (long*)&pMM->dwValue, TD21, M_10 );//0.01%
		GB28_DT17ToTime( &pIMB->dtVUnMaxTm, &pMM->Time, TD21 );
	}
}
//////////////////////////////////////////////////////////////////////////

void MakeF29F37Up1( DWORD dwFlag, GB28_DATA_A_OVER *pAOver, DWORD *pdwValue )
{
	DWORD byInd;
	CHECKPTR0( pAOver );
	CHECKPTR0( pdwValue );
	for ( byInd=0; byInd<3; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{//上上限
			pAOver->arry1[byInd].wAUp2LmtTm = (WORD)(*pdwValue++);
		}
	}
	for ( byInd=3; byInd<6; ++byInd )
	{
		if ( dwFlag&(1<<byInd) ) 
		{//上限
			pAOver->arry1[byInd-3].wAUpLmtTm = (WORD)(*pdwValue++);
		}
	}
	//零序电流
	if ( dwFlag&BIT6 ) 
	{
		pAOver->wAUpLmtTm0 = (WORD)(*pdwValue++);
	}
}
void MakeF29F37Up2( DWORD dwFlag, GB28_DATA_A_OVER *pAOver, TMM *pMM )
{
	DWORD byInd;
	CHECKPTR0( pAOver );
	CHECKPTR0( pMM );
	for ( byInd=0; byInd<4; ++byInd )
	{//ABC0
		if ( dwFlag&(1<<byInd) ) 
		{
#if(CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG)
			GB28_DT25ToLong( &pAOver->arry2[byInd].dtAMaxVal, (long*)&pMM->dwValue, TD21, M_1 );
#else
			GB28_DT06ToLong( &pAOver->arry2[byInd].dtAMaxVal, (long*)&pMM->dwValue, TD21, M_10 );
#endif
			GB28_DT18ToTime( &pAOver->arry2[byInd].dtAMaxTm, &pMM->Time, TD21 );
			++pMM;
		}
	}
}

void MakeF31Up( WORD wMpNo, DWORD dwFlag, GB28_DATA_SZW_MM *pszwMM, TMM *pMM )
{
	CHECKPTR0( pszwMM );
	CHECKPTR0( pMM );
	//负载率
	if ( dwFlag&BIT0 ) 
	{
		GB28_DT05ToLong( &pszwMM->dtLoadMax, (long*)&pMM->dwValue, TD21, M_10 );
		GB28_DT18ToTime( &pszwMM->dtLoadMaxTm, &pMM->Time, TD21 );
		++pMM;
	}
	if ( dwFlag&BIT1 ) 
	{
		GB28_DT05ToLong( &pszwMM->dtLoadMin, (long*)&pMM->dwValue, TD21, M_10 );
		GB28_DT18ToTime( &pszwMM->dtLoadMinTm, &pMM->Time, TD21 );
	}
}
void MakeF39Up( WORD wMpNo, DWORD dwFlag, GB28_DATA_SZW_MM1 *pszwMM, TMM *pMM )
{
	CHECKPTR0( pszwMM );
	CHECKPTR0( pMM );
	//负载率
	if ( dwFlag&BIT0 ) 
	{
		GB28_DT05ToLong( &pszwMM->dtLoadMax, (long*)&pMM->dwValue, TD21, M_10 );
		GB28_DT17ToTime( &pszwMM->dtLoadMaxTm, &pMM->Time, TD21 );
		++pMM;
	}
	if ( dwFlag&BIT1 ) 
	{
		GB28_DT05ToLong( &pszwMM->dtLoadMin, (long*)&pMM->dwValue, TD21, M_10 );
		GB28_DT17ToTime( &pszwMM->dtLoadMinTm, &pMM->Time, TD21 );
	}
}
//////////////////////////////////////////////////////////////////////////
void MakeF30F38Up( DWORD dwFlag, GB28_DATA_SZW_OVER_TIME *pOTime, DWORD *pdwValue )
{
	CHECKPTR0( pOTime );
	CHECKPTR0( pdwValue );
	if ( dwFlag&BIT0 ) 
	{//上限
		pOTime->wSZWUpOverTm = (WORD)(*pdwValue++);
	}
	if ( dwFlag&BIT1 ) 
	{//上上限
		pOTime->wSZWUp2OverTm = (WORD)(*pdwValue++);
	}
}
//////////////////////////////////////////////////////////////////////////

void MakeF49F51Up( DWORD dwFlag, GB28_DATA_POWER_TIME *pPT, DWORD *pdwValue )
{
	CHECKPTR0( pPT );
	CHECKPTR0( pdwValue );
	if ( dwFlag&BIT0 )
	{
		pPT->wSupTm = (WORD)(*pdwValue++);
	}
	if ( dwFlag&BIT1 ) 
	{
		pPT->wRstCnt = (WORD)(*pdwValue++);
	}
}
//////////////////////////////////////////////////////////////////////////
//.#if(MFK_EK || MFK_PK)
void MakeF50F52Up( DWORD dwFlag, GB28_DATA_TIAOZHA_CNT *pTC, DWORD *pdwValue )
{
	CHECKPTR0( pTC );
	CHECKPTR0( pdwValue );
	if ( dwFlag&BIT0 )
	{
		pTC->byMonDKCnt = (BYTE)(*pdwValue++);
	}
	if ( dwFlag&BIT1 )
	{
		pTC->byBugDKCnt = (BYTE)(*pdwValue++);
	}
	if ( dwFlag&BIT2 )
	{
		pTC->byGDKCnt = (BYTE)(*pdwValue++);
	}
	if ( dwFlag&BIT3 )
	{
		pTC->byRemotKCnt = (BYTE)(*pdwValue++);
	}
}
//.#endif//#if(MFK_EK || MFK_PK)

//计算当前点数需要多少帧
void MakeFirstCurveFrm( CURVE_FRM_STRT *pcfs )
{
GB28_Td_c *pTdCurve;
BYTE byWantPtNum;
BYTE byFirstEnter = 1;
	CHECKPTR0(pcfs);
	pTdCurve = (GB28_Td_c*)Data( pcfs->pShBaseDwn );
	byWantPtNum = pTdCurve->byPointNum;
	pcfs->byCurFrm = 0;
	pcfs->byMaxFrm = 1;
	while ( byWantPtNum != 0 )
	{
		if( GB28BufIsEnough( pcfs->pShBaseUp, GetAfn0DFnSize(pcfs->pShBaseUp, pcfs->Fn, 1, pcfs->pShBaseDwn ,0) ) )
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
				Add( pcfs->pShBaseUp, AT_AFN_0D, pcfs->Fn );

				//上行帧曲线第一个结构为GB28_Td_c，不同的需特殊处理
				pcfs->pDTUup->pTdCurve = (GB28_Td_c*)Data( pcfs->pShBaseUp );
				memcpy( pcfs->pDTUup->pTdCurve, pcfs->pDTUdwn->pTdCurve, sizeof(GB28_Td_c) );
				continue;
			}
		}
		++pcfs->byMaxFrm;
		if (pTdCurve->byPointNum==1 || pcfs->byMaxFrm==0 )
		{
			Trace( "F%d 计算曲线点数=%d || 最大帧数=%d", pcfs->Fn, pTdCurve->byPointNum, pcfs->byMaxFrm);
			break;
		}
		//注：下行报文的需求个数被修改
		pTdCurve->byPointNum = byWantPtNum/pcfs->byMaxFrm + (byWantPtNum%pcfs->byMaxFrm); 
	}
	pTdCurve->byPointNum = byWantPtNum;
	pcfs->byCurPointNum = byWantPtNum/pcfs->byMaxFrm;
	pcfs->byLstPointNum = byWantPtNum-(byWantPtNum/pcfs->byMaxFrm*(pcfs->byMaxFrm-1) );
	if (pcfs->byMaxFrm == 1)
	{//一帧
		pcfs->pDTUup->pTdCurve->byPointNum = pcfs->byLstPointNum;
	}
	else
	{
		pcfs->pDTUup->pTdCurve->byPointNum = pcfs->byCurPointNum;
	}
}

//返回 TRUE-有下一帧， FALSE-最后一帧
BOOL MakeNextCurveFrm( CURVE_FRM_STRT *pcfs )
{
	CHECKPTR(pcfs, FALSE);
	if ( pcfs->byCurFrm >=pcfs->byMaxFrm-1 )
	{//最后一帧，由外部处理帧尾（与只有一帧相同）
		return FALSE;
	}
	++pcfs->byCurFrm;
	MoveNext( pcfs->pShBaseUp, AT_AFN_0D, pcfs->Fn );
	//结束组帧
	AddEC( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
	AddTp( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
	Add(  pcfs->pShBaseUp , ATE_TAIL, FT_NUL );
	//使用下一个缓冲区重新组帧
	_SmockWrite(  pcfs->pAfnBaseUp, pcfs->pShBaseUp, FO_MID );
	MoveFirst(  pcfs->pShBaseUp  );
	AddUnitID( pcfs->pAfnBaseDwn, pcfs->pShBaseUp, pcfs->Fn, pcfs->pn, 0 );//不判断长度
	MoveNext( pcfs->pShBaseUp, ATE_UNIT_ID, FT_NUL );
	Add( pcfs->pShBaseUp, AT_AFN_0D, pcfs->Fn );

	//上行帧曲线第一个结构为GB28_Td_c，不同的需特殊处理
	pcfs->pDTUup->pTdCurve = (GB28_Td_c*)Data( pcfs->pShBaseUp );
	memcpy( pcfs->pDTUup->pTdCurve, pcfs->pDTUdwn->pTdCurve, sizeof(GB28_Td_c) );
	if ( pcfs->byCurFrm >=pcfs->byMaxFrm-1 )
	{//最后一帧，由外部处理帧尾（与只有一帧相同）
		pcfs->pDTUup->pTdCurve->byPointNum = pcfs->byLstPointNum;
	}
	else
	{
		pcfs->pDTUup->pTdCurve->byPointNum = pcfs->byCurPointNum;
	}
	return TRUE;
}
#if(MUSER == MAR_HU_BEI)
//计算当前点数需要多少帧
void Make0DFirstFrm( CURVE_FRM_STRT *pcfs)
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
		if( GB28BufIsEnough( pcfs->pShBaseUp, GetAfn0DFnSize(pcfs->pShBaseUp, pcfs->Fn, 1 ,NULL,wNum) ) )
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
				Add( pcfs->pShBaseUp, AT_AFN_0D, pcfs->Fn );

				pcfs->pDTUup->pAfn0DF801up = (GB28_DATA_AFN0D_F801_UP*)Data( pcfs->pShBaseUp );
				memcpy( &pcfs->pDTUup->pAfn0DF801up->tdDay, &pcfs->pDTUdwn->pAfn0DF801dwn->tdDay, sizeof(GB28_Td_d) );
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
		pcfs->pDTUup->pAfn0DF801up->byNum = pcfs->byLstPointNum;
	}
	else
	{
		pcfs->pDTUup->pAfn0DF801up->byNum = pcfs->byCurPointNum;
	}
}
//返回 TRUE-有下一帧， FALSE-最后一帧
BOOL Make0DNextFrm( CURVE_FRM_STRT *pcfs )
{
	CHECKPTR(pcfs, FALSE);
	if ( pcfs->byCurFrm >=pcfs->byMaxFrm-1 )
	{//最后一帧，由外部处理帧尾（与只有一帧相同）
		return FALSE;
	}
	++pcfs->byCurFrm;
	MoveNext( pcfs->pShBaseUp, AT_AFN_0D, pcfs->Fn );
	//结束组帧
	AddEC( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
	AddTp( pcfs->pAfnBaseDwn, pcfs->pShBaseUp );
	Add(  pcfs->pShBaseUp , ATE_TAIL, FT_NUL );
	//使用下一个缓冲区重新组帧
	_SmockWrite(  pcfs->pAfnBaseUp, pcfs->pShBaseUp, FO_MID );
	MoveFirst(  pcfs->pShBaseUp  );
	AddUnitID( pcfs->pAfnBaseDwn, pcfs->pShBaseUp, pcfs->Fn, pcfs->pn, 0 );//不判断长度
	MoveNext( pcfs->pShBaseUp, ATE_UNIT_ID, FT_NUL );
	Add( pcfs->pShBaseUp, AT_AFN_0D, pcfs->Fn );

	//上行帧曲线第一个结构为GB28_Td_c，不同的需特殊处理
	pcfs->pDTUup->pAfn0DF801up = (GB28_DATA_AFN0D_F801_UP*)Data( pcfs->pShBaseUp );
	memcpy( &pcfs->pDTUup->pAfn0DF801up->tdDay, &pcfs->pDTUdwn->pAfn0DF801dwn->tdDay, sizeof(GB28_Td_d) );
	if ( pcfs->byCurFrm >=pcfs->byMaxFrm-1 )
	{//最后一帧，由外部处理帧尾（与只有一帧相同）
		pcfs->pDTUup->pAfn0DF801up->byNum = pcfs->byLstPointNum;
	}
	else
	{
		pcfs->pDTUup->pAfn0DF801up->byNum = pcfs->byCurPointNum;
	}
	return TRUE;
}
#endif
#endif //#if(MD_GB2008==YES)
