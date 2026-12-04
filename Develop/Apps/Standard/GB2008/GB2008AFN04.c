///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.4.29 wbw 增加停上电参数设置(与重庆冲突做修改)
//	2014.6.06 zhj 修改F10，对湖北用户不处理测量点1的设置（固定为交采）
//	2014.6.12 zhj 修改GB28A04F33ToCBCfg函数，将分端口存储的F33参数中的抄表时段格式与系统抄表时段格式统一
//	2014.6.13 zhj 修改GB28A04F10ToMetCfg函数，支持河南自定义的端口和大类号规则
//	2014.7.21 zhj 移植专变电能表事件分级上报
//	2014.8.14 zhj F104不再受FUNC_METEREVENT宏定义控制，改为由FUNC_CURDENSITY宏单独控制
//	2014.8.15 zhj 修改GB28A04F33ToCBCfg函数，兼容河南端口定义
//	2014.8.20 zhj 增加MoveNextAfn04中对F106的处理
///////////////////////////////////////////////////////////////
#include "GB2008Base.h"
#if(MD_GB2008==YES)
#include "GB2008AFN04.h"
#include "GB2008.h"
#include "GB2008Funs.h"
#include "sysPara.h"
#include "cgy.h"
extern BOOL SetWILPara(BYTE byChannel, BYTE byPower);
extern void ResetCollect(void);
extern WORD Get485MPNo(void);
static DWORD dwTmpNum=1;
#if (MUSER==MAR_ZHE_JIANG)
extern DWORD dwAckTime;
#endif
extern void CtrlSetTimeSwitch(DWORD dwCtrl);
///////////////////////////////////////////////////////////////
//	函 数 名 : GetAfn04F14NextArray
//	函数功能 : 获取AFN04_F14结构中的下一个总加组配置开始地址
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月24日
//	返 回 值 : 
//	参数说明 :	GB28_DATA_AFN04_F14_ARRAY* pPrv 当前ARRAY指针 结构中的byGroupMPCnt 必须赋值
//				
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F14_ARRAY* GetAfn04F14NextArray( GB28_DATA_AFN04_F14_ARRAY* pPrv )
{
	CHECKPTR( pPrv, NULLP );
	return (GB28_DATA_AFN04_F14_ARRAY*)((DWORD)pPrv + sizeof(GB28_DATA_AFN04_F14_ARRAY2)*pPrv->byGroupMPCnt 
								+ sizeof(GB28_DATA_AFN04_F14_ARRAY) - sizeof(BYTE) );
}

GB28_DATA_AFN04_F31_ARRAY* GetAfn04F31NextArray( GB28_DATA_AFN04_F31_ARRAY* pPrv )
{
	CHECKPTR( pPrv, NULLP );
	return (GB28_DATA_AFN04_F31_ARRAY*)((DWORD)pPrv) + sizeof(BYTE);
}
GB28_DATA_AFN04_F34_ARRAY* GetAfn04F34NextArray( GB28_DATA_AFN04_F34_ARRAY* pPrv )
{
	CHECKPTR( pPrv, NULLP );
	return (GB28_DATA_AFN04_F34_ARRAY*)((DWORD)pPrv) + sizeof(BYTE);
}
GB28_DATA_AFN04_F35_ARRAY* GetAfn04F35NextArray( GB28_DATA_AFN04_F35_ARRAY* pPrv )
{
	CHECKPTR( pPrv, NULLP );
	return (GB28_DATA_AFN04_F35_ARRAY*)((DWORD)pPrv) + sizeof(BYTE);
}
GB28_DATA_AFN04_F33_ARRAY* GetAfn04F33NextArray( GB28_DATA_AFN04_F33_ARRAY* pPrv )
{
	CHECKPTR( pPrv, NULLP );
	return (GB28_DATA_AFN04_F33_ARRAY*)((DWORD)pPrv + sizeof(GB28_DATA_TYPE_19)*2*pPrv->byCBPerdNum
								+ sizeof(GB28_DATA_AFN04_F33_ARRAY) - sizeof(BYTE) );
}

#if(MFK_EK || MFK_PK)
///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F41FirstArray
//	函数功能 : 获取第一套方案
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : 
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F41_ARRAY* GetGB28Afn04F41FirstArray( GB28_DATA_AFN04_F41 *pAfn04F41 )
{
	CHECKPTR( pAfn04F41, NULLP );
	if ( (pAfn04F41->byFlag&0x07) == 0 ) 
	{//无方案
		return NULLP;
	}
	return (GB28_DATA_AFN04_F41_ARRAY*)&pAfn04F41->_byArrayStartAddr;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F41NextArray
//	函数功能 : 获取下一套方案
//	处理过程 : 
//	备    注 : 方案的个数以及是否结束需调用方控制
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : GB28_DATA_AFN04_F41_ARRAY*为上次获取的指针
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F41_ARRAY* GetGB28Afn04F41NextArray( GB28_DATA_AFN04_F41_ARRAY *pAfn04F41ArrayCur )
{
	BYTE byPerCnt = GetBit1Cnt( pAfn04F41ArrayCur->byPerNo );
	CHECKPTR( pAfn04F41ArrayCur, NULLP );
	return (GB28_DATA_AFN04_F41_ARRAY*)( (DWORD)pAfn04F41ArrayCur
				+ sizeof(GB28_DATA_AFN04_F41_ARRAY2)*byPerCnt
				+ sizeof(GB28_DATA_AFN04_F41_ARRAY)-sizeof(BYTE)
				);	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F41FirstArray2
//	函数功能 : 获取第一个时段
//	处理过程 : 
//	备    注 : 后续的指针直接++即可
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : GB28_DATA_AFN04_F41_ARRAY*为上次获取的指针
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F41_ARRAY2* GetGB28Afn04F41FirstArray2( GB28_DATA_AFN04_F41_ARRAY *pAfn04F41Array )
{
	CHECKPTR( pAfn04F41Array, NULLP );
	if ( pAfn04F41Array->byPerNo == 0 )
	{//无方案
		return NULLP;
	}
	return (GB28_DATA_AFN04_F41_ARRAY2*)&pAfn04F41Array->_byArray2StartAddr;
}
#endif//#if(MFK_EK || MFK_PK)

///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F38FirstArray
//	函数功能 : 获取第一组
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2009年11月3日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : 
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F38_ARRAY* GetGB28Afn04F38FirstArray( GB28_DATA_AFN04_F38 *pAfn04F38 )
{
	CHECKPTR( pAfn04F38, NULLP );
	if ( pAfn04F38->byUsrLNum == 0 ) 
	{//无
		return NULLP;
	}
	return (GB28_DATA_AFN04_F38_ARRAY*)&pAfn04F38->_byArryStartAddr;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F38NextArray
//	函数功能 : 获取下一组
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2009年11月3日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : GB28_DATA_AFN04_F38_ARRAY*为上次获取的指针
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F38_ARRAY* GetGB28Afn04F38NextArray( GB28_DATA_AFN04_F38_ARRAY *pAfn04F38ArrayCur )
{
	CHECKPTR( pAfn04F38ArrayCur, NULLP );
	return (GB28_DATA_AFN04_F38_ARRAY*)( (DWORD)pAfn04F38ArrayCur
				+ sizeof(GB28_DATA_AFN04_F38_ARRAY2)*pAfn04F38ArrayCur->byInfoNum
				+ sizeof(GB28_DATA_AFN04_F38_ARRAY)-sizeof(BYTE)
				);	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F38FirstArray2
//	函数功能 : 获取第一个信息类元标志位
//	处理过程 : 
//	备    注 : 后续的指针直接++即可
//	作    者 : 王福广
//	时    间 : 2009年11月3日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : GB28_DATA_AFN04_F38_ARRAY*为上次获取的指针
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F38_ARRAY2* GetGB28Afn04F38FirstArray2( GB28_DATA_AFN04_F38_ARRAY *pAfn04F38Array )
{
	CHECKPTR( pAfn04F38Array, NULLP );
	if ( pAfn04F38Array->byInfoNum == 0 )
	{//无
		return NULLP;
	}
	return (GB28_DATA_AFN04_F38_ARRAY2*)&pAfn04F38Array->_byArry2StartAddr;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MoveNextAfn04
//	函数功能 : 将指针移动到下一个数据体
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 
//	参数说明 : pShBase SmockRead后的 GB28_DATA_SHELL_BASE 指针
//				ft 当前的Fn
///////////////////////////////////////////////////////////////
void MoveNextAfn04( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft )
{
	CHECKPTR0( pShBase );
	pShBase->_pCursor = (void*)( (DWORD)pShBase->_pCursor + GetAfn04FnSize( pShBase, ft, 0, 0 ) );
}
static FN_LEN s_FnLen[]=
{
	{FT_F1, sizeof(GB28_DATA_AFN04_F1)}, 
	{FT_F2, INVALID_LEN},
	{FT_F3, sizeof(GB28_DATA_AFN04_F3)}, 
	{FT_F4, sizeof(GB28_DATA_AFN04_F4)}, 
	{FT_F5, sizeof(GB28_DATA_AFN04_F5)}, 
	{FT_F6, sizeof(GB28_DATA_AFN04_F6)}, 	
	{FT_F7, INVALID_LEN}, 
	{FT_F8, sizeof(GB28_DATA_AFN04_F8)}, 
	{FT_F9, sizeof(GB28_DATA_AFN04_F9)}, 
	{FT_F10, INVALID_LEN}, 
	{FT_F11, INVALID_LEN}, 
	{FT_F12, sizeof(GB28_DATA_AFN04_F12)}, 
	{FT_F13, INVALID_LEN}, 
	{FT_F14, INVALID_LEN}, 
	{FT_F15, INVALID_LEN}, 
	{FT_F16, sizeof(GB28_DATA_AFN04_F16)}, 
	{FT_F17, sizeof(GB28_DATA_AFN04_F17)}, 
	{FT_F18, sizeof(GB28_DATA_AFN04_F18)}, 
	{FT_F19, sizeof(GB28_DATA_AFN04_F19)},
	{FT_F20, sizeof(GB28_DATA_AFN04_F20)}, 
	{FT_F21, sizeof(GB28_DATA_AFN04_F21)},
	{FT_F22, INVALID_LEN}, 
	{FT_F23, sizeof(GB28_DATA_AFN04_F23)}, 
	{FT_F24, sizeof(GB28_DATA_AFN04_F24)}, 
	{FT_F25, sizeof(GB28_DATA_AFN04_F25)}, 
	{FT_F26, sizeof(GB28_DATA_AFN04_F26)},
	{FT_F27, sizeof(GB28_DATA_AFN04_F27)}, 	
	{FT_F28, sizeof(GB28_DATA_AFN04_F28)}, 	
	{FT_F29, sizeof(GB28_DATA_AFN04_F29)}, 
	{FT_F30, sizeof(GB28_DATA_AFN04_F30)}, 
	{FT_F31, INVALID_LEN}, 
#if(GB2008_DEFINE_EX == BEI_JING_EX)
	{FT_F32, INVALID_LEN}, 
	{FT_F90, sizeof(GB28_DATA_AFN04_F90)},
#endif
	{FT_F33, INVALID_LEN}, 
	{FT_F34, INVALID_LEN}, 
	{FT_F35, INVALID_LEN},
	{FT_F36, sizeof(GB28_DATA_AFN04_F36)},
	{FT_F37, INVALID_LEN},
	{FT_F38, INVALID_LEN},
	{FT_F39, INVALID_LEN},
#if(MFK_EK || MFK_PK)
	{FT_F41, INVALID_LEN},
	{FT_F42, sizeof(GB28_DATA_AFN04_F42)},
	{FT_F43, sizeof(GB28_DATA_AFN04_F43)},
	{FT_F44, sizeof(GB28_DATA_AFN04_F44)},
	{FT_F45, sizeof(GB28_DATA_AFN04_F45)},
	{FT_F46, sizeof(GB28_DATA_AFN04_F46)},
	{FT_F47, sizeof(GB28_DATA_AFN04_F47)},
	{FT_F48, sizeof(GB28_DATA_AFN04_F48)},
	{FT_F49, sizeof(GB28_DATA_AFN04_F49)},

#endif//#if(MFK_EK || MFK_PK)
	{FT_F57, sizeof(GB28_DATA_AFN04_F57)}, 
	{FT_F58, sizeof(GB28_DATA_AFN04_F58)}, 
	{FT_F59, sizeof(GB28_DATA_AFN04_F59)}, 
	{FT_F60, sizeof(GB28_DATA_AFN04_F60)},
	{FT_F61, sizeof(GB28_DATA_AFN04_F61)},

	{FT_F65, INVALID_LEN},
	{FT_F66, INVALID_LEN},

	{FT_F67, sizeof(GB28_DATA_AFN04_F67)},
	{FT_F68, sizeof(GB28_DATA_AFN04_F68)},
		//F69~F72 备用
#if(MAX_CAP_NUM)
	{FT_F73, sizeof(GB28_DATA_AFN04_F73)},
	{FT_F74, sizeof(GB28_DATA_AFN04_F74)},
	{FT_F75, sizeof(GB28_DATA_AFN04_F75)},
	{FT_F76, sizeof(GB28_DATA_AFN04_F76)},
		//F77~F80 备用
#endif//#if(MAX_CAP_NUM)
	{FT_F81, sizeof(GB28_DATA_AFN04_F81)},
	{FT_F82, sizeof(GB28_DATA_AFN04_F82)},
	{FT_F83, sizeof(GB28_DATA_AFN04_F83)},
#if(MUSER == MAR_SHAN_DONG)
	{FT_F88,sizeof(GB28_DATA_AFN04_F88)},
#endif	
	{FT_F89, sizeof(GB28_DATA_AFN04_F89)},
	{FT_F90, sizeof(GB28_DATA_AFN04_F90)},
	{FT_F91, sizeof(GB28_DATA_AFN04_F91)},
#if(FUNC_POWERDWNCHK)//zdzh
	{FT_F97, INVALID_LEN},
	{FT_F98, sizeof(GB28_DATA_AFN04_F98)},
#else
	#if(GB2008_DEFINE_EX==CHONG_QING_EX)
		{FT_F197, sizeof(GB28_DATA_AFN04_F197)},
		{FT_F198, sizeof(GB28_DATA_AFN04_F198)},
		{FT_F199,sizeof(GB28_DATA_AFN04_F199)},
	#endif
#endif
	//曲线密度设置 zhj 2014.8.14
#if FUNC_CURDENSITY
	{FT_F104,sizeof(GB28_DATA_AFN04_F104)},
#endif
	//电能表事件采集
#if FUNC_METEREVENT
	{FT_F105,sizeof(GB28_DATA_AFN04_F105)},
	{FT_F106, INVALID_LEN}, //zhj 2014.8.20
	{FT_F107,sizeof(GB28_DATA_AFN04_F107)},
#endif
#if(GB2008_DEFINE_EX==JIANG_SU_EX)
	{FT_F111, sizeof(GB28_DATA_AFN04_F111)},
	{FT_F112, INVALID_LEN},
#endif
	{FT_F150, sizeof(GB28_DATA_AFN04_F150)},	
/*#if(GB2008_DEFINE_EX==BEI_JING_EX)
	{FT_F89, sizeof(GB28_DATA_AFN04_F89)},
#endif*/
	{FT_F238, sizeof(GB28_DATA_AFN04_F238)},	//威思顿自定义对时开关
#if(MUSER == MAR_HU_BEI)	//zhj 2014.5.24
	{FT_F801, INVALID_LEN},
#endif
#if(MUSER == MAR_ZHE_JIANG)	//wbw  14.10.10
	{FT_F296, sizeof(GB28_DATA_AFN04_F296)},
	{FT_F297, sizeof(GB28_DATA_AFN04_F297)},
	{FT_F298, sizeof(GB28_DATA_AFN04_F298)},
	{FT_F299, sizeof(GB28_DATA_AFN04_F299)},
#endif
		//F84~F248 备用
};
DWORD GetAfn04FnSize(  GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft, BYTE byMax, WORD pn )
{
	BYTE by;
	BYTE byType;
	DWORD dwLen;	
	DWORD dwInd;
	DATA_TYPE_AFN04_UNION dtuDwn;
	DATA_TYPE_AFN04_UNION_ARRY dtuDwnArry;
	TTkGBCfg Cfg;

	CHECKPTR( pShBase, 0 );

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
		if ( 0 == (pShBase->_pFullFrame->pFrame->Ctrl.byCtrl&CTRL_DIR) ) //zhj 2014.5.24
		{//下行
			pShBase->_pCursor = pShBase->_pDataEnd; //下行结束,
		}
		//上行保持pShBase->_pCursor不变
		return 0;
	}
	//需特殊处理的
	if( ft==FT_F2 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F2)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F2_ARRAY)*16;
		}
		return sizeof(GB28_DATA_AFN04_F2)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F2_ARRAY)*(((GB28_DATA_AFN04_F2*)Data(pShBase))->byTransCnt&0x7F);
	}
	else if( ft==FT_F7 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F7)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F7_ARRAY);
		}
		dtuDwnArry.pAfn04F7Arry = (GB28_DATA_AFN04_F7_ARRAY*)&((GB28_DATA_AFN04_F7*)Data(pShBase))->_byArrayStartAddr;
		return sizeof(GB28_DATA_AFN04_F7)-sizeof(BYTE)
					+ ((GB28_DATA_AFN04_F7*)Data(pShBase))->byPrxyUsrLen + 1
					+ dtuDwnArry.pAfn04F7Arry->DataSet[((GB28_DATA_AFN04_F7*)Data(pShBase))->byPrxyUsrLen]
					+ 2;
	}
	else if ( ft==FT_F10 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F10) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F10_ARRAY)*10;
		}
		return sizeof(GB28_DATA_AFN04_F10) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F10_ARRAY)*( ((GB28_DATA_AFN04_F10*)Data(pShBase))->wMeterCnt );
	}
	else if ( ft==FT_F11 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F11) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F11_ARRAY)*MAX_PULSE_INPUT;
		}
		return sizeof(GB28_DATA_AFN04_F11) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F11_ARRAY)*( ((GB28_DATA_AFN04_F11*)Data(pShBase))->byPulseCnt );

	}
	else if ( ft==FT_F13 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F13) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F13_ARRAY)*MAX_ANALOG_NUM;
		}
		return sizeof(GB28_DATA_AFN04_F13) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F13_ARRAY)*( ((GB28_DATA_AFN04_F13*)Data(pShBase))->bySimCnt );
	}
	else if ( ft==FT_F14 )
	{
		if ( byMax ) 
		{
			return ( sizeof(GB28_DATA_AFN04_F14_ARRAY2)*MAX_GRP_NUM
					+ sizeof(GB28_DATA_AFN04_F14_ARRAY) - sizeof(BYTE) 
				   )*8 + sizeof(GB28_DATA_AFN04_F14) - sizeof(BYTE);
		}
		dtuDwn.pAfn04F14 = (GB28_DATA_AFN04_F14*)Data( pShBase );
		dwLen = sizeof(GB28_DATA_AFN04_F14) - sizeof(BYTE);

		dtuDwnArry.pAfn04F14Arry = (GB28_DATA_AFN04_F14_ARRAY*)&dtuDwn.pAfn04F14->_byArrayStartAddr;
		for ( by=0; by<((GB28_DATA_AFN04_F14*)Data(pShBase))->byGroupCnt; ++by )
		{
			dwLen = dwLen + sizeof(GB28_DATA_AFN04_F14_ARRAY) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F14_ARRAY2)*dtuDwnArry.pAfn04F14Arry->byGroupMPCnt;
			dtuDwnArry.pAfn04F14Arry = GetAfn04F14NextArray( dtuDwnArry.pAfn04F14Arry );
		}
		return dwLen;
	}
	else if ( ft==FT_F15 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F15) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F15_ARRAY)*MAX_DIFF_NUM;
		}
		return sizeof(GB28_DATA_AFN04_F15) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F15_ARRAY)*( ((GB28_DATA_AFN04_F15*)Data(pShBase))->byGroupCnt );
	}
	else if ( ft==FT_F22 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F22) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_03)*48;
		}
		return sizeof(GB28_DATA_AFN04_F22) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_03)*((GB28_DATA_AFN04_F22*)Data(pShBase))->byFvNum;
	}
	else if ( ft==FT_F31 )
	{
		dtuDwn.pAfn04F31 = (GB28_DATA_AFN04_F31*)Data( pShBase );
		dwLen = sizeof(GB28_DATA_AFN04_F31) - sizeof(BYTE);
		
		dtuDwnArry.pAfn04F31Arry = (GB28_DATA_AFN04_F31_ARRAY*)&dtuDwn.pAfn04F31->_byArrayStartAddr;
		for ( by=0; by<dtuDwn.pAfn04F31->byNum; ++by )
		{
			dwLen = dwLen + sizeof(GB28_DATA_AFN04_F31_ARRAY);
			dtuDwnArry.pAfn04F31Arry = GetAfn04F31NextArray( dtuDwnArry.pAfn04F31Arry );
		}
		return dwLen;
	}
