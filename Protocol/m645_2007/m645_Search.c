///////////////////////////////////////////////////////////////
//	文 件 名 :m645_Search.c
//	文件功能 :DLT645规约(支持07、97)搜索表计
//	作    者 : WKC
//	创建时间 : 2014年10月14日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "user.h"
#include "Flats.h"
#if(MD_SK645==YES)    

static BOOL Init  (void);
static void  RxMonitor(void);
static void TxMonitor(void);
static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);
static void OnTimeOut(DWORD dwTimerID);
static void Tx_Fm64597(BYTE *pAddr,WORD wCode);
static void Tx_Fm64507(BYTE *pAddr,DWORD dwCode);
static BOOL FindMeter(TPort *pPort);
static void WaitPortIdle(TPort *pPort);
extern void InitNew485MetInfo(void);
extern BOOL WriteNew485Meter(DWORD dwAddr, WORD wAddrEx, BYTE byPortNo,BYTE byRule,DWORD dwBaud);
extern void Fresh485MP(TPort *pPort);
BOOL IsTimeToFreshMP(void);
#define REQ_DD97  0x9010
#define REQ_DD07  0x00010000
#define MAX_SUPPORT_NUM  (MAX_MULTIMETER_NUM+MP_STARTNO)

BYTE g_skFlag=0; 
BYTE g_stopCB=0; //禁止端口在搜表时执行其他规约的抄表
#if(MOS_MSVC)
#pragma pack(1)
#endif
typedef struct _T645FmTx07{
	DWORD	dwFE;				//唤醒字符			
	BYTE	byS68;				//起始68字符
	BYTE    Addr[6];
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
		DWORD	dwDI;				//数据类型
}PACK T645FmTx07;

typedef struct _T645FmTx97{
	DWORD	dwFE;				//唤醒字符			
	BYTE	byS68;				//起始68字符
	BYTE    Addr[6];
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	WORD	wDI;				//数据类型
}PACK T645FmTx97;

typedef struct _T645FmRxEx{
	BYTE	byS68;				//起始68字符
	DWORD	dwAddr;				//地址
	WORD    wAddrEx;			//扩展地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	DWORD	dwDI;				//数据类型
}PACK T645FmRxEx;

#if(MOS_MSVC)
#pragma pack()
#endif

typedef struct _TSKMeter{ 
	BYTE AA[6];
	BYTE byAutoCheck;
	BYTE byAutoLevel;
	BYTE byAutoAck;
	BYTE byAutoBaud;
	BYTE byAATry;				//全AA通配符识别
	BYTE byAATryNum;
	BYTE byFirst;				//开始或切换波特率或切换规约抄表的第一帧
	WORD wLastNo;				//上一个被验证的系统中存在的表序号
	BYTE byRxOK;				//收到报文
	BYTE byComplete;			//验证完成
}TSKMeter;

