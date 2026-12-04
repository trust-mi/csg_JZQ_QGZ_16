#include "Flats.h"

void  Init_Ports(void);
extern BOOL Serial_Open(HPARA hPort);
extern BOOL Serial_Close(HPARA hPort);
extern BOOL NetOpen(HPARA hPort);

#if(MUSER == MAR_SHAN_DONG)
extern TTx *p232Tx;
#endif
static DWORD Read (HPARA hPort,HPARA hBuf);
static DWORD Write(HPARA hPort,HPARA hBuf);
static void  Reset(HPARA hPort);
static DWORD CDStatus(HPARA hPort);
static void ChipReset(HPARA hPort);
static void ChipClose(HPARA hPort);
static void TxStart(HPARA hPort);
static void RtsCtrl1(HPARA hPort,DWORD dwMode);
static void ModifyBaud(HPARA hPort,DWORD dwBaudVal);
static void ResetMDM(BOOL bON);

DWORD Read (HPARA hPort,HPARA hBuf){return 0;}
DWORD Write(HPARA hPort,HPARA hBuf){return 0;}

int	 ChipRead (HPARA hPort,char *pBuf ,int nLen){return 0;}
int  ChipWrite(HPARA hPort,char *pBuf ,int nLen){return nLen;}

void  Reset(HPARA hPort){}
DWORD CDStatus(HPARA hPort){return ON;} //CD载波状态
void ChipReset(HPARA hPort){}
void ChipClose(HPARA hPort){}

void TxStart(HPARA hPort){}
void RtsCtrl1(HPARA hPort,DWORD dwMode){}
void ModifyBaud(HPARA hPort,DWORD dwBaudVal){}
void ResetMDM(BOOL bON){}
BOOL GetRing(void){return ON;}
BOOL GetDsr(void){return ON;}
void DtrCtrl(HPARA hPara,BOOL bON){}

//向端口队列中增加一个端口
BOOL PT_AddPort(TPortCfg *pPC)
{
WORD i;
TPort *p;
TProCfg TC;
TTKI TKI;

	if(NULLP == gpPort)
		return FALSE;
	if(Var.wPortNum >= MAX_VPORT_NUM )
		return FALSE;
	if(pPC->wDriverID == MSYSGY_WEIHU)
	{
		pPC->dwCtrl |= MPC_SST; //允许对钟
		p= gpPort;
		for(i=0;i<Var.wPortNum;i++,p++)
		{
			if(!p->bOpenFlag)
				continue;
			if(p->Cfg.wDriverID != MSYSGY_WEIHU)
				continue;
			//也是该规约
			if((p->Cfg.dwID & 0xFFFF0000) == (pPC->dwID & 0xFFFF0000) )
			{//同一物理端口下.
				return FALSE;
			}
		}
	}
	SM_P(MPV_SYS);
	p= gpPort;
	for(i=0;i<Var.wPortNum;i++,p++)
	{
		if(!p->bOpenFlag)
			break;
	}
	p	= &gpPort[i];
	memcpy(&p->Cfg, pPC,sizeof(TPortCfg));
	if(pPC->wDriverID < MSYSGY )
	{
		if(GetGyInfo(pPC->wDriverID,&TC)!=TRUE)
		{
			SM_V(MPV_SYS);
			return FALSE; 
		}
	}
	else
	{
		SM_V(MPV_SYS);
		return FALSE;
	}
	if(i >= Var.wPortNum )
		Var.wPortNum++;
	p->bOpenFlag	= TRUE;
	SM_V(MPV_SYS);
	TKI.idwStackSize = TC.dwStackSize ;
	TKI.ifTaskEntry  = TC.fTask ;
	TKI.ihPort		 = p;
	TKI.iPri    = MTPRI_USER;
	TKI.iszName = TC.szName2;
	InstallTask(&TKI);
	return TRUE;
}

BOOL PT_DeletePort(DWORD dwPortID)
{
TPort *p=gpPort;
int i;
	
	SM_P(MPV_SYS);
	for(i=0;i<Var.wPortNum;i++,p++)
	{
		if(!p->bOpenFlag)
			continue;
		if(p->Cfg.dwID == dwPortID)
		{
			p->bOpenFlag	= FALSE;
			SM_V(MPV_SYS);
			return TRUE;
		}
	}
	SM_V(MPV_SYS);

	return FALSE;
}
#if(MUSER == MAR_SHAN_DONG)
TPort *pGet232Port(void)
{
	TPort *p;
	WORD i;	
	
	if(NULLP == gpPort)
		return FALSE;
	p	= gpPort;
	for(i=0;i<Var.wPortNum;i++,p++)
	{
		if(!p->bOpenFlag)
			continue;
		if((p->Cfg.dwID & 0xFFFF0000) == MDW(MPT_SERIAL,PORT_232WEIHU,0,0) )
			return p;
	}
	return NULLP;
}

void RS232WatchTx(BYTE *pBuf, WORD wLen)
{
	TPort *pPort=pGet232Port();
	
	if(NULLP == pPort)
		return;
	if(NULLP == p232Tx)
		return;
	p232Tx->dwWptr = wLen;
	p232Tx->dwRptr = 0;
	memcpy(p232Tx->pBuf,pBuf,wLen);
	p232Tx->wFrameLen = wLen;
	
	pPort->fWrite(pPort,p232Tx);
	pPort->fTxStart(pPort); 
	pPort->byStatus = MPS_TX; //开始发送
	pPort->dwCtrlTime = gdwRunCount;
	//Trace("232监视发送完毕");
}
#endif

