///////////////////////////////////////////////////////////////
//	文 件 名 :cgy.c
//	文件功能 :有关规约的操作
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"

extern BYTE byJSTime;
///////////////////////////////////////////////////////////////
//	函 数 名 : CheckGyCfg
//	函数功能 : 检查规约配置表是否有效
//	处理过程 : 
//	备    注 : 内部类
//	作    者 : 吴成谱
//	时    间 : 2004年1月15日
//	返 回 值 : BOOL 有效返回TRUE
//	参数说明 : TGy *p 规约配置表地址
///////////////////////////////////////////////////////////////
static BOOL CheckGyCfg(TGy *p)
{
TGyCfg *pc=&p->GyCfg;
TPort *pPort=(TPort*)GethPort(); 

	switch(pc->wGyMode)
	{
	case MGYM_MASTER:				//问答式(主)
	case MGYM_SLAVE:				//问答式(从)
	case MGYM_CDT_MASTER:			//循环式(主)	
	case MGYM_CDT_SALVE:			//循环式(从)	
	case MGYM_CALC:					//算法类
		if(pc->wMinDevNum < 1)
			return FALSE;
		p->byMode		= (BYTE)pc->wGyMode;
		break;
	case MGYM_SYS_MASTER:			//系统类（从属于MGYM_MASTER，但无设备,如DF6201 LCD）
	case MGYM_SYS_SLAVE:			//系统类（从属于MGYM_SLAVE，但无设备，如WeiHu）
		if(pc->wMinDevNum !=0)
			return FALSE;
		if(pc->wGyMode==MGYM_SYS_MASTER)
			p->byMode	= MGYM_MASTER;
		else 
			p->byMode	= MGYM_SLAVE;
		break;
	default:
		return FALSE;
	}
	if(pc->wTxdBufSize == 0)
		return TRUE;
	if(pc->wRxMiniChars ==0)
		pc->wRxMiniChars = pc->wRxdBufSize/2;  	
	if(pc->wRxDelayMax < 300)
		pc->wRxDelayMax = 300;
	//字符间隔
	if(pc->wCommIdleTime  < 400 )
		pc->wCommIdleTime = 400;
	if(pc->wGyMode == MGYM_MASTER)
	{//发送间隔
		if(pc->wTxdIdleTime  < 20)
			pc->wTxdIdleTime = 20;
	}
	if(pPort->Cfg.wCharIdle)
		pc->wCommIdleTime = pPort->Cfg.wCharIdle;
	if(pPort->Cfg.wRxDelay)
		pc->wRxDelayMax = pPort->Cfg.wRxDelay;
	if(pc->wGyMode == MGYM_MASTER)
	{
		if(pPort->Cfg.wTxIdle )
			pc->wTxdIdleTime = pPort->Cfg.wTxIdle;
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OnTimeOut
//	函数功能 : 规约基类的定时处理函数
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年1月15日
//	返 回 值 : void
//	参数说明 : HPARA hGy,  规约基类句柄
//				DWORD dwTimeID 定时器ID
///////////////////////////////////////////////////////////////
static void OnTimeOut(DWORD dwTimeID)
{
TGy *p=(TGy *)GethGy();
	
	if(p->fOnTimeOut)
		p->fOnTimeOut(dwTimeID);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SearchOneFrame
//	函数功能 : 搜索一个完整的报文桩函数
//	处理过程 : 
//	备    注 : 这是一个桩函数
//	作    者 : 吴成谱
//	时    间 : 2004年1月15日
//	返 回 值 : DWORD
//	参数说明 : HPARA hGy,规约基类名柄
//				HPARA hBuf,报文缓冲区
//				DWORD dwLen 缓冲区的长度
///////////////////////////////////////////////////////////////
static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
	return FM_ERR | dwLen;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 接收处理的桩函数
//	处理过程 : 
//	备    注 : 这是一个桩函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hApp 应用句柄
///////////////////////////////////////////////////////////////
static void  RxMonitor(void)
{
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 发送处理的桩函数
//	处理过程 : 
//	备    注 : 这是一个桩函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hApp 应用句柄
///////////////////////////////////////////////////////////////
static void  TxMonitor(void)
{
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AppCreate
//	函数功能 : 基于规约平台的标准任务创建过程
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月7日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwAppMemSize,
//				DWORD dwMemID
///////////////////////////////////////////////////////////////
BOOL AppCreate(DWORD dwAppMemSize,DWORD dwMemID)
{
HPARA hApp;

	SethApp(0);
	if(GY_Create()!=TRUE)
		return FALSE;
	if(dwAppMemSize)
	{
		hApp	= MemAlloc(dwAppMemSize,dwMemID);
		if(NULLP==hApp)
		{
			GY_Delete();
			return FALSE;
		}
	}
	else
		hApp	= NULLP;
	SethApp(hApp);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AppDelete
//	函数功能 : 基于规约平台的标准任务删除过程
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月7日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void AppDelete(void)
{
HPARA hApp=GethApp();
	
	GY_Delete();	
	if(hApp)
		MemFree(hApp);
	OS_Quit();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GY_Create
//	函数功能 : 创建规约基类
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 创建成功反回TRUE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL GY_Create(void)
{//创建规约基类
TGy *p=(TGy *)MemAlloc(sizeof(TGy),MMID_CGY);

	if(NULLP==p)
		return FALSE;
	SethGy(p);
	p->fRxMonitor = RxMonitor;
	p->fSearchOneFrame = SearchOneFrame;
	p->fTxMonitor = TxMonitor;
	
	memset(&p->GyCfg,0,sizeof(TGyCfg));
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GY_Delete
//	函数功能 : 删除规约基类
//	处理过程 : 释放基类已申请的所有内存
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void GY_Delete(void)
{
TGy *p=(TGy *)GethGy();

	if(NULLP == p)
		return;
	if(p->apDI)
		MemFree(p->apDI);
	if(p->Rx.pBuf)
		MemFree(p->Rx.pBuf);
	if(p->Tx.pBuf)
		MemFree(p->Tx.pBuf);
	MemFree(p);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GY_Init
//	函数功能 : 规约基类初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 成功返加TRUE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL GY_Init(void)
{//规约初始化
TGy *p=(TGy *)GethGy();
TPort *pPort=(TPort *)GethPort();

	if(CheckGyCfg(p)!=TRUE)	
		return FALSE;
	//初始化数据库
	if(GY_InitDBase(p)!=TRUE)
	{
		PT_DeletePort(pPort->Cfg.dwID);
		Trace("设备错误!!!");
		return FALSE;
	}
	//初始化端口
	if(GY_InitPort(p)!=TRUE)
	{		
		PT_DeletePort(pPort->Cfg.dwID);
		Trace("端口错误!!!");
		return FALSE;
	}
	//加载定时
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
	p->RetryCnt	= 100;
	return TRUE;
}

static WORD InitMPTab(DWORD dwPortID,TMPInfo *pMPInfo,WORD wMaxNum)
{
TMP *pMP;
WORD wNo,wNum=0,wMPNo;
	
	SM_P(MPV_MP);
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);
		if(pMP->byType != MP_METER)
			continue;
		if(wNum >= wMaxNum)
			break;
		if(pMP->dwPortID == dwPortID)
		{
			pMPInfo[wNum].wMPNo	= wMPNo;
			wNum++;
		}
	}
	SM_V(MPV_MP);
	return wNum;
}

static WORD _GetMPNum(DWORD dwPortID)
{
WORD wNo,wNum=0,wMPNo;
TMP *pMP;
	
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);	
		if(!mp_IsValid(wMPNo))
			continue;
		pMP		= pGetMP(wMPNo);
		if(pMP->byType != MP_METER)
			continue;
		if(pMP->dwPortID == dwPortID)
			wNum++;
	}
	return wNum;		
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GY_InitDBase
//	函数功能 : 规约基类的数据库处理初始化部分
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 成功返回TRUE
//	参数说明 : TGy *p 规约基类句柄
///////////////////////////////////////////////////////////////
BOOL GY_InitDBase(TGy *p)
{//初始化数据库
TTask *pTask=gpTask;
TPort *pPort=(TPort *)GethPort();
DWORD dwPortID;//=pPort->Cfg.dwID; 
TGyCfg *pc=&p->GyCfg; 
WORD wNo,wMPNum,wMaxDevNum=MAX_MET_NUM;
TPort *pPort2=gpPort; 
BYTE byPhyNo;

	dwPortID=pPort->Cfg.dwID;
	if((pc->wMinDevNum == 0)
		&&(pPort->Cfg.wDriverID != MSYSGY_376_2))
		return TRUE;
	switch(p->byMode)
	{
	case MGYM_SLAVE:		//问答式(从)
		byPhyNo	= HLBYTE(pPort->Cfg.dwID);	
		for(wNo=0;wNo<Var.wTaskNum;wNo++,pTask++)
		{//判断该端口是否有相同的从站规约，有则不加
			if((!pTask->bValid)||(pTask->hPort == NULLP))
				continue;			
			pPort2	= (TPort *)pTask->hPort;
			if((DWORD)pPort != (DWORD)pPort2)
			{//不是同一任务端口
				if((HLBYTE(pPort2->Cfg.dwID) == byPhyNo)
					&&(pPort2->Cfg.wDriverID == pPort->Cfg.wDriverID))
				{
					return	FALSE;
				}				
			}			
		}
	case MGYM_CDT_SALVE:	//循环式(从)	
		return TRUE;
	default:		
		break;
	}
	//应用程序所管理逻辑设备总数；
	wMPNum		= _GetMPNum( dwPortID );	
	//集中器载波端口可以加1000+块表
	if(HLBYTE(dwPortID) == PORT_ZB)
		wMaxDevNum	= MAX_MP_NUM;
	if(wMPNum > wMaxDevNum)
		wMPNum	= wMaxDevNum;
	p->wMPNum	= wMPNum;
	if(p->wMPNum<p->GyCfg.wMinDevNum)
		return FALSE;
	p->apDI	= MemAlloc(sizeof(TMPInfo)*wMaxDevNum,MMID_REALINFO);
	if(NULLP==p->apDI)
		return FALSE;
	InitMPTab(dwPortID,(TMPInfo *)p->apDI,wMPNum);
	p->pDI = (TMPInfo *)p->apDI;
	p->wNo = 0;
	return TRUE;
}

void GY_FreshDBase(TGy *p,DWORD dwPortID)
{
HPARA hPort=GethPort();
TPort *pPort=(TPort *)hPort;
TMPInfo *pDI;
WORD wNo,wMPNum,wMaxDevNum=MAX_MET_NUM;

	if(NULLP == p->apDI)	
	{//防止设置成上行规约
		PT_Close(hPort,p);
		AppDelete();
		return;
	}
	wMPNum		= _GetMPNum( dwPortID );	//应用程序所管理逻辑设备总数；
	//集中器载波端口可以加1000+块表
	if(pPort->byPhyNo == PORT_ZB)
		wMaxDevNum	= MAX_MP_NUM;
	if(wMPNum > wMaxDevNum)
		wMPNum	= wMaxDevNum;
	p->wMPNum	= wMPNum;
	pDI			= (TMPInfo *)p->apDI;
	wMPNum		= InitMPTab(dwPortID,pDI,wMPNum);
	if(wMPNum)
	{
		p->pDI = pDI;
		p->wNo = 0;
		if(pPort->byPhyNo != PORT_ZB) 
		{
			memset(p->SFlagMap,0,sizeof(p->SFlagMap));	
			for(wNo=0;wNo<p->wMPNum;wNo++)
			{//重新召唤一遍				
				memset(pDI[wNo].Flag,0,MAX_FLAGNO/8);
				memset(pDI[wNo].TimeStamp,0,sizeof(WORD)*MAX_FLAGNO);
			}
		}
		p->pDI = pDI;
		p->wNo = 0;
	}
	else if(pPort->Cfg.wDriverID != MSYSGY_376_2)
	{
		PT_Close(hPort,p);
		AppDelete();
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GY_InitPort
//	函数功能 : 规约基类的端口初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 成功返回TRUE
//	参数说明 : HPARA hGy 规约基类句柄
///////////////////////////////////////////////////////////////
BOOL GY_InitPort(HPARA hGy)
{
TGy *p=(TGy *)GethGy();
TPort *pPort=(TPort *)GethPort();	
BYTE byPortNo=HLBYTE(pPort->Cfg.dwID);
	
	if((p->GyCfg.wRxdBufSize ==0) 
		&& (p->GyCfg.wTxdBufSize ==0))
		return TRUE;
	if(NULLP == pPort)
		return FALSE;
	if(p->GyCfg.wRxdBufSize)
	{
		p->Rx.pBuf  = (BYTE *)MemAlloc(p->GyCfg.wRxdBufSize,MMID_RXDBUF + byPortNo);
		if(NULLP == p->Rx.pBuf)
			return FALSE;
	}
	if(p->GyCfg.wTxdBufSize)
	{
		p->Tx.pBuf	= (BYTE *)MemAlloc(p->GyCfg.wTxdBufSize,MMID_TXDBUF + byPortNo);
		if(NULLP == p->Tx.pBuf)
			return FALSE;
	}
	//打开端口
	if(PT_Open(pPort,hGy) != TRUE)
	{
		if(p->GyCfg.wRxdBufSize)
		{
			MemFree(p->Rx.pBuf);
			p->Rx.pBuf=NULLP;
		}
		if(p->GyCfg.wTxdBufSize)
		{
			MemFree(p->Tx.pBuf);
			p->Tx.pBuf=NULLP;
		}
		return FALSE;
	}
	//用于端口同时存在主备2种规约时，初始化从规约的超时以便于在OnDriver.c中从规约切换
	pPort->dwFrameOKTime	= (DWORD)(gdwRunCount-60000);
	p->Tx.dwSize = p->GyCfg.wTxdBufSize;
	p->Rx.dwSize = p->GyCfg.wRxdBufSize;
	//加载驱动程序
	if(OS_SetTimer(MTID_DRIVER,20)!=TRUE)//设置定时器
		return FALSE;
		
	OS_OnCommand(MCMD_ONDRIVER,(HPARA)OnDriver);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Register
//	函数功能 : 规约基类派生的各种函数的注册功能
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFUNID,规约基类函数ID
//				HPARA hFun,  派生的函数句柄
//				HPARA hPara  函数用到的参数
///////////////////////////////////////////////////////////////
void Register(DWORD dwFUNID,HPARA hFun)
{
TGy *p=(TGy *)GethGy();
	
	if(dwFUNID>=MAX_GY_CALLBACKFUNS)
		return;
	switch(dwFUNID)
	{
	case MGYF_SEARCHONFRAME:
		p->fSearchOneFrame	= (FD_HD)hFun;
		break;
	case MGYF_RXMONITOR:
		p->fRxMonitor		= (FV_V)hFun;
		break;
	case MGYF_TXMONITOR:
		p->fTxMonitor		= (FV_V)hFun;
		break;
	case MGYF_ONTIMEOUT:
		p->fOnTimeOut		= (FV_D)hFun;
		break;
	case MGYF_ONMESSAGE:
		OS_OnCommand(MCMD_ONMESSAGE,(HPARA)hFun);
		break;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GY_SetTimer
//	函数功能 : 规约基类的设置定时器
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwTimerID,定时器ID
//				DWORD dwMSTime，定时间隔，单位MS
///////////////////////////////////////////////////////////////
BOOL GY_SetTimer(DWORD dwTimerID,DWORD dwMSTime)
{
	return OS_SetTimer(dwTimerID,dwMSTime);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetGyCfg
//	函数功能 : 获取规约基类的规约配置表指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : TGyCfg* 获取的规约基类的配置表的指针
//	参数说明 : void
///////////////////////////////////////////////////////////////
TGyCfg* GetGyCfg(void)
{
TGy *p=(TGy *)GethGy();

	return &p->GyCfg; 
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetDriveID
//	函数功能 : 获取规约号
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年7月24日
//	返 回 值 : WORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD GetDriveID(void)
{
TPort *pPort=(TPort *)GethPort();

	return pPort->Cfg.wDriverID; 
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DisableUnLock
//	函数功能 : 禁止自动释放端口控制权
//	处理过程 : 
//	备    注 : 用于一问多答类的规约用于一口多规约的形况下。
//	作    者 : 吴成谱
//	时    间 : 2004年7月24日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void DisableUnLock(BOOL bMan)//禁止释放控制权
{
TGy *p=(TGy *)GethGy();

	p->DisableUnLock=TRUE;
	if (bMan) 
		p->DisableUnLock |= DU_MAN_MASK;
}

void EnableUnLock(void)//手动释放控制权
{
	TGy *p=(TGy *)GethGy();
	p->DisableUnLock=FALSE;
}

void DisRetry(void)
{
TGy *p = (TGy *)GethGy();

	p->RetryCnt	= 100;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsMaster
//	函数功能 : 本机是否是主机端口
//	处理过程 : 
//	备    注 : 
//	作    者 : bst
//	时    间 : 2008年8月12日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL IsMaster(void)
{
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TimeEnable
//	函数功能 : 是否允许对钟
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月12日
//	返 回 值 : BOOL 允许为TRUE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TimeEnable(void)
{
TPort *p=(TPort *)GethPort();
#if(MTST_HISPEED)//增速不允许对钟
	return FALSE;
#endif
	if(NULLP==p)
		return TRUE;
	if(p->dwSSTTime == Var.dwSetTime)
		return FALSE;
	p->dwSSTTime = Var.dwSetTime;
	return (p->Cfg.dwCtrl & MPC_SST);	//端口不许对钟
}

BOOL IsEnSetTime(void)
{//改名，检查清除对钟
TPort *pPort=(TPort *)GethPort();
TGy *pGy;

#if(MD_CSG2015)
	if(byJSTime&(1<<(pPort->byPhyNo-1)))
	{
		byJSTime &=~(1<<(pPort->byPhyNo-1));
		return TRUE;
	}
#else
	if(pPort->hGy)
	{
		pGy	= (TGy*)pPort->hGy;
		if(pGy->byEnSetTime)
		{
			pGy->byEnSetTime	= 0;
			return TRUE;
		}
	}
#endif
	return FALSE;
}

void ModifyBaudRate(DWORD dwBaudVal)
{
TPort* pPort=(TPort*)GethPort();

	pPort->fModifyBaud(pPort,dwBaudVal);
}

