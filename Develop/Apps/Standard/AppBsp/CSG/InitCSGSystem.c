///////////////////////////////////////////////////////////////
//	文 件 名 :InitCSGSystem.c
//	文件功能 :南网专用系统参数
//	作    者 : jiangjy
//	创建时间 : 2015年3月27日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
YBJ 2015-09-01 增加与101规约有关的部分参数存储 
*//////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
TSysCfg gSysCfg;

static BOOL SysCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byJ;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 173)	
		return FALSE;

	AR_Read(hAR,pSysCfg->MediumType,3);	//通信介质类型
	AR_Read(hAR,pSysCfg->AmlUpMask,32);
	AR_Read(hAR,pSysCfg->AmlMask,32);
	AR_Read(hAR,pSysCfg->EventMask,32);

	pSysCfg->wAccountMDD	= AR_RW(hAR);
	pSysCfg->wAccountMHG	= AR_RW(hAR);
	pSysCfg->byAccountDayDD	= AR_RB(hAR);
	pSysCfg->byAccountDayHG	= AR_RB(hAR);
	pSysCfg->byCalNum		= AR_RB(hAR);	//运算量个数
	pSysCfg->dwCalValid		= AR_RDW(hAR);	//运算量有效标识
	pSysCfg->byDiffNum		= AR_RB(hAR);	//差动量个数
	pSysCfg->dwDiffValid	= AR_RDW(hAR);	//差动量有效标
	pSysCfg->dwMode_APQ		= AR_RDW(hAR);
	
	for(byJ=0;byJ<4;byJ++)	
	{
		pSysCfg->JLSlavePB[byJ]	= AR_RDW(hAR);
		pSysCfg->JLSCode[byJ]	= AR_RDW(hAR);
	}
	pSysCfg->dwJLMAddr		= AR_RDW(hAR);
	pSysCfg->dwJLSAddr		= AR_RDW(hAR);
	pSysCfg->dwJLMCode		= AR_RDW(hAR);
	pSysCfg->dwJLSCode		= AR_RDW(hAR);
	pSysCfg->bySec_MTxTimeOut = AR_RB(hAR);
	pSysCfg->bySec_STxTimeOut = AR_RB(hAR);
	pSysCfg->wJLCT			= AR_RW(hAR);
	pSysCfg->wJLPT			= AR_RW(hAR);
	return TRUE;
}

static BOOL ThresholdCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 16)	
		return FALSE;
	pSysCfg->byUp_Min		= AR_RB(hAR);			//过载判断时间
	pSysCfg->byUpRecv_Min	= AR_RB(hAR);			//过载恢复判断时间
	pSysCfg->byDwn_Min		= AR_RB(hAR);			//失压失流判断时间
	pSysCfg->byDwnRecv_Min	= AR_RB(hAR);			//失压失流恢复判断时间
	pSysCfg->byVErrSeq_Min	= AR_RB(hAR);			//电压逆相序判断时间
	pSysCfg->byVErrSeqRecv_Min = AR_RB(hAR);		//电压逆相序恢复判断时间
	pSysCfg->byRevPolar_Min	= AR_RB(hAR);			//电流反极性判断时间
	pSysCfg->byRevPolarRecv_Min = AR_RB(hAR);		//电流反极性恢复判断时间
	pSysCfg->byTimeErr_Min	= AR_RB(hAR);			//电表时钟异常阀值
	pSysCfg->byFlyErr		= AR_RB(hAR);			//电能表飞走阀值(缺省为10倍)
	pSysCfg->wDD_MetStop	= AR_RW(hAR);			//电表停走阀值(0.1KWh)
	pSysCfg->dwAlmDD		= AR_RDW(hAR);			//剩余金额不足阀值
	return TRUE;
}

static BOOL CjCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 6)	
		return FALSE;
	for(byI=0;(byI<MAX_DWONPORT_NUM)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->CJCfg[byI].dwCBStartTime	= AR_RDW(hAR);//过载判断时间
		pSysCfg->CJCfg[byI].byCjUnit		= AR_RB(hAR);//过载恢复判断时间
		pSysCfg->CJCfg[byI].byCjInterval	= AR_RB(hAR);//失压失流判断时间
	}
	return TRUE;
}

