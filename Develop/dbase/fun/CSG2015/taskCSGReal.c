#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :taskCSGReal.c
//	文件功能 :任务数据接口
//	作    者 : jiangjy
//	创建时间 : 2015年5月8日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 : 存贮任务中启动中继采集
/*	历史记录： : (载波口另外考虑)
YBJ 2015年10月8日 修改中继端口
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#define MAX_FWD_POINTS		288		//最多中继点数
#define MAX_FWD_FRAME		200		//最长中继接收帧长度

typedef struct _TCSGTaskInfo{
	DWORD	dwLastUpTime;			//上次上送时间
	DWORD	dwLastCjTime;			//上次采集时间
	DWORD	dwExeNum;				//已执行次数
}TCSGTaskInfo;

typedef struct _TCSGTasksInfo{
	DWORD	dwImagicB;
	TCSGTaskInfo GTasks[MAX_FKTASK_NUM];	
	TCSGTaskInfo FwdTasks[MAX_FKTASK_NUM];	
	DWORD	dwImagicE;
}TCSGTasksInfo;

typedef struct _TCSGHFwd{			//中继报文存贮结构
	DWORD	dwSaveTime;
	BYTE	byLen;					//实际接收帧长度
	BYTE	Buf[MAX_FWD_FRAME];
}TCSGHFwd;
extern BOOL TransparentBuf(BYTE *pTxBuf,BYTE byTxLen,DWORD dwTimeOut,BYTE **pRxBuf,BYTE *pRxLen);

static TCSGTasksInfo *gpCSGTaskCtrl;
static void taskCSGFwdCjDaemon(void);

static void TK_CSGFwd(void)
{//启动中继采集
	OS_SetTimer(MTID_USER,2000);
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)taskCSGFwdCjDaemon);
    OS_Run();	
}

static void InitFwdCjTask(void)
{
TTKI TKI;

	TKI.ihPort = NULLP;
	//加载系统监控任务
	TKI.idwStackSize= 4096;
	TKI.ifTaskEntry	= TK_CSGFwd;
	TKI.iPri	= MTPRI_LOW;
	TKI.iszName = "CSGFwd";
	InstallTask(&TKI);
}

static void InitCSGFWDHData(BYTE byNo)	
{
DWORD dwBlockLen,dwFileLen;
char iszName[80];
TFileInfo FI;

	dwBlockLen	= sizeof(TCSGHFwd);
	dwFileLen	= dwBlockLen*MAX_FWD_POINTS;
	DF_sprintf(iszName,DATA_PATH"/FWD/%d.FWD",byNo);
	if(!FileGetInfo(iszName,&FI))
		FI.FileLen	= 0;
	if(FI.FileLen != dwFileLen)
		CreateFixed(iszName,dwFileLen,FALSE);
}

BOOL InitCSGTaskData(void)
{
DWORD dwFileLen=sizeof(TCSGTasksInfo);
TFileRead FR;
TFileInfo FI;
char szName[]=DATA_PATH"/NVRAM/TASKDATA.NVM";
BYTE byI;

	//启动中继采集任务
	InitFwdCjTask();
	for(byI=0;byI<MAX_FKTASK_NUM;byI++)	
		InitCSGFWDHData(byI);	
	gpCSGTaskCtrl	= MemAlloc(sizeof(TCSGTasksInfo),0);
	if((gpCSGTaskCtrl->dwImagicB == IMAGIC_START) 
		&& (gpCSGTaskCtrl->dwImagicE == IMAGIC_END))
		return TRUE;
	if(!FileGetInfo(szName,&FI))
	{
		CreateFixed(szName,dwFileLen,FALSE);
		memset(gpCSGTaskCtrl,0,sizeof(TCSGTasksInfo));
		return FALSE;
	}
	FR.iszName	= szName;
	FR.idwOffset= 0;
	FR.idwBufLen= min(FI.FileLen,sizeof(TCSGTasksInfo));
	FR.ipvBuf	= gpCSGTaskCtrl;
	FileRead(&FR);
	if(FI.FileLen != dwFileLen)
		CreateFixed(szName,dwFileLen,FALSE);
	return TRUE;
}

void CSGSaveTaskInfo(void)
{//掉电或复位存贮
DWORD dwFileLen=sizeof(TCSGTasksInfo);
TFileWrite FW;
char szName[]=DATA_PATH"/NVRAM/TASKDATA.NVM";

	FW.iszName	= szName;
	FW.idwOffset= 0;
	FW.idwBufLen= sizeof(TCSGTasksInfo);
	FW.ipvBuf	= gpCSGTaskCtrl;
	FileWrite(&FW);
}

void taskCSGFwd(DWORD dwTime,BYTE byNo)
{//中继采集
TCSGFwdTaskCfg *pFwdCfg=pGetCSGFwdTaskCfg(byNo);	
BYTE byUnit;
WORD wInterval;
TTime Time;
DWORD dwOffset,dwTTT;
TCommCfg CommCfg;
TTx JLTx;	
TRx *pJLRx = NULLP;		
TCSGHFwd hFwd={0};
TFileWrite FW;
char szName[80];

	byUnit		= HIBYTE(pFwdCfg->wCjInterval);
	wInterval	= LOBYTE(pFwdCfg->wCjInterval);
	memset(&CommCfg,0,sizeof(TCommCfg));
	if(byUnit == 2)
		wInterval	= 1440;
	else if(byUnit == 1)
		wInterval	*= 60;
	if(byUnit > 3)
		return;
	if(wInterval == 0)
		wInterval	= 15;
	if(byUnit == 3)
	{//月间隔
		Min2Time(dwTime,&Time);
/*		if(Time.Day < 10)
		{//放到上月
			Time.Mon--;
			if(Time.Mon == 0)
			{
				Time.Mon	= 12;
				Time.wYear--;
			}
		}*/
		Time.Day	= 1;
		Time.Hour	= 0;
		Time.Min	= 0;
		dwTTT		= Time2Min(&Time);
		dwOffset	= (Time.Mon-1)*sizeof(TCSGHFwd);
	}
	else
	{//日、小时		
		dwTTT		= (dwTime/wInterval)*wInterval;		
		dwOffset	= dwTTT/wInterval;
		dwOffset	= ((dwOffset%MAX_FWD_POINTS)*sizeof(TCSGHFwd));			
	}
	//中继
	CommCfg.dwComBaud	= pFwdCfg->byBaud*300;
	if(CommCfg.dwComBaud == 0)
		CommCfg.dwComBaud	= 2400;
	if(pFwdCfg->byChkMode == 1)//偶
		CommCfg.dwFlags = 0x20;		
	else if(pFwdCfg->byChkMode == 2)//奇
		CommCfg.dwFlags = 0x10;		

	CommCfg.byCharSize = pFwdCfg->byCharSize;	//字符个数
	CommCfg.dwFlags   |= pFwdCfg->byStopBits== 2?0x80:0x40;

	CommCfg.dwMaxRxTimeOut = pFwdCfg->byTimeOut*1000;//最大接收超时时间(ms)
	CommCfg.dwMaxCharTimeOut = 100*50;  //最大字节超时(ms)
	JLTx.dwRptr = 0;
	JLTx.dwWptr = pFwdCfg->byLen ;
	JLTx.dwSize = pFwdCfg->byLen ;
	JLTx.pBuf	= pFwdCfg->FwdData;	
