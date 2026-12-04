#include "Flats.h"
#if(MOS_LINUX)
#include <net/if.h>
#include <netinet/in.h>
#endif
#ifndef INVALID_SOCKET
#define INVALID_SOCKET		(-1)
#endif
#ifndef SOCKET_ERROR
#define SOCKET_ERROR		(-1)
#endif
#define MAXBLOCKNUM			100
#define MAXERRORTIME		600		//200//20
#if(MOS_MSVC)
#define EWOULDBLOCK			11		/* Operation would block */
#define EISCONN				127
#endif
extern void reSetSIGPIPE(void);
extern HPARA GetPort(DWORD dwPortID);

#define ETHERNET_DEBUG		NO

static DWORD NetRead (HPARA hPort,HPARA hRx);
static DWORD NetWrite(HPARA hPort,HPARA hTx);
static void  NetReset(HPARA hPort);
static BOOL ClientDrv(HPARA hPort);
static BOOL ServerDrv(HPARA hPort);
static BOOL UDPMoreDrv(HPARA hPort);
static BOOL UDPOneDrv(HPARA hPort);
static int TcpRead(HPARA hPort,HPARA hRx,int para3);
static int TcpWrite(HPARA hPort,HPARA hTx,int para3);
static int UdpRead(HPARA hPort,HPARA hRx,int para3);
static int UdpWrite(HPARA hPort,HPARA hTx,int para3);
static int OpenTcpServerLink(HPARA hPort);
static int CreateSocket(int nSocketType);
static void NetCloseSocket(HPARA hPort);
static BYTE bChangeAddr = 0,byNetLink=0;
static DWORD dwLastCheck,dwLastGetIP;

int interface_status(const char* interface_name)
{
#if(MOS_LINUX)
int s;
struct ifreq ifr;
short flag;

	if((s = socket(PF_INET,SOCK_STREAM,0)) < 0)
	{
		return -1;
	}
	strcpy(ifr.ifr_name,interface_name);
	if(ioctl(s,SIOCGIFFLAGS,&ifr) < 0)
	{
		close(s);
		return -1;
	}
	close(s);
	if(ifr.ifr_ifru.ifru_flags&IFF_RUNNING)
		return 1;
#endif
	return 0;
}

int interface_up(const char * interface_name)
{
#if(MOS_LINUX)
int s;
struct ifreq ifr;
short flag;

	if((s = socket(PF_INET,SOCK_STREAM,0)) < 0)
	{
		return -1;
	}
	strcpy(ifr.ifr_name,interface_name);
	flag = IFF_UP;
	if(ioctl(s,SIOCGIFFLAGS,&ifr) < 0)
	{
		close(s);
		return -1;
	}
	ifr.ifr_ifru.ifru_flags |= flag;
	if(ioctl(s,SIOCSIFFLAGS,&ifr) < 0)
	{
		close(s);
		return -1;
	}
	close(s);
#endif
	return 0;
}

void FreshNetPort(void)
{
TPort *pPort;
TSysCfg *pCfg=&gSysCfg;
TEtherNetCfg *pENC; 
BOOL bChanged;
WORD i;
DWORD dwPortID=MDW(MPT_ETHERNET,1,0,0);
BYTE byChangeBit = 0;

	for(i=0;i<Var.wPortNum;i++)	
	{
		pPort=&gpPort[i];
		if((pPort->Cfg.dwID&0xffff0000) != (dwPortID&0xffff0000))	//找到对应的物理端口
			continue;
		bChanged = FALSE;
		pENC=&pPort->Cfg.Cfg.NetCfg; 
		if (byChangeBit==0)
		{//此标志只设一次
			byChangeBit = (pENC->dwSelfIP!=pCfg->dwNetLIP)?1:0;
			byChangeBit |= (pENC->dwMask!=pCfg->dwNetLMask)?2:0;
			byChangeBit |= (pENC->dwGate!=pCfg->dwIP_Gate)?4:0;
		}
		if(pPort->Cfg.dwID == dwPortID)
		{
			if ( pENC->dwMode != MDW(pCfg->byNetMode,pCfg->byTCPUDPMode,0,0) 
				|| pENC->dwSelfIP != pCfg->dwNetLIP 
				|| pENC->dwSideIP != pCfg->dwIP
				|| pENC->dwGate != pCfg->dwIP_Gate
				|| pENC->dwMask	!= pCfg->dwNetLMask
				|| pENC->dwPort	!= pCfg->wPortNo
				)
			{
				bChanged = TRUE;
				pENC->dwMode	= MDW(pCfg->byNetMode,pCfg->byTCPUDPMode,0,0);
				pENC->dwSelfIP	= pCfg->dwNetLIP;
				pENC->dwSideIP	= pCfg->dwIP;
				pENC->dwGate	= pCfg->dwIP_Gate;
				pENC->dwMask	= pCfg->dwNetLMask;
				pENC->dwPort	= pCfg->wPortNo;
			}
		}
		else if (pENC->dwSelfIP != pCfg->dwNetLIP )
		{
			bChanged = TRUE;
			pENC->dwSelfIP	= pCfg->dwNetLIP;
			pENC->dwSideIP	= pCfg->dwIP;
			pENC->dwGate	= pCfg->dwIP_Gate;
			pENC->dwMask	= pCfg->dwNetLMask;
			if(pCfg->wPortNo == 6200)
				pENC->dwPort = 6201;
		}
		if (bChanged)
		{
			if(pCfg->dwNetLIP && pCfg->dwNetLMask)
			{
				bChangeAddr = 1;
				NetCloseSocket(pPort);
				if (!(byChangeBit&BIT7))
				{
					SetIfAddr(pCfg->dwNetLIP, pCfg->dwNetLMask, pCfg->dwIP_Gate, byChangeBit);
					byChangeBit = BIT7;
				}
				bChangeAddr = 0;
			}
			NetReset(pPort);
		}
	}
}

