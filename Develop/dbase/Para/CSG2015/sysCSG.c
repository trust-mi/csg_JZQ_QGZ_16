#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :sysCSG.c
//	文件功能 :终端参数扩充接口
//	作    者 : jiangjy
//	创建时间 : 2015年3月27日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 : 
zd  2015-10-08 增加组合计算参数的存储
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern TSysData *gpSysData;
extern void InversionBuf(DWORD BufLen, BYTE *pBuf);
extern BOOL ZBSetMPSFlag(WORD wMPNo,BYTE byCJType);
extern BOOL ykSet(BYTE bySwNo,DWORD dwAlmTime,DWORD dwXDTime);
extern BOOL ykClr(BYTE bySwNo);
extern BOOL grpReadLeftDD(BYTE byGRPNo,long *pnLeftDD);
extern void StartBoradCastTime(WORD wDealyTime);
extern DWORD g_dwCSG2015Flag;
BYTE	byJSTime = 0;//广播对时

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGComParaWrite
//	函数功能 : 南网扩充通信参数写
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月27日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwFlag,BIT0-通道类型(主通信地址),BIT1-备通道类型,BIT2-备2通道类型
//				WORD *pPara
///////////////////////////////////////////////////////////////
BOOL sys_CSGComParaWrite(WORD wFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->MediumType[0]	= (BYTE)pPara[byI++];
	if(wFlag & BIT1)
		p->MediumType[1]	= (BYTE)pPara[byI++];
	if(wFlag & BIT2)	
		p->MediumType[2]	= (BYTE)pPara[byI++];

	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGComParaRead(WORD wFlag,WORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pPara[byI++]	= p->MediumType[0];
	if(wFlag & BIT1)
		pPara[byI++]	= p->MediumType[1];
	if(wFlag & BIT2)	
		pPara[byI++]	= p->MediumType[2];
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgAlmMask
//	函数功能 : 配置南网告警屏蔽字
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月28日
//	返 回 值 : BOOL
//	参数说明 : WORD wFlag, BIT0-告警上报屏蔽，BIT1-告警判断屏蔽字，BIT2-告警记录屏蔽字
//				BYTE *pMask
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgAlmMask(WORD wFlag,BYTE *pMask)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(p->AmlUpMask,pMask,32);
		byI++;
	}	
	if(wFlag & BIT1)
	{
		memcpy(p->AmlMask,&pMask[byI*32],32);
		byI++;
	}	
	if(wFlag & BIT2)	
	{
		memcpy(p->EventMask,&pMask[byI*32],32);
		byI++;
	}	
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGGetAlmMask(WORD wFlag,BYTE *pMask)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
	{
		memcpy(pMask,p->AmlUpMask,32);
		byI++;
	}	
	if(wFlag & BIT1)
	{
		memcpy(&pMask[byI*32],p->AmlMask,32);
		byI++;
	}	
	if(wFlag & BIT2)	
	{
		memcpy(&pMask[byI*32],p->EventMask,32);
		byI++;
	}	
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgAccount
//	函数功能 : 配置自动抄表日参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月28日
//	返 回 值 : BOOL
//	参数说明 : WORD wFlag,BIT0-月冻结电量结算日(日时),BIT1-日冻结电量结算时
//							BIT2-月冻结合格率结算日(日时),BIT3-日冻结合格率结算时
//				WORD *pAuto
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgAccount(WORD wFlag,WORD *pAuto)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->wAccountMDD		= pAuto[byI++];
	if(wFlag & BIT1)
		p->byAccountDayDD	= (BYTE)pAuto[byI++];	
	if(wFlag & BIT2)	
		p->wAccountMHG		= pAuto[byI++];
	if(wFlag & BIT3)	
		p->byAccountDayHG	= (BYTE)pAuto[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGGetAccount(WORD wFlag,WORD *pAuto)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pAuto[byI++]	= p->wAccountMDD;
	if(wFlag & BIT1)
		pAuto[byI++]	= p->byAccountDayDD;	
	if(wFlag & BIT2)	
		pAuto[byI++]	= p->wAccountMHG;
	if(wFlag & BIT3)	
		pAuto[byI++]	= p->byAccountDayHG;
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

#if(FUNC_AUTOMATER)
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGSearchParaWrite
//	函数功能 : 搜表参数
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2016年11月17日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo 0为自动搜表参数，1为手动搜表参数 
//			   BYTE *pPara
///////////////////////////////////////////////////////////////
BOOL sys_CSGSearchParaWrite(BYTE byNo,BYTE *pBuf)
{
TSysCfg *p = (TSysCfg*)&gSysCfg;
	
	if(byNo == 0)
	{
		p->AutoMater.byAutoStartFlag = pBuf[0];
		p->AutoMater.dwautoTime		 = MDW(0,pBuf[1],pBuf[2],pBuf[3]);
		p->AutoMater.byAutoHour		 = pBuf[4];
		p->AutoMater.byAutoWaitTime	 = pBuf[5];
	}
	else if (byNo == 1)
	{
		p->HandMater.byHMStartFlag	 = pBuf[0];
		p->HandMater.byHMHour		 = pBuf[1];
		p->HandMater.byHMWaitTime	 = pBuf[2];
	}
	else
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGSearchParaRead(BYTE byNo,BYTE *pBuf)
{
TSysCfg *p = (TSysCfg*)&gSysCfg;
	
	if(byNo == 0)
	{
		pBuf[0] = p->AutoMater.byAutoStartFlag;
		pBuf[1] = HLBYTE(p->AutoMater.dwautoTime);
		pBuf[2] = LHBYTE(p->AutoMater.dwautoTime);
		pBuf[3] = LLBYTE(p->AutoMater.dwautoTime);
		pBuf[4] = p->AutoMater.byAutoHour;
		pBuf[5] = p->AutoMater.byAutoWaitTime;
	}
	else if (byNo == 1)
	{
		pBuf[0] = p->HandMater.byHMStartFlag;
		pBuf[1] = p->HandMater.byHMHour;
		pBuf[2] = p->HandMater.byHMWaitTime;
	}
	else
		return FALSE;
	return TRUE;
}
#endif
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgThreshold
//	函数功能 : 配置阀值参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月28日
//	返 回 值 : BOOL
//	参数说明 : WORD wFlag,
//			BIT0-过载判断时间 BIT1-过载恢复判断时间,BIT2-失压失流判断时间
//			BIT3-失压失流恢复判断时间,BIT4-电压逆相序判断时间,BIT5-电压逆相序恢复判断时间
//			BIT6-电流反极性判断时间,BIT7-电流反极性恢复判断时间,BIT8-电表时钟异常阀值
//			BIT9-电能表飞走阀值(缺省为10倍),BIT10-电表停走阀值(0.1KWh),BIT11-剩余金额不足阀值
//				DWORD *pThreshold
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgThreshold(WORD wFlag,DWORD *pThreshold)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->byUp_Min		= (BYTE)pThreshold[byI++];
	if(wFlag & BIT1)
		p->byUpRecv_Min	= (BYTE)pThreshold[byI++];	
	if(wFlag & BIT2)	
		p->byDwn_Min	= (BYTE)pThreshold[byI++];
	if(wFlag & BIT3)	
		p->byDwnRecv_Min= (BYTE)pThreshold[byI++];
	if(wFlag & BIT4)
		p->byVErrSeq_Min= (BYTE)pThreshold[byI++];
	if(wFlag & BIT5)
		p->byVErrSeqRecv_Min= (BYTE)pThreshold[byI++];	
	if(wFlag & BIT6)	
		p->byRevPolar_Min= (BYTE)pThreshold[byI++];
	if(wFlag & BIT7)	
		p->byRevPolarRecv_Min= (BYTE)pThreshold[byI++];
	if(wFlag & BIT8)	
		p->byTimeErr_Min= (BYTE)pThreshold[byI++];
	if(wFlag & BIT9)	
		p->byFlyErr		= (BYTE)pThreshold[byI++];
	if(wFlag & BIT10)	
		p->wDD_MetStop	= (WORD)pThreshold[byI++];
	if(wFlag & BIT11)	
		p->dwAlmDD		= (DWORD)pThreshold[byI++]*10;
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGGetThreshold(WORD wFlag,DWORD *pThreshold)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pThreshold[byI++]	= p->byUp_Min;
	if(wFlag & BIT1)
		pThreshold[byI++]	= p->byUpRecv_Min;	
	if(wFlag & BIT2)	
		pThreshold[byI++]	= p->byDwn_Min;
	if(wFlag & BIT3)	
		pThreshold[byI++]	= p->byDwnRecv_Min;
	if(wFlag & BIT4)
		pThreshold[byI++]	= p->byVErrSeq_Min;
	if(wFlag & BIT5)
		pThreshold[byI++]	= p->byVErrSeqRecv_Min;	
	if(wFlag & BIT6)	
		pThreshold[byI++]	= p->byRevPolar_Min;
	if(wFlag & BIT7)	
		pThreshold[byI++]	= p->byRevPolarRecv_Min;
	if(wFlag & BIT8)	
		pThreshold[byI++]	= p->byTimeErr_Min;
	if(wFlag & BIT9)	
		pThreshold[byI++]	= p->byFlyErr;
	if(wFlag & BIT10)	
		pThreshold[byI++]	= p->wDD_MetStop;
	if(wFlag & BIT11)	
		pThreshold[byI++]	= p->dwAlmDD/10;
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCjCfgWrite
//	函数功能 : 抄表通道配置
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月30日
//	返 回 值 : BOOL
//	参数说明 : BYTE byPortNo,
//				TCSGCJCfg *pCfg
///////////////////////////////////////////////////////////////
BOOL sys_CSGCjCfgWrite(BYTE byPortNo,TCSGCJCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=byPortNo;

	if(byPortNo == 32)
		byTmp	= (BYTE)(MAX_DWONPORT_NUM-1);
	else if(byPortNo == 31)
		byTmp	= (BYTE)(MAX_DWONPORT_NUM-2);
	if(byTmp >= MAX_DWONPORT_NUM)
		return	FALSE;
	memcpy(&pSysCfg->CJCfg[byTmp],pCfg,sizeof(TCSGCJCfg));
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGCjCfgRead(BYTE byPortNo,TCSGCJCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=byPortNo;

	if(byPortNo == 32)
		byTmp	= (BYTE)(MAX_DWONPORT_NUM-1);
	else if(byPortNo == 31)
		byTmp	= (BYTE)(MAX_DWONPORT_NUM-2);
	if(byTmp >= MAX_DWONPORT_NUM)
		return	FALSE;
	memcpy(pCfg,&pSysCfg->CJCfg[byTmp],sizeof(TCSGCJCfg));
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGMeterCjCfgWrite
//	函数功能 : 更新抄表参数配置
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年3月31日
//	返 回 值 : BOOL
//	参数说明 : BYTE byMeterType,
//				BYTE byMeterAttr,
//				DWORD dwNo,0-有效性,1-最大存贮容量,2-信息点组数，3-数据标识组数，4~103-信息标识，104~203-数据标识
//				DWORD dwData
///////////////////////////////////////////////////////////////
BOOL sys_CSGMeterCjCfgWrite(BYTE byMeterType,BYTE byMeterAttr,DWORD dwNo,DWORD dwData)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI=0;

	if(dwNo > 203)
		return FALSE;
	if(MT_MODULE == MT_DF6203_FK || MT_DF6204 == MT_MODULE)
	{
		if((byMeterType != 0xFF) || (byMeterAttr != 0xFF))
			return FALSE;
	}
	else if(MT_MODULE == MT_DF6203_JZQ)
	{
		if(((BYTE)(byMeterType-1) >= 3)
			|| (byMeterAttr > 1))
			return FALSE;
		byI	= 3*byMeterAttr+byMeterType+2;
	}
	pSysCfg->MeterCJCfg[byI].byMeterType	= byMeterType;
	pSysCfg->MeterCJCfg[byI].byMeterAttr	= byMeterAttr;
	if(dwNo == 0)
		pSysCfg->MeterCJCfg[byI].byValid	= (BYTE)(dwData);
	else if(dwNo == 1)
		pSysCfg->MeterCJCfg[byI].wSaveNum	= (WORD)(dwData);
	else if(dwNo == 2)
		pSysCfg->MeterCJCfg[byI].byDANum	= (BYTE)(dwData);
	else if(dwNo == 3)
		pSysCfg->MeterCJCfg[byI].byDINum	= (BYTE)(dwData);
	else if(dwNo < 104)
		pSysCfg->MeterCJCfg[byI].awDA[dwNo-4]= (WORD)(dwData);
	else
		pSysCfg->MeterCJCfg[byI].adwDI[dwNo-104]= dwData;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGMeterCjCfgRead(BYTE byMeterType,BYTE byMeterAttr,DWORD dwNo,DWORD *pdwData)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI=0;

	if(dwNo > 203)
		return FALSE;
	if(MT_MODULE == MT_DF6203_FK || MT_DF6204 == MT_MODULE)
	{
		if((byMeterType != 0xFF) || (byMeterAttr != 0xFF))
			return FALSE;
	}
	else if(MT_MODULE == MT_DF6203_JZQ)
	{
		if(((BYTE)(byMeterType-1) >= 3)
			|| (byMeterAttr > 1))
			return FALSE;
		byI	= 3*byMeterAttr+byMeterType+2;
	}	
	if(dwNo == 0)
		*pdwData	= pSysCfg->MeterCJCfg[byI].byValid;
	else if(dwNo == 1)
		*pdwData	= pSysCfg->MeterCJCfg[byI].wSaveNum;
	else if(dwNo == 2)
		*pdwData	= pSysCfg->MeterCJCfg[byI].byDANum;
	else if(dwNo == 3)
		*pdwData	= pSysCfg->MeterCJCfg[byI].byDINum;
	else if(dwNo < 104)
		*pdwData	= pSysCfg->MeterCJCfg[byI].awDA[dwNo-4];
	else
		*pdwData	= pSysCfg->MeterCJCfg[byI].adwDI[dwNo-104];	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCalcAdd
//	函数功能 : 加入差动配置信息
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月1日
//	返 回 值 : BOOL
//	参数说明 : BYTE byCalNo,
//				TCSGCalCfg *pCfg
///////////////////////////////////////////////////////////////
BOOL sys_CSGCalcAdd(BYTE byCalNo,TCSGCalCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;

	if((BYTE)(byCalNo-1) >= MAX_CAL_NUM)
		return FALSE;
	if((WORD)(pCfg->wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	memcpy(&pSysCfg->CalCfgs[byCalNo-1],pCfg,sizeof(TCSGCalCfg));	
	pSysCfg->dwCalValid	|= (1<<(byCalNo-1));
	FreshPara(FLAG_SYS_CSG);	
	return TRUE;
}

BOOL sys_CSGCalcGet(BYTE byCalNo,TCSGCalCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;

	if((BYTE)(byCalNo-1) >= MAX_CAL_NUM)
		return FALSE;
	memcpy(pCfg,&pSysCfg->CalCfgs[byCalNo-1],sizeof(TCSGCalCfg));	
	return ((pSysCfg->dwCalValid	& (1<<(byCalNo-1))) != 0);
}

void sys_CSGSetCalcNum(BYTE byMaxNum)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	pSysCfg->byCalNum	= byMaxNum;
	FreshPara(FLAG_SYS_CSG);
}

BYTE sys_CSGGetCalcNum(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->byCalNum;
}

DWORD sys_CSGGetCalValid(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->dwCalValid;	
}

BOOL sys_CSGSetDMDataMode(DWORD dwMode)
{
TSysCfg *pSysCfg=&gSysCfg;
	if (dwMode <= 3)
	{
		pSysCfg->dwDMDataMode = dwMode;
		FreshPara(FLAG_SYS_CSG);
		return TRUE;
	}
	else
		return FALSE;
}

DWORD sys_CSGGetDMDataMode(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->dwDMDataMode;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGDiffAdd
//	函数功能 : 向系统中加入一个差动配置
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月1日
//	返 回 值 : BOOL
//	参数说明 : BYTE byDiffNo,
//				TCSGDiffCfg *pCfg
///////////////////////////////////////////////////////////////
BOOL sys_CSGDiffAdd(BYTE byDiffNo,TCSGDiffCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;

	if((BYTE)(byDiffNo-1) >= MAX_DIFF_NUM)
		return FALSE;
	memcpy(&pSysCfg->DiffCfgs[byDiffNo-1],pCfg,sizeof(TCSGDiffCfg));	
//	pSysCfg->dwDiffValid	|= (1<<(byDiffNo-1));
	FreshPara(FLAG_SYS_CSG);	
	return TRUE;
}

BOOL sys_CSGDiffGet(BYTE byDiffNo,TCSGDiffCfg *pCfg)
{
TSysCfg *pSysCfg=&gSysCfg;

	if((BYTE)(byDiffNo-1) >= MAX_DIFF_NUM)
		return FALSE;
	memcpy(pCfg,&pSysCfg->DiffCfgs[byDiffNo-1],sizeof(TCSGDiffCfg));	
	return ((pSysCfg->dwDiffValid	& (1<<(byDiffNo-1))) != 0);
}

void sys_CSGSetDiffNum(BYTE byMaxNum)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	pSysCfg->byDiffNum	= byMaxNum;
	FreshPara(FLAG_SYS_CSG);
}

BYTE sys_CSGGetDiffNum(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->byDiffNum;
}

DWORD sys_CSGGetDiffValid(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	return pSysCfg->dwDiffValid;	
}
void sys_CSGSetDiffValid(DWORD dwFlag)
{
TSysCfg *pSysCfg=&gSysCfg;

	pSysCfg->dwDiffValid = dwFlag;
	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgSysPara
//	函数功能 : 南网扩充参数配置
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月1日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwFlag,BIT0-压缩模式,BIT1-无功工作模式
//				DWORD dwPara
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgSysPara(DWORD dwFlag,DWORD *pdwPara)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI=0;	

	if(dwFlag & BIT0)
	{
		pSysCfg->byCompression	= (BYTE)pdwPara[byI++];
	}
	if(dwFlag & BIT1)
	{
		pSysCfg->dwMode_APQ		= pdwPara[byI++];
	}	
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}
BOOL ParaMode_APQ_Def(void)
{
	TSysCfg *pSysCfg=&gSysCfg;
	pSysCfg->dwMode_APQ	= 0x00144105;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}
BOOL sys_CSGGetSysPara(DWORD dwFlag,DWORD *pdwPara)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI=0;	

	if(dwFlag & BIT0)
	{
		pdwPara[byI++]	= pSysCfg->byCompression;
	}
	if(dwFlag & BIT1)
	{
		pdwPara[byI++]	= pSysCfg->dwMode_APQ;
	}
	if (dwFlag & BIT2)
	{
		pdwPara[byI++]	= pSysCfg->byHreatTPFlag;
	}
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGJLCfgWrite
//	函数功能 : 写级联配置参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月1日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwFlag,BIT0~BIT3-级联从地址1~4,BIT4-主终端地址,BIT5-被抄终端地址
//				BIT6~BIT9-级联从行政区码,BIT10-主终端行政区码,BIT11-被抄终端行政区码
//				BIT12-主终端等待从终端应答超时时间,BIT13-从终端等待主终端应答超时时间
//				BIT14-级联台区终端CT,BIT15-级联台区终端PT
//				DWORD *pPara
///////////////////////////////////////////////////////////////
BOOL sys_CSGJLCfgWrite(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<byJ))
			p->JLSlavePB[byJ]	= pPara[byI++];
	}
	if(dwFlag & BIT4)
 		p->dwJLMAddr = pPara[byI++];
	if(dwFlag & BIT5)
 		p->dwJLSAddr = pPara[byI++];
	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<(byJ+6)))
			p->JLSCode[byJ]	= pPara[byI++];
	}
	if(dwFlag & BIT10)
 		p->dwJLMCode = pPara[byI++];
	if(dwFlag & BIT11)
 		p->dwJLSCode = pPara[byI++];
	if(dwFlag & BIT12)
 		p->bySec_MTxTimeOut = (BYTE)pPara[byI++];
	if(dwFlag & BIT13)
 		p->bySec_STxTimeOut = (BYTE)pPara[byI++];
	if(dwFlag & BIT14)
 		p->wJLCT			= (WORD)pPara[byI++];
	if(dwFlag & BIT15)
 		p->wJLPT			= (WORD)pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGJLCfgRead(DWORD dwFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0,byJ;

	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<byJ))
			pPara[byI++]	= p->JLSlavePB[byJ];
	}
	if(dwFlag & BIT4)
 		pPara[byI++]	= p->dwJLMAddr;
	if(dwFlag & BIT5)
 		pPara[byI++]	= p->dwJLSAddr;
	for(byJ=0;byJ<4;byJ++)	
	{
		if(dwFlag & (1<<(byJ+6)))
			pPara[byI++]	= p->JLSCode[byJ];
	}
	if(dwFlag & BIT10)
 		pPara[byI++]	= p->dwJLMCode;
	if(dwFlag & BIT11)
 		pPara[byI++]	= p->dwJLSCode;
	if(dwFlag & BIT12)
 		pPara[byI++]	= p->bySec_MTxTimeOut;
	if(dwFlag & BIT13)
 		pPara[byI++]	= p->bySec_STxTimeOut;
	if(dwFlag & BIT14)
 		pPara[byI++]	= p->wJLCT;
	if(dwFlag & BIT15)
 		pPara[byI++]	= p->wJLPT;
	if(byI == 0)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGGetVer
//	函数功能 : 获取版本号
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月30日
//	返 回 值 : BOOL
//	参数说明 : BYTE byFlag,BIT0-南网规约版本号
//				WORD *pVer
///////////////////////////////////////////////////////////////
BOOL sys_CSGGetVer(BYTE byFlag,WORD *pVer)
{
	if(byFlag & BIT0)
	{
		*pVer	= VER_CSG2015;
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgYXType
//	函数功能 : 配置遥信类型
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byYXNo,
//				BYTE byType
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgYXType(BYTE byYXNo,BYTE byType)
{
#if(MT_DF6203_JZQ != MT_MODULE)
TSysCfg *pSysCfg=&gSysCfg;
BYTE byYXNo2=byYXNo;
TCsgAlm	Alm;
	if(byYXNo2 >= MAX_YX_INPUT)
		return FALSE;
	if(byYXNo == 0)
		byYXNo2	= YX_DOOR;

	if(byType)
	{//常闭
		if(!(pSysCfg->byFlag_YXType &((1<<(byYXNo2-1)))))
		{
			pSysCfg->byFlag_YXType	|= (1<<(byYXNo2-1));
			if(!(pRI->byYXStatus & (1<<(byYXNo2-1))))
			{
				if(byYXNo2 == YX_DOOR)
					mpCSGWriteAlmARD2(0,1,indw(MREG_Y2KSECS),1);
				else
				{
					Alm.byStatus	= 1;
					Alm.dwTime		= indw(MREG_Y2KSECS);
					Alm.wMPNo		= 0;
					Alm.byType		= 9;	
					Alm.byAlmNo		= 0x39;
					Alm.Ard.Ard9.dwOldYX	= pRI->byYXStatus;
					Alm.Ard.Ard9.dwNewStatus= pRI->byYXStatus&(1<<(byYXNo2-1));
					csgWriteAlm(0,&Alm);
				}
			}
		}
	}
	else
	{//常开
		if(pSysCfg->byFlag_YXType &((1<<(byYXNo2-1))))
		{
			pSysCfg->byFlag_YXType		&= ~(1<<(byYXNo2-1));
			if(pRI->byYXStatus & (1<<(byYXNo2-1)))
			{
				if(byYXNo2 == YX_DOOR)
					mpCSGWriteAlmARD2(0,1,indw(MREG_Y2KSECS),1);
				else
				{
					Alm.byStatus	= 1;
					Alm.dwTime		= indw(MREG_Y2KSECS);
					Alm.wMPNo		= 0;
					Alm.byType		= 9;	
					Alm.byAlmNo		= 0x39;
					Alm.Ard.Ard9.dwOldYX	= pRI->byYXStatus;
					Alm.Ard.Ard9.dwNewStatus= pRI->byYXStatus|(1<<(byYXNo2-1));
					csgWriteAlm(0,&Alm);
				}
			}
		}
	}
	FreshPara(FLAG_SYS);
#endif
	return TRUE;
}

BOOL sys_CSGGetYXType(BYTE byYXNo,BYTE *pbyType)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byYXNo2=byYXNo;

	if(byYXNo2 >= MAX_YX_INPUT)
		return FALSE;
	if(byYXNo == 0)
		byYXNo2		= YX_DOOR;

	if(pSysCfg->byFlag_YXType & (1<<(byYXNo2-1)))
	{
		*pbyType	= 1;	
	}
	else
		*pbyType	= 0;
	return TRUE;
}

BOOL sys_CSGFDJSParaWrite(BYTE byValid,BYTE byJSNum,BYTE byBroadInterval,BYTE byJSInterval,TTime *pTimeS,TTime *pTimeE)
{
	TSysCfg *pSyscfg = &gSysCfg;
	if(!TimeIsValid(pTimeS))
		return FALSE;
	if(!TimeIsValid(pTimeE))
		return FALSE;
	if((byValid != 0)&&(byValid != 1))
		return FALSE;
	pSyscfg->byFDJSValid = byValid;
	pSyscfg->byFDJSNum = byJSNum;
	pSyscfg->byFDBroadInterval = byBroadInterval;
	pSyscfg->byFDJSInterval = byJSInterval;
	pSyscfg->dwFDJSStartTime = Time2Sec(pTimeS);
	pSyscfg->dwFDJSEndTime = Time2Sec(pTimeE);
	FreshPara(FLAG_SYS_CSG);

	return TRUE;
}
BOOL sys_CSGFDJSParaRead(BYTE *byValid,BYTE *byJSNum,BYTE *byBroadInterval,BYTE *byJSInterval,TTime *pTimeS,TTime *pTimeE)
{
	TSysCfg *pSyscfg = &gSysCfg;
	if(pSyscfg->byFDJSValid == 1)
		*byValid = TRUE;
	else
		*byValid = FALSE;
	*byJSNum = pSyscfg->byFDJSNum;
	*byBroadInterval = pSyscfg->byFDBroadInterval;
	*byJSInterval = pSyscfg->byFDJSInterval;
	Sec2Time(pSyscfg->dwFDJSStartTime,pTimeS);
	Sec2Time(pSyscfg->dwFDJSEndTime,pTimeE);

	return TRUE;
}

BOOL sys_CSGJSCfgWrite(WORD wMPNo,WORD wRelTime)
{
TMP *pMP;
TSysCfg *pSysCfg=&gSysCfg;
	if(wMPNo == 0xFFFF)
	{
		pSysCfg->wJSMPNo = wMPNo;
		pSysCfg->wJSrelativeTime = wRelTime;
		byJSTime = 0x0F;
		StartBoradCastTime(wRelTime);
		return TRUE;
	}
	else 
	{
		if(wMPNo >= MAX_MP_NUM)
			return FALSE;
		pMP = pGetMP(wMPNo);
		if(NULLP == pMP)
			return FALSE;
		if(!pMP->byValid)
			return FALSE;
		if(pMP->Cfg.Met.byPortNo > 8)
			return FALSE;
		byJSTime |= 1<<(pMP->Cfg.Met.byPortNo-1);
		pSysCfg->wJSMPNo = wMPNo;
		pSysCfg->wJSrelativeTime = wRelTime;
		return TRUE;
	}
}
BOOL sys_CSGJSCfgRead(WORD *pPara)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI=0;
	pPara[byI++] = pSysCfg->wJSMPNo;
	pPara[byI++] = pSysCfg->wJSrelativeTime;
	return TRUE;
}