static BOOL CjMeterCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < (607*MAX_CJCFG_NUM))
		return FALSE;
	for(byI = 0;byI < MAX_CJCFG_NUM;byI++)
	{
		pSysCfg->MeterCJCfg[byI].byValid	= AR_RB(hAR);	//是否有效
		pSysCfg->MeterCJCfg[byI].wSaveNum	= AR_RW(hAR);	//存贮点个数
		pSysCfg->MeterCJCfg[byI].byMeterType= AR_RB(hAR);	//01-02-03 ff,其余值无效
		pSysCfg->MeterCJCfg[byI].byMeterAttr= AR_RB(hAR);	//重点用户属性
		pSysCfg->MeterCJCfg[byI].byDANum	= AR_RB(hAR);
		pSysCfg->MeterCJCfg[byI].byDINum	= AR_RB(hAR);	
		for(byJ=0;byJ<100;byJ++)
		{
			pSysCfg->MeterCJCfg[byI].awDA[byJ]	= AR_RW(hAR);
			pSysCfg->MeterCJCfg[byI].adwDI[byJ]	= AR_RDW(hAR);
		}
	}
	return TRUE;	
}

static BOOL CalcCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 30)	
		return FALSE;
	for(byI=0;(byI<MAX_CAL_NUM)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->CalCfgs[byI].dwDI	= AR_RDW(hAR);	
		pSysCfg->CalCfgs[byI].wMPNo	= AR_RW(hAR);	
		for(byJ=0;byJ<8;byJ++)
		{
			pSysCfg->CalCfgs[byI].AddFlag[byJ]	= AR_RB(hAR);	
			pSysCfg->CalCfgs[byI].awMPS[byJ]	= AR_RW(hAR);	
		}		
	}
	return TRUE;	
}

static BOOL DiffCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 16)	
		return FALSE;
	for(byI=0;(byI<MAX_DIFF_NUM)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->DiffCfgs[byI].dwDI			= AR_RDW(hAR);	
		pSysCfg->DiffCfgs[byI].wMP_Comp		= AR_RW(hAR);	
		pSysCfg->DiffCfgs[byI].wMP_ByComp	= AR_RW(hAR);	
		pSysCfg->DiffCfgs[byI].dwAbsErr		= AR_RDW(hAR);	
		pSysCfg->DiffCfgs[byI].wVal_Happen	= AR_RW(hAR);	
		pSysCfg->DiffCfgs[byI].wVal_Recv	= AR_RW(hAR);	
	}
	return TRUE;	
}

#if(MAX_YK_NUM)
static BOOL SwCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 1)	
		return FALSE;
	for(byI=0;(byI<MAX_YK_NUM)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->Sw2YK[byI]			= AR_RB(hAR);			
	}
	return TRUE;	
}