#if(GB2008_DEFINE_EX == BEI_JING_EX)
	else if(ft == FT_F32)
	{
		dtuDwn.pAfn04F32 = (GB28_DATA_AFN04_F32*)Data(pShBase);
		dwLen = sizeof(GB28_DATA_AFN04_F32)-sizeof(BYTE);
		if (byMax)
		{
			dwLen = dwLen + sizeof(GB28_DATA_AFN04_F32_ARRAY)*8;
		}
		else
		{
			dwLen = dwLen + sizeof(GB28_DATA_AFN04_F32_ARRAY)*(dtuDwn.pAfn04F32->RelayDeep );
		}		
		return dwLen;
	}
#endif
	else if ( ft==FT_F33 )
	{
		if ( byMax )
		{
			return sizeof(GB28_DATA_AFN04_F33) - sizeof(BYTE)
					+ (sizeof(GB28_DATA_TYPE_19)*2*24+sizeof(GB28_DATA_AFN04_F33_ARRAY)- sizeof(BYTE))*2;//最多2路485
		}
		dtuDwn.pAfn04F33 = (GB28_DATA_AFN04_F33*)Data( pShBase );
		dwLen = sizeof(GB28_DATA_AFN04_F33) - sizeof(BYTE);

		dtuDwnArry.pAfn04F33Arry = (GB28_DATA_AFN04_F33_ARRAY*)&dtuDwn.pAfn04F33->_byArrayStartAddr;
		for ( by=0; by<dtuDwn.pAfn04F33->byNum; ++by )
		{
			dwLen = dwLen + sizeof(GB28_DATA_AFN04_F33_ARRAY) - sizeof(BYTE)
					+ sizeof(GB28_DATA_TYPE_19)*2*dtuDwnArry.pAfn04F33Arry->byCBPerdNum;
			dtuDwnArry.pAfn04F33Arry = GetAfn04F33NextArray( dtuDwnArry.pAfn04F33Arry );
		}
		return dwLen;
	}
	else if ( ft==FT_F34 )
	{
		if ( byMax )
		{
			dtuDwn.pAfn04F34 = (GB28_DATA_AFN04_F34*)Data( pShBase );
			return sizeof(GB28_DATA_AFN04_F34) - sizeof(BYTE)
			+ sizeof(GB28_DATA_AFN04_F34_ARRAY)*4;
		}
		dtuDwn.pAfn04F34 = (GB28_DATA_AFN04_F34*)Data( pShBase );
		return sizeof(GB28_DATA_AFN04_F34) - sizeof(BYTE)
			+ sizeof(GB28_DATA_AFN04_F34_ARRAY)*(dtuDwn.pAfn04F34->byNum);
	}
	else if ( ft==FT_F35 )
	{
		if ( byMax )
		{
			dtuDwn.pAfn04F35 = (GB28_DATA_AFN04_F35*)Data( pShBase );
			return sizeof(GB28_DATA_AFN04_F35) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F35_ARRAY)*4;
		}
		dtuDwn.pAfn04F35 = (GB28_DATA_AFN04_F35*)Data( pShBase );
		return sizeof(GB28_DATA_AFN04_F35) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F35_ARRAY)*(dtuDwn.pAfn04F35->byVipNum);
	}
	else if ( ft==FT_F37 )
	{
		if ( byMax )
		{
			return sizeof(GB28_DATA_AFN04_F37) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F37_ARRAY)*JL_MAX_NUM;
		}
		dtuDwn.pAfn04F37 = (GB28_DATA_AFN04_F37*)Data( pShBase );
		return sizeof(GB28_DATA_AFN04_F37) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F37_ARRAY)*(dtuDwn.pAfn04F37->byJLNum&0x0F);
	}
	else if ( ft==FT_F38 || ft==FT_F39)
	{
		if ( byMax )
		{
			return sizeof(GB28_DATA_AFN04_F38) - sizeof(BYTE)
					+ (sizeof(GB28_DATA_AFN04_F38_ARRAY)-sizeof(BYTE)+31*sizeof(GB28_DATA_AFN04_F38_ARRAY2))*16;
		}
		dwLen = 0;
		dtuDwn.pAfn04F38 = (GB28_DATA_AFN04_F38*)Data( pShBase );
		dwLen = sizeof(GB28_DATA_AFN04_F38) - sizeof(BYTE);

		dtuDwnArry.pAfn04F38Arry =  GetGB28Afn04F38FirstArray( dtuDwn.pAfn04F38 );
		if ( dtuDwnArry.pAfn04F38Arry == NULLP ) 
		{
			return dwLen;
		}
		for ( by=0; by<dtuDwn.pAfn04F38->byUsrLNum; ++by )
		{
			dwLen = dwLen + sizeof(GB28_DATA_AFN04_F38_ARRAY) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F38_ARRAY2)*dtuDwnArry.pAfn04F38Arry->byInfoNum;
			dtuDwnArry.pAfn04F38Arry = GetGB28Afn04F38NextArray( dtuDwnArry.pAfn04F38Arry );
			if ( dtuDwnArry.pAfn04F38Arry == NULLP ) 
			{
				break;
			}
		}
		return dwLen;
	}
#if(MFK_EK || MFK_PK)
	else if ( ft==FT_F41 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F41) - sizeof(BYTE)
				+ (sizeof(GB28_DATA_AFN04_F41_ARRAY) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F41_ARRAY2)*8)*3;
		}
		dwLen = 0;
		dtuDwn.pAfn04F41 = (GB28_DATA_AFN04_F41*)Data( pShBase );
		dwLen = sizeof(GB28_DATA_AFN04_F41) - sizeof(BYTE);

		dtuDwnArry.pAfn04F41Arry =  GetGB28Afn04F41FirstArray( dtuDwn.pAfn04F41 );
		if ( dtuDwnArry.pAfn04F41Arry == NULLP ) 
		{
			return dwLen;
		}
		for ( by=0; by<GetBit1Cnt( dtuDwn.pAfn04F41->byFlag ); ++by )
		{
			dwLen = dwLen + sizeof(GB28_DATA_AFN04_F41_ARRAY) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F41_ARRAY2)*GetBit1Cnt(dtuDwnArry.pAfn04F41Arry->byPerNo);
			dtuDwnArry.pAfn04F41Arry = GetGB28Afn04F41NextArray( dtuDwnArry.pAfn04F41Arry );
			if ( dtuDwnArry.pAfn04F41Arry == NULLP ) 
			{
				break;
			}
		}
		return dwLen;
	}
#endif//#if(MFK_EK || MFK_PK)
	else if ( ft==FT_F65 )
	{
		if ( byMax ) 
		{
			byType = FKTK_CLASS1;
			if ( pn != 0 && task_ReadCfg( (BYTE)pn, &byType, &Cfg ) ) 
			{
				return sizeof(GB28_DATA_AFN04_F65) - sizeof(BYTE)
						+ sizeof(GB28_DATA_AFN04_F65_ARRAY)*Cfg.byDataNum;
			}
			return sizeof(GB28_DATA_AFN04_F65) - sizeof(BYTE)
						+ sizeof(GB28_DATA_AFN04_F65_ARRAY)*MAX_GBTASK_DINUM;
		}
		return sizeof(GB28_DATA_AFN04_F65) - sizeof(BYTE)
						+ sizeof(GB28_DATA_AFN04_F65_ARRAY)*((GB28_DATA_AFN04_F65*)Data(pShBase))->byDUIDCnt;
	}
	else if ( ft==FT_F66 )
	{
		if ( byMax ) 
		{
			byType = FKTK_CLASS2;
			if ( pn != 0 && task_ReadCfg( (BYTE)pn, &byType, &Cfg ) ) 
			{
				return sizeof(GB28_DATA_AFN04_F65) - sizeof(BYTE)
						+ sizeof(GB28_DATA_AFN04_F65_ARRAY)*Cfg.byDataNum;
			}
			return sizeof(GB28_DATA_AFN04_F66) - sizeof(BYTE)
						+ sizeof(GB28_DATA_AFN04_F66_ARRAY)*MAX_GBTASK_DINUM;
		}
		return sizeof(GB28_DATA_AFN04_F66) - sizeof(BYTE)
						+ sizeof(GB28_DATA_AFN04_F66_ARRAY)*((GB28_DATA_AFN04_F66*)Data(pShBase))->byDUIDCnt;
	}
#if(FUNC_POWERDWNCHK)//zdzh
	else if ( ft==FT_F97 )
	{
		if ( byMax )
		{
			return sizeof(GB28_DATA_AFN04_F97) - sizeof(BYTE)
				   + sizeof(GB28_DATA_AFN04_F97_ARRAY)*6;
		}
		if (  (((GB28_DATA_AFN04_F97*)Data(pShBase))->byFlagCJ & BIT1) == BIT1 ) //wbw 2014.05.23 随机选择不带测量点
			return sizeof(GB28_DATA_AFN04_F97) - sizeof(BYTE);
		else
			return sizeof(GB28_DATA_AFN04_F97) - sizeof(BYTE)
				   + sizeof(GB28_DATA_AFN04_F97_ARRAY)*( ((GB28_DATA_AFN04_F97*)Data(pShBase))->wNum );
	}
#endif
#if FUNC_METEREVENT
	else if( ft==FT_F106 ) //zhj 2014.8.20
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F106)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F106_ARRAY)*MAX_METEREVENT_NUM;
		}
		return sizeof(GB28_DATA_AFN04_F106)-sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F106_ARRAY)*(((GB28_DATA_AFN04_F106*)Data(pShBase))->byMeterNum);
	}

#endif
#if(GB2008_DEFINE_EX==JIANG_SU_EX)
	else if ( ft==FT_F112 )
	{
		if ( byMax ) 
		{
			return sizeof(GB28_DATA_AFN04_F112) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F112_ARRAY)*10;
		}
		return sizeof(GB28_DATA_AFN04_F112) - sizeof(BYTE)
					+ sizeof(GB28_DATA_AFN04_F112_ARRAY)*( ((GB28_DATA_AFN04_F112*)Data(pShBase))->wNum );
	}
#endif
#if(MUSER == MAR_HU_BEI)	//zhj 2014.5.24
	else if(ft == FT_F801)
	{
		if(byMax)
			return sizeof(GB28_DATA_AFN04_F801) - sizeof(BYTE)+sizeof(GB28_DATA_TYPE_19)*24;
		dtuDwn.pAfn04F801 = (GB28_DATA_AFN04_F801*)Data( pShBase );
		dwLen = sizeof(GB28_DATA_AFN04_F801) - sizeof(BYTE);
		dwLen +=sizeof(GB28_DATA_TYPE_19)*2*dtuDwn.pAfn04F801->byCBPerdNum;
		return dwLen;
	}
#endif
	Trace("不应该到此游荡GetAfn04FnSize F%d", ft);
	return 0;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : DealAfn04