///////////////////////////////////////////////////////////////
//	函 数 名 : TK_SK645
//	函数功能 : 645规约搜表入口任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年4月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_SK645(void)
{
	StdTaskEntry(Init, sizeof(TSKMeter));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 645规约初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年4月8日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init  (void)
{
TGyCfg *pGyCfg=GetGyCfg();
TPort *pPort=(TPort *)GethPort();

	pGyCfg->wGyMode			= MGYM_SYS_MASTER;
	pGyCfg->wMinDevNum		= 0;
	pGyCfg->wRxdBufSize		= MAX_RX645FM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TX645FM_SIZE;
	pGyCfg->wTxdIdleTime	= 500;	//接收帧与发送帧间隔
	pGyCfg->wCommIdleTime	= 600;	//字符最大间隔 
	pGyCfg->wRxDelayMax		= 3500; //对方最长等待时间
	if(GY_Init() !=TRUE)
		return FALSE;
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
    OS_SetTimer(MTID_USER,5000);
	pPort->byskCause	= 0;
	pPort->byskStatus	= 0;
	pPort->byFreshMPFlag= 0;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SearchOneFrame
//	函数功能 : 标准645规约检索有效帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : DWORD
//	参数说明 : HPARA hBuf,  报文缓冲区指针
//			   DWORD dwLen  当前报文长度
///////////////////////////////////////////////////////////////
DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)hBuf;
BYTE *pBuf=(BYTE *)(pRxFm+1);
TSKMeter *p=(TSKMeter *)GethApp();
TRx *pRx=GetRx();	
DWORD dwFmLen,dwRc;
	
    if(p->byAutoCheck)
	{
		if(pRx->dwWptr >= 6)
			p->byAutoAck = 1;
	}
	if(dwLen<MIN_RX645FM_SIZE)
		return FM_LESS;
	dwRc = SearchHead2(hBuf,dwLen,0,0x68,7,0x68);
	if(dwRc)
		return FM_ERR | dwRc;
	//检验帧长度是否合格
	dwFmLen = pRxFm->byDataLen + LEN_645FM_HEAD + LEN_645FM_TAIL;
	if(dwFmLen>=MAX_RX645FM_SIZE)
		return FM_ERR | 1;
	if(dwFmLen>dwLen)
		return FM_LESS;
	//检验结束字符是否存在
	if(pBuf[pRxFm->byDataLen-4+1] != 0x16 )
		return FM_ERR | dwFmLen;
	//判断传送方向
	if((pRxFm->byCtrl&0x80)==0)
		return FM_ERR | dwFmLen;
	//检验校验是否合格
	if(pBuf[pRxFm->byDataLen-4] != CheckSum(hBuf,pRxFm->byDataLen + LEN_645FM_HEAD))
		return FM_ERR | dwFmLen;
	p->byAutoAck	= 0;
	p->byRxOK       = 1;
	return FM_OK | dwLen; 
}