static BOOL CtrlCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 309)	
		return FALSE;
	pSysCfg->wMins_YKAlm	= AR_RW(hAR);
	pSysCfg->wMins_YKTime	= AR_RW(hAR);
	pSysCfg->wFlag_Ctrl		= AR_RW(hAR);
	pSysCfg->dwSecs_PKJumpAlm= AR_RDW(hAR);			//功控跳闸告警时间
	pSysCfg->dwSecs_PKResume= AR_RDW(hAR);			//功控跳闸恢复时间
	pSysCfg->wPer_PKCoft	= AR_RW(hAR);			//时段功控浮动系数
	pSysCfg->byDir_PKCoft	= AR_RB(hAR);
	pSysCfg->wPer_MEKCoft	= AR_RW(hAR);			//月电控浮动系数
	pSysCfg->byDir_MEKCoft	= AR_RB(hAR);
	pSysCfg->nPower_Safe	= AR_RDW(hAR);
	for(byI=0;byI<4;byI++)
	{
		pSysCfg->PkTM[byI].byTmNum			= AR_RB(hAR);//时段个数
		pSysCfg->PkTM[byI].TimeStart.Mon	= AR_RB(hAR);//时段执行开始时间
		pSysCfg->PkTM[byI].TimeStart.Day	= AR_RB(hAR);//时段执行开始时间
		pSysCfg->PkTM[byI].TimeEnd.Mon		= AR_RB(hAR);//时段执行结束时间
		pSysCfg->PkTM[byI].TimeEnd.Day		= AR_RB(hAR);//时段执行结束时间
		pSysCfg->PkTM[byI].byFreq			= AR_RB(hAR);//执行频率
		for(byJ=0;byJ<8;byJ++)
		{
			pSysCfg->PkTM[byI].awStartMin[byJ]	= AR_RW(hAR);
			pSysCfg->PkTM[byI].adwFixVal[byJ]	= AR_RDW(hAR);
		}
		pSysCfg->PkTM[byI].byTMValid= AR_RB(hAR);		//时段投入标识
		pSysCfg->PkTM[byI].dwFlag	= AR_RDW(hAR);		//标志omm
	}
	pSysCfg->EkTM.byFvNum	= AR_RB(hAR);
	AR_Read(hAR,pSysCfg->EkTM.Type_TM,48);			//时段的费率序号0~13
	return TRUE;	
}
#endif
#if(MD_LPK101 == YES)
static BOOL LPK101ParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
	
	if(pDH->wLen < 28)	
		return FALSE;
	pSysCfg->byFCpTType  = AR_RB(hAR);
	pSysCfg->byFTCnt	 = AR_RB(hAR);
	pSysCfg->wFValue	 = AR_RW(hAR);
	pSysCfg->wCmpMPNo	 = AR_RW(hAR);
	pSysCfg->dwLPKRFAddr = AR_RDW(hAR);
	pSysCfg->wSDCur = AR_RW(hAR);
	pSysCfg->wSDDelay = AR_RW(hAR);
	pSysCfg->wOverCur = AR_RW(hAR);
	pSysCfg->wOverDelay = AR_RW(hAR);
	pSysCfg->wJDPhaseDelay = AR_RW(hAR);
	pSysCfg->wJDPhaseratio = AR_RW(hAR);
	pSysCfg->wJDZDCur = AR_RW(hAR);
	pSysCfg->wCBackTime = AR_RW(hAR);
	pSysCfg->wRFMoTime = AR_RW(hAR);
	return TRUE;
}
#endif
#if(MT_MODULE == MT_DF6204)
static BOOL SDPParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 243)	
		return FALSE;
	pSysCfg->wPer_PKCoft	= AR_RW(hAR);			//时段功控浮动系数
	pSysCfg->byDir_PKCoft	= AR_RB(hAR);
	pSysCfg->nPower_Safe	= AR_RDW(hAR);
	for(byI=0;byI<4;byI++)
	{
		pSysCfg->PkTM[byI].byTmNum			= AR_RB(hAR);//时段个数
		pSysCfg->PkTM[byI].TimeStart.Mon	= AR_RB(hAR);//时段执行开始时间
		pSysCfg->PkTM[byI].TimeStart.Day	= AR_RB(hAR);//时段执行开始时间
		pSysCfg->PkTM[byI].TimeEnd.Mon		= AR_RB(hAR);//时段执行结束时间
		pSysCfg->PkTM[byI].TimeEnd.Day		= AR_RB(hAR);//时段执行结束时间
		pSysCfg->PkTM[byI].byFreq			= AR_RB(hAR);//执行频率
		for(byJ=0;byJ<8;byJ++)
		{
			pSysCfg->PkTM[byI].awStartMin[byJ]	= AR_RW(hAR);
			pSysCfg->PkTM[byI].adwFixVal[byJ]	= AR_RDW(hAR);
		}
		pSysCfg->PkTM[byI].byTMValid= AR_RB(hAR);		//时段投入标识
		pSysCfg->PkTM[byI].dwFlag	= AR_RDW(hAR);		//标志omm
	}
	return TRUE;	
}
#endif
#if(FUNC_AUTOMATER)
static BOOL SearchParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
	
	if(pDH->wLen < 10)	
		return FALSE;
	pSysCfg->AutoMater.byAutoStartFlag	= AR_RB(hAR);
	pSysCfg->AutoMater.dwautoTime		= AR_RDW(hAR);
	pSysCfg->AutoMater.byAutoHour		= AR_RB(hAR);
	pSysCfg->AutoMater.byAutoWaitTime	= AR_RB(hAR);

	pSysCfg->HandMater.byHMStartFlag	= AR_RB(hAR);
	pSysCfg->HandMater.byHMHour			= AR_RB(hAR);
	pSysCfg->HandMater.byHMWaitTime		= AR_RB(hAR);
	return TRUE;
}
#endif
static BOOL CTParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
	
	if(pDH->wLen < 12)	
		return FALSE;
	pSysCfg->dwCTInfo[0]  = AR_RDW(hAR);
	pSysCfg->dwCTInfo[1] 	= AR_RDW(hAR);
	pSysCfg->dwCTInfo[2] 	= AR_RDW(hAR);
	return TRUE;
}
static BOOL OtherExParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;

	if(pDH->wLen < 256)
		return FALSE;
	pSysCfg->byHreatTPFlag  = AR_RB(hAR);
	pSysCfg->dwCommDelaySec = AR_RDW(hAR);

	pSysCfg->byFDJSValid = AR_RB(hAR);
	pSysCfg->byFDJSNum = AR_RB(hAR);
	pSysCfg->byFDBroadInterval = AR_RB(hAR);
	pSysCfg->byFDJSInterval = AR_RB(hAR);
	pSysCfg->dwFDJSStartTime = AR_RDW(hAR);
	pSysCfg->dwFDJSEndTime = AR_RDW(hAR);
	
	pSysCfg->dwDMDataMode = AR_RDW(hAR);
	AR_Skip(hAR,235);

	return TRUE;
}

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return SysCfgRead(hAR,hPara,hDH);		//基本通信信息读
	case 2: return ThresholdCfgRead(hAR,hPara,hDH);	//阀值信息读
	case 3: return CjCfgRead(hAR,hPara,hDH);		//采集通道配置信息读
	case 4: return CjMeterCfgRead(hAR,hPara,hDH);	//抄表参数配置表
	case 5: return CalcCfgRead(hAR,hPara,hDH);		//运算量配置参数
	case 6: return DiffCfgRead(hAR,hPara,hDH);		//差动配置参数