//	函数功能 : 处理AFN04请求
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 
//	参数说明 : SmockRead后的 GB28_FULL_FRAME_AFN_BASE 指针
///////////////////////////////////////////////////////////////
void DealAfn04( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn )
{
	GB28_DATA_SHELL_BASE shBaseDwn;
	DATA_TYPE_AFN04_UNION dtuDwn;
	DATA_TYPE_AFN04_UNION_ARRY dtuDwnArry;
	Fn_TYPE FnArray[8];
	//WORD pnArray[64];
	DWORD FnCnt, pnCnt, FnpnCnt=0;
	DWORD FnI, pnI;
	//与底层交互变量
	TGB2008	*p = (TGB2008*)GethApp();
	FLAG_UNION uFlag; //标志参数
	FLAG_ARRAY_UNION uValue; //数据参数数组
	WORD wInd, wInd2,wCnt,wSampleNo;
	BYTE byInd,byCnt; //
	CFG_UNION CfgUnion;
#if(FUN_SMS_EXT == YES)
	TPort *pPort;
#endif

	//上行报文组装使用的变量
	GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
	GB28_DATA_SHELL_BASE shBaseUp; 
	DATA_TYPE_AFN00_UNION dtUnionUp;
#define MAX_FN_CNT 32
	typedef struct DEAL_RESULT
	{
		GB28_DATA_UNIT_ID unitID; //数据标识
		ERR_DENY_CODE edc; //错误码
	}DEAL_RESULT;
	DEAL_RESULT DealResult[MAX_FN_CNT];
	DWORD byYesCnt=0, byNoCnt=0; //确认、否认的个数
	
	DATA_TYPE_DT_UNION unDT;

	BYTE byErrType, byErrData[16];
#if(MUSER==MAR_ZHE_JIANG)
	TTime tChkTime;
	TSysData *pSysData=gpSysData;
	TSysCfg *pSysCfg=&gSysCfg;
	DWORD dwTmp;
	long dwTimeTmp;
	DWORD Para[16];
#endif
	memset(&uValue,0,sizeof(FLAG_ARRAY_UNION));
	//	CHECKPTR0( pAfnBaseDwn );
	if ( !SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_04 ) )
	{
		return;
	}
	memset( DealResult, 0, sizeof(DEAL_RESULT)*MAX_FN_CNT );
	
	if ( GB28CheckPassWord( pAfnBaseDwn, PW(pAfnBaseDwn)->szPW, &byErrType, byErrData ) ) 
	{//密码正确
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
					if ( Data(&shBaseDwn) == NULLP )
					{//严重错误,无法继续
						Trace("AFN04严重错误无法继续.Dwn[%x]", Data(&shBaseDwn) );
						return;
					}
					//设缺省
//					if ( !Afn04pnIsValid( FnArray[FnI], p->pnArray[pnI] ) )
//					{
//						continue;
//					}
					DealResult[FnpnCnt].unitID = GetDataUnitID( FnArray[FnI], p->pnArray[pnI] );
					DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
					switch( FnArray[FnI] ) 
					{
					case FT_F1://终端通信参数设置
						dtuDwn.pAfn04F1 = (GB28_DATA_AFN04_F1*)Data(&shBaseDwn);
						uFlag.wFlag = 0x1F;
						uValue.wArry[0] = dtuDwn.pAfn04F1->byRTS*20;
						uValue.wArry[1] = dtuDwn.pAfn04F1->byUpRTS*60;
						uValue.wArry[2] = WX86(dtuDwn.pAfn04F1->wTOandReCnt)&0x0FFF;
						uValue.wArry[3] = (WX86(dtuDwn.pAfn04F1->wTOandReCnt)&0x3000)>>12;
						uValue.wArry[4] = dtuDwn.pAfn04F1->byCONFlag;
						if ( sys_GDWSysParaWrite( uFlag.wFlag, uValue.wArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK;
						}
						uValue.wArry[5] = dtuDwn.pAfn04F1->byPeriod;
						//心跳间隔
						sys_SysParaWrite(BIT0,&uValue.wArry[5]);						
						break;
					case FT_F2://终端中继转发设置
						dtuDwn.pAfn04F2 = (GB28_DATA_AFN04_F2*)Data(&shBaseDwn);
						uFlag.dwFlag = 0x3FFFF;
						uValue.wArry[0] = (WORD)((dtuDwn.pAfn04F2->byTransCnt&BIT7)>>7);
						uValue.wArry[1] = dtuDwn.pAfn04F2->byTransCnt&0x7F;
						dtuDwnArry.pAfn04F2Arry = (GB28_DATA_AFN04_F2_ARRAY*)&dtuDwn.pAfn04F2->_byArrayStartAddr;
						for ( byInd = 0; byInd<uValue.wArry[1]; ++byInd )
						{
							uValue.wArry[byInd+2] = dtuDwnArry.pAfn04F2Arry[byInd].wTransSAddr;
						}
						if ( sys_GDWFwdParaWrite( uFlag.dwFlag, uValue.wArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK;
						}
						break;
					case FT_F3://主站IP 地址和端口
						dtuDwn.pAfn04F3 = (GB28_DATA_AFN04_F3*)Data(&shBaseDwn);
						uFlag.wFlag = 0x0F;
						uValue.dwArry[0] = DW68K(dtuDwn.pAfn04F3->dwMainIP);
						uValue.dwArry[1] = WX86(dtuDwn.pAfn04F3->wMainPort);
						uValue.dwArry[2] = DW68K(dtuDwn.pAfn04F3->dwBakIP);
						uValue.dwArry[3] = WX86(dtuDwn.pAfn04F3->wBakPort);
						//用到8*4=32
						for(byInd=0;byInd<16;++byInd)
						{
							if (dtuDwn.pAfn04F3->szAPN[byInd]==' ')
							{
								dtuDwn.pAfn04F3->szAPN[byInd] = '\0';
							}
						}
						memcpy( &uValue.szArry[100], dtuDwn.pAfn04F3->szAPN, 16 );
						uValue.szArry[116] = '\0';
						if ( sys_IPPortWrite( uFlag.wFlag, uValue.dwArry )
							&& sys_APNParaWrite( BIT0, &uValue.szArry[100] ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
					#if(FUN_SMS_EXT	== YES)
							pPort = (TPort*)GethPort();
							if(HLBYTE(pPort->Cfg.dwID) == (MRF_PORT+1))
							{//短信端口直接生效端口参数
								FreshUartPort();								
							}
					#endif							
						}
						break;
					case FT_F4://主站电话号码和短信中心号码
						dtuDwn.pAfn04F4 = (GB28_DATA_AFN04_F4*)Data(&shBaseDwn);
						GB28PhoneByte2Char( dtuDwn.pAfn04F4->byZ, uValue.szArry, TD12 );
						GB28PhoneByte2Char( dtuDwn.pAfn04F4->bySM, &uValue.szArry[20], TD12 );
						if ( sys_GDWPhoneWrite( BIT1, uValue.szArry )
							&& sys_GDWPhoneWrite( BIT0, &uValue.szArry[20] ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F5://认证参数
						dtuDwn.pAfn04F5 = (GB28_DATA_AFN04_F5*)Data(&shBaseDwn);
						uValue.wArry[0] = dtuDwn.pAfn04F5->byPwdArithNo;
						uValue.wArry[1] = WX86(dtuDwn.pAfn04F5->wPwd);											
						if ( sys_SysParaWrite( BIT8 | BIT9, uValue.wArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F6://终端组地址设置
						dtuDwn.pAfn04F6 = (GB28_DATA_AFN04_F6*)Data(&shBaseDwn);
						for ( byInd = 0; byInd<8; ++byInd )
						{
							uValue.wArry[byInd] = WX86(dtuDwn.pAfn04F6->wGroupAddr[byInd]);
						}
						if ( sys_GDWGAddrWrite(uValue.wArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F7://终端抄表日设置
						dtuDwn.pAfn04F7 = (GB28_DATA_AFN04_F7*)Data(&shBaseDwn);
						//终端IP地址和端口
						dtuDwnArry.pAfn04F7Arry = (GB28_DATA_AFN04_F7_ARRAY*)&dtuDwn.pAfn04F7->_byArrayStartAddr;
						DealResult[FnpnCnt].edc = EDC_OK; 
						uFlag.wFlag = BIT4|BIT6|BIT7|BIT10|BIT11|BIT12;
						uValue.dwArry[0] = DW68K(dtuDwn.pAfn04F7->dwNGIP);
						uValue.dwArry[1] = DW68K(dtuDwn.pAfn04F7->dwPrxyIP);
						uValue.dwArry[2] = WX86(dtuDwn.pAfn04F7->wPrxyPort);
						uValue.dwArry[3] = DW68K(dtuDwn.pAfn04F7->dwSelfIP);
						uValue.dwArry[4] = WX86( MW(dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwn.pAfn04F7->byPrxyUsrLen+dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwn.pAfn04F7->byPrxyUsrLen]+2],
							dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwn.pAfn04F7->byPrxyUsrLen+dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwn.pAfn04F7->byPrxyUsrLen]+1]) );
						uValue.dwArry[5] = DW68K(dtuDwn.pAfn04F7->dwSelfMask);
						if ( !sys_IPPortWrite( uFlag.wFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
						}
						uFlag.wFlag = BIT5|BIT6;
						uValue.wArry[0] = dtuDwn.pAfn04F7->byPrxyType;
						uValue.wArry[1] = dtuDwn.pAfn04F7->byPrxyConMode;
						if ( !sys_GDWSysParaWrite( uFlag.wFlag, uValue.wArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
						}
						memcpy( uValue.szArry, (char*)dtuDwnArry.pAfn04F7Arry->DataSet, dtuDwn.pAfn04F7->byPrxyUsrLen );
                       	memcpy( &uValue.szArry[32], (char*)&dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwn.pAfn04F7->byPrxyUsrLen+1],
							(dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwn.pAfn04F7->byPrxyUsrLen]+2));
					
						uValue.szArry[32+dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwnArry.pAfn04F7Arry->DataSet[dtuDwn.pAfn04F7->byPrxyUsrLen]+2]]='\0';
						uValue.szArry[dtuDwn.pAfn04F7->byPrxyUsrLen]='\0';

						for(byInd=0;byInd<64;++byInd)
						{
							if (uValue.szArry[byInd]==' ')
							{
								uValue.szArry[byInd] = '\0';
							}
						}
						uFlag.byFlag = BIT3|BIT4;
						if ( !sys_GDWProxyInfoWrite(uValue.szArry, &uValue.szArry[32]) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
						}
						break;
					case FT_F8://终端事件记录配置设置
						dtuDwn.pAfn04F8 = (GB28_DATA_AFN04_F8*)Data(&shBaseDwn);
						//F8 终端上行通信工作方式（以太专网或虚拟专网）
						
						uValue.dwArry[0] = WX86(dtuDwn.pAfn04F8->wRedialInv);
						uValue.wArry[1]  = dtuDwn.pAfn04F8->byWorkMode;						
						sys_SysParaWrite((WORD)(BIT1 | BIT3),uValue.wArry);
						
						uFlag.byFlag	 = 0x07;//BIT0-2
						uValue.dwArry[0] = dtuDwn.pAfn04F8->byRedialCnt;
						uValue.dwArry[1] = dtuDwn.pAfn04F8->byAutoOffTime;
						uValue.dwArry[2] = MDW( 0, dtuDwn.pAfn04F8->byPerdFlag[2],
											dtuDwn.pAfn04F8->byPerdFlag[1], dtuDwn.pAfn04F8->byPerdFlag[0] );					
	
						DealResult[FnpnCnt].edc = EDC_OK; 
						if ( !sys_GDWComParaWrite( uFlag.byFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						SetWorkMode( dtuDwn.pAfn04F8->byWorkMode, dtuDwn.pAfn04F8->byAutoOffTime );
						break;
					case FT_F9://终端事件记录配置设置
						dtuDwn.pAfn04F9 = (GB28_DATA_AFN04_F9*)Data(&shBaseDwn);
						memcpy( uValue.szArry, dtuDwn.pAfn04F9->byEventValidFlag, sizeof(BYTE)*8 );
						memcpy( &uValue.szArry[20], dtuDwn.pAfn04F9->byEventGradeFlag, sizeof(BYTE)*8 );
						if ( sys_GDWCfgAlmMask( BIT0, uValue.szArry )
							&& sys_GDWCfgAlmMask( BIT1, &uValue.szArry[20] ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F10://终端电能表/交流采样装置配置参数
						dtuDwn.pAfn04F10 = (GB28_DATA_AFN04_F10*)Data(&shBaseDwn);
						if( dtuDwn.pAfn04F10->wMeterCnt > MAX_MP_NUM )
						{
							Trace("设置的电表数超限[0xFFFF](%d)", dtuDwn.pAfn04F10->wMeterCnt );
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
						wCnt = (WORD)dtuDwn.pAfn04F10->wMeterCnt;
						dtuDwnArry.pAfn04F10Arry = (GB28_DATA_AFN04_F10_ARRAY*)&dtuDwn.pAfn04F10->_byArrayStartAddr;
						if ( wCnt ==0  )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
							break;
						}
						DealResult[FnpnCnt].edc = EDC_OK; 
						for ( wInd=0; wInd<wCnt; ++wInd )
						{//检查序号是否唯一
							for( wInd2=wInd+1; wInd2<wCnt; ++wInd2 )
							{
								if ( dtuDwnArry.pAfn04F10Arry[wInd].wMPSeq == dtuDwnArry.pAfn04F10Arry[wInd2].wMPSeq ) 
								{//有重复序号
									DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
									wInd = wCnt;
									break;
								}
							}
						}
						if ( DealResult[FnpnCnt].edc == EDC_DATA_ERROR ) 
						{
							break;
						}
						for ( wInd=0; wInd<wCnt; ++wInd )
						{
				#if(MUSER == MAR_HU_BEI) //zhj 2014.6.6
							if(dtuDwnArry.pAfn04F10Arry[wInd].wMPNo == 1) //湖北不处理对1号测量点的端口设置
							{
								if((dtuDwnArry.pAfn04F10Arry[wInd].byPortandBaud&0x1F) != 1) //zhj 2014.7.24
									continue;
							}
				#endif
							if( !GB28A04F10ToMetCfg( &dtuDwnArry.pAfn04F10Arry[wInd], &CfgUnion.Met, TD12 ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
								break;
							}
							if(dtuDwnArry.pAfn04F10Arry[wInd].wMPNo == 0)
							{
								WORD wMMPNo;
								mp_MeterSeq2MPNo(CfgUnion.Met.wNo,&wMMPNo);
								sys_DelMP(wMMPNo);
							}
							else if ( dtuDwnArry.pAfn04F10Arry[wInd].byProtType == 2 ) 
							{//交采				
								if ( !sys_AddMP( (WORD)dtuDwnArry.pAfn04F10Arry[wInd].wMPNo, MP_SAMPLE, &CfgUnion.Met ) )
								{
									DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
									break;
								}
							}
							else if ( !sys_AddMP( (WORD)dtuDwnArry.pAfn04F10Arry[wInd].wMPNo, MP_METER, &CfgUnion.Met ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
								break;
							}						
						}
						break;
					case FT_F11://终端脉冲配置参数
						dtuDwn.pAfn04F11 = (GB28_DATA_AFN04_F11*)Data(&shBaseDwn);
						byCnt = dtuDwn.pAfn04F11->byPulseCnt;
						dtuDwnArry.pAfn04F11Arry = (GB28_DATA_AFN04_F11_ARRAY*)&dtuDwn.pAfn04F11->_byArrayStartAddr;
						DealResult[FnpnCnt].edc = EDC_OK; 
						for ( byInd = 0; byInd<byCnt; ++byInd )
						{
							for ( wInd2 = byInd+1; wInd2<byCnt; ++wInd2 )
							{
								if ( dtuDwnArry.pAfn04F11Arry[wInd2].byMPNo == dtuDwnArry.pAfn04F11Arry[byInd].byMPNo
									&& dtuDwnArry.pAfn04F11Arry[wInd2].byProp == dtuDwnArry.pAfn04F11Arry[byInd].byProp )
								{//同一个测量点设同一个脉冲属性是错误
									DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
									byInd = byCnt; //外层终止
									break;
								}
							}
						}
						if ( EDC_DATA_ERROR == DealResult[FnpnCnt].edc ) 
						{
							break;
						}						
						for ( byInd=0; byInd<byCnt; ++byInd )
						{
							if ( !sys_PulsAdd(dtuDwnArry.pAfn04F11Arry[byInd].byPortNo,
										dtuDwnArry.pAfn04F11Arry[byInd].byProp,
										dtuDwnArry.pAfn04F11Arry[byInd].wMeterConst,
										dtuDwnArry.pAfn04F11Arry[byInd].byMPNo
										) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
								break;
							}
						}
						break;
					case FT_F12://终端状态量输入参数
						dtuDwn.pAfn04F12 = (GB28_DATA_AFN04_F12*)Data(&shBaseDwn);
						uValue.wArry[0] = dtuDwn.pAfn04F12->byStateConFlag;
						uValue.wArry[1] = 0xFF^dtuDwn.pAfn04F12->byStatePropFlag;
						uFlag.dwFlag=BIT0|BIT1;
						sys_SysParaWrite(BIT10,&uValue.wArry[1]);
						sys_GDWSysParaWrite(BIT7,&uValue.wArry[0]);
						DealResult[FnpnCnt].edc = EDC_OK;					
						break;
					case FT_F13://终端电压/电流模拟量配置参数
						dtuDwn.pAfn04F13 = (GB28_DATA_AFN04_F13*)Data(&shBaseDwn);
						byCnt = dtuDwn.pAfn04F13->bySimCnt;
						dtuDwnArry.pAfn04F13Arry = (GB28_DATA_AFN04_F13_ARRAY*)&dtuDwn.pAfn04F13->_byArrayStartAddr;
						DealResult[FnpnCnt].edc = EDC_OK; 
//						for ( byInd = 0; byInd<byCnt; ++byInd )
//						{
//							if ( dtuDwnArry.pAfn04F13Arry[byInd].bySimPortNo > uValue.wArry[0] ) 
//							{
//								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
//								break;
//							}
//						}
//						if ( EDC_DATA_ERROR == DealResult[FnpnCnt].edc ) 
//						{
//							break;
//						}
#if(0)//.ANALOG_SEL==YES)						
						for ( byInd = 0; byInd<byCnt; ++byInd )
						{
							if ( !sys_AnalogAdd( dtuDwnArry.pAfn04F13Arry[byInd].bySimPortNo,
												dtuDwnArry.pAfn04F13Arry[byInd].bySimProp,dtuDwnArry.pAfn04F13Arry[byInd].byMPNo 
												) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
								break;
							}
						}
#else
						DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
#endif
						break;
					case FT_F14://终端总加组配置参数
						dtuDwn.pAfn04F14 = (GB28_DATA_AFN04_F14*)Data(&shBaseDwn);
						byCnt = dtuDwn.pAfn04F14->byGroupCnt;
						dtuDwnArry.pAfn04F14Arry = (GB28_DATA_AFN04_F14_ARRAY*)&dtuDwn.pAfn04F14->_byArrayStartAddr;						
						DealResult[FnpnCnt].edc = EDC_OK; 
						for ( byInd = 0; byInd<byCnt; ++byInd )
						{
							if ( !GB28A04F14ToGrpCfg( dtuDwnArry.pAfn04F14Arry, &CfgUnion.Grp, TD12 ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
							if ( !grp_Add( &CfgUnion.Grp ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
							dtuDwnArry.pAfn04F14Arry = GetAfn04F14NextArray( dtuDwnArry.pAfn04F14Arry );
						}
						break;
					case FT_F15://有功总电能量差动越限事件参数设置
						dtuDwn.pAfn04F15 = (GB28_DATA_AFN04_F15*)Data(&shBaseDwn);
						byCnt = dtuDwn.pAfn04F15->byGroupCnt;
						if ( byCnt > MAX_DIFF_NUM ) 
						{
							break;
						}
						uValue.wArry[0] = 0; //赋值0便于底层处理
						DealResult[FnpnCnt].edc = EDC_OK; 						
						dtuDwnArry.pAfn04F15Arry = (GB28_DATA_AFN04_F15_ARRAY*)&dtuDwn.pAfn04F15->_byArrayStartAddr;

						for ( byInd = 0; byInd<byCnt; ++byInd )
						{
							if ( !sys_GDWDifCfgRead( dtuDwnArry.pAfn04F15Arry[byInd].byGrpNo, &CfgUnion.Diff ) )
							{
								memset( &CfgUnion.Diff, 0, sizeof(TDiffCfg) );
							}
							if ( !GB28A04F15ToDifCfg( &dtuDwnArry.pAfn04F15Arry[byInd], &CfgUnion.Diff, TD12 ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
							if ( !sys_GDWDifCfgWrite( &CfgUnion.Diff ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
						}
						break;
					case FT_F16:
						dtuDwn.pAfn04F16 = (GB28_DATA_AFN04_F16*)Data(&shBaseDwn);
						memcpy( uValue.szArry, dtuDwn.pAfn04F16->szUserName, USR_NAME_BYTE_CNT );
						//uValue.szArry[USR_NAME_BYTE_CNT] = '\0';
						memcpy( &uValue.szArry[32], dtuDwn.pAfn04F16->szPwd, USR_PWD_BYTE_CNT );
						//uValue.szArry[USR_PWD_BYTE_CNT+USR_NAME_BYTE_CNT] = '\0';
						if ( sys_APNParaWrite( BIT1|BIT2, uValue.szArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F17: //终端保安定值
						/*dtuDwn.pAfn04F17 = (GB28_DATA_AFN04_F17*)Data(&shBaseDwn);
						if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F17->dtBADValue, &uValue.lArry[0], TD12, M_1 ) )
						{
							break;
						}
						if ( !sys_FKParaWrite( BIT0, (DWORD*)uValue.lArry ) )
						{
							break;
						}*/
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F18://终端功控时段
						/*dtuDwn.pAfn04F18 = (GB28_DATA_AFN04_F18*)Data(&shBaseDwn);
						if ( !sys_PKTmParaRead( 1, &CfgUnion.PkTM ) )
						{
							memset( &CfgUnion.PkTM, 0, sizeof(TPkTM) );
						}
						if ( !GB28A04F18ToPkTM( dtuDwn.pAfn04F18, &CfgUnion.PkTM, TD12 ) )
						{
							break;
						}
						if ( !sys_PKTmParaWrite( 1, &CfgUnion.PkTM ) )
						{
							break;
						}*/
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F19://终端时段功控定值浮动系数
						/*dtuDwn.pAfn04F19 = (GB28_DATA_AFN04_F19*)Data(&shBaseDwn);
						if ( !GB28_DT04ToDW( &dtuDwn.pAfn04F19->dtModulus, &uValue.dwArry[0], TD12, M_100 ) )
						{
							break;
						}
						if ( sys_FKParaWrite( BIT1, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}*/
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F20://终端月电能量控定值浮动系数
					/*	dtuDwn.pAfn04F20 = (GB28_DATA_AFN04_F20*)Data(&shBaseDwn);
						if ( !GB28_DT04ToDW( &dtuDwn.pAfn04F20->dtModulus, &uValue.dwArry[0], TD12, M_100 ) )
						{
							break;
						}
						if ( sys_FKParaWrite( BIT2, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}*/
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F21://终端电能量费率时段和费率数
						dtuDwn.pAfn04F21 = (GB28_DATA_AFN04_F21*)Data(&shBaseDwn);
						if ( !sys_EKTmParaRead( &CfgUnion.EkTM ) )
						{
							memset( &CfgUnion.EkTM, 0, sizeof(TEkTM) );
						}
						if ( !GB28A04F21ToEkTM( dtuDwn.pAfn04F21, &CfgUnion.EkTM, TD12 ) )
						{
							break;
						}
						if ( !sys_EKTmParaWrite( &CfgUnion.EkTM ) )
						{
							break;
						} 
						DealResult[FnpnCnt].edc = EDC_OK;
						break;
					case FT_F22://终端电能量费率
						dtuDwn.pAfn04F22 = (GB28_DATA_AFN04_F22*)Data(&shBaseDwn);
						DealResult[FnpnCnt].edc = EDC_OK; 
						if ( !sys_EKTmParaRead( &CfgUnion.EkTM ) )
						{
							memset( &CfgUnion.EkTM, 0, sizeof(TEkTM) );
						}
						unDT.pDT03 = (GB28_DATA_TYPE_03*)&dtuDwn.pAfn04F22->_byStartAddr;
						CfgUnion.EkTM.byFvNum = dtuDwn.pAfn04F22->byFvNum;
						for ( byInd = 0; byInd < dtuDwn.pAfn04F22->byFvNum; ++byInd )
						{
							if( DU_ERR == GB28_DT03ToLong( unDT.pDT03,&CfgUnion.EkTM.Fv[byInd], DU_KWH_LI, TD12, M_1 ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
							++unDT.pDT03;
						}
						if ( DealResult[FnpnCnt].edc == EDC_DATA_ERROR )
						{
							break;
						}
						if ( !sys_EKTmParaWrite( &CfgUnion.EkTM ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						DealResult[FnpnCnt].edc = EDC_OK;
						break;
					case FT_F23://终端催费告警参数
						/*dtuDwn.pAfn04F23 = (GB28_DATA_AFN04_F23*)Data(&shBaseDwn);
						uValue.dwArry[0] = MDW(0, dtuDwn.pAfn04F23->byCFWarnFlag[2],
							dtuDwn.pAfn04F23->byCFWarnFlag[1],
							dtuDwn.pAfn04F23->byCFWarnFlag[0] );
						if ( sys_FKParaWrite( BIT3, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}*/
						DealResult[FnpnCnt].edc = EDC_OK;
						break;				
					case FT_F25://测量点基本参数
						dtuDwn.pAfn04F25 = (GB28_DATA_AFN04_F25*)Data(&shBaseDwn);
						uFlag.wFlag = BIT0|BIT1|BIT2|BIT3|BIT4|BIT5;
						uValue.dwArry[0] = WX86(dtuDwn.pAfn04F25->wDYBL);
						uValue.dwArry[1] = WX86(dtuDwn.pAfn04F25->wDLBL);
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F25->dtRatedV, &uValue.dwArry[2], TD12, M_10 ) )//0.01V
						{
							break;
						}						
						switch( dtuDwn.pAfn04F25->byLineMode&0x03 )
						{
						case 1:	uValue.dwArry[5] = (dtuDwn.pAfn04F25->byLineMode&0x0C)+1;	break;
						case 2:	uValue.dwArry[5] = (dtuDwn.pAfn04F25->byLineMode&0x0C)+2;	break;
						case 3://单相,D2-D3 0~3代表接线方式：不确定、A、B、C
							uValue.dwArry[5] = (dtuDwn.pAfn04F25->byLineMode&0x0C)+3;	    break;
						default:	uValue.dwArry[5] = 0;									break;
						}
						//额定电流、额定负荷
						if ( !GB28_DT22ToDW( &dtuDwn.pAfn04F25->dtRatedA, &uValue.dwArry[3], TD12, M_100 ) )//0.001A
						{
							break;
						}
						if ( !GB28_DT23ToDW( &dtuDwn.pAfn04F25->dtRatedCharge, &uValue.dwArry[4], TD12, M_1 ) )//0.1w
						{
							break;
						}
						if ( mp_GDWBaseCfgWrite( p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F26://测量点限值参数
						dtuDwn.pAfn04F26 = (GB28_DATA_AFN04_F26*)Data(&shBaseDwn);
						uFlag.dwFlag = 0x7FFFFF; 
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F26->dtVHGUpLmt, (DWORD*)&uValue.lArry[0], TD12, M_10 ) )//0.01V
						{
							break;
						}
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F26->dtVHGLowLmt, (DWORD*)&uValue.lArry[1], TD12, M_10 ) )//0.01V
						{
							break;
						}
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F26->dtVDXLmt, (DWORD*)&uValue.lArry[2], TD12, M_10 ) ) //0.01V
						{
							break;
						}
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F26->dtVHGUp2Lmt, (DWORD*)&uValue.lArry[3], TD12, M_10 ) ) //0.01V
						{
							break;
						}
						uValue.lArry[4] = dtuDwn.pAfn04F26->byVHGUp2TmLmt;//不考虑%符号为负的情况
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtVHGUp2ResPer, &uValue.lArry[5], TD12, M_10 ) )//0.01%
						{
							break;
						}						
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F26->dtVHGLow2Lmt, (DWORD*)&uValue.lArry[6], TD12, M_10 ) )//0.01V
						{
							break;
						}
						uValue.lArry[7] = dtuDwn.pAfn04F26->byVHGLow2TmLmt;//不考虑%符号为负的情况
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtVHGLow2ResPer, &uValue.lArry[8], TD12, M_10 ) )//0.01%
						{
							break;
						}						
						if ( !GB28_DT25ToLong( &dtuDwn.pAfn04F26->dtAUp2Lmt, &uValue.lArry[9], TD12, M_1 ) )//0.001A
						{
							break;
						}
						uValue.lArry[10] = dtuDwn.pAfn04F26->byAUp2TmLmt;//不考虑%符号为负的情况
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtAUp2ResPer, &uValue.lArry[11], TD12, M_10 ) )//0.01%
						{
							break;
						}						
						if ( !GB28_DT25ToLong( &dtuDwn.pAfn04F26->dtAUpLmt, &uValue.lArry[12], TD12, M_1 ) ) //0.001A
						{
							break;
						}
						uValue.lArry[13] = dtuDwn.pAfn04F26->byAUpTmLmt;//不考虑%符号为负的情况
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtAUpResPer, &uValue.lArry[14], TD12, M_10 ) )//0.01%
						{
							break;
						}						
						if ( !GB28_DT25ToLong( &dtuDwn.pAfn04F26->dtA0UpLmt, &uValue.lArry[15], TD12, M_1 ) )//0.001A
						{
							break;
						}
						uValue.lArry[16] = dtuDwn.pAfn04F26->byA0UpTmLmt;//不考虑%符号为负的情况
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtA0UpResPer, &uValue.lArry[17], TD12, M_10 ) )//0.01%
						{
							break;
						}
						if ( !GB28_DT23ToDW( &dtuDwn.pAfn04F26->dtSZWUp2Lmt, (DWORD*)&uValue.lArry[18], TD12, M_1 ) )//0.1w
						{
							break;
						}
						uValue.lArry[19] = dtuDwn.pAfn04F26->bySZWUp2TmLmt;//不考虑%符号为负的情况						
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtSZWUp2ResPer, &uValue.lArry[20], TD12, M_10 ) )//0.01%
						{
							break;
						}						
						if ( !GB28_DT23ToDW( &dtuDwn.pAfn04F26->dtSZWUpLmt, (DWORD*)&uValue.lArry[21], TD12, M_1 ) )//0.1w
						{
							break;
						}
						uValue.lArry[22] = dtuDwn.pAfn04F26->bySZWUpTmLmt;//不考虑%符号为负的情况
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtSZWUpResPer, &uValue.lArry[23], TD12, M_10 ) )//0.01%
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtVImbalanceLmt, &uValue.lArry[24], TD12, M_10 ) )//0.01%
						{
							break;
						}
						uValue.lArry[25] = dtuDwn.pAfn04F26->byVImbalanceTmLmt;//不考虑%符号为负的情况						
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtVImbalanceResPer, &uValue.lArry[26], TD12, M_10 ) )//0.01%
						{
							break;
						}						
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtAImbalanceLmt, &uValue.lArry[27], TD12, M_10 ) )//0.01%
						{
							break;
						}
						uValue.lArry[28] = dtuDwn.pAfn04F26->byAImbalanceTmLmt;//不考虑%符号为负的情况
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F26->dtAImbalanceResPer, &uValue.lArry[29], TD12, M_10 ) )//0.01%
						{
							break;
						}						
						uValue.lArry[30] = dtuDwn.pAfn04F26->bySYTimeLmt;
						if ( mp_GDWCfgThreshHold( p->pnArray[pnI], uFlag.dwFlag, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK;
						}						 
						break;
					case FT_F27:
						dtuDwn.pAfn04F27 = (GB28_DATA_AFN04_F27*)Data(&shBaseDwn);
						//测量点铜损、铁损参数
						for( byInd=0; byInd<12;++byInd)
						{
							GB28_DT26ToDW( &dtuDwn.pAfn04F27->dtTT[byInd], &uValue.dwArry[byInd], TD12, M_1 );
						}
						if (mp_GDWExCfgWrite(p->pnArray[pnI], 0xFFF, uValue.dwArry) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F28://测量点功率因数分段限值
						dtuDwn.pAfn04F28 = (GB28_DATA_AFN04_F28*)Data(&shBaseDwn);
						uFlag.dwFlag = BIT12|BIT13;
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F28->dtFactorLmt1, (long*)&uValue.dwArry[0], TD12, M_10 ) )//0.01%
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F28->dtFactorLmt2, (long*)&uValue.dwArry[1], TD12, M_10 ) )//0.01%
						{
							break;
						}
						if ( mp_GDWExCfgWrite( p->pnArray[pnI], uFlag.dwFlag, uValue.dwArry ) ) 
						{							
							DealResult[FnpnCnt].edc = EDC_OK;
						}
						break;

					case FT_F29:
						dtuDwn.pAfn04F29 = (GB28_DATA_AFN04_F29*)Data(&shBaseDwn);
						memcpy(uValue.szArry, dtuDwn.pAfn04F29->szLoclMeterNo, sizeof(dtuDwn.pAfn04F29->szLoclMeterNo) );
						uValue.szArry[sizeof(dtuDwn.pAfn04F29->szLoclMeterNo)] = '\0';
						if ( mp_BaseCfgWrite( p->pnArray[pnI], BIT13, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK;
						}
						break;
					case FT_F30:
						dtuDwn.pAfn04F30 = (GB28_DATA_AFN04_F30*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F30->runOrStop;
						if ( mp_BaseCfgWrite( p->pnArray[pnI], BIT14, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK;
						}
						break;
					case FT_F31:
						dtuDwn.pAfn04F31 = (GB28_DATA_AFN04_F31*)Data(&shBaseDwn);
						dtuDwnArry.pAfn04F31Arry = (GB28_DATA_AFN04_F31_ARRAY*)&dtuDwn.pAfn04F31->_byArrayStartAddr;
						if(dtuDwn.pAfn04F31->byNum > 3)
							dtuDwn.pAfn04F31->byNum = 3;
						for( byInd=0; byInd<dtuDwn.pAfn04F31->byNum; ++byInd )
						{
						/*	if( !GB28_DT12ToDWW( &dtuDwnArry.pAfn04F31Arry->zbPortNo, &uValue.dwArry[byInd], &uValue.wArry[byInd+1], TD12 ) ) {
								DealResult[FnpnCnt].edc	=EDC_DATA_ERROR;
								break;
							}
							memcpy( &pF10Arry->dtCJAddr, pCfg->byCHLAddr, sizeof(pF10Arry->dtCJAddr) );
							*/
							if( ! mp_ZBNodeAddrF31(p->pnArray[pnI],dtuDwnArry.pAfn04F31Arry,(BYTE)byInd,TD12)  ) {
								DealResult[FnpnCnt].edc	=EDC_DATA_ERROR;
								break;
							}
							dtuDwnArry.pAfn04F31Arry = GetAfn04F31NextArray( dtuDwnArry.pAfn04F31Arry );
					    }
						DealResult[FnpnCnt].edc = EDC_OK;
						break;					

	//				case FT_F31:
	//					DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
	//					break;
	//				case FT_F32:
	//					DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
	//					break;
					case FT_F33:
						dtuDwn.pAfn04F33 = (GB28_DATA_AFN04_F33*)Data(&shBaseDwn);
						//终端抄表运行参数设置
						dtuDwnArry.pAfn04F33Arry = (GB28_DATA_AFN04_F33_ARRAY*)&dtuDwn.pAfn04F33->_byArrayStartAddr;
						if(dtuDwn.pAfn04F33->byNum > MAX_DWONPORT_NUM) 
							break;
						for( byCnt=0; byCnt<dtuDwn.pAfn04F33->byNum; ++byCnt )
						{
							GB28A04F33ToCBCfg( dtuDwnArry.pAfn04F33Arry, TD12 );
							DealResult[FnpnCnt].edc = EDC_OK;
							dtuDwnArry.pAfn04F33Arry = GetAfn04F33NextArray( dtuDwnArry.pAfn04F33Arry );
						}
						break;
					case FT_F34:
						dtuDwn.pAfn04F34 = (GB28_DATA_AFN04_F34*)Data(&shBaseDwn);
						dtuDwnArry.pAfn04F34Arry = (GB28_DATA_AFN04_F34_ARRAY*)&dtuDwn.pAfn04F34->_byArrayStartAddr;
						for( byInd=0; byInd<dtuDwn.pAfn04F34->byNum;++byInd )
						{
							if ( !sys_CfgDwnPort(dtuDwnArry.pAfn04F34Arry->byPortNo,dtuDwnArry.pAfn04F34Arry->byPortContrl,dtuDwnArry.pAfn04F34Arry->dwPortRate,0)  )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
							dtuDwnArry.pAfn04F34Arry = GetAfn04F34NextArray( dtuDwnArry.pAfn04F34Arry );
						}
						DealResult[FnpnCnt].edc = EDC_OK;
						break;
					case FT_F35:
						dtuDwn.pAfn04F35 = (GB28_DATA_AFN04_F35*)Data(&shBaseDwn);
						dtuDwnArry.pAfn04F35Arry = (GB28_DATA_AFN04_F35_ARRAY*)&dtuDwn.pAfn04F35->_byArrayStartAddr;
						for( byInd=0; byInd<dtuDwn.pAfn04F35->byVipNum; ++byInd )
						{
							uValue.wArry[byInd]= dtuDwnArry.pAfn04F35Arry->wVipMpNo;
							dtuDwnArry.pAfn04F35Arry = GetAfn04F35NextArray( dtuDwnArry.pAfn04F35Arry );
						}
						if ( sys_VIPUsrWrite(dtuDwn.pAfn04F35->byVipNum, uValue.wArry)  )
						{
							DealResult[FnpnCnt].edc = EDC_OK;
							ResetCollect();
						}
						break;
					case FT_F36:
						dtuDwn.pAfn04F36 = (GB28_DATA_AFN04_F36*)Data(&shBaseDwn);						
						uValue.dwArry[0] = dtuDwn.pAfn04F36->dwFlowLmt;
						if ( sys_SysParaWriteEx( BIT0, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F37://终端级联通信参数
						dtuDwn.pAfn04F37 = (GB28_DATA_AFN04_F37*)Data(&shBaseDwn);
						if ( (dtuDwn.pAfn04F37->byJLNum&0x0F)>JL_MAX_NUM) 
						{
							break;
						}
						DealResult[FnpnCnt].edc = EDC_OK; 						
						if((dtuDwn.pAfn04F37->byJLNum & BIT7) && dtuDwn.pAfn04F37->byPortNo)
							uValue.dwArry[0]	= 0x5A;//从终端
						else
							uValue.dwArry[0]	= 0xA5;
						uValue.dwArry[1]		= dtuDwn.pAfn04F37->byJLNum&0x0F;
						if ( !sys_GDWJLCfgWrite( (DWORD)(BIT6 | BIT7), uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
						uValue.dwArry[0] = dtuDwn.pAfn04F37->byPortNo;
						uValue.dwArry[1] = dtuDwn.pAfn04F37->byCtrlFlag;
						uValue.dwArry[2] = dtuDwn.pAfn04F37->byReportTmLmt;
						uValue.dwArry[3] = dtuDwn.pAfn04F37->byByteTmLmt;
						uValue.dwArry[4] = dtuDwn.pAfn04F37->byReCnt;
						uValue.dwArry[5] = dtuDwn.pAfn04F37->byCyc;						

						if ( !sys_GDWJLCfgWrite( 0x3F, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
						dtuDwnArry.pAfn04F37Arry = (GB28_DATA_AFN04_F37_ARRAY*)&dtuDwn.pAfn04F37->_byArryStartAddr;
						for ( byInd=0; byInd<(DWORD)(dtuDwn.pAfn04F37->byJLNum&0x0F); ++byInd )
						{
							uValue.dwArry[0] = dtuDwnArry.pAfn04F37Arry->wSAddr;
							if( !sys_GDWJLCfgWrite( 1<<(byInd+12), uValue.dwArry ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
								break;
							}
							uValue.dwArry[0] = dtuDwnArry.pAfn04F37Arry->wAreaCode;
							if ( !sys_GDWJLCfgWrite( 1<<(byInd+8), uValue.dwArry ) )
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
								break;
							}
							++dtuDwnArry.pAfn04F37Arry;
						}
						break;
					case FT_F38:
					case FT_F39:
						dtuDwn.pAfn04F38 = (GB28_DATA_AFN04_F38*)Data(&shBaseDwn);
						DealResult[FnpnCnt].edc = EDC_OK; 
						if ( !GB28A04F3839Trans( dtuDwn.pAfn04F38, NULLP, (BYTE)FnArray[FnI], TD12 ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
						}
						break;
	//				case FT_F40:
	//					DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
	//					break;
#if(MFK_EK || MFK_PK)
					case FT_F41://时段功控定值
						dtuDwn.pAfn04F41 = (GB28_DATA_AFN04_F41*)Data(&shBaseDwn);
						DealResult[FnpnCnt].edc = EDC_OK; 
						if ( !GB28A04F41Trans( dtuDwn.pAfn04F41, p->pnArray[pnI], &uFlag.dwFlag, uValue.lArry, TD12 ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						if ( !grp_PKTmParaWrite( p->pnArray[pnI], uFlag.dwFlag, (DWORD*)uValue.lArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
						}
						break;
					case FT_F42://厂休功控参数
						dtuDwn.pAfn04F42 = (GB28_DATA_AFN04_F42*)Data(&shBaseDwn);
						uFlag.wFlag = 0x0F;//BIT0~BIT3
						if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F42->dtValue, (long*)&uValue.dwArry[0], TD12, M_1 ) ) //1W
						{
							break;
						}
						if ( !GB28_DT19ToDW( &dtuDwn.pAfn04F42->dtStartTime, &uValue.dwArry[1], TD12 ) )
						{
							break;
						}
						uValue.dwArry[2] = dtuDwn.pAfn04F42->byConTime*30; //分
						uValue.dwArry[3] = dtuDwn.pAfn04F42->byWeekDayFlag;
						if ( grp_PKFRParaWrite( p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F43://功率控制的功率计算滑差时间
						dtuDwn.pAfn04F43 = (GB28_DATA_AFN04_F43*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F43->byHCTime;
						if ( uValue.dwArry[0] > 60 ) 
						{//错误
							break;
						}
						if ( grp_ParaWrite( p->pnArray[pnI], BIT0, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F44://营业报停控参数
						dtuDwn.pAfn04F44 = (GB28_DATA_AFN04_F44*)Data(&shBaseDwn);
						uFlag.wFlag = BIT0|BIT1|BIT2;
						if ( !GB28_DT20ToDW( &dtuDwn.pAfn04F44->dtBTStartTime, &uValue.dwArry[0], TD12 ) )
						{
							break;
						}
						if ( !GB28_DT20ToDW( &dtuDwn.pAfn04F44->dtBTEndTime, &uValue.dwArry[1], TD12 ) )
						{
							break;
						}
						if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F44->dtBTValue, (long*)&uValue.dwArry[2], TD12, M_1 ) )//1w
						{
							break;
						}
						if ( grp_PKBTParaWrite( p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F45://功控轮次设定
						dtuDwn.pAfn04F45 = (GB28_DATA_AFN04_F45*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F45->byLCFlag;
						if ( grp_ParaWrite( p->pnArray[pnI], BIT5, uValue.dwArry) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F46://月电量控定值
						dtuDwn.pAfn04F46 = (GB28_DATA_AFN04_F46*)Data(&shBaseDwn);
						DealResult[FnpnCnt].edc = EDC_OK; 
						if ( DU_KWH_LI != GB28_DT03ToLong( &dtuDwn.pAfn04F46->dtValue,
														&uValue.lArry[0], DU_KWH_LI, TD12, M_1 ) )//0.001kwh//1kWh
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
						if ( !grp_ParaWrite( p->pnArray[pnI], BIT7, (DWORD*)uValue.lArry) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
						}
						break;
					case FT_F47://购电量（费）控参数
						dtuDwn.pAfn04F47 = (GB28_DATA_AFN04_F47*)Data(&shBaseDwn);
						uFlag.wFlag = 0x1F; //BIT0~BIT4
						DealResult[FnpnCnt].edc = EDC_OK; 
						uValue.lArry[0] = DWX86(dtuDwn.pAfn04F47->dwNoteNo);
						uValue.lArry[1] = dtuDwn.pAfn04F47->byFreshFlag;
						if ( DU_KWH_LI != GB28_DT03ToLong( &dtuDwn.pAfn04F47->dtBuyValue,
														&uValue.lArry[2], DU_KWH_LI, TD12, M_1 ) )//0.001kwh//1kWh
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						if ( DU_KWH_LI != GB28_DT03ToLong( &dtuDwn.pAfn04F47->dtWarnLmt,
														&uValue.lArry[3], DU_KWH_LI, TD12, M_1 ) )//0.001kwh//1kWh
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						if ( DU_KWH_LI != GB28_DT03ToLong( &dtuDwn.pAfn04F47->dtCutLmt,
														&uValue.lArry[4], DU_KWH_LI, TD12, M_1 ) )//0.001kwh//1kWh
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}

						if ( !grp_BEKParaWrite( p->pnArray[pnI], uFlag.wFlag, (DWORD*)uValue.lArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
						break;
					case FT_F48://电控轮次设定
					/*	dtuDwn.pAfn04F48 = (GB28_DATA_AFN04_F48*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F48->byDKLCFlag;
						if ( grp_ParaWrite( p->pnArray[pnI], BIT6, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}*/
						break;
					case FT_F49://功控告警时间
						/*dtuDwn.pAfn04F49 = (GB28_DATA_AFN04_F49*)Data(&shBaseDwn);
						uFlag.dwFlag = 1 << (p->pnArray[pnI]+5); //轮次和位标志之间转换,见sys_FKParaRead()说明
						uValue.dwArry[0] = dtuDwn.pAfn04F49->byGKWarnTime;
						if( sys_FKParaWrite( uFlag.dwFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}*/
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
#endif//#if(MFK_EK || MFK_PK)
					case FT_F57://终端声音告警允许∕禁止设置
						dtuDwn.pAfn04F57 = (GB28_DATA_AFN04_F57*)Data(&shBaseDwn);
						uValue.dwArry[0] = MDW( 0, dtuDwn.pAfn04F57->byVoiceWarn[2],
												dtuDwn.pAfn04F57->byVoiceWarn[1],
												dtuDwn.pAfn04F57->byVoiceWarn[0] );
						if( sys_CfgWriteEx( BIT24, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F58://终端自动保电参数
						/*dtuDwn.pAfn04F58 = (GB28_DATA_AFN04_F58*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F58->byNoComTime;
						if( sys_FKParaWrite( BIT5, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}*/
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
					case FT_F59:
						dtuDwn.pAfn04F59 = (GB28_DATA_AFN04_F59*)Data(&shBaseDwn);
						uFlag.wFlag = BIT9|BIT10|BIT11|BIT12;
						if ( !GB28_DT22ToW( &dtuDwn.pAfn04F59->dtCCLmt, &uValue.wArry[0], TD12, M_100 ) )//0.001
						{
							break;
						}
						if ( !GB28_DT22ToW( &dtuDwn.pAfn04F59->dtFZLmt, &uValue.wArry[1], TD12, M_100 ) )//0.001
						{
							break;
						}
						uValue.wArry[2] = dtuDwn.pAfn04F59->byTZLmt*15;
						uValue.wArry[3] = dtuDwn.pAfn04F59->wXSLmt;
						if ( sys_AlmCfgWrite( uFlag.wFlag, uValue.wArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F60://谐波限值
						dtuDwn.pAfn04F60 = (GB28_DATA_AFN04_F60*)Data(&shBaseDwn);
						uFlag.dwFlag = 0x3FFFFF; //BITO~BIT21
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F60->dtDYUpLmtTotl, &uValue.lArry[0], TD12, M_10 ) )//0.01%
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F60->dtDYUpLmtOdd, &uValue.lArry[1], TD12, M_10 ) ) //0.01%
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F60->dtDYUpLmtEven, &uValue.lArry[2], TD12, M_10 ) ) //0.01%
						{
							break;
						}
						if ( !GB28_DT06ToLong( &dtuDwn.pAfn04F60->dtDLUpLmtTotl, &uValue.lArry[3], TD12, M_10 ) )//0.001A
						{
							break;
						}
						DealResult[FnpnCnt].edc = EDC_OK; 
						for ( byInd=0; byInd<9; ++byInd )
						{
							if ( !GB28_DT06ToLong( &dtuDwn.pAfn04F60->dtDLUpLmtEven[byInd], &uValue.lArry[byInd*2+4], TD12, M_10 ) )//0.001A
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
							if ( !GB28_DT06ToLong( &dtuDwn.pAfn04F60->dtDLUpLmtOdd[byInd], &uValue.lArry[byInd*2+5], TD12, M_10 ) )//0.001A
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
						}
						if ( DealResult[FnpnCnt].edc == EDC_DATA_ERROR ) 
						{
							break;
						}
						if ( !sys_HarmonyMaxWrite( uFlag.dwFlag, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}

						for( byInd=0; byInd<9; ++byInd )
						{
							GB28_DT05ToLong( &dtuDwn.pAfn04F60->dtDYUpLmtEvenArry[byInd], (long*)&uValue.dwArry[byInd*2], TD12, M_10 );//0.01%
							GB28_DT05ToLong( &dtuDwn.pAfn04F60->dtDYUpLmtOddArry[byInd], (long*)&uValue.dwArry[byInd*2+1],TD12, M_10 );//0.01%
						}
						uFlag.dwFlag = 0x3FFFF;
						if ( !sys_HarmonyMaxWriteEx( uFlag.dwFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
						}

						break;
					case FT_F61://直流模拟量接入参数
						dtuDwn.pAfn04F61 = (GB28_DATA_AFN04_F61*)Data(&shBaseDwn);
						uValue.wArry[0] = dtuDwn.pAfn04F61->bySimFlag;
						if ( sys_SysParaWrite( BIT11, uValue.wArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;

					case FT_F65://定时发送1 类数据任务设置
						dtuDwn.pAfn04F65 = (GB28_DATA_AFN04_F65*)Data(&shBaseDwn);
						DealResult[FnpnCnt].edc = EDC_OK; 
						if ( !GB28A04F65ToFKTaskCfg( dtuDwn.pAfn04F65, &CfgUnion.FkTk, TD12 ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						if ( !task_Add( (BYTE)p->pnArray[pnI], FKTK_CLASS1, &CfgUnion.FkTk ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
						p->dwTaskSendTime[0][p->pnArray[pnI]] = 0;
						break;
					case FT_F66://定时发送2 类数据任务设置
						dtuDwn.pAfn04F66 = (GB28_DATA_AFN04_F66*)Data(&shBaseDwn);
						DealResult[FnpnCnt].edc = EDC_OK; 
						if ( !GB28A04F65ToFKTaskCfg( dtuDwn.pAfn04F66, &CfgUnion.FkTk, TD12 ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
							break;
						}
						if ( !task_Add( (BYTE)p->pnArray[pnI], FKTK_CLASS2, &CfgUnion.FkTk ) )
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
						p->dwTaskSendTime[1][p->pnArray[pnI]] = 0;
						break;
					case FT_F67://定时发送1 类数据任务启动/停止设置
						dtuDwn.pAfn04F67 = (GB28_DATA_AFN04_F67*)Data(&shBaseDwn);
						switch( dtuDwn.pAfn04F67->byTaskFlag )
						{
						case 0x55:
							if ( task_Start( (BYTE)p->pnArray[pnI], FKTK_CLASS1 ) )
							{
								DealResult[FnpnCnt].edc = EDC_OK; 
							}
							break;
						case 0xAA:
							if ( !task_IsValid(FKTK_CLASS1, (BYTE)p->pnArray[pnI])
								|| task_Stop( (BYTE)p->pnArray[pnI], FKTK_CLASS1 ) )
							{
								DealResult[FnpnCnt].edc = EDC_OK; 
							}
							break;
						}
						break;
					case FT_F68://定时发送2 类数据任务启动/停止设置
						dtuDwn.pAfn04F68 = (GB28_DATA_AFN04_F68*)Data(&shBaseDwn);
						switch( dtuDwn.pAfn04F68->byTaskFlag )
						{
						case 0x55:
							if ( task_Start( (BYTE)p->pnArray[pnI], FKTK_CLASS2 ) )
							{
								DealResult[FnpnCnt].edc = EDC_OK; 
							}
							break;
						case 0xAA:
							if ( !task_IsValid(FKTK_CLASS2, (BYTE)p->pnArray[pnI])
								|| task_Stop( (BYTE)p->pnArray[pnI], FKTK_CLASS2 ) )
							{
								DealResult[FnpnCnt].edc = EDC_OK; 
							}
							break;
						}
						break;
#if(MAX_CAP_NUM)
					case FT_F73://电容器参数
						dtuDwn.pAfn04F73 = (GB28_DATA_AFN04_F73*)Data(&shBaseDwn);
						uFlag.dwFlag = 0x7FFFFFF;//BIT0-BIT26
						DealResult[FnpnCnt].edc = EDC_OK; 
						for ( byInd=0; byInd<9; ++byInd )
						{
							uValue.dwArry[byInd*3] = (dtuDwn.pAfn04F73->arrayParam[byInd].byParamFlag)>>6;
							uValue.dwArry[byInd*3+1] = (BYTE)(dtuDwn.pAfn04F73->arrayParam[byInd].byParamFlag&0x07);
							if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F73->arrayParam[byInd].dtCap, 
												(long*)&uValue.dwArry[byInd*3+2], TD12, M_1 ) )//1w
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
						}
						if ( DealResult[FnpnCnt].edc == EDC_DATA_ERROR ) 
						{
							break;
						}
						if ( !mp_CfgCapWrite( p->pnArray[pnI], 0, uFlag.dwFlag, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
#						if(AFN04_F73_ARRY_SIZE>9)
						uFlag.dwFlag = 0x1FFFFF;//BIT0-BIT20
						DealResult[FnpnCnt].edc = EDC_OK; 
						for ( byInd=9; byInd<AFN04_F73_ARRY_SIZE; ++byInd )
						{
							uValue.dwArry[(byInd-9)*3] = (dtuDwn.pAfn04F73->arrayParam[byInd].byParamFlag)>>6;
							uValue.dwArry[(byInd-9)*3+1] = (BYTE)(dtuDwn.pAfn04F73->arrayParam[byInd].byParamFlag&0x07);
							if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F73->arrayParam[byInd].dtCap, 
												(long*)&uValue.dwArry[(byInd-9)*3+2], TD12, M_1 ) )//1w
							{
								DealResult[FnpnCnt].edc = EDC_DATA_ERROR;
								break;
							}
						}
						if ( DealResult[FnpnCnt].edc == EDC_DATA_ERROR ) 
						{
							break;
						}
						if ( !mp_CfgCapWrite( p->pnArray[pnI], 1, uFlag.dwFlag, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_DATA_ERROR; 
							break;
						}
#						endif
						break;
					case FT_F74://电容器投切运行参数
						dtuDwn.pAfn04F74 = (GB28_DATA_AFN04_F74*)Data(&shBaseDwn);
						uFlag.dwFlag = BIT1|BIT2|BIT3|BIT4|BIT5;
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F74->dtFactor, (long*)&uValue.dwArry[0], TD12, M_10 ) ) //0.01%
						{
							break;
						}
						if ( !GB28_DT23ToDW( &dtuDwn.pAfn04F74->dtEnterLmt, &uValue.dwArry[1], TD12, M_1 ) )
						{
							break;
						}
						if ( !GB28_DT23ToDW( &dtuDwn.pAfn04F74->dtCutLmt, &uValue.dwArry[2], TD12, M_1 ) )
						{
							break;
						}
						uValue.dwArry[3] = dtuDwn.pAfn04F74->byDelayTime;
						uValue.dwArry[4] = dtuDwn.pAfn04F74->byActIntvl;
						if ( mp_CfgCapParaWrite( p->pnArray[pnI], uFlag.dwFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F75://电容器保护参数
						dtuDwn.pAfn04F75 = (GB28_DATA_AFN04_F75*)Data(&shBaseDwn);
						uFlag.dwFlag = 0x3FC0; //BIT6~BIT13;
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F75->dtOverV, &uValue.dwArry[0], TD12, M_10 ) ) //0.01v
						{
							break;
						}
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F75->dtOverVDif, &uValue.dwArry[1], TD12, M_10 ) )//0.01v
						{
							break;
						}
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F75->dtOweV, &uValue.dwArry[2], TD12, M_10 ) )//0.01v
						{
							break;
						}
						if ( !GB28_DT07ToDW( &dtuDwn.pAfn04F75->dtOweVDif, &uValue.dwArry[3], TD12, M_10 ) )//0.01v
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F75->dtAUpLmt, (long*)&uValue.dwArry[4], TD12, M_10 ) ) //0.01%
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F75->dtALmtDif, (long*)&uValue.dwArry[5], TD12, M_10 ) ) //0.01%
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F75->dtVUpLmt, (long*)&uValue.dwArry[6], TD12, M_10 ) ) //0.01%
						{
							break;
						}
						if ( !GB28_DT05ToLong( &dtuDwn.pAfn04F75->dtVLmtDif, (long*)&uValue.dwArry[7], TD12, M_10 ) ) //0.01%
						{
							break;
						}
						if ( mp_CfgCapParaWrite( p->pnArray[pnI], uFlag.dwFlag, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F76://电容器投切控制方式
						dtuDwn.pAfn04F76 = (GB28_DATA_AFN04_F76*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F76->byCtrlMode;
						if ( mp_CfgCapParaWrite( p->pnArray[pnI], BIT0, uValue.dwArry ) )
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
#endif//#if(MAX_CAP_NUM)
					case FT_F81://直流模拟量输入变比
						dtuDwn.pAfn04F81 = (GB28_DATA_AFN04_F81*)Data(&shBaseDwn);
						uFlag.wFlag = BIT4|BIT5;
						if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F81->wZLStart, (long*)&uValue.dwArry[0], TD12, M_1 ) )
						{
							break;
						}
						if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F81->wZLEnd, (long*)&uValue.dwArry[1], TD12, M_1 ) )
						{
							break;
						}
						if ( sys_AnalogWrite( (BYTE)p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F82://直流模拟量限值
						dtuDwn.pAfn04F82 = (GB28_DATA_AFN04_F82*)Data(&shBaseDwn);
						uFlag.wFlag = BIT1|BIT2;
						if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F82->dtSimUpLmt, (long*)&uValue.dwArry[0], TD12, M_1 ) )
						{
							break;
						}
						if ( !GB28_DT02ToLong( &dtuDwn.pAfn04F82->dtSimLowLmt, (long*)&uValue.dwArry[1], TD12, M_1 ) )
						{
							break;
						}
						if ( sys_AnalogWrite( (BYTE)p->pnArray[pnI], uFlag.wFlag, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F83://直流模拟量冻结参数
						dtuDwn.pAfn04F83 = (GB28_DATA_AFN04_F83*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F83->bySimDensity;
						if ( sys_AnalogWrite( (BYTE)p->pnArray[pnI], BIT3, uValue.dwArry ) ) 
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
#if(MUSER == MAR_SHAN_DONG)
					case FT_F88:
						dtuDwn.pAfn04F88 = (GB28_DATA_AFN04_F88*)Data(&shBaseDwn);
						memcpy(uValue.byArry,dtuDwn.pAfn04F88->byMeterAssNo,sizeof(dtuDwn.pAfn04F88->byMeterAssNo));
						uValue.byArry[sizeof(dtuDwn.pAfn04F88->byMeterAssNo)] = '\0';
						if( mp_MeterStrCfgWrite(p->pnArray[pnI],2,uValue.dwArry) )
						{
							DealResult[FnpnCnt].edc = EDC_OK;
						}
						break;

#endif
					//	F84~F88 备用
					case FT_F89://终端逻辑地址
						dtuDwn.pAfn04F89 = (GB28_DATA_AFN04_F89*)Data(&shBaseDwn);
						uValue.wArry[0] = dtuDwn.pAfn04F89->wAreaCode;
						uValue.wArry[1] = dtuDwn.pAfn04F89->wFKAddr;
						if(uValue.wArry[1] != (WORD)gSysCfg.dwFKAddr)
							ResetCollect(); //主节点地址变化重新抄表
						if(sys_SysParaWrite(BIT5|BIT6,uValue.wArry))
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}
						break;
					case FT_F90://设置无线信道参数
						dtuDwn.pAfn04F90 = (GB28_DATA_AFN04_F90*)Data(&shBaseDwn);
						if(SetWILPara(dtuDwn.pAfn04F90->byChanel,dtuDwn.pAfn04F90->byW))
						{
						    DealResult[FnpnCnt].edc = EDC_OK;
						}
						break;
					case FT_F91://终端地理位置信息
						dtuDwn.pAfn04F91 = (GB28_DATA_AFN04_F91*)Data(&shBaseDwn);
						sys_CfgWriteF91((BYTE *)&dtuDwn.pAfn04F91->dtLong,(BYTE*)&dtuDwn.pAfn04F91->dtLat);						
					    DealResult[FnpnCnt].edc = EDC_OK;						
						break;
#if(FUNC_POWERDWNCHK)//停电事件//zdzh
					case FT_F97:
						dtuDwn.pAfn04F97 = (GB28_DATA_AFN04_F97*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F97->byFlagCJ;
						uValue.dwArry[1] = dtuDwn.pAfn04F97->byCJGap;
						uValue.dwArry[2] = dtuDwn.pAfn04F97->byCJTmLmt;
						uValue.dwArry[3] = dtuDwn.pAfn04F97->wNum;
						if(uValue.dwArry[3] > 6)
							uValue.dwArry[3]	= 6;
						sys_CfgWriteEEx(BIT7|BIT8|BIT9|BIT10,uValue.dwArry);
						dtuDwnArry.pAfn04F97Arry = (GB28_DATA_AFN04_F97_ARRAY*)&dtuDwn.pAfn04F97->byArrayAddres;
						if((dtuDwn.pAfn04F97->byFlagCJ & BIT0)==BIT0 )
						{ //wbw 2014.10.20 要求比对台区考核表
							TSysCfg *p=&gSysCfg;
							WORD wNo;//.= Get485MPNo();
							if(wNo==0xFFFF)
								wNo = 0;
							uValue.dwArry[0] = wNo;
							p->TdCJCfg.wMPNo[0] = wNo; //2014.10.27 wbw 指定数量为0 及时更新内存
							FreshPara(FLAG_SYS);
						}
						if( dtuDwn.pAfn04F97->wNum && ((dtuDwn.pAfn04F97->byFlagCJ & BIT1)==0) )
						{//不为零则写
							for( byInd=1; (byInd<dtuDwn.pAfn04F97->wNum+1)&&(byInd<6); byInd++ )
							{
								uValue.dwArry[byInd] = dtuDwnArry.pAfn04F97Arry[byInd-1].wMPNo;
							}
							sys_CfgWriteEEx(BIT11,uValue.dwArry);
						}
						else if((dtuDwn.pAfn04F97->byFlagCJ & BIT1)==BIT1) //随机选择
						{							
							DWORD dwNum = 0;
							DWORD dwNum2 = 0;  //wbw 2014.10.18 随机测量点改为1个
							TMP *pMp = NULLP;
							byInd = 1;
							dwNum2 = dtuDwn.pAfn04F97->wNum;
							if(dwNum2>4)  //wbw 2014.10.20 保护不超过4个
								dwNum2 = 4;
							memset(&uValue.dwArry[byInd],0,16); //清零
							for(wInd=MP_STARTNO;wInd<MAX_MP_NUM;wInd++)
							{
								pMp = pGetMP(wInd);
								if(pMp == NULL || pMp->byValid == 0)
									continue;						
								if(pMp->byType == MP_SAMPLE)
									continue;
								if(pMp->Cfg.Met.byPortNo != PORT_ZB) //wbw 2014.10.18 去掉从前面取吧
									continue;
								if(pMp->Cfg.Met.wDrvID != 28) //wbw 2014.05.08 选择07规约电表
									continue;
								dwNum ++;
								if( dwNum> dwNum2 )
									break;
								uValue.dwArry[byInd] = wInd;
								byInd++;
							}
							sys_CfgWriteEEx(BIT10,&dwNum2);
							sys_CfgWriteEEx(BIT11,uValue.dwArry);
						}						
						DealResult[FnpnCnt].edc = EDC_OK;
						break;
					case FT_F98:
						dtuDwn.pAfn04F98 = (GB28_DATA_AFN04_F98*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F98->wTDTMMinGap;
						uValue.dwArry[1] = dtuDwn.pAfn04F98->wTDTMMaxGap;
						uValue.dwArry[2] = dtuDwn.pAfn04F98->wTMBELmt;
						uValue.dwArry[3] = dtuDwn.pAfn04F98->wTmSecLmt;
						GB28_DT07ToDW( &dtuDwn.pAfn04F98->dtVOffLmt, &uValue.dwArry[4],TD12,M_10);
						GB28_DT07ToDW( &dtuDwn.pAfn04F98->dtVOnLmt, &uValue.dwArry[5],TD12,M_10);
						uValue.dwArry[6] = dtuDwn.pAfn04F98->byUPFlag;
						if( sys_CfgWriteEEx(0x07F,uValue.dwArry) )
						{
							DealResult[FnpnCnt].edc = EDC_OK;
						}
						break;

#endif
#if(GB2008_DEFINE_EX==JIANG_SU_EX)
					case FT_F111://集中器自维护定时任务参数
						dtuDwn.pAfn04F111 = (GB28_DATA_AFN04_F111*)Data(&shBaseDwn);
						if(dtuDwn.pAfn04F111->byPort == 31)
						{
							uValue.dwArry[0]=dtuDwn.pAfn04F111->bySearchOnOff;
							uValue.dwArry[1]=MDW(0,Bcd2Bin(dtuDwn.pAfn04F111->dtSearchTm.byDay),Bcd2Bin(dtuDwn.pAfn04F111->dtSearchTm.byHour),Bcd2Bin(dtuDwn.pAfn04F111->dtSearchTm.byMin));
							uValue.dwArry[2]=dtuDwn.pAfn04F111->bySearchHour;
							if ( sys_CfgWriteEx( BIT28|BIT29|BIT30, uValue.dwArry ) ) 
							{
								DealResult[FnpnCnt].edc = EDC_OK; 
							}
						}
						break;
#endif
//曲线密度设置 zhj 2014.8.14
#if FUNC_CURDENSITY
					case FT_F104: //曲线冻结密度
						dtuDwn.pAfn04F104 = (GB28_DATA_AFN04_F104*)Data(&shBaseDwn);
						if(mp_GDWCfgCurvFrzFn(p->pnArray[pnI],dtuDwn.pAfn04F104->byFnType,dtuDwn.pAfn04F104->byFrzType))
							DealResult[FnpnCnt].edc = EDC_OK;	
						break;
#endif
//电能表事件采集配置参数2014.6.26
#if FUNC_METEREVENT
					case FT_F105: //电能表数据分级归类参数
						dtuDwn.pAfn04F105 = (GB28_DATA_AFN04_F105*)Data(&shBaseDwn);
						if(mp_SetMeterType(p->pnArray[pnI],dtuDwn.pAfn04F105->byDataType))
						{
							DealResult[FnpnCnt].edc = EDC_OK; 
						}						
						break;
					case FT_F106: //电能表数据分级参数
						dtuDwn.pAfn04F106 = (GB28_DATA_AFN04_F106*)Data(&shBaseDwn);
						dtuDwnArry.pAfn04F106Arry = (GB28_DATA_AFN04_F106_ARRAY*)&dtuDwn.pAfn04F106->byArrayStartAddr;
						if( dtuDwn.pAfn04F106->byMeterNum )
						{//不为零则写
							for( byInd=0; (byInd<dtuDwn.pAfn04F106->byMeterNum)&&(byInd<MAX_METEREVENT_NUM); byInd++ )
							{
								sys_CfgWriteLeveleDI((BYTE)(p->pnArray[pnI]),dtuDwnArry.pAfn04F106Arry->dwDI,dtuDwnArry.pAfn04F106Arry->byLevel);
								dtuDwnArry.pAfn04F106Arry++;
							}							
						}
						DealResult[FnpnCnt].edc = EDC_OK;						
						break;
					case FT_F107: //电能表数据分级周期参数
						dtuDwn.pAfn04F107 = (GB28_DATA_AFN04_F107*)Data(&shBaseDwn);						
						if(sys_CfgEventCJPara((BYTE)(p->pnArray[pnI]),dtuDwn.pAfn04F107->byPeriod,dtuDwn.pAfn04F107->byUnit))						
							DealResult[FnpnCnt].edc = EDC_OK;	
						break;
#endif
		#if(SETTIME_FROM_METER)
					case FT_F238://电表对终端对时开关
						dtuDwn.pAfn04F238 = (GB28_DATA_AFN04_F238*)Data(&shBaseDwn);
						CtrlSetTimeSwitch(dtuDwn.pAfn04F238->dwCtrl);
						DealResult[FnpnCnt].edc = EDC_OK; 
						break;
		#endif
						
#if(MUSER == MAR_HU_BEI)	//zhj 2014.5.24
					case FT_F801:
						dtuDwn.pAfn04F801 = (GB28_DATA_AFN04_F801*)Data(&shBaseDwn);
						uValue.dwArry[0] = DWX86(dtuDwn.pAfn04F801->dwCBDate);
						if ( !sys_CfgWriteHuBeiEx( BIT0, uValue.dwArry ) )
						{
							break;
						}
						uValue.dwArry[0] = dtuDwn.pAfn04F801->byCBPerdNum;
						if( !sys_CfgWriteHuBeiEx(BIT1, uValue.dwArry) )
						{
							break;
						}
						//第1~24个允许抄表时段开始时间
						memset(&uValue,0,24*sizeof(DWORD));
						unDT.pDT19 = (GB28_DATA_TYPE_19*)&dtuDwn.pAfn04F801->_byArrayStartAddr;
						for( byInd=0; byInd<dtuDwn.pAfn04F801->byCBPerdNum; ++byInd )
						{
							uValue.dwArry[byInd] = MDW( 0, 0,unDT.pDT19->byHour,unDT.pDT19->byMin );
							unDT.pDT19 += 2;
						}
						if( !sys_CfgWriteHuBeiEx(BIT2,uValue.dwArry) )
						{
							break;
						}
						//第1~24个允许抄表时段结束时间
						memset(&uValue,0,24*sizeof(DWORD));
						unDT.pDT19 = (GB28_DATA_TYPE_19*)&dtuDwn.pAfn04F801->_byArrayStartAddr;
						++unDT.pDT19;
						for( byInd=0; byInd<dtuDwn.pAfn04F801->byCBPerdNum; ++byInd )
						{
							uValue.dwArry[byInd] = MDW( 0, 0,unDT.pDT19->byHour,unDT.pDT19->byMin );
							unDT.pDT19 += 2;
						}							
						if( !sys_CfgWriteHuBeiEx(BIT3,uValue.dwArry) )
						{
							break;
						}
						DealResult[FnpnCnt].edc = EDC_OK;
						break;
#endif						
#if(MUSER == MAR_ZHE_JIANG)	//wbw2014.10.10
					case FT_F297:
						dtuDwn.pAfn04F297 = (GB28_DATA_AFN04_F297*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F297->bySetTimeEN;
						uValue.dwArry[1] = dtuDwn.pAfn04F297->bySetTimeCyc;
						GB28_DT19ToDW(&dtuDwn.pAfn04F297->dtSetTimeS,&dwTmp,TD12);
						uValue.dwArry[2] = (WORD)dwTmp;
						GB28_DT19ToDW(&dtuDwn.pAfn04F297->dtSetTimeE,&dwTmp,TD12);
						uValue.dwArry[3] = (WORD)dwTmp;
						uValue.dwArry[4] = dtuDwn.pAfn04F297->byMin_Time;
						uValue.dwArry[5] = dtuDwn.pAfn04F297->bySetTimeNum;
						uValue.dwArry[6] = dtuDwn.pAfn04F297->byRTCTimeLmt;
						uValue.dwArry[7] = dtuDwn.pAfn04F297->byMax_TimeSD;
						sys_CfgWriteJQDSEx(BIT0,uValue.dwArry);
						DealResult[FnpnCnt].edc = EDC_OK;
						break;
					case FT_F298:
						dtuDwn.pAfn04F298 = (GB28_DATA_AFN04_F298*)Data(&shBaseDwn);
						uValue.dwArry[0] = dtuDwn.pAfn04F298->bySetTimeEN;
						uValue.dwArry[1] = dtuDwn.pAfn04F298->bySetTimeCyc;
						GB28_DT19ToDW(&dtuDwn.pAfn04F298->dtSetTimeS,&dwTmp,TD12);
						uValue.dwArry[2] = (WORD)dwTmp;
						GB28_DT19ToDW(&dtuDwn.pAfn04F298->dtSetTimeE,&dwTmp,TD12);
						uValue.dwArry[3] = (WORD)dwTmp;
						uValue.dwArry[4] = dtuDwn.pAfn04F298->bySetTimeNum;
						uValue.dwArry[5] = dtuDwn.pAfn04F298->byRTCTimeLmt;
						sys_CfgWriteJQDSEx(BIT1,uValue.dwArry);
						DealResult[FnpnCnt].edc = EDC_OK;
						break;
					case FT_F299:
						{
							dtuDwn.pAfn04F299 = (GB28_DATA_AFN04_F299*)Data(&shBaseDwn);
							//68 E1 00 E1 00 68 49 35 05 07 00 00 04 62 00 00    
							//04 25 
							//01 
							//20 14 10 22 12 18 13 00 00 
							//EE EE EE EE EE EE EE EE EE 
							//20 14 10 18 12 30 13 00 00 
							//00 00 00 00 00 00 00 00
							//00 00 00 00 00 00 00 00 CC 16 
							tChkTime.wYear = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ReceiverTime[8]))*100+Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ReceiverTime[7]));
							tChkTime.Mon = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ReceiverTime[6]));
							tChkTime.Day = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ReceiverTime[5]));
							tChkTime.Hour = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ReceiverTime[4]));
							tChkTime.Min = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ReceiverTime[3]));
							tChkTime.Sec = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ReceiverTime[2]));
							pSysData->JQDSDATATMP.dwDSTimeT2 = Time2Sec(&tChkTime);
							tChkTime.wYear = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ResponseTime[8]))*100+Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ResponseTime[7]));
							tChkTime.Mon = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ResponseTime[6]));
							tChkTime.Day = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ResponseTime[5]));
							tChkTime.Hour = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ResponseTime[4]));
							tChkTime.Min = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ResponseTime[3]));
							tChkTime.Sec = Bcd2Bin((BYTE)(dtuDwn.pAfn04F299->t_ResponseTime[2]));
							pSysData->JQDSDATATMP.dwDSTimeT3 = Time2Sec(&tChkTime);
							GetTime(&tChkTime) ;
							pSysData->JQDSDATATMP.dwDSTimeT4 = Time2Sec(&tChkTime);
							//.Trace("%d,%d,%d",gbyRequestTimeFlag,pSysData->JQDSDATATMP.bySetTimeSFlag,pSysData->JQDSDATATMP.bySetTimeCount);
							if((pSysData->JQDSDATATMP.bySetTimeSFlag==0)
								&&((gbyRequestTimeFlag == 2)||(gbyRequestTimeFlag ==4)))  //..是否需要简单对时
							{
								pSysData->JQDSDATATMP.bySetTimeEFlag = 0 ;
								//置收到对时标识						//校时算法？//
								//判断是否需要对时  是否需要修改系统的上电时间？？？
								pSysData->dwStopTime = pSysData->JQDSDATATMP.dwDSTimeT3;
								dwTimeTmp = (long)((pSysData->JQDSDATATMP.dwDSTimeT2-pSysData->JQDSDATATMP.dwDSTimeT1)-(pSysData->JQDSDATATMP.dwDSTimeT4-pSysData->JQDSDATATMP.dwDSTimeT3))/2;
								if(gbyRequestTimeFlag == 2)
								{ //..对钟
									if(abs(dwTimeTmp)>300)//..大于5分钟，则简单对时
									{
										pSysData->JQDSDATATMP.dwFrontTimeErr = (DWORD)dwTimeTmp;
										dwTimeTmp += pSysData->JQDSDATATMP.dwDSTimeT4;
										Para[1] = Time2Sec(&tChkTime);
										Sec2Time(dwTimeTmp,&tChkTime);
										//.Trace("%d,%d,%d,%d,%d,%d,%d",dwTimeTmp-pSysData->JQDSDATATMP.dwDSTimeT4,tChkTime.wYear,tChkTime.Mon,tChkTime.Day,tChkTime.Hour,tChkTime.Min,tChkTime.Sec);
										if ( SetTime( &tChkTime ) ) 
										{
											Para[0] = 0;
											Para[2] = Time2Sec(&tChkTime);
											WriteEvent(41, ON, Para, 3);
											dwAckTime			= indw(MREG_Y2KSECS);
										}
										gbyRequestTimeFlag = 3;
									}
									else//..直接进入精确对时，不用再对比简单对时结果
									{
										pSysData->JQDSDATATMP.dwFrontTimeErr = (DWORD)dwTimeTmp;
										gbyRequestTimeFlag = 5;
									}
								}
								else if(gbyRequestTimeFlag == 4)
								{//..对钟检测
									pSysData->JQDSDATATMP.dwLaterTimeErr = (DWORD)dwTimeTmp;
									if(abs(dwTimeTmp)>300)
									{//..对时失败
										Para[4] = 0;
									}
									else//..成功
									{
										Para[4] = 1;
									}									
									//ERC51
									Para[0] = indw(MREG_Y2KSECS);
									Para[1] = 0; 
									Para[2] = abs(pSysData->JQDSDATATMP.dwFrontTimeErr);
									Para[3] = abs(pSysData->JQDSDATATMP.dwLaterTimeErr);									
									WriteEvent( 51, ON, Para, 5);
									gbyRequestTimeFlag = 5;
								}
								//..Trace("04F299:,%d",gbyRequestTimeFlag);	
							}
							else if((pSysData->JQDSDATATMP.bySetTimeSFlag==1||pSysData->JQDSDATATMP.bySetTimeSFlag==3)
								&&(pSysData->JQDSDATATMP.bySetTimeCount<24))
							{
								//..Trace("04F299:,%d,%d,%d",gbyRequestTimeFlag,pSysData->JQDSDATATMP.bySetTimeSFlag,pSysData->JQDSDATATMP.bySetTimeCount);	
								if(pSysData->JQDSDATATMP.bySetTimeCount<24)
									pSysData->JQDSDATATMP.ErrTimeDelay[pSysData->JQDSDATATMP.bySetTimeCount]= (long)((pSysData->JQDSDATATMP.dwDSTimeT2-pSysData->JQDSDATATMP.dwDSTimeT1)-(pSysData->JQDSDATATMP.dwDSTimeT4-pSysData->JQDSDATATMP.dwDSTimeT3))/2;
								if(pSysData->JQDSDATATMP.bySetTimeEFlag == 1 )
								{
									pSysData->JQDSDATATMP.bySetTimeEFlag = 0 ;
									pSysData->JQDSDATATMP.bySetTimeCount++;
								}
								if(pSysData->JQDSDATATMP.bySetTimeCount >= 24)
								{
									if(pSysData->JQDSDATATMP.bySetTimeSFlag==1)
										pSysData->JQDSDATATMP.bySetTimeSFlag = 2;
									else if(pSysData->JQDSDATATMP.bySetTimeSFlag=3)
										pSysData->JQDSDATATMP.bySetTimeSFlag = 4;
								}
							}							
							return; //不要回确认帧
						}
