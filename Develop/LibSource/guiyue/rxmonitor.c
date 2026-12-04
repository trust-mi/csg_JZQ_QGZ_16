///////////////////////////////////////////////////////////////
//	文 件 名 :rxmonitor.c
//	文件功能 :规约基类中有关接收处理的部分
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"
BOOL GY_RxMonitor(TPort *pPort,TGy *pGy);
static void GY_RxMonitor2(TPort *pPort,TGy *pGy,DWORD dwForce);
///////////////////////////////////////////////////////////////
//	函 数 名 : MoveBuf
//	函数功能 : 去除已处理的接收缓冲区，并将数据前移
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : TRx *p 接收缓冲区控制指针
///////////////////////////////////////////////////////////////
static void MoveBuf(TRx *p)
{
BYTE *pData=p->pBuf; 
DWORD i,j;
    
    if(p->dwRptr>=p->dwWptr)//读指针>=写指针为出错
    {//容错处理
        p->dwRptr=p->dwWptr=0;
        return ;
    }
    if(p->dwWptr>=p->dwSize)//写指针>缓冲区大小
    {//容错处理
        p->dwRptr=p->dwWptr=0;
        return ;
    }
	if(p->dwRptr==0)
		return ; //读指针已经为0
    //向前移动数据
    i=0; j=p->dwRptr;
    while(j<p->dwWptr)
        pData[i++]=pData[j++];
    p->dwRptr=0; //重置读指针
    p->dwWptr=i; //重置写指针
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GY_RxMonitor
//	函数功能 : 规约基类接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hGy 规约句柄
///////////////////////////////////////////////////////////////
BOOL GY_RxMonitor(TPort *pPort,TGy *pGy)
{
TRx *pRx;
DWORD dwLen;
DWORD dwWait=(DWORD)(pGy->GyCfg.wRxDelayMax+pGy->GyCfg.wCommIdleTime);

	pRx		= &pGy->Rx;
	dwLen	= pPort->fRead(pPort,pRx);
	if(pRx->dwWptr == 0)
		return FALSE;	
	if(pRx->dwWptr >= pRx->dwSize)
	{//缓冲区已满，规约处理上有错误,扔掉	
#if(MFUN_GYWATCH)
		if(IsInWatching(pPort))
			WriteRxWatch(&pRx->pBuf[pRx->dwRptr],(DWORD)(pRx->dwWptr-pRx->dwRptr)," [Full]");
		
		if((MRF_PORT==HLBYTE(pPort->Cfg.dwID)) && IsInWatching(pPort))
			FrameUpTrace(0,pRx->pBuf,pRx->dwWptr);
#endif
		pGy->Rx.dwRptr = pGy->Rx.dwWptr =0;
		return FALSE;
	}
	if(dwLen)
	{//有接收			
		pRx->dwBusy		= gdwRunCount;
		GY_RxMonitor2(pPort,pGy,0);			
		return TRUE;
	}
	if((DWORD)(gdwRunCount - pGy->Rx.dwBusy) > dwWait)
	{//报文出现中断
		GY_RxMonitor2(pPort,pGy,1); //先处理一下
#if(FALSE)
		if(IsInWatching(pPort) && (pRx->dwWptr!=pRx->dwRptr))
			WriteRxWatch(&pRx->pBuf[pRx->dwRptr],(DWORD)(pRx->dwWptr-pRx->dwRptr)," [Break]");

		if (MRF_PORT == HLBYTE(pPort->Cfg.dwID))
			FrameUpTrace(0,pRx->pBuf,pRx->dwWptr);
#endif		
		pGy->Rx.dwRptr = pGy->Rx.dwWptr =0;//再丢弃
	}
	return FALSE;
}

void GY_RxMonitor2(TPort *pPort,TGy *pGy,DWORD dwForce)
{
TRx *p=&pGy->Rx;
BYTE *pBuf;
DWORD Rc,dwLastCount=gdwRunCount,dwOldRPtr=0;
DWORD Len;//已处理过的字节数
TMPInfo *pMPInfo;
int MsgLen;
BOOL bInWatch;
	
	//下次发送处理提速,再等待pGy->GyCfg.wCommIdleTime时间	
	MoveBuf(p);//清理接收缓冲区
	if(p->dwRptr >= p->dwWptr)
		return ;
	pBuf=p->pBuf;
	if (!(pGy->DisableUnLock&DU_MAN_MASK))
	{//自动解除
		pGy->DisableUnLock=FALSE;
	}
#if(MFUN_GYWATCH)
	bInWatch=IsInWatching(pPort);
#endif	
	while(1)
	{		
		if((DWORD)(gdwRunCount-dwLastCount) > 300000) 
		{//5分钟没处理完退出
#if(MFUN_GYWATCH)
			if(bInWatch && (p->dwWptr > dwOldRPtr))
				WriteRxWatch(&pBuf[dwOldRPtr],(DWORD)(p->dwWptr-dwOldRPtr),"[OK]");	

			if(MRF_PORT == HLBYTE(pPort->Cfg.dwID))
				FrameUpTrace(0,p->pBuf,p->dwWptr);
#endif			
			p->dwWptr = p->dwRptr =0;
			return;
		}
		MsgLen	= (int)(p->dwWptr-p->dwRptr);
		if(MsgLen <= 0)
		{		
#if(MFUN_GYWATCH)
			if(bInWatch && (dwOldRPtr < p->dwWptr))
				WriteRxWatch(&pBuf[dwOldRPtr],(DWORD)(p->dwWptr-dwOldRPtr),"[ERR]");
			
			if (MRF_PORT==HLBYTE(pPort->Cfg.dwID))
				FrameUpTrace(0,p->pBuf,p->dwWptr);
#endif			
			p->dwWptr = p->dwRptr =0;
			return;
		}
		Rc	= (pGy->fSearchOneFrame)(&pBuf[p->dwRptr],MsgLen);
		Len = (DWORD)(Rc & (~FM_SHIELD)); //已处理过的字节数	
#if(MFUN_GYWATCH)
		bInWatch=IsInWatching(pPort);
#endif
		switch(Rc & FM_SHIELD)
		{
		case FM_OK:
			if(pGy->GyCfg.wMinDevNum && (pGy->GyCfg.wGyMode == MGYM_MASTER))	
			{
				pMPInfo		= pGy->pDI;
				mpComResume(pMPInfo->wMPNo);
			}
			p->wFrameLen		= (WORD)Len;	
			pPort->dwFrameOKTime= gdwRunCount;			
			pPort->pDrvInfo->dwFrameOkTime2 = gdwRunCount;
			pPort->pDrvInfo->dwFrameOkTime	= gdwRunCount;
#if(MFUN_GYWATCH)
			if(bInWatch)
				WriteRxWatch(&pBuf[dwOldRPtr],(DWORD)(p->dwRptr+Len-dwOldRPtr),"[OK]");			
			
			if(MRF_PORT == HLBYTE(pPort->Cfg.dwID))
				FrameUpTrace(0,&pBuf[p->dwRptr],Len);
#endif			
			pGy->fRxMonitor();
			pGy->RetryCnt = 100; //禁止重发
			if(pGy->Tx.dwWptr != pGy->Tx.dwRptr)
			{
#if(MFUN_GYWATCH)
				if(bInWatch)
					WriteTxWatch(pGy->Tx.pBuf,pGy->Tx.dwWptr,NULLP);			
				
				if(MRF_PORT == HLBYTE(pPort->Cfg.dwID))
					FrameUpTrace(1,pGy->Tx.pBuf,pGy->Tx.dwWptr);
#endif				
				pGy->Tx.dwBusy	= gdwRunCount;
				//对有从站式规约的锁定端口(MAX_SLAVE_GYNO为从站规约的结束点)
				if(pPort->Cfg.wDriverID < MAX_SLAVE_GYNO)
					pPort->pDrvInfo->byShareID	= pPort->byShareID;
			}		
			p->dwRptr	+= (WORD)Len; //指针移到下一报文处			
			if(p->dwWptr < p->dwRptr)
			{
				return;
			}
			if(!pGy->DisableUnLock)
			{
				pGy->Rx.dwBusy	= gdwRunCount - pGy->GyCfg.wRxDelayMax; //人为制造接收超时(解锁)
				pGy->Tx.dwBusy	= pGy->Rx.dwBusy;						//发送	
			}
			MoveBuf(p);//清理接收缓冲区
			pPort->byStatus = MPS_IDLE;	
			dwOldRPtr	= 0;
			break;//WCP20061227       return ;//TRUE;
		case FM_ERR:
			if(!Len)
				p->dwRptr++;
			else
				p->dwRptr += Len; //指针移到下一报文处
			break;
		case FM_LESS:
#if(FALSE)
			if(bInWatch && (p->dwWptr+Len-dwOldRPtr))
				WriteRxWatch(&pBuf[dwOldRPtr],(DWORD)(p->dwWptr+Len-dwOldRPtr),"[??]");
			if(dwForce || p->dwRptr)
			{
				if(MRF_PORT == HLBYTE(pPort->Cfg.dwID))
					FrameUpTrace(1,pGy->Tx.pBuf,pGy->Tx.dwWptr);
			}
#endif			
			if(Len)
			{			
				p->dwRptr += Len; //指针移到下一报文处
			}			
			return ;
		}//switch(Rc & FM_SHIELD)
	}//while(1)
}