BOOL PT_Open(HPARA hPort,HPARA hGy)
{
TPort *p=(TPort*)hPort;
TPortCfg *pCfg=&p->Cfg; 
DWORD dwPortID=	pCfg->dwID;

	p->byType	= HHBYTE(dwPortID);
	p->byPhyNo	= HLBYTE(dwPortID);
	p->byVirNo	= LHBYTE(dwPortID);
	p->hGy		= hGy;
	
	p->fRead	= Read;
	p->fWrite	= Write;
	p->fChipRead	= ChipRead;
	p->fChipWrite	= ChipWrite;
	p->fReset	= Reset;
	p->fCDStatus= CDStatus;
	p->fChipReset= ChipReset;
	p->fChipClose= ChipClose;	
	p->fRtsCtrl = RtsCtrl1;
	p->fTxStart = TxStart;
	p->fModifyBaud = ModifyBaud;
	p->fRstMDM	= ResetMDM;
	p->fRing	= GetRing;
	p->fDsrCtrl = GetDsr;
	p->fDtrCtrl = DtrCtrl;
	switch(p->byType)
	{
	default:
	case MPT_SERIAL		:
		if(p->byPhyNo >= MNUM_SERIAL)
		{
			p->bOpenFlag= FALSE;  
			return FALSE;
		}
		if(Serial_Open(p)!=TRUE)
		{
			p->bOpenFlag= FALSE;  
			return FALSE;
		}
		return TRUE;
	case MPT_ETHERNET	:
		if(NetOpen(p) != TRUE)
		{
			p->bOpenFlag= FALSE;  
			return FALSE;
		}
		return TRUE;
	}
}

BOOL PT_Close(HPARA hPort,HPARA hGy)
{
TPort *p=(TPort*)hPort;
TPortCfg *pCfg=&p->Cfg; 
DWORD dwPortID=	pCfg->dwID;
BYTE byType;

	byType	= HHBYTE(dwPortID);
	p->fChipClose(hPort);
	if(byType == MPT_SERIAL)
		Serial_Close(p);	
	PT_DeletePort(dwPortID);
	return TRUE;
}

void  Init_Ports(void)
{
DWORD i;
TDrvInfo *pDI=SerDrvInfo;
void *pTx;	

	for(i=0;i<MNUM_SERIAL;i++,pDI++)
	{
		if(!SerDrvCfg[i].ChipOpen)
			continue;
		pDI->nfd	= -1;
		SerDrvCfg[i].ChipOpen((HPARA)i); 

		pTx			= MemAlloc(MAX_SERIAL_BUF*2,MMID_SERTX + i);
		pDI->Tx.pBuf= pTx;
		pDI->Rx.pBuf= (void*)((DWORD)pTx + MAX_SERIAL_BUF);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetLinkState
//	函数功能 : 读取当前端口的连接状态
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2011年1月8日
//	返 回 值 : BYTE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BYTE GetLinkState(void)
{
TPort *p=(TPort*)GethPort();

	return p->byLinkState;
}

void SetLinkState2(HPARA hPort,BYTE byFlag)
{
TPort *p=(TPort*)hPort;

	p->byLinkState	|= byFlag;
	if(p->Cfg.wDriverID == 1)
	{//维护规约
		return;
	}
	if(p->byType == MPT_ETHERNET)
	{
		if(byFlag&S_LOG)
			Var.byLogStat	|= BIT1;
		if(byFlag & S_LINK)
			Var.byLinkStat	|= BIT1;
	}
	else if(p->byPhyNo == MRF_PORT)
	{
		if(byFlag&S_LOG)
			Var.byLogStat	|= BIT0;
		if(byFlag & S_LINK)
			Var.byLinkStat	|= BIT0;
	}
}

void ClrLinkState2(HPARA hPort,BYTE byFlag)
{
TPort *p=(TPort*)hPort;

	if(byFlag & S_LINK)	//连接失效，登陆自然失效
		byFlag	|= S_LOG;
	p->byLinkState	&= ~byFlag;	
	if((byFlag&S_LOG)&&(p->byType == MPT_ETHERNET))
	{
		p->byNetReConnect	= 1;		
	}
	p->dwLastLoginTime	= 0;
	if(p->Cfg.wDriverID == 1)
	{//维护规约
		return;
	}
//#if(FUNC_WIFI)
	if(IsWifiModule())
	{
		if((byFlag==S_LOG)&&(p->byPhyNo == MRF_PORT))
			p->byWifiReConnect = 1;
	}
//#endif
	if(p->byType == MPT_ETHERNET)
	{
		if(byFlag&S_LOG)
		{
			Var.byLogStat	&= ~BIT1;
		}
		if(byFlag & S_LINK)
			Var.byLinkStat	&= ~BIT1;
	}
	else if(p->byPhyNo == MRF_PORT)
	{
		if(byFlag & S_LOG)
			Var.byLogStat	&= ~BIT0;
		if(byFlag & S_LINK)
			Var.byLinkStat	&= ~BIT0;
	}
}

//#if(FUNC_WIFI)
BOOL IsWifiModule(void)
{
	if(HIBYTE(Var.wModuleType) == MT_WIFI)
		return TRUE;
	return FALSE;
}
//#endif