#endif
					default:
						Trace( "未知Fn处理, DealAfn04 F%d", FnArray[FnI] );
						++byNoCnt;
						goto ENDWHILE;
					}//switch
					if(++FnpnCnt>MAX_FN_CNT)
					{
						Trace( "一帧设置的Fnpn太多，超过%d", MAX_FN_CNT );
						goto ENDWHILE;
					}
					if ( !MoveNext( &shBaseDwn, AT_AFN_04, FnArray[FnI] ) )
					{
						goto ENDWHILE;
					}
				}//for ( FnI=0; FnI<FnCnt; ++FnI )
			}//for ( pnI=0; pnI<pnCnt; ++pnI )
		} while ( HaveData( &shBaseDwn ) );
ENDWHILE:
		//写参数改变事件
		uValue.dwArry[0] = indw(MREG_Y2KSECS);
		uValue.dwArry[1] = (pAfnBaseDwn->pFrame->Addr.byMAddr)>>1;
		byInd = 2;
		//判断确认、否认个数
		for( FnCnt=0; FnCnt<FnpnCnt; ++FnCnt )
		{
			if ( DealResult[FnCnt].unitID.byDT1 == 0 
				&& DealResult[FnCnt].unitID.byDT2 == 0 ) 
			{//没有下发此Fn
				continue;
			}
			if ( DealResult[FnCnt].edc == EDC_OK ) 
			{//确认
				if ( byInd < 23 ) 
				{//TGBEvent数组Buf[98]限制
					uValue.dwArry[byInd++] = MDW( DealResult[FnCnt].unitID.byDT2,
												  DealResult[FnCnt].unitID.byDT1,
												  DealResult[FnCnt].unitID.byDA2,
												  DealResult[FnCnt].unitID.byDA1 );
				}
				else
				{//重新再写
					WriteEvent( 3, ON, uValue.dwArry, (BYTE)byInd );
					uValue.dwArry[0] = indw(MREG_Y2KSECS);
					uValue.dwArry[1] = (pAfnBaseDwn->pFrame->Addr.byMAddr)>>1;
					byInd = 2;
					uValue.dwArry[byInd++] = MDW( DealResult[FnCnt].unitID.byDT2,
												  DealResult[FnCnt].unitID.byDT1,
												  DealResult[FnCnt].unitID.byDA2,
												  DealResult[FnCnt].unitID.byDA1 );
				}
				++byYesCnt;
			}
			else
			{//否认
				++byNoCnt;
			}
		}
		if ( byYesCnt!=0 )
		{
			WriteEvent( 3, ON, uValue.dwArry, (BYTE)byInd );
		}
	}
	else
	{//密码错误
		byNoCnt = 0xFF;
		byYesCnt = 0;
	}
	
	//组上行帧
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_00, pAfnBaseDwn ) )
	{
		if ( byNoCnt==0 && byYesCnt!=0 )
		{//全部确认
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F1, 0, 0 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		}
		else if ( byYesCnt == 0 ) 
		{//全部否认
			if( byErrType==1 || byErrType==2 || byErrType==3 )
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F4, 0, GetAfn00F4Size() );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_00, FT_F4 );
				dtUnionUp.pAfn00F4  = (GB28_DATA_AFN00_F4*)Data( &shBaseUp );
				dtUnionUp.pAfn00F4->byErrType = byErrType;
				memcpy( dtUnionUp.pAfn00F4->byErrData,  byErrData, sizeof(byErrData) );
				MoveNext( &shBaseUp, AT_AFN_00, FT_F4 );
			}
			else
			{
				AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F2, 0, 0 );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			}
		}
		else
		{//部分确认，部分否认F3
			AddUnitID( pAfnBaseDwn, &shBaseUp, FT_F3, 0, GetAfn00F3Size((WORD)(byYesCnt+byNoCnt)) );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_00, FT_F3 );
			dtUnionUp.pAfn00F3 = (GB28_DATA_AFN00_F3*)Data( &shBaseUp );
			dtUnionUp.pAfn00F3->byAFN = AT_AFN_04;
			dtUnionUp.pAfn00F3Arry = (GB28_DATA_AFN00_F3_ARRAY*)&dtUnionUp.pAfn00F3->_byArrayStartAddr;
			for( FnCnt=0; FnCnt<FnpnCnt; ++FnCnt )
			{
				if ( DealResult[FnCnt].unitID.byDT1 == 0 
					&& DealResult[FnCnt].unitID.byDT2 == 0 ) 
				{//没有下发此Fn
					continue;
				}		
				dtUnionUp.pAfn00F3Arry->dataUnitID = DealResult[FnCnt].unitID;
				dtUnionUp.pAfn00F3Arry->byErr = (BYTE)DealResult[FnCnt].edc;
				++dtUnionUp.pAfn00F3Arry;
			}
			//谨慎使用此种用法(给_pCursor直接赋值,只有Afn00F3特殊)
			shBaseUp._pCursor = dtUnionUp.pAfn00F3Arry;
		}

		//此时结构为：帧头|数据单元标识|数据单元|数据单元标识|数据单元|...
		AddEC( pAfnBaseDwn, &shBaseUp );
		AddTp( pAfnBaseDwn, &shBaseUp );
		AddTail( pAfnBaseDwn, &shBaseUp );
	}
}
//////////////////////////////////////////////////////////////////////////
//
void GB28PhoneByte2Char( BYTE byBuf[8], char szPhone[17], TRANS_DIR td )
{
	DWORD byInd, byInd2 = 0;
	switch( td ) 
	{
	case TD12:
		for ( byInd = 0; byInd < 8; ++byInd )
		{
			switch( byBuf[byInd]&0xF0 )
			{
			case 0xF0:
				szPhone[byInd2] = '\0';
				return;
			case 0xA0:
				szPhone[byInd2] = ',';
				break;
			case 0xB0:
				szPhone[byInd2] = '#';
				break;
			default:
				szPhone[byInd2] = '0' + (BYTE)((byBuf[byInd]>>4)&0x0F);
				break;
			}
			++byInd2;
			switch( byBuf[byInd]&0x0F )
			{
			case 0x0F:
				szPhone[byInd2] = '\0';
				return;
			case 0x0A:
				szPhone[byInd2] = ',';
				break;
			case 0x0B:
				szPhone[byInd2] = '#';
				break;
			default:
				szPhone[byInd2] = '0' + (BYTE)(byBuf[byInd]&0x0F);
				break;
			}
			++byInd2;
		}
		szPhone[byInd2] = '\0';	
		break;
	case TD21:
		for ( byInd=0; byInd<8; ++byInd )
		{
			if( szPhone[byInd*2]>='0' && szPhone[byInd*2]<='9' )
			{
				byBuf[byInd] = (BYTE)((szPhone[byInd*2]-'0')<<4);
			}
			else if( szPhone[byInd*2] == ',' )
			{
				byBuf[byInd] = 0xA0;
			}
			else if( szPhone[byInd*2] == '#' )
			{
				byBuf[byInd] = 0xB0;
			}
			else
			{
				byBuf[byInd] = 0xF0;
			}

			if( szPhone[byInd*2+1]>='0' && szPhone[byInd*2+1]<='9' )
			{
				byBuf[byInd] |= (BYTE)(szPhone[byInd*2+1]-'0');
			}
			else if( szPhone[byInd*2+1]== ',' )
			{
				byBuf[byInd] |= 0x0A;
			}
			else if( szPhone[byInd*2+1]== '#' )
			{
				byBuf[byInd] |= 0x0B;
			}
			else
			{
				byBuf[byInd] |= 0x0F;
			}			
		}
		break;
	}

}
BOOL GB28A04F10ToMetCfg( GB28_DATA_AFN04_F10_ARRAY *pF10Arry, TMetCfg *pCfg, TRANS_DIR td )
{
	DWORD dwBaudArry[8] = { 0, 600, 1200, 2400, 4800, 7200, 9600, 19200 }; 
	DWORD byInd;
	DWORD dwAddr;
	WORD wAddrEx;
	CHECKPTR( pF10Arry, FALSE );
	CHECKPTR( pCfg, FALSE );
	switch( td ) 
	{
	case TD12:
		pCfg->wDrvID = FKGy2SysGy(pF10Arry->byProtType, &pCfg->byDrvInd);
		if ( 0xFFFF == pCfg->wDrvID ) 
		{
			return FALSE;
		}
		pCfg->wNo = pF10Arry->wMPSeq;
		pCfg->byBits_Dec = 1+(pF10Arry->byRCandICandDC&0x03);
		pCfg->byBits_Int = 4+((pF10Arry->byRCandICandDC&0x0c)>>2);
		pCfg->byFvNum = pF10Arry->byRC&0x3F;
		pCfg->byPortNo = pF10Arry->byPortandBaud&0x1F;
		if(pCfg->byPortNo == 31)
		{
			pCfg->byPortNo = PORT_ZB; //载波端口
		}
		else
		{
#if (MUSER==MAR_CHONG_QING)
			{
				pCfg->byPortNo++;
			}
#elif(MUSER==MAR_HE_NAN) //zhj 2014.6.13
			if(pCfg->byPortNo == 29) //交采
				pCfg->byPortNo = 1;
			else
				pCfg->byPortNo++;
#endif
			pCfg->byPortNo--;	//485端口
		}
		pCfg->dwBaud = dwBaudArry[(pF10Arry->byPortandBaud&0xE0)>>5];
		pCfg->byCharSize = 0;
		pCfg->dwFlags = 0;
		memcpy( pCfg->Pass, pF10Arry->byPwd, 6 );
		pCfg->Pass[6] = '\0';
		if ( !GB28_DT12ToDWW( &pF10Arry->dtAddr, &pCfg->dwAddr, &pCfg->wAddrEx, td ) )
		{
			return FALSE;
		}
		//采集器地址
		memcpy( pCfg->byCHLAddr, &pF10Arry->dtCJAddr, sizeof(pCfg->byCHLAddr) );
		//用户大类号及用户小类号
#if(MUSER == MAR_HE_NAN) //zhj 2014.6.13
		pCfg->byUserType = (((pF10Arry->byUserType>>4)+1)<<4) + (pF10Arry->byUserType&0x0F);
#else
		pCfg->byUserType = pF10Arry->byUserType;
#endif
		break;
	case TD21:
		pF10Arry->wMPSeq = pCfg->wNo;
		pF10Arry->byRCandICandDC = (BYTE)((pCfg->byBits_Dec-1)&0x03);
		pF10Arry->byRCandICandDC |= (BYTE)(((pCfg->byBits_Int-4)<<2)&0x0C);
		pF10Arry->byRC = pCfg->byFvNum;
		pF10Arry->byProtType = (BYTE)SysGy2FKGy(pCfg->wDrvID, pCfg->byDrvInd);
		if(PORT_ZB == (pCfg->byPortNo&0x1F))
		{
			pF10Arry->byPortandBaud = 31; //载波端口
		}
		else
		{
#if (MUSER==MAR_CHONG_QING)
			pF10Arry->byPortandBaud = (BYTE)(pCfg->byPortNo&0x1F); //485端口
#elif(MUSER==MAR_HE_NAN) //zhj 2014.6.13
			if(pCfg->byPortNo == 0)
			{
				pF10Arry->byPortandBaud = 29; //交采
			}
			else
			{
				if(gSysCfgEx.dwBitConsole&BIT0) //总线抄表模式
				{
					if((pCfg->byPortNo&0x1F)==2 && (pCfg->byUserType>>4)>2 && (pCfg->byUserType>>4)<6) //2#485上的户表
						pF10Arry->byPortandBaud = 31;
					else
						pF10Arry->byPortandBaud = (BYTE)(pCfg->byPortNo&0x1F); //485端口
				}
				else
				{
					pF10Arry->byPortandBaud = (BYTE)(pCfg->byPortNo&0x1F); //485端口
				}
			}
#else
			pF10Arry->byPortandBaud = (BYTE)(pCfg->byPortNo&0x1F)+1; //485端口
#endif
			
		}
		for ( byInd=0; byInd<8; ++byInd )
		{
			if ( pCfg->dwBaud == dwBaudArry[byInd] )
			{
				pF10Arry->byPortandBaud |= (BYTE)((byInd<<5)&0xE0);
				break;
			}
		}
		memcpy( pF10Arry->byPwd, pCfg->Pass, 6 );
		dwAddr = pCfg->dwAddr;
		wAddrEx = pCfg->wAddrEx;
		if ( !GB28_DT12ToDWW( &pF10Arry->dtAddr, &dwAddr, &wAddrEx, td ) )
		{
			return FALSE;
		}
		//采集器地址
		memcpy( &pF10Arry->dtCJAddr, pCfg->byCHLAddr, sizeof(pF10Arry->dtCJAddr) );
		//用户大类号及用户小类号
#if(MUSER == MAR_HE_NAN) //zhj 2014.6.13
		if(pCfg->byUserType>>4)
			pF10Arry->byUserType = (((pCfg->byUserType>>4)-1)<<4) + ((pCfg->byUserType&0x0F));
#else
		pF10Arry->byUserType = pCfg->byUserType;
#endif
		break;
	}
	return TRUE;
}
BOOL GB28A04F14ToGrpCfg( GB28_DATA_AFN04_F14_ARRAY *pF14Arry, TGrpCfg *pCfg, TRANS_DIR td )
{
	GB28_DATA_AFN04_F14_ARRAY2 *pF14Arry2;
	DWORD byInd;
	CHECKPTR( pF14Arry, FALSE );
	CHECKPTR( pCfg, FALSE );
	switch( td ) 
	{
	case TD12:
		pF14Arry2 = (GB28_DATA_AFN04_F14_ARRAY2*)&pF14Arry->_byArrayStartAddr;
		pCfg->byNo = pF14Arry->byGroupNo;
		pCfg->byMPNum = min( 64, pF14Arry->byGroupMPCnt );
		for ( byInd=0; byInd<pCfg->byMPNum; ++byInd )
		{
			pCfg->MP[byInd] = (BYTE)(pF14Arry2[byInd].byMpandGrpFlag&0x3F)+1; //0~63 -> 1~64
			pCfg->AddFlag[byInd] = (BYTE)(pF14Arry2[byInd].byMpandGrpFlag&0xC0);
		}
		break;
	case TD21:
		pF14Arry2 = (GB28_DATA_AFN04_F14_ARRAY2*)&pF14Arry->_byArrayStartAddr;
		pF14Arry->byGroupNo = pCfg->byNo;
		pF14Arry->byGroupMPCnt = min( 64, pCfg->byMPNum );
		for ( byInd=0; byInd<pCfg->byMPNum; ++byInd )
		{
			pF14Arry2[byInd].byMpandGrpFlag = (BYTE)(pCfg->MP[byInd]&0x3F)-1;
			pF14Arry2[byInd].byMpandGrpFlag |= (BYTE)((pCfg->AddFlag[byInd])&0xC0);
		}
		break;
	}
	return TRUE;
}
BOOL GB28A04F15ToDifCfg( GB28_DATA_AFN04_F15_ARRAY *pF15Arry, TDiffCfg *pCfg, TRANS_DIR td )
{
	BYTE DifInvArry[3] = { 60, 30, 15 };
	DWORD byInd;
	CHECKPTR( pF15Arry, FALSE );
	CHECKPTR( pCfg, FALSE );
	switch( td ) 
	{
	case TD12:
		pCfg->byDiffNo = pF15Arry->byGrpNo;
		pCfg->byDifType = (pF15Arry->byFlag&0x80)>>7;
		pCfg->byGRP_Contrast = pF15Arry->byDBGroupNo;
		pCfg->byGRP_Ref = pF15Arry->byCZGroupNo;
		pCfg->byLmtRelVal = pF15Arry->byRelatValue;
		pCfg->byMin_Interal = DifInvArry[pF15Arry->byFlag&0x03];
		pCfg->byValid = 1;

		if( DU_KWH_LI != GB28_DT03ToLong( &pF15Arry->dtAbsValue, &pCfg->lLmtAbsVal, DU_KWH_LI, td, M_1 ) )//0.001kWh//1kWh
		{
			return FALSE;
		}
		break;
	case TD21:
		pF15Arry->byGrpNo = pCfg->byDiffNo;
		pF15Arry->byFlag = (BYTE)((pCfg->byDifType<<7)&0x80);
		pF15Arry->byDBGroupNo = pCfg->byGRP_Contrast;
		pF15Arry->byCZGroupNo = pCfg->byGRP_Ref;
		pF15Arry->byRelatValue = pCfg->byLmtRelVal;
		for ( byInd=0; byInd<3; ++byInd )
		{
			if ( pCfg->byMin_Interal == DifInvArry[byInd] ) 
			{
				pF15Arry->byFlag |= byInd;
				break;
			}
		}
		if( DU_KWH_LI != GB28_DT03ToLong( &pF15Arry->dtAbsValue, &pCfg->lLmtAbsVal, DU_KWH_LI, td, M_1 ) )//0.001kWh//1kWh
		{
			return FALSE;
		}
		break;
	}

	return TRUE;
}
#if(MFK_EK || MFK_PK)
//控制状态标识的应用规则：
//连续时间单元具有相同控制状态标识表示同一控制时段；连续时间单元具有不同控制状态标
//识，表示相邻的两个时段，控制1 与控制2 用以区分具备2 个不同的定值的连续时段，当控制
//状态标识发生变化时，表示前一控制时段结束，后一控制时段开始，对于不连续的控制时段可
//以用控制1 或控制2 表示。
BOOL GB28A04F18ToPkTM( GB28_DATA_AFN04_F18 *pF18, TPkTM *pCfg, TRANS_DIR td )
{
	DWORD byI, byJ;
	DWORD byS = 0; //开始下标
	DWORD byCur = 0; //当前下标
	CHECKPTR( pF18, FALSE );
	CHECKPTR( pCfg, FALSE );
	switch( td ) 
	{
	case TD12:
		byS = pF18->byGKStat[0]&0x03; //第一个半个小时
		byCur = pF18->byGKStat[0]&0x03; //当前半个小时
		pCfg->byTmNum = 0;
		pCfg->byFreq = 0;
		for(byI=0;byI<12;++byI)
		{
			for(byJ=0;byJ<4;++byJ)
			{
				byCur = (BYTE)(pF18->byGKStat[byI]>>(byJ*2))&0x03;
				if ( byCur == byS ) 
				{//连续
					continue;
				}
				//一个时段结束
				pCfg->Mins_TMEnd[pCfg->byTmNum] = (WORD)(byI*4+byJ)*30; //前一个点的终止时间
				pCfg->Type_TM[pCfg->byTmNum] = (BYTE)byS;
				if ( ++pCfg->byTmNum > 16 )
				{
					return FALSE;
				}
				byS = byCur;
			}
		}
		//最后一个点
		pCfg->Mins_TMEnd[pCfg->byTmNum] = 48*30; //前一个点的终止时间
		pCfg->Type_TM[pCfg->byTmNum] = (BYTE)byS;
		if ( ++pCfg->byTmNum > 17 )
		{
			return FALSE;
		}
		break;
	case TD21:
		byS = 0;
		memset( pF18->byGKStat, 0, sizeof(pF18->byGKStat) );
		for ( byCur = 0; byCur < (DWORD)min(17, pCfg->byTmNum); ++byCur )
		{
			for ( byI=byS; byI<12; ++byI )
			{
				for ( byJ=0; byJ<4; ++byJ )
				{
					if ( pCfg->Mins_TMEnd[byCur] > (byI*4+byJ)*30 ) 
					{
						if ( byCur>0 && pCfg->Mins_TMEnd[byCur-1] > (byI*4+byJ)*30 ) 
						{//属于前一个点范围
							continue;
						}
						pF18->byGKStat[byI] |= (BYTE)(pCfg->Type_TM[byCur]<<(byJ*2));
					}
					else
					{
						byS = byI;
						byI = 12;//跳出byI循环
						break;
					}
				}
			}
		}
		break;
	}
	return TRUE;
}
BOOL GB28A04F21ToEkTM( GB28_DATA_AFN04_F21 *pF21, TEkTM *pCfg, TRANS_DIR td )
{
#if( (CUR_RULE == DLT698_41_200X||CUR_RULE == DLT698_BPG) \
	 && (GB2008_DEFINE_EX != GUI_ZHOU_EX) )
	DWORD byI;
