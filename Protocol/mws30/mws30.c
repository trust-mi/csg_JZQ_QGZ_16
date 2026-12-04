#include "user.h"
#if (MD_MWS30==YES)
#include "mws30Code.h"
#include "mws30.h"
static BOOL Init(void);
//.extern WORD GetDriveID(void);
static void Rx_Other(WORD wDataType,BYTE bLen,BYTE *pData);
static void Rx_DD4(WORD wDataType,BYTE bLen,BYTE *pData);
static void Rx_Mon_DD(WORD wDataType);
static void Rx_SS2_3(WORD wDataType,BYTE bLen,BYTE *pBuf);
static void Tx_SetAdd(BYTE byAddr);
DWORD g_dwMainSetTime; //主站对时
static void Tx_SYSTM(void);
static BOOL DD_Mon_Txd(void);
extern BOOL mpIsMFrzReqOver(WORD wMPNo);
	
///////////////////////////////////////////////////////////////
//	函 数 名 : TK_WS30
//	函数功能 : 威胜30规约入口
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_WS30(void) 
{
	StdTaskEntry(Init, sizeof(TMWs30));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 威胜规约初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init(void)
{
TGyCfg *pGyCfg=GetGyCfg();

	pGyCfg->wGyMode = MGYM_MASTER;
	pGyCfg->wMinDevNum = 1;
	
	pGyCfg->wRxdBufSize = MAX_RXDFM_SIZE;
	pGyCfg->wTxdBufSize = MAX_TXDFM_SIZE;
	pGyCfg->wTxdIdleTime  = 300; //接收帧与发送帧间隔
	pGyCfg->wCommIdleTime = 500; //字符最大间隔 
	pGyCfg->wRxDelayMax = 5000; //对方最长等待时间
	
	if(GY_Init() !=TRUE)
		return FALSE;
	
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
	MWS30_SetAllSFlag();
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 定时发送的召数命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TxMonitor(void)
{
DWORD dwAddr;
WORD wExAddr;

	//设置表地址
	if(GetAddrSetInfo(&dwAddr,&wExAddr))
	{
		Tx_SetAdd((BYTE)WBcd2Bin((WORD)dwAddr));
		return;
	}
	if(g_dwMainSetTime&BIT1)
	{
		Tx_SYSTM();
		return;
	}
	//检查电度是否结束
	if(DD_Txd())
		return ;
	//检查上月电度是否结束
	if(DD_Mon_Txd())
		return ;
	//检查瞬时量是否结束
	if(SS_Txd())
		return ;
	//检查需量是否结束
	if(XL_Txd())
		return ;
	//重新初始化标志位
	SetAllDDSFlag();
	SetAllSSSFlag();
	SetAllXLSFlag();//已默认为1小时
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_SYSTM
//	函数功能 : 系统对钟
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Tx_SYSTM(void)
{
TTx *pTx=GetTx();
TTime tTime;
BYTE byLen=0;
	
	if(!GetTime(&tTime))
		return;

	pTx->dwRptr = pTx->dwWptr = 0;
	pTx->pBuf[byLen++] = 0xbc;
	pTx->pBuf[byLen++] = 0xbc;
	pTx->pBuf[byLen++] = (BYTE)(tTime.wYear%100);
	pTx->pBuf[byLen++] = tTime.Mon;
	pTx->pBuf[byLen++] = tTime.Day;
	pTx->pBuf[byLen++] = tTime.Hour;
	pTx->pBuf[byLen++] = tTime.Min;
	pTx->pBuf[byLen] = CheckSum(pTx->pBuf,byLen);	
	byLen++;
	
	pTx->pBuf[byLen++] = 0x0D;
	pTx->dwWptr = byLen;
	g_dwMainSetTime &= ~BIT1;
}

BOOL DD_Mon_Txd(void)
{
	if(SwitchToSFlag(MSF_MON_AP,0))
	{
		Txd_HeadTail(REQ_MON_AP);
		return TRUE;
	}

	if(SwitchToSFlag(MSF_MON_AR,0))
	{
		Txd_HeadTail(REQ_MON_AR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_MON_RP,0))
	{
		Txd_HeadTail(REQ_MON_RP);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_MON_RR,0))
	{
		Txd_HeadTail(REQ_MON_RR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_MON_DATA,MTP_CI))
	{//月数据检查标识
		if(!mpIsMFrzReqOver(GetMP()))
		{
			SetSFlag(MSF_MON_AP,0);
			SetSFlag(MSF_MON_AR,0);
			if(IsMutiMeter(GetMP()))
			{
				SetSFlag(MSF_MON_RP,0);
				SetSFlag(MSF_MON_RR,0);
			}
		}
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DD_Txd
//	函数功能 : 召测电度数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL DD_Txd(void)
{
	if(SwitchToSFlag(MSF_AP,MTP_CI))
	{
		Txd_HeadTail(0x100150);
		if(IsMutiMeter(GetMP()))
		{			
			SetSFlag(MSF_R1,0);
			SetSFlag(MSF_R2,0);
			SetSFlag(MSF_R3,0);
			SetSFlag(MSF_R4,0);
		}		
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R1,0))
	{
		Txd_HeadTail(REQ_R1);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R2,0))
	{
		Txd_HeadTail(REQ_R2);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R3,0))
	{
		Txd_HeadTail(REQ_R3);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R4,0))
	{
		Txd_HeadTail(REQ_R4);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_LEFTDD,MTP_CI))
	{
		Txd_HeadTail(0x10D104);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SS_Txd
//	函数功能 : 召测遥测数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SS_Txd(void)
{
	if(SwitchToSFlag(MSF_PA,MTP_AI))
	{
		Txd_HeadTail(0x10b112);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : XL_Txd
//	函数功能 : 召测需量数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL XL_Txd(void)
{
	if(CheckClearSFlag(MSF_APXLTM,0))
	{//正向有功时间
		Txd_HeadTail(0x106614);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_APXL,MTP_XL))
	{//正向有功
		SetSFlag(MSF_APXLTM,0);
		Txd_HeadTail(0x10610a);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_ARXLTM,0))
	{//反向有功时间
		Txd_HeadTail(0x107014);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_ARXL,MTP_XL))
	{//反向有功
		Txd_HeadTail(0x106b0a);
		SetSFlag(MSF_ARXLTM,0);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Txd_HeadTail
//	函数功能 : 组织帧头帧尾
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : void
//	参数说明 : DWORD dwCode
///////////////////////////////////////////////////////////////
void Txd_HeadTail(DWORD dwCode)
{
TTx *pTx=GetTx();
BYTE byAddr=(BYTE)DWBcd2Bin(GetAddr());
TWSTxFm *pTxFm=(TWSTxFm *)pTx->pBuf;

	pTx->dwRptr = pTx->dwWptr = 0;

	pTxFm->byAddr = byAddr;
	pTxFm->byCmd = 0x55;
	pTxFm->byDILo = LHBYTE(dwCode);
	pTxFm->byDIHi = HLBYTE(dwCode);
	pTxFm->byDataLen = LLBYTE(dwCode);
	pTxFm->byChkSum = CheckSum(pTx->pBuf,5);
	pTxFm->byEndCode = 0x0D;
	pTx->dwWptr = 0x07;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MWS30_SetAllSFlag
//	函数功能 : 设置所有标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void MWS30_SetAllSFlag(void)
{
	SetAllDDSFlag();
	SetAllSSSFlag();
	SetAllXLSFlag();
}

//电度
void SetAllDDSFlag(void)
{
	SetAllSFlag(MSF_AP,MTP_CI);
	SetAllSFlag(MSF_LEFTDD,MTP_CI);
	SetAllSFlag(MSF_MON_DATA,MTP_CI);
}

//瞬时量
void SetAllSSSFlag(void)
{
	SetAllSFlag(MSF_VT,MTP_AI);
	SetAllSFlag(MSF_CT,MTP_AI);
	SetAllSFlag(MSF_PA,MTP_AI);
	SetAllSFlag(MSF_PR,MTP_AI);
}

//需量
void SetAllXLSFlag(void)
{
	SetAllSFlag(MSF_APXL,MTP_XL);
	SetAllSFlag(MSF_ARXL,MTP_XL);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SearchOneFrame
//	函数功能 : 检索帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : DWORD
//	参数说明 : HPARA hBuf,
//				DWORD dwLen
///////////////////////////////////////////////////////////////
DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
BYTE *pBuf=(BYTE *)hBuf;
DWORD dwMeterAddr;
BYTE byFmLen,byChkSum;
DWORD dwRc;

	if(dwLen<MIN_RXDFM_SIZE)
		return FM_LESS;

	dwRc = SearchHead2(hBuf,dwLen,0,0x4f,1,0x4b);
	if(dwRc)
		return FM_ERR | dwRc; 
	else if(tSetAdd.byCount)//应答表地址设置
	{
		if(pBuf[2] == 0x0D)
		{
			tSetAdd.byResult = 2;
			tSetAdd.byCount  = 0;
			return FM_OK | dwLen;
		}
	}
	
	pBuf += 2;
	if(pBuf[0] != 0x0D)
		return FM_ERR | 1;

	if(dwLen<10)
		return FM_LESS;
	
	pBuf++;
	if((pBuf[1]!=0xAA)&&(pBuf[1]!=0xA5))
		return FM_ERR | 1;

	//检验帧长度是否合格
	if(pBuf[4]>=0x80)
	{
		return FM_ERR|1;
	}
	if((DWORD)(pBuf[4]+10)>dwLen)
		return FM_LESS;
	
	byFmLen = pBuf[4]+5;
	//检验校验是否合格
	byChkSum = CheckSum(pBuf,byFmLen);
	if(byChkSum != pBuf[byFmLen])
		return FM_ERR | 1;

	//检查结束字符
	if(pBuf[byFmLen+1]!=0x0D)
		return FM_ERR | 1;

	//检查地址是否在合格
	dwMeterAddr = DWBin2Bcd((DWORD)pBuf[0]);	
	if(!SwitchToAddr(dwMeterAddr))
		return FM_ERR | dwLen;

	return FM_OK | dwLen;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void  RxMonitor(void)
{
TRx *pRx=GetRx();
BYTE *pRxFm=&pRx->pBuf[pRx->dwRptr+3];
DWORD dwDataType;

	//恢复数据类型
	dwDataType = MDW(0,pRxFm[3],pRxFm[2],pRxFm[4]);
	
	switch(dwDataType)
	{	
	case REQ_AP:		Rx_DD(0);  return;//正向有功
	case REQ_AR:		Rx_DD(5);  return;//反向有功
	case REQ_RP:		Rx_DD(10);  return;//正向无功
	case REQ_RR:		Rx_DD(15);  return;//反向无功
    
	case REQ_AP0:		Rx_DD(0);  return;		//正向有功总
    case REQ_AP1:		Rx_DD(1);  return;		//正向有功尖峰
    case REQ_AP2:		Rx_DD(2);  return;		//正向有功峰
    case REQ_AP3:		Rx_DD(3);  return;		//正向有功平
    case REQ_AP4:		Rx_DD(4);  return;		//正向有功谷

    case REQ_AR0:		Rx_DD(5);  return;		//反向有功总
    case REQ_AR1:		Rx_DD(6);  return;		//反向有功尖峰
    case REQ_AR2:		Rx_DD(7);  return;		//反向有功峰
    case REQ_AR3:		Rx_DD(8);  return;		//反向有功平
    case REQ_AR4:		Rx_DD(9);  return;		//反向有功谷


    case REQ_RP0:		Rx_DD(10);  return;	    //正向无功总
    case REQ_RP1:		Rx_DD(11);  return;		//正向无功尖峰
    case REQ_RP2:		Rx_DD(12);  return;		//正向无功峰
    case REQ_RP3:		Rx_DD(13);  return;		//正向无功平
    case REQ_RP4:		Rx_DD(14);  return;		//正向无功谷

    case REQ_RR0:		Rx_DD(15);  return;		//反向无功总
    case REQ_RR1:		Rx_DD(16);  return;		//反向无功尖峰
    case REQ_RR2:		Rx_DD(17);  return;		//反向无功峰
    case REQ_RR3:		Rx_DD(18);  return;     //反向无功平
    case REQ_RR4:	    Rx_DD(19);  return;     //反向无功谷

    case REQ_R1:		Rx_DD(20);  return;		//1无功总
    case REQ_R11:		Rx_DD(21);  return;		//1无功尖
    case REQ_R12:		Rx_DD(22);  return;		//1无功峰
    case REQ_R13:		Rx_DD(23);  return;     //1无功平
    case REQ_R14:	    Rx_DD(24);  return;     //1无功谷
    case REQ_R2:		Rx_DD(25);  return;		//2无功总
    case REQ_R21:		Rx_DD(26);  return;		//2无功尖
    case REQ_R22:		Rx_DD(27);  return;		//2无功峰
    case REQ_R23:		Rx_DD(28);  return;     //2无功平
    case REQ_R24:	    Rx_DD(29);  return;     //2无功谷
    case REQ_R3:		Rx_DD(30);  return;		//3无功总
    case REQ_R31:		Rx_DD(31);  return;		//3无功尖
    case REQ_R32:		Rx_DD(32);  return;		//3无功峰
    case REQ_R33:		Rx_DD(33);  return;     //3无功平
    case REQ_R34:	    Rx_DD(34);  return;     //3无功谷
    case REQ_R4:		Rx_DD(35);  return;		//4无功总
    case REQ_R41:		Rx_DD(36);  return;		//4无功尖
    case REQ_R42:		Rx_DD(37);  return;		//4无功峰
    case REQ_R43:		Rx_DD(38);  return;     //4无功平
    case REQ_R44:	    Rx_DD(39);  return;     //4无功谷

	case REQ_LEFTDD:	Rx_LeftDD();return;		//剩余电度	

	case REQ_VT:		Rx_SS(0);   return;//电压
	case REQ_CT:		Rx_SS(3);  return;//电流
	case REQ_PA:		Rx_PA(&pRxFm[5]);  return;//有功功率
	case REQ_PR:		Rx_PR(&pRxFm[5]);  return;//无功功率
	case REQ_XLAP   :	Rx_APXL(&pRxFm[4]);   return;//正向有功需量
	case REQ_XLAPTM :	Rx_APXLTM(&pRxFm[4]); return;//正向有功需量
	case REQ_XLAR   :	Rx_ARXL(&pRxFm[4]);   return;//反向有功需量  
	case REQ_XLARTM :	Rx_ARXLTM(&pRxFm[4]); return;//反向有功需量  
	case REQ_TIME	:   Rx_MetTime(&pRxFm[5]);	return;
//	case REQ_HG		:   Rx_VolHG();	return;//电压合格率
//	case REQ_SY		:   Rx_VolSY();	return;//失压
	case REQ_MON_AP:	Rx_Mon_DD(0);		return;
	case REQ_MON_AP1:	Rx_Mon_DD(1);		return;
	case REQ_MON_AP2:	Rx_Mon_DD(2);		return;
	case REQ_MON_AP3:	Rx_Mon_DD(3);		return;
	case REQ_MON_AP4:	Rx_Mon_DD(4);		return;

	case REQ_MON_AR	:	Rx_Mon_DD(5);		return;
	case REQ_MON_AR1:	Rx_Mon_DD(6);		return;
	case REQ_MON_AR2:	Rx_Mon_DD(7);		return;
	case REQ_MON_AR3:	Rx_Mon_DD(8);		return;
	case REQ_MON_AR4:	Rx_Mon_DD(9);		return;

	case REQ_MON_RP	:	Rx_Mon_DD(10);		return;
	case REQ_MON_RP1:	Rx_Mon_DD(11);		return;
	case REQ_MON_RP2:	Rx_Mon_DD(12);		return;
	case REQ_MON_RP3:	Rx_Mon_DD(13);		return;
	case REQ_MON_RP4:	Rx_Mon_DD(14);		return;

	case REQ_MON_RR	:	Rx_Mon_DD(15);		return;
	case REQ_MON_RR1:	Rx_Mon_DD(16);		return;
	case REQ_MON_RR2:	Rx_Mon_DD(17);		return;
	case REQ_MON_RR3:	Rx_Mon_DD(18);		return;
	case REQ_MON_RR4:	Rx_Mon_DD(19);		return;
	default:
		Rx_Other(MW(pRxFm[3],pRxFm[2]),pRxFm[4],&pRxFm[5]);
		return;
 	}
}


void Rx_PA(BYTE *pDataBuf)
{
//BYTE byDataNum;
BYTE *pBuf=pDataBuf;
DWORD dwData;
NAI nSSValue;

	//指向数据区
//	byDataNum = pBuf[0]/3;
//	pBuf++;

	if(pBuf[2]&0x80)
	{//负数
		dwData = MDW(0xff,pBuf[2],pBuf[1],pBuf[0]);
		dwData = ~dwData;
		dwData++;
		nSSValue = (NAI)dwData;
		nSSValue = ~nSSValue;
		nSSValue++;
	}
	else
	{
		dwData = MDW(0x00,pBuf[2],pBuf[1],pBuf[0]);
		nSSValue = (NAI)dwData;
	}
	WriteYC(6,nSSValue);
}

void Rx_PR(BYTE *pDataBuf)
{
//BYTE byDataNum;
BYTE *pBuf=pDataBuf;
DWORD dwData;
NAI nSSValue;

	//指向数据区
//	byDataNum = pBuf[0]/3;
//	pBuf++;

	if(pBuf[2]&0x80)
	{//负数
		dwData = MDW(0xff,pBuf[2],pBuf[1],pBuf[0]);
		dwData = ~dwData;
		dwData++;
		nSSValue = (NAI)dwData;
		nSSValue = ~nSSValue;
		nSSValue++;
	}
	else
	{
		dwData = MDW(0x00,pBuf[2],pBuf[1],pBuf[0]);
		nSSValue = (NAI)dwData;
	}

	WriteYC(10,nSSValue);
}

void Rx_APXL(BYTE *pDataBuf)
{
TMWs30 *p=(TMWs30 *)GethApp();
	p->m_byXLFlag = BIT0;
	TempSaveXL(pDataBuf);
}

void Rx_APXLTM(BYTE *pDataBuf)
{
TMWs30 *p=(TMWs30 *)GethApp();
	if(p->m_byXLFlag == BIT0)
		SaveXL(pDataBuf,0);	
	p->m_byXLFlag = 0;
}

void Rx_ARXL(BYTE *pDataBuf)
{
TMWs30 *p=(TMWs30 *)GethApp();
	p->m_byXLFlag = BIT1;
	TempSaveXL(pDataBuf);
}

void Rx_ARXLTM(BYTE *pDataBuf)
{
TMWs30 *p=(TMWs30 *)GethApp();

	if(p->m_byXLFlag == BIT1)
		SaveXL(pDataBuf,5);	
	p->m_byXLFlag = 0;
}

void TempSaveXL(BYTE *pDataBuf)
{
BYTE byDataNum;
BYTE *pBuf=pDataBuf;
DWORD dwXLValue;
WORD wNo;
TMWs30 *p=(TMWs30 *)GethApp();

	//指向数据区
	byDataNum = pBuf[0]/2;
	pBuf++;

	for(wNo=0;wNo<5;wNo++)
	{
		//还原原始表码
		dwXLValue = MDW(0,0,pBuf[1],pBuf[0]);
		
		//临时保存需量
		p->m_dwXLValue[wNo][0] = dwXLValue;
		
		//指向下一数据块
		pBuf += 2;
	}
}

void SaveXL(BYTE *pDataBuf,WORD wStartNo)
{
BYTE byDataNum;
BYTE *pBuf=pDataBuf;
WORD wNo;
TXL XL;
TMWs30 *p=(TMWs30 *)GethApp();
TTime Time;
DWORD dwTime1,dwTime2;

	GetTime(&Time);
	dwTime1	= MDW(Time.Mon,Time.Day,Time.Hour,Time.Min);
	//指向数据区
	byDataNum = pBuf[0]/4;
	pBuf++;

//..	GetTime(&XL.Time);
	for(wNo=0;wNo<5;wNo++)
	{
		//保存需量
		XL.dwValue = p->m_dwXLValue[wNo][0];
		XL.Time.Mon = pBuf[0];
		XL.Time.Day = pBuf[1];
		XL.Time.Hour = pBuf[2];
		XL.Time.Min = pBuf[3];
		XL.Time.Sec = 0;//CM 20060512
		XL.Time.wMSec = 0;
		
		dwTime2 = MDW(XL.Time.Mon,XL.Time.Day,XL.Time.Hour,XL.Time.Min);//..
		if(dwTime2>dwTime1)
			XL.Time.wYear	= Time.wYear-1;
		else 
		{
			if(dwTime2!=0)
				XL.Time.wYear	= Time.wYear;
			else
				XL.Time.wYear	= 0;
		}

		WriteXL((DWORD)(wStartNo+WsXL2DF(wNo)),&XL);
		
		//指向下一数据块
		pBuf += 4;
	}
}

//电量数据接收处理
void Rx_DD(WORD wStartNo)
{
BYTE byDataNum;
BYTE *pBuf;
DWORD dwDDValue;
WORD wNo;
TRx *pRx=GetRx();
BYTE *pRxFm=&pRx->pBuf[pRx->dwRptr+3];
BYTE *pDataBuf=&pRxFm[4];

	//指向数据区
	pBuf = pDataBuf;
	byDataNum = pBuf[0]/4;
	pBuf++;

	for(wNo=0;(wNo<byDataNum)&&(wNo<5);wNo++)
	{
		dwDDValue = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);

		//保存电度
		WriteDD(wStartNo+WsDD2DF(wNo),dwDDValue);
		
		//指向下一数据块
		pBuf += 4;
	}
}
//电量数据接收处理
void Rx_Mon_DD(WORD wStartNo)
{
BYTE byDataNum;
BYTE *pBuf;
DWORD dwDDValue;
WORD wNo;
TRx *pRx=GetRx();
BYTE *pRxFm=&pRx->pBuf[pRx->dwRptr+3];
BYTE *pDataBuf=&pRxFm[4];

	//指向数据区
	pBuf = pDataBuf;
	byDataNum = pBuf[0]/4;
	pBuf++;

	for(wNo=0;(wNo<byDataNum)&&(wNo<5);wNo++)
	{
		dwDDValue = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);

		//保存电度
		WriteMonDD(wStartNo+WsDD2DF(wNo),dwDDValue);
		
		//指向下一数据块
		pBuf += 4;
	}
}

//电量数据接收处理
void Rx_LeftDD(void)
{
TRx *pRx=GetRx();
BYTE *pRxFm=&pRx->pBuf[pRx->dwRptr+3];
BYTE *pBuf=&pRxFm[4];
DWORD dwDDValue;

	//指向数据区
	pBuf++;
	dwDDValue = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
	//保存剩余电度
	WriteOther(9,dwDDValue);
}

void Rx_SS(WORD wStartNo)
{
BYTE byDataNum;
WORD wSSValue;
WORD wNo;
TRx *pRx=GetRx();
BYTE *pRxFm=&pRx->pBuf[pRx->dwRptr+3];
BYTE *pBuf=&pRxFm[4];
WORD wCoft=1;

	if(wStartNo > 2)
		wCoft	= 10;

	//指向数据区
	byDataNum = pBuf[0]/2;
	pBuf++;

	for(wNo=0;(wNo<byDataNum)&&(wNo<3);wNo++)
	{
		//将BCD转化为二进制
		wSSValue = MW(pBuf[1],pBuf[0])*wCoft;

		//保存电度
		WriteYC(wStartNo+wNo,wSSValue);
		
		//指向下一数据块
		pBuf += 2;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_SetAdd
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年5月13日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Tx_SetAdd(BYTE byAddr)
{
TTx *pTx=GetTx();
//TM645Fm *pTxFm;

	pTx->dwRptr = pTx->dwWptr = 0;

 	pTx->pBuf[0] = 0xBB;
	pTx->pBuf[1] = 0xBB;
	pTx->pBuf[2] = byAddr;//LLBYTE(tSetAdd.dwAddr);
	pTx->pBuf[3] = byAddr;//LLBYTE(tSetAdd.dwAddr);

	pTx->dwWptr = 4;
}

void Rx_Other(WORD wDataType,BYTE bLen,BYTE *pData)
{
	if(wDataType>=0x1001&&wDataType<=0x1014)
	{//四字节电量
		Rx_DD4(wDataType,bLen,pData);
		return;
	}
	if(wDataType>=0x10B1 && wDataType<=0x10B8)
	{//瞬时量
		Rx_SS2_3(wDataType,bLen,pData);
		return;
	}
}

void Rx_MetTime(BYTE *pBuf)
{
/*TMWs30 *p=(TMWs30 *)GethApp();
TTime Time,Time2;
DWORD dwTmp,dwTmp2;
WORD SMin,EMin;
int nT;

	GetMetTimeSetScope(&SMin,&EMin);
	GetTime(&Time);
	dwTmp	= Time2Min(&Time);
	Time2.wYear	= pBuf[0]+(Time.wYear/100)*100;
	Time2.Mon	= pBuf[1];
	Time2.Day	= pBuf[2];
	Time2.Hour	= pBuf[3];
	Time2.Min	= pBuf[4];
	Time2.Sec	= 0;
	Time2.wMSec	= 0;
	dwTmp2	= Time2Min(&Time2);
	nT	= dwTmp2-dwTmp;
	if(nT < 0)
		nT	= 0-nT;
	if((WORD)nT < SMin)
		return;//小于误差范围以内
	if(EMin)
	{
		if(nT > EMin)
			return;//超过采集器最大时间范围，认为采集器
	}
	p->m_bySetFlag	|= 1;*/
}

void Rx_DD4(WORD wDataType,BYTE bLen,BYTE *pBuf)
{
BYTE DDNo;
int i;
DWORD dwValue;
	for(i=0;i<bLen/4;i++,wDataType++,pBuf+=4)
	{
		if(wDataType>=0x1001&&wDataType<=0x1005)
		{//正向有功
			DDNo=(BYTE)WsDD2DF((WORD)(wDataType-0x1001))+0;
		}
		else
		if(wDataType>=0x1010&&wDataType<=0x1014)
		{//反向有功
			DDNo=(BYTE)WsDD2DF((WORD)(wDataType-0x1010))+5;
		}
		else
		if(wDataType>=0x1006&&wDataType<=0x100A)
		{//正向无功
			DDNo=(BYTE)WsDD2DF((WORD)(wDataType-0x1006))+10;
		}
		else
		if(wDataType>=0x100B&&wDataType<=0x100F)
		{//反向无功
			DDNo=(BYTE)WsDD2DF((WORD)(wDataType-0x100B))+15;
		}
		else
			return;
		dwValue = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);

		//保存电度
		WriteDD(DDNo,dwValue);
	}


}
void Rx_SS2_3(WORD wDataType,BYTE bLen,BYTE *pBuf)
{//接收瞬时量2字节或3字节
BYTE AINo;
int i;
WORD wValue, wCoft=1;
	for(i=0;i<bLen;wDataType++)
	{
		if(wDataType==0x10B1)
		{//有功功率
			Rx_PA(pBuf);
			pBuf+=3; i+=3;
			continue;
		}
		else
		if(wDataType==0x10B2)
		{//无功功率
			Rx_PR(pBuf);
			pBuf+=3; i+=3;
			continue;
		}
		else
		if(wDataType>=0x10B3&&wDataType<=0x10B8)
		{
			AINo=wDataType-0x10B3+0;
		}
		else
			return;
		if (AINo>2)
		{
			wCoft = 10;
		}
		wValue = MW(pBuf[1],pBuf[0])*wCoft;
		
		pBuf+=2;
		i+=2;
		//保存电度
		WriteYC(AINo,wValue);
	}
}

WORD WsDD2DF(WORD wNo)
{
//.WORD wID = GetDriveID();
//.	if(wID == 8)
//.		return wNo;
	switch(wNo%5)
	{
	case 0:	return 0;
	case 4:	return 1;
    default:return (wNo+1);
   }
}

WORD WsXL2DF(WORD wNo)
{
//.WORD wID = GetDriveID();
//.	if(wID == 8)
//.		return wNo;
	switch(wNo%5)
	{
	case 4:	return 0;
    default:return (wNo+1);
	}
}
#endif

