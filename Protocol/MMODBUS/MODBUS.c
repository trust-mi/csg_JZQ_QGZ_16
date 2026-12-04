
#include "User.h"
//#include "Flats.h"

//#if (MD_MMODBUS==YES)
#include "MODBUS.h"

static BOOL Init(void);
static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);
static void  RxMonitor(void);
static void TxMonitor(void);
static void SetALLWATERFlag(void);
///////////////////////////////////////////////////////////////
//	函 数 名 : TK_MModBus
//	函数功能 : 主站MODBUS规约入口
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月26日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_MMODBUS(void) 
{
	StdTaskEntry(Init, sizeof(TMDWATER));
}
void SetALLWATERFlag(void)
{
    SetAllSFlag(MSF_AP,MTP_CI);
//	SetAllSFlag(MSF_SS,MTP_AI);
//	SetAllSFlag(MSF_V,MTP_AI);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 规约初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月26日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init(void)
{
TMDWATER *p=(TMDWATER *)GethApp();
TGyCfg *pGyCfg=GetGyCfg();

	pGyCfg->wGyMode				= MGYM_MASTER;
	pGyCfg->wMinDevNum			= 1;
	pGyCfg->wRxdBufSize			= MAX_RXDFM_SIZE;
	pGyCfg->wTxdBufSize			= MAX_TXDFM_SIZE;
	pGyCfg->wTxdIdleTime		= 500; //接收帧与发送帧间隔
	pGyCfg->wCommIdleTime		= 500; //字符最大间隔 //50
	pGyCfg->wRxDelayMax			= 500; //对方最长等待时间//300
	if(GY_Init() !=TRUE)
		return FALSE;
	
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
    SetALLWATERFlag();
	return TRUE;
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
BYTE byFmLen;
WORD wCrc;

	if(dwLen<MIN_RXDFM_SIZE)
		return FM_LESS;

	//检查长度码
	if((DWORD)(pBuf[2]+5)>MAX_RXDFM_SIZE)
		return FM_ERR | 1;
	//检查长度
	byFmLen = (BYTE)(pBuf[2]+5);
	if((DWORD)byFmLen>dwLen)
		return FM_LESS;
	if((DWORD)byFmLen<dwLen-4)
		return FM_ERR | 1;
	//检验校验是否合格
	wCrc = ModBusCRC16(pBuf,(BYTE)(byFmLen-2));
	if((pBuf[byFmLen-1]!=HIBYTE(wCrc))||(pBuf[byFmLen-2]!=LOBYTE(wCrc)))
		return FM_ERR | 1;
	//检查接收地址
	if(!SwitchToAddr((DWORD)Bin2Bcd(pBuf[0])))
		return FM_ERR | byFmLen;
	return FM_OK | dwLen;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_Regs
//	函数功能 : 按寄存器发送
//	处理过程 : 
//	备    注 : 
//	作    者 : 宋健
//	时    间 : 2011年12月1日
//	返 回 值 : void
//	参数说明 : WORD wRegNo,
//				BYTE byRegNum
///////////////////////////////////////////////////////////////
void Tx_Regs(BYTE byFunc,WORD wRegNo,BYTE byRegNum)
{
	TTx *pTx=GetTx();
	WORD wCrc;
	
	if(0xFFFF==wRegNo)
		return;

	pTx->dwRptr		= pTx->dwWptr = 0;
	pTx->pBuf[0]	= (BYTE)DWBcd2Bin(GetAddr());//转换为16进制发送
	pTx->pBuf[1]	= byFunc;			//功能码
	pTx->pBuf[2]	= HIBYTE(wRegNo);
	pTx->pBuf[3]	= LOBYTE(wRegNo);
	pTx->pBuf[4]	= 0;
	pTx->pBuf[5]	= byRegNum;
	wCrc			= ModBusCRC16(pTx->pBuf,6);
	pTx->pBuf[6]	= LOBYTE(wCrc);
	pTx->pBuf[7]	= HIBYTE(wCrc);
	pTx->dwWptr		= 8;
}

void TxMonitor(void)
{
TMDWATER *p=(TMDWATER *)GethApp();

	if(CheckClearSFlag(MSF_AP,MTP_CI))
	{
	    Tx_Regs(FUNC_03,0x0000,0x0E);//发送
	    p->m_byReqType=MSF_AP;
		return;
	}
/*	if(CheckClearSFlag(MSF_SS,MTP_AI))
	{
	    Tx_Regs(FUNC_03,0x0001,2);//发送
	    p->m_byReqType=MSF_SS;
		return;
	}
	if(CheckClearSFlag(MSF_V,MTP_AI))
	{
	    Tx_Regs(FUNC_03,0x0005,2);//发送
	    p->m_byReqType=MSF_V;
		return;
	}*/
    SwitchToNext();
    SetALLWATERFlag();
}
///////////////////////////////////////////////////////////////
//	函 数 名 : Float2Bin
//	函数功能 : 浮点到2进制数
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年5月19日
//	返 回 值 : DWORD
//	参数说明 : DWORD dwDD
///////////////////////////////////////////////////////////////
DWORD Float2Bin(DWORD *pdwDD)
{
float *fData=(float*)pdwDD;
float fd=(*fData)*100;
	
	return (DWORD)(fd);
}

void  RxMonitor(void)
{
TMDWATER *p=(TMDWATER *)GethApp();
BYTE *pRxFm=(BYTE *)GetRxFm();
BYTE byFunCode=pRxFm[1];
DWORD dwValue=0;
	//异常应答
	if(byFunCode&0x80)
		return;
    switch(p->m_byReqType)
    {
	case MSF_AP: 
		dwValue = MDW(pRxFm[27],pRxFm[28],pRxFm[29],pRxFm[30]);
//		dwValue = Float2Bin(&dwValue);
		dwValue = dwValue/10;
		WriteDD(0,dwValue);
		return;
/*	case MSF_SS: 
		dwValue = MDW(pRxFm[6],pRxFm[5],pRxFm[4],pRxFm[3]);
		dwValue = Float2Bin(&dwValue);
		WriteYC(0,dwValue);		
		return;
	case MSF_V: 
		dwValue = MDW(pRxFm[6],pRxFm[5],pRxFm[4],pRxFm[3]);
		dwValue = Float2Bin(&dwValue);
		WriteYC(1,dwValue);			
		return;*/
    default : return;
    }   
}