#if(MAX_YK_NUM)		
	case 7: return SwCfgRead(hAR,hPara,hDH);		//轮次配置信息读
	case 8: return CtrlCfgRead(hAR,hPara,hDH);		//控制相关配置信息读
#endif
#if(MD_LPK101 == YES)
	case 9: return LPK101ParaRead(hAR,hPara,hDH);	//故障指示器参数 
#endif
	case 10:return CTParaRead(hAR,hPara,hDH);
#if(FUNC_AUTOMATER)
	case 11:return SearchParaRead(hAR,hPara,hDH);
#endif
#if(MT_MODULE == MT_DF6204)
	case 12: return SDPParaRead(hAR,hPara,hDH);
#endif
	case 13:return OtherExParaRead(hAR,hPara,hDH);	//扩展参数
	}
	return TRUE;
}

void InitCSGSysCfg(void)
{
TSysCfg *pCfg=&gSysCfg;
TParaRead PR;

	memset(pCfg->MetNoMP,0xFF,sizeof(WORD)*MAX_MP_NUM);
	PR.ipszFileName = "CSGCFG.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	ParaRead(&PR);
}

static BOOL SysCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byJ;

	AR_WW(hAR,173);
	AR_Write(hAR,pSysCfg->MediumType,3);			//通信介质类型
	AR_Write(hAR,pSysCfg->AmlUpMask,32);
	AR_Write(hAR,pSysCfg->AmlMask,32);
	AR_Write(hAR,pSysCfg->EventMask,32);

	AR_WW(hAR,pSysCfg->wAccountMDD);
	AR_WW(hAR,pSysCfg->wAccountMHG);
	AR_WB(hAR,pSysCfg->byAccountDayDD);
	AR_WB(hAR,pSysCfg->byAccountDayHG);
	AR_WB(hAR,pSysCfg->byCalNum);			//运算量个数
	AR_WDW(hAR,pSysCfg->dwCalValid);		//运算量有效标识
	AR_WB(hAR,pSysCfg->byDiffNum);			//差动量个数
	AR_WDW(hAR,pSysCfg->dwDiffValid);		//差动量有效标
	AR_WDW(hAR,pSysCfg->dwMode_APQ);
	for(byJ=0;byJ<4;byJ++)	
	{
		AR_WDW(hAR,pSysCfg->JLSlavePB[byJ]);
		AR_WDW(hAR,pSysCfg->JLSCode[byJ]);
	}
	AR_WDW(hAR,pSysCfg->dwJLMAddr);
	AR_WDW(hAR,pSysCfg->dwJLSAddr);
	AR_WDW(hAR,pSysCfg->dwJLMCode);
	AR_WDW(hAR,pSysCfg->dwJLSCode);
	AR_WB(hAR,pSysCfg->bySec_MTxTimeOut);
	AR_WB(hAR,pSysCfg->bySec_STxTimeOut);
	AR_WW(hAR,pSysCfg->wJLCT);
	AR_WW(hAR,pSysCfg->wJLPT);
	return TRUE;
}