BOOL NetOpen(HPARA hPort)
{//OK
TPort *pPort=(TPort *)hPort;
TSysCfg *pSysCfg=&gSysCfg;
	
	reSetSIGPIPE();
	ClrLinkState2(hPort,S_LINK);
	pPort->iSocket = INVALID_SOCKET;
	pPort->iASocket = INVALID_SOCKET;
	//注册驱动程序
	pPort->fRead	= NetRead;
	pPort->fWrite	= NetWrite;
	pPort->fReset	= NetReset;
	pPort->pDrvInfo = (TDrvInfo*)MemAlloc(sizeof(TDrvInfo),MMID_DRVINFO);
	NetReset(hPort);
	if(pSysCfg->byIPMode)
	{
		if(interface_status("eth0")>0)
			byNetLink	= 1;
		else
			byNetLink	= 0;
		dwLastCheck		= gdwRunCount;
		dwLastGetIP		= gdwRunCount;
	}
	return TRUE;
}
void NetCloseSocket(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;

	if (pPort==NULL)
	{
		return;
	}
	if ( pPort->iSocket != INVALID_SOCKET )
	{
		close(pPort->iSocket);
	}
	if ( pPort->iASocket != INVALID_SOCKET )
	{
		close(pPort->iASocket);
	}
	pPort->iASocket = INVALID_SOCKET;
	pPort->iSocket = INVALID_SOCKET;
	ClrLinkState2(hPort,S_LINK);
#if ETHERNET_DEBUG
	Trace("NetCloseSocket");
#endif
}

DWORD NetRead (HPARA hPort,HPARA hRx)
{//OK
TPort *pPort=(TPort *)hPort;
TSysCfg *pSysCfg=&gSysCfg;

	if(pSysCfg->byIPMode)
	{
		if((Var.byLinkStat & BIT1) == 0)
		{
			if((DWORD)(gdwRunCount-dwLastCheck)>60000)//180000
			{//3分钟检查一次
				if(interface_status("eth0") <= 0)
				{
					byNetLink	= 0;
					interface_up("eth0");
				}
				if(interface_status("eth0") > 0)
				{					
					if((byNetLink == 0)||((DWORD)(gdwRunCount-dwLastGetIP) > 180000 ))//1800000
					{//30分钟
						DWORD dwIP=0,dwMask=0;						
						reSetSIGPIPE();
						SetIfAddr(dwIP,dwMask,0,0x01);
						MySleep(1000);
#if(MOS_LINUX)
						system("udhcpc  -n -i eth0 -p /var/run/udhcpc.pid");
#endif
						MySleep(3000);						
						dwLastGetIP	= gdwRunCount;
					}					
					byNetLink	= 1;
				}
				else
					byNetLink = 0;
				dwLastCheck	= gdwRunCount;
			}
		}		
	}
	if(pPort->byNetReConnect)
	{//应用要求重新建立连接		
		NetCloseSocket(hPort);
		pPort->byNetReConnect	= 0;
	}
	if (bChangeAddr==1)
	{
		return 0;
	}
	if(!pPort->fEtherNetDrv(pPort))
		return 0;
	return (DWORD)pPort->fChipRead(hPort,hRx,0);
}

DWORD NetWrite(HPARA hPort,HPARA hTx)
{//OK
TPort *pPort=(TPort *)hPort;

	if (bChangeAddr==1)
	{
		return 0;
	}
	if(!pPort->fEtherNetDrv(pPort))
		return 0;
	return (DWORD)pPort->fChipWrite(hPort,hTx,0);
}