//#if(CSG_PROVINCE == _CGS_GUIZHOU_)
//贵州台体真是诡异得很
	CommCfg.byPhyNo = pFwdCfg->byPortNo;
//#else
//	CommCfg.byPhyNo = pFwdCfg->byPortNo+1;
//#endif
	if((BYTE)(pFwdCfg->byPortNo) < MAX_DWONPORT_NUM )
	{
		if ( jlWrite( &CommCfg, &JLTx) )
		{
			pJLRx = pGetJLRx();
			if ( pJLRx != NULLP )
			{
				if(pJLRx->dwWptr > MAX_FWD_FRAME)
					hFwd.byLen	= MAX_FWD_FRAME;
				else
					hFwd.byLen	= (BYTE)pJLRx->dwWptr;
				memcpy(hFwd.Buf,pJLRx->pBuf,hFwd.byLen);
				DF_sprintf(szName,DATA_PATH"/FWD/%d.FWD",byNo);
				hFwd.dwSaveTime	= dwTTT;
				FW.idwOffset	= dwOffset;
				FW.ipvBuf		= &hFwd;
				FW.idwBufLen	= sizeof(TCSGHFwd);
				FW.iszName		= szName;
				FileWrite(&FW);
			}
		}
	}
#if(MT_MODULE == MT_DF6203_JZQ)
	else if((pFwdCfg->byPortNo == 0x1F) || (pFwdCfg->byPortNo == 0x20))
	{
		BYTE *pRec;
		BYTE byRxLen;
		if(TransparentBuf(pFwdCfg->FwdData,pFwdCfg->byLen,(DWORD)(pFwdCfg->byTimeOut*1000),&pRec,&byRxLen))
		{
			if(byRxLen > MAX_FWD_FRAME)
				hFwd.byLen	= MAX_FWD_FRAME;
			else
				hFwd.byLen	= byRxLen;
			memcpy(hFwd.Buf,pRec,hFwd.byLen);
			DF_sprintf(szName,DATA_PATH"/FWD/%d.FWD",byNo);
			hFwd.dwSaveTime	= dwTTT;
			FW.idwOffset	= dwOffset;
			FW.ipvBuf		= &hFwd;
			FW.idwBufLen	= sizeof(TCSGHFwd);
			FW.iszName		= szName;
			FileWrite(&FW);
		}
	}