static BOOL ThresholdCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;

	AR_WW(hAR,16);
	AR_WB(hAR,pSysCfg->byUp_Min);					//过载判断时间
	AR_WB(hAR,pSysCfg->byUpRecv_Min);				//过载恢复判断时间
	AR_WB(hAR,pSysCfg->byDwn_Min);					//失压失流判断时间
	AR_WB(hAR,pSysCfg->byDwnRecv_Min);				//失压失流恢复判断时间
	AR_WB(hAR,pSysCfg->byVErrSeq_Min);				//电压逆相序判断时间
	AR_WB(hAR,pSysCfg->byVErrSeqRecv_Min);			//电压逆相序恢复判断时间
	AR_WB(hAR,pSysCfg->byRevPolar_Min);				//电流反极性判断时间
	AR_WB(hAR,pSysCfg->byRevPolarRecv_Min);			//电流反极性恢复判断时间
	AR_WB(hAR,pSysCfg->byTimeErr_Min);				//电表时钟异常阀值
	AR_WB(hAR,pSysCfg->byFlyErr);					//电能表飞走阀值(缺省为10倍)
	AR_WW(hAR,pSysCfg->wDD_MetStop);				//电表停走阀值(0.1KWh)
	AR_WDW(hAR,pSysCfg->dwAlmDD);					//剩余金额不足阀值
	return TRUE;
}

static BOOL CjCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	AR_WW(hAR,6);
	for(byI=0;byI<MAX_DWONPORT_NUM;byI++)
	{
		AR_WDW(hAR,pSysCfg->CJCfg[byI].dwCBStartTime);//过载判断时间
		AR_WB(hAR,pSysCfg->CJCfg[byI].byCjUnit);	//过载恢复判断时间
		AR_WB(hAR,pSysCfg->CJCfg[byI].byCjInterval);//失压失流判断时间
	}
	return TRUE;
}

static BOOL CjMeterCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	AR_WW(hAR,607*MAX_CJCFG_NUM);
	for(byI=0;byI<MAX_CJCFG_NUM;byI++)
	{
		AR_WB(hAR,pSysCfg->MeterCJCfg[byI].byValid);	//是否有效
		AR_WW(hAR,pSysCfg->MeterCJCfg[byI].wSaveNum);	//存贮点个数
		AR_WB(hAR,pSysCfg->MeterCJCfg[byI].byMeterType);//01-02-03 ff,其余值无效
		AR_WB(hAR,pSysCfg->MeterCJCfg[byI].byMeterAttr);//重点用户属性
		AR_WB(hAR,pSysCfg->MeterCJCfg[byI].byDANum);
		AR_WB(hAR,pSysCfg->MeterCJCfg[byI].byDINum);	
		for(byJ=0;byJ<100;byJ++)
		{
			AR_WW(hAR,pSysCfg->MeterCJCfg[byI].awDA[byJ]);
			AR_WDW(hAR,pSysCfg->MeterCJCfg[byI].adwDI[byJ]);
		}
	}
	return TRUE;	
}