void  NetReset(HPARA hPort)
{//调用下级端口复位函数
TPort *pPort=(TPort *)hPort;
TEtherNetCfg *pENC=&pPort->Cfg.Cfg.NetCfg; 

	NetCloseSocket(pPort);
	if (HHBYTE(pENC->dwMode)==0)
	{//客户端
		if(HLBYTE(pENC->dwMode) != 0x55)
		{//TCP模式
			pPort->fEtherNetDrv		= ClientDrv;
		}
		else
			pPort->fEtherNetDrv = UDPOneDrv;
		pPort->byConMasterFlag	= (BYTE)(BIT2 | BIT0 | BIT1);
	}
	else
	{//服务器；混合模式暂时用服务器模式
		if(HLBYTE(pENC->dwMode) != 0x55)
		{//TCP模式
			pPort->fEtherNetDrv = ServerDrv;
		}
		else
		{//UDP模式
			pPort->fEtherNetDrv = UDPMoreDrv;
		}
	}
	if(HLBYTE(pENC->dwMode) != 0x55)
	{//TCP模式
		pPort->fChipRead	= TcpRead;
		pPort->fChipWrite	= TcpWrite;
	}
	else
	{//UDP模式
		pPort->fChipRead	= UdpRead;
		pPort->fChipWrite	= UdpWrite;
	}
}

DWORD GetLastError(void)
{
DWORD dwErr=0;
#if(!MOS_MSVC)
	dwErr = errno;
#endif
	return dwErr;
}

static void NetError(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;
TEtherNetCfg *pENC=&pPort->Cfg.Cfg.NetCfg; 
DWORD dwErr;

	if((HHBYTE(pENC->dwMode)!=0)&&(HLBYTE(pENC->dwMode) != 0x55))
    {//Tcp服务器端要判断，对客户端长时间没收到数据可认为连接断开，重新连接
		dwErr = GetLastError();
	    if(dwErr == EWOULDBLOCK)
			return;
    }
	pPort->dwNetError++;
	if(pPort->dwNetError > MAXERRORTIME)
	{
		pPort->dwNetError = 0;
		if(pPort->iASocket != INVALID_SOCKET)
			close(pPort->iASocket);
		if(pPort->iSocket  != INVALID_SOCKET)
			close(pPort->iSocket);
		pPort->iASocket	= INVALID_SOCKET;
		pPort->iSocket	= INVALID_SOCKET;
		ClrLinkState2(hPort,S_LINK);
	}
}

BOOL ServerDrv(HPARA hPort)
{//TCP服务器模式
TSysCfg *pSysCfg=&gSysCfg;
TPort *pPort=(TPort *)hPort;
TEtherNetCfg *pENC=&pPort->Cfg.Cfg.NetCfg;   
int hSocket;
struct timeval tVal;
fd_set rd;
long lgRtn;
struct sockaddr_in acceptAddr;
int bLen;	
int nBio;
	
	if((pSysCfg->dwNetLIP == 0) || (pSysCfg->dwNetLMask == 0)
		|| ((pSysCfg->wPortNo == 0)&&(pENC->dwPort != 6200)) )
	{
		MySleep(1000);
		return FALSE;
	}
	if (pPort->iSocket==INVALID_SOCKET)
	{
		pPort->iSocket = OpenTcpServerLink(pPort);
		if (pPort->iSocket == INVALID_SOCKET)
		{
			return FALSE;
		}
	}
	FD_ZERO(&rd);
	tVal.tv_sec		= 0;
	tVal.tv_usec	= 0;
	FD_SET(pPort->iSocket, &rd);
	lgRtn			= 0;
	lgRtn			= select(FD_SETSIZE, &rd, NULLP, NULLP, &tVal);
	if(lgRtn <= 0)
	{
		return TRUE;
	}

#if ETHERNET_DEBUG
	Trace("ServerDrv pPort->iASocket=%d reaccept", pPort->iASocket);
#endif
	//断掉以前的链接
	if(pPort->iASocket != INVALID_SOCKET)
	{
		close(pPort->iASocket);
		pPort->iASocket=INVALID_SOCKET;
		ClrLinkState2(hPort,S_LINK);
	}
	acceptAddr.sin_family	= AF_INET;
	acceptAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	if(pENC->dwPort == 6200)
		acceptAddr.sin_port		= htons((WORD)pENC->dwPort);
	else
		acceptAddr.sin_port		= htons((WORD)pSysCfg->wLocalPort);
	bLen					= sizeof(acceptAddr);
	hSocket					= accept(pPort->iSocket, (struct sockaddr*)&acceptAddr, &bLen);
	if(hSocket == INVALID_SOCKET)
		return FALSE;

	nBio = 1; //非阻塞模式
	lgRtn = ioctl(hSocket,FIONBIO ,(char*)&nBio);
	if( SOCKET_ERROR == lgRtn )
	{
		close(hSocket);
		return FALSE;
	}
	pPort->dwNetWriteBlockNum	= 0;
	pPort->dwNetError	= 0;
	pENC->dwSideIP	= ntohl(acceptAddr.sin_addr.s_addr);
	pPort->iASocket	= hSocket; 
	SetLinkState2(hPort,S_LINK);
	return TRUE;
}