void OnTimeOut(DWORD dwTimerID)
{//5秒定时，检查是否在搜表时段
TPort *pPort=(TPort *)GethPort();
	
    if((gSysTime.Hour==20) && (gSysTime.Min==0))
	{
		if(pPort->byskCause == 0)
		{//没有在搜表
			pPort->byskCause  = 2;
			pPort->byskStatus = 1;
			g_stopCB |= (1<<pPort->byPhyNo);
		}
	}
    else if(gSysTime.Hour >= 23)
	{
		if(pPort->byskCause == 2)
		{//停止时段搜表
			pPort->byskStatus = 4;
		}
	}
	if(pPort != NULLP)
	{
		if(pPort->byFreshMPFlag == 0xA5)
		{
			if(IsTimeToFreshMP())
			{
				pPort->byFreshMPFlag = 0;
				Fresh485MP(pPort);
			}
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 定时发送的召数命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年4月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TxMonitor(void)
{
TPort *pPort=(TPort *)GethPort();
TSKMeter *p=(TSKMeter *)GethApp();

    if(g_skFlag)
	{
		if(g_skFlag & (1<<pPort->byPhyNo))
		{
			if(pPort->byskCause)
			{//停止正在进行的搜表，重新开始
				p->byAutoCheck = 0;
			}
			pPort->byskCause  = 1;
			pPort->byskStatus = 1;
			pPort->byFreshMPFlag =0;
			g_skFlag &= ~(1<<pPort->byPhyNo);
			g_stopCB |= (1<<pPort->byPhyNo);
		}
	}
    if(pPort->byskStatus == 1)
	{//启动搜表
		DisableUnLock(TRUE);
		if(p->byAutoCheck)
		{//上次搜表未结束，不再重新启动搜表
			pPort->byskStatus = 3;
			return;
		}
		pPort->byskStatus = 2;
		InitNew485MetInfo();
		memset(p->AA,0,sizeof(p->AA));
		p->byAutoCheck = 3;//BIT0-07规约识别，BIT1--97规约识别
		p->byAATry     = 1;//先用全AA通配符识别
		p->byAATryNum  = 0;
		p->byFirst     = 1;
		p->wLastNo     = MAX_SUPPORT_NUM;
		p->byRxOK      = 0;
		p->byComplete  = 0;
		p->byAutoBaud  = 0x0F;//BIT0-1200 BIT1-2400 BIT2-4800 BIT3-9600
		p->byAutoAck   = 0;
		p->byAutoLevel = 0;//自动识别级别 0-最低字节地址，1-此低字节地址...
		return;
	}
	else if(pPort->byskStatus == 2)
	{//启动搜表前准备
		WaitPortIdle(pPort);
		pPort->byskStatus = 3;
        return;
	}
	else if(pPort->byskStatus == 3)
	{//搜表
		FindMeter(pPort);
	}
	else if(pPort->byskStatus) 		
	{//搜表完成、搜表时间出时段
		EnableUnLock();
		if(pPort->byskStatus == 4)
		{
			pPort->byFreshMPFlag = 0xA5;
			if(pPort->byskCause == 2)
			{
				p->byAutoCheck	= 0;
				WaitPortIdle(pPort);
			}
		}
		pPort->byskCause  = 0;
		pPort->byskStatus = 0;
		g_stopCB &= ~(1<<pPort->byPhyNo);
		//Trace("端口[%d],搜表完成,g_stopCB=%d",pPort->byPhyNo,g_stopCB);
	}
	else
	{
		g_stopCB &= ~(1<<pPort->byPhyNo);
	}
}

static BOOL IsAllBcd(BYTE *pdata, BYTE len )
{
	BYTE byI;
	
	for(byI=0; byI<len; byI++)
	{
		if(((*pdata & 0x0F) > 0x09)||((*pdata & 0xF0) > 0x90)) 
			return FALSE;
		pdata++;
	}
	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 接收处理
//	处理过程 : 
//	备    注 : 宋健修改
//	作    者 : 蒋剑跃
//	时    间 : 2009年1月14日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void  RxMonitor(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
TPort *pPort=(TPort *)GethPort();
BYTE byRule;
DWORD dwBaud;
    
    if(pPort->byskCause == 0)
		return;
	if(pPort->byskStatus <= 2)
		return;
	if(FALSE == IsAllBcd((BYTE *)&pRxFm->wAddrEx, 2))
		return;
	if(FALSE == IsAllBcd((BYTE *)&pRxFm->dwAddr, 4))
		return;
	if(pRxFm->byCtrl & NODATA)
		return;
    if(pRxFm->byCtrl == 0x91)
		byRule = 28;
	else
		byRule = 10;
	dwBaud = pPort->Cfg.Cfg.SerialCfg.dwBaud;
    WriteNew485Meter(pRxFm->dwAddr,pRxFm->wAddrEx,pPort->byPhyNo,byRule,dwBaud);
}

void WaitPortIdle(TPort *pPort)
{
TRx *pRx=GetRx();
TDrvInfo *pDI;
BYTE szBuf[20];
DWORD dwTmp,dwTmp2;	

    if(NULLP == pPort)
		return;
    dwTmp   = 0;
    dwTmp2  = 0;
    pDI		= &SerDrvInfo[pPort->byPhyNo];	
	while(dwTmp2++ < 100)
	{
		MySleep(50);
		if(read(pDI->nfd,szBuf,20) > 0)
			dwTmp	= 0;
		else
			dwTmp	+= 50;
		if(dwTmp >= 3800)
			break;
	} 
	if(dwTmp2 >= 100)
		pPort->fChipReset(pPort);
	pRx->dwWptr = pRx->dwRptr = 0;
	MySleep(1000);
}

static BOOL CheckMeter(TPort *pPort)
{
TSKMeter *p=(TSKMeter *)GethApp();
WORD wI;
BYTE Addr[6];
DWORD dwBaud;
TMP *pMP;
	
	if(p->byComplete)
		return FALSE;
	
	if(p->wLastNo < MAX_SUPPORT_NUM)
	{
		if(!p->byRxOK)
		{
			sys_DelMP(p->wLastNo);
			//Trace("搜表中,删除测量点:%d",p->wLastNo);
		}
	}
	for(wI=MP_STARTNO; wI<MAX_SUPPORT_NUM; wI++)
	{
		pMP = pGetMP(wI);
		if(!pMP->byValid)
			continue;
		if(pMP->Cfg.Met.byPortNo != pPort->byPhyNo)
			continue;
		if(pMP->byType == MP_SAMPLE)
			continue;
		if(p->wLastNo != MAX_SUPPORT_NUM)
		{
			if(wI > p->wLastNo)
				break;
		}
		else break;
	}
	if(wI >= MAX_SUPPORT_NUM)
	{
        p->byComplete = 1;
		p->wLastNo    = MAX_SUPPORT_NUM;
		return FALSE;
	}
	p->wLastNo = wI;
    p->byRxOK  = 0;
	
	Addr[0] = LLBYTE(pMP->Cfg.Met.dwAddr);
	Addr[1] = LHBYTE(pMP->Cfg.Met.dwAddr);
	Addr[2] = HLBYTE(pMP->Cfg.Met.dwAddr);
	Addr[3] = HHBYTE(pMP->Cfg.Met.dwAddr);
	Addr[4] = LOBYTE(pMP->Cfg.Met.wAddrEx);
	Addr[5] = HIBYTE(pMP->Cfg.Met.wAddrEx);
	if(IsDlt645_07(pMP->Cfg.Met.wDrvID))
	{
		dwBaud = pMP->Cfg.Met.dwBaud;
		ModifyBaudRate(dwBaud);
		Tx_Fm64507(Addr,REQ_DD07);
	}
	else if(IsDlt645_97(pMP->Cfg.Met.wDrvID))
	{
		dwBaud = pMP->Cfg.Met.dwBaud;
		ModifyBaudRate(dwBaud);
		Tx_Fm64597(Addr,REQ_DD97);
	}
	return TRUE; 
}

BOOL FindMeter(TPort *pPort)
{
TSKMeter *p=(TSKMeter *)GethApp();
BYTE Addr[6]={0xAA,0xAA,0xAA,0xAA,0xAA,0xAA};
BYTE byI;
WORD wMetNum;
	
    if(p->byAutoCheck == 0)
	{
		pPort->byskStatus = 4;
		return FALSE;
	}
    //首先验证已存在的表地址 
 	if(CheckMeter(pPort))
 	{
 		return TRUE;
 	}
	wMetNum = GetMPNum(pPort->Cfg.dwID);
	if(wMetNum >= MAX_MULTIMETER_NUM)
	{
		p->byAutoCheck = 0;
		return FALSE;
	}
	//规约自动识别
	if(p->byAutoAck)
	{//上次发送有模糊应答(通过收到数据，但无法通过校验判断)
		if(p->byAATry)
		{
			p->byAATry = 0;
			p->byAutoAck = 0;
		}
		else
		{
			if(p->byAutoLevel < 5)
			{
				p->byAutoLevel++;
				p->AA[p->byAutoLevel] = 0x00;
			}
			else
			{
				p->AA[p->byAutoLevel]++;
			}
		}
	}
	while(1)
	{
		if(p->byAutoAck == 0)
		{
			if(p->byAATry)
			{
                if(++p->byAATryNum > 2)
				{	
					for(byI=0; byI<4; byI++)
					{
						if(p->byAutoBaud & (1<<byI))
						{
							p->byAutoBaud &= ~(1<<byI);
							break;
						}
					}
					if((p->byAutoBaud&0x0f) == 0)
					{
						for(byI=0; byI<2; byI++)
						{
							if(p->byAutoCheck & (1<<byI))
							{
								p->byAutoCheck &= ~(1<<byI);
								break;
							}
						}
						if(p->byAutoCheck&0x03)
						{
							p->byAutoBaud = 0x0F;
						}
					}
					p->byAATryNum = 0;
				}
			}
			else
			{
				if(!p->byFirst)
					p->AA[p->byAutoLevel]++;
				else
				{
					p->byFirst = 0;
				}
			}
		}
		else
			p->byAutoAck = 0;
		
		if(p->byAATry)
			break;
		if(p->AA[p->byAutoLevel] > 99)
		{
			p->AA[p->byAutoLevel] = 0;
			if(p->byAutoLevel)
			{
				p->byAutoLevel--;
				continue;
			}
			else
			{	
				if(p->byAutoCheck & BIT0)
				{//07规约检测结束	
					for(byI=0; byI<4; byI++)
					{
						if(p->byAutoBaud & (1<<byI))
						{
							p->byAutoBaud &= ~(1<<byI);
							break;
						}
					}
					if((p->byAutoBaud&0x0f) == 0)
					{
						p->byAutoCheck &= ~BIT0;
						p->byAutoBaud = 0x0F;
						memset(p->AA,0,6);
					}
					p->byAATry    = 1;
					p->byAATryNum = 0;
					p->byFirst    = 1;
				}
				else 
				{
					for(byI=0; byI<4; byI++)
					{
						if(p->byAutoBaud & (1<<byI))
						{
							p->byAutoBaud &= ~(1<<byI);
							break;
						}
					}
					if((p->byAutoBaud&0x0f) == 0)
						p->byAutoCheck = 0;
					p->byAATry    = 1;
					p->byAATryNum = 0;
					p->byFirst    = 1;
					return FALSE;
				}
				break;
			}
		}
		else break;
	}
	
	if(!p->byAATry)
	{
		for(byI=0;byI<=p->byAutoLevel;byI++)
		{
			Addr[byI] = Bin2Bcd(p->AA[byI]);
		}
	}
	
	if(p->byAutoCheck & BIT0)
	{
		if(p->byAutoBaud & BIT0)
			ModifyBaudRate(1200);
		else if(p->byAutoBaud & BIT1)
			ModifyBaudRate(2400);
		else if(p->byAutoBaud & BIT2)
			ModifyBaudRate(4800);
		else if(p->byAutoBaud & BIT3)
			ModifyBaudRate(9600);
		else
			ModifyBaudRate(2400);
		Tx_Fm64507(Addr,REQ_DD07);
	}
	else if(p->byAutoCheck & BIT1)
	{
		if(p->byAutoBaud & BIT0)
			ModifyBaudRate(1200);
		else if(p->byAutoBaud & BIT1)
			ModifyBaudRate(2400);
		else if(p->byAutoBaud & BIT2)
			ModifyBaudRate(4800);
		else if(p->byAutoBaud & BIT3)
			ModifyBaudRate(9600);
		else 
			ModifyBaudRate(1200);
		Tx_Fm64597(Addr,REQ_DD97);
	}
	else	
	{
		p->byAutoCheck=0;
	}
	return TRUE;
}

void Tx_Fm64597(BYTE *pAddr,WORD wCode)
{
TTx *pTx=GetTx();
T645FmTx97 *pTxFm=(T645FmTx97 *)pTx->pBuf;
BYTE *pBuf=(BYTE *)(pTxFm+1);
BYTE byHDI,byLDI;
	
	pTx->dwRptr		= pTx->dwWptr = 0;
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	memcpy(pTxFm->Addr,pAddr,6);
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x01;
	pTxFm->byDataLen= 0x02;
	byHDI           = HIBYTE(wCode) + 0x33;
	byLDI           = LOBYTE(wCode) + 0x33;
	pTxFm->wDI		= MW(byHDI,byLDI);
	pBuf[0]			= CheckSum(&pTxFm->byS68,12);	 
	pBuf[1]			= 0x16;
	pTx->dwWptr		= 0x12;
}

void Tx_Fm64507(BYTE *pAddr,DWORD dwCode)
{
TTx *pTx=GetTx();
T645FmTx07 *pTxFm=(T645FmTx07 *)pTx->pBuf;
BYTE *pBuf=(BYTE *)(pTxFm+1);
BYTE byHHDI,byHLDI,byLHDI,byLLDI;
	
	pTx->dwRptr		= pTx->dwWptr = 0;
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	memcpy(pTxFm->Addr,pAddr,6);
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x11;
	pTxFm->byDataLen= 0x04;
	byHHDI           = HHBYTE(dwCode) + 0x33;
	byHLDI           = HLBYTE(dwCode) + 0x33;
    byLHDI           = LHBYTE(dwCode) + 0x33;
	byLLDI           = LLBYTE(dwCode) + 0x33;
	pTxFm->dwDI		 = MDW(byHHDI,byHLDI,byLHDI,byLLDI);
	
	pBuf[0]			= CheckSum(&pTxFm->byS68,14);	 
	pBuf[1]			= 0x16;
	pTx->dwWptr		= 0x14;
}
#endif