static BOOL CalcCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	AR_WW(hAR,30);
	for(byI=0;byI<MAX_CAL_NUM;byI++)
	{
		AR_WDW(hAR,pSysCfg->CalCfgs[byI].dwDI);	
		AR_WW(hAR,pSysCfg->CalCfgs[byI].wMPNo);	
		for(byJ=0;byJ<8;byJ++)
		{
			AR_WB(hAR,pSysCfg->CalCfgs[byI].AddFlag[byJ]);	
			AR_WW(hAR,pSysCfg->CalCfgs[byI].awMPS[byJ]);	
		}		
	}
	return TRUE;	
}

static BOOL DiffCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	AR_WW(hAR,16);
	for(byI=0;byI<MAX_DIFF_NUM;byI++)
	{
		AR_WDW(hAR,pSysCfg->DiffCfgs[byI].dwDI);	
		AR_WW(hAR,pSysCfg->DiffCfgs[byI].wMP_Comp);	
		AR_WW(hAR,pSysCfg->DiffCfgs[byI].wMP_ByComp);	
		AR_WDW(hAR,pSysCfg->DiffCfgs[byI].dwAbsErr);	
		AR_WW(hAR,pSysCfg->DiffCfgs[byI].wVal_Happen);	
		AR_WW(hAR,pSysCfg->DiffCfgs[byI].wVal_Recv);	
	}
	return TRUE;	
}

#if(MAX_YK_NUM)
static BOOL SwCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	AR_WW(hAR,1);
	for(byI=0;byI<MAX_YK_NUM;byI++)
	{
		AR_WB(hAR,pSysCfg->Sw2YK[byI]);			
	}
	return TRUE;	
}

static BOOL CtrlCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	AR_WW(hAR,309);
	AR_WW(hAR,pSysCfg->wMins_YKAlm);
	AR_WW(hAR,pSysCfg->wMins_YKTime);
	AR_WW(hAR,pSysCfg->wFlag_Ctrl);
	AR_WDW(hAR,pSysCfg->dwSecs_PKJumpAlm);		//功控跳闸告警时间
	AR_WDW(hAR,pSysCfg->dwSecs_PKResume);		//功控跳闸恢复时间
	AR_WW(hAR,pSysCfg->wPer_PKCoft);			//时段功控浮动系数
	AR_WB(hAR,pSysCfg->byDir_PKCoft);
	AR_WW(hAR,pSysCfg->wPer_MEKCoft);			//月电控浮动系数
	AR_WB(hAR,pSysCfg->byDir_MEKCoft);
	AR_WDW(hAR,pSysCfg->nPower_Safe);
	for(byI=0;byI<4;byI++)
	{
		AR_WB(hAR,pSysCfg->PkTM[byI].byTmNum);	//时段个数
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeStart.Mon);//时段执行开始时间
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeStart.Day);//时段执行开始时间
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeEnd.Mon);//时段执行结束时间
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeEnd.Day);//时段执行结束时间
		AR_WB(hAR,pSysCfg->PkTM[byI].byFreq);	//执行频率
		for(byJ=0;byJ<8;byJ++)
		{
			AR_WW(hAR,pSysCfg->PkTM[byI].awStartMin[byJ]);
			AR_WDW(hAR,pSysCfg->PkTM[byI].adwFixVal[byJ]);
		}
		AR_WB(hAR,pSysCfg->PkTM[byI].byTMValid);//时段投入标识
		AR_WDW(hAR,pSysCfg->PkTM[byI].dwFlag);	//标志omm
	}
	AR_WB(hAR,pSysCfg->EkTM.byFvNum);
	AR_Write(hAR,pSysCfg->EkTM.Type_TM,48);		//时段的费率序号0~13
	return TRUE;	
}
#endif
#if(MD_LPK101 == YES)
static BOOL LPK101ParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
	
	AR_WW(hAR,10+18);
	AR_WB(hAR,pSysCfg->byFCpTType);
	AR_WB(hAR,pSysCfg->byFTCnt);
	AR_WW(hAR,pSysCfg->wFValue);
	AR_WW(hAR,pSysCfg->wCmpMPNo);
	AR_WDW(hAR,pSysCfg->dwLPKRFAddr);
	AR_WW(hAR,pSysCfg->wSDCur);
	AR_WW(hAR,pSysCfg->wSDDelay);
	AR_WW(hAR,pSysCfg->wOverCur);
	AR_WW(hAR,pSysCfg->wOverDelay);
	AR_WW(hAR,pSysCfg->wJDPhaseDelay);
	AR_WW(hAR,pSysCfg->wJDPhaseratio);
	AR_WW(hAR,pSysCfg->wJDZDCur);
	AR_WW(hAR,pSysCfg->wCBackTime);
	AR_WW(hAR,pSysCfg->wRFMoTime);
	return TRUE;
}
#endif