static BOOL TcpClientConnect(HPARA hPort,DWORD dwSideIP,WORD wSidePortNo,int *pSocket)
{
TPort *pPort=(TPort*)hPort;
int m_hSocket;
struct sockaddr_in sideAddr;
long lgRtn=0;	
#if(!MOS_MSVC)
fd_set rd;
DWORD dwErr, dwInd;
struct timeval tVal;
#endif

	if((dwSideIP == 0)||(wSidePortNo == 0))
	{
		MySleep(1000);
		return FALSE;
	}
	m_hSocket	= CreateSocket(SOCK_STREAM);
	*pSocket	= m_hSocket;
	if(m_hSocket == INVALID_SOCKET)
		return FALSE;
	pPort->dwNetWriteBlockNum	= 0;
	pPort->dwNetError			= 0;
	memset( &sideAddr, 0, sizeof(struct sockaddr_in) );
	sideAddr.sin_family = AF_INET;
	sideAddr.sin_addr.s_addr = htonl(dwSideIP);
	sideAddr.sin_port	= htons(wSidePortNo);
	if(connect(m_hSocket, (struct sockaddr*)&sideAddr,sizeof(sideAddr)) < 0)
	{
#if(!MOS_MSVC)
		dwErr = GetLastError();
		if(dwErr == EISCONN)
		{
#if ETHERNET_DEBUG
			Trace("connect EISCONN");
#endif			
			return TRUE;		
		}
		else if(dwErr == EINPROGRESS)
		{
			for( dwInd=1; dwInd<5; ++dwInd)
			{//等待延时依次加长，最长4sec
				FD_ZERO(&rd);
				tVal.tv_sec		= dwInd;
				tVal.tv_usec	= 0;
				FD_SET(m_hSocket, &rd);
				lgRtn			= select(FD_SETSIZE, NULLP, &rd, NULLP, &tVal);
				if(lgRtn > 0)
				{//connect OK
					if(connect(m_hSocket, (struct sockaddr*)&sideAddr,sizeof(sideAddr)) < 0)
					{
				#if(!MOS_MSVC)
						dwErr = GetLastError();
						if(dwErr == EISCONN)
						{
					#if ETHERNET_DEBUG
							Trace("[%d]connect OK", dwInd);
					#endif
							return TRUE;
						}
				#endif
					}					
				}
				MySleep(1000);
			}
			close(m_hSocket);
			return FALSE;
		}
		close(m_hSocket);
		return FALSE;
#else
		return TRUE;	
#endif
	}
	else
	{
		return TRUE;
	}
}

