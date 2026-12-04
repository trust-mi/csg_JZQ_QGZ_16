#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :ZbFlags.c
//	文件功能 : 抄表标志设置类
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
/*	历史记录： : 
wbw 2014.4.2 重复清数据标志，每次启动路由时清除，对重点表有影响
wbw 2014.4.28 重点用户默认抄读电压数据 (山东重点用户默认抄读F25)
wbw 2014.4.30 增加抄读停电事件
wbw 2014.5.5 山西F165抄读开端纽盒事件
zhj 2014.5.6 为安徽用户增加每月10日置开盖、开端钮盒、掉电记录抄读标志的功能
wbw 2014.5.6 除青海 重庆 江苏外其他执行默认配置抄读功能项(除主站F38 F39配置外)
             山西默认抄读F165抄读,不需要初始化配置
zhj 2014.5.20 修改ZBSetMPSFlag函数，抄表原因为6（周期抄重点表）时只置重点表标志
			  修改ZBSetMPSFlag函数，山东用户判断电表时间滞后一天时重复补抄日冻结
			  修改 ClearAllMPDataFlag函数，抄表原因为6（周期抄重点表）时不清数据有效标志
zhj 2014.5.29 山东用户CDEF类用户默认抄读项增加日期和时间
zhj 2014.8.20 电能表事件功能打开时置主动上报状态字抄读标志
zhj 2014.8.21 增加上电抄表时检查日冻结数据是否存在的功能，如存在测不再重复抄日冻结数据
zd  2015-10-08 多功能表增加对组合有功以及编程时间的采集
*/
#endif//////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "cgy.h"
#include "RouterDrv.h"

static BOOL ZBSetMPExSFlag(WORD wMPNo);
const BYTE DefaultF38F39[32]={0};
#if FUNC_POWERDWNCHK
///////////////////////////////////////////////////////////////
//	函 数 名 : ZBSetAllSFlag
//	函数功能 : 为所有载波表置抄读标志
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SetTDFlag(WORD wMPNo)
{
TSysCfg *pSysCfg = &gSysCfg;
WORD wCnt = pSysCfg->TdCJCfg.wMPCnt;
WORD wIndex = 0,j;
TMP *pMP=pGetMP(wMPNo);

	if(!IsValidMeter(pMP))
		return FALSE;
	if( (pSysCfg->TdCJCfg.byCJFlag & BIT0) == 0 )
		return FALSE;
	for(j=0;(j<6)&&(j<pSysCfg->TdCJCfg.wMPCnt+1);j++)	//wbw update 141024 比对数量为n+1
	{
		if(pSysCfg->TdCJCfg.wMPNo[j] 
			&& (pSysCfg->TdCJCfg.wMPNo[j] <= MAX_MP_NUM) 
			&& (wMPNo==pSysCfg->TdCJCfg.wMPNo[j]) )
		{
			SetSFlag(MSF_PWRLOS_TIMES, 0);
			return TRUE;
		}
	}
	return FALSE;
}

void ZBSetCJTDSFlag(void)
{
TGy *p=(TGy *)GethGy();
WORD wNo,wMPNum=p->wMPNum;
TMP *pMP;	

	p->pDI	=	p->apDI;
	for(wNo=0;wNo<wMPNum;wNo++,p->pDI++)
	{//对已经抄读结束的电表，不再抄读历史日冻结	
		pMP	= pGetMP(p->pDI->wMPNo);
		if(NULLP == pMP)
			continue;
		SetTDFlag(p->pDI->wMPNo);
	}
	p->pDI=p->apDI;
}
#endif

BOOL IsNeedCJCurv(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);

	if(!IsValidMeter(pMP))
		return FALSE;
	if(IsVipMP(wMPNo))
		return TRUE;
#if(MUSER == MAR_HU_NAN)
	//湖南三相用户
	if((pMP->Cfg.Met.byUserType>>4)==3)
		return TRUE;
	if((((pMP->Cfg.Met.byUserType>>4)==4)||((pMP->Cfg.Met.byUserType>>4)==5)) 
		&& ((pMP->Cfg.Met.byUserType&0x0F)==2))
		return TRUE;
#endif
	return FALSE;
}

void ZBSetAllSFlag(BYTE byCJType)
{
TGy *p=(TGy *)GethGy();
TRouter *pRouter=GetRouterApp();
WORD wNo,wMPNum=p->wMPNum;
DWORD dwTmp,dwRound;
TMP *pMP;	
TPort *pPort=(TPort *)GethPort();

	p->pDI	=	p->apDI;
	for(wNo=0;wNo<wMPNum;wNo++,p->pDI++)
	{//对已经抄读结束的电表，不再抄读历史日冻结	
		if(byCJType & BIT1)
		{
			pMP	= pGetMP(p->pDI->wMPNo);
			if(NULLP == pMP)
				continue;
			if(!IsDlt645_07(pMP->Cfg.Met.wDrvID))
			{//97规约
				if((pRouter->RealCJFlag[(p->pDI->wMPNo-MP_STARTNO)/8] & (1<<((p->pDI->wMPNo-MP_STARTNO)&0x07))) == 0)
				{
					ZBSetMPSFlag(p->pDI->wMPNo,BIT0);
					pRouter->RealCJFlag[(p->pDI->wMPNo-MP_STARTNO)/8] |= (1<<((p->pDI->wMPNo-MP_STARTNO)&0x07));
			#if(MUSER==MAR_HU_NAN)//湖南表97特殊规约有日冻结
					SetSFlag(MSF_DAP,0);
			#endif
				}			
			}
			else if(!mpDayFrzReqOver(pPort->byPhyNo,p->pDI->wMPNo,&dwTmp,&dwRound))
				ZBSetMPSFlag(p->pDI->wMPNo,BIT1);
			//重点用户的实时数据也抄读
			if(IsNeedCJCurv(p->pDI->wMPNo))
			{
				if((pRouter->RealCJFlag[(p->pDI->wMPNo-MP_STARTNO)/8] & (1<<((p->pDI->wMPNo-MP_STARTNO)&0x07))) == 0)
				{
					ZBSetMPExSFlag(p->pDI->wMPNo); //zhj 2015.3.30 重点表在此处置扩展实时数据标志(在SetCJMPRealFlag中无效)
					ZBSetMPSFlag(p->pDI->wMPNo,BIT0);
					pRouter->RealCJFlag[(p->pDI->wMPNo-MP_STARTNO)/8] |= (1<<((p->pDI->wMPNo-MP_STARTNO)&0x07));
				}	
			}
		}
		if(byCJType & BIT0)
		{
			ZBSetMPSFlag(p->pDI->wMPNo,BIT0);
	#if(FUNC_METEREVENT && (MUSER!=MAR_ZHE_JIANG)) //电表事件主动上报	zhj 2014.8.20
			if(DB_GetEventClass(p->pDI->wMPNo,1)
				||DB_GetEventClass(p->pDI->wMPNo,2)
				||DB_GetEventClass(p->pDI->wMPNo,3))
				SetSFlag(MSF_STS_ZDSB,0);
	#endif
		}
		else if(byCJType & BIT3)//循环抄表
			ZBSetMPSFlag(p->pDI->wMPNo,BIT3);
	}
	p->pDI=p->apDI;
}