#if(MAX_YK_NUM)
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgYK
//	函数功能 : 配置遥控开关
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgYK(BYTE byYKNo,BYTE byType)
{
TSysCfg *pSysCfg=&gSysCfg;

	if(byYKNo >= MAX_YK_NUM)
		return FALSE;
	if(byType)//跳闸
		return ykSet(byYKNo,pSysCfg->wMins_YKAlm,pSysCfg->wMins_YKTime);
	else
		return ykClr(byYKNo);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgYKSw
//	函数功能 : 配置遥控轮次
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byYKNo,
//				BYTE bySwNo
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgYKSw(BYTE byYKNo,BYTE bySwNo)
{
TSysCfg *pSysCfg=&gSysCfg;

	if(((BYTE)(bySwNo-1) >= MAX_YK_NUM)
		||((BYTE)(byYKNo-1) >= MAX_YK_NUM))
		return FALSE;
	pSysCfg->Sw2YK[bySwNo-1]	= byYKNo;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGGetYKSw(BYTE byYKNo,BYTE *pbySwNo)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	if((BYTE)(byYKNo-1) >= MAX_YK_NUM)
		return FALSE;
	for(byI=0;byI<MAX_YK_NUM;byI++)
	{
		if(pSysCfg->Sw2YK[byI]	== byYKNo)
		{
			*pbySwNo	= (BYTE)(byI+1);
			return TRUE;
		}
	}	
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgYKTime
//	函数功能 : 配置遥控时间参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月16日
//	返 回 值 : BOOL
//	参数说明 : 
//				BYTE byNo, 0-拉闸时间，1-告警时间
//				WORD wTime(hhmm)
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgYKTime(BYTE byNo,WORD wTime)
{
TSysCfg *pSysCfg=&gSysCfg;
WORD wMins;
	
	if(byNo == 0)
	{
		wMins	= Bcd2Bin(HIBYTE(wTime))*60+Bcd2Bin(LOBYTE(wTime));
		pSysCfg->wMins_YKTime	= wMins;	
	}	
	else if(byNo == 1)
		pSysCfg->wMins_YKAlm	= Bcd2Bin((BYTE)wTime);
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGGetYKTime(BYTE byNo,WORD *pwTime)
{
TSysCfg *pSysCfg=&gSysCfg;

	if(byNo == 0)
		*pwTime	= MW(Bin2Bcd((BYTE)(pSysCfg->wMins_YKTime/60)),Bin2Bcd((BYTE)(pSysCfg->wMins_YKTime%60)));	
	else if(byNo == 1)
		*pwTime	= Bin2Bcd((BYTE)(pSysCfg->wMins_YKAlm));	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgStatus
//	函数功能 : 配置状态
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月16日
//	返 回 值 : void
//	参数说明 : BYTE byNo,0-保电投入,1-功控投入,2-月电量控有效，3-购电控有效,4-厂休控有效
//				BYTE byType
///////////////////////////////////////////////////////////////
void sys_CSGCfgStatus(BYTE byNo,BYTE byType)
{
TSysCfg *pSysCfg=&gSysCfg;

	if(byNo == 0)
	{
		if(byType)	
		{
			pSysCfg->dwMins_BD	= 0;
			pSysCfg->wFlag_Ctrl |= (1<<byNo);
			gpSysData->byBDFlag = 0;
			g_dwCSG2015Flag |= BIT0;	//重新计算离线时间 维护口解除
			popInfoWrite(1,0,0);
			mpCSGWriteCtrlEvent(0,2);
		}	
		else //if((indw(MREG_Y2KSECS) - gpSysData->dwStartTime) > 15*60)
		{
			pSysCfg->wFlag_Ctrl &= ~(1<<byNo);
			gpSysData->byBDFlag = 0x1F;
			popInfoWrite(2,0,0);
			mpCSGWriteCtrlEvent(0,3);
		}
		FreshPara(FLAG_SYS_CSG);
	}
	else if(byNo == 1)
	{//功率控
		grp_CfgCtrlStatus(GRP_PK,0,byType,0);		
	}
	else if(byNo == 2)
	{//月电量控
		grp_CfgCtrlStatus(GRP_EK,4,byType,0);		
	}	
	else if(byNo == 3)
	{//购电控
		grp_CfgCtrlStatus(GRP_EK,5,byType,0);		
	}	
	else if(byNo == 4)
	{//厂休控
		grp_CfgCtrlStatus(GRP_PK,1,byType,0);		
	}		
}

BOOL sys_CSGGetStatus(BYTE byNo,BYTE *pbyStatus)
{
TSysCfg *pSysCfg=&gSysCfg;

	if(byNo == 0)
	{
		if(pSysCfg->wFlag_Ctrl & (1<<byNo))	
			*pbyStatus	= 1;
		else
			*pbyStatus	= 0;
	}
	else if(byNo == 1)
	{//功率控
		grp_GetCtrlStatus(GRP_PK,0,pbyStatus,0);		
	}
	else if(byNo == 2)
	{//月电量控
		grp_GetCtrlStatus(GRP_EK,4,pbyStatus,0);		
	}	
	else if(byNo == 3)
	{//购电控
		grp_GetCtrlStatus(GRP_EK,5,pbyStatus,0);		
	}
	else if(byNo == 4)
	{//厂休控
		grp_GetCtrlStatus(GRP_PK,1,pbyStatus,0);		
	}	
	return TRUE;
}

void sys_BDCtrl(DWORD dwCtrl)
{//保电控制，不带文件写
TSysCfg *p=&gSysCfg;
	
	if(dwCtrl == ON)
	{
		popInfoWrite(1,0,0);
		p->wFlag_Ctrl	|= BIT0;
	}
	else
	{
		popInfoWrite(2,0,0);
		p->wFlag_Ctrl	&= ~BIT0;
	}
	FreshPara(FLAG_SYS_CSG);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgCtrlSw
//	函数功能 : 配置控制轮次标识
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月19日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo, 0-功控轮次，1-月电控轮次，2-购电控轮次
//				BYTE bySwFlag
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgCtrlSw(BYTE byNo,BYTE bySwFlag)
{
DWORD dwPara=bySwFlag;

	if(byNo == 0)
		grp_ParaWrite(GRP_PK,BIT1,&dwPara);
	else if(byNo == 1)
		grp_ParaWrite(GRP_EK,BIT2,&dwPara);
	else if(byNo == 2)
		grp_ParaWrite(GRP_EK,BIT3,&dwPara);
	return TRUE;
}

BOOL sys_CSGGetCtrlSw(BYTE byNo,BYTE *pbySwFlag)
{
DWORD dwPara;

	if(byNo == 0)
		grp_ParaRead(GRP_PK,BIT1,&dwPara);
	else if(byNo == 1)
		grp_ParaRead(GRP_EK,BIT2,&dwPara);
	else if(byNo == 2)
		grp_ParaRead(GRP_EK,BIT3,&dwPara);
	*pbySwFlag	= (BYTE)dwPara;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGFKParaWrite
//	函数功能 : 南网控制相关参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月22日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo,
//				DWORD dwVal
///////////////////////////////////////////////////////////////
BOOL sys_CSGFKParaWrite(BYTE byNo,DWORD dwVal)
{
TSysCfg *p=&gSysCfg;
DWORD dwTime;

	if(byNo == 0)
	{//功控告警时间
		dwTime	= Bcd2Bin(LLBYTE(dwVal))+Bcd2Bin(LHBYTE(dwVal))*60+Bcd2Bin(HLBYTE(dwVal))*3600;
		p->dwSecs_PKJumpAlm	= dwTime;
		FreshPara(FLAG_SYS_CSG);
	}	
	else if(byNo == 1)
	{//功控恢复时间
		dwTime	= Bcd2Bin(LLBYTE(dwVal))+Bcd2Bin(LHBYTE(dwVal))*60+Bcd2Bin(HLBYTE(dwVal))*3600;
		p->dwSecs_PKResume	= dwTime;
		FreshPara(FLAG_SYS_CSG);
	}	
	else if(byNo == 2)
	{//功控浮动系数
		p->wPer_PKCoft		= (WORD)(((BYTE)(dwVal&0x7F))*100);
		if(dwVal & BIT7)
			p->byDir_PKCoft	= 1;
		else
			p->byDir_PKCoft	= 0;
		FreshPara(FLAG_SYS_CSG);
	}
	else if(byNo == 3)
	{//月电量控浮动系数
		p->wPer_MEKCoft		= (WORD)((BYTE)(dwVal&0x7F))*100;//(WORD)(Bcd2Bin((BYTE)(dwVal&0x7F))*100);
		if(dwVal & BIT7)
			p->byDir_MEKCoft= 1;
		else
			p->byDir_MEKCoft= 0;
		FreshPara(FLAG_SYS_CSG);
	}
	else if(byNo == 4)
	{//保安定值
		if((p->wFlag_Ctrl&BIT3)==0)
		{//非剔除投入情况下可以设置保安定值
			p->nPower_Safe		= (DWORD)(DWBcd2Bin(dwVal)*10);//100
		}
		FreshPara(FLAG_SYS_CSG);
	}
	else if(byNo == 5)
	{//临时限电	
		DWORD dwArg0=MDW(0,Bcd2Bin(HLBYTE(dwVal)),Bcd2Bin(LHBYTE(dwVal)),Bcd2Bin(LLBYTE(dwVal)));
		grp_CfgCtrlStatus(GRP_PK,3,HHBYTE(dwVal),dwArg0);
	}
	else if(byNo == 6)
	{//滑差时间
		DWORD dwTmp=Bcd2Bin((BYTE)dwVal);
		grp_ParaWrite(GRP_PK,BIT0,&dwTmp);
	}
	else if(byNo == 7)
	{//月电量控定值
		DWORD dwTmp=DWBcd2Bin(dwVal);
		TGrp *pGrp=pGetGrp(GRP_EK);
		pGrp->nDD_MonFix	= dwTmp;
		FreshPara(FLAG_GRP);
	}
	else if(byNo == 8)
	{//月电量控轮次电量
		DWORD dwTmp=DWBcd2Bin(dwVal);
		TGrp *pGrp=pGetGrp(GRP_EK);
		pGrp->nDD_SWSkp	= dwTmp;
		FreshPara(FLAG_GRP);		
	}	
	return TRUE;
}

BOOL sys_CSGFKParaRead(BYTE byNo,DWORD *pdwVal)
{
TSysCfg *p=&gSysCfg;
DWORD dwTime;

	if(byNo == 0)
	{//功控告警时间
		dwTime	= MDW(0,Bin2Bcd((BYTE)(p->dwSecs_PKJumpAlm/3600)),Bin2Bcd((BYTE)((p->dwSecs_PKJumpAlm%3600)/60)),Bin2Bcd((BYTE)(p->dwSecs_PKJumpAlm%60)));
		*pdwVal	= dwTime;
	}	
	else if(byNo == 1)
	{//功控恢复时间
		dwTime	= MDW(0,Bin2Bcd((BYTE)(p->dwSecs_PKResume/3600)),Bin2Bcd((BYTE)((p->dwSecs_PKResume%3600)/60)),Bin2Bcd((BYTE)(p->dwSecs_PKResume%60)));
		*pdwVal	= dwTime;
	}	
	else if(byNo == 2)
	{//功控浮动系数		
		*pdwVal	= ((BYTE)(p->wPer_PKCoft/100))&0x7F;
		if(p->byDir_PKCoft)
			*pdwVal	|= BIT7;
	}
	else if(byNo == 3)
	{//月电量控浮动系数
		*pdwVal	= (BYTE)(p->wPer_MEKCoft/100)&0x7F;//Bin2Bcd((BYTE)(p->wPer_MEKCoft/100))&0x7F;
		if(p->byDir_MEKCoft)
			*pdwVal	|= BIT7;		
	}
	else if(byNo == 4)
	{//保安定值
		*pdwVal	= DWBin2Bcd(p->nPower_Safe/10);		
	}
	else if(byNo == 5)
	{//临时限电	
		BYTE byStatus;
		DWORD dwArg0=0;		
		grp_GetCtrlStatus(GRP_PK,3,&byStatus,&dwArg0);
		*pdwVal	= MDW(byStatus,Bin2Bcd(HLBYTE(dwArg0)),Bin2Bcd(LHBYTE(dwArg0)),Bin2Bcd(LLBYTE(dwArg0)));
	}
	else if(byNo == 6)
	{//滑差时间
		DWORD dwTmp;
		grp_ParaRead(GRP_PK,BIT0,&dwTmp);
		*pdwVal	= Bin2Bcd((BYTE)dwTmp);
	}
	else if(byNo == 7)
	{//月电量控定值		
		TGrp *pGrp=pGetGrp(GRP_EK);		
		*pdwVal	= DWBin2Bcd(pGrp->nDD_MonFix);
	}
	else if(byNo == 8)
	{//月电量控轮次电量
		TGrp *pGrp=pGetGrp(GRP_EK);				
		*pdwVal	= DWBin2Bcd(pGrp->nDD_SWSkp);
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGCfgGrp
//	函数功能 : 配置总加组
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月23日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo,0-功控，1-电控
//				BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL sys_CSGCfgGrp(BYTE byNo,BYTE *pBuf)
{
TGrpCfg Cfg={0};
BYTE byI,byLen=0;
WORD wMPNo;

	if(byNo == 0)
		Cfg.byNo	= GRP_PK;
	else
		Cfg.byNo	= GRP_EK;
	Cfg.byMPNum	= 0;
	Cfg.byCSGAddFlag= pBuf[0];	
	for(byI=0;byI<8;byI++)
	{
		wMPNo	= MW(pBuf[byI*2+2],pBuf[byI*2+1]);
		Cfg.MP[8+byI]	= wMPNo;//8+目的是招测使用
		if(wMPNo == 0xFFFF)
			continue;
		Cfg.MP[Cfg.byMPNum]	= WBcd2Bin(wMPNo);
		if(pBuf[0] & (1<<byI))
			Cfg.AddFlag[Cfg.byMPNum]	= 0;
		else
			Cfg.AddFlag[Cfg.byMPNum]	= BIT7;
		Cfg.byMPNum++;
	}
	return grp_Add(&Cfg);
}

BOOL sys_CSGGetGrpCfg(BYTE byNo,BYTE *pBuf)
{
TGrpCfg Cfg={0};
BYTE byI,byLen=0,byGRPNo;

	if(byNo == 0)
		byGRPNo	= GRP_PK;
	else
		byGRPNo	= GRP_EK;
	grp_Get(byGRPNo,&Cfg);
	pBuf[0]		= Cfg.byCSGAddFlag;
	for(byI=0;byI<8;byI++)
	{
		pBuf[byI*2+1]	= LOBYTE(Cfg.MP[8+byI]);
		pBuf[byI*2+2]	= HIBYTE(Cfg.MP[8+byI]);
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGEKTmParaWrite
//	函数功能 : 购电控参数操作
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月24日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo,
//				BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL sys_CSGEKTmParaWrite(BYTE byNo,BYTE *pBuf)
{
TGrp *pGrp=pGetGrp(GRP_EK);
TGRPSData *p=gpGRPSData;

	if(byNo == 0)
	{//购电量控制
		if(pGrp->dwBEKSheetNo != pBuf[4])
		{
			DWORD dwTmp;
			long nLeftDD;
			pGrp->dwBEKSheetNo	= pBuf[4];			
			pGrp->byBEKFlag		= (pBuf[3]>>4)&0x0F;
			dwTmp				= MDW((BYTE)(pBuf[3]&0x0F),pBuf[2],pBuf[1],pBuf[0]);
			pGrp->nDD_BEK		= DWBcd2Bin(dwTmp);
			if(grpReadLeftDD(GRP_EK,&nLeftDD))
			{
				if(pGrp->byBEKFlag)	
					nLeftDD	-= pGrp->nDD_BEK;
				else
					nLeftDD	+= pGrp->nDD_BEK;
				p->LeftDD[1] = nLeftDD;		
				pGrp->nDD_BEKAlarm	= nLeftDD/5;
				grpWriteLeftDD(GRP_EK,nLeftDD);
			}
#if(MOS_MSVC)
			p->LeftDD[1] = pGrp->nDD_BEK;			
#endif
			FreshPara(FLAG_GRP);
		}
		else
			return FALSE;
	}
	else if(byNo == 1)
	{//购电量控制 剩余电量
		DWORD dwTmp;
		long nLeftDD=Bcd2Bin((BYTE)(pBuf[4]&0x0f));
		nLeftDD	*= 100000000;
		dwTmp	= MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
		dwTmp = DWBcd2Bin(dwTmp);
		nLeftDD		+= dwTmp;
		if(pBuf[4] & 0xf0)
			nLeftDD	= 0-nLeftDD;
		pGrp->nLEFT_BEK = nLeftDD;
		nLeftDD /= 10;//电控计算是1kw级别
		p->LeftDD[1] = nLeftDD;
		grpWriteLeftDD(GRP_EK,nLeftDD);
		pGrp->nDD_BEKAlarm	= nLeftDD/5;
		FreshPara(FLAG_GRP);
	}
	else if(byNo == 2)
	{//终端电能量费率时段和费率数
		TSysCfg *pSysCfg=&gSysCfg;
		BYTE byI;
		pSysCfg->EkTM.byFvNum	= Bcd2Bin(pBuf[0]);
		for(byI=0;byI<48;byI++)
		{
			pSysCfg->EkTM.Type_TM[byI]	= Bcd2Bin(pBuf[byI+1]);
		}
		FreshPara(FLAG_SYS_CSG);
	}	
	return TRUE;
}

BOOL sys_CSGEKTmParaRead(BYTE byNo,BYTE *pBuf)
{
TGrp *pGrp=pGetGrp(GRP_EK);

	if(byNo == 0)
	{//购电量控制
		DWORD dwTmp;
		pBuf[4]	= (BYTE)pGrp->dwBEKSheetNo;			
		pGrp->byBEKFlag		= (pBuf[3]>>4)&0x0F;
		dwTmp	= DWBin2Bcd(pGrp->nDD_BEK);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		pBuf[3]	= HHBYTE(dwTmp);
		pBuf[3]	|= ((pGrp->byBEKFlag<<4) & 0xF0);		
	}
	else if(byNo == 1)
	{//购电量控制
		DWORD dwTmp;
		long nLeftDD;
//		grpReadLeftDD(GRP_EK,&nLeftDD);
		nLeftDD = pGrp->nLEFT_BEK;
		if(nLeftDD < 0)
		{
			nLeftDD	= 0-nLeftDD;
			pBuf[4]	= Bin2Bcd((BYTE)(nLeftDD/100000000)) | 0x10;
		}
		else
			pBuf[4]	= Bin2Bcd((BYTE)(nLeftDD/100000000));
		
		nLeftDD	%= 100000000;
		dwTmp	= DWBin2Bcd(nLeftDD);
		pBuf[0]	= LLBYTE(dwTmp);
		pBuf[1]	= LHBYTE(dwTmp);
		pBuf[2]	= HLBYTE(dwTmp);
		pBuf[3]	= HHBYTE(dwTmp);
	}
	else if(byNo == 2)
	{//终端电能量费率时段和费率数
		TSysCfg *pSysCfg=&gSysCfg;
		BYTE byI;
		pBuf[0]	= Bin2Bcd(pSysCfg->EkTM.byFvNum);
		for(byI=0;byI<48;byI++)
		{
			pBuf[byI+1]	= Bin2Bcd(pSysCfg->EkTM.Type_TM[byI]);
		}		
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGFRParaWrite
//	函数功能 : 厂休控定值
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年6月25日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pPara
///////////////////////////////////////////////////////////////
BOOL sys_CSGFRParaWrite(BYTE *pBuf)
{
TGrp *pGrp=pGetGrp(GRP_PK);
DWORD dwTmp=MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
WORD wTmp;

	dwTmp	= DWBcd2Bin(dwTmp);
	if(pBuf[4]&0x0F)
		pGrp->nPower_FRFix	= 0-dwTmp;
	else
		pGrp->nPower_FRFix	= dwTmp;
	//厂休控限电起始日期
	pGrp->wMins_FRStart	= Bcd2Bin(pBuf[6])*60+Bcd2Bin(pBuf[5]);		
	//限电时间
	wTmp		= MW(pBuf[8],pBuf[7]);
	pGrp->wMins_XD		= WBcd2Bin(wTmp);			
	//厂休限电标志(D1~D7代表周一到周日),
	pGrp->byFlag_FRXD	= pBuf[9];							
	FreshPara(FLAG_GRP);
	return TRUE;
}

BOOL sys_CSGFRParaRead(BYTE *pBuf)
{
TGrp *pGrp=pGetGrp(GRP_PK);
DWORD dwTmp;
WORD wTmp;

	if(pGrp->nPower_FRFix < 0)
	{
		pBuf[4]	= 1;
		dwTmp	= 0-pGrp->nPower_FRFix;
	}	
	else
	{
		dwTmp	= pGrp->nPower_FRFix;
		pBuf[4] = 0x00;
	}
	dwTmp	= DWBin2Bcd(dwTmp);
	pBuf[0]	= LLBYTE(dwTmp);
	pBuf[1]	= LHBYTE(dwTmp);
	pBuf[2]	= HLBYTE(dwTmp);
	pBuf[3]	= HHBYTE(dwTmp);
	//厂休控限电起始日期
	pBuf[5]	= Bin2Bcd((BYTE)(pGrp->wMins_FRStart%60));
	pBuf[6]	= Bin2Bcd((BYTE)(pGrp->wMins_FRStart/60));
	//限电时间	
	wTmp	= WBin2Bcd(pGrp->wMins_XD);			
	pBuf[7]	= LOBYTE(wTmp);
	pBuf[8]	= HIBYTE(wTmp);
	//厂休限电标志(D1~D7代表周一到周日),
	pBuf[9]	= pGrp->byFlag_FRXD;					
	return TRUE;
}
#if (MD_LPK101 == YES)
BOOL sys_CSGGetLPKPara(DWORD dwFlag,BYTE *pData)
{
TSysCfg *p = (TSysCfg*)&gSysCfg;
BYTE byI;

	for(byI = 0; byI < 32; byI++)
	{
		switch(dwFlag&(1 << byI))
		{
		case BIT0:	memcpy(pData,&p->dwLPKRFAddr,4);	break;
		case BIT1:  memcpy(pData,&p->wFValue,2);		break;
		case BIT2:	memcpy(pData,&p->byFCpTType,1);		break;
		case BIT3:	memcpy(pData,&p->byFTCnt,1);		break;
		case BIT4:	memcpy(pData,&p->wCmpMPNo,2);		break;
		default:										break;
		}
		if(!(dwFlag&((~(1 << byI)) ^ ((1 << byI) - 1))))
		{
			break;
		}
	}
	return TRUE;
}
BOOL sys_CSGSetLPKPara(DWORD dwFlag,const BYTE *pData)
{
TSysCfg *p = (TSysCfg*)&gSysCfg;
BYTE byI;
DWORD dwTmp = 0;	
	for(byI = 0; byI < 32; byI++)
	{
		switch(dwFlag&(1 << byI))
		{
		case BIT0:	
			{
				memcpy(&dwTmp,pData,4);
				if(dwTmp != p->dwLPKRFAddr)
				{
					p->dwLPKRFAddr = dwTmp;
					FINDICATORAddrSet();
				}
			}
			break;
		case BIT1:  memcpy(&p->wFValue,pData,2);		break;
		case BIT2:	memcpy(&p->byFCpTType,pData,1);		break;
		case BIT3:	memcpy(&p->byFTCnt,pData,1);		break;
		case BIT4:	memcpy(&p->wCmpMPNo,pData,2);		break;
		default:										break;
		}
		if(!(dwFlag&((~(1 << byI)) ^ ((1 << byI) - 1))))
		{
			break;
		}
	}
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}
#endif
#endif//YK_NUM
#if((MAX_YK_NUM)||(MT_MODULE == MT_DF6204))
///////////////////////////////////////////////////////////////
//	函 数 名 : sys_CSGPKTmParaWrite
//	函数功能 : 功控时段参数
//	处理过程 : 
//	备    注 : 南网的定值单位0.01KW(和国网差100倍)
//	作    者 : jiangjy
//	时    间 : 2015年6月24日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNo,0--时段数
//				BYTE byPKTMNo--功控时段序列
//				BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL sys_CSGPKTmParaWrite(BYTE byNo,BYTE byPKTMNo,BYTE *pBuf)
{
TPkTM PkTm;

	sys_PKTmParaRead(byPKTMNo,&PkTm);
	if(byNo == 0)
	{//时段数
		PkTm.byTmNum	= Bcd2Bin(pBuf[0]);
		if(PkTm.byTmNum > 8)
			PkTm.byTmNum	= 8;
	}
	else if((byNo >= 1)&&(byNo < 9))
	{//时段byNo
		PkTm.awStartMin[byNo-1]	= Bcd2Bin(pBuf[1])*60+Bcd2Bin(pBuf[0]);
		if(pBuf[2])
			PkTm.byTMValid	|= (1<<(byNo-1));
		else
			PkTm.byTMValid	&= ~(1<<(byNo-1));
		PkTm.adwFixVal[byNo-1]	= MDW(pBuf[6],pBuf[5],pBuf[4],pBuf[3]);
		PkTm.adwFixVal[byNo-1]	= DWBcd2Bin(PkTm.adwFixVal[byNo-1])*10;//
	}
	else if(byNo == 9)
	{//执行时间
		PkTm.TimeStart.Mon	= Bcd2Bin(pBuf[1]);
		PkTm.TimeStart.Day	= Bcd2Bin(pBuf[0]);
		PkTm.TimeEnd.Mon	= Bcd2Bin(pBuf[3]);
		PkTm.TimeEnd.Day	= Bcd2Bin(pBuf[2]);
		PkTm.byFreq			= pBuf[8];
		PkTm.dwFlag			= MDW(pBuf[7],pBuf[6],pBuf[5],pBuf[4]);
	}
	sys_PKTmParaWrite(byPKTMNo,&PkTm);
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGPKTmParaRead(BYTE byNo,BYTE byPKTMNo,BYTE *pBuf)
{
TPkTM PkTm;
DWORD dwTmp;

	if(!sys_PKTmParaRead(byPKTMNo,&PkTm))
		return FALSE;
	if(byNo == 0)
	{//时段数
		pBuf[0]		= Bin2Bcd(PkTm.byTmNum);
	}
	else if((byNo >= 1)&&(byNo < 9))
	{//时段byNo
		pBuf[0]		= Bin2Bcd((BYTE)(PkTm.awStartMin[byNo-1]%60));
		pBuf[1]		= Bin2Bcd((BYTE)(PkTm.awStartMin[byNo-1]/60));
		if(PkTm.byTMValid & (1<<(byNo-1)))	
			pBuf[2]	= 1;
		else
			pBuf[2]	= 0;		
		dwTmp		= DWBin2Bcd(PkTm.adwFixVal[byNo-1]/10);
		pBuf[3]		= LLBYTE(dwTmp);
		pBuf[4]		= LHBYTE(dwTmp);
		pBuf[5]		= HLBYTE(dwTmp);
		pBuf[6]		= HHBYTE(dwTmp);
	}
	else if(byNo == 9)
	{//执行时间
		pBuf[1]		= Bin2Bcd(PkTm.TimeStart.Mon);
		pBuf[0]		= Bin2Bcd(PkTm.TimeStart.Day);
		pBuf[3]		= Bin2Bcd(PkTm.TimeEnd.Mon);
		pBuf[2]		= Bin2Bcd(PkTm.TimeEnd.Day);
		pBuf[8]		= PkTm.byFreq;
		pBuf[4]		= LLBYTE(PkTm.dwFlag);
		pBuf[5]		= LHBYTE(PkTm.dwFlag);
		pBuf[6]		= HLBYTE(PkTm.dwFlag);
		pBuf[7]		= HHBYTE(PkTm.dwFlag);
	}
	return TRUE;
}
#endif
#if(MT_MODULE == MT_DF6204)
BOOL sys_CSGPParaWrite(BYTE byNo,DWORD dwVal)
{
TSysCfg *p=&gSysCfg;
	
	if(byNo == 0)
	{
		p->nPower_Safe	= (DWORD)(DWBcd2Bin(dwVal)*10);//100
	}
	else if(byNo == 1)
	{//功控浮动系数
		p->wPer_PKCoft		= (WORD)(((BYTE)(dwVal&0x7F))*100);
		if(dwVal & BIT7)
			p->byDir_PKCoft	= 1;
		else
			p->byDir_PKCoft	= 0;
	}
	else if(byNo == 2)
	{
		if(dwVal)
			p->wFlag_Ctrl |= BIT15;
		else
			p->wFlag_Ctrl &= ~BIT15;
	}
	else if(byNo == 3)
	{
		if(dwVal)
			p->wFlag_Ctrl |=BIT0;
		else
			p->wFlag_Ctrl &= ~BIT0;
	}
	else
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGPParaRead(BYTE byNo,DWORD *pdwVal)
{
TSysCfg *p=&gSysCfg;

	if(byNo == 0)
		*pdwVal	= DWBin2Bcd(p->nPower_Safe/10);
	else if(byNo == 1)
	{//功控浮动系数		
		*pdwVal	= ((BYTE)(p->wPer_PKCoft/100))&0x7F;
		if(p->byDir_PKCoft)
			*pdwVal	|= BIT7;
	}
	else if(byNo == 2)
	{
		if(p->wFlag_Ctrl&BIT15)
			*pdwVal = 1;
		else
			*pdwVal = 0;
	}
	else if(byNo == 3)
	{
		if(p->wFlag_Ctrl&BIT0)
			*pdwVal = 1;
		else
			*pdwVal = 0;
	}
	else
		return FALSE;
	return TRUE;
}
#endif
BOOL sys_CSGCTParaWrite(WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		p->dwCTInfo[0] = pPara[byI++];
	if(wFlag & BIT1)
		p->dwCTInfo[1] = pPara[byI++];
	if(wFlag & BIT2)	
		p->dwCTInfo[2] = pPara[byI++];
	if(byI == 0)
		return FALSE;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}

BOOL sys_CSGCTParaRead(WORD wFlag,DWORD *pPara)
{
TSysCfg *p=&gSysCfg;
BYTE byI=0;

	if(wFlag & BIT0)
		pPara[byI++]	= p->dwCTInfo[0];
	if(wFlag & BIT1)
		pPara[byI++]	= p->dwCTInfo[1];
	if(wFlag & BIT2)	
		pPara[byI++]	= p->dwCTInfo[2];
	if(byI == 0)
		return FALSE;
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////////////////////
BOOL sys_CommDelayPara_Write(DWORD dwDelaySec)
{
TSysCfg *p=&gSysCfg;
	dwDelaySec = DWBcd2Bin(dwDelaySec);
	p->dwCommDelaySec = dwDelaySec;
	FreshPara(FLAG_SYS_CSG);
	return TRUE;
}
BOOL sys_CommDelayPara_Read(DWORD *dwDelaySec)
{
TSysCfg *p=&gSysCfg;
	*dwDelaySec = p->dwCommDelaySec;
	return TRUE;
}

#endif