BOOL ClientDrv(HPARA hPort)
{//TCP客户端模式
TSysCfg *pSysCfg=&gSysCfg;
TPort *pPort=(TPort *)hPort;
TEtherNetCfg *pENC=&pPort->Cfg.Cfg.NetCfg;  
int m_hSocket=pPort->iASocket;
long lgRtn=0;
#if(!MOS_MSVC)
fd_set rd;
DWORD dwErr, dwInd,dwTmp;
struct timeval tVal;
#endif

	if( m_hSocket!=INVALID_SOCKET )
	{//检查是否connect成功
#if(!MOS_MSVC)		
		FD_ZERO(&rd);
		tVal.tv_sec		= 0;
		tVal.tv_usec	= 0;
		FD_SET(m_hSocket, &rd);
		lgRtn			= select(FD_SETSIZE, NULLP, &rd, NULLP, &tVal);
		if(lgRtn > 0)
		{//connect OK
			if(pPort->byReConnectFlag)
			{//已连接上但一直未登陆到主站
				dwTmp	= (DWORD)(gdwRunCount-pPort->dwOnLineTime);
				if(dwTmp > 60000)
				{//1分钟内没有收到主站的任何数据,断开连接
					pPort->byReConnectFlag	= 0;
					if((DWORD)(gdwRunCount-pPort->pDrvInfo->dwFrameOkTime2) < dwTmp)
					{//已连接上,收到主站应答 
						pPort->byConMasterFlag	= (BYTE)(BIT2 | BIT0 | BIT1);
					}
					else
					{//关闭连接让他去连另外一个IP
						close(m_hSocket);
						pPort->iASocket	= INVALID_SOCKET;
						ClrLinkState2(hPort,S_LINK);							
						return FALSE;
					}
				}
			}
			return TRUE;
		}
		close(m_hSocket);
		pPort->iASocket	= INVALID_SOCKET;
		ClrLinkState2(hPort,S_LINK);
#endif
		return TRUE;
	}
	//先连到主IP,不成功则连到备份IP
	if(pPort->byConMasterFlag & BIT0)
	{
		pPort->byConMasterFlag &= ~BIT0;
		if(TcpClientConnect(hPort,pSysCfg->dwIP,pSysCfg->wPortNo,&m_hSocket))
		{//连接主IP
			Var.byNetStatus= AT_MT_STS_ToM;
			pPort->dwOnLineTime	= gdwRunCount;
			pPort->iASocket		= m_hSocket;
			pPort->byReConnectFlag	= 1;
			SetLinkState2(hPort,S_LINK);
			return TRUE;
		}
	}
	if(pPort->byConMasterFlag & BIT1)
	{
		pPort->byConMasterFlag &= ~BIT1;
		if(TcpClientConnect(hPort,pSysCfg->dwIP_Bak,pSysCfg->wPortNo_Bak,&m_hSocket))
		{//连接备用IP
			Var.byNetStatus= AT_MT_STS_ToB;
			pPort->byReConnectFlag	= 1;
			pPort->iASocket = m_hSocket;
			pPort->dwOnLineTime	= gdwRunCount;
			SetLinkState2(hPort,S_LINK);
			return TRUE;
		}
	}
	if(pPort->byConMasterFlag & BIT2)
	{
		pPort->byConMasterFlag &= ~BIT2;
		if(TcpClientConnect(hPort,pSysCfg->dwIP_Bak2,pSysCfg->wPortNo_Bak2,&m_hSocket))
		{//连接备用IP
			Var.byNetStatus= AT_MT_STS_ToB2;
			pPort->byReConnectFlag	= 1;
			pPort->iASocket = m_hSocket;
			pPort->dwOnLineTime	= gdwRunCount;
			SetLinkState2(hPort,S_LINK);
			return TRUE;
		}
	}
	pPort->byConMasterFlag = (BYTE)(BIT1 | BIT0 | BIT2);
	return FALSE;
}

static BOOL UdpClientConnect(HPARA hPort,DWORD dwSideIP,WORD wSidePortNo,int *pSocket)
{
TPort *pPort=(TPort *)hPort;
int m_hSocket;
struct sockaddr_in sideAddr;

	if((dwSideIP == 0)||(wSidePortNo == 0))
	{
		MySleep(1000);
		return FALSE;
	}
	m_hSocket = CreateSocket(SOCK_DGRAM);
	if(m_hSocket == INVALID_SOCKET)
		return FALSE;
	*pSocket	= m_hSocket;
	memset( &sideAddr, 0, sizeof(struct sockaddr_in) );
	sideAddr.sin_family = AF_INET;
	sideAddr.sin_addr.s_addr = htonl(dwSideIP);
	sideAddr.sin_port	= htons(wSidePortNo);
	connect(m_hSocket, (struct sockaddr*)&sideAddr,sizeof(sideAddr));
	return TRUE;
}

