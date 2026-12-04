///////////////////////////////////////////////////////////////
//	文 件 名 :mpGDWPara.c
//	文件功能 :国网规约
//	作    者 : jiangjy
//	创建时间 : 2015年4月3日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008)
extern BOOL ClearRouterID698(void);
extern void FreshIDPara(BOOL bThisTime);

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_GDWCfgCurvFrzFn
//	函数功能 : 配置曲线冻结参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				BYTE byFn,
//				BYTE byPara
///////////////////////////////////////////////////////////////
BOOL mp_GDWCfgCurvFrzFn(WORD wMPNo,BYTE byFn,BYTE byPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI;

	if(NULLP == pCfgEx)
		return FALSE;
	if(byFn == 0)
	{//F81~F95 F105~F110 F145~F148		
		for(byI=81;byI<96;byI++)	
		{
			pCfgEx->FnCurvTab[byI-81]	= byI;
			pCfgEx->FnCurvFrz[byI-81]	= byPara;
		}
		for(byI=105;byI<111;byI++)	
		{
			pCfgEx->FnCurvTab[byI-105+16]	= byI;
			pCfgEx->FnCurvFrz[byI-105+16]	= byPara;
		}
		for(byI=145;byI<149;byI++)	
		{
			pCfgEx->FnCurvTab[byI-145+22]	= byI;
			pCfgEx->FnCurvFrz[byI-145+22]	= byPara;
		}
	}
	else
	{
		for(byI=0;byI<50;byI++)	
		{
			if(pCfgEx->FnCurvTab[byI] == byFn)
			{
				pCfgEx->FnCurvFrz[byI]	= byPara;
				break;
			}
		}
		if(byI >= 50)
		{
			for(byI=0;byI<50;byI++)	
			{
				if(pCfgEx->FnCurvTab[byI] == 0)
				{
					pCfgEx->FnCurvTab[byI]	= byFn;
					pCfgEx->FnCurvFrz[byI]	= byPara;
					break;
				}
			}
		}
	}
	FreshPara(FLAG_MP_GDW);
	return TRUE;
}


