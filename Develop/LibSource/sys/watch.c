#include "Flats.h"
#if(MFUN_GYWATCH)
#include "cgy.h"
#define WATCH_BUFSIZE				4096
#define WATCH_ALL                   0xffffffff
#define WATCH_RX                    0x01
#define WATCH_TX                    0x02

typedef struct _TWatchCtrl{
	//BIT1,BIT0 = 01  监视接收,10 监视发送 ,11 监视收发 
	BYTE	byFlag;			
	WORD    wExAddr;
	DWORD   dwAddr;
	HPARA	hPort;
}TWatchCtrl;

static BYTE WatchBuf[WATCH_BUFSIZE];		//监视缓冲区
static DWORD dwWptr;
static DWORD dwRptr;

TWatchCtrl PortWatch;

HPARA GetPort(DWORD dwPortID);
void WriteString(char *string);
static void WriteData(BYTE *pBuf,DWORD dwLen);
static void WriteWatch(char *pStr1,BYTE *pBuf,DWORD dwLen,char *pStr2);

void InitWatch(void)
{
	dwWptr	= 0;
	dwRptr	= 0;
	//初始化监视结构
	memset(&PortWatch,0,sizeof(TWatchCtrl));
	//初始化监视缓冲区
	memset(WatchBuf,0,WATCH_BUFSIZE);	
}

//监视指定端口、指定的设备
void SetWatch(DWORD dwPortID,DWORD dwAddr,WORD wExAddr,BYTE byFlag)
{
	PortWatch.hPort		= GetPort(dwPortID);
	PortWatch.byFlag	= byFlag;
	PortWatch.dwAddr	= dwAddr;
	PortWatch.wExAddr	= wExAddr;
	//GPRS监视
	if(NULLP == PortWatch.hPort)
	{
		if(dwPortID == MDW(MPT_SERIAL,MRF_PORT,0xFF,0))
			PortWatch.dwAddr = dwPortID;	
		else
			PortWatch.dwAddr = 0;	
	}
	dwRptr	= 0;
	dwWptr	= 0;
}

//检查该端口是否处于监视之下
BOOL IsInWatching(HPARA hPort)
{
DWORD dwAddr;
static BYTE Min=123;
char Head[40];
TPort *pPort=(TPort *)hPort;
TPort *pPort2=(TPort *)PortWatch.hPort;

	if(!PortWatch.byFlag)
		return FALSE;
	if((PortWatch.hPort == NULLP)||(hPort == NULLP))
	{//GPRS口监视
		if((PortWatch.hPort == NULLP)&&(hPort == NULLP)
			&&(PortWatch.dwAddr == MDW(MPT_SERIAL,MRF_PORT,0xFF,0)))
			return TRUE;
		else return FALSE;
	}
	else if(pPort->Cfg.dwID != pPort2->Cfg.dwID)
		return FALSE;

	if(Min != gSysTime.Min )
	{
		Min		= gSysTime.Min;
		DF_sprintf(Head,"\r\n\t === %d-%d %d:%d:%d ===",gSysTime.Mon,gSysTime.Day, gSysTime.Hour,gSysTime.Min,gSysTime.Sec);
		WriteString(Head);
	}

	//监视该端口下的所有模块
	if(PortWatch.dwAddr == WATCH_ALL)
		return TRUE;

	dwAddr	= GetAddr();
	if(PortWatch.dwAddr == dwAddr)
		return TRUE;

	return FALSE;
}

//填充监视缓冲区
void WriteWatch(char *pStr1,BYTE *pBuf,DWORD dwLen,char *pStr2)
{
DWORD dwBufSize=(WATCH_BUFSIZE+dwRptr-dwWptr-1)%WATCH_BUFSIZE;
DWORD dwOldBufSize,dwDelay,dwOldDelay;

	if(dwLen == 0)
		return;
	dwOldBufSize= dwBufSize;
	dwDelay		= 0;
	dwOldDelay	= 0;
	while(dwBufSize < (dwLen+60))
	{
#if(!MOS_MSVC)
		//延时1秒
		MySleep(1000);
#endif
		dwDelay += 1000;
		dwBufSize=(dwRptr-1)%WATCH_BUFSIZE;
		if(dwOldBufSize == dwBufSize)
		{
			if((dwDelay-dwOldDelay)>2000)
			{
				CancelWatch();
				return;
			}	
			continue;
		}
		dwOldDelay = dwDelay;
		dwOldBufSize = dwBufSize;

		if(dwDelay>9000)
			break;
	}
	WriteString(pStr1);
	WriteData(pBuf,dwLen);
	WriteString(pStr2);
}