BOOL UDPOneDrv(HPARA hPort)
{//UDP一对一模式
TSysCfg *pSysCfg=&gSysCfg;
TPort *pPort=(TPort *)hPort;
TEtherNetCfg *pENC=&pPort->Cfg.Cfg.NetCfg; 
int m_hSocket=pPort->iASocket;
fd_set rd;
struct timeval tVal;
long lgRtn=0;
DWORD dwTmp;

	if(INVALID_SOCKET != m_hSocket)
	{//检查是否连接成功
		FD_ZERO(&rd);
		tVal.tv_sec		= 0;
		tVal.tv_usec	= 0;
		FD_SET(m_hSocket, &rd);
		lgRtn			= select(FD_SETSIZE, NULLP, &rd, NULLP, &tVal);
		if(lgRtn > 0)
		{//OK
			//.SetLinkState2(hPort,S_LINK);
			if(pPort->byReConnectFlag)
			{//已连接上但一直未登陆到主站
				dwTmp	= (DWORD)(gdwRunCount-pPort->dwOnLineTime);
				if(dwTmp > 60000)
				{//1分钟内没有收到主站的任何数据,断开连接
					if((DWORD)(gdwRunCount-pPort->pDrvInfo->dwFrameOkTime2) < dwTmp)
					{//已连接上,收到主站应答 
						pPort->byReConnectFlag	= 0;
						pPort->byConMasterFlag	= (BYTE)(BIT2 | BIT0 | BIT1);
					}
					else
					{//关闭连接让他去连另外一个IP
						close(m_hSocket);
						pPort->iASocket	= INVALID_SOCKET;
						ClrLinkState2(hPort,S_LINK);	
						return FALSE;
					}
				}
			}
			return TRUE;
		}
		close(m_hSocket);
		ClrLinkState2(hPort,S_LINK);
		pPort->iASocket	= INVALID_SOCKET;
	}
	//先连到主IP,不成功则连到备份IP
	if(pPort->byConMasterFlag & BIT0)
	{
		pPort->byConMasterFlag &= ~BIT0;
		if(UdpClientConnect(hPort,pSysCfg->dwIP,pSysCfg->wPortNo,&m_hSocket))
		{//连接主IP
			pPort->byReConnectFlag	= 1;
			pPort->dwOnLineTime	= gdwRunCount;
			pPort->dwNetWriteBlockNum	= 0;
			pPort->dwNetError	= 0;
			pPort->iASocket		= m_hSocket;
			SetLinkState2(hPort,S_LINK);
			return TRUE;
		}
	}
	if(pPort->byConMasterFlag & BIT1)
	{
		pPort->byConMasterFlag &= ~BIT1;
		if(UdpClientConnect(hPort,pSysCfg->dwIP_Bak,pSysCfg->wPortNo_Bak,&m_hSocket))
		{//连接备用IP
			pPort->byReConnectFlag	= 1;
			pPort->dwOnLineTime	= gdwRunCount;
			pPort->dwNetWriteBlockNum	= 0;
			pPort->dwNetError	= 0;
			pPort->iASocket		= m_hSocket;
			SetLinkState2(hPort,S_LINK);
			return TRUE;
		}
	}
	if(pPort->byConMasterFlag & BIT2)
	{
		pPort->byConMasterFlag &= ~BIT2;
		if(UdpClientConnect(hPort,pSysCfg->dwIP_Bak2,pSysCfg->wPortNo_Bak2,&m_hSocket))
		{//连接备用IP
			pPort->byReConnectFlag	= 1;
			pPort->dwOnLineTime	= gdwRunCount;
			pPort->dwNetWriteBlockNum	= 0;
			pPort->dwNetError	= 0;
			pPort->iASocket		= m_hSocket;
			SetLinkState2(hPort,S_LINK);
			return TRUE;
		}
	}
	pPort->byConMasterFlag = (BYTE)(BIT1 | BIT0 | BIT2);
	return FALSE;
}

BOOL UDPMoreDrv(HPARA hPort)
{//UDP一对多模式
TPort *pPort=(TPort *)hPort;
TEtherNetCfg *pENC=&pPort->Cfg.Cfg.NetCfg; 
int m_hSocket=pPort->iSocket;
int m_hASocket=pPort->iASocket;
struct sockaddr_in acceptAddr;
int dwReuseAddr = TRUE;

	if((pENC->dwPort == 0)||(pENC->dwSelfIP == 0)||(pENC->dwMask == 0))
	{
		MySleep(1000);
		return FALSE;
	}
	if(INVALID_SOCKET != m_hSocket)
		return TRUE;
	m_hSocket = CreateSocket(SOCK_DGRAM);
	if(m_hSocket == INVALID_SOCKET)
		return FALSE;
	m_hASocket = CreateSocket(SOCK_DGRAM);
	if(m_hASocket == INVALID_SOCKET)
	{
		ClrLinkState2(hPort,S_LINK);
		close(m_hSocket);
		return FALSE;
	}

	//bind address
	memset( &acceptAddr, 0, sizeof(struct sockaddr_in) );
	acceptAddr.sin_family = AF_INET;
	acceptAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    acceptAddr.sin_port = htons((WORD)pENC->dwPort);

	if(SOCKET_ERROR == bind(m_hSocket, (struct sockaddr*)&acceptAddr, sizeof(struct sockaddr_in)))
	{
		close(m_hSocket);
		return FALSE;
	}
	if(SOCKET_ERROR == setsockopt(m_hSocket, SOL_SOCKET, SO_BROADCAST, (char*)&dwReuseAddr,sizeof(int)))
	{
		close(m_hSocket);
		return FALSE;
	}
	pPort->iSocket = m_hSocket;
	pPort->iASocket = m_hASocket;
	pPort->dwNetWriteBlockNum	= 0;
	pPort->dwNetError	= 0;
	return FALSE;
}