#else
	DWORD byI, byJ;
#endif
	CHECKPTR( pF21, FALSE );
	CHECKPTR( pCfg, FALSE );
	switch( td ) 
	{
	case TD12:
		pCfg->byFvNum = pF21->byFLCnt;
#	if( (CUR_RULE == DLT698_41_200X||CUR_RULE == DLT698_BPG) \
	 && (GB2008_DEFINE_EX != GUI_ZHOU_EX) )
		for(byI=0;byI<48;byI++)
		{
			pCfg->Type_TM[byI] = pF21->byFLPeriod[byI];
		}
#	else
		for(byI=0;byI<24;byI++)
		{
			for(byJ=0;byJ<2;byJ++)
			{
				pCfg->Type_TM[byI*2+byJ] = (BYTE)(pF21->byFLPeriod[byI]>>(byJ*4))&0x0F;
			}
		}
#	endif
		break;
	case TD21:
		pF21->byFLCnt = pCfg->byFvNum;
#	if( (CUR_RULE == DLT698_41_200X||CUR_RULE == DLT698_BPG) \
	 && (GB2008_DEFINE_EX != GUI_ZHOU_EX) )
		for(byI=0;byI<48;byI++)
		{
			pF21->byFLPeriod[byI] = pCfg->Type_TM[byI];
		}
