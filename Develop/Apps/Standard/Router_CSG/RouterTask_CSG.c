//////////////////////////////////////////////////////////////////////////
//	文 件 名 : RouterTask_CSG.c
//	文件功能 : 南网2013下行采集任务策略
//	作    者 : 张东
//	创建时间 : 2017年1月6日
//	项目名称 : 版本管理
//	操作系统 : 
//	备    注 :
//	历史记录 :
//////////////////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "cgy.h"
#include "RouterDriver_CSG.h"
#include "RouterTask_CSG.h"
extern void mpWriteMetDiffInfo(WORD wMPNo,DWORD dwNo,DWORD dwSec,BYTE byFlag);
////////////////////////////////////////////
//	函 数 名 : Task_Init
//	函数功能 : 抄表任务初始化
//	处理过程 : 
//	备    注 : 用于路由模块刚启动或者重启抄表
//	作    者 : 张东
//	时    间 : 2017年1月6日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
void Task_Init(void)
{
TGy *pGy = NULL;
TMP *pMP = NULL;
TMPInfo *pDI = NULL;
TRouter_CSG *pRouterApp = NULL;
BYTE byIndex;
WORD wIndex;
WORD wMPNum;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);

	pGy = GetRouterGy_CSG();
	CHECKPTR0(pGy);

	for (byIndex=TRANSTASK_NO;byIndex<MAX_CJTASK_NUM;byIndex++)
	{
		pRouterApp->MpTask.TaskFlag[byIndex/8] &= ~(1<<(byIndex%8));
		pRouterApp->MpTask.TInfo[byIndex].dwDI = 0xFFFFFFFF;
		pRouterApp->MpTask.TInfo[byIndex].dwStarTime = 0;
		pRouterApp->MpTask.TInfo[byIndex].wMPNo = 0xFFFF;
	}

	wMPNum = pGy->wMPNum;
	pDI = pGy->apDI;
	for(wIndex=0;wIndex<wMPNum;wIndex++,pDI++)
	{
		pMP = pGetMP(pDI->wMPNo);
		if (pMP)
		{
			pMP->Cfg.Met.tMeterWork.byTaskFlag = 0;
			pMP->Cfg.Met.tMeterWork.byReCnt = 0;
		}
	}
	pRouterApp->wUnCompleteTask = 0;

	pRouterApp->byTaskCnt = 0;
	pRouterApp->wTimeOut = MAX_TASK_TIMEOUT;
}
////////////////////////////////////////////
//	函 数 名 : Task_Clean
//	函数功能 : 复位指定抄表任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2017年1月6日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
void Task_Clean(WORD wTaskNo)
{
TRouter_CSG *pRouterApp = NULL;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);

	pRouterApp->MpTask.TaskFlag[wTaskNo/8] &= ~(1<<(wTaskNo%8));
	memset(&pRouterApp->MpTask.TInfo[wTaskNo],0,sizeof(TaskInfo));

	if (pRouterApp->wUnCompleteTask)
		pRouterApp->wUnCompleteTask --;
}
////////////////////////////////////////////
//	函 数 名 : Task_Check
//	函数功能 : 指定任务号状态监测
//	处理过程 : 该任务正在执行返回TRUE，无该任务执行返回FALSE
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2019年10月22日
//	返 回 值 : BOOL
//	参数说明 : wTaskNo 
////////////////////////////////////////////
BOOL Task_Check(WORD wTaskNo)
{
TRouter_CSG *pRouterApp = NULL;
pRouterApp = GetRouterApp_CSG();
CHECKPTR(pRouterApp,TRUE);	
	
	return pRouterApp->MpTask.TaskFlag[wTaskNo/8]&(1<<(wTaskNo%8));
}
////////////////////////////////////////////
//	函 数 名 : SendTask
//	函数功能 : 根据任务号和测量点组下行报文
//	处理过程 : 
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
void Task_Send(WORD wTaskNo,WORD wMPNo)
{
TRouter_CSG *pRouterApp = NULL;
T645Fm *pFrame = NULL;
TMP *pMp = NULL;
DATA_TASK *pTaskData = NULL;
BYTE Data[256];
BYTE bySrc[6];
BYTE byDes[6];
BYTE *pBuf;
BYTE byLen;
BYTE byCS;
DWORD dwDI;
DWORD dwTime;
DWORD dwCycle;
TTime Time;
TSysCfg *pSysCfg = &gSysCfg;
BOOL bRc;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);

	pMp = pGetMP(wMPNo);
	CHECKPTR0(pMp);
	memset(Data,0,sizeof(Data));
	pTaskData = (DATA_TASK *)Data;
	pBuf = (BYTE *)(pTaskData+1);
	memset(pBuf,0xFE,NUM_FE);
	byLen = 0;
	pBuf += NUM_FE;
	pFrame = (T645Fm *)pBuf;
	pFrame->byS68 = 0x68;
	pFrame->byE68 = 0x68;
	pFrame->dwAddr = pMp->Cfg.Met.dwAddr;
	pFrame->wAddEx = pMp->Cfg.Met.wAddrEx;
	byLen += sizeof(T645Fm);
	dwDI = GetSendDI(wMPNo);

	if (dwDI == NULLP)
	{
		if (IsMp97Drive(wMPNo))
			pMp->Cfg.Met.tMeterWork.byTaskFlag |= BIT3;
		else
		{
			if (pMp->Cfg.Met.tMeterWork.byTaskFlag&BIT2)
				pMp->Cfg.Met.tMeterWork.byTaskFlag |= BIT3;
			else
			{
				pMp->Cfg.Met.tMeterWork.byTaskFlag |= BIT2;
				if (!IsHaveLoadTask())
					SetDataDIFlag(BIT1,pMp->Cfg.Met.byUserType);
			}
		}
	}
	else
	{
		if (IsHaveTask(wMPNo))
			return;
		
		if (IsMp97Drive(wMPNo))
		{
			pFrame->byCtrl = 0x01;
			pFrame->byDLen = 0x02;
			pBuf[byLen++] = (BYTE)(LLBYTE(dwDI) + 0x33);
			pBuf[byLen++] = (BYTE)(LHBYTE(dwDI) + 0x33);			
		}
		else
		{
			pFrame->byCtrl = 0x11;
			if (HIWORD(dwDI) == 0x0610)
			{
				pFrame->byDLen = 0x0A;
				pBuf[byLen++] = (BYTE)(LLBYTE(dwDI) + 0x33);
				pBuf[byLen++] = (BYTE)(LHBYTE(dwDI) + 0x33);
				pBuf[byLen++] = (BYTE)(HLBYTE(dwDI) + 0x33);
				pBuf[byLen++] = (BYTE)(HHBYTE(dwDI) + 0x33);
#if(MUSER == MAR_GUI_ZHOU)
				pBuf[byLen++] = (BYTE)(0x04+0x33);
#else
				pBuf[byLen++] = (BYTE)(0x01+0x33);
#endif
				dwCycle = ((LHBYTE(dwDI) >= 1) && (LHBYTE(dwDI) <= 8)) ? pSysCfg->dwMetCurvInterval[LHBYTE(dwDI)-1] : 60;
				dwTime = Time2Min(&gSysTime);
				if (dwCycle == 0)
					dwCycle = 60;
				dwTime /= dwCycle;
				dwTime *= dwCycle;
#if(MUSER == MAR_GUI_ZHOU)
				if (dwTime >= 60)
					dwTime -= 60;
#endif
				Min2Time(dwTime,&Time);
				pBuf[byLen++] = (BYTE)(Bin2Bcd(Time.Min)+0x33);
				pBuf[byLen++] = (BYTE)(Bin2Bcd(Time.Hour)+0x33);
				pBuf[byLen++] = (BYTE)(Bin2Bcd(Time.Day)+0x33);
				pBuf[byLen++] = (BYTE)(Bin2Bcd(Time.Mon)+0x33);
				pBuf[byLen++] = (BYTE)(Bin2Bcd((BYTE)(Time.wYear-2000))+0x33);
			}
			else
			{
				pFrame->byDLen = 0x04;
				pBuf[byLen++] = (BYTE)(LLBYTE(dwDI) + 0x33);
				pBuf[byLen++] = (BYTE)(LHBYTE(dwDI) + 0x33);
				pBuf[byLen++] = (BYTE)(HLBYTE(dwDI) + 0x33);
				pBuf[byLen++] = (BYTE)(HHBYTE(dwDI) + 0x33);
			}
		}
		byCS = CheckSum(pBuf,byLen);
		pBuf[byLen++] = byCS;
		pBuf[byLen++] = 0x16;
		
		byLen += NUM_FE;

		pTaskData->wID = wTaskNo;							//任务号
		pTaskData->byTaskMode = BIT7;						//需要返回数据
		pTaskData->byTaskMode |= TASK_PRI_2;				//任务优先级
		pTaskData->wTimeOut = pRouterApp->wTimeOut;
		pTaskData->byLen = byLen;

		byLen += sizeof(DATA_TASK);

		MDDWW2Byte(pRouterApp->dwMainAddr,pRouterApp->wMainAddr,bySrc);
		MDDWW2Byte(pMp->Cfg.Met.dwAddr,pMp->Cfg.Met.wAddrEx,byDes);	
		
		if(dwDI == 0x0400010C)
				mpWriteMetDiffInfo(wMPNo,0,indw(MREG_Y2KSECS),BIT1);	
		
		if (AddTask(Data,byLen,bySrc,byDes))
		{
			pRouterApp->MpTask.TaskFlag[wTaskNo/8] |= 1<<(wTaskNo%8);
			pRouterApp->MpTask.TInfo[wTaskNo].dwStarTime = gdwRunCount;
			pRouterApp->MpTask.TInfo[wTaskNo].wMPNo = wMPNo;
			pRouterApp->MpTask.TInfo[wTaskNo].dwDI = dwDI;
			pRouterApp->MpTask.TInfo[wTaskNo].wTimeOut = pTaskData->wTimeOut;
			pRouterApp->wUnCompleteTask ++;

			if (pRouterApp->bTaskStatus == FALSE)
				StartTask();
			
			if (pRouterApp->byTaskCnt < MAX_CHECK_TIMEOUT)
				pRouterApp->byTaskCnt ++;
			else
			{
				CheckTaskTimeOut();
				pRouterApp->byTaskCnt = 0;
			}
		}
		else
			DeleteTask(wTaskNo);
	}
}
////////////////////////////////////////////
//	函 数 名 : GetCJMP
//	函数功能 : 获取要采集的测量点
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2017年1月6日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
WORD GetCJMP(void)
{
TRouter_CSG *pRouterApp = NULL;
TGy *pGy = NULL;
TMP *pMP = NULL;
TMPInfo *pDI = NULL;
WORD wIndex;
WORD wMPNum;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,0xFFFF);
	pGy = GetRouterGy_CSG();
	CHECKPTR(pGy,0xFFFF);
	wMPNum = pGy->wMPNum;

	pDI = pGy->apDI;
	for(wIndex=0;wIndex<wMPNum;wIndex++,pDI++)
	{
		pMP = pGetMP(pDI->wMPNo);
		if (pMP)
		{
			if((pMP->Cfg.Met.tMeterWork.byTaskFlag&(BIT0|BIT1|BIT2|BIT3)) == 0)
			{
				pMP->Cfg.Met.tMeterWork.byTaskFlag |= BIT0;
				return pDI->wMPNo;				
			}
		}
	}

	pDI = pGy->apDI;
	for(wIndex=0;wIndex<wMPNum;wIndex++,pDI++)
	{
		pMP = pGetMP(pDI->wMPNo);
		if (pMP)
		{
			if((pMP->Cfg.Met.tMeterWork.byTaskFlag&(BIT0|BIT1|BIT2|BIT3)) == BIT0)
			{
				if (FALSE == IsHaveTask(pDI->wMPNo))
				{
					if (pMP->Cfg.Met.tMeterWork.byReCnt < MAXRETRYCNT)
					{
						pMP->Cfg.Met.tMeterWork.byReCnt ++;
						return pDI->wMPNo;
					}
				}
			}
		}
	}

	pDI = pGy->apDI;
	for(wIndex=0;wIndex<wMPNum;wIndex++,pDI++)
	{		
		pMP = pGetMP(pDI->wMPNo);
		if (pMP)
		{
			if((pMP->Cfg.Met.tMeterWork.byTaskFlag&(BIT0|BIT1|BIT2)) == (BIT0|BIT1))
			{
				if (FALSE == IsHaveTask(pDI->wMPNo))
				{
					if (pMP->Cfg.Met.tMeterWork.byReCnt < MAXRETRYCNT)
					{
						pMP->Cfg.Met.tMeterWork.byReCnt ++;
						return pDI->wMPNo;
					}
				}
			}
		}		
	}

	pDI = pGy->apDI;
	for(wIndex=0;wIndex<wMPNum;wIndex++,pDI++)
	{
		pMP = pGetMP(pDI->wMPNo);
		if (pMP)
		{
			if((pMP->Cfg.Met.tMeterWork.byTaskFlag&(BIT0|BIT1|BIT2|BIT3)) == (BIT0|BIT1|BIT2))
			{
				if (FALSE == IsHaveTask(pDI->wMPNo))
				{
					if (pMP->Cfg.Met.tMeterWork.byReCnt < MAXRETRYCNT)
					{
						pMP->Cfg.Met.tMeterWork.byReCnt ++;
						return pDI->wMPNo;
					}
				}
			}
		}
	}

	pDI = pGy->apDI;
	for(wIndex=0;wIndex<wMPNum;wIndex++,pDI++)
	{
		pMP = pGetMP(pDI->wMPNo);
		if (pMP)
		{
			if(pMP->Cfg.Met.tMeterWork.byTaskFlag&BIT0)
			{
				if (FALSE == IsHaveTask(pDI->wMPNo))		
				{
					if (pMP->Cfg.Met.tMeterWork.byReCnt >= MAXRETRYCNT)
						return pDI->wMPNo;
				}
			}
		}
	}
	return 0xFFFF;
}
////////////////////////////////////////////
//	函 数 名 : SetCJTaskFlag
//	函数功能 : 抄表任务初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2017年1月6日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
BOOL SetCJTaskFlag(WORD wMPNo,BYTE byFlag)
{
TMP *pMP = NULL;	
	
	pMP = pGetMP(wMPNo);
	if (pMP)
	{
		pMP->Cfg.Met.tMeterWork.byTaskFlag |= byFlag;
		return TRUE;
	}
	else
		return FALSE;
}
////////////////////////////////////////////
//	函 数 名 : DealTask
//	函数功能 : 抄表策略管理
//	处理过程 : 
//	备    注 : 用于路由模块刚启动或者重启抄表
//	作    者 : 张顺
//	时    间 : 2017年1月6日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
void DealTask(void)
{
TRouter_CSG *pRouterApp = NULL;
TMP *pMP = NULL;
WORD wIndex;
WORD wMPNo;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	
	for(wIndex=MIN_CJTASK_NO;wIndex<=MAX_CJTASK_NO;wIndex++)	//查询有无空闲任务
	{
		if(FALSE == Task_Check(wIndex))
			break;
	}

	if(wIndex > MAX_CJTASK_NO)
		return;													//当前采集任务无可使用的，可能所有MAX_USETASK_NUM都在使用
	
	wMPNo = GetCJMP();
	if(wMPNo == 0xFFFF)
		return;

	pMP = pGetMP(wMPNo);
	if (pMP == NULL)
		return;
	Task_Send(wIndex,wMPNo);
}
////////////////////////////////////////////
//	函 数 名 : IsHaveTask
//	函数功能 : 检查测量点的数据标识是否已经有任务在执行
//	处理过程 : 
//	备    注 : 用于路由模块抄表
//	作    者 : 张顺
//	时    间 : 2017年1月12日
//	返 回 值 : void
//	参数说明 : void 
////////////////////////////////////////////
BOOL IsHaveTask(WORD wMPNo)
{
TRouter_CSG *pRouterApp = NULL;
BYTE byIndex;
	
	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,TRUE);

	for(byIndex=MIN_CJTASK_NO;byIndex<=MAX_CJTASK_NO;byIndex++)	//查询该测量点是否正在执行任务
	{
		if (pRouterApp->MpTask.TInfo[byIndex].wMPNo == wMPNo)
			return TRUE;
	}
	return FALSE;	
}
////////////////////////////////////////////
//	函 数 名 : bTransReadDI
//	函数功能 : 直抄数据标识
//	处理过程 : 
//	备    注 : 用于路由模块抄表
//	作    者 : 张顺
//	时    间 : 2017年1月14日
//	返 回 值 : TRUE 添加任务成功 FALSE 添加任务失败
//	参数说明 : wMPNo 测量点号  dwDI数据标识
////////////////////////////////////////////
BOOL bTransReadDI(WORD wMPNo,DWORD dwDI)
{
TRouter_CSG *pRouterApp = NULL;
T645Fm *pFrame = NULL;
TMP *pMp = NULL;
DATA_TASK *pTaskData = NULL;
WORD wDI;
BYTE Data[MAX_TRANSLEN_TX];
BYTE bySrc[6];
BYTE byDes[6];
BYTE *pBuf;
BYTE byLen;
BYTE byCS;
DWORD dwTmp=0;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,FALSE);

	pMp = pGetMP(wMPNo);
	CHECKPTR(pMp,FALSE);
	memset(Data,0,sizeof(Data));
	pTaskData = (DATA_TASK *)Data;
	pBuf = (BYTE *)(pTaskData+1);
	memset(pBuf,0xFE,NUM_FE);
	byLen = 0;
	pBuf += NUM_FE;
	pFrame = (T645Fm *)pBuf;
	pFrame->byS68 = 0x68;
	pFrame->byE68 = 0x68;
	pFrame->dwAddr = pMp->Cfg.Met.dwAddr;
	pFrame->wAddEx = pMp->Cfg.Met.wAddrEx;
	byLen += sizeof(T645Fm);
	
	if(dwDI == 0xE1009D00)
	{
		dwDI = 0x0400010C;
		mpWriteMetDiffInfo(wMPNo,0,indw(MREG_Y2KSECS),BIT0);
	}
	if (IsMp97Drive(wMPNo))
	{
		wDI = bGetCfgDataDI(dwDI);
		pFrame->byCtrl = 0x01;
		pFrame->byDLen = 0x02;
		pBuf[byLen++] = (BYTE)(LLBYTE(wDI) + 0x33);
		pBuf[byLen++] = (BYTE)(LHBYTE(wDI) + 0x33);			
	}
	else
	{
		pFrame->byCtrl = 0x11;
		pFrame->byDLen = 0x04;
		pBuf[byLen++] = (BYTE)(LLBYTE(dwDI) + 0x33);
		pBuf[byLen++] = (BYTE)(LHBYTE(dwDI) + 0x33);
		pBuf[byLen++] = (BYTE)(HLBYTE(dwDI) + 0x33);
		pBuf[byLen++] = (BYTE)(HHBYTE(dwDI) + 0x33);
	}
	byCS = CheckSum(pBuf,byLen);
	pBuf[byLen++] = byCS;
	pBuf[byLen++] = 0x16;
	
	byLen += NUM_FE;

	if (FALSE == Task_Check(TRANSTASK_NO))
	{
		pTaskData->wID = TRANSTASK_NO;						 //任务号
		pTaskData->byTaskMode = BIT7;						 //需要返回数据		
		pTaskData->byTaskMode |= TASK_PRI_0;				 //透传数据最高优先级	
		pTaskData->wTimeOut = (WORD)(MAX_TRANS_TIMEOUT/1000);//超时时间
		pTaskData->byLen = byLen;
		
		byLen += sizeof(DATA_TASK);
		
		MDDWW2Byte(pRouterApp->dwMainAddr,pRouterApp->wMainAddr,bySrc);
		MDDWW2Byte(pMp->Cfg.Met.dwAddr,pMp->Cfg.Met.wAddrEx,byDes);	
		
		if (AddTask(Data,byLen,bySrc,byDes))
		{
			pRouterApp->MpTask.TaskFlag[TRANSTASK_NO/8] |= 1<<(TRANSTASK_NO%8);
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].dwStarTime = gdwRunCount;
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].wMPNo = wMPNo;
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].dwDI = dwDI;
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].wTimeOut = pTaskData->wTimeOut;
			pRouterApp->wUnCompleteTask ++;
			if (pRouterApp->bTaskStatus == FALSE)
				StartTask();
			return TRUE;
		}		
	}
	return FALSE;
}
////////////////////////////////////////////
//	函 数 名 : bTransReadBuf
//	函数功能 : 用于透传数据缓冲区
//	处理过程 : 
//	备    注 : 用于中继转发
//	作    者 : 张顺
//	时    间 : 2017年8月19日
//	返 回 值 : TRUE 添加任务成功 FALSE 添加任务失败
//	参数说明 : wMPNo 任务测量点号 dwDI任务数据标识pData发送数据byDataLen发送报文长度dwTimeOut超时时间
////////////////////////////////////////////
BOOL bTransReadBuf(WORD wMPNo,DWORD dwDI,BYTE *pData,BYTE byDataLen,DWORD dwTimeOut)
{
TRouter_CSG *pRouterApp = NULL;
TMP *pMp = NULL;
DATA_TASK *pTaskData = NULL;
BYTE Data[MAX_TRANSLEN_TX];
BYTE bySrc[6];
BYTE byDes[6];
BYTE *pBuf;
BYTE byLen;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,FALSE);

	pMp = pGetMP(wMPNo);
	CHECKPTR(pMp,FALSE);

	memset(Data,0,sizeof(Data));
	pTaskData = (DATA_TASK *)Data;
	pBuf = (BYTE *)(pTaskData+1);

	byLen = sizeof(DATA_TASK);
	byLen += byDataLen;
	
	if (byLen > MAX_TRANSLEN_TX)
		return FALSE;
	else
	{
		if (pData)
			memcpy(pBuf,pData,byDataLen);
	}

	if (FALSE == Task_Check(TRANSTASK_NO))
	{
		pTaskData->wID = TRANSTASK_NO;					//任务号
		pTaskData->byTaskMode = BIT7;					//需要返回数据		
		pTaskData->byTaskMode |= TASK_PRI_0;			//透传数据最高优先级	
		pTaskData->wTimeOut = (WORD)(dwTimeOut/1000);	//超时时间
		pTaskData->byLen = byDataLen;					//报文长度
		
		MDDWW2Byte(pRouterApp->dwMainAddr,pRouterApp->wMainAddr,bySrc);
		MDDWW2Byte(pMp->Cfg.Met.dwAddr,pMp->Cfg.Met.wAddrEx,byDes);
		
		if (AddTask(Data,byLen,bySrc,byDes))
		{
			pRouterApp->MpTask.TaskFlag[TRANSTASK_NO/8] |= 1<<(TRANSTASK_NO%8);
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].dwStarTime = gdwRunCount;
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].wMPNo = wMPNo;
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].dwDI = dwDI;
			pRouterApp->MpTask.TInfo[TRANSTASK_NO].wTimeOut = pTaskData->wTimeOut;
			pRouterApp->wUnCompleteTask ++;
			if (pRouterApp->bTaskStatus == FALSE)
				StartTask();
			return TRUE;
		}
	}
	return FALSE;
}
////////////////////////////////////////////
//	函 数 名 : TransparentBuf
//	函数功能 : 用于透传数据缓冲区
//	处理过程 : 
//	备    注 : 用于中继转发
//	作    者 : 张顺
//	时    间 : 2017年8月19日
//	返 回 值 : TRUE 收到任务报文 FALSE 添加任务失败或未接收到报文
//	参数说明 : pTxBuf发送缓冲区byTxLen发送报文长度dwTimeOut超时时间pRxBuf接收缓冲区指针pRxLen接收报文长度
////////////////////////////////////////////
BOOL TransparentBuf(BYTE *pTxBuf,BYTE byTxLen,DWORD dwTimeOut,BYTE **pRxBuf,BYTE *pRxLen)
{
TRouter_CSG *pRouterApp = NULL;
T645FmTx07* pTxFm;
BOOL bFrameOk;
DWORD dwTimes;
WORD wMPNo;
BYTE byIndex;
BYTE byLen;

	pRouterApp = GetRouterApp_CSG();
	if (pRouterApp == NULL)
		return FALSE;

	if (pTxBuf == NULL)
		return FALSE;

	bFrameOk = FALSE;
	byLen = byTxLen;
	byLen -= sizeof(T645Head);

	for(byIndex=0;byIndex<byLen;byIndex++)
	{
		if((pTxBuf[byIndex]==0x68) && (pTxBuf[byIndex+7]==0x68))
		{
			bFrameOk = TRUE;
			break;
		}
	}

	if (bFrameOk == FALSE)
		return FALSE;

	pTxFm =(T645FmTx07 *)&pTxBuf[byIndex];
	wMPNo = GetMPNoByAddr(pTxFm->dwAddr,pTxFm->wAddrEx);
	if (wMPNo == 0xFFFF)
		return FALSE;

	pRouterApp->byTransLen = 0;
	dwTimes = dwTimeOut;

	if (dwTimes == 0)
		dwTimes = MAX_TRANS_TIMEOUT;

	if (dwTimes > MAX_TRANS_TIMEOUT)
		dwTimes = MAX_TRANS_TIMEOUT;

	if (FALSE == StopTask())
		return FALSE;

	if (bTransReadBuf(wMPNo,DWSub33(pTxFm->dwDI),pTxBuf,byTxLen,dwTimes))
	{
		dwTimes += 10*1000;										//延长10s等待时间，修正终端和模块的时间差

		dwTimes += 99;
		dwTimes /= 100;
									
		while (dwTimes--)
		{
			if (pRouterApp->byTransLen)
			{
				if (pRouterApp->byTransLen == 0xFF)
					return FALSE;
				else
				{
					*pRxBuf = pRouterApp->byTransBuf;
					*pRxLen = pRouterApp->byTransLen;
					return TRUE;					
				}
			}
			MySleep(100);
		}
		Task_Clean(TRANSTASK_NO);
		DeleteTask(TRANSTASK_NO);
		return FALSE;
	}
	else
		return FALSE;
}
////////////////////////////////////////////
//	函 数 名 : TransparentDI
//	函数功能 : 用于透传数据标识
//	处理过程 : 
//	备    注 : 用于点抄
//	作    者 : 张顺
//	时    间 : 2017年12月29日
//	返 回 值 : TRUE 收到任务报文 FALSE 添加任务失败或未接收到报文
//	参数说明 : wMPNo 测量点号  dwDI数据标识pRxBuf接收缓冲区指针pRxLen接收报文长度
////////////////////////////////////////////
BOOL TransparentDI(WORD wMPNo,DWORD dwDI,BYTE **pRxBuf,BYTE *pRxLen)
{
TRouter_CSG *pRouterApp = NULL;
DWORD dwTimes;

	pRouterApp = GetRouterApp_CSG();
	if (pRouterApp == NULL)
		return FALSE;

	if (FALSE == StopTask())
		return FALSE;

	pRouterApp->byTransLen = 0;

	dwTimes = MAX_TRANS_TIMEOUT;

	if (bTransReadDI(wMPNo,dwDI))
	{
		dwTimes += 10*1000;										//延长10s等待时间，修正终端和模块的时间差
		dwTimes += 99;
		dwTimes /= 100;
									
		while (dwTimes--)
		{
			if (pRouterApp->byTransLen)
			{
				if (pRouterApp->byTransLen == 0xFF)
					return FALSE;
				else
				{
					*pRxBuf = pRouterApp->byTransBuf;
					*pRxLen = pRouterApp->byTransLen;
					return TRUE;					
				}
			}
			MySleep(100);
		}
		Task_Clean(TRANSTASK_NO);
		DeleteTask(TRANSTASK_NO);
		return FALSE;
	}
	else
		return FALSE;
}
////////////////////////////////////////////
//	函 数 名 : bBroadCastTask
//	函数功能 : 添加广播任务
//	处理过程 : 
//	备    注 : 用于广播校时
//	作    者 : 张顺
//	时    间 : 2018年1月14日
//	返 回 值 : TRUE 添加任务成功 FALSE 添加任务失败
//	参数说明 : pData发送数据byDataLen发送报文长度dwTimeOut超时时间
////////////////////////////////////////////
BOOL bBroadCastTask(BYTE *pData,BYTE byDataLen,DWORD dwTimeOut)
{
TRouter_CSG *pRouterApp = NULL;
DATA_TASK *pTaskData = NULL;
BYTE Data[MAX_TRANSLEN_TX];
BYTE bySrc[6];
BYTE byDes[6];
BYTE *pBuf;
BYTE byLen;

	pRouterApp = GetRouterApp_CSG();
	CHECKPTR(pRouterApp,FALSE);

	memset(Data,0,sizeof(Data));
	pTaskData = (DATA_TASK *)Data;
	pBuf = (BYTE *)(pTaskData+1);

	byLen = sizeof(DATA_TASK);
	byLen += byDataLen;
	
	if (byLen > MAX_TRANSLEN_TX)
		return FALSE;
	else
	{
		if (pData)
			memcpy(pBuf,pData,byDataLen);
	}

	if (FALSE == StopTask())
		return FALSE;

	if (FALSE == Task_Check(BROADTASK_NO))
	{
		pTaskData->wID = BROADTASK_NO;									//任务号
		pTaskData->byTaskMode &= ~BIT7;									//不需要返回数据		
		pTaskData->byTaskMode |= TASK_PRI_1;							//广播采用较高优先级	
		pTaskData->wTimeOut = (WORD)(dwTimeOut/1000);					//超时时间
		pTaskData->byLen = byDataLen;									//报文长度
		
		MDDWW2Byte(pRouterApp->dwMainAddr,pRouterApp->wMainAddr,bySrc);	//源地址
		memset(byDes,0x99,6);											//目的地址
		
		if (AddTask(Data,byLen,bySrc,byDes))
		{
			pRouterApp->MpTask.TaskFlag[BROADTASK_NO/8] |= 1<<(BROADTASK_NO%8);
			pRouterApp->MpTask.TInfo[BROADTASK_NO].dwStarTime = gdwRunCount;
			pRouterApp->MpTask.TInfo[BROADTASK_NO].wMPNo = 0xFFFF;
			pRouterApp->MpTask.TInfo[BROADTASK_NO].dwDI = 0xFFFFFFFF;
			pRouterApp->MpTask.TInfo[BROADTASK_NO].wTimeOut = pTaskData->wTimeOut;
			pRouterApp->wUnCompleteTask ++;
			if (pRouterApp->bTaskStatus == FALSE)
				StartTask();
			return TRUE;
		}
	}
	return FALSE;
}
#endif