int TcpRead(HPARA hPort,HPARA hRx,int para3)
{
TPort *pPort=(TPort *)hPort;
TRx *pRx=(TRx *)hRx;
int iASocket=pPort->iASocket;
int iRc,nMaxlen;

	if(iASocket == INVALID_SOCKET)
		return 0;
	nMaxlen	= pRx->dwSize-pRx->dwWptr;
	if(nMaxlen == 0)
		return 0;
	iRc		= recv(iASocket, (char*)&pRx->pBuf[pRx->dwWptr], nMaxlen, 0);
	if(iRc ==0)
	{//链接已断开
		NetError(hPort);
		return 0;
	}
	if(iRc > 0)
	{
		pPort->dwNetError	= 0;
		pRx->dwWptr	+= iRc;
		return iRc;
	}
	return 0;
}

static void netWriteError(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;
int iASocket=pPort->iASocket;
DWORD dwErr=0;

#if(!MOS_MSVC)
	dwErr = GetLastError();
#endif
	if(dwErr == EWOULDBLOCK)
	{
		pPort->dwNetWriteBlockNum ++;
		if(pPort->dwNetWriteBlockNum > MAXBLOCKNUM)
		{
			pPort->dwNetWriteBlockNum = 0;
			if(iASocket != INVALID_SOCKET)
				close(iASocket);
			if(pPort->iSocket  != INVALID_SOCKET)
				close(pPort->iSocket);
			pPort->iASocket	= INVALID_SOCKET;
			pPort->iSocket	= INVALID_SOCKET;
			ClrLinkState2(hPort,S_LINK);
		}
		return;
	}
	pPort->dwNetError++;
	if(pPort->dwNetError > MAXERRORTIME)
	{
		pPort->dwNetError = 0;
		if(iASocket != INVALID_SOCKET)
			close(iASocket);
		if(pPort->iSocket  != INVALID_SOCKET)
			close(pPort->iSocket);
		pPort->iASocket	= INVALID_SOCKET;
		pPort->iSocket	= INVALID_SOCKET;
		ClrLinkState2(hPort,S_LINK);
	}
}

int TcpWrite(HPARA hPort,HPARA hTx,int para3)
{
TPort *pPort=(TPort *)hPort;
TTx *pTx=(TTx *)hTx;
int iASocket=pPort->iASocket;
long iRc;
int nTxLen;
	
	if(iASocket == INVALID_SOCKET)
		return 0;
	if (pTx->dwWptr <= pTx->dwRptr)
		return 0;
	nTxLen	= (int)(pTx->dwWptr-pTx->dwRptr);
	if(nTxLen > 1024)
		nTxLen	= 1024;
	iRc = send(iASocket, (char*)&pTx->pBuf[pTx->dwRptr], nTxLen, 0);	
	if(iRc>0)
	{
		pTx->dwRptr	+=iRc;
		return iRc;
	}
	else
	{
		netWriteError(hPort);
	}
	return 0;
}

	
int UdpRead(HPARA hPort,HPARA hRx,int para3)
{
TPort *pPort=(TPort *)hPort;
TRx *pRx=(TRx *)hRx;
int iSocket=pPort->iSocket;
int iASocket=pPort->iASocket;
long iRc;
int nAddrLen = sizeof(struct sockaddr_in);
struct sockaddr_in acceptAddr;

	if( pPort->fEtherNetDrv != UDPMoreDrv )
	{//客户端模式
		iSocket=pPort->iASocket;
	}

	if(iSocket == INVALID_SOCKET)
		return 0;
	//Read 
	memset( &acceptAddr, 0, nAddrLen );
	iRc = recvfrom(iSocket, &pRx->pBuf[pRx->dwWptr], pRx->dwSize-pRx->dwWptr, 0 , (struct sockaddr*)&acceptAddr ,&nAddrLen);
	if(iRc ==0)
	{//链接已断开
		close(iSocket);
		pPort->iSocket = INVALID_SOCKET;
		ClrLinkState2(hPort,S_LINK);
		if( pPort->iASocket != INVALID_SOCKET )
		{
			close(pPort->iASocket);
			pPort->iASocket = INVALID_SOCKET;
		}
		return 0;
	}
	if(iRc > 0)
	{
		pPort->dwRxPortNo	= ntohs(acceptAddr.sin_port);
		pPort->dwRxIP		= ntohl(acceptAddr.sin_addr.s_addr);
		pPort->dwNetError= 0;
		pRx->dwWptr		+= iRc;
		//.Trace("UDP rev %x %d %d",pPort->dwRxIP,pPort->dwRxPortNo,iRc);
		return iRc;
	}
	
	return 0;
}

