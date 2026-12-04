 ///////////////////////////////////////////////////////////////
//	文 件 名 :ondriver.c
//	文件功能 :规约基类中有关驱动的操作
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"

static BOOL MsgCtrl(TPort *pPort,TGy *pGy);
static void TxCtrl_Serial(HPARA hGy);
static void UnLock(TPort *pPort,TGy *pGy);				//释放控制权
static void Lock(TPort *pPort,TGy *pGy);				//接管控制权
static void TxCtrl_Tx(TPort *pPort,TGy *pGy);
static void GY_TxMonitor(TPort *pPort,TGy *pGy);
static BOOL TxEnableMonitor(TPort *pPort,TGy *pGy);
static void TxMonitor2(TPort *pPort,TGy *pGy);
extern BOOL GY_RxMonitor(TPort *pPort,TGy *pGy);
extern BOOL IsNeedResetSerial(HPARA hPort);
void SetTxOkFlag(void);
WORD GetBaudRate(BOOL bReal);

///////////////////////////////////////////////////////////////
//	函 数 名 : OnDriver
//	函数功能 : 规约基类驱动入口
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hGy 规约句柄
///////////////////////////////////////////////////////////////
void OnDriver(void)
{
TGy *pGy=(TGy *)GethGy();
TPort *pPort=(TPort *)GethPort();
TTask *pTask=(TTask *)GethTask();
	
	if(pGy->byJLFlag)
	{//有级联时禁止收发
		if(pGy->byJLCanel 
			&& ((DWORD)(gdwRunCount-pGy->dwOldJLTime) >= 30000))
		{//级联结束后延时30秒退出级联状态
			pGy->byJLFlag	= 0;
			pGy->byJLCanel	= 0;
		}
		return;
	}
	if(pTask->dwFlag_Ctrl & FLAG_TK_GYDBASE)
	{//动态向端口添加删除设备
		GY_FreshDBase(pGy,pPort->Cfg.dwID);
		pTask->dwFlag_Ctrl &= ~FLAG_TK_GYDBASE;
	}
	GY_RxMonitor(pPort,pGy);
	//权限管理
	if(TxEnableMonitor(pPort,pGy)!=TRUE)
		return;
	GY_TxMonitor(pPort,pGy); 
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxCtrl_Serial
//	函数功能 : 串口发送控制
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hGy 规约句柄
///////////////////////////////////////////////////////////////
void TxCtrl_Serial(HPARA hGy)
{
TGy *pGy=(TGy *)hGy;
TPort *pPort=(TPort *)GethPort();
TDrvBuf *pDT=&(pPort->pDrvInfo->Tx);
TTx *pTx=&pGy->Tx;
TSerialCfg *pCfg;

	switch(pPort->byStatus)
	{
	default://MPS_IDLE
		if(pTx->dwRptr == pTx->dwWptr )
			return;
		if(pGy->byMode == MGYM_MASTER)
		{//初始化端口参数
			if(IsNeedResetSerial(pPort))
			{//只有复用端口的情况下						
				pGy->Rx.dwRptr = pGy->Rx.dwWptr = 0; 
				pPort->fReset(pPort);
				MySleep(300);
			}
		}
		pPort->byStatus = MPS_RTS_ON;
		RtsCtrl(pPort,ON); 
		pCfg=&pPort->Cfg.Cfg.SerialCfg; 
		MySleep(pCfg->wRTSOnDelay);
		pPort->fWrite(pPort,pTx);
		pPort->fTxStart(pPort); 
		pPort->byStatus = MPS_TX;		//开始发送
		pPort->dwCtrlTime = gdwRunCount;
		pDT->dwOkTime	= gdwRunCount;	//必需要有的语句
	case MPS_TX:
		pGy->Tx.dwBusy = gdwRunCount;
		TxCtrl_Tx(pPort,pGy);
		return;
	case MPS_RTS_OFF:
		pCfg=&pPort->Cfg.Cfg.SerialCfg;   
		MySleep(pCfg->wRTSOffDelay);
		RtsCtrl(pPort,OFF); 
		pPort->byStatus = MPS_IDLE;		//开始发送
		pPort->dwCtrlTime = gdwRunCount;
		pGy->Tx.dwBusy = gdwRunCount;
		break;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MsgCtrl
//	函数功能 : 消息控制
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hGy 规约句柄
///////////////////////////////////////////////////////////////
BOOL MsgCtrl(TPort *pPort,TGy *pGy)
{
TTx *pTx=&pGy->Tx;
TDrvBuf *pDT;//=&(pPort->pDrvInfo->Tx);
TGyCfg	*pGC=&pGy->GyCfg;

	pDT	= &(pPort->pDrvInfo->Tx);
	//需要 Tx 消息
	if(pGC->wTxdLeftBytes)
	{//需要发送消息 //需要这种消息的是CDT类
		if(pTx->dwRptr < pTx->dwWptr)
		{//上层还没发送完
			return FALSE;
		}
		if( (DWORD)(pDT->dwWptr - pDT->dwRptr) >= pGC->wTxdLeftBytes)
		{//底层
			return FALSE;//需要这种消息的是CDT类
		}
		return TRUE;
	}
	else
	{
		if(pGy->byMode != MGYM_MASTER)	
		{
			if((pPort->byShareID == pPort->pDrvInfo->byShareID)
				&&(pPort->pDrvInfo->bySharedNum >= 2)
				&&((DWORD)(gdwRunCount-pPort->dwFrameOKTime) > 60000))
			{//被动式规约永远不占用端口(端口切换到它时，起个传递作用,如果1分钟以内不切)
				pPort->dwFrameOKTime	= (DWORD)(gdwRunCount-60000-1); //防止溢出
				pPort->pDrvInfo->byShareID ++;
				pPort->pDrvInfo->byShareID %= pPort->pDrvInfo->bySharedNum; 
			}
			return FALSE;
		}	
		//网络口空闲就可以发送
		if(pPort->byType == MPT_ETHERNET)
		{
			if(pTx->dwRptr < pTx->dwWptr)
				return FALSE;
			return TRUE;
		}

	}
	if(!IsACSupply())
	{
		if(pPort->Cfg.wDriverID >= 10)	//系统中表表计规约的起始驱动号
			return FALSE;
	}
	if(!pGC->wTxdIdleTime)
	{
		return FALSE;
	}
	//上层没发送完
	if(pTx->dwRptr < pTx->dwWptr)
	{		
		pGy->Tx.dwBusy	= gdwRunCount;
		return FALSE;
	}
	//底层没发送完
	if(pDT->dwRptr < pDT->dwWptr )
	{
		pGy->Tx.dwBusy	= gdwRunCount;
		return FALSE;
	}
	if((DWORD)(gdwRunCount-pGy->Rx.dwBusy)  >=  pGC->wRxDelayMax)
	{
		if(pGy->bLocked && !(pGy->DisableUnLock&DU_MAN_MASK))
		{			
			UnLock(pPort,pGy);
			//不直接放到UnLock，因为在规约没有数据发送时，每次切换都会花费一个通道空闲的等待时间
			pPort->pDrvInfo->dwUnLockTime	= gdwRunCount;
			return FALSE;
		}		
	}
	//作用1-485口不停收到数据时强行切换到下一轮发送
	if((DWORD)(gdwRunCount-pGy->Tx.dwBusy)  >=  (DWORD)(pGC->wRxDelayMax + pGC->wTxdIdleTime))
	{
		if((!pGy->bLocked) 
			|| (pGy->DisableUnLock&DU_MAN_MASK))
		{
			return TRUE;
		}
	}
	return FALSE; 
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxCtrl_Tx
//	函数功能 : 发送控制
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hGy 规约句柄
///////////////////////////////////////////////////////////////
void TxCtrl_Tx(TPort *pPort,TGy *pGy)
{
#if(MOS_MSVC)
	#define		DELAY	100000		
#else	
	#define		DELAY	500
#endif
TDrvBuf *pDT=&(pPort->pDrvInfo->Tx);

	//写入底层缓冲区
	pPort->fWrite(pPort,&pGy->Tx);
	pDT = &(pPort->pDrvInfo->Tx);
	if( pDT->dwWptr == pDT->dwRptr )
	{//发送完了
		pDT->dwOldPtr = pDT->dwRptr;
		pPort->dwCtrlTime = gdwRunCount;
		pPort->byStatus = MPS_RTS_OFF;
		return;
	}
	if(pDT->dwOldPtr != pDT->dwRptr )
	{//正在发送之中
		pDT->dwOldPtr = pDT->dwRptr;
		pDT->dwOkTime = gdwRunCount;
		return;
	}
	if( (DWORD)(gdwRunCount - pDT->dwOkTime)>DELAY)
	{//500ms还没发出一个字符,说明驱动有误
		pPort->fReset(pPort); //复位端口
		MySleep(300);
		pPort->fTxStart(pPort); //再发送一次 
		pDT->dwOkTime = gdwRunCount;
	}
}

void TxDirect(void)
{
//直接发送
TPort *pPort=(TPort *)GethPort();
TTx	*pTx=(TTx *)GetTx();

#if(MFUN_GYWATCH)
	if(IsInWatching(pPort)&&pTx->dwWptr)
		WriteTxWatch(pTx->pBuf,pTx->dwWptr,NULLP);

	if(MRF_PORT == HLBYTE(pPort->Cfg.dwID))
		FrameUpTrace(1,pTx->pBuf,pTx->dwWptr);
#endif
	pPort->fWrite(pPort,pTx);
	pPort->fTxStart(pPort); 
	pPort->byStatus = MPS_TX; //开始发送
	pPort->dwCtrlTime = gdwRunCount;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxEnableMonitor
//	函数功能 : 端口发送管理权限管理
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年7月24日
//	返 回 值 : BOOL 有发送权，TRUE
//	参数说明 : TPort *pPort,
//				TGy *pGy
///////////////////////////////////////////////////////////////
BOOL TxEnableMonitor(TPort *pPort,TGy *pGy)
{
TDrvInfo *pDI;
	//红外维护口，永远可以发送
	if(pPort == gpPort)
		return TRUE; 
	//网络口永远可以使用
	if(pPort->byType == MPT_ETHERNET)
	{
		return TRUE;
	}
	//被动式规约或系统从规约，允许发送
	if(pGy->byMode != MGYM_MASTER)
	{
		return TRUE;
	}
	pDI=pPort->pDrvInfo;
	if(pDI->bySharedNum<2)
		return TRUE;
	//如果控制权在本端口，则允许发送
	if(pPort->byShareID == pDI->byShareID)
	{
		return TRUE;
	}
	//对有从站式规约的锁定端口(MAX_SLAVE_GYNO为从站规约的结束点)
	if(pPort->Cfg.wDriverID >= MAX_SLAVE_GYNO)
	{//无发送权电表规约的处理
		//主控类规约，主机模式下，非控制端口接收缓冲区清0		
		//清该端口规约接收缓冲区
		pGy->Rx.dwRptr = pGy->Rx.dwWptr=0; 
		//清该端口底层接收缓冲区
		pGy->Rx.dwChipBufRptr = pDI->Rx.dwWptr;
	}
	return FALSE;
}

void GY_TxMonitor(TPort *pPort,TGy *pGy)
{
TTask *pTK;

	if(MsgCtrl(pPort,pGy))
	{		
		if((DWORD)(gdwRunCount-pPort->pDrvInfo->dwUnLockTime) < pGy->GyCfg.wTxdIdleTime)
			return;
		Lock(pPort,pGy);//WCP 2006-3-24		
		TxMonitor2(pPort,pGy);
		if(pGy->GyCfg.wMinDevNum)
		{
			pTK=(TTask*)GethTask();
			if(pTK->dwFlag_Ctrl & FLAG_TK_PORT)
			{//动态修改端口参数
				pPort->fReset(pPort);
				pTK->dwFlag_Ctrl &= ~FLAG_TK_PORT;
				MySleep(300);
			}
			pTK->dwMsgTime = gdwRunCount;
			if(pGy->Tx.dwWptr)
			{//有发送				
				pTK->dwTxTime = gdwRunCount;
			}
		}
	}
	switch(pPort->byType)
	{
	default:
	case MPT_SERIAL: 
		TxCtrl_Serial(pGy);	
		break;
	case MPT_ETHERNET:
		pPort->fWrite(pPort,&pGy->Tx);
		break;
	}
}

void Lock(TPort *pPort,TGy *pGy)
{
TDrvInfo *pDI=pPort->pDrvInfo;

	pPort->byStatus = MPS_IDLE;
	pDI->byShareID = pPort->byShareID;
	//初始化收发的起始时间
	pGy->Rx.dwBusy = gdwRunCount;
	if(pDI->bySharedNum<2)
		return;
	pGy->bLocked = TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : UnLock
//	函数功能 : 释放端口驱动控制权
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年2月28日
//	返 回 值 : BOOL
//	参数说明 : HPARA hPort
///////////////////////////////////////////////////////////////
void UnLock(TPort *pPort,TGy *pGy)
{
TDrvInfo *pDI=pPort->pDrvInfo;

	pGy->bLocked	= FALSE;
	pPort->byStatus = MPS_IDLE;	
	if(pDI->bySharedNum<2)
		return;
	pDI->byShareID ++;
	pDI->byShareID %= pDI->bySharedNum; 
}

void TxMonitor2(TPort *pPort,TGy *pGy)
{
TMPInfo *pMPInfo;

	if(pGy->RetryCnt < pPort->Cfg.RetryCnt && pGy->Tx.dwWptr)
	{
		pGy->RetryCnt++;	
		pGy->Tx.dwRptr = 0;
	}
	else
	{
		if(pGy->byEnSetTime)
			pGy->RetryCnt = 100;
		else
			pGy->RetryCnt = 0;
		pGy->Tx.dwRptr = pGy->Tx.dwWptr = 0;
		pGy->fTxMonitor();
		if(pGy->GyCfg.wMinDevNum 
			&& (pGy->GyCfg.wGyMode == MGYM_MASTER)
			&& pGy->Tx.dwWptr)
		{
			pMPInfo		= pGy->pDI;
			mpAddTxCount(pMPInfo->wMPNo);
		}
	}
	if(pGy->Tx.dwWptr && (pGy->Tx.dwRptr == 0))
	{//有发送，锁定端口控制权		
#if(MFUN_GYWATCH)
		if(IsInWatching(pPort))
			WriteTxWatch(pGy->Tx.pBuf,pGy->Tx.dwWptr,NULLP);		
		
		if(MRF_PORT == HLBYTE(pPort->Cfg.dwID))
			FrameUpTrace(1,pGy->Tx.pBuf,pGy->Tx.dwWptr);
#endif		
		pGy->Tx.dwBusy	= gdwRunCount;
	}
	else
	{//(没有数据发送时直接释放控制权)
		if(!pGy->DisableUnLock)
			UnLock(pPort,pGy);
		if (!(pGy->DisableUnLock&DU_MAN_MASK))
		{//自动解除
			pGy->DisableUnLock=FALSE;
		}
		return;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : PortRxClear
//	函数功能 : 清除接收缓冲区
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年10月23日
//	返 回 值 : void
//	参数说明 : TPort *pPort
///////////////////////////////////////////////////////////////
void PortRxClear(void)
{
TPort *pPort=(TPort *)GethPort();
TRx *pRx=GetRx();	

	pRx->dwWptr =0;
	while(pPort->fRead(pPort,pRx) )
	{
		pRx->dwWptr =0;
	}
	pRx->dwRptr = 0;
	memset(pRx->pBuf,0,pRx->dwSize );
}

void PortTxClear(void )
{
TPort *pPort=(TPort *)GethPort();
TDrvBuf *pDT=&(pPort->pDrvInfo->Tx);
TGy *pGy=(TGy *)GethGy();
TTx *pTx=GetTx();	
int i;

	TxDirect();
	for(i=0;i<1000;i++)
	{
		if(pTx->dwRptr != pTx->dwWptr )
		{
			pPort->fWrite(pPort,pTx); 
		}
		else
		{
			pTx->dwRptr = pTx->dwWptr =0;
			if( pDT->dwRptr == pDT->dwWptr)
			{//底层
				if(pPort->pDrvInfo->SendFlag ==FALSE)
					return ;
			}
		}
		MySleep(20); 
	}
}

BYTE GetRetryCnt(void)
{
TPort *pPort=(TPort *)GethPort();

	return (BYTE)pPort->Cfg.RetryCnt;
}

void SetRetryCnt(BYTE Cnt)
{
TPort *pPort=(TPort *)GethPort();

	pPort->Cfg.RetryCnt=Cnt;
}

WORD GetBaudRate(BOOL bReal)
{
WORD wMPNo	= GetMP();
TPort *pPort=(TPort *)GethPort();
TMP *pMP=pGetMP(wMPNo);

	if(bReal)
		return (WORD)pPort->pDrvInfo->dwBaud;
	if(NULLP != pMP)
	{
		return (WORD)pMP->Cfg.Met.dwBaud;
	}
	return (WORD)pPort->pDrvInfo->dwBaud;
}

void SetTxOkFlag(void)
{
TTask *pTK=(TTask*)GethTask();
TGy *pGy=(TGy *)GethGy();

	pGy->Tx.dwBusy	= gdwRunCount;
	pTK->dwTxTime	= gdwRunCount;
}