BYTE mp_GDWGetFrzInterval(WORD wMPNo)
{//获得曲线数据的冻结间隔
#if FUNC_CURDENSITY
TMP *pMP=pGetMP((BYTE)wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI,byInterval=15;

	if((NULLP == pMP) || (NULLP == pCfgEx))
		return 15;
	for(byI=0;byI<50;byI++)
	{
		if(pCfgEx->FnCurvTab[byI])
		{
			if(pCfgEx->FnCurvFrz[byI] == 0xFF)
			{//1分钟冻结
				byInterval	= 1;
				break;
			}
			else if(pCfgEx->FnCurvFrz[byI] == 0xFE)
			{//5分钟冻结
				byInterval = 5;
			}
			else if(pCfgEx->FnCurvFrz[byI] == 0x7F)
			{//默认
				if(pMP->byType == MP_SAMPLE)
				{
					byInterval	= 1;
					break;
				}
			}
		}
	}
	if(byInterval == 1)
	{//非交采最多可以设置为5分钟
		if(pMP->byType != MP_SAMPLE)
			return 5;
	}
	return byInterval;
#else
	return 15;
#endif
}

BYTE mp_GDWGetFnFrzInterval(WORD wMPNo,BYTE byFn)	
{
#if FUNC_METEREVENT
TMP *pMP=pGetMP((BYTE)wMPNo);
BYTE byI,byInterval=15;

	if(NULLP == pMP)
		return 15;
	for(byI=0;byI<50;byI++)
	{
		if(pMP->FnCurvTab[byI] == byFn)
		{
			if(pMP->FnCurvFrz[byI] == 0xFF)
			{//1分钟冻结
				byInterval	= 1;
			}
			else if(pMP->FnCurvFrz[byI] == 0xFE)
			{//5分钟冻结
				byInterval = 5;
			}
			else if(pMP->FnCurvFrz[byI] == 0x7F)
			{//默认
				//.if(pMP->byType == MP_SAMPLE)
				{
					byInterval	= 1;
				}
			}
			break;
		}
	}
	if(byInterval == 1)
	{//非交采最多可以设置为5分钟
		if(pMP->byType != MP_SAMPLE)
			return 5;
	}
	return byInterval;
#else
	return 15;
#endif	
}

BYTE mp_GDWGetFnFrzDen(WORD wMPNo,BYTE byFn)	
{//获得冻结密度
#if FUNC_CURDENSITY
TMP *pMP=pGetMP((BYTE)wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI;

	if((NULLP == pMP) || (NULLP == pCfgEx))
		return 1;
	for(byI=0;byI<50;byI++)
	{
		if(pCfgEx->FnCurvTab[byI] == byFn)
		{
			switch(pCfgEx->FnCurvFrz[byI])
			{
			case 1:
			case 2:
			case 3:
			case 0xFE:
			case 0xFF:
				return pCfgEx->FnCurvFrz[byI];
			default:
				return 1;
			}
		}
	}
	return 1;
#else
	return 1;
#endif	
}

BYTE mp_GDWGetFrzFnNum(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI,byNum=0;

	if((NULLP == pMP)||(wMPNo == 0))
		return 0;
	if(NULLP == pCfgEx)
		return 0;
	for(byI=0;byI<50;byI++)	
	{
		if(pCfgEx->FnCurvTab[byI] && (pCfgEx->FnCurvFrz[byI] != 127))
		{
			byNum++;
		}
	}
	return byNum;
}

BOOL mp_GDWGetNoFrzFn(WORD wMPNo,BYTE byNo,BYTE *pbyFn,BYTE *pbyFrz)
{//byNo从1开始
TMP *pMP=pGetMP(wMPNo);
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI,byNum=0;

	if((NULLP == pMP)||(wMPNo == 0))
		return FALSE;
	if(NULLP == pCfgEx)
		return FALSE;
	for(byI=0;byI<50;byI++)	
	{
		if(pCfgEx->FnCurvTab[byI] && (pCfgEx->FnCurvFrz[byI] != 127))
		{
			byNum++;
			if(byNo == byNum)
			{
				*pbyFn	= pCfgEx->FnCurvTab[byI];
				*pbyFrz	= pCfgEx->FnCurvFrz[byI];
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL mp_GDWSetMeterType(WORD wMPNo,BYTE byType)
{
TMP *pMP=pGetMP(wMPNo);

	if((NULLP == pMP)||(wMPNo == 0))
		return FALSE;
	if(pMP->byValid == FALSE)
		return FALSE;
	pMP->Cfg.Met.byMeterLevel	= byType;
	FreshPara(FLAG_MP_GDW);
	return TRUE;
}

BOOL mp_GDWGetMeterType(WORD wMPNo,BYTE *pbyType)
{
TMP *pMP=pGetMP(wMPNo);

	if((NULLP == pMP)||(wMPNo == 0))
		return FALSE;
	*pbyType	= pMP->Cfg.Met.byMeterLevel;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_GDWDelMeter
//	函数功能 : 删除指定端口下所有电表
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : BYTE byPortNo
///////////////////////////////////////////////////////////////
BOOL mp_GDWDelMeter(BYTE byPortNo)
{
WORD wNo,wMPNo;
TSysCfg *pSysCfg=&gSysCfg;
TMP *pMP;

	if( byPortNo == 31) 
	{//载波口
		byPortNo	= PORT_ZB;
	}
	else
	{//485口
		byPortNo	-= PORT_GB2008_4851;	
		byPortNo	+= 1;
	}
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP	= pGetMP(wNo);
		if(pMP->byType != MP_METER)
			continue;
		if(byPortNo == pMP->Cfg.Met.byPortNo )
		{
			sys_DelMP(wMPNo);
		}
	}
	//同步路由节点信息
#if(MT_MODULE == MT_DF6203_JZQ)
	if(byPortNo	== PORT_ZB)
		FreshIDPara(0);
#endif
	FreshPara(FLAG_MP_GDW);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_GDWBaseCfgWrite
//	函数功能 : 测量点基本配置参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月3日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				WORD wFlag,BIT0--电压互感器倍率，BIT1--电流互感器倍率,
//			BIT2--额定电压(0.01V),BIT3--额定电流(0.001A),BIT4--额定负荷(0.1w)
//			BIT5--电源接线模式（0x33--三相三线，0x34--三相四线，0--备用， 0xN1-单相,N: 代表接线方式：0-不确定、1-A、2-B、3-C）
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL mp_GDWBaseCfgWrite(WORD wMPNo,WORD wFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
DWORD dwTmp,dwPTOld,dwCTOld;
BOOL bPTCTChange=FALSE;
DWORD Para[3];
BYTE byI=0;

	if(NULLP == pCfgEx)
		return FALSE;
	if(wFlag & BIT0)
	{
		dwTmp	= pPara[byI++];
		if((WORD)dwTmp != pCfgEx->wPT)
			bPTCTChange = TRUE;
		dwPTOld = pCfgEx->wPT;
		pCfgEx->wPT	= (WORD)dwTmp;
	}
	if(wFlag & BIT1)
	{
		dwTmp	= pPara[byI++];
		if((WORD)dwTmp != pGetMP(wMPNo)->wCT)
			bPTCTChange = 1;
		dwCTOld = pGetMP(wMPNo)->wCT;
		pGetMP(wMPNo)->wCT	= (WORD)dwTmp;
	}
	if(wFlag & BIT2)
	{
		pCfgEx->wV_Rated	= (WORD)pPara[byI++];
	}
	if (wFlag & BIT3)
	{
		pCfgEx->dwI_Rated_CON = (WORD)pPara[byI++];
	}
	if (wFlag & BIT4)
	{
		pCfgEx->dwW_Rated	= pPara[byI++];
	}
	if(wFlag & BIT5)
	{
		pCfgEx->byConnectMode	= (BYTE)pPara[byI++];
	}
	if ( bPTCTChange )
	{
		Para[0]	= indw(MREG_Y2KSECS);
		Para[1]	= wMPNo;
		Para[2]	= BIT4;
		WriteEvent(8,ON,Para,3);
	}
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_MP_GDW);
	return TRUE;
}

BOOL mp_GDWBaseCfgRead(WORD wMPNo,WORD wFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI=0;

	if(NULLP == pCfgEx)
		return FALSE;
	if(wFlag & BIT0)
	{
		pPara[byI++]	= pCfgEx->wPT;		
	}
	if(wFlag & BIT1)
	{
		pPara[byI++]	= pGetMP(wMPNo)->wCT;
	}
	if(wFlag & BIT2)
	{
		pPara[byI++]	= pCfgEx->wV_Rated;
	}
	if (wFlag & BIT3)
	{
		 pPara[byI++]	= pCfgEx->dwI_Rated_CON;
	}
	if (wFlag & BIT4)
	{
		pPara[byI++]	= pCfgEx->dwW_Rated;
	}
	if(wFlag & BIT5)
	{
		pPara[byI++]	= pCfgEx->byConnectMode;
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_GDWCfgThreshHold
//	函数功能 : 配置测量点限值参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月4日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				DWORD dwFlag,BIT0--电压合格上限(0.01V)，BIT1--电压合格下限(0.01V)
//				BIT2--电压断相门限(0.01V)，BIT3--过压门限(0.01V)
//				BIT4--过压越限持续时间(min)BIT5 过压越限恢复系数(0.01%)
//				BIT6--欠压门限(0.01V) BIT7--欠压越限持续时间(min)BIT8--欠压越限恢复系数(0.01%)
//				BIT9--过流门限(0.001A) BIT10--过流越限持续时间(min) BIT11--过流越限恢复系数(0.01%)
//				BIT12--额定电流门限（0.001A) BIT13--超额定越限持续时间(min),BIT14--超额定越限恢复系数(0.01%)
//				BIT15--零序电流门限(0.001A)BIT16--超零序越限持续时间(min) BIT17--超零序越限恢复系数(0.01%)
//				BIT18--视在功率上上限(0.1w)，BIT19--视在功率上上限越限持续时间(min)BIT20--视在功率上上限越限恢复系数(0.01%)
//				BIT21--视在功率上限(0.1w),BIT22--视在功率上限越限持续时间(min)BIT23--视在功率上限越限恢复系数(0.01%)
//				BIT24--三相电压不平衡限值(0.01%)，
//				BIT27--三相电流不平衡限值(0.01%)
//				BIT30--连续失压时间限值(分),
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL mp_GDWCfgThreshHold(WORD wMPNo,DWORD dwFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI=0;

	if(NULLP == pCfgEx)
		return FALSE;
	if(dwFlag & BIT0)
		pCfgEx->wV_MaxHg= (WORD)pPara[byI++];
	if(dwFlag & BIT1)
		pCfgEx->wV_MinHg= (WORD)pPara[byI++];
	if(dwFlag & BIT2)
		pCfgEx->wV_DXOn	= (WORD)pPara[byI++];
	if(dwFlag & BIT3)
		pCfgEx->wV_Over	= (WORD)pPara[byI++];
	if(dwFlag & BIT4)
		pCfgEx->byVOver_Min = (BYTE)pPara[byI];			
	if(dwFlag & BIT5)
		pCfgEx->wVOver_ResPer = (WORD)pPara[byI++];	
	if(dwFlag & BIT6)
		pCfgEx->wV_Lack	= (WORD)pPara[byI++];
	if(dwFlag & BIT7)
		pCfgEx->byVLack_Min = (BYTE)(pPara[byI++]);			
	if(dwFlag & BIT8)
		pCfgEx->wVLack_ResPer = (WORD)(pPara[byI++]);		
	if(dwFlag & BIT9)
		pCfgEx->wI_Over	= (WORD)pPara[byI++];
	if(dwFlag & BIT10)
		pCfgEx->byIOver2_Min = (BYTE)(pPara[byI]);			
	if(dwFlag & BIT11)
		pCfgEx->wIOver2_ResPer = (WORD)(pPara[byI++]);		
	if(dwFlag & BIT12)
		pCfgEx->wI_Rated	= (WORD)pPara[byI++];
	if(dwFlag & BIT13)
		pCfgEx->byIOver_Min = (BYTE)(pPara[byI++]);			
	if(dwFlag & BIT14)
		pCfgEx->wIOver_ResPer = (WORD)(pPara[byI++]);		
	if(dwFlag & BIT15)
		pCfgEx->wI_MaxPhase0	= (WORD)pPara[byI++];
	if(dwFlag & BIT16)
		pCfgEx->byI0Over_Min = (BYTE)(pPara[byI]);			
	if(dwFlag & BIT17)
		pCfgEx->wI0Over_ResPer = (WORD)(pPara[byI++]);		
	if(dwFlag & BIT18)
		pCfgEx->nPowerApparent_Max	= (long)pPara[byI++];
	if(dwFlag & BIT19)
		pCfgEx->byPAppOver2_Min = (BYTE)(pPara[byI++]);		
	if(dwFlag & BIT20)
		pCfgEx->wPAppOver2_ResPer = (WORD)(pPara[byI++]);	
	if(dwFlag & BIT21)
		pCfgEx->nPowerApparent_Rated	= (int)pPara[byI++];
	if(dwFlag & BIT22)
		pCfgEx->byPAppOver_Min = (BYTE)(pPara[byI++]);		
	if(dwFlag & BIT23)
		pCfgEx->wPAppOver_ResPer = (WORD)(pPara[byI++]);	
	if(dwFlag & BIT24)
		pCfgEx->wPer_VUnbalOn	= (WORD)pPara[byI++];
	if(dwFlag & BIT25)
		pCfgEx->byVUnbal_Min = (BYTE)(pPara[byI++]);			
	if(dwFlag & BIT26)
		pCfgEx->wVUnbal_ResPer = (WORD)(pPara[byI++]);		
	if(dwFlag & BIT27)
		pCfgEx->wPer_IUnbalOn	= (WORD)pPara[byI++];
	if(dwFlag & BIT28)
		pCfgEx->byIUnbal_Min = (BYTE)(pPara[byI++]);			
	if(dwFlag & BIT29)
		pCfgEx->wIUnbal_ResPer = (WORD)(pPara[byI++]);		
	if(dwFlag & BIT30)
		pCfgEx->byMin_Sy	= (BYTE)pPara[byI++];

	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_MP_GDW);
	return TRUE;
}

BOOL mp_GDWGetThreshHold(WORD wMPNo,DWORD dwFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI=0;

	if(NULLP == pCfgEx)
		return FALSE;
	if(dwFlag & BIT0)
		pPara[byI++]	= pCfgEx->wV_MaxHg;
	if(dwFlag & BIT1)
		pPara[byI++]	= pCfgEx->wV_MinHg;
	if(dwFlag & BIT2)
		pPara[byI++]	= pCfgEx->wV_DXOn;
	if(dwFlag & BIT3)
		pPara[byI++]	= pCfgEx->wV_Over;
	if(dwFlag & BIT4)
		pPara[byI++]	= pCfgEx->byVOver_Min;			
	if(dwFlag & BIT5)
		pPara[byI++]	= pCfgEx->wVOver_ResPer;	
	if(dwFlag & BIT6)
		pPara[byI++]	= pCfgEx->wV_Lack;
	if(dwFlag & BIT7)
		pPara[byI++]	= pCfgEx->byVLack_Min;			
	if(dwFlag & BIT8)
		pPara[byI++]	= pCfgEx->wVLack_ResPer;		
	if(dwFlag & BIT9)
		pPara[byI++]	= pCfgEx->wI_Over;
	if(dwFlag & BIT10)
		pPara[byI++]	= pCfgEx->byIOver2_Min;			
	if(dwFlag & BIT11)
		pPara[byI++]	= pCfgEx->wIOver2_ResPer;		
	if(dwFlag & BIT12)
		pPara[byI++]	= pCfgEx->wI_Rated;
	if(dwFlag & BIT13)
		pPara[byI++]	= pCfgEx->byIOver_Min;			
	if(dwFlag & BIT14)
		pPara[byI++]	= pCfgEx->wIOver_ResPer;		
	if(dwFlag & BIT15)
		pPara[byI++]	= pCfgEx->wI_MaxPhase0;
	if(dwFlag & BIT16)
		pPara[byI++]	= pCfgEx->byI0Over_Min;			
	if(dwFlag & BIT17)
		pPara[byI++]	= pCfgEx->wI0Over_ResPer;		
	if(dwFlag & BIT18)
		pPara[byI++]	= pCfgEx->nPowerApparent_Max;
	if(dwFlag & BIT19)
		pPara[byI++]	= pCfgEx->byPAppOver2_Min;		
	if(dwFlag & BIT20)
		pPara[byI++]	= pCfgEx->wPAppOver2_ResPer;	
	if(dwFlag & BIT21)
		pPara[byI++]	= pCfgEx->nPowerApparent_Rated;
	if(dwFlag & BIT22)
		pPara[byI++]	= pCfgEx->byPAppOver_Min;		
	if(dwFlag & BIT23)
		pPara[byI++]	= pCfgEx->wPAppOver_ResPer;	
	if(dwFlag & BIT24)
		pPara[byI++]	= pCfgEx->wPer_VUnbalOn;
	if(dwFlag & BIT25)
		pPara[byI++]	= pCfgEx->byVUnbal_Min;			
	if(dwFlag & BIT26)
		pPara[byI++]	= pCfgEx->wVUnbal_ResPer;		
	if(dwFlag & BIT27)
		pPara[byI++]	= pCfgEx->wPer_IUnbalOn;
	if(dwFlag & BIT28)
		pPara[byI++]	= pCfgEx->byIUnbal_Min;			
	if(dwFlag & BIT29)
		pPara[byI++]	= pCfgEx->wIUnbal_ResPer;		
	if(dwFlag & BIT30)
		pPara[byI++]	= pCfgEx->byMin_Sy;

	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : mp_GDWExCfgWrite
//	函数功能 : 扩充配置参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月4日
//	返 回 值 : BOOL
//	参数说明 : WORD wMPNo,
//				DWORD dwFlag,BIT0~BIT11--A相电阻R(0.001Ω)、电抗X(0.001Ω)、电导G(0.001S)、电纳B(0.001S)
//					   B相电阻R(0.001Ω)、电抗X(0.001Ω)、电导G(0.001S)、电纳B(0.001S)
//				       C相电阻R(0.001Ω)、电抗X(0.001Ω)、电导G(0.001S)、电纳B(0.001S)
//				BIT12--功率因素分段限值1(0.01%)，BIT13--功率因素分段限值2(0.01%)
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL mp_GDWExCfgWrite(WORD wMPNo,DWORD dwFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI=0,byJ;

	if(NULLP == pCfgEx)
		return FALSE;
	for(byJ=0;byJ<12;byJ++)
	{
		if(dwFlag & (1<<byJ))
			pCfgEx->wTT[byJ]	= (WORD)pPara[byI++];
	}
	if(dwFlag & BIT12)
		pCfgEx->wPer_Factor1	= (WORD)pPara[byI++];
	if(dwFlag & BIT13)
		pCfgEx->wPer_Factor2	= (WORD)pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_MP_GDW);
	return TRUE;
}

BOOL mp_GDWExCfgRead(WORD wMPNo,DWORD dwFlag,DWORD *pPara)
{
TMutiMetCfgEx *pCfgEx=pGetMetCfgEx(wMPNo);
BYTE byI=0,byJ;

	if(NULLP == pCfgEx)
		return FALSE;
	for(byJ=0;byJ<12;byJ++)
	{
		if(dwFlag & (1<<byJ))
			pPara[byI++]	= pCfgEx->wTT[byJ];
	}
	if(dwFlag & BIT12)
		pPara[byI++]	= pCfgEx->wPer_Factor1;
	if(dwFlag & BIT13)
		pPara[byI++]	= pCfgEx->wPer_Factor2;
	if(byI == 0)
		return FALSE;
	return TRUE;
}
#endif