#if(MT_MODULE == MT_DF6204)
static BOOL SDPParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byJ;

	AR_WW(hAR,243);
	AR_WW(hAR,pSysCfg->wPer_PKCoft);			//时段功控浮动系数
	AR_WB(hAR,pSysCfg->byDir_PKCoft);
	AR_WDW(hAR,pSysCfg->nPower_Safe);
	for(byI=0;byI<4;byI++)
	{
		AR_WB(hAR,pSysCfg->PkTM[byI].byTmNum);	//时段个数
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeStart.Mon);//时段执行开始时间
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeStart.Day);//时段执行开始时间
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeEnd.Mon);//时段执行结束时间
		AR_WB(hAR,pSysCfg->PkTM[byI].TimeEnd.Day);//时段执行结束时间
		AR_WB(hAR,pSysCfg->PkTM[byI].byFreq);	//执行频率
		for(byJ=0;byJ<8;byJ++)
		{
			AR_WW(hAR,pSysCfg->PkTM[byI].awStartMin[byJ]);
			AR_WDW(hAR,pSysCfg->PkTM[byI].adwFixVal[byJ]);
		}
		AR_WB(hAR,pSysCfg->PkTM[byI].byTMValid);//时段投入标识
		AR_WDW(hAR,pSysCfg->PkTM[byI].dwFlag);	//标志omm
	}
	return TRUE;
}
#endif
#if(FUNC_AUTOMATER)
static BOOL SearchParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
	
	AR_WW(hAR,10);
	AR_WB(hAR,pSysCfg->AutoMater.byAutoStartFlag);
	AR_WDW(hAR,pSysCfg->AutoMater.dwautoTime);
	AR_WB(hAR,pSysCfg->AutoMater.byAutoHour);
	AR_WB(hAR,pSysCfg->AutoMater.byAutoWaitTime);
	AR_WB(hAR,pSysCfg->HandMater.byHMStartFlag);
	AR_WB(hAR,pSysCfg->HandMater.byHMHour);
	AR_WB(hAR,pSysCfg->HandMater.byHMWaitTime);
	return TRUE;
}
#endif

static BOOL CTParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;

	AR_WW(hAR,12);
	AR_WDW(hAR,pSysCfg->dwCTInfo[0]);
	AR_WDW(hAR,pSysCfg->dwCTInfo[1]);
	AR_WDW(hAR,pSysCfg->dwCTInfo[2]);
	return TRUE;
}

static BOOL OtherExParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE Res[256];
	
	memset(Res,0,sizeof(Res));
	AR_WW(hAR,256);
	AR_WB(hAR,pSysCfg->byHreatTPFlag);
	AR_WDW(hAR,pSysCfg->dwCommDelaySec);

	AR_WB(hAR,pSysCfg->byFDJSValid);
	AR_WB(hAR,pSysCfg->byFDJSNum);
	AR_WB(hAR,pSysCfg->byFDBroadInterval);
	AR_WB(hAR,pSysCfg->byFDJSInterval);
	AR_WDW(hAR,pSysCfg->dwFDJSStartTime);
	AR_WDW(hAR,pSysCfg->dwFDJSEndTime);
	
	AR_WDW(hAR,pSysCfg->dwDMDataMode);
	AR_Skip(hAR,235);

	return TRUE;
}

BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return SysCfgWrite(hAR,hPara,hDH);	
	case 2: return ThresholdCfgWrite(hAR,hPara,hDH);	
	case 3: return CjCfgWrite(hAR,hPara,hDH);	
	case 4: return CjMeterCfgWrite(hAR,hPara,hDH);
	case 5: return CalcCfgWrite(hAR,hPara,hDH);		//运算量配置参数
	case 6: return DiffCfgWrite(hAR,hPara,hDH);		//差动配置参数
#if(MAX_YK_NUM)
	case 7: return SwCfgWrite(hAR,hPara,hDH);		//轮次配置
	case 8: return CtrlCfgWrite(hAR,hPara,hDH);		//控制相关配置信息
#endif
#if(MD_LPK101 == YES)
	case 9: return LPK101ParaWrite(hAR,hPara,hDH);
#endif
	case 10: return CTParaWrite(hAR,hPara,hDH);
#if(FUNC_AUTOMATER)
	case 11: return SearchParaWrite(hAR,hPara,hDH);
#endif
#if(MT_MODULE == MT_DF6204)
	case 12: return SDPParaWrite(hAR,hPara,hDH);
#endif
	case 13: return OtherExParaWrite(hAR,hPara,hDH);//扩展参数
	}
	return TRUE;
}

BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1: //基本参数
		pDH->wNum		= 1;
		return TRUE;
	case 2: //阀值参数
		pDH->wNum		= 1;
		return TRUE;
	case 3: //采集通道配置参数
		pDH->wNum		= MAX_DWONPORT_NUM;
		return TRUE;
	case 4: //抄表配置		
		//根据电表类型和重点用户属性来决定个数
		pDH->wNum = 1;
		return TRUE;
	case 5: //运算量配置		
		pDH->wNum = MAX_CAL_NUM;
		return TRUE;
	case 6: //差动配置				
		pDH->wNum = MAX_DIFF_NUM;
		return TRUE;
#if(MAX_YK_NUM)
	case 7: //轮次配置				
		pDH->wNum = MAX_YK_NUM;
		return TRUE;
	case 8: //控制配置
		pDH->wNum = 1;
		return TRUE;
#endif
#if(MD_LPK101 == YES)
	case 9:
		pDH->wNum = 1;
		return TRUE;
#endif
	case 10:
		pDH->wNum = 1;
		return TRUE;
#if(FUNC_AUTOMATER)
	case 11:
		pDH->wNum = 1;
		return TRUE;
#endif
#if(MT_MODULE == MT_DF6204)
	case 12:
		pDH->wNum = 1;
		return TRUE;
#endif
	case 13:
		pDH->wNum = 1;
		return TRUE;
	default:
		pDH->wNum = 0;
		return TRUE;
	}
	return TRUE;
}

void WriteCSGSystem(void)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/CSGCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	
	PW.ipszFileName = "/PARABAK/CSGCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
}

BOOL CSGAlmIsCheck(BYTE byAlmNo)
{//是否需要判断
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=(BYTE)(byAlmNo-1);
	
	return ((pSysCfg->AmlMask[byTmp/8] & (1<<(byTmp&0x07))) != 0);
}

BOOL CSGEventIsRec(BYTE byAlmNo)
{//是否需要记录
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=(BYTE)(byAlmNo-1);
	
	return ((pSysCfg->EventMask[byTmp/8] & (1<<(byTmp&0x07))) != 0);	
}

BOOL CSGAlmIsUp(BYTE byAlmNo)
{//是否需要主动上报
TSysCfg *pSysCfg=&gSysCfg;
BYTE byTmp=(BYTE)(byAlmNo-1);
	
	return ((pSysCfg->AmlUpMask[byTmp/8] & (1<<(byTmp&0x07))) != 0);	
}

#endif

