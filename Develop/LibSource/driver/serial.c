#include "Flats.h"

BOOL Serial_Open(HPARA hPort);
DWORD SerialRead (HPARA hPort,HPARA hBuf);
DWORD SerialWrite(HPARA hPort,HPARA hBuf);
static void Reset(HPARA hPort);
static void ModifyBaud(HPARA hPort,DWORD dwBaudVal);
static void SC2DI(TPort *p);
#define FIVEMINUTE			(5000*60)
static DWORD Old485TxTime[2],dwTx485EndFlag=0;

BOOL Serial_Open(HPARA hPort)
{//OK
TPort *pPort=(TPort *)hPort;
WORD wNo=pPort->byPhyNo;
TDrvCfg  *pDC=&SerDrvCfg[wNo];
TDrvInfo *pDI=&SerDrvInfo[wNo];
TSerialCfg *pSC=&pPort->Cfg.Cfg.SerialCfg;

	pDI->byMedium	= pSC->byMedium;
	//注册驱动程序
	pPort->fRead	= SerialRead;
	pPort->fWrite	= SerialWrite;
	pPort->fReset	= Reset;
	pPort->pDrvInfo = pDI;
	pPort->byShareID	= pDI->bySharedNum;
	pPort->fModifyBaud	= ModifyBaud;
	switch(pSC->dwFlags & 0x03)
	{
	case 0: //RTS常高
		pSC->wRTSOnDelay=pSC->wRTSOffDelay=0;
		pPort->RTSON = pPort->RTSOFF = ON;  
		break;
	case 1: //RTS常低
		pSC->wRTSOnDelay=pSC->wRTSOffDelay=0;
		pPort->RTSON = pPort->RTSOFF = OFF;  
		break;
	case 2: //RTS高有效
		pPort->RTSON	= ON;
		pPort->RTSOFF	= OFF;  
		break;
	case 3: //RTS低有效
		pPort->RTSON	= OFF;
		pPort->RTSOFF	= ON;  
		break;
	}
	if(NULLP == pDC->ChipOpen)
		return FALSE;
	if(TRUE!=pDC->ChipOpen(pPort))
		return FALSE;
	pDI->bySharedNum ++;	
	if(pDI->bySharedNum>1)
		return TRUE;//不是第一次打开该物理端口
	pDI->DrvOK = TRUE;
	Reset(hPort);
	return TRUE;
}

DWORD SerialRead (HPARA hPort,HPARA hRx)
{//OK
TPort *pPort=(TPort *)hPort;
TRx *pRx=(TRx *)hRx;
TDrvInfo *pDI=pPort->pDrvInfo;
DWORD dwWptr = pRx->dwWptr;
TDrvBuf *pDIRx=&pDI->Rx; 
BYTE *sp,*dp;
#define BUFF_LEN	100	
char buff[BUFF_LEN];
int read_len,i=0,nRxNum;
WORD LedType[2]={LED_4851RX,LED_4852RX};
WORD LedTxType[2]={LED_4851TX,LED_4852TX};

	sp=pDIRx->pBuf;
	if(!pDI->bLock_Read)
	{
		pDI->bLock_Read		= TRUE;
		pDI->dwReadLockTime	= gdwRunCount;
		//从实际物理端口读取数据
		nRxNum	= 0;
		while((read_len=pPort->fChipRead(pPort,buff,BUFF_LEN)) > 0 )
		{
			if((pPort->byPhyNo == 1)||(pPort->byPhyNo == 2))
			{//485口
				LedOn(LedType[pPort->byPhyNo-1]);
			}
			for(i=0;i<read_len;i++)
			{
				sp[pDIRx->dwWptr%MAX_SERIAL_BUF] =  buff[i];
				pDIRx->dwWptr++;
			}
			nRxNum	+= read_len;			
			pDI->dwReadLockTime	= gdwRunCount;
			//防止超缓冲区
			if(nRxNum > (MAX_SERIAL_BUF/2))
				break;
		}
		if((pPort->byPhyNo == 1)||(pPort->byPhyNo == 2))
		{//485口
			if(nRxNum == 0)
				LedOff(LedType[pPort->byPhyNo-1]);
			if(dwTx485EndFlag & (1<<(pPort->byPhyNo-1)))
			{
				if((DWORD)(gdwRunCount-Old485TxTime[pPort->byPhyNo-1]) > 100)
				{
					LedOff(LedTxType[pPort->byPhyNo-1]);
					dwTx485EndFlag	&= ~(1<<(pPort->byPhyNo-1));
				}
			}
			else if((dwTx485EndFlag & (1<<(pPort->byPhyNo-1+8))) == 0)
				LedOff(LedTxType[pPort->byPhyNo-1]);
		}
		pDI->bLock_Read	= FALSE;
	}
	else if( (DWORD)(gdwRunCount-pDI->dwReadLockTime) > 50000 )
	{//长时读锁无操作(5秒)
		pDI->bLock_Read		= FALSE;
		pDI->dwReadLockTime	= gdwRunCount;
	}
	//检测端口
	if((DWORD)(gdwRunCount-pPort->pDrvInfo->dwFrameOkTime)>FIVEMINUTE)
	{
		pPort->pDrvInfo->dwFrameOkTime = gdwRunCount;
		Reset(hPort);
	}
	//规整SerialReadPtr;
	if( (DWORD)(pDIRx->dwWptr -  pRx->dwChipBufRptr) >= MAX_SERIAL_BUF )
	{
		pRx->dwChipBufRptr = pDIRx->dwWptr - MAX_SERIAL_BUF;
	}
	sp=pDIRx->pBuf;
	dp=pRx->pBuf; 
	while( pRx->dwChipBufRptr != pDIRx->dwWptr )
	{
		if(pRx->dwWptr >= pRx->dwSize )
			break;//缓冲区满
		dp[pRx->dwWptr] = sp[ pRx->dwChipBufRptr % MAX_SERIAL_BUF];
		pRx->dwWptr++;
		pRx->dwChipBufRptr++;
	}
	return (DWORD)(pRx->dwWptr - dwWptr);
}