#	else
		for(byI=0;byI<24;byI++)
		{
			pF21->byFLPeriod[byI] = (BYTE)(pCfg->Type_TM[byI*2]&0x0F);
			pF21->byFLPeriod[byI] |= (BYTE)((pCfg->Type_TM[byI*2+1]<<4)&0xF0);
		}
#	endif
		break;
	}
	return TRUE;
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_ZBNodeAddrF31
//	函数功能 : 載波从节点附属节点地址配置写
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年4月30日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				GB28_DATA_TYPE_12 aZBNodeAdress,
//				BYTE byNum,TRANS_DIR td
///////////////////////////////////////////////////////////////
BOOL mp_ZBNodeAddrF31(WORD wMetNo,GB28_DATA_AFN04_F31_ARRAY *pF31Arry,BYTE byNum,TRANS_DIR td){	    
	   	TMP *pMP=pGetMP(wMetNo);
		CHECKPTR( pMP, FALSE );
		CHECKPTR( pF31Arry, FALSE );
        //.if (pMP->Cfg.Met.byPortNo != PORT_ZB)
		//.	return FALSE;
     	switch( td ){
            case TD12:
	            memcpy( &pMP->Cfg.Met.tMeterWork.abyZbNodeAddr[byNum][0], &pF31Arry->zbPortNo, sizeof(pMP->Cfg.Met.tMeterWork.abyZbNodeAddr[byNum]) );		
				if( byNum<2 )
				memset( &pMP->Cfg.Met.tMeterWork.abyZbNodeAddr[byNum+1][0],0, sizeof(pMP->Cfg.Met.tMeterWork.abyZbNodeAddr[byNum+1]) );
			break;
			case TD21:
                memcpy( &pF31Arry->zbPortNo,&pMP->Cfg.Met.tMeterWork.abyZbNodeAddr[byNum][0], sizeof(pF31Arry->zbPortNo) );		
			break;
		}
		
		return TRUE;	
}