void SetReCjAllZBDataFlag(void)
{//设置重新采集载波数据标识
TRouter *p=GetRouterApp();

	p->dwOldReCjTime	= 0;
	p->dwCurvCJFlag		= 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : *pGet04F38Cfg
//	函数功能 : 取1类数据配置F38参数区指针
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : BYTE
//	参数说明 : BYTE byBig,BYTE bySmall
///////////////////////////////////////////////////////////////
BYTE *pGet04F38Cfg(BYTE byBig,BYTE bySmall)
{
#if(MD_GB2008)
TSysCfgEx *pSysCfgEx=&gSysCfgEx;

	if(bySmall<16)
	{
	    return &pSysCfgEx->byArray1[byBig][bySmall][2];
	}
#endif
	return DefaultF38F39;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : *pGet04F39Cfg
//	函数功能 : 取2类数据配置F39参数区指针
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : BYTE
//	参数说明 : BYTE byBig,BYTE bySmall
///////////////////////////////////////////////////////////////
BYTE *pGet04F39Cfg(BYTE byBig,BYTE bySmall)
{
#if(MD_GB2008)
TSysCfgEx *pSysCfgEx=&gSysCfgEx;

	if(bySmall<16)
	{
		return &pSysCfgEx->byArray2[byBig][bySmall][2];
	}
#endif
	return DefaultF38F39;
}

BOOL IsEnabledFn(BYTE byFn, BYTE *pCfg)
{
BYTE byByteNo,byBitNo;

	byByteNo= (byFn-1) / 8;
	byBitNo = (byFn-1) % 8;
	return (pCfg[byByteNo] & (1<<byBitNo));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsMetFrzVip
//	函数功能 : 是否由电表冻结重点表数据(小时曲线)
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年3月19日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL IsMetFrzVip(void)
{
TSysCfg *pSys=&gSysCfg;

	return (pSys->byRouter&BIT2);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ZBSetSFlag_F
//	函数功能 : 公变考核(F类)测量点置抄读标志
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : void
//	参数说明 : BYTE byTypeFlag BIT0- 实时数据抄读标识 BIT1-冻结数据抄读标识
///////////////////////////////////////////////////////////////
void ZBSetSFlag_F(BYTE byTypeFlag)
{
TGy *p=(TGy *)GethGy();
TMP *pMP=pGetMP(p->pDI->wMPNo);
BYTE *pBuf;
	
	if(byTypeFlag & BIT0)
	{//检查1类数据配置
		pBuf = pGet04F38Cfg(6,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F38配置为空(取缺省方案)
		if(IsNullBuf(pBuf,31))
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_AR,0);
			SetSFlag(MSF_RP,0);
			SetSFlag(MSF_RR,0);
			SetSFlag(MSF_P,0);
			SetSFlag(MSF_PE,0);
			SetSFlag(MSF_V,0);
			SetSFlag(MSF_I,0);
	#if(MUSER == MAR_HU_NAN)	// zhj  2014.10.27
			SetSFlag(MSF_DX_CNT,0);
			SetSFlag(MSF_DXA_CNT,0);
			SetSFlag(MSF_DXB_CNT,0);
			SetSFlag(MSF_DXC_CNT,0);
			SetSFlag(MSF_DX_TIME,0);
			SetSFlag(MSF_DXA_TIME,0);
			SetSFlag(MSF_DXB_TIME,0);
			SetSFlag(MSF_DXC_TIME,0);
			SetSFlag(MSF_DX_STIME,0);
			SetSFlag(MSF_DXA_STIME,0);
			SetSFlag(MSF_DXB_STIME,0);
			SetSFlag(MSF_DXC_STIME,0);
			SetSFlag(MSF_DX_ETIME,0);
			SetSFlag(MSF_DXA_ETIME,0);
			SetSFlag(MSF_DXB_ETIME,0);
			SetSFlag(MSF_DXC_ETIME,0);			
	#endif
		}
		else //按F38置标志
		{
			if(IsEnabledFn(F25,pBuf))
			{
				SetSFlag(MSF_P,0);
				SetSFlag(MSF_P0,0);
				SetSFlag(MSF_PA,0);
				SetSFlag(MSF_PB,0);
				SetSFlag(MSF_PC,0);
				SetSFlag(MSF_PE,0);
				SetSFlag(MSF_PE0,0);
				SetSFlag(MSF_PEA,0);
				SetSFlag(MSF_PEB,0);
				SetSFlag(MSF_PEC,0);
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VA,0);
				SetSFlag(MSF_VB,0);
				SetSFlag(MSF_VC,0);
				SetSFlag(MSF_I,0);
				SetSFlag(MSF_IA,0);
				SetSFlag(MSF_IB,0);
				SetSFlag(MSF_IC,0);
			}
	#if(MUSER==MAR_HU_NAN)
			if(IsEnabledFn(F26,pBuf))
			{
				SetSFlag(MSF_DX_TIME,0);
				SetSFlag(MSF_DXA_TIME,0);
				SetSFlag(MSF_DXB_TIME,0);
				SetSFlag(MSF_DXC_TIME,0);	
			}
	#endif
			if(IsEnabledFn(F27,pBuf))
			{
				SetSFlag(MSF_DATE,0);
				SetSFlag(MSF_TIME,0);
			}
			if(IsEnabledFn(F28,pBuf))
			{
				SetSFlag(MSF_METSTS,0);
			}
			if(IsEnabledFn(F33,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AP0,0);
					SetSFlag(MSF_AP1,0);
					SetSFlag(MSF_AP2,0);
				}
				else
	#endif
					SetSFlag(MSF_AP,0);
			}
			if(IsEnabledFn(F34,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AR0,0);
					SetSFlag(MSF_AR1,0);
					SetSFlag(MSF_AR2,0);
				}
				else
	#endif
					SetSFlag(MSF_AR,0);
			}
			if(IsEnabledFn(F129,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AP0,0);
					SetSFlag(MSF_AP1,0);
					SetSFlag(MSF_AP2,0);
				}
				else
	#endif
					SetSFlag(MSF_AP,0);
			}
			if(IsEnabledFn(F130,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_RP0,0);
					SetSFlag(MSF_RP1,0);
					SetSFlag(MSF_RP2,0);
				}
				else
	#endif
				SetSFlag(MSF_RP,0);
			}
			if(IsEnabledFn(F131,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AR0,0);
					SetSFlag(MSF_AR1,0);
					SetSFlag(MSF_AR2,0);
				}
				else
	#endif
					SetSFlag(MSF_AR,0);
			}
			if(IsEnabledFn(F132,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_RR0,0);
					SetSFlag(MSF_RR1,0);
					SetSFlag(MSF_RR2,0);
				}
				else
	#endif
					SetSFlag(MSF_RR,0);
			}
			if(IsEnabledFn(F165,pBuf))
			{
				SetSFlag(MSF_PRGM_TIMES,0);
				SetSFlag(MSF_LAST_PRGM, 0);
				SetSFlag(MSF_OPEN_TIMES,0);
				SetSFlag(MSF_OPEN_TIMES2,0);
			}
			if(IsEnabledFn(F166,pBuf))
			{
				SetSFlag(MSF_CLOCK_TIMES,0);
				SetSFlag(MSF_LAST_CLOCK, 0);
				SetSFlag(MSF_SEGPRGM_TIMES,0);
				SetSFlag(MSF_LAST_SEGPRGM, 0);
			}
		}
	}
	if(byTypeFlag & (BIT1 | BIT2))
	{//检查2类数据配置
		pBuf = pGet04F39Cfg(6,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F39配置为空(取缺省方案)
		if(IsNullBuf(pBuf,31))
		{
			SetSFlag(MSF_DAPTM,0);
			SetSFlag(MSF_DAP,0);
			SetSFlag(MSF_DAR,0);
			SetSFlag(MSF_DRP,0);
			SetSFlag(MSF_DRR,0);
		}
		else //按F39置标志
		{
			if(IsEnabledFn(F1,pBuf))
			{
				SetSFlag(MSF_DAPTM,0);
				SetSFlag(MSF_DAP,0);
			}
			if(IsEnabledFn(F2,pBuf))
				SetSFlag(MSF_DAR,0);			
			if(IsEnabledFn(F162,pBuf))
			{
				SetSFlag(MSF_DRP,0);
			}
			if(IsEnabledFn(F163,pBuf))
			{
				SetSFlag(MSF_DAR,0);
			}
			if(IsEnabledFn(F164,pBuf))
			{
				SetSFlag(MSF_DRR,0);
			}
			if(IsEnabledFn(F165,pBuf))
				SetSFlag(MSF_DR1,0);
			if(IsEnabledFn(F166,pBuf))
				SetSFlag(MSF_DR2,0);
			if(IsEnabledFn(F167,pBuf))
				SetSFlag(MSF_DR3,0);
			if(IsEnabledFn(F168,pBuf))
				SetSFlag(MSF_DR4,0);
			//.if(IsEnabledFn(F161,pBuf))
			SetSFlag(MSF_DAPTM,0);
			SetSFlag(MSF_DAP,0);
		}
	}
	if(byTypeFlag & BIT3)
	{
		pBuf = pGet04F39Cfg(6,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		if(IsEnabledFn(F89,pBuf)
			|| IsEnabledFn(F90,pBuf)
			|| IsEnabledFn(F91,pBuf))
		{
			SetSFlag(MSF_V,0);
		}
		if(IsEnabledFn(F92,pBuf)
			|| IsEnabledFn(F93,pBuf)
			|| IsEnabledFn(F94,pBuf))
		{
			SetSFlag(MSF_I,0);
		}
		if(IsEnabledFn(F95,pBuf))
		{
			SetSFlag(MSF_I0,0);
		}
		if(IsVipMP(p->pDI->wMPNo))
		{
			SetSFlag(MSF_P,0);
			SetSFlag(MSF_V,0);
			SetSFlag(MSF_VA,0);
		}
	}
	if(byTypeFlag & BIT4)
	{//月冻结数据抄读
		pBuf = pGet04F39Cfg(6,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F39配置为空(取缺省方案)
		if(!IsNullBuf(pBuf,31))
		{
			if(IsEnabledFn(F177,pBuf))
			{
				SetSFlag(MSF_MAP,0);
			}	
			if(IsEnabledFn(F178,pBuf))
			{
				SetSFlag(MSF_MRP,0);
			}	
			if(IsEnabledFn(F179,pBuf))
			{
				SetSFlag(MSF_MAR,0);
			}	
			if(IsEnabledFn(F180,pBuf))
			{
				SetSFlag(MSF_MRR,0);
			}
			if(IsEnabledFn(F181,pBuf))
			{
				SetSFlag(MSF_MR1,0);
			}	
			if(IsEnabledFn(F182,pBuf))
			{
				SetSFlag(MSF_MR2,0);
			}	
			if(IsEnabledFn(F183,pBuf))
			{
				SetSFlag(MSF_MR3,0);
			}	
			if(IsEnabledFn(F184,pBuf))
			{
				SetSFlag(MSF_MR4,0);
			}	
			if(IsEnabledFn(F193,pBuf))
			{
				SetSFlag(MSF_MXLAP,0);
			}	
			if(IsEnabledFn(F195,pBuf))
			{
				SetSFlag(MSF_MXLAR,0);
			}	
		}		
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ZBSetSFlag_E
//	函数功能 : 居民用户(E类)测量点置抄读标志 
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : void
//	参数说明 : BYTE byTypeFlag BIT0- 实时数据抄读标识 BIT1-冻结数据抄读标识
///////////////////////////////////////////////////////////////
void ZBSetSFlag_E(BYTE byTypeFlag)
{
TGy *p=(TGy *)GethGy();
TMP *pMP=pGetMP(p->pDI->wMPNo);
BYTE *pBuf;

	if(byTypeFlag & BIT0)
	{//检查1类数据配置
		pBuf = pGet04F38Cfg(5,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F38配置为空(取缺省方案)
		if(IsNullBuf(pBuf,31))
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_AR,0); //2014.05.14 wbw 默认增加反有
			if(IsVipMP(p->pDI->wMPNo))
			{
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VA,0);
				SetSFlag(MSF_VB,0);
				SetSFlag(MSF_VC,0);
	#if(MUSER == MAR_SHAN_DONG)
				SetSFlag(MSF_P,0);
				SetSFlag(MSF_P0,0);
				SetSFlag(MSF_I,0);
				SetSFlag(MSF_IA,0);
				SetSFlag(MSF_IB,0);
				SetSFlag(MSF_IC,0);
	#endif
			}
		}
		else //按F38置标志
		{
			if(IsEnabledFn(F25,pBuf))
			{
#if(MUSER == MAR_HU_NAN) //湖南E类三相表遥测量只抄电压和电流zhj 2014.10.25
				if((pMP->Cfg.Met.byUserType&0x0F)==2)
				{
					SetSFlag(MSF_V,0);
					SetSFlag(MSF_VA,0);
					SetSFlag(MSF_VB,0);
					SetSFlag(MSF_VC,0);
					SetSFlag(MSF_I,0);
					SetSFlag(MSF_IA,0);
					SetSFlag(MSF_IB,0);
					SetSFlag(MSF_IC,0);
				}
#else
				SetSFlag(MSF_P,0);
				SetSFlag(MSF_P0,0);
				SetSFlag(MSF_Q,0);
				SetSFlag(MSF_Q0,0);
				SetSFlag(MSF_PE,0);
				SetSFlag(MSF_PE0,0);
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VA,0);
				SetSFlag(MSF_VB,0);
				SetSFlag(MSF_VC,0);
				SetSFlag(MSF_I,0);
				SetSFlag(MSF_IA,0);
				SetSFlag(MSF_IB,0);
				SetSFlag(MSF_IC,0);
#endif
			}
		if(IsEnabledFn(F26,pBuf))
		{
#if(MUSER == MAR_HU_NAN)	//zhj 2014.10.25 湖南三相户表取失压累计时间作为断相累计时间
			if((pMP->Cfg.Met.byUserType&0x0F)==2)
			{
				SetSFlag(MSF_SY_TIME,0);
				SetSFlag(MSF_SYA_TIME,0);
				SetSFlag(MSF_SYB_TIME,0);
				SetSFlag(MSF_SYC_TIME,0);
			}
#else
			SetSFlag(MSF_DX_CNT,0);
			SetSFlag(MSF_DXA_CNT,0);
			SetSFlag(MSF_DXB_CNT,0);
			SetSFlag(MSF_DXC_CNT,0);
			SetSFlag(MSF_DX_TIME,0);
			SetSFlag(MSF_DXA_TIME,0);
			SetSFlag(MSF_DXB_TIME,0);
			SetSFlag(MSF_DXC_TIME,0);
			SetSFlag(MSF_DX_STIME,0);
			SetSFlag(MSF_DXA_STIME,0);
			SetSFlag(MSF_DXB_STIME,0);
			SetSFlag(MSF_DXC_STIME,0);
			SetSFlag(MSF_DX_ETIME,0);
			SetSFlag(MSF_DXA_ETIME,0);
			SetSFlag(MSF_DXB_ETIME,0);
			SetSFlag(MSF_DXC_ETIME,0);
#endif
		}
			if(IsEnabledFn(F27,pBuf))
			{
				SetSFlag(MSF_DATE,0);
				SetSFlag(MSF_TIME,0);
			}
			if(IsEnabledFn(F28,pBuf))
			{
				SetSFlag(MSF_METSTS,0);
			}
			if(IsEnabledFn(F33,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AP0,0);
					SetSFlag(MSF_AP1,0);
					SetSFlag(MSF_AP2,0);
				}else
	#endif
				SetSFlag(MSF_AP,0);
			}
			if(IsEnabledFn(F34,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AR0,0);
					SetSFlag(MSF_AR1,0);
					SetSFlag(MSF_AR2,0);
				}
				else
	#endif
				SetSFlag(MSF_AR,0);
			}
			if(IsEnabledFn(F129,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AP0,0);
					SetSFlag(MSF_AP1,0);
					SetSFlag(MSF_AP2,0);
				}
				else
	#endif
				SetSFlag(MSF_AP,0);
			}
			if(IsEnabledFn(F130,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_RP0,0);
					SetSFlag(MSF_RP1,0);
					SetSFlag(MSF_RP2,0);
				}
				else
	#endif
				SetSFlag(MSF_RP,0);
			}
			if(IsEnabledFn(F131,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_AR0,0);
					SetSFlag(MSF_AR1,0);
					SetSFlag(MSF_AR2,0);
				}
				else
	#endif
				SetSFlag(MSF_AR,0);
			}
			if(IsEnabledFn(F132,pBuf))
			{
	#if(MUSER == MAR_JIANG_SU)
				if(pMP->Cfg.Met.wDrvID == 25)
				{
					SetSFlag(MSF_RR0,0);
					SetSFlag(MSF_RR1,0);
					SetSFlag(MSF_RR2,0);
				}
				else
	#endif
				SetSFlag(MSF_RR,0);
			}
			if(IsEnabledFn (F145,pBuf))
			{
				SetSFlag (MSF_XLAP,0);
				SetSFlag (MSF_XLAPTM,0);
			}
			if(IsEnabledFn(F161,pBuf))
			{
				SetSFlag(MSF_METSTS,0);
				SetSFlag(MSF_LAST_PWRON, 0);
				SetSFlag(MSF_LAST_PWROFF,0);
			}
			if(IsEnabledFn(F165,pBuf))
			{
				SetSFlag(MSF_PRGM_TIMES,0);
				SetSFlag(MSF_LAST_PRGM, 0);
				SetSFlag(MSF_OPEN_TIMES,0);
				SetSFlag(MSF_OPEN_TIMES2,0);
			}
			if(IsEnabledFn(F166,pBuf))
			{
				SetSFlag(MSF_CLOCK_TIMES,0);
				SetSFlag(MSF_LAST_CLOCK, 0);
				SetSFlag(MSF_SEGPRGM_TIMES,0);
				SetSFlag(MSF_LAST_SEGPRGM, 0);
			}
			if(IsEnabledFn(F167,pBuf))
			{
	#if(MUSER==MAR_BEI_JING)
				SetSFlag(MSF_LEFTMONEY,0);
				SetSFlag(MSF_OVERMONEY,0);
	#else
				SetSFlag(MSF_BUYTIMES, 0);
				SetSFlag(MSF_BUYMONEY, 0);
				SetSFlag(MSF_LEFTMONEY,0);
	#endif
			}
		}
	}
	//检查2类数据配置
	if(byTypeFlag & (BIT1 | BIT2) )
	{//检查2类数据配置(含补抄历史数据设置)
		pBuf = pGet04F39Cfg(5,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F39配置为空(取缺省方案)
		if(IsNullBuf(pBuf,31))
		{
			SetSFlag(MSF_DAPTM,0);
			SetSFlag(MSF_DAP,0);
			SetSFlag(MSF_DAR,0);	//2014.05.14 wbw 默认增加反有
		}
		else //按F39置标志
		{
			if(IsEnabledFn(F1,pBuf))
			{
				SetSFlag(MSF_DAPTM,0);
				SetSFlag(MSF_DAP,0);
			}
			if(IsEnabledFn(F2,pBuf))
				SetSFlag(MSF_DAR,0);
			if(IsEnabledFn(F17,pBuf))
			{
				SetSFlag(MSF_DAPTM,0);
				SetSFlag(MSF_DAP,0);
				SetSFlag(MSF_DRP,0);
				SetSFlag(MSF_DR1,0);
				SetSFlag(MSF_DR4,0);
			}
			if(IsEnabledFn(F18,pBuf))
			{
				SetSFlag(MSF_DAR,0);
				SetSFlag(MSF_DRR,0);
				SetSFlag(MSF_DR2,0);
				SetSFlag(MSF_DR3,0);
			}						
			if(IsEnabledFn(F162,pBuf))
				SetSFlag(MSF_DRP,0);
			if(IsEnabledFn(F163,pBuf))
				SetSFlag(MSF_DAR,0);
			if(IsEnabledFn(F164,pBuf))
				SetSFlag(MSF_DRR,0);
			if(IsEnabledFn(F165,pBuf))
				SetSFlag(MSF_DR1,0);
			if(IsEnabledFn(F166,pBuf))
				SetSFlag(MSF_DR2,0);
			if(IsEnabledFn(F167,pBuf))
				SetSFlag(MSF_DR3,0);
			if(IsEnabledFn(F168,pBuf))
				SetSFlag(MSF_DR4,0);		
#if(MUSER == MAR_JIANG_SU)
			if((byTypeFlag & BIT1)
				&&((pMP->Cfg.Met.byUserType&0x0F) < 4))
			{//只有每天一抄，没有补抄
				if(IsEnabledFn(F185,pBuf))
					SetSFlag(MSF_DXLAP,0);
				if(IsEnabledFn(F189,pBuf))
					SetSFlag(MSF_DXLAP,0);							
			}
#endif
			//.if(IsEnabledFn(F161,pBuf))
			SetSFlag(MSF_DAPTM,0);
			SetSFlag(MSF_DAP,0);
		}
	}	
	//抄曲线数据
	if(byTypeFlag & BIT3)
	{
		pBuf = pGet04F39Cfg(5,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F39配置为空(取缺省方案)
		if(!IsNullBuf(pBuf,31))
		{
			if(IsEnabledFn(F81,pBuf))
			{
				SetSFlag(MSF_P,0);
				SetSFlag(MSF_P0,0);
			}
			if(IsEnabledFn(F89,pBuf))
			{
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VA,0);
			}
#if(MUSER == MAR_JIANG_SU)
			if(IsEnabledFn(F90,pBuf))
			{
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VB,0);
			}
			if(IsEnabledFn(F91,pBuf))
			{
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VC,0);
			}
			if(IsEnabledFn(F92,pBuf)
				|| IsEnabledFn(F93,pBuf)
				|| IsEnabledFn(F94,pBuf))
			{
				SetSFlag(MSF_I,0);
			}
			if(IsEnabledFn(F95,pBuf))
			{
				SetSFlag(MSF_I0,0);
			}
#else
			if(IsEnabledFn(F85,pBuf))
			{
				SetSFlag(MSF_Q,0);
				SetSFlag(MSF_Q0,0);
			}
			if(IsEnabledFn(F105,pBuf))
			{
				SetSFlag(MSF_PE,0);
				SetSFlag(MSF_PE0,0);
			}
			if(IsEnabledFn(F90,pBuf))
			{
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VB,0);
			}
			if(IsEnabledFn(F91,pBuf))
			{
				SetSFlag(MSF_V,0);
				SetSFlag(MSF_VC,0);
			}
			if(IsEnabledFn(F92,pBuf))
			{
				SetSFlag(MSF_I,0);
				SetSFlag(MSF_IA,0);
			}
			if(IsEnabledFn(F93,pBuf))
			{
				SetSFlag(MSF_I,0);
				SetSFlag(MSF_IB,0);
			}
			if(IsEnabledFn(F94,pBuf))
			{
				SetSFlag(MSF_I,0);
				SetSFlag(MSF_IC,0);
			}
	
			if(IsEnabledFn(F105,pBuf))
			{
				SetSFlag(MSF_PE, 0);
				SetSFlag(MSF_PE0,0);
			}