#endif
}

static void FwdCjDamon(BYTE byNo)
{//中继采集
TCSGFwdTaskCfg *pFwdCfg=pGetCSGFwdTaskCfg(byNo);
DWORD dwTime=Var.dwRunTime,dwTime2;
BYTE byUnit;
WORD wInterval;
TTime Time,Time2;

	if(NULLP == pFwdCfg)
		return;
	if(pFwdCfg->wExeTimes 
		&& (gpCSGTaskCtrl->FwdTasks[byNo].dwExeNum >= pFwdCfg->wExeTimes))
		return;
	byUnit		= HIBYTE(pFwdCfg->wCjInterval);
	wInterval	= LOBYTE(pFwdCfg->wCjInterval);
	if(byUnit > 3)
		return;
	if(wInterval == 0)
		wInterval	= 15;
	if((gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime == 0)
		||((dwTime < gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime)&&(dwTime > pFwdCfg->dwCjBaseTime)))
	{//初始化第一个值		
		if(byUnit == 3)
		{//月采集
			Min2Time(pFwdCfg->dwCjBaseTime,&Time);
			Min2Time(dwTime,&Time2);
			if(pFwdCfg->dwCjBaseTime < dwTime)
			{				
				Time.wYear	= Time2.wYear;
				Time.Mon	= Time2.Mon;
				if((Time.Day*1440+Time.Hour*60+Time.Min) >= (Time2.Day*1440+Time2.Hour*60+Time2.Min))
				{
					Time.Mon--;
					if(Time.Mon == 0)
					{
						Time.Mon	= 12;
						Time.wYear--;
					}	
				}
			}
			else
			{	
				Time.Mon--;
				if(Time.Mon == 0)
				{
					Time.Mon	= 12;
					Time.wYear--;
				}				
			}	
			gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime		= Time2Min(&Time);
		}
		else if(byUnit == 2)
		{//日采集
			wInterval	= 1440;
			if(pFwdCfg->dwCjBaseTime < dwTime)
				gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime	= ((dwTime/1440)*1440)-1440+pFwdCfg->dwCjBaseTime%1440;
			else
				gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime	= pFwdCfg->dwCjBaseTime-1440;
		}	
		else 
		{//小时、分钟采集
			if(byUnit)
				wInterval	*= 60;
			if(pFwdCfg->dwCjBaseTime < dwTime)
				gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime	= ((dwTime/wInterval)*wInterval)-wInterval+pFwdCfg->dwCjBaseTime%wInterval;
			else
				gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime	= pFwdCfg->dwCjBaseTime-wInterval;
		}
	}
	//小于采集基准时间，不采
	if(dwTime < pFwdCfg->dwCjBaseTime)
		return;
	if(byUnit == 3)
	{//月采集
		Min2Time(gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime,&Time2);
		Min2Time(dwTime,&Time);
		if((Time2.Mon != Time.Mon)
			&&((Time.Day*1440+Time.Hour*60+Time.Min) >= (Time2.Day*1440+Time2.Hour*60+Time2.Min)))
		{
			taskCSGFwd(dwTime,byNo);
			//开始采集
			Time2.wYear	= Time.wYear;
			Time2.Mon	= Time.Mon;
			gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime		= Time2Min(&Time2);
		}
	}
	else if(byUnit == 2)
	{
		wInterval	= 1440;
		dwTime2		= (dwTime-gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime);
		if(dwTime2 >= wInterval)
		{			
			taskCSGFwd(dwTime,byNo);
			//中继采集
			gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime	= ((dwTime/1440)*1440)+pFwdCfg->dwCjBaseTime%1440;
		}
	}	
	else 
	{
		dwTime2		= (dwTime-gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime);
		if(dwTime2 >= wInterval)
		{
			taskCSGFwd(dwTime,byNo);
			//中继采集
			gpCSGTaskCtrl->FwdTasks[byNo].dwLastCjTime	= ((dwTime/wInterval)*wInterval)+pFwdCfg->dwCjBaseTime%wInterval;
		}		
	}	
}