BOOL GB28A04F33ToCBCfg( GB28_DATA_AFN04_F33_ARRAY *pF33Arry, TRANS_DIR td )
{
TSysCfg *pSysCfg=&gSysCfg;
TGDWCJCfg CJCfg;
DWORD dwTmp;
TTime Time;
BYTE byI;
GB28_DATA_TYPE_19 *pW;
TPort *p;
TGy *pGy;

	CHECKPTR( pF33Arry, FALSE );
	if(pF33Arry->byPortNo==31) pF33Arry->byPortNo = 4;
	switch( td ) 
	{
	case TD12:
		if(Bcd2Bin(pF33Arry->dtAdjustTm.byDay) > 31)	//myk 2014.10.18 防止参数设错
			return FALSE;
		if(Bcd2Bin(pF33Arry->dtAdjustTm.byHour) >= 24)
			return FALSE;
		if(Bcd2Bin(pF33Arry->dtAdjustTm.byMin) > 59)
			return FALSE;
		GB28_DT19ToDW(&pF33Arry->dtCBTime,&dwTmp,TD12);
		if(dwTmp >= 1440)
			return FALSE;
		memset(&CJCfg, 0, sizeof(TGDWCJCfg));
		
		CJCfg.wCBStartTime	= (WORD)dwTmp;
		CJCfg.wCBRunFlag		= pF33Arry->wRunCtrlFlag;
		CJCfg.dwCBTimeFlag	= pF33Arry->dwCBDate;

		if((CJCfg.wCBRunFlag & BIT3) == 0)
		{
			p	= gpPort;
			for(byI=0;byI<Var.wPortNum;byI++,p++)
			{
				if(!p->bOpenFlag)
					continue;
				if(HLBYTE(p->Cfg.dwID) == (pF33Arry->byPortNo-2))
				{//是
					if(p->hGy)
					{
						pGy	= (TGy*)p->hGy;
						pGy->byEnSetTime = 0;
					}
				}
			}
		}
		CJCfg.byCjInterval	= pF33Arry->byCBIntvl;
		GB28_DT18ToTime( &pF33Arry->dtAdjustTm, &Time, TD12);
		CJCfg.bySetTimeDay	= Time.Day;
		CJCfg.wGBSetTime	= (WORD)(Time.Hour*60+Time.Min);
		CJCfg.byCBPerdNum	= pF33Arry->byCBPerdNum;
		if(CJCfg.byCBPerdNum > 24)
			CJCfg.byCBPerdNum	= 24;
		pW	= (GB28_DATA_TYPE_19 *)&pF33Arry->_byArryStartAddr2;
		for(byI=0;byI<CJCfg.byCBPerdNum;byI++)
		{
			GB28_DT19ToHM(&pW[2*byI],(WORD*)&dwTmp,TD12); //zhj 2014.6.12
			CJCfg.wCBStartTm[byI]	= (WORD)dwTmp;
			GB28_DT19ToHM(&pW[2*byI+1],(WORD*)&dwTmp,TD12); //zhj 2014.6.12
			CJCfg.wCBEndTm[byI]		= (WORD)dwTmp;
		}
		sys_GDWCjCfgWrite(pF33Arry->byPortNo,&CJCfg);
		break;
	case TD21:
		sys_GDWCjCfgRead(pF33Arry->byPortNo,&CJCfg);
		pF33Arry->wRunCtrlFlag	= CJCfg.wCBRunFlag;
		pF33Arry->dwCBDate		= CJCfg.dwCBTimeFlag;
		dwTmp	= CJCfg.wCBStartTime;
		GB28_DT19ToDW(&pF33Arry->dtCBTime,&dwTmp,TD21);
		
		pF33Arry->byCBIntvl	= CJCfg.byCjInterval;
		memset(&Time,0,sizeof(TTime));
		Time.Day	= CJCfg.bySetTimeDay;
		Time.Hour	= CJCfg.wGBSetTime/60;
		Time.Min	= CJCfg.wGBSetTime%60;
		GB28_DT18ToTime( &pF33Arry->dtAdjustTm, &Time, TD21);
		
		pF33Arry->byCBPerdNum	= CJCfg.byCBPerdNum;
		pW	= (GB28_DATA_TYPE_19 *)&pF33Arry->_byArryStartAddr2;
		for(byI=0;byI<CJCfg.byCBPerdNum;byI++)
		{
			dwTmp	= CJCfg.wCBStartTm[byI];
			GB28_DT19ToHM(&pW[2*byI],(WORD*)&dwTmp,TD21); //zhj 2014.6.12
			dwTmp	= CJCfg.wCBEndTm[byI];
			GB28_DT19ToHM(&pW[2*byI+1],(WORD*)&dwTmp,TD21); //zhj 2014.6.12
		}
		if(pF33Arry->byPortNo==(BYTE)(MAX_DWONPORT_NUM-1)) pF33Arry->byPortNo = 31;
		break;
	}
	return TRUE;
}