int UdpWrite(HPARA hPort,HPARA hTx,int para3)
{
TPort *pPort=(TPort *)hPort;
TTx *pTx=(TTx *)hTx;
int iASocket=pPort->iASocket;
long iRc;
int nAddrLen = sizeof(struct sockaddr_in);
struct sockaddr_in toAddr;

	if(iASocket == INVALID_SOCKET)
		return 0;
	if (pTx->dwWptr-pTx->dwRptr==0)
		return 0;
	memset( &toAddr, 0, nAddrLen );
	toAddr.sin_family	= AF_INET;
	if( pPort->fEtherNetDrv != UDPMoreDrv )
	{
		toAddr.sin_port	= htons((WORD)pPort->Cfg.Cfg.NetCfg.dwPort);
		toAddr.sin_addr.s_addr	= htonl(pPort->Cfg.Cfg.NetCfg.dwSideIP);
	}
	else
	{
		iASocket	= pPort->iSocket;
		toAddr.sin_port	= htons((WORD)pPort->dwRxPortNo);
		toAddr.sin_addr.s_addr	= htonl(pPort->dwRxIP);
	}
	iRc = sendto(iASocket, (char*)&pTx->pBuf[pTx->dwRptr], pTx->dwWptr-pTx->dwRptr, 0,(struct sockaddr *)&toAddr,nAddrLen);	
	if(iRc>0)
	{
		pTx->dwRptr+=iRc;
		return iRc;
	}
	else
		netWriteError(hPort);
	return 0;
}

int OpenTcpServerLink(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;
TEtherNetCfg *pENC=&pPort->Cfg.Cfg.NetCfg;   
long lgListen ;
int iSocket,flags;
struct sockaddr_in selfAddr;
TSysCfg *pSysCfg=&gSysCfg;
	
	if((pSysCfg->dwNetLIP == 0)||(pSysCfg->wLocalPort == 0))
		return INVALID_SOCKET;
	iSocket = CreateSocket(SOCK_STREAM);
	if(iSocket == INVALID_SOCKET)
	{
#if ETHERNET_DEBUG
		Trace("OpenTcpServerLink CreateSocket fail");
#endif
		return INVALID_SOCKET;
	}
	//need bind	//bind local address
	memset((char *)&selfAddr, 0, sizeof(struct sockaddr_in));
	selfAddr.sin_family = AF_INET;
#if(MOS_MSVC)
	selfAddr.sin_addr.s_addr = htonl(INADDR_ANY);
#else
	selfAddr.sin_addr.s_addr = htonl(pSysCfg->dwNetLIP);
#endif
	selfAddr.sin_port = htons((WORD)pSysCfg->wLocalPort);
	
	if(SOCKET_ERROR == bind(iSocket, (struct sockaddr*)&selfAddr,sizeof(selfAddr)))
	{
		close(iSocket);
		ClrLinkState2(hPort,S_LINK);
#if ETHERNET_DEBUG
		Trace("OpenTcpServerLink bind fail %X[%d]:%d", pENC->dwSelfIP,pENC->dwPort,GetLastError());
#endif
		return INVALID_SOCKET;
	}
	lgListen = listen(iSocket, 4);
	if(lgListen == SOCKET_ERROR)
	{
		close(iSocket);
		ClrLinkState2(hPort,S_LINK);
#if ETHERNET_DEBUG
		Trace("OpenTcpServerLink listen fail");
#endif
		return INVALID_SOCKET;
	}
	flags	= fcntl(iSocket,F_GETFL);
	if((flags < 0)||(fcntl(iSocket,F_SETFL,flags|O_NONBLOCK)))
	{
		close(iSocket);
		ClrLinkState2(hPort,S_LINK);
#if ETHERNET_DEBUG
		Trace("OpenTcpServerLink fcntl fail");
#endif
		return INVALID_SOCKET;
	}
	return iSocket;
}

int CreateSocket(int nSocketType)
{
int iLen;
BOOL bReuseAddr;
int iSocket;
int iRc;
int nBio;

	iSocket = socket(AF_INET, nSocketType, 0);
	if(iSocket == INVALID_SOCKET)
	{
#if ETHERNET_DEBUG
		Trace("CreateSocket socket fail");
#endif
		return INVALID_SOCKET;
	}
	//set buf size
	iLen = 10*1024;
	setsockopt(iSocket, SOL_SOCKET, SO_RCVBUF, (char*)&iLen, sizeof(int));
	setsockopt(iSocket, SOL_SOCKET, SO_SNDBUF, (char*)&iLen, sizeof(int));
	bReuseAddr = TRUE; 
	iRc = (int)setsockopt(iSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&bReuseAddr, sizeof(int));
	if(iRc == -1)
	{
		close(iSocket);
#if ETHERNET_DEBUG
		Trace("CreateSocket setsockopt fail");
#endif
		return INVALID_SOCKET;
	}
	nBio = 1; //nonblock 
	if(SOCKET_ERROR == ioctl(iSocket,FIONBIO ,(char*)&nBio) )
	{
		close(iSocket);
#if ETHERNET_DEBUG
		Trace("CreateSocket ioctl fail");
#endif
		return INVALID_SOCKET;
	}
	return iSocket;
}