#endif
		} 
#if(MUSER == MAR_HU_NAN)
		if(((pMP->Cfg.Met.byUserType&0x0F)==2)&&(gSysTime.Hour%4 == 2))
		{//湖南E类三相表也要4小时刷新电压电流和失压累计时间 zhj 2014.10.25
			SetSFlag(MSF_V, 0);
			SetSFlag(MSF_VA,0);
			SetSFlag(MSF_VB,0);
			SetSFlag(MSF_VC,0);
			SetSFlag(MSF_I, 0);
			SetSFlag(MSF_IA,0);
			SetSFlag(MSF_IB,0);
			SetSFlag(MSF_IC,0);
			SetSFlag(MSF_SY_TIME,0);
			SetSFlag(MSF_SYA_TIME,0);
			SetSFlag(MSF_SYB_TIME,0);
			SetSFlag(MSF_SYC_TIME,0);
		}
#endif
		if(IsVipMP(p->pDI->wMPNo))
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_V,0);		
			SetSFlag(MSF_VA,0);
		}
	}
	if(byTypeFlag & BIT4)
	{//月冻结数据抄读
		pBuf = pGet04F39Cfg(5,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F39配置为空(取缺省方案)
		if(!IsNullBuf(pBuf,31))
		{
			if(IsEnabledFn(F177,pBuf))
			{
				SetSFlag(MSF_MAP,0);
			}	
			if(IsEnabledFn(F178,pBuf))
			{
				SetSFlag(MSF_MRP,0);
			}	
			if(IsEnabledFn(F179,pBuf))
			{
				SetSFlag(MSF_MAR,0);
			}	
			if(IsEnabledFn(F180,pBuf))
			{
				SetSFlag(MSF_MRR,0);
			}
			if(IsEnabledFn(F181,pBuf))
			{
				SetSFlag(MSF_MR1,0);
			}	
			if(IsEnabledFn(F182,pBuf))
			{
				SetSFlag(MSF_MR2,0);
			}	
			if(IsEnabledFn(F183,pBuf))
			{
				SetSFlag(MSF_MR3,0);
			}	
			if(IsEnabledFn(F184,pBuf))
			{
				SetSFlag(MSF_MR4,0);
			}	
			if(IsEnabledFn(F193,pBuf))
			{
				SetSFlag(MSF_MXLAP,0);
			}	
			if(IsEnabledFn(F195,pBuf))
			{
				SetSFlag(MSF_MXLAR,0);
			}	
		}		
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ZBSetSFlag_0
//	函数功能 : 大类号0测量点置抄读标志
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : void
//	参数说明 : BYTE byTypeFlag BIT0- 实时数据抄读标识 BIT1-冻结数据抄读标识
///////////////////////////////////////////////////////////////
void ZBSetSFlag_0(BYTE byTypeFlag)
{
TGy *p=(TGy *)GethGy();
TMP *pMP=pGetMP(p->pDI->wMPNo);
	
	if(byTypeFlag & BIT0)
	{//设置一类数据采集标识	
	#if(MUSER == MAR_JIANG_SU)
		if(pMP->Cfg.Met.wDrvID == 25)
		{
			SetSFlag(MSF_AP0,0);
			SetSFlag(MSF_AP1,0);
			SetSFlag(MSF_AP2,0);
		}
		else
	#endif
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_RP,0);
		}
	}
	if(byTypeFlag & (BIT1 | BIT2) )
	{//设置二类数据采集标识(BIT2代表补抄)
		SetSFlag(MSF_DAPTM,0);
		SetSFlag(MSF_DAP,0);	        
		SetSFlag(MSF_DRP,0);
	}
	if(byTypeFlag & BIT3 )
	{//定时抄读
		if(IsVipMP(p->pDI->wMPNo))
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_V,0);		
			SetSFlag(MSF_VA,0);
		}
	}