#if(MUSER == MAR_SHAN_DONG)
void SetSDDefaultRunPara(void)
{
BYTE Buf[32];
GB28_DATA_AFN04_F33_ARRAY *pF33Arry=(GB28_DATA_AFN04_F33_ARRAY *)Buf;
GB28_DATA_TYPE_19 *pW;
BYTE byI;

	for(byI=0; byI<3; byI++)
	{
		memset(&Buf[0],0,32);
		pF33Arry->byPortNo = PT_4851+byI;
		if(pF33Arry->byPortNo == 4)
			pF33Arry->byPortNo = 31;
		pF33Arry->wRunCtrlFlag = 0x28;
		pF33Arry->dwCBDate = 0x00000001;
		pF33Arry->dtCBTime.byHour = 0;
		pF33Arry->dtCBTime.byMin = 0;
		if(pF33Arry->byPortNo == 31)
			pF33Arry->byCBIntvl = 1;
		else
			pF33Arry->byCBIntvl = 60;
		pF33Arry->dtAdjustTm.byDay = 0;
		pF33Arry->dtAdjustTm.byHour = 0x16;
		pF33Arry->dtAdjustTm.byMin = 0x40;
		pF33Arry->byCBPerdNum = 1;
		pW	= (GB28_DATA_TYPE_19 *)&pF33Arry->_byArryStartAddr2;
		pW->byHour = 0x0;
		pW->byMin  = 0x0;
		pW ++;
		pW->byHour = 0x23;
		pW->byMin  = 0x59;
		GB28A04F33ToCBCfg(pF33Arry,TD12);
	}
}
#endif

BOOL GB28A04F3839Trans( GB28_DATA_AFN04_F38 *pA04F38, GB28_DATA_AFN0A_F38_DWN *pA0AF38, BYTE byFn, TRANS_DIR td )
{
	GB28_DATA_AFN04_F38_ARRAY *pF38Arry = GetGB28Afn04F38FirstArray(pA04F38);
	GB28_DATA_AFN04_F38_ARRAY2 *pF38Arry2 = NULLP;
	DWORD dwI, dwJ;
	BYTE byValue[35]={0};
	BYTE byFnNum=31;
	CHECKPTR( pA04F38, FALSE );
	CHECKPTR( pF38Arry, FALSE );
	switch( td )
	{
	case TD12:
		if (pA04F38->byUsrHNo > 16)
		{//只支持4
			return FALSE;
		}
		if (pA04F38->byUsrLNum> 16)
		{//只支持4中小类号
			return FALSE;
		}
			for( dwI=0; dwI<pA04F38->byUsrLNum; ++dwI )
			{
				byValue[0] = pA04F38->byUsrHNo;
				byValue[1] = pF38Arry->byUseLNo;
				if (pF38Arry->byUseLNo>=16)
				{
					return FALSE;
				}
				pF38Arry2 = GetGB28Afn04F38FirstArray2(pF38Arry);
				if (pF38Arry2!=NULLP)
				{
					dwTmpNum=(pA04F38->byUsrHNo*1000)+(pF38Arry->byUseLNo*100)+pF38Arry->byInfoNum;
					for( dwJ=0;dwJ<pF38Arry->byInfoNum; ++dwJ )
					{
						byValue[dwJ+2] = pF38Arry2->byInfoFlag;
						++pF38Arry2;
					}
				}
				if (pA04F38->byUsrHNo<7 && pA04F38->byUsrLNum<5)
				{
					sys_CfgWriteF38F39(byFn, byValue,pA04F38->byUsrHNo,pF38Arry->byUseLNo);
				}
				//else
				//{
				sys_CfgWriteF38F39Ex(byFn, byValue,pA04F38->byUsrHNo,pF38Arry->byUseLNo,pF38Arry->byInfoNum);
				//}
				memset( byValue, 0, sizeof(byValue) );
				pF38Arry = GetGB28Afn04F38NextArray(pF38Arry);
			}
		break;
	case TD21:
		if ( pA0AF38->byUserHNo > 16 )
		{//只支持4类
			pA04F38->byUsrHNo = pA0AF38->byUserHNo;
			pA04F38->byUsrLNum = 0;
			return FALSE;
		}
		pA04F38->byUsrHNo = pA0AF38->byUserHNo;
		pA04F38->byUsrLNum = max(1,pA0AF38->byQuryNum);
		for( dwI=0; dwI<(DWORD)max(1,pA0AF38->byQuryNum); ++dwI )
		{
			byFnNum=31;
			pF38Arry->byUseLNo = *(&pA0AF38->_byArryStartAddr+dwI);
			byValue[0] = pA0AF38->byUserHNo;
			byValue[1] = pF38Arry->byUseLNo;
// 			if (pA04F38->byUsrHNo<7 && pA04F38->byUsrLNum<5)
// 			{
// #if(MUSER!=MAR_QING_HAI)
// 				sys_CfgReadF38F39(byFn, byValue,pA04F38->byUsrHNo,pF38Arry->byUseLNo);
// 				if( (DWORD)((pA0AF38->byUserHNo*10)+(pF38Arry->byUseLNo)) == (dwTmpNum/100) )
// 				{
// 					pF38Arry->byInfoNum =(BYTE)(dwTmpNum-((pA0AF38->byUserHNo*1000)+(pF38Arry->byUseLNo*100)));
// 					byFnNum=pF38Arry->byInfoNum;
// 				}
// #else
// 				sys_CfgReadF38F39Ex(byFn, byValue,pA04F38->byUsrHNo,pF38Arry->byUseLNo);
// 				byFnNum=byValue[33];
// #endif
// 			}
// 			else
			{
				sys_CfgReadF38F39Ex(byFn, byValue,pA04F38->byUsrHNo,pF38Arry->byUseLNo);
				if (byValue[33]==0)
				{
					byValue[33]=31;
				}
				byFnNum=byValue[33];
			}
		
			pA04F38->byUsrHNo = pA0AF38->byUserHNo;
			pF38Arry->byUseLNo = pF38Arry->byUseLNo;
			pF38Arry->byInfoNum = byFnNum;
			pF38Arry2 = GetGB28Afn04F38FirstArray2(pF38Arry);
			if (pF38Arry2!=NULLP)
			{
				for( dwJ=0;dwJ<byFnNum; ++dwJ )
				{
					pF38Arry2->byInfoFlag = byValue[dwJ+2];
					++pF38Arry2;
				}
			}
			pF38Arry = GetGB28Afn04F38NextArray(pF38Arry);
		}
		break;
	}

	return TRUE;
}

#if(MFK_EK || MFK_PK)
BOOL GB28A04F41Trans( GB28_DATA_AFN04_F41 *pF41, BYTE byGrpNo, DWORD *pdwFlag, long *plVaule, TRANS_DIR td )
{
	GB28_DATA_AFN04_F41_ARRAY *pF41Arry[3] = {NULLP, NULLP, NULLP};
	GB28_DATA_AFN04_F41_ARRAY2 *pF41Arry2 = NULLP;
	DWORD byArryInd;
	DWORD byI;
	CHECKPTR( pF41, FALSE );
	CHECKPTR( pdwFlag, FALSE );
	CHECKPTR( plVaule, FALSE );

	switch( td )
	{
	case TD12:
		//BIT0
		(*pdwFlag) = BIT0;
		plVaule[0] = pF41->byFlag;
		byArryInd = 1;
		if ( plVaule[0]&BIT0 ) 
		{//存在方案1
			(*pdwFlag) |= BIT1;
			pF41Arry[0] = GetGB28Afn04F41FirstArray( pF41 );
			CHECKPTR( pF41Arry[0], FALSE );
			plVaule[byArryInd++] = pF41Arry[0]->byPerNo;
			pF41Arry2 = (GB28_DATA_AFN04_F41_ARRAY2*)&pF41Arry[0]->_byArray2StartAddr;
			for ( byI=0; byI<8; ++byI )
			{
				if ( pF41Arry[0]->byPerNo&(1<<byI) ) 
				{//时段(byI+1)
					(*pdwFlag) |= (1<<(byI+2));
					if ( !GB28_DT02ToLong( &pF41Arry2->dtGKConstant, &plVaule[byArryInd++], td, M_1 ) ) //1w
					{
						return FALSE;
					}
					++pF41Arry2;
				}
			}
		}
		if ( plVaule[0]&BIT1 ) 
		{//存在方案2
			(*pdwFlag) |= BIT11;
			if ( pF41Arry[0] != NULLP ) 
			{
				pF41Arry[1] = GetGB28Afn04F41NextArray( pF41Arry[0] );
			}
			else
			{
				pF41Arry[1] = GetGB28Afn04F41FirstArray( pF41 );
			}
			CHECKPTR( pF41Arry[1], FALSE );
			plVaule[byArryInd++] = pF41Arry[1]->byPerNo;
			pF41Arry2 = (GB28_DATA_AFN04_F41_ARRAY2*)&pF41Arry[1]->_byArray2StartAddr;
			for ( byI=0; byI<8; ++byI )
			{
				if ( pF41Arry[1]->byPerNo&(1<<byI) ) 
				{//时段(byI+1)
					(*pdwFlag) |= (1<<(byI+12));
					if ( !GB28_DT02ToLong( &pF41Arry2->dtGKConstant, &plVaule[byArryInd++], td, M_1 ) ) //1w
					{
						return FALSE;
					}
					++pF41Arry2;
				}
			}
		}
		if ( plVaule[0]&BIT2 ) 
		{//存在方案3
			(*pdwFlag) |= BIT21;
			if ( pF41Arry[1] != NULLP ) 
			{
				pF41Arry[2] = GetGB28Afn04F41NextArray( pF41Arry[1] );
			}
			else if ( pF41Arry[0] != NULLP ) 
			{
				pF41Arry[2] = GetGB28Afn04F41NextArray( pF41Arry[0] );
			}
			else
			{
				pF41Arry[2] = GetGB28Afn04F41FirstArray( pF41 );
			}
			CHECKPTR( pF41Arry[2], FALSE );
			plVaule[byArryInd++] = pF41Arry[2]->byPerNo;
			pF41Arry2 = (GB28_DATA_AFN04_F41_ARRAY2*)&pF41Arry[2]->_byArray2StartAddr;
			for ( byI=0; byI<8; ++byI )
			{
				if ( pF41Arry[2]->byPerNo&(1<<byI) ) 
				{//时段(byI+1)
					(*pdwFlag) |= (1<<(byI+22));
					if ( !GB28_DT02ToLong( &pF41Arry2->dtGKConstant, &plVaule[byArryInd++], td, M_1 ) ) //1w
					{
						return FALSE;
					}
					++pF41Arry2;
				}
			}
		}		
		break;
	case TD21:
		if ( !grp_PKTmParaRead( byGrpNo, BIT0, (DWORD*)plVaule) )
		{
			pF41->byFlag = 0;
			return FALSE;
		}
		pF41->byFlag = (BYTE)plVaule[0];
		byArryInd = 1;
		if ( pF41->byFlag&BIT0 ) 
		{//存在方案1
			pF41Arry[0] = GetGB28Afn04F41FirstArray( pF41 );
			CHECKPTR( pF41Arry[0], FALSE );
			if ( !grp_PKTmParaRead( byGrpNo, BIT1, (DWORD*)plVaule) )
			{
				pF41Arry[0]->byPerNo = 0;
				break;
			}
			pF41Arry[0]->byPerNo = (BYTE)plVaule[0];
			pF41Arry2 = (GB28_DATA_AFN04_F41_ARRAY2*)&pF41Arry[0]->_byArray2StartAddr;
			for ( byI=0; byI<8; ++byI )
			{
				if ( pF41Arry[0]->byPerNo&(1<<byI) ) 
				{//时段(byI+1)
					(*pdwFlag) = (1<<(byI+2));
					if ( !grp_PKTmParaRead( byGrpNo, (*pdwFlag), (DWORD*)plVaule) )
					{
						pF41Arry[0]->byPerNo &= ~(1<<byI);
						continue;
					}
					GB28_DT02ToLong( &pF41Arry2->dtGKConstant, &plVaule[0], td, M_1 ); //1w
					++pF41Arry2;
				}
			}
		}
		if ( pF41->byFlag&BIT1 ) 
		{//存在方案2
			if ( pF41Arry[0] != NULLP ) 
			{
				pF41Arry[1] = GetGB28Afn04F41NextArray( pF41Arry[0] );
			}
			else
			{
				pF41Arry[1] = GetGB28Afn04F41FirstArray( pF41 );
			}
			CHECKPTR( pF41Arry[1], FALSE );
			if ( !grp_PKTmParaRead( byGrpNo, BIT11, (DWORD*)plVaule) )
			{
				pF41Arry[1]->byPerNo = 0;
				break;
			}
			pF41Arry[1]->byPerNo = (BYTE)plVaule[0];
			pF41Arry2 = (GB28_DATA_AFN04_F41_ARRAY2*)&pF41Arry[1]->_byArray2StartAddr;
			for ( byI=0; byI<8; ++byI )
			{
				if ( pF41Arry[1]->byPerNo&(1<<byI) ) 
				{//时段(byI+1)
					(*pdwFlag) = (1<<(byI+12));
					if ( !grp_PKTmParaRead( byGrpNo, (*pdwFlag), (DWORD*)plVaule) )
					{
						pF41Arry[1]->byPerNo &= ~(1<<byI);
						continue;
					}
					GB28_DT02ToLong( &pF41Arry2->dtGKConstant, &plVaule[0], td, M_1 );//1w
					++pF41Arry2;
				}
			}
		}
		if ( pF41->byFlag&BIT2 ) 
		{//存在方案3
			if ( pF41Arry[1] != NULLP ) 
			{
				pF41Arry[2] = GetGB28Afn04F41NextArray( pF41Arry[1] );
			}
			else if ( pF41Arry[0] != NULLP ) 
			{
				pF41Arry[2] = GetGB28Afn04F41NextArray( pF41Arry[0] );
			}
			else
			{
				pF41Arry[2] = GetGB28Afn04F41FirstArray( pF41 );
			}
			CHECKPTR( pF41Arry[2], FALSE );
			if ( !grp_PKTmParaRead( byGrpNo, BIT21, (DWORD*)plVaule) )
			{
				pF41Arry[2]->byPerNo = 0;
				break;
			}
			pF41Arry[2]->byPerNo = (BYTE)plVaule[0];
			pF41Arry2 = (GB28_DATA_AFN04_F41_ARRAY2*)&pF41Arry[2]->_byArray2StartAddr;
			for ( byI=0; byI<8; ++byI )
			{
				if ( pF41Arry[2]->byPerNo&(1<<byI) ) 
				{//时段(byI+1)
					(*pdwFlag) = (1<<(byI+22));
					if ( !grp_PKTmParaRead( byGrpNo, (*pdwFlag), (DWORD*)plVaule) )
					{
						pF41Arry[2]->byPerNo &= ~(1<<byI);
						continue;
					}
					GB28_DT02ToLong( &pF41Arry2->dtGKConstant, &plVaule[0], td, M_1 );//1w
					++pF41Arry2;
				}
			}
		}		
		break;
	}

	return TRUE;
}
#endif//#if(MFK_EK || MFK_PK)

BOOL GB28A04F65ToFKTaskCfg( GB28_DATA_AFN04_F65 *pF65, TTkGBCfg *pCfg, TRANS_DIR td )
{
	GB28_DATA_AFN04_F65_ARRAY *pArry;
	DWORD byI;
	CHECKPTR( pF65, FALSE );
	CHECKPTR( pCfg, FALSE );
	switch( td ) 
	{
	case TD12:
		if ( pF65->byDUIDCnt > MAX_GBTASK_DINUM ) 
		{
			return FALSE;
		}
		pCfg->byDataNum = pF65->byDUIDCnt;
		if ( !GB28_DT01ToTime( &pF65->dtSendPt, &pCfg->BaseTime, td ) )
		{
			return FALSE;
		}
		pCfg->byFre_Up = pF65->byCurveR;
		pCfg->Interval_Up.byTime = (BYTE)(pF65->byCycle&0x3F);
		if (pCfg->Interval_Up.byTime==0)
		{
			pCfg->Interval_Up.byTime = 1;
		}
		pCfg->Interval_Up.byUnit = (pF65->byCycle&0xE0)>>6;
		if ( (pCfg->Interval_Up.byUnit==3)//月
			&&(pCfg->Interval_Up.byTime>12)//多于1年,没有历史数据
			)
		{
			return FALSE;
		}
		pArry = (GB28_DATA_AFN04_F65_ARRAY*)&pF65->_byArrayStartAddr;
		for ( byI=0; byI<pCfg->byDataNum; ++byI )
		{
			pCfg->Cfg2[byI].wDA = MW( pArry[byI].dataUnitID.byDA2, pArry[byI].dataUnitID.byDA1 );
			pCfg->Cfg2[byI].wDT = MW( pArry[byI].dataUnitID.byDT2, pArry[byI].dataUnitID.byDT1 );
		}		
		break;
	case TD21:
		if ( pCfg->byDataNum > MAX_GBTASK_DINUM ) 
		{ 
			pF65->byDUIDCnt = 0;
			return FALSE;
		}
		pF65->byDUIDCnt = pCfg->byDataNum;

		pF65->byCurveR = pCfg->byFre_Up;
		pF65->byCycle = (BYTE)(pCfg->Interval_Up.byTime&0x3F);
		pF65->byCycle |= (BYTE)((pCfg->Interval_Up.byUnit<<6)&0xE0);
		pArry = (GB28_DATA_AFN04_F65_ARRAY*)&pF65->_byArrayStartAddr;
		for ( byI=0; byI<pCfg->byDataNum; ++byI )
		{
			pArry[byI].dataUnitID.byDA1 = LOBYTE(pCfg->Cfg2[byI].wDA);
			pArry[byI].dataUnitID.byDA2 = HIBYTE(pCfg->Cfg2[byI].wDA);
			pArry[byI].dataUnitID.byDT1 = LOBYTE(pCfg->Cfg2[byI].wDT);
			pArry[byI].dataUnitID.byDT2 = HIBYTE(pCfg->Cfg2[byI].wDT);
		}
		if ( !GB28_DT01ToTime( &pF65->dtSendPt, &pCfg->BaseTime, td ) )
		{
			return FALSE;
		}
		break;
	}
	return TRUE;
}

BOOL Afn04pnIsValid( Fn_TYPE ft, WORD pn )
{
	if ( (ft>=FT_F25&&ft<=FT_F31)
#if(MAX_CAP_NUM)
		||(ft>=FT_F73&&ft<=FT_F76)
#endif//#if(MAX_CAP_NUM)
#if(MUSER == MAR_SHAN_DONG)
		||(ft==FT_F88)
#endif
		)
	{//测量点
		return ((pn<MAX_MP_NUM)&&(pn>=MP_STARTNO)); //mp_IsValid( pn );
	}
	else if ( ft==FT_F33
#if(MFK_EK || MFK_PK)
		||(ft>=FT_F41&&ft<=FT_F48)
#endif//#if(MFK_EK || MFK_PK)
		) 
	{//总加组
		return ((pn<=MAX_GRP_NUM)&&(pn>=1));//grp_IsValid( pn );
	}
#if(MFK_EK || MFK_PK)
	else if ( ft==FT_F49 )
	{//控制轮次
		return (pn<=8);
	}
#endif//#if(MFK_EK || MFK_PK)
	else if ( ft==FT_F65||ft==FT_F66 )
	{//1、2类任务号, 设置、新增，不用判断 
		return TRUE;
	}
	else if ( ft== FT_F67 )
		return task_IsValid( FKTK_CLASS1, (BYTE)pn );
	else if ( ft== FT_F68)
		return task_IsValid( FKTK_CLASS2, (BYTE)pn );
	else if (ft>=FT_F81&&ft<=FT_F82)
	{//直流模拟量点号
		return (sys_GetAnalogValid() & ( 1<<(BYTE)(pn-1) ));
	}
	return pn==0; //p0
}

BOOL GB28A04F21ToEkTM( GB28_DATA_AFN04_F21 *pF21, TEkTM *pCfg, TRANS_DIR td )
{
	DWORD byI;
	CHECKPTR( pF21, FALSE );
	CHECKPTR( pCfg, FALSE );
	switch( td ) 
	{
	case TD12:
		pCfg->byFvNum = pF21->byFLCnt;
		for(byI=0;byI<48;byI++)
		{
			pCfg->Type_TM[byI] = pF21->byFLPeriod[byI];
		}
		break;
	case TD21:
		pF21->byFLCnt = pCfg->byFvNum;
		for(byI=0;byI<48;byI++)
		{
			pF21->byFLPeriod[byI] = pCfg->Type_TM[byI];
		}
		break;
	}
	return TRUE;
}
#endif //#if(MD_GB2008==YES)