void taskCSGFwdCjDaemon(void)
{
static BYTE byI=0;
BYTE byTaskNo;
	
	for(;byI<MAX_FKTASK_NUM;byI++)
	{
		if(sys_CSGNo2FwdTask(byI,&byTaskNo))
		{
			FwdCjDamon(byI);			
			byI++;
			break;
		}	
	}
	if(byI >= MAX_FKTASK_NUM)
		byI	= 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : taskCSGReadFwd
//	函数功能 : 读历史中继数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年5月8日
//	返 回 值 : BOOL
//	参数说明 : TTime *pTime,
//				BYTE byTaskNo,
//				BYTE *pBuf,
//				BYTE *pbyLen
///////////////////////////////////////////////////////////////
BOOL taskCSGReadFwd(TTime *pTime,BYTE byTaskNo,BYTE *pBuf,BYTE *pbyLen)
{
TCSGFwdTaskCfg *pFwdCfg;	
BYTE byUnit;
WORD wInterval;
TTime Time;
DWORD dwOffset,dwTTT;
TCSGHFwd hFwd={0};
TFileRead FR;
char szName[80];
BYTE byNo,byI;
DWORD dwTime;

	if(!sys_CSGFwdTask2No(byTaskNo,&byNo))
		return FALSE;
	pFwdCfg		= pGetCSGFwdTaskCfg(byNo);
	byUnit		= HIBYTE(pFwdCfg->wCjInterval);
	wInterval	= LOBYTE(pFwdCfg->wCjInterval);
	if(byUnit == 2)
		wInterval	= 1440;
	else if(byUnit == 1)
		wInterval	*= 60;
	if(byUnit > 3)
		return FALSE;
	if(wInterval == 0)
		wInterval	= 15;
	if(byUnit == 3)
	{//月间隔
		memcpy(&Time,pTime,sizeof(TTime));
		Time.Day	= 1;
		Time.Hour	= 0;
		Time.Min	= 0;
		dwTTT		= Time2Min(&Time);
		dwOffset	= Time.Mon*sizeof(TCSGHFwd);
	}
	else
	{//日、小时		
		dwTime		= Time2Min(pTime);
		dwTTT		= (dwTime/wInterval)*wInterval;		
		dwOffset	= dwTTT/wInterval;
		dwOffset	= ((dwOffset%MAX_FWD_POINTS)*sizeof(TCSGHFwd));			
	}
	DF_sprintf(szName,DATA_PATH"/FWD/%d.FWD",byNo);
	FR.idwOffset	= dwOffset;
	FR.ipvBuf		= &hFwd;
	FR.idwBufLen	= sizeof(TCSGHFwd);
	FR.iszName		= szName;
	if(FileRead(&FR) == 0)
	{
		if(hFwd.dwSaveTime == dwTTT)		
		{
			*pbyLen	= hFwd.byLen;
			if(*pbyLen > MAX_FWD_FRAME)
				*pbyLen = MAX_FWD_FRAME;
			for(byI=0;byI<hFwd.byLen;byI++)
			{
				if(hFwd.Buf[byI] != 0xFE)
					break;
			}
			*pbyLen	-= byI;
			memcpy(pBuf,&hFwd.Buf[byI],*pbyLen);
			return TRUE;
		}
	}
	return FALSE;
}

void taskCSGWriteUpTime(BYTE byTaskNo,BYTE byType,DWORD dwTime)
{
BYTE byNo;
TCSGGTaskCfg *pTask;
TCSGFwdTaskCfg *pFwdTask;
DWORD dwNowTime = dwTime/60;
DWORD dwMin,dwUpBaseTime,dwLastUpTime;
DWORD dwMon,dwMon1;
WORD wUpInterval;
BOOL bRc = FALSE;
TTime Time,Time1,Time2;

	if(byType == 0)
	{//普通任务
		if(sys_CSGGTask2No(byTaskNo,&byNo))
		{
			pTask = pGetCSGGTaskCfg(byNo);
			wUpInterval = pTask->wUpInterval;
			dwUpBaseTime = pTask->dwUpBaseTime;
			bRc = TRUE;
		}
	}
	else if(sys_CSGFwdTask2No(byTaskNo,&byNo))
	{
		pFwdTask = pGetCSGFwdTaskCfg(byNo);
		wUpInterval  = pFwdTask->wUpInterval;
		dwUpBaseTime = pFwdTask->dwUpBaseTime;
		bRc = TRUE;
	}
	if(bRc)
	{
		switch(HIBYTE(wUpInterval))
		{
		case 0://分钟
		dwMin = LOBYTE(wUpInterval);
			break;
		case 1://小时
		dwMin = 60*LOBYTE(wUpInterval);
			break;
		case 2://日
		dwMin = 1440*LOBYTE(wUpInterval);
			break;
		case 3://月
		dwMin = LOBYTE(wUpInterval);
			break;
		}
		if(HIBYTE(wUpInterval)<=2)
		{//分时日
			if(dwMin == 0)			//..add by zsm 160511 for no reset
				dwMin	= 1;
			if(dwNowTime == dwUpBaseTime)//刚配置任务时，更新上一次上报时间为上报基准时间的前一个点
				dwLastUpTime = (dwUpBaseTime - dwMin);
			else
			{//将上次上报的时间规整为基准时间加周期的整数倍
				dwLastUpTime = ((dwNowTime-dwUpBaseTime+(dwMin-1))/dwMin*dwMin+dwUpBaseTime);
			}
		}
		else
		{//月
			if(dwMin == 0)        //..add by zsm 160511 for no reset
				dwMin	= 1;
			if(dwNowTime == dwUpBaseTime)
			{//配置参数时设置
				Min2Time(dwUpBaseTime,&Time);
				dwMon = (DWORD)((Time.wYear*12+(Time.Mon-1))-dwMin);
				Time.wYear	= (WORD)(dwMon/12);
				Time.Mon	= (BYTE)(dwMon%12+1);
				dwLastUpTime = Time2Min(&Time);
			}
			else
			{
				Min2Time(dwNowTime,&Time1);
				Min2Time(dwUpBaseTime,&Time);
				dwMon1 = Time1.wYear*12+Time1.Mon-1;
				dwMon = Time.wYear*12+Time.Mon-1;
				if((dwMon != dwMon1)&&((dwMon1-dwMon) >= dwMin)
					//&&(MDW(0,Time1.Day,Time1.Hour,Time1.Min)>=MDW(0,Time.Day,Time.Hour,Time.Min)
				)
				{
					dwMon1		= (dwMon1-dwMon+(dwMin-1))/dwMin*dwMin+dwMon;
					Time.wYear  = (WORD)(dwMon1/12);
					Time.Mon	= (BYTE)(dwMon1%12+1);
				}
				dwLastUpTime = Time2Min(&Time);						
			}
		}
		dwLastUpTime *=60;
		Sec2Time(dwLastUpTime,&Time2);
		//			gpCSGTaskCtrl->GTasks[byNo].dwLastUpTime = indw(MREG_Y2KSECS);
		if(byType == 0)
			gpCSGTaskCtrl->GTasks[byNo].dwLastUpTime	= dwLastUpTime;
		else
			gpCSGTaskCtrl->FwdTasks[byNo].dwLastUpTime	= dwLastUpTime;
	}
}

void taskCSGReadUpTime(BYTE byTaskNo,BYTE byType,DWORD *pdwTime)
{
BYTE byNo;
TCSGGTaskCfg *pTask;
TCSGFwdTaskCfg *pFwdTask;
DWORD dwTime = indw(MREG_Y2KSECS);

	if(byType == 0)
	{//普通任务
		if(sys_CSGGTask2No(byTaskNo,&byNo))
		{
			pTask = pGetCSGGTaskCfg(byNo);
			if((dwTime < gpCSGTaskCtrl->GTasks[byNo].dwLastUpTime)&&((dwTime/60) >= pTask->dwUpBaseTime))
			{//对时引起
				taskCSGWriteUpTime(byTaskNo,byType,dwTime);
			}
			*pdwTime	= gpCSGTaskCtrl->GTasks[byNo].dwLastUpTime;
		}
	}
	else if(sys_CSGFwdTask2No(byTaskNo,&byNo))
	{
		pFwdTask = pGetCSGFwdTaskCfg(byNo);
		if((dwTime < gpCSGTaskCtrl->FwdTasks[byNo].dwLastUpTime)&&((dwTime/60) >= pFwdTask->dwUpBaseTime))
		{//对时引起
			taskCSGWriteUpTime(byTaskNo,byType,dwTime);
		}
		*pdwTime	= gpCSGTaskCtrl->FwdTasks[byNo].dwLastUpTime;
	}
}

void taskCSGGetCJTime(BYTE byTaskNo,BYTE byType,TTime *pCjTime)
{
TCSGGTaskCfg *pTask;
TCSGFwdTaskCfg *pFwdTask;
DWORD dwUpTime,dwMin,dwCjBaseTime,dwTime;
DWORD dwMon,dwMon1;
WORD wCjInterval;
BYTE byNo,byFre_Up;
BOOL bRc = FALSE;
TTime Time,Time1;

	if(byType == 0)
	{//普通任务
		if(sys_CSGGTask2No(byTaskNo,&byNo))
		{
			pTask = pGetCSGGTaskCfg(byNo);
			wCjInterval  = pTask->wCjInterval;
			dwCjBaseTime = pTask->dwCjBaseTime;
			byFre_Up	 = pTask->byFre_Up;
			bRc = TRUE;
		}
	}
	else if(sys_CSGFwdTask2No(byTaskNo,&byNo))
	{
		pFwdTask = pGetCSGFwdTaskCfg(byNo);
		wCjInterval  = pFwdTask->wCjInterval;
		dwCjBaseTime = pFwdTask->dwCjBaseTime;
		byFre_Up	 = pFwdTask->byFre_Up;
		bRc = TRUE;
	}
	if(bRc)
	{
		switch(HIBYTE(wCjInterval))
		{
		case 0://分钟
			dwMin = LOBYTE(wCjInterval)*max(byFre_Up,1);
			break;
		case 1://小时
			dwMin = 60*LOBYTE(wCjInterval)*max(byFre_Up,1);
			break;
		case 2://日
			dwMin = 1440*LOBYTE(wCjInterval)*max(byFre_Up,1);
			break;
		case 3://月
			dwMin = LOBYTE(wCjInterval)*max(byFre_Up,1);
			break;
		}
		taskCSGReadUpTime(byTaskNo,byType,&dwUpTime);
		if(HIBYTE(wCjInterval)<=2)
		{
			if(dwMin == 0)
				dwMin	= 60;
			dwUpTime /= 60;
			dwUpTime = (dwUpTime - dwCjBaseTime)/dwMin*dwMin+dwCjBaseTime;
			dwTime = (dwUpTime/dwMin*dwMin)*60;
		}
		else if(HIBYTE(wCjInterval)==3)
		{
			Sec2Time(dwUpTime,&Time);
			Min2Time(dwCjBaseTime,&Time1);
			dwMon  = (DWORD)((Time.wYear*12+Time.Mon-1));
			dwMon1 = (DWORD)((Time1.wYear*12+Time1.Mon-1));
			dwMon  = (DWORD)(dwMon1+(dwMon-dwMon1));
			Time1.wYear = (WORD)(dwMon/12);
			Time1.Mon	= (BYTE)(dwMon%12+1);
			Time1.Min	= 0;
			Time1.Hour	= 0;
			dwTime = Time2Sec(&Time1);
		}
		else
			dwTime = dwUpTime/(1440*60)*(1440*60);
		Sec2Time(dwTime,pCjTime);
	}
}

void TimeInOrder(BYTE byTaskNo,BYTE byType,TTime *pSTime,TTime *pETime,TTime *pUpTime)
{
BYTE byNo;
TCSGGTaskCfg *pTask;
TCSGFwdTaskCfg *pFwdTask;
DWORD dwNowMin = indw(MREG_Y2KSECS)/60;
DWORD dwUpTime,dwInterval;
DWORD dwMon,dwUpBaseTime;
WORD wUpInterval;
BOOL bRc = FALSE;
TTime Time,Time1;
WORD wClass[4] = {1,60,1440,1}; 

	if(byType == 0)
	{//普通任务
		if(sys_CSGGTask2No(byTaskNo,&byNo))
		{
			pTask = pGetCSGGTaskCfg(byNo);
			wUpInterval = pTask->wUpInterval;
			dwUpBaseTime = pTask->dwUpBaseTime;
			bRc = TRUE;
		}
	}
	else if(sys_CSGFwdTask2No(byTaskNo,&byNo))
	{
		pFwdTask = pGetCSGFwdTaskCfg(byNo);
		wUpInterval  = pFwdTask->wUpInterval;
		dwUpBaseTime = pFwdTask->dwUpBaseTime;
		bRc = TRUE;
	}
	if(bRc)
	{
		switch(HIBYTE(wUpInterval))
		{
		case 0:	dwInterval = LOBYTE(wUpInterval);	break;	//分钟
		case 1:	dwInterval = 60*LOBYTE(wUpInterval);break;	//小时
		case 2:	dwInterval = 1440*LOBYTE(wUpInterval);break;//日
		case 3:	dwInterval = LOBYTE(wUpInterval);	break;	//月
		}
		taskCSGReadUpTime(byTaskNo,byType,&dwUpTime);
		dwUpTime /=60;
		if(HIBYTE(wUpInterval)<=2)
		{
			if(dwInterval == 0)
				dwInterval	= 60;
			if(dwUpTime == 0)
			{//上次上报时间为当前时间的前一个理论上报时间
				if(dwNowMin > ((dwUpBaseTime)+dwInterval))
					dwUpTime = ((dwNowMin - dwUpBaseTime)/dwInterval-1)*dwInterval+dwUpBaseTime;
				else
					dwUpTime = dwUpBaseTime - dwInterval;
			}
			if(dwNowMin-dwUpTime > dwInterval*3)//最大补报间隔为3个周期
				dwUpTime	= dwNowMin-dwInterval*3;
			dwUpTime = (dwUpTime-dwUpBaseTime)/dwInterval*dwInterval+dwUpBaseTime;//规整为上次理论上报时间
			Min2Time(dwUpTime,pSTime);
			Min2Time(dwUpTime+wClass[HIBYTE(wUpInterval)],pETime);
			Min2Time(dwUpTime+dwInterval,pUpTime);
#if(MUSER == MAR_GUI_ZHOU)
			if (byType == 0)
			{
				BYTE byI;
				for (byI=0;byI<ArraySize(pTask->adwDI);byI++)
				{
					if (HIWORD(pTask->adwDI[byI]) == 0x0610)
					{
						Min2Time((DWORD)(dwUpTime-dwInterval),pSTime);
						Min2Time(dwUpTime,pETime);
						break;
					}
				}
			}
#endif
		}
		else
		{
			Min2Time(dwNowMin,&Time);
			if(dwUpTime == 0)
			{//上次上报时间为当前时间的前一个理论上报时间				
				Min2Time(dwUpBaseTime,&Time1);
				dwMon  = Time.wYear*12+Time.Mon-1-1;
				Time1.wYear = (WORD)(dwMon/12);
				Time1.Mon	= (BYTE)(dwMon%12+1);
				dwUpTime	= Time2Min(&Time1);
			}
			Min2Time(dwUpTime,&Time1);
			dwMon = Time1.wYear*12+Time1.Mon-1;
			if((Time.wYear*12+Time.Mon-1-dwMon) > 1)
				dwMon	= Time.wYear*12+Time.Mon-1-1;
			memset(pSTime,0,sizeof(TTime));
			memset(pETime,0,sizeof(TTime));
			memset(pUpTime,0,sizeof(TTime));
			pSTime->Day  = 1;
			pSTime->Mon  = (BYTE)(dwMon%12+1);
			pSTime->wYear= (WORD)(dwMon/12);
			dwMon ++;
			pETime->Day  = 1;
			pETime->Mon  = (BYTE)(dwMon%12+1);
			pETime->wYear= (WORD)(dwMon/12);
			dwMon += (dwInterval-1);
			pUpTime->Day =1;
			pUpTime->Mon = (BYTE)(dwMon%12+1);
			pUpTime->wYear=(WORD)(dwMon/12);
		}
	}
}

BOOL IsHaveLoadTask(void)
{
TCSGGTaskCfg TaskCfg;
BYTE byI;

	for (byI=1;byI<=254;byI++)
	{
		memset(&TaskCfg,0,sizeof(TCSGGTaskCfg));
		if (sys_CSGGetGTaskCfg(byI,&TaskCfg))
		{
			if (TaskCfg.byValid)
			{
				if (HIWORD(TaskCfg.adwDI[0]) == 0x0610)
					break;
			}
		}
	}
	if (byI <= 254)
		return TRUE;
	else
		return FALSE;
}

static DWORD GetMonCycle(TTime *pTime)
{
DWORD dwTime;
TTime Time;
DWORD dwTmp;

	dwTime = Time2Min(pTime);
	memcpy(&Time,pTime,sizeof(TTime));
	Time.Mon += 1;
	if (Time.Mon > 12)
	{
		Time.wYear ++;
		Time.Mon = 1;
	}
	if (Time.Mon == 2)
	{
		if (Time.wYear%4)
		{
			if (Time.Day >= 28)
				Time.Day = 28;
		}
		else
		{
			if (Time.Day >= 29)
				Time.Day = 29;
		}
	}
	else if ((Time.Mon==4)||(Time.Mon==6)||(Time.Mon==9)||(Time.Mon==11))
	{
		if (Time.Day >= 30)
			Time.Day = 30;
	}
	dwTmp = Time2Min(&Time);
	if (dwTmp > dwTime)
		return (DWORD)(dwTmp-dwTime);
	return 43200;
}

static DWORD GetLastMonTime(DWORD dwBaseTime,DWORD dwTime)
{
TTime TimeBase,TimeNow;
DWORD dwTmp;

	Min2Time(dwBaseTime,&TimeBase);
	Min2Time(dwTime,&TimeNow);
	TimeBase.wYear = TimeNow.wYear;
	TimeBase.Mon = TimeNow.Mon;
	dwTmp = Time2Min(&TimeBase);
	if (dwTmp > dwTime)
	{
		if (TimeBase.Mon > 1)
			TimeBase.Mon--;
		else
		{
			TimeBase.wYear--;
			TimeBase.Mon = 12;
		}
		dwTmp = Time2Min(&TimeBase);
	}
	return dwTmp;
}

DWORD TaskCJIntervalToTime(WORD wCJInterval)
{
BYTE byUnit,byPeriod;
DWORD dwInc=0;

	byUnit = HIBYTE(wCJInterval);
	byPeriod = LOBYTE(wCJInterval);
	if (byPeriod)
	{
		switch(byUnit)
		{
		case 0:
			dwInc = byPeriod;
			break;
		case 1:
			dwInc = (DWORD)(60*byPeriod);
			break;
		case 2:
			dwInc = (DWORD)(1440*byPeriod);
			break;
		case 3:
		default:
			dwInc = 0;
			break;
		}
	}
	if (dwInc == 0)
		dwInc = 60;
	return dwInc;
}

void SetCurvCJInterval(void)
{
TSysCfg *pSysCfg = &gSysCfg;
TCSGGTaskCfg GTaskCfg;
BYTE byTaskNo,byI,byTmp=0;
DWORD dwInc=0;

	memset(pSysCfg->dwMetCurvInterval, 0, sizeof(pSysCfg->dwMetCurvInterval));
	for (byTaskNo=1;byTaskNo<=254;byTaskNo++)
	{
		memset(&GTaskCfg,0,sizeof(TCSGGTaskCfg));
		if (sys_CSGGetGTaskCfg(byTaskNo,&GTaskCfg))
		{
			if (GTaskCfg.byValid)
			{
				dwInc = TaskCJIntervalToTime(GTaskCfg.wCjInterval);
				if (HIWORD(GTaskCfg.adwDI[0])==0x0610)
				{
					for (byI=0;(byI<GTaskCfg.byDINum)&&(byI<ArraySize(GTaskCfg.adwDI));byI++)
					{
						byTmp = LHBYTE(GTaskCfg.adwDI[byI]);
						if (byTmp == 0 || byTmp > 8)
							continue;
						if (pSysCfg->dwMetCurvInterval[byTmp-1])
							pSysCfg->dwMetCurvInterval[byTmp-1] = min(dwInc,pSysCfg->dwMetCurvInterval[byTmp-1]);
						else
							pSysCfg->dwMetCurvInterval[byTmp-1] = dwInc;
					}
				}
			}
		}
	}
}

void ComTaskExeDaemon(void)
{
TCSGGTaskCfg TaskCfg;
DWORD dwTime;
DWORD dwTmp;
DWORD dwInc;
BOOL bRc;
BYTE byNo;
BYTE byTaskNo;
BYTE byUnit;
BYTE byPeriod;
TTime Time;
DWORD dwCjBaseTime;

	CHECKPTR0(gpCSGTaskCtrl);
	for (byTaskNo=1;byTaskNo<=254;byTaskNo++)
	{
		bRc = FALSE;
		dwTime = Time2Min(&gSysTime);
		memset(&TaskCfg,0,sizeof(TCSGGTaskCfg));
		if (sys_CSGGetGTaskCfg(byTaskNo,&TaskCfg))
		{
			if (TaskCfg.byValid)
			{
				dwCjBaseTime = TaskCfg.dwCjBaseTime;
				if (dwTime >= dwCjBaseTime)
				{
					byUnit = HIBYTE(TaskCfg.wCjInterval);
					byPeriod = LOBYTE(TaskCfg.wCjInterval);
					if (byPeriod)
					{
						dwInc = TaskCJIntervalToTime(TaskCfg.wCjInterval);
						if ((byUnit <= 3)&&(dwInc != 0))
						{
							if (byUnit <= 2)
							{
								dwTime -= dwCjBaseTime;
								dwTime /= dwInc;
								dwTime *= dwInc;
								dwTime += dwCjBaseTime;
							}
							else
								dwTime = GetLastMonTime(dwCjBaseTime,dwTime);

							if (sys_CSGGTask2No(byTaskNo,&byNo))
							{
								if (gpCSGTaskCtrl->GTasks[byNo].dwLastCjTime)
								{
									if (gpCSGTaskCtrl->GTasks[byNo].dwLastCjTime > dwTime)
										bRc = TRUE;
									else
									{
										if (byUnit == 3)
										{
											Min2Time(gpCSGTaskCtrl->GTasks[byNo].dwLastCjTime,&Time);
											dwInc = GetMonCycle(&Time);
										}
										dwTmp = (DWORD)(dwTime-gpCSGTaskCtrl->GTasks[byNo].dwLastCjTime);
										if (dwTmp >= dwInc)
											bRc = TRUE;
									}
								}
								else
									bRc = TRUE;

								if (bRc)
								{
									SetTaskFlag(&TaskCfg);
									gpCSGTaskCtrl->GTasks[byNo].dwLastCjTime = dwTime;
								}
							}
						}
					}
				}
			}
		}
	}
}
#endif