DWORD SerialWrite(HPARA hPort,HPARA hTx)
{//OK
TPort *pPort=(TPort *)hPort;
TTx *pTx=(TTx *)hTx;
TDrvInfo *pDI=pPort->pDrvInfo;
DWORD dwRptr=pTx->dwRptr;
DWORD dwMaxTxNum=(pTx->dwWptr-pTx->dwRptr);
int i=0,nTmp;
WORD LedType[2]={LED_4851TX,LED_4852TX};

	if((pPort->byPhyNo == 1)||(pPort->byPhyNo == 2))
	{//485口
		if((pTx->dwRptr < pTx->dwWptr))
		{
			LedOn(LedType[pPort->byPhyNo-1]);
			dwTx485EndFlag	&= ~(1<<(pPort->byPhyNo-1));
			dwTx485EndFlag	|= (1<<(pPort->byPhyNo-1+8));
		}
		else 
		{
			Old485TxTime[pPort->byPhyNo-1]	= gdwRunCount;
			dwTx485EndFlag	|= 1<<(pPort->byPhyNo-1);
		}
	}
	while(pTx->dwRptr < pTx->dwWptr)
	{
		dwMaxTxNum	= (pTx->dwWptr-pTx->dwRptr);
		i++;
		if(i >= 2)
			break;
		nTmp	= pPort->fChipWrite(pPort,&pTx->pBuf[pTx->dwRptr],dwMaxTxNum);
		if(nTmp <= 0)
			break;
		pTx->dwRptr	+= nTmp;
	}
	return (DWORD)(pTx->dwRptr - dwRptr);
}

BOOL IsNeedResetSerial(HPARA hPort)
{//判断是否需要复位端口
TPort *pPort=(TPort *)hPort;
TSerialCfg *pSC=&pPort->Cfg.Cfg.SerialCfg;   
TDrvInfo *pDI=pPort->pDrvInfo;

	if((pDI->dwBaud	!= pSC->dwBaud)
		||(pDI->byCharSize != pSC->byCharSize)
		||((pDI->dwFlags&0xB0)	!= (pSC->dwFlags&0xB0))
		||pDI->byResetFlag)
		return TRUE;
	return FALSE;	
}

void  Reset(HPARA hPort)
{//调用下级端口复位函数
TPort *pPort=(TPort *)hPort;

	SC2DI(pPort);
	pPort->fChipReset(hPort);
	pPort->pDrvInfo->byResetFlag	= 0;
}

void ModifyBaud(HPARA hPort,DWORD dwBaudVal)
{
TPort *pPort=(TPort *)hPort;
TSerialCfg *pSC=&pPort->Cfg.Cfg.SerialCfg;   
	
	pSC->dwBaud = dwBaudVal;
	pPort->fReset(hPort);//复位端口
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RtsCtrl
//	函数功能 : RTS控制 
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年4月13日
//	返 回 值 : void
//	参数说明 : HPARA hPort,
//				DWORD dwStatus
///////////////////////////////////////////////////////////////
void RtsCtrl(HPARA hPort,DWORD dwStatus)
{
TPort *pPort=(TPort *)hPort;

	if(dwStatus)
		pPort->fRtsCtrl(pPort,pPort->RTSON);
	else
		pPort->fRtsCtrl(pPort,pPort->RTSOFF);
}	

///////////////////////////////////////////////////////////////
//	函 数 名 : SC2DI
//	函数功能 : 上层参数转到驱动层
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年8月1日
//	返 回 值 : void
//	参数说明 : TPort *p
///////////////////////////////////////////////////////////////
void SC2DI(TPort *p)
{
TSerialCfg *pSC=&p->Cfg.Cfg.SerialCfg;   
TDrvInfo *pDI=p->pDrvInfo;

	pDI->dwBaud		= pSC->dwBaud;
	pDI->dwFlags	= pSC->dwFlags;
	pDI->byCharSize = pSC->byCharSize;
	pDI->dwFrameOkTime= gdwRunCount;
}

/**************************************************************
 *	函 数 名 : Serial_Close
 *	函数功能 : 关闭一个端口
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月7日
 *	返 回 值 : BOOL
 *	参数说明 : HPARA hPort
**************************************************************/
BOOL Serial_Close(HPARA hPort)
{//OK
TPort *pPort=(TPort *)hPort;
WORD wNo=pPort->byPhyNo;
TDrvInfo *pDI=&SerDrvInfo[wNo];
TPort *p=gpPort;
DWORD dwPortID;
long i;

	if(pDI->bySharedNum > 1)
	{//该端口下有多个连接
		dwPortID	= pPort->Cfg.dwID;
		dwPortID	&= 0xFFFF0000;
		for(i=0;i<Var.wPortNum;i++,p++)
		{
			if(!p->bOpenFlag)
				continue;
			if((p->Cfg.dwID&0xFFFF0000) != dwPortID)
				continue;
			if(p->byShareID > pPort->byShareID)
				p->byShareID--;
		}
	}
	pDI->bySharedNum--;
	if(pDI->bySharedNum == 0)	
	{//禁止端口
		if(pDI->bLock_Read)
			pDI->bLock_Read	= FALSE;
		pPort->fChipClose(hPort);
	}
	else
		pDI->byResetFlag	= 1;
	return TRUE;
}