#if(MUSER != MAR_JIANG_SU) 
	ZBSetSFlag_E(byTypeFlag);
#endif	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ZBSetSFlag_D
//	函数功能 : 单相工商(D类)测量点置抄读标志
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : void
//	参数说明 : BYTE byTypeFlag BIT0- 实时数据抄读标识 BIT1-冻结数据抄读标识
///////////////////////////////////////////////////////////////
void ZBSetSFlag_D(BYTE byTypeFlag)
{
TGy *p=(TGy *)GethGy();
TMP *pMP=pGetMP(p->pDI->wMPNo);
BYTE *pBuf;

	if(byTypeFlag & BIT0)
	{//检查1类数据配置
		SetSFlag(MSF_AP,0);
		SetSFlag(MSF_AR,0);		//2014.05.14 wbw 默认增加反有
		SetSFlag(MSF_DATE,0);
#if(MUSER != MAR_GUI_ZHOU)
		SetSFlag(MSF_METSTS,0);
		SetSFlag(MSF_TIMESEG,0);
		SetSFlag(MSF_P,0);
		SetSFlag(MSF_P0,0);
#endif
	}	
	if(byTypeFlag & (BIT1 | BIT2))
	{//检查2类数据配置
		SetSFlag(MSF_DAPTM,0);
		SetSFlag(MSF_DAP,0);
		SetSFlag(MSF_DAR,0);//2014.05.14 wbw 默认增加反有
	}
	//定时补抄曲线数据
	if(byTypeFlag & BIT3)
	{
		if(IsVipMP(p->pDI->wMPNo))
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_V,0);		
			SetSFlag(MSF_VA,0);
		}
	}
	if(byTypeFlag & BIT4)
	{//月冻结数据抄读
		pBuf = pGet04F39Cfg(4,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F39配置为空(取缺省方案)
		if(!IsNullBuf(pBuf,31))
		{
			if(IsEnabledFn(F177,pBuf))
			{
				SetSFlag(MSF_MAP,0);
			}
			if(IsEnabledFn(F179,pBuf))
			{
				SetSFlag(MSF_MAR,0);
			}	
		}		
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ZBSetSFlag_C
//	函数功能 :	三相工商(C类)测量点置抄读标志 
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月28日
//	返 回 值 : void
//	参数说明 : BYTE byTypeFlag BIT0- 实时数据抄读标识 BIT1-冻结数据抄读标识
///////////////////////////////////////////////////////////////
void ZBSetSFlag_C(BYTE byTypeFlag)
{
TGy *p=(TGy *)GethGy();
TMP *pMP=pGetMP(p->pDI->wMPNo);
BYTE *pBuf;

	if(byTypeFlag & BIT0)
	{//检查1类数据配置
		SetSFlag(MSF_AP,0);
		SetSFlag(MSF_AR,0);
		SetSFlag(MSF_RP,0);
		SetSFlag(MSF_RR,0);
		SetSFlag(MSF_XLAP,0);
		SetSFlag(MSF_XLAPTM,0);
		SetSFlag(MSF_MXLAP,0);
		SetSFlag(MSF_MXLAPTM,0);
		SetSFlag(MSF_V,0);
		SetSFlag(MSF_I,0);
		SetSFlag(MSF_DATE,0);
#if(MUSER != MAR_GUI_ZHOU)//南网扩充
		SetSFlag(MSF_SY_ACOUNT,0);
		SetSFlag(MSF_SY_ATIME,0);
		SetSFlag(MSF_SY_BCOUNT,0);
		SetSFlag(MSF_SY_BTIME,0);
		SetSFlag(MSF_SY_CCOUNT,0);
		SetSFlag(MSF_SY_CTIME,0);	
		SetSFlag(MSF_SL_ACOUNT,0);
		SetSFlag(MSF_SL_ATIME,0);
		SetSFlag(MSF_SL_BCOUNT,0);
		SetSFlag(MSF_SL_BTIME,0);
		SetSFlag(MSF_SL_CCOUNT,0);
		SetSFlag(MSF_SL_CTIME,0);
		SetSFlag(MSF_CL_ACOUNT,0);
		SetSFlag(MSF_CL_ATIME,0);
		SetSFlag(MSF_CL_BCOUNT,0);
		SetSFlag(MSF_CL_BTIME,0);
		SetSFlag(MSF_CL_CCOUNT,0);
		SetSFlag(MSF_CL_CTIME,0);
		SetSFlag(MSF_PRGM_TIMES,0);
		SetSFlag(MSF_METSTS,0); 
		SetSFlag(MSF_METSTS3,0);
		SetSFlag(MSF_METSTS4,0);
		SetSFlag(MSF_METSTS5,0);
		SetSFlag(MSF_METSTS6,0);
	//	SetSFlag(MSF_TIME,0);
		SetSFlag(MSF_TIMESEG,0);
		SetSFlag(MSF_P,0);
		SetSFlag(MSF_P0,0);
		SetSFlag(MSF_APR,0);//组合有功
		SetSFlag(MSF_LAST_PRGM,0);//最后一次编程时间
		SetSFlag(MSF_PE,0);//功率因数
		SetSFlag(MSF_PE0,0);//功率因数
#endif
	}	
	if(byTypeFlag & (BIT1 | BIT2))
	{//检查2类数据配置
		SetSFlag(MSF_DAPTM,0);
		SetSFlag(MSF_DAP,0);
		SetSFlag(MSF_DAR,0);
		SetSFlag(MSF_DRP,0);
		SetSFlag(MSF_DRR,0);
	}
	//定时补抄曲线数据
	if(byTypeFlag & BIT3)
	{
		if(IsVipMP(p->pDI->wMPNo))
		{
			SetSFlag(MSF_AP,0);
			SetSFlag(MSF_V,0);
			SetSFlag(MSF_VA,0);
			SetSFlag(MSF_VB,0);
			SetSFlag(MSF_VC,0);
		}
	}
	if(byTypeFlag & BIT4)
	{//月冻结数据抄读
		pBuf = pGet04F39Cfg(3,(BYTE)(pMP->Cfg.Met.byUserType&0x0F));
		CHECKPTR0(pBuf);
		//该小类F39配置为空(取缺省方案)
		if(!IsNullBuf(pBuf,31))
		{
			if(IsEnabledFn(F177,pBuf))
			{
				SetSFlag(MSF_MAP,0);
			}	
			if(IsEnabledFn(F178,pBuf))
			{
				SetSFlag(MSF_MRP,0);
			}	
			if(IsEnabledFn(F179,pBuf))
			{
				SetSFlag(MSF_MAR,0);
			}	
			if(IsEnabledFn(F180,pBuf))
			{
				SetSFlag(MSF_MRR,0);
			}
			if(IsEnabledFn(F181,pBuf))
			{
				SetSFlag(MSF_MR1,0);
			}	
			if(IsEnabledFn(F182,pBuf))
			{
				SetSFlag(MSF_MR2,0);
			}	
			if(IsEnabledFn(F183,pBuf))
			{
				SetSFlag(MSF_MR3,0);
			}	
			if(IsEnabledFn(F184,pBuf))
			{
				SetSFlag(MSF_MR4,0);
			}	
			if(IsEnabledFn(F193,pBuf))
			{
				SetSFlag(MSF_MXLAP,0);
			}	
			if(IsEnabledFn(F195,pBuf))
			{
				SetSFlag(MSF_MXLAR,0);
			}	
		}		
	}
}

BOOL ZBSetMPSFlag(WORD wMPNo,BYTE byCJType)
{// 为载波表置抄读标志
TGy *pGy=(TGy *)GethGy();
TRouter *p=GetRouterApp();
TMP *pMP=pGetMP(wMPNo);
BYTE byUserType;

	if(!IsValidMeter(pMP))
		return FALSE;
	//特殊原因下的抄表
	if(p->byCause == 3) //人工触发重新抄表(仅抄实时)
	{
		SetSFlag(MSF_AP,0);
		return TRUE;
	}
	if(p->byCause == 4) //人工触发重新抄表(仅抄日冻结)
	{
		SetSFlag(MSF_DAPTM,0);
		SetSFlag(MSF_DAP,0);
		return TRUE;
	}	
	byUserType = pMP->Cfg.Met.byUserType;	
	switch(byUserType>>4)
	{
	default:
#if(MD_GB2008)
	case 0: ZBSetSFlag_0(byCJType);	break;
	case 5:	ZBSetSFlag_E(byCJType);	break;
	case 6:	ZBSetSFlag_F(byCJType);	break;
#endif
	case 4:	ZBSetSFlag_D(byCJType);	break;
	case 3:	ZBSetSFlag_C(byCJType);	break;
	}
	return TRUE;
}

static BOOL ZBSetMPExSFlag(WORD wMPNo)
{//扩充采集标识
TMP *pMP=pGetMP(wMPNo);
BYTE byUserType=pMP->Cfg.Met.byUserType;
BOOL bRc=FALSE;

#if(FUNC_POWERDWNCHK)	//停电事件zdzh
	bRc	= SetTDFlag(wMPNo);
#endif
#if((MUSER==MAR_AN_HUI)&&(FUNC_POWERDWNCHK == NO)) 
	if((p->byCause == 0) //上电时抄电表事件
		||((p->byCause==0xFF) && (gSysTime.Day==10))) //例行抄表仅每月10日抄电表事件
	{
		bRc	= TRUE;
		SetSFlag(MSF_DATE,0);
		SetSFlag(MSF_OPEN_TIMES,0);
		SetSFlag(MSF_OPEN_TIMES2,0);
		SetSFlag(MSF_PWRLOS_TIMES, 0);
	}
#elif((MUSER==MAR_SI_CHUAN) || MD_CSG2015) 
	bRc	= TRUE;
	SetSFlag(MSF_BUYTIMES, 0);
	SetSFlag(MSF_BUYMONEY, 0);
	SetSFlag(MSF_LEFTMONEY,0);
#endif
	return bRc;
}

BOOL SetCJMPRealFlag(WORD wMPNo,DWORD dwRound,DWORD dwTmp)
{
TRouter *p=(TRouter *)GethApp();
BOOL bRc3=FALSE;

	if((p->RealCJFlag[(wMPNo-MP_STARTNO)/8] & (1<<((wMPNo-MP_STARTNO)&0x07))) == 0)
	{//判断实时数据是否已抄读结束
		if(gSysCfg.byRouter&BIT0)
		{
			bRc3	= ZBSetMPExSFlag(wMPNo);
		#if(MUSER == MAR_ZHE_JIANG)
			TSysCfgEx *pSysCfg=&gSysCfgEx;
			//浙江用户抄读电表时间用于精确对时
			if(pSysCfg->JQDSCfg.bySTEnFlag[1])
			{
				bRc3	= TRUE;
				SetSFlag(MSF_DATE,0);
			}
		#endif			
			p->RealCJFlag[(wMPNo-MP_STARTNO)/8] |= (1<<((wMPNo-MP_STARTNO)&0x07));
		}
		else
		{
			bRc3	= TRUE;
			if(((dwRound > MAX_BUCAI_ROUND)||(dwTmp > 1))||IsNeedCJCurv(wMPNo))
			{
				ZBSetMPExSFlag(wMPNo);
				ZBSetMPSFlag(wMPNo,BIT0);//张东修改
				p->RealCJFlag[(wMPNo-MP_STARTNO)/8] |= (1<<((wMPNo-MP_STARTNO)&0x07));
			}
		}						
	}
	return bRc3;
}
#endif