void WriteRxWatch(BYTE *pBuf,DWORD dwLen,char *pStr)
{
char Head[50];
	//判断是否监视接收
	if(!(PortWatch.byFlag&WATCH_RX))
		return;
	DF_sprintf(Head,"\r\n%04u-%02u-%02u %02u:%02u:%02u[%05u]Rx: ",
		gSysTime.wYear,gSysTime.Mon,gSysTime.Day,gSysTime.Hour,gSysTime.Min,gSysTime.Sec,gdwRunCount%100000);
	WriteWatch(Head,pBuf,dwLen,pStr);
}

//填充发送缓冲区
void WriteTxWatch(BYTE *pBuf,DWORD dwLen,char *pStr)
{
char Head[50];

	//判断是否监视发送
	if(!(PortWatch.byFlag&WATCH_TX))
		return;
	DF_sprintf(Head,"\r\n%04u-%02u-%02u %02u:%02u:%02u[%05u]Tx: ",
		gSysTime.wYear,gSysTime.Mon,gSysTime.Day,gSysTime.Hour,gSysTime.Min,gSysTime.Sec,gdwRunCount%100000);
	WriteWatch(Head,pBuf,dwLen,pStr);
}

DWORD ReadWatch(BYTE *pBuf,DWORD dwLen)
{
DWORD dwDataNum=(dwWptr-dwRptr)%WATCH_BUFSIZE;
BYTE *sp,*dp;
DWORD i;

	if(dwDataNum>dwLen)
		dwDataNum = dwLen;

	sp = WatchBuf;
	dp = pBuf;

	for(i=0;i<dwDataNum;i++)
	{
		dp[i] = sp[dwRptr++%WATCH_BUFSIZE];
	}
	
	return dwDataNum;
}

//解除监视
void CancelWatch(void)
{
	PortWatch.byFlag = 0;
	dwRptr = 0;
	dwWptr = 0;
}

HPARA GetPort(DWORD dwPortID)
{
BYTE byType=LHBYTE(dwPortID);
TPort *pPort;
WORD i;

	for(i=0;i<Var.wPortNum;i++)	
	{
		pPort=&gpPort[i];
		if((pPort->Cfg.dwID&0xffff0000) != (dwPortID&0xffff0000))	//找到对应的物理端口
			continue;
		switch(LHBYTE(pPort->Cfg.dwID))
		{
		case 0xFA:
		case 0xFE: //维护规约
			if((byType == 0xFE)||(byType == 0xFA))
				return pPort;
			break;
		case 0xFB:
		case 0xFF: //驱动规约
			if((byType == 0xFF)||(byType == 0xFB))
				return pPort;
			break;	
		default:
			if(byType == LHBYTE(pPort->Cfg.dwID))
				return pPort;
			break;
		}
	}
	return NULLP;
}

void WriteString(char *p)
{
	if(NULLP == p)
		return;

	WatchBuf[dwWptr++%WATCH_BUFSIZE] = '%';
	WatchBuf[dwWptr++%WATCH_BUFSIZE] = 's';
	while(*p)
	{
		if('%' == *p)
			WatchBuf[dwWptr++%WATCH_BUFSIZE] = '%';
		WatchBuf[dwWptr++%WATCH_BUFSIZE] = *p;
		p++;
	}
}

void WriteData(BYTE *pBuf,DWORD dwLen)
{
BYTE *p=pBuf;
DWORD i;	

	if(dwLen == 0)
		return;

	WatchBuf[dwWptr++%WATCH_BUFSIZE] = '%';
	WatchBuf[dwWptr++%WATCH_BUFSIZE] = 'd';
	
	for(i=0;i<dwLen;i++)
	{
		if('%' == *p)
			WatchBuf[dwWptr++%WATCH_BUFSIZE] = '%';

		WatchBuf[dwWptr++%WATCH_BUFSIZE] = *p;
		p++;
	}
}
#endif
