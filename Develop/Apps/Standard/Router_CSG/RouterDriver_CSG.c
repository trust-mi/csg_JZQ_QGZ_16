//////////////////////////////////////////////////////////////////////////
//	文 件 名 : RouterDiver_CSG.c
//	文件功能 : 路由模块驱动（广东电网）
//	作    者 : 张顺
//	创建时间 : 2017年1月4日
//	项目名称 ：
//	操作系统 :
//////////////////////////////////////////////////////////////////////////
#include "RouterDriver_CSG.h"
#include "RouterTask_CSG.h"
//////////////////////////////////////////////////////////////////////////
TGy *pRouterGy = NULL;
TPort *pRouterPort = NULL;
TTask *pRouterTask = NULL;
TTx *pRouterTx = NULL;
TRx *pRouterRx = NULL;
TRouter_CSG *pRouterApp = NULL;
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : TK_Router_CSG
//	函数功能 : 初始化入口函数
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_Router_CSG(void)
{
	StdTaskEntry(Init, sizeof(TRouter_CSG));
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 初始化函数
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init(void)
{
TPort *pPort = NULL;
TGyCfg *pGyCfg = NULL;
TRouter_CSG *pRouter = NULL;
TGy *pGy = NULL;
TTask *pTask = NULL;
	
	pPort = (TPort *)GethPort();
	pGyCfg = GetGyCfg();
	pRouter = (TRouter_CSG *)GethApp();
	pGy = (TGy *)GethGy();
	pTask = (TTask *)GethTask();
	CHECKPTR(pPort,FALSE);
	CHECKPTR(pGyCfg,FALSE);
	CHECKPTR(pRouter,FALSE);
	CHECKPTR(pGy,FALSE);
	CHECKPTR(pTask,FALSE);

	pGyCfg->wGyMode		  = MGYM_SYS_MASTER;
	pGyCfg->wMinDevNum	  = 0;
	pGyCfg->wRxdBufSize   = 512;
	pGyCfg->wTxdBufSize   = 1024;
	pGyCfg->wTxdIdleTime  = 800;				
	pGyCfg->wCommIdleTime = 500;				 
	pGyCfg->wRxDelayMax	  = MAX_FRAME_DEALY;
	if(GY_Init() !=TRUE)
		return FALSE;
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
    OS_SetTimer(MTID_USER,1*1000);
	pRouter->byChipType = MCHIP_NULL;
	pRouterPort = pPort;
	pRouterGy = pGy;
	pRouterTask = pTask;
	pRouterApp = pRouter;
	pRouterRx = &pGy->Rx;
	pRouterTx = &pGy->Tx;

	pRouterApp->bTaskStatus = FALSE;
	pRouterApp->byRecCtrl = 0;
	pRouterApp->byInitErrCount = 0;
	pRouterApp->byInitStatus = MODULE_CHECK;
	pRouterApp->byWorkStatus = WORK_COLLECT;
	pRouterApp->bBroadCast = FALSE;
	pRouterApp->bStartSearch = FALSE;
	pRouterApp->bStopSearch = FALSE;
	pRouterApp->bPlcCtrl = FALSE;
	pRouterApp->wMPNo_Ctrl = 0xFFFF;
	pRouterApp->byCtrlCode = 0xFF;
	pRouterApp->byCtrlStep = STEP_END;
	SetCurvCJInterval();
	OpenRouter();
	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : SearchOneFrame
//	函数功能 : 检索帧格式
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
TRouter_CSG *pRouter = NULL;
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Tail_CSG *pTail = NULL;
TGyCfg *pGyCfg = NULL;
BYTE *pBuf = NULL;
BYTE byCS;
DWORD dwRc;
DWORD dwFmLen;
DWORD dwDataLen;

	pRouter = (TRouter_CSG *)GetRouterApp_CSG();
	CHECKPTR(pRouter,FM_LESS);

	if (dwLen < MIN_RXFM_SIZE_CSG)
		return FM_LESS;
	dwRc = SearchHead1(hBuf,dwLen,0,0x68);
	if (dwRc)
		return FM_ERR|dwRc;
	pHead = (TRxFm_Head_CSG *)hBuf;
	pBuf = (BYTE *)hBuf;
	CHECKPTR(pHead,FM_LESS);
	dwFmLen = pHead->wLen;
	if (dwFmLen > dwLen)
		return FM_LESS;
	if ((pHead->byCtrl&BIT7) == 0)
		return FM_LESS|dwFmLen;
	pTail = (TRxFm_Tail_CSG *)&pBuf[pHead->wLen-2];
	dwDataLen = dwFmLen - sizeof(TRxFm_Tail_CSG)-sizeof(BYTE)-sizeof(WORD);
	byCS = CheckSum(&pHead->byCtrl,dwDataLen);
	if (byCS != pTail->byCS)
		return FM_LESS|dwFmLen;
	if (pTail->byE16 != 0x16)
		return FM_LESS|dwFmLen;

	pRouterApp->dwLastRecTime = gdwRunCount;

	return FM_OK|dwFmLen;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TxMonitor(void)
{
TRouter_CSG *pRouter = NULL;
DWORD dwCollectTime;
DWORD dwDelayTime;

	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR0(pRouter);
	switch(pRouter->byInitStatus)
	{
	default:
	case MODULE_CHECK:
		if (ModuleCheck())
		{
			pRouter->byInitStatus = MODULE_INIT;
			pRouter->byInitErrCount = 0;
		}
		break;
	case MODULE_INIT:
		if (ModuleInit())
		{
			pRouter->byInitStatus = MODULE_READY;
			pRouter->byInitErrCount = 0;
			pRouter->byWorkStatus = WORK_COLLECT;
		}
		else
		{
			if (pRouterApp->byInitErrCount >= INITERRCNT)
			{
				OpenRouter();
				pRouterApp->byInitErrCount = 0;
				pRouterApp->byInitStatus = MODULE_CHECK;
			}
			else
				pRouter->byInitErrCount ++;			
		}
		break;
	case MODULE_READY:
		if (CheckIDPara_CSG())
		{
			Task_Init();
			SetAllFlag();
			
			pRouter->byInitStatus = MODULE_IDLE;
			pRouterApp->byInitErrCount = 0;
		}
		else
		{
			if (pRouterApp->byInitErrCount >= INITERRCNT)
			{
				OpenRouter();
				pRouterApp->byInitErrCount = 0;
				pRouterApp->byInitStatus = MODULE_CHECK;
			}
			else
				pRouter->byInitErrCount ++;				
		}
		break;
	case MODULE_IDLE:
		if (pRouter->wIDNum)
		{			
			if (IsInWorkTime())
			{
				pRouter->byInitStatus = MODULE_WORK;

				StartTask();
			}
		}
		else
		{
			if (pRouterApp->bFreshIDFlag)
			{		
				if (pRouterApp->byWorkStatus == WORK_SEARCH)
				{
					if (StopNewSearch())
						pRouter->byWorkStatus = WORK_COLLECT;
				}
				
				dwDelayTime = (DWORD)(gdwRunCount-pRouterApp->dwFreshIDTime);
				if (dwDelayTime > DEALY_ID)
				{
					pRouterApp->bFreshIDFlag = FALSE;
					pRouter->byInitStatus = MODULE_READY;
				}
			}		
			
			if (pRouterApp->byWorkStatus == WORK_SEARCH)
			{
				if (IsInWorkTime())
				{
					if (pRouterApp->bStartSearch == TRUE)
					{					
						StopTask();
						if (StartNewSearch())
						{
							pRouterApp->dwStarSearchTime = gdwRunCount;
							pRouterApp->bStartSearch = FALSE;
						}
						break;
					}

					if (pRouterApp->bStopSearch == TRUE)
					{
						pRouterApp->bStopSearch = FALSE;
						StopNewSearch();
						pRouter->byWorkStatus = WORK_COLLECT;
						break;
					}
					
					if (pRouter->dwLastRecTime)
					{
						if ((DWORD)(gdwRunCount-pRouter->dwLastRecTime) > SEARCH_IDLETIME)
							CheckSearchInfo();
						break;					
					}
				}
				else
				{
					StopNewSearch();
					pRouter->byWorkStatus = WORK_COLLECT;
				}
			}			
		}
		break;
	case MODULE_WORK:
		if (IsInWorkTime())
		{
			dwCollectTime = MDW((BYTE)(gSysTime.wYear/100),(BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day);
			COMPARECHK0(pRouter->dwLastCollectTime,dwCollectTime);
			if (pRouter->dwLastCollectTime != dwCollectTime)
			{
				pRouter->dwLastCollectTime = dwCollectTime;
				pRouter->byInitStatus = MODULE_READY;
				break;			
			}
			
			if (pRouterApp->bFreshIDFlag)
			{	
				if (pRouterApp->byWorkStatus == WORK_SEARCH)
				{
					if (StopNewSearch())
						pRouter->byWorkStatus = WORK_COLLECT;
				}

				dwDelayTime = (DWORD)(gdwRunCount-pRouterApp->dwFreshIDTime);
				if (dwDelayTime > DEALY_ID)
				{
					pRouterApp->bFreshIDFlag = FALSE;
					pRouter->byInitStatus = MODULE_READY;
					break;
				}				
			}

			if (pRouterApp->byWorkStatus == WORK_SEARCH)
			{
				if (pRouterApp->bStartSearch == TRUE)
				{					
					StopTask();
					if (StartNewSearch())
					{
						pRouterApp->dwStarSearchTime = gdwRunCount;
						pRouterApp->bStartSearch = FALSE;
					}
					break;
				}
				
				if (pRouterApp->bStopSearch == TRUE)
				{
					pRouterApp->bStopSearch = FALSE;
					StopNewSearch();
					pRouter->byWorkStatus = WORK_COLLECT;
					break;
				}

				if (pRouter->dwLastRecTime)
				{
					if ((DWORD)(gdwRunCount-pRouter->dwLastRecTime) > SEARCH_IDLETIME)
						CheckSearchInfo();
					break;
				}
			}
			
			if (pRouterApp->bCycleCollect == TRUE)
			{
				pRouterApp->bCycleCollect = FALSE;
				if (!IsHaveLoadTask())
				{
					SetVIPDIFlag(BIT0);					//24点曲线
					SetEventDIFlag();
				}
			}

			if (pRouterApp->bCurCollect == TRUE)
			{
				pRouterApp->bCurCollect = FALSE;
				SetVIPDIFlag(BIT1);					//96点曲线
			}

			if (pRouterApp->bBroadCast == TRUE)
			{
				pRouterApp->bBroadCast = FALSE;
				DealBoradCastTime(pRouterApp->wDealyTime);
			}

			if (pRouterApp->bPlcCtrl)
				DealPlcCtrl();

			if (pRouterApp->byWorkStatus == WORK_COLLECT)
			{
				if (pRouter->dwLastRecTime)
				{
					if ((DWORD)(gdwRunCount-pRouter->dwLastRecTime) > COLLECT_IDLETIME)
					{
						if (++pRouter->byCheckTimes > 3)
						{
							pRouter->byCheckTimes = 0;
							OpenRouter();
							pRouter->dwLastRecTime = gdwRunCount;
							pRouter->byInitStatus = MODULE_CHECK;
						}
						else
							CheckUnCompleteTask();
						break;
					}
				}
				DealTask();
			}
		}
		else
		{
			if (pRouterApp->byWorkStatus == WORK_SEARCH)
			{
				StopNewSearch();
				pRouter->byWorkStatus = WORK_COLLECT;
			}
			else if (pRouterApp->byWorkStatus == WORK_COLLECT)
				StopTask();

			InitTask();

			pRouter->byInitStatus = MODULE_READY;
		}
		break;
	case MODULE_STUDY:
		break;
	case MODULE_UPDATE:	
		if ((DWORD)(gdwRunCount-pRouter->UpDateInfo.dwUpDateStartTime) < (DWORD)((IsLocalModuleUpDate()?1:2)*60*60*1000))
		{
			if (BEGAIN_FILE == pRouter->UpDateInfo.byStep)
			{
				if (TRUE == bCheckFile(TRUE))
					pRouter->UpDateInfo.byStep = CLEAR_FILE;
				else
					pRouter->UpDateInfo.byStep = EXIT_FILE;			
			}
			else if (CLEAR_FILE == pRouter->UpDateInfo.byStep)
			{
				if (TRUE == bStartFileTrans(TRUE))
					pRouter->UpDateInfo.byStep = START_FILE;
				else
					pRouter->UpDateInfo.byStep = EXIT_FILE;
			}
			else if (START_FILE == pRouter->UpDateInfo.byStep)
			{
				if (TRUE == bStartFileTrans(FALSE))
				{
					pRouter->UpDateInfo.byStep = TRANS_FILE;
					pRouter->UpDateInfo.wTxSegNo = 0;
					pRouter->UpDateInfo.byReCnt = 0;
				}
				else
					pRouter->UpDateInfo.byStep = EXIT_FILE;
			}
			else if (TRANS_FILE == pRouter->UpDateInfo.byStep)
			{
				if (pRouter->UpDateInfo.wTxSegNo < pRouter->UpDateInfo.wSegCnt)
				{
					if (bFileTrans(pRouter->UpDateInfo.wTxSegNo))
					{
						pRouter->UpDateInfo.byReCnt = 0;
						pRouter->UpDateInfo.wTxSegNo ++;
					}
					else
					{					
						pRouter->UpDateInfo.byReCnt ++;
						if (pRouter->UpDateInfo.byReCnt >= 3)
							pRouter->UpDateInfo.byStep = EXIT_FILE;
					}
				}
				else
				{					
					pRouter->UpDateInfo.byStep = CHECK_FILE;
					pRouter->UpDateInfo.dwDealStartTime = gdwRunCount;
					pRouter->UpDateInfo.byReCnt = 0;
				}
			}
			else if (CHECK_FILE == pRouter->UpDateInfo.byStep)
			{
				if (TRUE == IsLocalModuleUpDate())
					pRouter->UpDateInfo.byStep = OVER_FILE;
				else
				{
					if (TRUE == bCheckFile(FALSE))
						pRouter->UpDateInfo.byStep = DEAL_FILE;
					else
						pRouter->UpDateInfo.byStep = CLEAR_FILE;					
				}
			}
			else if (DEAL_FILE == pRouter->UpDateInfo.byStep)
			{
				pRouter->UpDateInfo.byStep = OVER_FILE;
			}
			else if (OVER_FILE == pRouter->UpDateInfo.byStep)
			{
				if ((DWORD)(gdwRunCount-pRouter->UpDateInfo.dwDealStartTime) > (DWORD)(pRouter->byUpdateIdle*60*1000))
				{
					if (TRUE == IsLocalModuleUpDate())
					{
						if (TRUE == bCheckFile(FALSE))
							pRouter->UpDateInfo.byStep = EXIT_FILE;
						else
							pRouter->UpDateInfo.byStep = CLEAR_FILE;
					}
					else
						pRouter->UpDateInfo.byStep = EXIT_FILE;
				}
			}
			else
			{
				DeleteUpDateFile();
				pRouter->byInitStatus = MODULE_CHECK;
			}
		}
		else
		{
			DeleteUpDateFile();
			pRouter->byInitStatus = MODULE_CHECK;
		}
		break;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void RxMonitor(void)
{
TRxFm_Head_CSG *pRxFm = NULL;
TRouter_CSG *pRouter = NULL;
TRx *pRx = NULL;
	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR0(pRouter);

	pRx = GetRx();
	CHECKPTR0(pRx);

	pRxFm = (TRxFm_Head_CSG *)GetRxFm();
	CHECKPTR0(pRxFm);
	
	FrameTrace(0,pRx->pBuf,pRx->dwWptr);

	RecRouFrame_CSG(pRxFm);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : OnTimeOut
//	函数功能 : 定时处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void OnTimeOut(DWORD dwTimerID)
{
TSysCfg *pCfg = &gSysCfg;
TRouter_CSG *pRouter = NULL;
BYTE byIndex;
#if(FUNC_AUTOMATER)
BYTE byDay;
#endif
WORD wIndex;
DWORD dwTime;
static DWORD dwLastCollectTime = 0xFFFFFFF;
static DWORD dwLastCurCollectTime = 0xFFFFFFF;

	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR0(pRouter);

	FreshGatherInfo();
	
	for(byIndex=MIN_TASK_NO;byIndex<=MAX_TASK_NO;byIndex++)
	{
		if (pRouter->MpTask.TaskFlag[byIndex/8]&(1<<(byIndex%8)))
		{
			dwTime = (DWORD)(gdwRunCount-pRouter->MpTask.TInfo[byIndex].dwStarTime);
			if (dwTime > (DWORD)(pRouter->MpTask.TInfo[byIndex].wTimeOut*1000+MAX_CORRECT_TIME))
			{
				DeleteTask(byIndex);
				Task_Clean(byIndex);				
			}
		}
	}
	
	if (dwLastCollectTime == 0xFFFFFFF)
		dwLastCollectTime = MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,gSysTime.Hour);
	else
	{
		dwTime = MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,gSysTime.Hour);
		if (dwTime != dwLastCollectTime)
		{
			pRouterApp->bCycleCollect = TRUE;
			dwLastCollectTime = dwTime;
		}
	}
//////////////////////////////////////////////////////////////////////////
	//96点曲线采集标志
	dwTime = Time2Min(&gSysTime);
	dwTime /= 15;
	dwTime *= 15;
	if (dwLastCurCollectTime == 0xFFFFFFF)
		dwLastCurCollectTime = dwTime;
	else
	{
		if (dwTime != dwLastCurCollectTime)
		{
			pRouterApp->bCurCollect = TRUE;
			dwLastCurCollectTime = dwTime;
		}
	}
//////////////////////////////////////////////////////////////////////////
	if (pRouter->bPlcCtrl == FALSE)
	{
		for (wIndex=0;wIndex<MAX_MP_NUM;wIndex++)
		{
			if (gMPSData->CsgCtrlType[wIndex]&BIT7)
			{
				pRouter->bPlcCtrl = TRUE;
				pRouter->wMPNo_Ctrl = (WORD)(wIndex+MP_STARTNO);
				pRouter->byCtrlCode = (BYTE)(gMPSData->CsgCtrlType[wIndex]&0x1F);
				gMPSData->CsgCtrlType[wIndex] &= ~BIT7;
				pRouter->byCtrlStep = STEP_START;
				pRouter->dwCtrlTime = gMPSData->CsgCtrlMins[wIndex];
				pRouter->dwCtrlTime *= 60;
			}
		}
	}

	ComTaskExeDaemon();
	BroadcastSetTimeDaemon();

#if(FUNC_AUTOMATER)
	if (pCfg->AutoMater.byAutoStartFlag&BIT0)
	{
		byDay = HLBYTE(pCfg->AutoMater.dwautoTime);
		if (byDay)
			dwTime = MDW(0,gSysTime.Day,gSysTime.Hour,gSysTime.Min);
		else
			dwTime = MDW(0,0,gSysTime.Hour,gSysTime.Min);

		if (dwTime == pCfg->AutoMater.dwautoTime)
		{
			if (pRouter->byWorkStatus == WORK_COLLECT)
			{
				pRouter->bStartSearch = TRUE;
				pRouter->byWorkStatus = WORK_SEARCH;
				pRouter->bySearchType = SEARCH_AUTO;
			}
		}
	}
	
	if (pRouter->bySearchType == SEARCH_AUTO)
	{
		if (pRouter->byWorkStatus == WORK_SEARCH)
		{
			COMPARECHK(pRouter->dwStarSearchTime,gdwRunCount);
			dwTime = (DWORD)(gdwRunCount-pRouter->dwStarSearchTime);
			
			if (dwTime > (DWORD)((pCfg->AutoMater.byAutoHour?pCfg->AutoMater.byAutoHour:1)*60*60*1000))
				pRouter->bStopSearch = TRUE;			
		}		
	}
	
	if (pRouter->bySearchType == SEARCH_HAND)
	{
		if (pRouter->byWorkStatus == WORK_SEARCH)
		{
			COMPARECHK(pRouter->dwStarSearchTime,gdwRunCount);
			dwTime = (DWORD)(gdwRunCount-pRouter->dwStarSearchTime);
			
			if (dwTime > (DWORD)((pCfg->HandMater.byHMHour?pCfg->HandMater.byHMHour:1)*60*60*1000))
				pRouter->bStopSearch = TRUE;			
		}		
	}
#endif
}
///////////////////////////////////////////////////////////////
//	函 数 名 : OpenRouter
//	函数功能 : 模块硬复位
//	处理过程 : 
//	备    注 :
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void OpenRouter(void)
{
TRouter_CSG *pRouter = NULL;
	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR0(pRouter);

	gpioSet(ZB_RESET,OFF);
	MySleep(1000);
	gpioSet(ZB_RESET,ON);
	
	pRouter->dwLastResetTime	= gdwRunCount;
	pRouter->bLogon		= FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : InitMainID
//	函数功能 : 检查主节点地址
//	处理过程 : 
//	备    注 :
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CheckMainID_CSG(void)
{
TSysCfg *pCfg = &gSysCfg;
TRouter_CSG *pRouter = NULL;
WORD wMainAddr;
DWORD dwMainAddr;
DWORD dwCityCode;
	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR(pRouter,FALSE);

	dwCityCode = DWBin2Bcd(pCfg->dwCityCode);
	dwMainAddr = DWBin2Bcd(pCfg->dwFKAddr);

	wMainAddr = MW(HLBYTE(dwCityCode),LHBYTE(dwCityCode));
	dwMainAddr = MDW(LLBYTE(dwCityCode),HLBYTE(dwMainAddr),LHBYTE(dwMainAddr),LLBYTE(dwMainAddr));

	if ((pRouter->wMainAddr==wMainAddr) && (pRouter->dwMainAddr==dwMainAddr))
		return TRUE;
	else
	{
		pRouter->dwMainAddr = dwMainAddr;
		pRouter->wMainAddr = wMainAddr;
		if (SetMainAddr())
		{
			if (InitIDPara())
			{
				pRouterApp->wIDNum = 0;
				return TRUE;
			}
			else
				return FALSE;
		}
		else
			return FALSE;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : SetMainAddr
//	函数功能 : 设置主节点地址
//	处理过程 : 
//	备    注 :
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SetMainAddr(void)
{
TRouter_CSG *pRouter = NULL;
BYTE byData[6];
BYTE *pRes;
	
	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR(pRouter,FALSE);
	byData[5] = HIBYTE(pRouter->wMainAddr);
	byData[4] = LOBYTE(pRouter->wMainAddr);
	byData[3] = HHBYTE(pRouter->dwMainAddr);
	byData[2] = HLBYTE(pRouter->dwMainAddr);
	byData[1] = LHBYTE(pRouter->dwMainAddr);
	byData[0] = LLBYTE(pRouter->dwMainAddr);
	if (RouterTxCmd(AFN04,0xE8020401,byData,6,1000,3,&pRes))
	{
		if (RecFrame_ACK(pRes))
			return QueryMainAddr();
		else
			return FALSE;		
	}
	else
		return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : ModuleCheck
//	函数功能 : 检查模块类型
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ModuleCheck(void)
{
TRouter_CSG *pRouter = NULL;
WORD wData = 0;
	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR(pRouter,FALSE);
#if(MOS_MSVC)
	if((DWORD)(gdwRunCount-pRouter->dwLastResetTime) < 10*1000)
#else
	if((DWORD)(gdwRunCount-pRouter->dwLastResetTime) < 1*60*1000)
#endif
	{
		if(pRouter->bLogon)
			return TRUE;
		else
			return FALSE;
	}

	if(QueryVerInfo())
		return TRUE;
	else
	{
		OpenRouter();
		return FALSE;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : ModuleInit
//	函数功能 : 模块初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ModuleInit(void)
{
TRouter_CSG *pRouter = NULL;
	
	pRouter = (TRouter_CSG *)GethApp();
	CHECKPTR(pRouter,FALSE);
	if (FALSE == CheckMainID_CSG())
		return FALSE;
	if (FALSE == EnableEventUp())
		return FALSE;
	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetRouterPort
//	函数功能 : 获取路由端口指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : TPort
//	参数说明 : void
///////////////////////////////////////////////////////////////
TPort *GetRouterPort_CSG(void)
{
	return pRouterPort;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetRouterTx
//	函数功能 : 获取路由发送控制指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : TTx
//	参数说明 : void
///////////////////////////////////////////////////////////////
TTx *GetRouterTx_CSG(void)
{
	return pRouterTx;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetRouterRx
//	函数功能 : 获取路由接收控制指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : TRx
//	参数说明 : void
///////////////////////////////////////////////////////////////
TRx *GetRouterRx_CSG(void)
{
	return pRouterRx;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetRouterGy
//	函数功能 : 获取规约指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : TGy
//	参数说明 : void
///////////////////////////////////////////////////////////////
TGy *GetRouterGy_CSG(void)
{
	return pRouterGy;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetRouterTask
//	函数功能 : 获取路由任务指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : TGy
//	参数说明 : void
///////////////////////////////////////////////////////////////
TTask *GetRouterTask_CSG(void)
{
	return pRouterTask;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GetRouterApp
//	函数功能 : 获取路由应用句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月4日
//	返 回 值 : TGy
//	参数说明 : void
///////////////////////////////////////////////////////////////
TRouter_CSG *GetRouterApp_CSG(void)
{
	return pRouterApp;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : RecFrame_ACK
//	函数功能 : 接收确认帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL RecFrame_ACK(HPARA pBuf)
{
TRxFm_Head_CSG *pHead = NULL;
TRxFm_Data_CSG *pData = NULL;
Data_Addr_CSG *pAddr = NULL;
TPort *pRouterPort = NULL;
TPort *pPort = NULL;
BOOL bRc;

	pHead = (TRxFm_Head_CSG *)pBuf;
	CHECKPTR(pHead,FALSE);

	pRouterPort = GetRouterPort_CSG();
	CHECKPTR(pRouterPort,FALSE);
	if (pHead->byCtrl&BIT5)
	{
		pAddr = (Data_Addr_CSG *)(pHead+1);
		pData = (TRxFm_Data_CSG *)(pAddr+1);
	}
	else
		pData = (TRxFm_Data_CSG *)(pHead+1);

	if ((pData->byAFN==AFN00) && (pData->dwDI==0xE8010001))	
		bRc = TRUE;	
	else
	{
		bRc = FALSE;
		
		pPort = (TPort*)GethPort();
		if(pPort == pRouterPort)
			RecRouFrame_CSG(pBuf);
	}
	return bRc;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : StopTask
//	函数功能 : 停止任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL StopTask(void)
{
TRouter_CSG *pRouterApp = NULL;
BYTE *pRes;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,FALSE);
	
	if (RouterTxCmd(AFN02,0xE8020209,NULL,0,1000,3,&pRes))
	{
		if (RecFrame_ACK(pRes))
		{
			pRouterApp->bTaskStatus = FALSE;
			return TRUE;
		}
		else
		{
			Trace("停止任务失败");
			return FALSE;
		}
	}
	else
	{
		Trace("停止任务失败");
		return FALSE;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : StartTask
//	函数功能 : 启动任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月11日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL StartTask(void)
{
TRouter_CSG *pRouterApp = NULL;
BYTE *pRes;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,FALSE);

	if (RouterTxCmd(AFN02,0xE8020208,NULL,0,1000,3,&pRes))
	{
		if (RecFrame_ACK(pRes))
		{
			pRouterApp->bTaskStatus = TRUE;
			pRouterApp->dwStarTime = Time2Sec(&gSysTime);
			pRouterApp->dwEndTime = 0;
			pRouterApp->wVIPOkNum = 0;
			pRouterApp->wCollectOkNum = 0;
			pRouterApp->bCollectOkFlag = FALSE;
			return TRUE;
		}
		else
		{
			Trace("启动任务失败");
			return FALSE;
		}
	}
	else
	{
		Trace("启动任务失败");
		return FALSE;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : InitIDPara
//	函数功能 : 初始化档案
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL InitIDPara(void)
{
BYTE *pRes;

	if (RouterTxCmd(AFN01,0xE8020102,NULL,0,1000,3,&pRes))
		return RecFrame_ACK(pRes);
	else
		return FALSE;	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : InitIDPara
//	函数功能 : 初始化任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL InitTask(void)
{
BYTE *pRes;
TRouter_CSG *pRouter = NULL;

	pRouter = GetRouterApp_CSG();
	CHECKPTR(pRouter,FALSE);

	if (RouterTxCmd(AFN01,0xE8020103,NULL,0,1000,3,&pRes))
	{
		if (TRUE == RecFrame_ACK(pRes))
		{
			pRouter->bTaskStatus = FALSE;
			return TRUE;
		}
		else
			return FALSE;
	}
	else
		return FALSE;	
}
///////////////////////////////////////////////////////////////
//	函 数 名 : IsInWorkTime
//	函数功能 : 检查终端是否在抄表时段内
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL IsInWorkTime(void)
{
WORD wData;

	wData = MW(Bin2Bcd(gSysTime.Hour),Bin2Bcd(gSysTime.Min));
	if ((wData>=0x0010) && (wData<=0x2350))
		return TRUE;
	else
		return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : StartBoradCastTime
//	函数功能 : 启动广播校时
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2018年1月14日
//	返 回 值 : void 
//	参数说明 : void
///////////////////////////////////////////////////////////////
void StartBoradCastTime(WORD wDealyTime)
{
TRouter_CSG *pRouter = NULL;

	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	if (pRouter->bBroadCast == FALSE)
	{
		pRouter->bBroadCast = TRUE;
		pRouter->wDealyTime = wDealyTime;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : StartRouterUpDate
//	函数功能 : 启动路由升级
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2020年01月13日
//	返 回 值 : void 
//	参数说明 : void
///////////////////////////////////////////////////////////////
void StartRouterUpDate(void)
{
TRouter_CSG *pRouter = NULL;
	
	pRouter = GetRouterApp_CSG();
	CHECKPTR0(pRouter);

	if ((pRouter->byInitStatus==MODULE_IDLE) || (pRouter->byInitStatus==MODULE_WORK))
	{
		if (pRouter->byWorkStatus == WORK_SEARCH)
			StopNewSearch();		
		else if (pRouter->byWorkStatus == WORK_COLLECT)
			StopTask();
		
		pRouter->byInitStatus = MODULE_UPDATE;
		pRouter->UpDateInfo.byStep = BEGAIN_FILE;
		pRouter->UpDateInfo.dwUpDateStartTime = gdwRunCount;
	}
}
