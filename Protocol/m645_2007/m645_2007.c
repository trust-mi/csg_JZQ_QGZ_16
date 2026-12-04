///////////////////////////////////////////////////////////////
//	文 件 名 :m645_2007.c
//	文件功能 :新645---2007规约
//	作    者 : jjy
//	创建时间 : 2009年3月25日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//  历史记录:
//	
///////////////////////////////////////////////////////////////
#include "user.h"
#include "Flats.h"
#if(MD_XDLT645==YES)    //表计规约配置
#include "m645_2007code.h"
#include "m645_2007.h"
extern BOOL mpReadDx(WORD wMPNo,DWORD dwNo,DWORD *pdwData);
static void Rx_MonDD(BYTE byStartNo);
static void Rx_MonXL(WORD wNo);	
static void Rx_MetStatus(void);
static void Rx_DXCount(void);
static void Rx_DxInfo(BYTE byPhase);
static void Rx_DxInfoS(BYTE byPhase);
static void Rx_DxInfoE(BYTE byPhase);
static void Rx_DayDD(BYTE byStartNo,DWORD dwSeq); //zhj 2014.5.21	
static void Rx_DxInfoAll(BYTE byPhase);
static void Rx_SYTM(BYTE byPhase);
static void Rx_Pre(WORD wNo,BYTE byMaxNum);
static void Rx_TmProTime(void);
static void Rx_TmProNum(void);
static void Rx_LASTMFREC(void);
static void Rx_SYCount(void);
static void Rx_SYTime(void);
static void Rx_DLCount(BYTE byPhase);
//.static void Rx_MeterPowOFFCount(void);
static void Rx_HGQBB(DWORD dwNO);
static void Rx_QSY_TIME(void);
static void Rx_SLInfo(BYTE byPhase);
extern BOOL IsCJTDEvent();
extern BOOL IsEnSetTime(void);
static void Rx_DayTM(void);
extern void SwitchCheck(WORD wMPNo);
extern void SetRxFrzFlag(WORD wMPNo);
extern void writeTmRecord(WORD wNo,BYTE byResult,DWORD dwRecTim,WORD beforeTime, WORD afterTime);
extern BOOL CheckClearFreshFlag(void);
///////////////////////////////////////////////////////////////
//	函 数 名 : TK_XDlt645
//	函数功能 : 645规约入口任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年4月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_XDlt645(void)
{
	StdTaskEntry(Init, sizeof(TMWs645));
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

	pGyCfg->wGyMode			= MGYM_MASTER;
	pGyCfg->wMinDevNum		= 1;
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
	M645_SetAllSFlag();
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
DWORD dwAddr,dwFmLen,dwRc;
WORD wExAddr;
	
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
	//检查地址是否在合格
	dwAddr	= DWX86(pRxFm->dwAddr);	
	wExAddr = WX86(pRxFm->wAddrEx);
	//设置表地址应答
	if(pRxFm->byCtrl == 0x95)
	{
		tSetAdd.byResult = 2;
		tSetAdd.byCount  = 0;
	}
	if(!SwitchToExAddr(dwAddr,wExAddr))
		return FM_ERR | dwFmLen;
	return FM_OK | dwLen;
}

BOOL MeterSet_Tx(void)
{
DWORD dwAddr;
WORD wExAddr;
BYTE Buf[8];
TTx *pTx=GetTx();
T645FmTxEx *pTxFm=(T645FmTxEx *)pTx->pBuf;
BYTE *pData=&pTxFm->byDataLen;
WORD wI;
TTime Time;
TPort *pPort=(TPort *)GethPort();	
WORD wJSdata[2];
DWORD dwTmp;

	if(GetAddrSetInfo(&dwAddr,&wExAddr))
	{//设置表地址
		Buf[0]	= LLBYTE(dwAddr);	
		Buf[1]	= LHBYTE(dwAddr);
		Buf[2]	= HLBYTE(dwAddr);
		Buf[3]	= HHBYTE(dwAddr);
		Buf[4]	= LOBYTE(wExAddr);
		Buf[5]	= HIBYTE(wExAddr);

		DisRetry();
		pTx->dwRptr		= pTx->dwWptr = 0;
		pTxFm->dwFE		= 0xfefefefe;
		pTxFm->byS68	= 0x68;
		pTxFm->dwAddr	= 0xAAAAAAAA;
		pTxFm->wAddrEx	= 0xAAAA;
		pTxFm->byE68	= 0x68;
		pTxFm->byCtrl	= 0x15;
		pTxFm->byDataLen= 6;
		pData++;
		for(wI=0;wI<6;wI++)
		{
			pData[wI]	= Buf[wI]	+ 0x33;			//设置地址
		}
		pData[wI++] 	= CheckSum(&pTxFm->byS68,16);	
		pData[wI++]		= 0x16;
		pTx->dwWptr		= 22;
		return TRUE;
	}
	if(IsEnSetTime())
	{//是否允许对钟
		MySleep(200);
#if(MD_CSG2015)//对时命令（目前指令是对端口所有表广播对时...）
		dwTmp = indw(MREG_Y2KSECS);
		sys_CSGJSCfgRead(wJSdata);
		if(wJSdata[1] & BIT15)
			dwTmp -= (wJSdata[1]&0x7FFF);
		else
			dwTmp += (wJSdata[1]&0x7FFF);
		Sec2Time(dwTmp,&Time);
#else
		if(GetTime(&Time))
#endif
		{
			Buf[0]	= Time.Sec;
			Buf[1]	= Time.Min;
			Buf[2]	= Time.Hour;
			Buf[3]	= Time.Day;
			Buf[4]	= Time.Mon;
			Buf[5]	= (BYTE)(Time.wYear%100);
			DisRetry();
			Tx_645Broadcast(8,Buf,6);
			return TRUE;
		}
	}
	return FALSE;
}

#if(MD_CSG2015)
static void Tx_645CtrlFrame(WORD wMPNo,BYTE byCtrl)
{//南网规约控制帧
TTx *pTx=GetTx();
T645FmTx *pTxFm=(T645FmTx *)pTx->pBuf;
BYTE *pBuf=&pTxFm->byDataLen;
WORD wI=0;
TMP *pMP=pGetMP(wMPNo);
DWORD dwPass,dwOpcode,dwTime;
BYTE byValidMin;
TTime Time;

	if(NULLP == pMP)
		return;
	pTx->dwRptr		= pTx->dwWptr = 0;
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	pTxFm->dwAddr	= pMP->Cfg.Met.dwAddr;
	pTxFm->wAddrEx	= pMP->Cfg.Met.wAddrEx;
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x1C;
	pTxFm->byDataLen= 16;
	pBuf++;
	mp_CSGGetCtrlPara(wMPNo,&dwPass,&dwOpcode,&byValidMin);
	pBuf[wI++]		= LLBYTE(dwPass)+0x33;
	pBuf[wI++]		= LHBYTE(dwPass)+0x33;
	pBuf[wI++]		= HLBYTE(dwPass)+0x33;
	pBuf[wI++]		= HHBYTE(dwPass)+0x33;
	pBuf[wI++]		= LLBYTE(dwOpcode)+0x33;
	pBuf[wI++]		= LHBYTE(dwOpcode)+0x33;
	pBuf[wI++]		= HLBYTE(dwOpcode)+0x33;
	pBuf[wI++]		= HHBYTE(dwOpcode)+0x33;
	dwTime	= indw(MREG_Y2KSECS)+byValidMin*60;
	if(byCtrl == 0)
		byCtrl	= 0x1A;
	else if(byCtrl == 1)
		byCtrl	= 0x1B;
	else if(byCtrl == 9)
		byCtrl	= 0x1C;
	else if(byCtrl == 2)
		byCtrl	= 0x3A;
	else if(byCtrl == 3)
		byCtrl	= 0x3B;	
	else return;
	pBuf[wI++]		= byCtrl	+ 0x33;
	pBuf[wI++]		= 0x33;
	Sec2Time(dwTime,&Time);
	pBuf[wI++]		= Bin2Bcd(Time.Sec)	+ 0x33;
	pBuf[wI++]		= Bin2Bcd(Time.Min)	+ 0x33;
	pBuf[wI++]		= Bin2Bcd(Time.Hour)+ 0x33;
	pBuf[wI++]		= Bin2Bcd(Time.Day)	+ 0x33;
	pBuf[wI++]		= Bin2Bcd(Time.Mon)	+ 0x33;
	pBuf[wI++]		= Bin2Bcd((BYTE)(Time.wYear%100)) + 0x33;
	pBuf[wI++] 		= CheckSum(&pTxFm->byS68,26);	
	pBuf[wI++]		= 0x16;
	pTx->dwWptr		= wI+14;
}

static BOOL CSG645CtrlDaemon(TMWs645 *p)
{
DWORD dwStatus;
BYTE byCtrl,byCode;

	if(p->byCtrlStep == 0)
	{//查询有无下行控制命令				
		if(CSGCtrlIsValid(&p->wMPNo,&byCtrl))
		{//返回控制类型	
			p->wOldMPNo	= GetMP();			
			if((byCtrl & BIT6) == 0)
			{//发送控制						
				TMP *pMP=pGetMP(p->wMPNo);
				SwitchToExAddr(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx);
				byCode			= (BYTE)(byCtrl&0x0F);
				Tx_645CtrlFrame(p->wMPNo,byCode);				
				if((byCode == 0)					
					||(byCode == 9))
				{//遥控拉合闸
					byCtrl		|= BIT6;					
				}
				else
					byCtrl		= 0;
			}
			else
				byCtrl	= 0;
			if(byCtrl & BIT7)
				p->byCtrlStep = 1;
			else
				p->byCtrlStep = 3;
			mp_CSGWriteCtrlType(p->wMPNo,byCtrl);
			return TRUE;
		}
	}
	else if(p->byCtrlStep == 1)
	{//读状态字		
		if(mp_CSGCtrlIsValid(p->wMPNo,&byCtrl))
		{			
			TMP *pMP=pGetMP(p->wMPNo);
			SwitchToExAddr(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx);
			p->byCtrlStep= 2;
			Tx_Fm645Ex(REQ_METSTS);
			byCtrl		|= BIT5;									
		}
		else
		{
			byCtrl		= 0;	
			p->byCtrlStep= 3;
		}	
		mp_CSGWriteCtrlType(p->wMPNo,byCtrl);
		return TRUE;
	}
	else if(p->byCtrlStep == 2)
	{//生成事件
		if(mp_CSGCtrlIsValid(p->wMPNo,&byCtrl))
		{
		
			mpReadOther(p->wMPNo,12,&dwStatus);
			if(((byCtrl & 0x0F)&&(dwStatus & BIT4))
				||(((byCtrl & 0x0F) == 0)&&((dwStatus & BIT4) == 0)))
			{
			TCsgAlm Alm={0};
			
				Alm.byStatus	= 1;
				Alm.dwTime		= indw(MREG_Y2KSECS);
				Alm.wMPNo		= p->wMPNo;
				Alm.byType		= 12;	
				Alm.byAlmNo		= 0x3C;
				Alm.Ard.Ard12.wStatus	= (WORD)dwStatus;
				csgWriteAlm(p->wMPNo,&Alm);
			}
			else
			{
				mpCSGWriteCtrlEvent(p->wMPNo,byCtrl&0x0F);
			}
		}
		mp_CSGWriteCtrlType(p->wMPNo,0);
		p->byCtrlStep	= 3;
		return TRUE;
	}
	else if(p->byCtrlStep == 3)
	{//切换回原来的测量点
		if(p->wOldMPNo != p->wMPNo)
		{
			TMP *pMP=pGetMP(p->wOldMPNo);
			if(NULLP != pMP)
				SwitchToExAddr(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx);
		}
		p->byCtrlStep	= 0;
	}
	else
		p->byCtrlStep	= 0;
	return FALSE;
}
#endif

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
TMWs645 *p=(TMWs645 *)GethApp();
		
#if(MD_CSG2015)//电表拉合闸
	if(CSG645CtrlDaemon(p))
		return;
	if (TxProgCall())
	{
		return;
	}
#endif
	p->byReqUpStatus	= 0;
	if(MeterSet_Tx())
	{
		return;
	}
	//电表月冻结数据
	if(MonData_Tx())
		return;
	//上日数据
	if(DayCI_Tx())
		return;
	//检查电度是否结束
	if(DD_Txd())
		return ;
	//检查瞬时量是否结束
	if(SS_Txd())
		return ;
	//检查失压断相是否结束
	if(Dx_Txd())
		return ;
	if(Other_Txd())
		return;
	//检查需量是否结束
	if(XL_Txd())
		return ;
	p->byReqTime	= 0;
	p->byUpCount	= 0;
	//重新初始化标志位
	M645_SetAllSFlag();
}

BOOL TxProgCall(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wMPNo=GetMP();
DWORD dwDataType;
	
	if(p->LastProgInfo.byLastIndex == p->LastProgInfo.byIndex)
	{
		p->LastProgInfo.byJuge += 1;
	}
	if((p->LastProgInfo.byIndex == 0)
		||(wMPNo != p->LastProgInfo.wMPNo))
	{//当前非测量点或并未抄读数据
		p->LastProgInfo.byJuge = 0x00;
		p->LastProgInfo.byLastIndex = 0x00;
		return FALSE;
	}
	dwDataType = p->LastProgInfo.DISets[p->LastProgInfo.byIndex -1];
	p->LastProgInfo.byLastIndex = p->LastProgInfo.byIndex; 
	if(p->LastProgInfo.byJuge > 5)
	{//已经当前数据标志发送5次没回复
		p->LastProgInfo.byJuge = 0x00;
		p->LastProgInfo.byLastIndex = 0x00;
		p->LastProgInfo.byIndex--;
	}
	Tx_Fm645Ex(dwDataType);
	return TRUE;
}

BOOL MonDD_Tx(void)
{
	if(CheckClearFlag(MSFTMP_APR))
	{//组合有功
		Tx_Fm645Ex(REQ_MON_APR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AP))
	{//正向有功
		Tx_Fm645Ex(REQ_MON_AP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AR))
	{//反向有功
		Tx_Fm645Ex(REQ_MON_AR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RP))
	{//正向无功
		Tx_Fm645Ex(REQ_MON_RP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RR))
	{//反向无功
		Tx_Fm645Ex(REQ_MON_RR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R1))
	{//一象限无功
		Tx_Fm645Ex(REQ_MON_R1);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R2))
	{//二象限无功
		Tx_Fm645Ex(REQ_MON_R2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R3))
	{//三象限无功
		Tx_Fm645Ex(REQ_MON_R3);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_R4))
	{//四象限无功
		Tx_Fm645Ex(REQ_MON_R4);
		return TRUE;
	}
	//新扩
	if(CheckClearFlag(MSFTMP_TONGSDD))
	{
		Tx_Fm645Ex(REQ_LAST_TONGSDD);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIESDD))
	{
		Tx_Fm645Ex(REQ_LAST_TIESDD);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_A_AP))
	{
		Tx_Fm645Ex(REQ_LAST_A_AP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_A_AR))
	{
		Tx_Fm645Ex(REQ_LAST_A_AR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_A_RP))
	{
		Tx_Fm645Ex(REQ_LAST_A_RP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_A_RR))
	{
		Tx_Fm645Ex(REQ_LAST_A_RR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_B_AP))
	{
		Tx_Fm645Ex(REQ_LAST_B_AP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_B_AR))
	{
		Tx_Fm645Ex(REQ_LAST_B_AR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_B_RP))
	{
		Tx_Fm645Ex(REQ_LAST_B_RP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_B_RR))
	{
		Tx_Fm645Ex(REQ_LAST_B_RR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_C_AP))
	{
		Tx_Fm645Ex(REQ_LAST_C_AP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_C_AR))
	{
		Tx_Fm645Ex(REQ_LAST_C_AR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_C_RP))
	{
		Tx_Fm645Ex(REQ_LAST_C_RP);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_C_RR))
	{
		Tx_Fm645Ex(REQ_LAST_C_RR);
		return TRUE;
	}
	return FALSE;
}

BOOL MonXL_Tx(void)
{
TMWs645 *p=(TMWs645 *)GethApp();

	if(CheckClearFlag(MSFTMP_APXL))
	{//正向有功
		Tx_Fm645Ex(REQ_MON_APXL);
		memset(p->XLValue,0,20);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_ARXL))
	{//反向有功
		Tx_Fm645Ex(REQ_MON_ARXL);
		memset(p->XLValue,0,20);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RPXL))
	{//正向无功
		Tx_Fm645Ex(REQ_MON_RPXL);
		memset(p->XLValue,0,20);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_RRXL))
	{//反向无功
		Tx_Fm645Ex(REQ_MON_RRXL);
		memset(p->XLValue,0,20);
		return TRUE;
	}
	return FALSE;
}

BOOL DayCI_Tx(void)
{
DWORD dwLast=0;

	if(CheckClearSFlag(MSF_DAY_AP,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_AP+dwLast-1);
		}		
		return TRUE;
	}
	if(CheckClearSFlag(MSF_DAY_AR,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_AR+dwLast-1);
		}
		return TRUE;
	}
	if(CheckClearSFlag(MSF_DAY_RP,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_RP+dwLast-1);
		}		
		return TRUE;
	}
	if(CheckClearSFlag(MSF_DAY_RR,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_RR+dwLast-1);
		}
		return TRUE;
	}
	if(CheckClearSFlag(MSF_DAY_R1,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_R1+dwLast-1);
		}
		return TRUE;
	}
	if(CheckClearSFlag(MSF_DAY_R2,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_R2+dwLast-1);
		}	
		return TRUE;
	}
	if(CheckClearSFlag(MSF_DAY_R3,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_R3+dwLast-1);
		}		
		return TRUE;
	}
	if(CheckClearSFlag(MSF_DAY_R4,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_R4+dwLast-1);
		}
		return TRUE;
	}
	if(SwitchToSFlag(MSF_DAY_TM,0))
	{
		dwLast	= GetBCFrzDays();
		if(dwLast)
		{
			Tx_Fm645Ex(REQ_DAY_TM+dwLast-1);
		}		
		return TRUE;
	}	
	if(SwitchToSFlag(MSF_DAY_FRESH,0))
	{
		SwitchCheck(GetMP());
		return TRUE;
	}
	return FALSE;
}

/**************************************************************
 *	函 数 名 : MonData_Tx
 *	函数功能 : 召唤月冻结数据
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : BOOL
 *	参数说明 : void
**************************************************************/
BOOL MonData_Tx(void)
{
TMWs645 *p=(TMWs645 *)GethApp();

	if(CheckClearFlag(MSFTMP_TIME))
	{//请求时间 
		Tx_Fm645Ex(REQ_TIME);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AUTODAY))
	{//请求自动抄表日
		Tx_Fm645Ex(REQ_AUTODAY);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AUTODAY2))
	{//请求自动抄表日
		Tx_Fm645Ex(REQ_AUTODAY2);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_AUTODAY3))
	{//请求自动抄表日
		Tx_Fm645Ex(REQ_AUTODAY3);
		return TRUE;
	}
/*	if(p->wAutoDay != 0xFFFF)
	{//时间有效则召唤月冻结数据
		//月冻结电量
		if(MonDD_Tx())
			return TRUE;
		//月冻结需量
		if(MonXL_Tx())
			return TRUE;
	}*/
	p->wAutoDay = 0xFFFF;
	if(SwitchToSFlag(MSF_DATE,MTP_CI))
	{//请求日期
		memset(&p->Time,0,sizeof(TTime));
		SetSFlag(MSF_DAY_FRESH,0);	
		Tx_Fm645Ex(REQ_DATE);		
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DD_Txd
//	函数功能 : 请求电度数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年4月8日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL DD_Txd(void)
{
	if(SwitchToSFlag(MSF_AP,MTP_CI))//必抄
	{//正向有功
		Tx_Fm645Ex(REQ_AP);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AP0,MTP_CI))
	{
		Tx_Fm645Ex(REQ_AP0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AR,MTP_CI))//必抄
	{//反向有功
		Tx_Fm645Ex(REQ_AR);
		if(IsMutiMeter(GetMP()))
		{
			SetSFlag(MSF_RP,MTP_CI);
			SetSFlag(MSF_RR,MTP_CI);
			SetSFlag(MSF_R1,MTP_CI);
			SetSFlag(MSF_R2,MTP_CI);
			SetSFlag(MSF_R3,MTP_CI);
			SetSFlag(MSF_R4,MTP_CI);	
			//组合有功
			SetSFlag(MSF_APR,MTP_CI);
			//需量
			SetSFlag(MSF_APXL,0);
			SetSFlag(MSF_ARXL,0);
			SetSFlag(MSF_RPXL,0);
			SetSFlag(MSF_RRXL,0);	
		}
		return TRUE;
	}
	if(SwitchToSFlag(MSF_AR0,MTP_CI))
	{
		Tx_Fm645Ex(REQ_AR0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_APR,0))
	{//组合有功
		Tx_Fm645Ex(REQ_APR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RP,0))
	{//组合无功1
		Tx_Fm645Ex(REQ_RP);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RP0,0))
	{
		Tx_Fm645Ex(REQ_RP0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RR,0))
	{//组合无功2
		Tx_Fm645Ex(REQ_RR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_RR0,0))
	{
		Tx_Fm645Ex(REQ_RR0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R1,0))
	{//一象限无功
		Tx_Fm645Ex(REQ_R1);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R2,0))
	{//二象限无功
		Tx_Fm645Ex(REQ_R2);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R3,0))
	{//三象限无功
		Tx_Fm645Ex(REQ_R3);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_R4,0))
	{//四象限无功
		Tx_Fm645Ex(REQ_R4);
		return TRUE;
	}
	//新645扩展
	if(SwitchToSFlag(MSF_TONGSDD,MTP_CI))
	{
		Tx_Fm645Ex(REQ_TONGSDD);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_TIESDD,MTP_CI))
	{
		Tx_Fm645Ex(REQ_TIESDD);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_A_AP,MTP_CI))
	{
		Tx_Fm645Ex(REQ_A_AP);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_A_AR,MTP_CI))
	{
		Tx_Fm645Ex(REQ_A_AR);
		return TRUE;
	}	
	if(SwitchToSFlag(MSF_A_RP,MTP_CI))
	{
		Tx_Fm645Ex(REQ_A_RP);
		return TRUE;
	}		
	if(SwitchToSFlag(MSF_A_RR,MTP_CI))
	{
		Tx_Fm645Ex(REQ_A_RR);
		return TRUE;
	}		
	if(SwitchToSFlag(MSF_B_AP,MTP_CI))
	{
		Tx_Fm645Ex(REQ_B_AP);
		return TRUE;
	}			
	if(SwitchToSFlag(MSF_B_AR,MTP_CI))
	{
		Tx_Fm645Ex(REQ_B_AR);
		return TRUE;
	}	
	if(SwitchToSFlag(MSF_B_RP,MTP_CI))
	{
		Tx_Fm645Ex(REQ_B_RP);
		return TRUE;
	}		
	if(SwitchToSFlag(MSF_B_RR,MTP_CI))
	{
		Tx_Fm645Ex(REQ_B_RR);
		return TRUE;
	}		
	if(SwitchToSFlag(MSF_C_AP,MTP_CI))
	{
		Tx_Fm645Ex(REQ_C_AP);
		return TRUE;
	}		
	if(SwitchToSFlag(MSF_C_AR,MTP_CI))
	{
		Tx_Fm645Ex(REQ_C_AR);
		return TRUE;
	}		
	if(SwitchToSFlag(MSF_C_RP,MTP_CI))
	{
		Tx_Fm645Ex(REQ_C_RP);
		return TRUE;
	}		
	if(SwitchToSFlag(MSF_C_RR,MTP_CI))
	{
		Tx_Fm645Ex(REQ_C_RR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_SZ_PDD,MTP_CI))
	{//正向视在电能
		Tx_Fm645Ex(REQ_SZ_PDD);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_SZ_RDD,MTP_CI))
	{//反向视在电能
		Tx_Fm645Ex(REQ_SZ_RDD);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SS_Txd
//	函数功能 : 召唤瞬时量数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SS_Txd(void)
{
	if(SwitchToSFlag(MSF_VT,MTP_AI))
	{//相电压
		Tx_Fm645Ex(REQ_VT);
		if(IsMutiMeter(GetMP()))
		{
			SetSFlag(MSF_I0,0);
			SetSFlag(MSF_FREQ,0);
		}	
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CT,MTP_AI))
	{//相电流
		Tx_Fm645Ex(REQ_CT);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PA,MTP_AI))
	{//瞬时有功功率,三相有功功率
		Tx_Fm645Ex(REQ_PA);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PR,MTP_AI))
	{//无功功率,三相无功功率 
		Tx_Fm645Ex(REQ_PR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PE,MTP_AI))
	{//功率因数,三相功率因数
		Tx_Fm645Ex(REQ_PE);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSMET,MTP_AI))
	{//电表状态字
		Tx_Fm645Ex(REQ_METSTS);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSMET0,MTP_AI))
	{//电表状态字
		Tx_Fm645Ex(REQ_METSTS01);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSMET3,MTP_AI))
	{//电表状态字3
		Tx_Fm645Ex(REQ_METSTS03);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSMET4,MTP_AI))
	{//电表状态字4
		Tx_Fm645Ex(REQ_METSTS04);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSMET5,MTP_AI))
	{//电表状态字5
		Tx_Fm645Ex(REQ_METSTS05);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_STSMET6,MTP_AI))
	{//电表状态字6
		Tx_Fm645Ex(REQ_METSTS06);
		return TRUE;
	}

	if(SwitchToSFlag(MSF_SPALL,MTP_AI))
	{
		Tx_Fm645Ex(REQ_SPALL);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_I0,0))
	{
		Tx_Fm645Ex(REQ_I0);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_FREQ,0))
	{
		Tx_Fm645Ex(REQ_FREQ);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_VIANGLE,MTP_AI))
	{
		Tx_Fm645Ex(REQ_VIANGLE);
		return TRUE;
	}

/*	if(SwitchToSFlag(MSF_SYINFOA,MTP_AI))
	{
		Tx_Fm645Ex(REQ_SYINFOA);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_SYINFOB,MTP_AI))
	{
		Tx_Fm645Ex(REQ_SYINFOB);
		return TRUE;
	}	
	if(SwitchToSFlag(MSF_SYINFOC,MTP_AI))
	{
		Tx_Fm645Ex(REQ_SYINFOC);
		return TRUE;
	}*/
	//失压
	if(CheckClearSFlag(MSF_SY_ACOUNT,0))
	{
		Tx_Fm645Ex(REQ_SYCOUNTA);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SY_ATIME,0))
	{
		Tx_Fm645Ex(REQ_SYTIMEA);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_SYINFOA))
	{
		Tx_Fm645Ex(REQ_SYINFOA);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SY_BCOUNT,0))
	{
		Tx_Fm645Ex(REQ_SYCOUNTB);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SY_BTIME,0))
	{
		Tx_Fm645Ex(REQ_SYTIMEB);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_SYINFOB))
	{
		Tx_Fm645Ex(REQ_SYINFOB);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SY_CCOUNT,0))
	{
		Tx_Fm645Ex(REQ_SYCOUNTC);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SY_CTIME,0))
	{
		Tx_Fm645Ex(REQ_SYTIMEC);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_SYINFOC))
	{
		Tx_Fm645Ex(REQ_SYINFOC);
		return TRUE;
	}
	//失流
	if(CheckClearSFlag(MSF_SL_ACOUNT,0))
	{
		Tx_Fm645Ex(REQ_SL_A);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SL_ATIME,0))
	{
		Tx_Fm645Ex(REQ_SL_ATIME);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_SLINFOA))
	{
		Tx_Fm645Ex(REQ_SLINFOA);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SL_BCOUNT,0))
	{
		Tx_Fm645Ex(REQ_SL_B);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SL_BTIME,0))
	{
		Tx_Fm645Ex(REQ_SL_BTIME);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_SLINFOB))
	{
		Tx_Fm645Ex(REQ_SLINFOB);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SL_CCOUNT,0))
	{
		Tx_Fm645Ex(REQ_SL_C);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_SL_CTIME,0))
	{
		Tx_Fm645Ex(REQ_SL_CTIME);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_SLINFOC))
	{
		Tx_Fm645Ex(REQ_SLINFOC);
		return TRUE;
	}
	//潮流反向
	if(CheckClearSFlag(MSF_CL_ACOUNT,0))
	{
		Tx_Fm645Ex(REQ_CL_A);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_CL_ATIME,0))
	{
		Tx_Fm645Ex(REQ_CL_ATIME);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_CL_BCOUNT,0))
	{
		Tx_Fm645Ex(REQ_CL_B);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_CL_BTIME,0))
	{
		Tx_Fm645Ex(REQ_CL_BTIME);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_CL_CCOUNT,0))
	{
		Tx_Fm645Ex(REQ_CL_C);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_CL_CTIME,0))
	{
		Tx_Fm645Ex(REQ_CL_CTIME);
		return TRUE;
	}
	//过压
	if(CheckClearSFlag(MSF_GY_ACOUNT,0))
	{
		Tx_Fm645Ex(REQ_GY_ACOUNT);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_GY_BCOUNT,0))
	{
		Tx_Fm645Ex(REQ_GY_BCOUNT);
		return TRUE;
	}
	if(CheckClearSFlag(MSF_GY_CCOUNT,0))
	{
		Tx_Fm645Ex(REQ_GY_CCOUNT);
		return TRUE;
	}
	//召唤南网
	if(SwitchToSFlag(MSF_EXINFO,MTP_CI))
	{
		if(IsMutiMeter(GetMP()))
		{	
			//失压信息		
			SetSFlag(MSF_SY_ATIME,MTP_CI);
			SetSFlag(MSF_SY_BTIME,MTP_CI);
			SetSFlag(MSF_SY_CTIME,MTP_CI);
			SetSFlag(MSF_SY_ACOUNT,MTP_CI);
			SetSFlag(MSF_SY_BCOUNT,MTP_CI);
			SetSFlag(MSF_SY_CCOUNT,MTP_CI);
			//失流次数及时间
			SetSFlag(MSF_SL_ATIME,MTP_CI);
			SetSFlag(MSF_SL_BTIME,MTP_CI);
			SetSFlag(MSF_SL_CTIME,MTP_CI);
			SetSFlag(MSF_SL_ACOUNT,MTP_CI);
			SetSFlag(MSF_SL_BCOUNT,MTP_CI);
			SetSFlag(MSF_SL_CCOUNT,MTP_CI);			
			//潮流反向
			SetSFlag(MSF_CL_ATIME,MTP_CI);
			SetSFlag(MSF_CL_BTIME,MTP_CI);
			SetSFlag(MSF_CL_CTIME,MTP_CI);
			SetSFlag(MSF_CL_ACOUNT,MTP_CI);
			SetSFlag(MSF_CL_BCOUNT,MTP_CI);
			SetSFlag(MSF_CL_CCOUNT,MTP_CI);
		#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
			//断相次数
			SetSFlag(MSF_DXCOUNTA,MTP_CI);
			SetSFlag(MSF_DXCOUNTB,MTP_CI);
			SetSFlag(MSF_DXCOUNTC,MTP_CI);
			SetSFlag(MSF_DXCOUNT,MTP_CI);
			SetSFlag(MSF_GY_ACOUNT,MTP_CI);
			SetSFlag(MSF_GY_BCOUNT,MTP_CI);
			SetSFlag(MSF_GY_CCOUNT,MTP_CI);


			SetSFlag(MSF_XLCLRNUM,MTP_CI);
			SetSFlag(MSF_OPEN_NUM1,MTP_CI);	//开端纽盖
			SetSFlag(MSF_OPEN_NUM,MTP_CI);	//开表盖
			SetSFlag(MSF_CORTTMNUM,MTP_CI);	//校时总次数
			SetSFlag(MSF_CLR_NUM,MTP_CI);   //电表清零次数
			SetSFlag(MSF_HGQBB_CUR,MTP_CI);	//电流互感器	
			SetSFlag(MSF_HGQBB_VOL,MTP_CI);	//电压互感器
		#endif
		}
		return TRUE;
	}	
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : XL_Txd
//	函数功能 : 召唤需量数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年4月10日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL XL_Txd(void)
{
	if(SwitchToSFlag(MSF_APXL,0))
	{//正向有功
		Tx_Fm645Ex(REQ_XLAP);
		return TRUE;
	}

	if(SwitchToSFlag(MSF_RPXL,0))
	{//组合无功1
		Tx_Fm645Ex(REQ_XLRP);
		return TRUE;
	}

	if(SwitchToSFlag(MSF_ARXL,0))
	{//反向有功
		Tx_Fm645Ex(REQ_XLAR);
		return TRUE;
	}

	if(SwitchToSFlag(MSF_RRXL,0))
	{//组合无功2
		Tx_Fm645Ex(REQ_XLRR);
		return TRUE;
	}
	return FALSE;
}

BOOL Dx_Txd(void)
{
TMWs645 *p=(TMWs645 *)GethApp();

	if(SwitchToSFlag(MSF_DXCOUNTA,0))
	{//召唤断相次数、断相累计时间(645-2次备案)
		p->dwDxDataFlag	= 0;
		Tx_Fm645Ex(REQ_DXCOUNTA);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTIMEA))
	{//A断相累计时间
		Tx_Fm645Ex(REQ_DXTIMEA);
		return TRUE;
	}	
	if(SwitchToSFlag(MSF_DXCOUNTB,0))//(CheckClearFlag(MSFTMP_DXCOUNTB))
	{//B断相次数
		Tx_Fm645Ex(REQ_DXCOUNTB);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTIMEB))
	{//B断相累计时间
		Tx_Fm645Ex(REQ_DXTIMEB);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_DXCOUNTC,0))//(CheckClearFlag(MSFTMP_DXCOUNTC))
	{//C断相次数
		Tx_Fm645Ex(REQ_DXCOUNTC);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXTIMEC))
	{//C断相累计时间
		Tx_Fm645Ex(REQ_DXTIMEC);
		return TRUE;
	}
	//2次备案前645-2007
	if(CheckClearFlag(MSFTMP_DXAINFO))
	{//A断相信息
		Tx_Fm645Ex(REQ_DXAINFO);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXBINFO))
	{//B断相信息
		Tx_Fm645Ex(REQ_DXBINFO);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXCINFO))
	{//C断相信息
		Tx_Fm645Ex(REQ_DXCINFO);
		return TRUE;
	}
	//2次备案后645-2007
	if(CheckClearFlag(MSFTMP_DXINFOA))
	{//A断相信息
		Tx_Fm645Ex(REQ_DXINFOA);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXINFOB))
	{//B断相信息
		Tx_Fm645Ex(REQ_DXINFOB);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_DXINFOC))
	{//C断相信息
		Tx_Fm645Ex(REQ_DXINFOC);
		return TRUE;
	}

	if(SwitchToSFlag(MSF_DXCOUNT,0))
	{//召唤断相次数、断相累计时间
		Tx_Fm645Ex(REQ_DXCOUNT);
		return TRUE;
	}
	return FALSE;
}

BOOL DL_Txd(void)
{
TMWs645 *p=(TMWs645*)GethApp();

	if(SwitchToSFlag(MSF_DLCOUNTA,MTP_CI))
	{
		Tx_Fm645Ex(REQ_DLCOUNTA);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_DLCOUNTB,MTP_CI))
	{
		Tx_Fm645Ex(REQ_DLCOUNTB);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_DLCOUNTC,MTP_CI))
	{
		Tx_Fm645Ex(REQ_DLCOUNTC);
		return TRUE;
	}
// 	if(SwitchToSFlag(MSF_TIMEPRO,MTP_CI))
// 	{
// 		Tx_Fm645Ex(REQ_TIMEPROGRESS);
// 		return TRUE;
// 	}
	return FALSE;
}

BOOL Other_Txd(void)
{
TMWs645 *p=(TMWs645*)GethApp();

	//召唤最大需量清零时间
	if(CheckClearFlag(MSFTMP_XLCLRTM))
	{		
		Tx_Fm645Ex(REQ_XLCLRTIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_XLCLRNUM,0))
	{//最大需量量清零次数
		Tx_Fm645Ex(REQ_CLRXLNUM);
		return TRUE;
	}
	//召唤清零时间
	if(CheckClearFlag(MSFTMP_CLR_TIME))
	{		
		Tx_Fm645Ex(REQ_CLR_TIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CLR_NUM,MTP_CI))
	{//最大清零总次数
		Tx_Fm645Ex(REQ_CLR_NUM);
		return TRUE;
	}
	//召唤事件清零时间
	if(CheckClearFlag(MSFTMP_CLRETTIME))
	{		
		Tx_Fm645Ex(REQ_CLRETTIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CLRETNUM,MTP_CI))
	{//最大事件清零次数
		Tx_Fm645Ex(REQ_CLRETNUM);
		return TRUE;
	}
	//召唤最近校时时间
	if(CheckClearFlag(MSFTMP_CORTTMTIME))
	{		
		Tx_Fm645Ex(REQ_CORTTMTIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_CORTTMNUM,MTP_CI))
	{//最大校时次数
		Tx_Fm645Ex(REQ_CORTTMNUM);
		return TRUE;
	}

	if(SwitchToSFlag(MSF_BATTIME,MTP_CI))
	{//电池工作时间
		Tx_Fm645Ex(REQ_BATTIME);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_CONSTANTA))
	{//有功常数
		Tx_Fm645Ex(REQ_CONSTANTA);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_CONSTANTR))
	{//无功常数
		Tx_Fm645Ex(REQ_CONSTANTR);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_TIMESEG))
	{//第1时段起始时间及费率号
		Tx_Fm645Ex(REQ_TIMESEG);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_PROGTM))
	{//最近一次编程时间		
		Tx_Fm645Ex(REQ_PROTIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_PROGNUM,MTP_CI))
	{//最近一次编程次数
		Tx_Fm645Ex(REQ_PRONUM);
		p->dwProgFlag		= 0;
		return TRUE;
	}
	if(SwitchToSFlag(MSF_LEFTMONEY,MTP_CI))
	{//剩余金额
		Tx_Fm645Ex(REQ_PAYLASTMONRY);
		p->dwProgFlag		= 0;
		return TRUE;
	}
	if(SwitchToSFlag(MSF_OVERMONEY,MTP_CI))
	{//透支金额
		Tx_Fm645Ex(REQ_PAYOVERMONRY);
		p->dwProgFlag		= 0;
		return TRUE;
	}
	if(CheckClearSFlag(MSF_LOSTPWTIME,MTP_CI)) //zhj2014.8.18 按间隔抄
	{//掉电时间
		Tx_Fm645Ex(REQ_LOSTPWTIME);
		return TRUE;
	}
	if(IsCJTDEvent())
	{//停电判断期间
		if(CheckClearSFlag(MSF_LOSTPWTIME,0)) //zhj2014.8.18 停电时立即抄
		{//掉电时间
			Tx_Fm645Ex(REQ_LOSTPWTIME);
			return TRUE;
		}
		if(SwitchToSFlag(MSF_LOSTPW_NUM,0))
		{//上1次掉电次数
			Tx_Fm645Ex(REQ_LOSTPWNUM);
			return TRUE;
		}	
	}
	else
	{
		if(SwitchToSFlag(MSF_LOSTPW_NUM,MTP_CI))
		{//上1次掉电次
			Tx_Fm645Ex(REQ_LOSTPWNUM);
			return TRUE;
		}		
	}
	if(CheckClearFlag(MSFTMP_OPENTM))
	{//最近一次开盖时间		
		Tx_Fm645Ex(REQ_LASTOPENTM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_OPEN_NUM,0))
	{//最近一次开盖次数
		Tx_Fm645Ex(REQ_LASTOPENNUM);
		return TRUE;
	}
	if(CheckClearFlag(MSFTMP_OPENTM1))
	{//最近一次开端钮盒时间		
		Tx_Fm645Ex(REQ_LASTOPENTM1);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_OPEN_NUM1,0))
	{//最近一次开端钮盒次数
		Tx_Fm645Ex(REQ_LASTOPENNUM1);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_TMPROTIME,MTP_CI))
	{//最近一次时段编程时间
		Tx_Fm645Ex(REQ_TMPROTIME);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_TMPRO_NUM,MTP_CI))
	{//时段编程总次数
		Tx_Fm645Ex(REQ_TMPRONUM);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_LASTMFREC,MTP_CI))
	{//最近一次磁场干扰记录
		Tx_Fm645Ex(REQ_LASTMFREC);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_HGQBB_CUR,MTP_CI))
	{
		Tx_Fm645Ex(REQ_HGQBB_CUR);
		return TRUE;
	}
	if(SwitchToSFlag(MSF_HGQBB_VOL,MTP_CI))
	{
		Tx_Fm645Ex(REQ_HGQBB_VOL);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_Fm645Ex
//	函数功能 : 标准645规约召唤数据命令
//	处理过程 : 
//	备    注 : 宋健修改
//	作    者 : 蒋剑跃
//	时    间 : 2009年1月14日
//	返 回 值 : void
//	参数说明 : DWORD dwCode
///////////////////////////////////////////////////////////////
void Tx_Fm645Ex(DWORD dwCode)
{
	TMWs645 *p=(TMWs645*)GethApp();
	TTx *pTx=GetTx();
	T645FmTxEx *pTxFm=(T645FmTxEx *)pTx->pBuf;
	BYTE *pBuf=(BYTE *)(pTxFm+1);
	WORD wDrvID,wExAddr=GetAddrEx();
	DWORD dwAddr=GetAddr();
	BYTE byHHDI,byHLDI,byLHDI,byLLDI;
	
	p->dwTxDI		= dwCode;	//上次发送的DI
	pTx->dwRptr		= pTx->dwWptr = 0;
	pTxFm->dwFE		= 0xfefefefe;
	pTxFm->byS68	= 0x68;
	wDrvID			= GetDriveID();
	pTxFm->dwAddr	= DWX86(dwAddr);
	pTxFm->wAddrEx	= WX86(wExAddr);
	pTxFm->byE68	= 0x68;
	pTxFm->byCtrl	= 0x11;
	pTxFm->byDataLen= 0x04;
	byHHDI           = HHBYTE(dwCode) + 0x33;
	byHLDI           = HLBYTE(dwCode) + 0x33;
    byLHDI           = LHBYTE(dwCode) + 0x33;
	byLLDI           = LLBYTE(dwCode) + 0x33;
	pTxFm->dwDI		 = DWX86(MDW(byHHDI,byHLDI,byLHDI,byLLDI));
	
	pBuf[0]			= CheckSum(&pTxFm->byS68,14);	 
	pBuf[1]			= 0x16;
	pTx->dwWptr		= 0x14;
}

extern DWORD gdwInitData;
///////////////////////////////////////////////////////////////
//	函 数 名 : M645_SetAllSFlag
//	函数功能 : 设置任务启动召唤数据标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void M645_SetAllSFlag(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
DWORD dwTmp;

	SetAllSFlag(MSF_DATE,MTP_CI);
	SetAllDDSFlag();
	SetAllSSSFlag();
	SetAllOtherSFlags();
	if(gdwInitData != p->dwInitTime)
	{
		p->dwInitTime	= gdwInitData;
		p->dwOldReCjTime= 0;
		p->dwMonInitTime = 0;
	}
	dwTmp	= MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,0);
	if(p->dwOldReCjTime	!= dwTmp)
	{//重新从开始抄读	
		if(ResetHisDayCJ())
			p->dwOldReCjTime = dwTmp;
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : SetAllDDSFlag
//	函数功能 : 设置召唤电度数据标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SetAllDDSFlag(void)
{//单项表只抄正反有无功
	SetAllSFlag(MSF_AP,MTP_CI);
	SetAllSFlag(MSF_AR,MTP_CI);	
}

////////////////////////////,MTP_CI);///////////////////////////////////
//	函 数 名 : SetAllSSSFlag
//	函数功能 : 设置召唤瞬时量数据标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SetAllSSSFlag(void)
{
	SetAllSFlag(MSF_VT,MTP_AI);
	SetAllSFlag(MSF_CT,MTP_AI);
	SetAllSFlag(MSF_PA,MTP_AI);
	SetAllSFlag(MSF_PR,MTP_AI);
	SetAllSFlag(MSF_PE,MTP_AI);
	SetAllSFlag(MSF_VIANGLE,MTP_AI);
	SetAllSFlag(MSF_STSMET,MTP_AI);     
	SetAllSFlag(MSF_STSMET0,MTP_AI);  
	SetAllSFlag(MSF_STSMET3,MTP_AI);
	SetAllSFlag(MSF_STSMET4,MTP_AI);
	SetAllSFlag(MSF_STSMET5,MTP_AI);     
	SetAllSFlag(MSF_STSMET6,MTP_AI); 
	SetAllSFlag(MSF_SPALL,MTP_AI);
}

void SetAllOtherSFlags(void)
{
	SetAllSFlag(MSF_LEFTMONEY,MTP_CI);		//剩余金额
	SetAllSFlag(MSF_OVERMONEY,MTP_CI),		//透支金额
	SetAllSFlag(MSF_PROGNUM,MTP_CI);	
	SetAllSFlag(MSF_EXINFO,MTP_CI);
}

void SetFKSFlag(void)
{
	SetFlag(MSFTMP_TIMESEG);
	SetFlag(MSFTMP_PROGTM);
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
	SetFlag(MSFTMP_CONSTANTA);
	SetFlag(MSFTMP_CONSTANTR);
#endif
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
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
DWORD dwDataType;
BYTE byHHDI,byHLDI,byLHDI,byLLDI;
	//无所请求的数据
	if(pRxFm->byCtrl&NODATA)
	{
		if(((p->dwTxDI&0xFFFFFF00)+1) == REQ_DAY_TM)
		{
			if(gSysCfg.byDFrzSel == 0)
			{//补抄历史数据				
				SetSFlag(MSF_DAY_AP,0);
				SetSFlag(MSF_DAY_AR,0);
				if(IsMutiMeter(GetMP()))
				{
					SetSFlag(MSF_DAY_RP,0);
					SetSFlag(MSF_DAY_RR,0);	
					SetSFlag(MSF_DAY_R1,0);	
					SetSFlag(MSF_DAY_R2,0);	
					SetSFlag(MSF_DAY_R3,0);	
					SetSFlag(MSF_DAY_R4,0);	
				}
			}
			else
				SetRxFrzFlag(GetMP());	//冻结时间无效，直接进入下一天
		}
		else if(p->dwTxDI == REQ_AP)//正有
			SetSFlag(MSF_AP0,MTP_CI);
		else if(p->dwTxDI == REQ_AR)//反有
			SetSFlag(MSF_AR0,MTP_CI);
		else if(p->dwTxDI == REQ_RP)//正无
			SetSFlag(MSF_RP0,MTP_CI);
		else if(p->dwTxDI == REQ_RR)//反无
			SetSFlag(MSF_RR0,MTP_CI);
		Rx_NoEventInfo();
		return;
	}
	//恢复数据类型
	byHHDI           = HHBYTE(pRxFm->dwDI);
	byHLDI           = HLBYTE(pRxFm->dwDI);
    byLHDI           = LHBYTE(pRxFm->dwDI);
	byLLDI           = LLBYTE(pRxFm->dwDI);
	byHHDI -= 0x33;
	byHLDI -= 0x33;
	byLHDI -= 0x33;
	byLLDI -= 0x33;
    pRxFm->dwDI = DWX86(MDW(byHHDI,byHLDI,byLHDI,byLLDI));
	dwDataType = pRxFm->dwDI;
#if(MD_CSG2015)
	RX_ProgRet(dwDataType);
#endif
	switch(dwDataType)
	{
	case REQ_DATE	: Rx_Date();	    return; //时间
	case REQ_TIME	: Rx_Time();	    return; //日期
	case REQ_AUTODAY: Rx_AutoDay();		return;	//自动抄表日
	case REQ_AUTODAY2: Rx_AutoDayEx(2);	return;	//自动抄表日
	case REQ_AUTODAY3: Rx_AutoDayEx(3);	return;	//自动抄表日
	case REQ_MON_APR: Rx_MonDD(55);		return; //上月组合有功
	case REQ_MON_AP : Rx_MonDD(0);		return; //月冻结电度
	case REQ_MON_AR : Rx_MonDD(5);		return; //月冻结电度
	case REQ_MON_RP : Rx_MonDD(10);		return; //月冻结电度
	case REQ_MON_RR	: Rx_MonDD(15);		return; //月冻结电度
	case REQ_MON_R1	: Rx_MonDD(20);		return; //月冻结电度
	case REQ_MON_R2	: Rx_MonDD(25);		return; //月冻结电度
	case REQ_MON_R3	: Rx_MonDD(30);		return; //月冻结电度
	case REQ_MON_R4	: Rx_MonDD(35);		return; //月冻结电度
	
	case REQ_LAST_TONGSDD:Rx_MonDD(52);	return; //月冻结电度
	case REQ_LAST_TIESDD: Rx_MonDD(53);	return; //月冻结电度
	case REQ_LAST_A_AP	: Rx_MonDD(40);	return; //月冻结电度
	case REQ_LAST_A_AR	: Rx_MonDD(43);	return; //月冻结电度
	case REQ_LAST_A_RP	: Rx_MonDD(46);	return; //月冻结电度
	case REQ_LAST_A_RR	: Rx_MonDD(49);	return; //月冻结电度
	case REQ_LAST_B_AP	: Rx_MonDD(41);	return; //月冻结电度
	case REQ_LAST_B_AR	: Rx_MonDD(44);	return; //月冻结电度
	case REQ_LAST_B_RP	: Rx_MonDD(47);	return; //月冻结电度
	case REQ_LAST_B_RR	: Rx_MonDD(50);	return; //月冻结电度
	case REQ_LAST_C_AP	: Rx_MonDD(42);	return; //月冻结电度
	case REQ_LAST_C_AR	: Rx_MonDD(45);	return; //月冻结电度
	case REQ_LAST_C_RP	: Rx_MonDD(48);	return; //月冻结电度
	case REQ_LAST_C_RR	: Rx_MonDD(51);	return; //月冻结电度

	case REQ_MON_APXL	: Rx_MonXL(0);	return;	
	case REQ_MON_ARXL	: Rx_MonXL(5);	return;		
	case REQ_MON_RPXL	: Rx_MonXL(10);	return;		
	case REQ_MON_RRXL	: Rx_MonXL(15);	return;		
//	case REQ_MON_R1XL	: Rx_MonXL(20);	return;		
//	case REQ_MON_R2XL	: Rx_MonXL(25);	return;		
//	case REQ_MON_R3XL	: Rx_MonXL(30);	return;		
//	case REQ_MON_R4XL	: Rx_MonXL(35);	return;		
	case REQ_METSTS:	Rx_MetStatus();return;
	case REQ_METSTS01:
	case REQ_METSTS03:
	case REQ_METSTS04:
	case REQ_METSTS05:
	case REQ_METSTS06:  Rx_MetStatus0(LLBYTE(dwDataType));return;

	case REQ_APR:		Rx_DD(55);  return;//当前组合有功
	case REQ_SZ_PDD:	Rx_DD(60);  return;//当前正向视在电能
	case REQ_SZ_RDD:	Rx_DD(65);  return;//当前反向视在电能
	case REQ_AP:		Rx_DD(0);  return;//正向有功
	case REQ_AP0:       Rx_DD(0);  return;//正向有功(总)
	case REQ_AP1:		Rx_DD(1);  return;//正向有功(尖)
	case REQ_AP2:		Rx_DD(2);  return;//正向有功(峰)
	case REQ_AP3:		Rx_DD(3);  return;//正向有功(平)
	case REQ_AP4:		Rx_DD(4);  return;//正向有功(谷)
		
	case REQ_AR:		Rx_DD(5); return;//反向有功
	case REQ_AR0:		Rx_DD(5); return;//反向有功(总)
	case REQ_AR1:		Rx_DD(6); return;//反向有功(尖)
	case REQ_AR2:		Rx_DD(7); return;//反向有功(峰)
	case REQ_AR3:		Rx_DD(8); return;//反向有功(平)
	case REQ_AR4:		Rx_DD(9); return;//反向有功(谷)
		
	case REQ_RP:		Rx_DD(10);  return;//正向无功
	case REQ_RP0:		Rx_DD(10);  return;//正向无功(总)
	case REQ_RP1:		Rx_DD(11);  return;//正向无功(尖)
	case REQ_RP2:		Rx_DD(12);  return;//正向无功(峰)
	case REQ_RP3:		Rx_DD(13);  return;//正向无功(平)
	case REQ_RP4:		Rx_DD(14);  return;//正向无功(谷)
		
	case REQ_RR:		Rx_DD(15);  return;//反向无功
	case REQ_RR0:		Rx_DD(15);  return;//反向无功(总)
	case REQ_RR1:		Rx_DD(16);  return;//反向无功(尖)
	case REQ_RR2:		Rx_DD(17);  return;//反向无功(峰)
	case REQ_RR3:		Rx_DD(18);  return;//反向无功(平)
	case REQ_RR4:		Rx_DD(19);  return;//反向无功(谷)
		
	case REQ_R1:		Rx_DD(20);  return;//一象限无功
	case REQ_R2:		Rx_DD(25);  return;//二象限无功
	case REQ_R3:		Rx_DD(30);  return;//三象限无功
	case REQ_R4:		Rx_DD(35);  return;//四象限无功
	case REQ_TONGSDD:	Rx_DD(52);	return;
	case REQ_TIESDD:	Rx_DD(53);	return;
	case REQ_A_AP	:	Rx_DD(40);	return;
	case REQ_A_AR	:	Rx_DD(43);	return;
	case REQ_A_RP	:	Rx_DD(46);	return;
	case REQ_A_RR	:	Rx_DD(49);	return;
	case REQ_B_AP	:	Rx_DD(41);	return;
	case REQ_B_AR	:	Rx_DD(44);	return;
	case REQ_B_RP	:	Rx_DD(47);	return;
	case REQ_B_RR	:	Rx_DD(50);	return;
	case REQ_C_AP	:	Rx_DD(42);	return;
	case REQ_C_AR	:	Rx_DD(45);	return;
	case REQ_C_RP	:	Rx_DD(48);	return;
	case REQ_C_RR	:	Rx_DD(51);	return;

	case REQ_VT:		Rx_VCV(0);  return;//电压
	case REQ_VTA:		Rx_VCV(0);  return;//A电压
	case REQ_VTB:		Rx_VCV(1);  return;//B电压
	case REQ_VTC:		Rx_VCV(2);  return;//C电压
		
	case REQ_CT:		Rx_VCI(3);  return;//电流
	case REQ_CTA:		Rx_VCI(3);  return;//A电流
	case REQ_CTB:		Rx_VCI(4);  return;//B电流
	case REQ_CTC:		Rx_VCI(5);  return;//C电流
		
	case REQ_PA:		Rx_PA(6);  return;//有功功率
	case REQ_PA0:		Rx_PA(6);  return;//总有功功率
	case REQ_PAA:		Rx_PA(7);  return;//A有功功率
	case REQ_PAB:		Rx_PA(8);  return;//B有功功率
	case REQ_PAC:		Rx_PA(9);  return;//C有功功率
		
	case REQ_PR:		Rx_PA(10);  return;//无功功率
	case REQ_PR0:		Rx_PA(10);  return;//总无功功率
	case REQ_PRA:		Rx_PA(11);  return;//A无功功率
	case REQ_PRB:		Rx_PA(12);  return;//B无功功率
	case REQ_PRC:		Rx_PA(13);  return;//C无功功率
		
	case REQ_PE:		Rx_PE(14);  return;//功率因数
	case REQ_PE0:		Rx_PE(14);  return;//总功率因数
	case REQ_PEA:		Rx_PE(15);  return;//A功率因数
	case REQ_PEB:		Rx_PE(16);  return;//B功率因数
	case REQ_PEC:		Rx_PE(17);  return;//C功率因数

	case REQ_SPALL:		Rx_PA(25);	return;	//视在功率
	case REQ_I0	:		Rx_VCI(18);	return;	//零线电流
	case REQ_FREQ:		Rx_VCV(29);  return; //频率
	case REQ_VIANGLE:	Rx_VCV(19);  return; //相位角
	case REQ_PAYLASTMONRY:	Rx_Pre(4,1); return; //剩余金额			
	case REQ_PAYOVERMONRY:	Rx_Pre(6,1); return; //透支金额
	case REQ_XLAP:	    Rx_XL(0);   return;//正向有功需量及发生时间
	case REQ_XLAR:	    Rx_XL(5);   return;//反向有功需量及发生时间    
	case REQ_XLRP:	    Rx_XL(10);   return;//组合无功1需量及发生时间 
	case REQ_XLRR:	    Rx_XL(15);   return;//组合无功2需量及发生时间   
//	case REQ_XLR1:	    Rx_XL(20);   return;//一象限无功需量及发生时间     
//	case REQ_XLR2:	    Rx_XL(25);   return;//二象限无功需量及发生时间     
//	case REQ_XLR3:	    Rx_XL(30);   return;//三象限无功需量及发生时间       
//	case REQ_XLR4:	    Rx_XL(35);   return;//四象限无功需量及发生时间    
	case REQ_DXTIMEA:	Rx_DXTime2(1);	return;	//接收断相时间	
	case REQ_DXTIMEB:	Rx_DXTime2(2);	return;	//接收断相时间	
	case REQ_DXTIMEC:	Rx_DXTime2(3);	return;	//接收断相时间	

	case REQ_DXCOUNTA:	Rx_DXCount2(1);	return;	//接收断相次数	
	case REQ_DXCOUNTB:	Rx_DXCount2(2);	return;	//接收断相次数	
	case REQ_DXCOUNTC:	Rx_DXCount2(3);	return;	//接收断相次数	

	case REQ_SYTIMEA:	Rx_SYTime2(1);	return;	//接收失压时间	
	case REQ_SYTIMEB:	Rx_SYTime2(2);	return;	//接收失压时间	
	case REQ_SYTIMEC:	Rx_SYTime2(3);	return;	//接收失压时间	

	case REQ_SYCOUNTA:	Rx_SYCount2(1);	return;	//接收失压次数	
	case REQ_SYCOUNTB:	Rx_SYCount2(2);	return;	//接收失压次数	
	case REQ_SYCOUNTC:	Rx_SYCount2(3);	return;	//接收失压次数		

	case REQ_SLINFOA:
	case REQ_SLINFOB:	
	case REQ_SLINFOC:	Rx_SLInfo(HLBYTE(dwDataType));	return;	//接收失流信息

	case REQ_DXCOUNT:	Rx_DXCount();	return;	//接收断相次数	
	case REQ_DXAINFO:
	case REQ_DXBINFO:
	case REQ_DXCINFO:   Rx_DxInfo(LHBYTE(dwDataType));	return;//接收断相信息
	case REQ_DXINFOAS:	
	case REQ_DXINFOBS:	
	case REQ_DXINFOCS:  Rx_DxInfoS(HLBYTE(dwDataType));	return;//接收断相信息
	case REQ_DXINFOAE:	
	case REQ_DXINFOBE:	
	case REQ_DXINFOCE:   Rx_DxInfoE(HLBYTE(dwDataType));	return;//接收断相信息 断相结束时刻
	case REQ_SYCOUNT:	Rx_SYCount2(0);	return;	//接收失压总次数

	case REQ_PROTIME	: Rx_ProTime();		return;	//最近一次编程时间
	case REQ_XLCLRTIME	: Rx_XLXlrTm();		return; //最大需量清0时间
	case REQ_PRONUM		: Rx_ProNum();		return;	//最近一次编程次数
	case REQ_CLRXLNUM	: Rx_ClrXLNum();	return;	//最大需量量清零次数
	case REQ_BATTIME	: Rx_BatTime();		return;	//电池工作时间
		
	case REQ_TMPRONUM	: Rx_TmProNum();	return;	//最近一次时段表编程次数
	case REQ_TMPROTIME	: Rx_TmProTime();	return;	//最近一次时段表编程时间
	case REQ_LASTMFREC	: Rx_LASTMFREC();	return;	//最近一次磁场干扰记录 
		
	case REQ_CLR_NUM	: Rx_ClrNum();		return;	//清零次数
	case REQ_CLRETNUM	: Rx_ClrETNum();	return;	//事件清零次数
	case REQ_CORTTMNUM	: Rx_CortTMNum();	return;	//校时次数
	case REQ_CLR_TIME	: Rx_ClrTime();		return; //电表清零时间
	case REQ_CLRETTIME	: Rx_ClrETTime();	return; //电表事件清零时间
	case REQ_CORTTMTIME	: Rx_CortTMTime();	return;	//电表最近校时时间

	case REQ_CONSTANTA  : Rx_Constant(0);	return; //有功常数
	case REQ_CONSTANTR  : Rx_Constant(1);	return; //无功常数
	case REQ_TIMESEG:	  Rx_TimeSeg();		return;
	case REQ_DXINFOA	: 
	case REQ_DXINFOB	: 
	case REQ_DXINFOC	: Rx_DxInfoAll(HLBYTE(dwDataType));	return;
	case REQ_HGQBB_CUR  : Rx_HGQBB(0);     return;
	case REQ_HGQBB_VOL  : Rx_HGQBB(1);     return;

    case REQ_LASTOPENNUM: Rx_Open(0);       return;
	case REQ_LASTOPENTM:  Rx_Open(1);       return;
	case REQ_LASTOPENNUM1:Rx_OpenBox(0);    return;
	case REQ_LASTOPENTM1: Rx_OpenBox(1);    return;
	case REQ_LOSTPWNUM  : Rx_LostPW(0);     return;
	case REQ_LOSTPWTIME : Rx_LostPW(1);     return;
//北京扩展
	case REQ_SYINFOA	: Rx_SYTM(1);		return;
	case REQ_SYINFOB	: Rx_SYTM(2);		return;
	case REQ_SYINFOC	: Rx_SYTM(3);		return;	
	case REQ_SL_A		: Rx_SLCount(1);	return;	//A失流次数
	case REQ_SL_B		: Rx_SLCount(2);	return;	//B失流次数
	case REQ_SL_C		: Rx_SLCount(3);	return;	//C失流次数
	case REQ_CL_A		: Rx_CLCount(1);	return;	//A潮流反向次数
	case REQ_CL_B		: Rx_CLCount(2);	return;	//B潮流反向次数
	case REQ_CL_C		: Rx_CLCount(3);	return;	//C潮流反向次数	
	case REQ_SL_ATIME	: Rx_SLTime(1);		return;	//A失流累计时间
	case REQ_SL_BTIME	: Rx_SLTime(2);		return;	//B失流累计时间
	case REQ_SL_CTIME	: Rx_SLTime(3);		return;	//C失流累计时间
	case REQ_CL_ATIME	: Rx_CLTime(1);		return;	//A潮流反向累计时间
	case REQ_CL_BTIME	: Rx_CLTime(2);		return;	//B潮流反向累计时间
	case REQ_CL_CTIME	: Rx_CLTime(3);		return;	//C潮流反向累计时间

	case REQ_GY_ACOUNT:
	case REQ_GY_BCOUNT:
	case REQ_GY_CCOUNT: Rx_GYCount(HLBYTE(dwDataType));	break;//过压次数

//.	case REQ_POWEROFFCONUT: Rx_MeterPowOFFCount();return;//电能表掉电总次数
//	case REQ_SYCOUNT:   Rx_SYCount();       return; //失压总次数
	case REQ_SYTIME:    Rx_SYTime();        return; //失压总时间
	case REQ_DLCOUNTA:  Rx_DLCount(1);     return; //接收断流次数
	case REQ_DLCOUNTB:  Rx_DLCount(2);     return;
	case REQ_DLCOUNTC:  Rx_DLCount(3);     return;
	}
	//日冻结数据单独处理 zhj 2014.5.21
	switch((dwDataType&0xFFFFFF00)+1)
	{
	case REQ_DAY_TM:	Rx_DayTM();						return;//上一次日冻结时间
	case REQ_DAY_AP:	Rx_DayDD(0,(dwDataType&0xff));	return;//上1次日冻结正向有功
	case REQ_DAY_AR:	Rx_DayDD(5,(dwDataType&0xff));	return;//上1次日冻结反向有功
	case REQ_DAY_RP:	Rx_DayDD(10,(dwDataType&0xff));	return;//上1次日冻结组合无功1
	case REQ_DAY_RR:	Rx_DayDD(15,(dwDataType&0xff));	return;//上1次日冻结组合无功2
 	case REQ_DAY_R1:	Rx_DayDD(20,(dwDataType&0x0f));	return;//上1次日冻结1无功
 	case REQ_DAY_R2:	Rx_DayDD(25,(dwDataType&0x0f));	return;//上1次日冻结2无功
 	case REQ_DAY_R3:	Rx_DayDD(30,(dwDataType&0x0f));	return;//上1次日冻结3无功
 	case REQ_DAY_R4:	Rx_DayDD(35,(dwDataType&0x0f));	return;//上1次日冻结4无功
// 	case REQ_DAY_XLAP:	Rx_DayXL(0,(dwDataType&0x0f));	return;//上1次日冻结正有需量
// 	case REQ_DAY_XLRP:	Rx_DayXL(5,(dwDataType&0x0f));	return;//上1次日冻结反有需量
	}
}

void Rx_DayTM(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
TTime Time,Time2;
BYTE byDays;
DWORD dwTime,dwTime2;

    memset(&Time,0,sizeof(TTime));
    Time.Min	= Bcd2Bin((BYTE)(pBuf[0]-0x33));
	Time.Hour	= Bcd2Bin((BYTE)(pBuf[1]-0x33));
	Time.Day	= Bcd2Bin((BYTE)(pBuf[2]-0x33));
	Time.Mon	= Bcd2Bin((BYTE)(pBuf[3]-0x33));
	Time.wYear	= Bcd2Bin((BYTE)(pBuf[4]-0x33))+2000;
	if(gSysCfg.byFrzDelay)
	{
		if(!TimeIsValid(&Time))
		{//冻结时间无效，直接进入下一天
			SetRxFrzFlag(GetMP());
		  return;
		}
	}
	dwTime2		= Time2Sec(&Time)/60;
	dwTime2		= ((dwTime2+1439)/1440)*1440*60;
	//时间相同则补抄
	byDays		= (BYTE)(GetBCFrzDays()-1);
	dwTime		= (indw(MREG_Y2KSECS)/86400)*86400-byDays*86400;
	Sec2Time(dwTime,&Time2);
	if(gSysCfg.byFrzDelay)
	{
		if(dwTime != dwTime2)
		{
			if(byDays)
			{
				SetRxFrzFlag(GetMP());			
			}
			return;	
		}
	}
	//补抄历史数据
	SetSFlag(MSF_DAY_AP,0);
	SetSFlag(MSF_DAY_AR,0);
	if(IsMutiMeter(GetMP()))
	{
		SetSFlag(MSF_DAY_RP,0);
		SetSFlag(MSF_DAY_RR,0);	
		SetSFlag(MSF_DAY_R1,0);	
		SetSFlag(MSF_DAY_R2,0);	
		SetSFlag(MSF_DAY_R3,0);	
		SetSFlag(MSF_DAY_R4,0);	
	}
}

void Rx_OpenBox(BYTE byNo)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1),byI;
TTime Time,ETime;
DWORD dwTmp,dwOldTmp,Array[15],Data[3];//,dwData[6];
WORD wMPNo=GetMP();

    if(byNo == 0)
	{
		dwTmp = DWBcd2Bin(MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
      	p->dwOpenNum1 = dwTmp; //zhj2014.8.18
#if(MD_CSG2015 && (CSG_PROVINCE == _CGS_GUANGXI_))
	/*	if(mpReadOpenNum(wMPNo,0,&dwOldTmp))
		{
			if(dwOldTmp != dwTmp)
				SetFlag(MSFTMP_OPENTM1);
		}*/
//		Data[0] = dwTmp;
//		WriteOpen(0,BIT0,Data,Array);
#endif
		SetFlag(MSFTMP_OPENTM1);
		return;
	}
	if(byNo == 1)
	{
		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7F));
		Time.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7F));
		Time.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3F));
		Time.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3F));
		Time.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1F));
		Time.wYear= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000);
        pBuf += 6;
		Data[0]	 = p->dwOpenNum1;

//		if(TimeIsValid(&Time))
			//dwData[0] = 
			Data[1] = Time2Sec(&Time);
//		else
//			byFlag |= BIT0;		
		ETime.wMSec = 0;
		ETime.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7F));
		ETime.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7F));
		ETime.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3F));
		ETime.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3F));
		ETime.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1F));
		ETime.wYear= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000);
		pBuf += 6;
//		if(TimeIsValid(&ETime))
			//dwData[1] = 
			Data[2] = Time2Sec(&ETime);
//		else
//			byFlag |= BIT1;
//		if(!(byFlag&BIT1))
//		{
  			for(byI=0;byI<12;byI++)
			{
				Array[byI] = 10*DWBcd2Bin(MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
				pBuf += 4;
			}
/*			dwData[2] = (DWORD)(Array[6]-Array[0]);
			dwData[3] = (DWORD)(Array[7]-Array[1]);
			dwData[4] = (DWORD)((Array[8]+Array[11])-(Array[2]+Array[5]));
			dwData[5] = (DWORD)((Array[9]+Array[10])-(Array[3]+Array[4]));*/
		//该数据无上行要求,不写库 直接生成事件
			WriteOpen(0,BIT1,Data,Array);
//		}
#if(MD_CSG2015)
//		if(!(byFlag&BIT0))
//			mpCSGWriteERD3(0x11,wMPNo,dwData);
#endif			
	}
}

void Rx_Open(BYTE byNo)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1),byLen=0,byI,byFlag=0;
TTime Time,ETime;
DWORD dwTmp,dwOldTmp,Array[17],Data[3];//,dwData[6];
WORD wMPNo=GetMP();

    if(byNo == 0)
	{
		dwTmp = DWBcd2Bin(MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
        p->dwOpenNum = dwTmp; //zhj2014.8.18
#if(MD_CSG2015&& (CSG_PROVINCE == _CGS_GUANGXI_))
	/*	if(mpReadOpenNum(wMPNo,1,&dwOldTmp))
		{
			if(dwOldTmp != dwTmp)
				SetFlag(MSFTMP_OPENTM);
		}*/
//		Data[0] = dwTmp;
//		WriteOpen(1,BIT0,Data,Array);
#endif
		SetFlag(MSFTMP_OPENTM);
		return;
	}
	if(byNo == 1)
	{
		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7F));
		Time.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7F));
		Time.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3F));
		Time.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3F));
		Time.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1F));
		Time.wYear= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000);
        pBuf += 6;
		Data[0]  = p->dwOpenNum;
//		Trace("表盖起:%d-%d-%d %d:%d:%d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
//		dwData[0] = Data[1] = Time2Sec(&Time);
		
//		if(TimeIsValid(&Time))
//			dwData[0] = 
			Data[1] = Time2Sec(&Time);
//		else
//			byFlag |= BIT0;

		ETime.wMSec = 0;
		ETime.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7F));
		ETime.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7F));
		ETime.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3F));
		ETime.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3F));
		ETime.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1F));
		ETime.wYear= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000);
		pBuf += 6;
//		Trace("表盖终:%d-%d-%d %d:%d:%d",ETime.wYear,ETime.Mon,ETime.Day,ETime.Hour,ETime.Min,ETime.Sec);
//		if(TimeIsValid(&ETime))
//			dwData[1] = 
			Data[2] = Time2Sec(&ETime);
//		else
//			byFlag |= BIT1;
		//开表盖前正向有功总电能

//		if(!(byFlag&BIT1))
//		{//结束时间有效
  			for(byI=0;byI<12;byI++)
			{
				Array[byLen] = 10*DWBcd2Bin(MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
				pBuf += 4;
				byLen++;
			}
//			dwData[2] = (DWORD)(Array[6]-Array[0]);
//			dwData[3] = (DWORD)(Array[7]-Array[1]);
//			dwData[4] = (DWORD)((Array[8]+Array[11])-(Array[2]+Array[5]));
//			dwData[5] = (DWORD)((Array[9]+Array[10])-(Array[3]+Array[4]));
		//该数据无上行要求,不写库 直接生成事件
			WriteOpen(1,BIT1,Data,Array);
		//	待写
//		}
#if(MD_CSG2015)
//		if(!(byFlag&BIT0))//开始时间有效
//			mpCSGWriteERD3(0x12,wMPNo,dwData);
#endif
	}
}

void Rx_Time(void)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp,dwCount;
TPort *pPort=(TPort *)GethPort();

	p->Time.Hour= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	p->Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	p->Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	if(!TimeIsValid(&p->Time))
		return;
	dwTmp	= Time2Sec(&p->Time);
	WriteOther(6,dwTmp);
	SetFlag(MSFTMP_AUTODAY);
#if(MD_GB2008)	
	SetFlag(MSFTMP_AUTODAY2);
	SetFlag(MSFTMP_AUTODAY3);
#endif
	if(p->dwOldReCjTime	!= MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,0))
		return;
	//即将过日，为防止出错，23.55 到0点这段时间不抄
	if(((p->Time.Hour >= 23)&&(p->Time.Min > 55))
		||((p->Time.Hour == 0)&&(p->Time.Min == 0)))
		return;
	if((gSysTime.Hour >= 23)&&(gSysTime.Min > 58))
		return;
	if(!mpDayFrzReqOver(pPort->byPhyNo,GetMP(),&dwTmp,&dwCount))
	{
		SetSFlag(MSF_DAY_TM,0);
	}
}

void Rx_Date(void)
{//日期
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);

	p->Time.wYear	= 2000+Bcd2Bin((BYTE)(pBuf[3]-0x33));
	p->Time.Mon		= Bcd2Bin((BYTE)(pBuf[2]-0x33));
	p->Time.Day		= Bcd2Bin((BYTE)(pBuf[1]-0x33));
	SetFlag(MSFTMP_TIME);
}

void Rx_AutoDay(void)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
	
	//将BCD转化为二进制
	p->wAutoDay	= MW(Bcd2Bin((BYTE)(pBuf[1]-0x33)),Bcd2Bin((BYTE)(pBuf[0]-0x33)));
	WriteMeterCfg(0,p->wAutoDay);	
	if(gSysCfg.byFrzDelay)
	{
		if(p->Time.wYear != gSysTime.wYear)
			return;
		if(p->Time.Mon != gSysTime.Mon)
			return;
	}
	else if(p->dwMonInitTime == gSysTime.Mon) 
		return;
	//设置冻结数据标识
	if(!mpIsMFrzReqOver(GetMP()))
	{		
		SetMonFlag();		
	}
	else
		p->dwMonInitTime = gSysTime.Mon;
}

void Rx_AutoDayEx(BYTE byFlag)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
WORD wAutoDay = 0;	
	//将BCD转化为二进制
	wAutoDay = MW(Bcd2Bin((BYTE)(pBuf[1]-0x33)),Bcd2Bin((BYTE)(pBuf[0]-0x33)));
	WriteMeterCfg(byFlag+11,wAutoDay);
}

void Rx_MonDD(BYTE byStartNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-4)/4);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwDD;
long lTmp;
BOOL bSign;

	Sub33(pBuf,pRxFm->byDataLen);
	if (byDataNum > 5)
		byDataNum = 5;
	
	for (byNo=0;byNo<byDataNum;byNo++)
	{
		dwDD = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
		bSign = FALSE;
		if ((byStartNo==10) || (byStartNo==15))
		{
			if (pBuf[3]&BIT7)
				bSign = TRUE;
		}
		if (bSign)
		{
			dwDD = MDW((BYTE)(pBuf[3]&0x7F),pBuf[2],pBuf[1],pBuf[0]);
			dwDD = DWBcd2Bin(dwDD);
			lTmp = (long)(0 - dwDD);
			lTmp *= 10;
			dwDD = (DWORD)lTmp;
		}
		else
		{
			dwDD = DWBcd2Bin(dwDD);
			dwDD *= 10;
		}

		WriteMonDD((BYTE)(byStartNo+byNo),dwDD);
		pBuf += 4;
	}
}

void Rx_MonXL(WORD wNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-4)/8);
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo;
TXL XL;
	
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
        XL.Time.wYear= Bcd2Bin((BYTE)(pBuf[7]-0x33))+2000;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[6]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[5]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[4]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		XL.dwValue=DWBcd2Bin(MDW(0,(BYTE)((pBuf[2]-0x33)),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
		
		WriteMonXL((byNo+wNo),&XL);	
		//指向下一数据块
		pBuf += 8;
	}
}

void Rx_DayDD(BYTE byStartNo,DWORD dwSeq)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-4)/4);//减数据标识
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwDD[5];
BOOL bSign;
long lTmp;

	Sub33(pBuf,pRxFm->byDataLen);
	if (byDataNum > 5)
		byDataNum = 5;
	
	for (byNo=0;byNo<byDataNum;byNo++)
	{
		dwDD[byNo] = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
		bSign = FALSE;
		if ((byStartNo==10) || (byStartNo==15))
		{
			if (pBuf[3]&BIT7)
				bSign = TRUE;
		}
		if (bSign)
		{
			dwDD[byNo] = MDW((BYTE)(pBuf[3]&0x7F),pBuf[2],pBuf[1],pBuf[0]);
			dwDD[byNo] = DWBcd2Bin(dwDD[byNo]);
			lTmp = (long)(0 - dwDD[byNo]);
			lTmp *= 10;
			dwDD[byNo] = (DWORD)lTmp;
		}
		else
		{
			dwDD[byNo] = DWBcd2Bin(dwDD[byNo]);
			dwDD[byNo] *= 10;
		}
		WriteDayDD((BYTE)dwSeq,(DWORD)(byStartNo+byNo),dwDD[byNo]);
		pBuf += 4;
	}
}

void Rx_MetStatus0(BYTE byNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
WORD wTmp;
DWORD dwOldTmp;

	wTmp	= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	WriteOther(10+byNo-1,wTmp);
	if((byNo>=4)&&(byNo<=6))
	{
		if(mpReadOther(GetMP(),10+byNo,&dwOldTmp))
		{
			if((WORD)dwOldTmp != wTmp)
			{
				if((dwOldTmp&BIT0)&&((wTmp&BIT0) == 0))
				{
					SetFlag(MSFTMP_SYINFOA+byNo-4);//发生恢复
				}
				if((dwOldTmp&BIT3)&&((wTmp&BIT3) == 0))
					SetFlag(MSFTMP_SLINFOA+byNo-4);//发生恢复
				if((dwOldTmp&BIT7)&&(!(wTmp&BIT7)))
				{
					SetFlag(MSFTMP_DXINFOA+byNo-4);//发生恢复
				}		
			}
		}
	}
}

void Rx_MetStatus(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
WORD wTmp;
DWORD dwOldTmp;
BYTE byNo,byI;

	ClearSFlag(MSF_STSMET0,0);
	ClearSFlag(MSF_STSMET3,0);
	ClearSFlag(MSF_STSMET4,0);
	ClearSFlag(MSF_STSMET5,0);
	ClearSFlag(MSF_STSMET6,0);
	for(byNo=0;byNo<7;byNo++)
	{
		wTmp	= MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		if((byNo>=3)&&(byNo<=6))
		{
			if(mpReadOther(GetMP(),10+byNo,&dwOldTmp))
			{
				if((WORD)dwOldTmp != wTmp)
				{
					if(byNo == 6)
					{
//						if((dwOldTmp&BIT9)&&((wTmp&BIT9) == 0))
//							SetFlag(MSFTMP_OPENTM);//表盖恢复
//						if((dwOldTmp&BIT10)&&((wTmp&BIT10) == 0))
//							SetFlag(MSFTMP_OPENTM1);//钮盖恢复
					}
					else
					{
						if((dwOldTmp&BIT0)&&((wTmp&BIT0) == 0))
							SetFlag(MSFTMP_SYINFOA+byNo-3);//失压恢复
						if((dwOldTmp&BIT3)&&((wTmp&BIT3) == 0))
							SetFlag(MSFTMP_SLINFOA+byNo-3);//失流恢复
						if((dwOldTmp&BIT7)&&(!(wTmp&BIT7)))
						{
//							Trace("状态字%c相标志有效",byNo+62);
							SetFlag(MSFTMP_DXINFOA+byNo-3);//断相恢复
						}
					}		
				}
			}
		}
		WriteOther(10+byNo,wTmp);
		pBuf += 2;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DD
//	函数功能 : 新645电度数据接收处理
//	处理过程 : 
//	备    注 : 2位小数点(0.01kWh)
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo  电度数据起始点号
///////////////////////////////////////////////////////////////
void Rx_DD(WORD wNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-4)/4);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwDD;
long lTmp;
BOOL bSign;

	Sub33(pBuf,pRxFm->byDataLen);
	if (byDataNum > 5)
		byDataNum = 5;
	
	for (byNo=0;byNo<byDataNum;byNo++)
	{
		dwDD = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
		bSign = FALSE;
		if ((wNo==10) || (wNo==15))
		{
			if (pBuf[3]&BIT7)
				bSign = TRUE;
		}
		if (bSign)
		{
			dwDD = MDW((BYTE)(pBuf[3]&0x7F),pBuf[2],pBuf[1],pBuf[0]);
			dwDD = DWBcd2Bin(dwDD);
			lTmp = (long)(0 - dwDD);
			lTmp *= 10;
			dwDD = (DWORD)lTmp;
		}
		else
		{
			dwDD = DWBcd2Bin(dwDD);
			dwDD *= 10;
		}
		WriteDD(byNo+wNo,dwDD);
		pBuf += 4;
	}
}

void Rx_Pre(WORD wNo,BYTE byMaxNum)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-4)/4);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwDD;

	for(byNo=0;(byNo<byDataNum)&&(byNo<byMaxNum);byNo++)
	{
		//将BCD转化为二进制
		dwDD = MDW((BYTE)((pBuf[3]-0x33)),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwDD = DWBcd2Bin(dwDD)*10;
		//保存电度
		WritePre(byNo+wNo,dwDD);
		//指向下一数据块
		pBuf += 4;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_VCV 
//	函数功能 : 新645规约电压接收处理
//	处理过程 : 
//	备    注 : 电压(0.1V)
//	作    者 : 蒋剑跃
//	时    间 : 2009年1月17日
//	返 回 值 : void
//	参数说明 : WORD wNo 
///////////////////////////////////////////////////////////////
void Rx_VCV(WORD wNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-4)/2);
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wVCV;

	for(byNo=0;(byNo<byDataNum)&&(byNo<3);byNo++)
	{//将BCD转化为二进制
		wVCV = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		if( wVCV!= 0xFFFF )
		{
			wVCV = WBcd2Bin(wVCV)*10;
		    //保存电压
			WriteYC(byNo+wNo,wVCV);
		    //指向下一数据块
			if(wNo == 19)//台体测试同时判断电压与电流相角，而07规约只有电压与电流之间相角
				WriteYC(byNo+wNo+3,wVCV);
		}
		pBuf += 2;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_VCI 
//	函数功能 : 新645规约电流接收处理
//	处理过程 : 
//	备    注 : 电流(0.001A)
//	作    者 : 蒋剑跃
//	时    间 : 2009年1月17日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_VCI(WORD wNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byNo,byDataNum = (BYTE)((pRxFm->byDataLen-4)/3);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwVCI;
	
	for(byNo=0;(byNo<byDataNum)&&(byNo<3);byNo++)
	{
		//将BCD转化为二进制
		dwVCI = MDW(0,(BYTE)((pBuf[2]-0x33)&0x7f),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		if( dwVCI!=0x007FFFFF )
		{
			dwVCI = DWBcd2Bin(dwVCI);
			//.Trace("dwVCI=%d",pBuf[2]);
			if(((BYTE)(pBuf[2]-0x33)&0x80)==0x80)		//取符号	
				//保存电流
				WriteYC(byNo+wNo,(long)(0-dwVCI));
			else
				WriteYC(byNo+wNo,dwVCI);
		}
		//指向下一数据块
		pBuf += 3;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PA
//	函数功能 : 新645规约有功功率接收处理
//	处理过程 : 
//	备    注 : 0.0001kW
//	作    者 : 蒋剑跃
//	时    间 : 2009年1月17日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_PA(WORD wNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-4)/3);
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwData;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		dwData		= MDW(0,(BYTE)((pBuf[2]-0x33)&0x7f),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		if( dwData!=0x007FFFFF )
		{
			dwData		= DWBcd2Bin(dwData);
			//保存功率
			if(((BYTE)(pBuf[2]-0x33)&0x80)==0x80)		//取符号
			{
				if(Var.AppCfg.byUserID == MAR_SHAN_DONG)
					WriteYC(byNo+wNo,dwData);
				else
					WriteYC(byNo+wNo,(long)(0-dwData));
			}
			else
				WriteYC(byNo+wNo,dwData);
		}
		//指向下一数据块
		pBuf += 3;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PE
//	函数功能 : 新645规约功率因素接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2009年1月17日
//	返 回 值 : void
//	参数说明 : WORD wNo
///////////////////////////////////////////////////////////////
void Rx_PE(WORD wNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-4)/2);
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wPEVal;
BYTE byNo;

	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//将BCD转化为二进制
		wPEVal = MW((BYTE)((pBuf[1]-0x33)&0x7f),(BYTE)(pBuf[0]-0x33));
		if( wPEVal!=0x7FFF )
		{
			wPEVal = WBcd2Bin(wPEVal)*10;
			//保存功率因素
			if(((BYTE)(pBuf[1]-0x33)&0x80)==0x80)		//取符号
				WriteYC(byNo+wNo,(long)(0-wPEVal));
			else
				WriteYC(byNo+wNo,wPEVal);
		}
		//指向下一数据块
		pBuf += 2;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_XL
//	函数功能 : 新645需量及发生时间数据接收处理
//	处理过程 : 
//	备    注 : 4位小数点(0.0001kW)
//	作    者 : 蒋剑跃
//	时    间 : 2009年1月17日
//	返 回 值 : void
//	参数说明 : WORD wNo  需量数据起始点号
//				TXL *pXL 需量值的指针
///////////////////////////////////////////////////////////////
void Rx_XL(WORD wNo)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-4)/8);
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo;
TXL XL;
	
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
        XL.Time.wYear= Bcd2Bin((BYTE)(pBuf[7]-0x33))+2000;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[6]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[5]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[4]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		XL.dwValue=DWBcd2Bin(MDW(0,(BYTE)((pBuf[2]-0x33)),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
		
		WriteXL((byNo+wNo),&XL);	
		//指向下一数据块
		pBuf += 8;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DXCount
//	函数功能 : 接收断相次数
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月25日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Rx_DXCount(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp[3],dwTmp2[3];
BYTE byDataNum = (BYTE)((pRxFm->byDataLen-4)/6);
BYTE byI;
	
	for(byI=0;(byI<byDataNum)&&(byI<3);byI++)
	{
		//断相次数
		dwTmp[byI]	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwTmp[byI]	= DWBcd2Bin(dwTmp[byI]);
		WriteDX(1+byI,dwTmp[byI]);
		pBuf	+= 3;

		//断相累计时间	
		dwTmp2[byI]	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwTmp2[byI]	= DWBcd2Bin(dwTmp2[byI]);
		WriteDX(5+byI,dwTmp2[byI]);
		pBuf	+= 3;

		//计算总
		if(byI == 2)
		{
			WriteDX(0,dwTmp[0]+dwTmp[1]+dwTmp[2]);
			WriteDX(4,dwTmp2[0]+dwTmp2[1]+dwTmp2[2]);
		}
	}
	SetFlag(MSFTMP_DXAINFO);
	SetFlag(MSFTMP_DXBINFO);
	SetFlag(MSFTMP_DXCINFO);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DXTime2
//	函数功能 : 接收断相时间 (645 2次备案)
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月25日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Rx_DXTime2(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	//断相次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteDX(4+byPhase,dwTmp);

	p->DxNum[byPhase+4]	= dwTmp;
	p->dwDxDataFlag	|= (1<<(byPhase+3));
	if((byPhase == 3)&&((p->dwDxDataFlag & 0x70) == 0x70))
	{
		WriteDX(4,p->DxNum[5]+p->DxNum[6]+p->DxNum[7]);	
	}	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DXCount2
//	函数功能 : 接收断相次数 (645 2次备案)
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月25日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Rx_DXCount2(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp,dwOldTmp;
	
	//断相次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	if(mpReadDx(GetMP(),byPhase,&dwOldTmp))
	{
		if(dwTmp != dwOldTmp)
		{
			p->bySySlDx |= BIT2;
			switch(byPhase) 
			{
			case 1:SetFlag(MSFTMP_DXINFOA);break;
			case 2:SetFlag(MSFTMP_DXINFOB);break;
			case 3:SetFlag(MSFTMP_DXINFOC);break;
			}
		}
	}
	else
	{
		p->bySySlDx &= (~BIT2);
	}
	WriteDX(byPhase,dwTmp);
	
	SetFlag(MSFTMP_DXTIMEA+byPhase-1);
	p->DxNum[byPhase]	= dwTmp;
	p->dwDxDataFlag		|= (1<<(byPhase-1));
	//计算总
	if((byPhase == 3)&&((p->dwDxDataFlag&0x07) == 7))
	{
		WriteDX(0,p->DxNum[1]+p->DxNum[2]+p->DxNum[3]);
	}
	if(byPhase == 1)
	{
		ClearSFlag(MSF_DXCOUNT,0);
/*		SetFlag(MSFTMP_DXTIMEA);
		SetFlag(MSFTMP_DXTIMEB);
		SetFlag(MSFTMP_DXTIMEC);
		
		SetFlag(MSFTMP_DXCOUNTB);
		SetFlag(MSFTMP_DXCOUNTC);
		
		SetFlag(MSFTMP_DXINFOA);
		SetFlag(MSFTMP_DXINFOB);
		SetFlag(MSFTMP_DXINFOC);
		SetFlag(MSFTMP_DXINFOAE);
		SetFlag(MSFTMP_DXINFOBE);
		SetFlag(MSFTMP_DXINFOCE);*/
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_SYTime2
//	函数功能 : 接收失压时间 (645 2次备案)
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2009年3月25日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Rx_SYTime2(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	//失压时间
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+1,dwTmp);
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
	WriteSYL(byPhase,dwTmp);
	p->SyNum[byPhase+4]	= dwTmp;
	p->dwSyDataFlag	|= (1<<(byPhase+3));
	if((byPhase == 3)&&((p->dwSyDataFlag & 0x70) == 0x70))
	{
		WriteSYL(18,p->SyNum[5]+p->SyNum[6]+p->SyNum[7]);
	}
#endif
}

void Rx_SLTime(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	//失流时间
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+7,dwTmp);
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
	WriteSYL(byPhase+7,dwTmp);
	p->SlNum[byPhase+4]	= dwTmp;
	p->dwSlDataFlag	|= (1<<(byPhase+3));
	if((byPhase == 3)&&((p->dwSlDataFlag & 0x70) == 0x70))
	{
		WriteSYL(23,p->SlNum[5]+p->SlNum[6]+p->SlNum[7]);
	}
#endif
}

void Rx_CLTime(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	//潮流反向时间
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+13,dwTmp);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_SYCount2
//	函数功能 : 接收失压次数 (645 2次备案)
//	处理过程 : 
//	备    注 : 
//	作    者 : zd
//	时    间 : 2014年3月6日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Rx_SYCount2(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp,dwOldTmp;
	
	//失压次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	if(mpReadAIEx(GetMP(),(byPhase-1)*2,&dwOldTmp))
	{
		if(dwOldTmp != dwTmp)
		{
			p->bySySlDx|=BIT0;
			switch(byPhase) 
			{
			case 1:  SetFlag(MSFTMP_SYINFOA);break;
			case 2:  SetFlag(MSFTMP_SYINFOB);break;
			case 3:  SetFlag(MSFTMP_SYINFOC);break;
			}
		}
		else p->bySySlDx &= ~BIT0;
	}
	else p->bySySlDx &= ~BIT0;
	WriteAIEx((byPhase-1)*2,dwTmp);
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
	WriteSYL(byPhase+14,dwTmp);
	p->SyNum[byPhase]	= dwTmp;
	p->dwSyDataFlag		|= (1<<(byPhase-1));
	//计算总
	if((byPhase == 3)&&((p->dwSyDataFlag&0x07) == 7))
	{
		WriteSYL(14,p->SyNum[1]+p->SyNum[2]+p->SyNum[3]);
	}
#endif
}

void Rx_GYCount(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	//失压次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteOther(byPhase+25,dwTmp);
}

void Rx_SLInfo(BYTE byPhase)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
TMWs645 *p=(TMWs645 *)GethApp();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo,byFlag = 0,byI;
TTime TimeS,TimeE;
DWORD dwStartDD[4]={0},dwStopDD[4]={0};
DWORD dwData[6] = {0},Array[23],dwVCI;
WORD wVCV;
#if(MD_CSG2015)
WORD wMPNo = GetMP();
#endif
	if(pRxFm->byDataLen < 179)
		return;
	for(byNo=0;byNo<179;byNo++)
		pBuf[byNo] -= 0x33;
	TimeS.wYear	= 2000+Bcd2Bin(pBuf[5]);
	TimeS.Mon	= Bcd2Bin(pBuf[4]);
	TimeS.Day	= Bcd2Bin(pBuf[3]);
	TimeS.Hour	= Bcd2Bin(pBuf[2]);
	TimeS.Min	= Bcd2Bin(pBuf[1]);
	TimeS.Sec	= Bcd2Bin(pBuf[0]);
	
	if(TimeIsValid(&TimeS))	
	{
		Array[0] = dwData[0]= Time2Sec(&TimeS);
		dwStartDD[0] = MDW(pBuf[9],pBuf[8],pBuf[7],pBuf[6]);
		dwStartDD[1] = MDW(pBuf[13],pBuf[12],pBuf[11],pBuf[10]);
		dwStartDD[2] = MDW(pBuf[17],pBuf[16],pBuf[15],pBuf[14]);
		dwStartDD[3] = MDW(pBuf[21],pBuf[20],pBuf[19],pBuf[18]);
		for(byNo=0;byNo<4;byNo++)
		{
			Array[1+byNo] = DWBcd2Bin(dwStartDD[byNo])*10;
		}//6
		for(byNo=0;byNo<3;byNo++)
		{
			//三相电压
			wVCV = MW((BYTE)(pBuf[39+byNo*29]),(BYTE)(pBuf[38+byNo*29]));
			wVCV = WBcd2Bin(wVCV)*10;
			Array[5+byNo] = wVCV;
			//三相电流
			dwVCI = MDW(0,(BYTE)(pBuf[42+byNo*29]&0x7f),(BYTE)(pBuf[41+byNo*29]),(BYTE)(pBuf[40+byNo*29]));
			dwVCI = DWBcd2Bin(dwVCI);
			if(((BYTE)(pBuf[42+byNo*29])&0x80)==0x80)		//取符号	
			//保存电流
				Array[8+byNo] = (long)(0-dwVCI);
			else
				Array[8+byNo] = dwVCI;
			//三相有功
			dwVCI	= MDW(0,(BYTE)((pBuf[45+byNo*29])&0x7f),(BYTE)(pBuf[44+byNo*29]),(BYTE)(pBuf[43+byNo*29]));
			dwVCI	= DWBcd2Bin(dwVCI)*10;			
			if(((BYTE)(pBuf[45+byNo*29])&0x80)==0x80)		//取符号	
				Array[11+byNo] = (long)(0-dwVCI);
			else
				Array[11+byNo] = dwVCI;
			Array[14] += Array[11+byNo];
			//三相无功
			dwVCI	= MDW(0,(BYTE)((pBuf[48+byNo*29])&0x7f),(BYTE)(pBuf[47+byNo*29]),(BYTE)(pBuf[46+byNo*29]));
			dwVCI	= DWBcd2Bin(dwVCI)*10;			
			if(((BYTE)(pBuf[48+byNo*29])&0x80)==0x80)		//取符号	
				Array[15+byNo] = (long)(0-dwVCI);
			else
				Array[15+byNo] = dwVCI;
			Array[18] += Array[15+byNo];
			//三相功率因数
			wVCV = MW((BYTE)((pBuf[50+byNo*29])&0x7f),(BYTE)(pBuf[49+byNo*29]));
			wVCV = WBcd2Bin(wVCV)*10;
			if(((BYTE)(pBuf[50+byNo*29])&0x80)==0x80)		//取符号
				Array[19+byNo] = (long)(0-wVCV);
			else
				Array[19+byNo] = wVCV;
			Array[22] += Array[19+byNo];
		}

	}
	else
		byFlag |= BIT0;

	pBuf	+= 109;
	TimeE.wYear	= 2000+Bcd2Bin(pBuf[5]);
	TimeE.Mon	= Bcd2Bin(pBuf[4]);
	TimeE.Day	= Bcd2Bin(pBuf[3]);
	TimeE.Hour	= Bcd2Bin(pBuf[2]);
	TimeE.Min	= Bcd2Bin(pBuf[1]);
	TimeE.Sec	= Bcd2Bin(pBuf[0]);
	if(TimeIsValid(&TimeE))	
	{
		dwData[1]	= Time2Sec(&TimeE);
		dwStopDD[0] = MDW(pBuf[9],pBuf[8],pBuf[7],pBuf[6]);
		dwStopDD[1] = MDW(pBuf[13],pBuf[12],pBuf[11],pBuf[10]);
		dwStopDD[2] = MDW(pBuf[17],pBuf[16],pBuf[15],pBuf[14]);
		dwStopDD[3] = MDW(pBuf[21],pBuf[20],pBuf[19],pBuf[18]);
	}
	else
		byFlag |= BIT1;
	if(!(byFlag&BIT1))
	{//结束时间有效
		for(byI=0;byI<4;byI++)
		{
			dwData[byI+2] = (DWORD)(DWBcd2Bin(dwStopDD[byI])-DWBcd2Bin(dwStartDD[byI]))*10;
			#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
			WriteSYL(byNo+10,dwData[byNo+2]);
			#endif
		}
	}
#if(MD_CSG2015)
	if(!(byFlag&BIT0))//开始时间有效
	{
#if(CSG_PROVINCE != _CGS_GUANGXI_)
//		if(p->bySySlDx&BIT1)
//			mpCSGWriteAlmARD2EX(wMPNo,byPhase+0x12,Array,1);
#endif
		mpCSGWriteERD3(byPhase+0x06,wMPNo,dwData);
	}
#endif
}

void Rx_SLCount(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp,dwOldTmp;
	
	//失流次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	if(mpReadAIEx(GetMP(),(byPhase-1)*2+6,&dwOldTmp))
	{
		if(dwOldTmp != dwTmp)
		{
			p->bySySlDx|=BIT1;
			switch(byPhase) 
			{
			case 1:  SetFlag(MSFTMP_SLINFOA);break;
			case 2:  SetFlag(MSFTMP_SLINFOB);break;
			case 3:  SetFlag(MSFTMP_SLINFOC);break;
			}
		}
		else
			p->bySySlDx &= ~BIT1;
	}
	else
		p->bySySlDx &= ~BIT1;
	WriteAIEx((byPhase-1)*2+6,dwTmp);
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
	WriteSYL(byPhase+19,dwTmp);
	p->SlNum[byPhase]	= dwTmp;
	p->dwSlDataFlag		|= (1<<(byPhase-1));
	//计算总
	if((byPhase == 3)&&((p->dwSlDataFlag&0x07) == 7))
	{
		WriteSYL(19,p->SlNum[1]+p->SlNum[2]+p->SlNum[3]);
	}
#endif
}

void Rx_CLCount(BYTE byPhase)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	//潮流反向次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+12,dwTmp);
}

void Rx_DxInfo(BYTE byPhase)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TTime Time;
DWORD dwTime,dwTmp;

	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)((pBuf[5]-0x33)))+2000);
	dwTime = Time2Sec(&Time);
	WriteDX(byPhase+8,dwTime);
	//计算总
	if(mpReadDx(GetMP(),8,&dwTmp))
	{
		if(dwTmp < dwTime)
			WriteDX(8,dwTime);
	}

	pBuf		+= 6;
	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));

	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	dwTime = Time2Sec(&Time);
	WriteDX(byPhase+12,dwTime);
	//计算总
	if(mpReadDx(GetMP(),12,&dwTmp))
	{
		if(dwTmp < dwTime)
			WriteDX(12,dwTime);
	}

}
void Rx_DxInfoS(BYTE byPhase)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TTime Time;
DWORD dwTime,dwTmp;

	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	dwTime		= Time2Sec(&Time);
	WriteDX(byPhase+8,dwTime);
	//计算总
	if(mpReadDx(GetMP(),8,&dwTmp))
	{
		if(dwTmp < dwTime)
			WriteDX(8,dwTime);
	}
}

void Rx_DxInfoE(BYTE byPhase)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TTime Time;
DWORD dwTime,dwTmp;

	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	dwTime = Time2Sec(&Time);
	WriteDX(byPhase+12,dwTime);
	//计算总
	if(mpReadDx(GetMP(),12,&dwTmp))
	{
		if(dwTmp < dwTime)
			WriteDX(12,dwTime);
	}
}

void Rx_ClrXLNum(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwCount;

	//将BCD转化为二进制
	dwCount	= MDW(0, (BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwCount	= DWBcd2Bin(dwCount);
	p->dwXLClrNum	= dwCount;
	WriteOther(3,p->dwXLClrNum);
	SetFlag(MSFTMP_XLCLRTM);
}

void Rx_XLXlrTm(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
//DWORD dwTime;
TTime Time;

	//将BCD转化为二进制
//	dwTime = MDW(Bcd2Bin((BYTE)(pBuf[4]-0x33)),Bcd2Bin((BYTE)(pBuf[3]-0x33)),Bcd2Bin((BYTE)(pBuf[2]-0x33)),Bcd2Bin((BYTE)(pBuf[1]-0x33)));
//	WriteOther(3,p->dwXLClrNum);
//	WriteOther(2,dwTime);
	Time.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear=(WORD)(Bcd2Bin((BYTE)((pBuf[5]-0x33))) + 2000);
	Time.wMSec= 0;
	if(TimeIsValid(&Time))
	{
		WriteOther(2,Time2Sec(&Time));
	}
}

void Rx_BatTime(void)
{//将BCD转化为二进制
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwTime;
		
	dwTime	= MDW((BYTE)(pBuf[3]-0x33),(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTime	= DWBcd2Bin(dwTime);	
	WriteOther(7,dwTime);
}

void Rx_Constant(BYTE byNo)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byNum=(BYTE)((pRxFm->byDataLen-4)/3);
DWORD dwDD;
	
	for(byI=0;((byI<2)&&(byI<byNum));byI++)
	{
		p->dwProgFlag	|= 1<<(byNo+4);
		//将BCD转化为二进制
		dwDD = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwDD = DWBcd2Bin(dwDD);
		WriteMeterCfg(1+byNo,dwDD);

		byNo++;
		pBuf	+= 3;
	}
}

void Rx_ProTime(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
TTime Time;
DWORD dwTSecs,dwRecSecs;
WORD wMPNo=GetMP();
BYTE byI,byJ;

	Time.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear= Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000;
	Time.wMSec= 0;
	dwRecSecs = Time2Sec(&Time);
	if(TimeIsValid(&Time))
	{
		p->dwProgFlag	|= BIT1;
		if(!mpReadOther(wMPNo,0,&dwTSecs))
		{
			WriteOther(0,dwRecSecs);
			return;
		}
		if ((dwTSecs != dwRecSecs)
			&&(0 == p->LastProgInfo.byIndex))
		{//没有别的电表在处理 可以进
			WriteOther(0,dwRecSecs);
			//记录时间！
			p->LastProgInfo.dwTime = dwRecSecs;
			pBuf += 10;
			for(byI = 0,byJ = 0; byI < 10; byI++,byJ+=4)
			{//拷贝编程数据集
				p->LastProgInfo.DISets[byI] = MDW(pBuf[byJ+3] - 0x33,pBuf[byJ+2] - 0x33,pBuf[byJ+1] - 0x33,pBuf[byJ] -0x33);
			}
			byI = 0;
			while((p->LastProgInfo.DISets[byI]!=0xFFFFFFFF)&&(byI < 10))
			{
				byI++;
				p->LastProgInfo.byIndex++;			//需要招的数据个数
			}
			p->LastProgInfo.byDICount = p->LastProgInfo.byIndex;
			//记录测量点
			p->LastProgInfo.wMPNo = wMPNo;
		}
		
	}
}
//招当前ERD1的事件内容
#define DI_SIZE							4
void RX_ProgRet(DWORD dwDataType)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(&pRxFm->byDataLen+1);
WORD wMPNo=GetMP();
BYTE byI,*pByte;

	if((p->LastProgInfo.byIndex == 0)
		&&(wMPNo != p->LastProgInfo.wMPNo))
	{//当前非测量点或并未抄读数据
		return;
	}
	if (p->LastProgInfo.byCurSize >= MAX_ERD1_BUF_SIZE)
	{//数据标志写满了
		mpCSGWriteERD1(&p->LastProgInfo);
		memset(&p->LastProgInfo,0,sizeof(TLastProgInfo));
		return;
	}
	if(p->LastProgInfo.DISets[p->LastProgInfo.byIndex -1] == dwDataType)
	{//说明是需要招的数据

		memcpy(p->LastProgInfo.buf+p->LastProgInfo.byCurSize,&dwDataType,sizeof(DWORD));
		pByte = p->LastProgInfo.buf+p->LastProgInfo.byCurSize+4;
		for (byI = 0; byI < pRxFm->byDataLen - DI_SIZE ; byI++)
		{//这里测试的时候注意是否需要逆序数据
			pByte[byI] = pBuf[byI+DI_SIZE] - 0x33;
		}
		p->LastProgInfo.byCurSize += pRxFm->byDataLen;
		p->LastProgInfo.byIndex -- ;
		if (0 == p->LastProgInfo.byIndex )
		{//数据已经全部抄读回来
			mpCSGWriteERD1(&p->LastProgInfo);
			memset(&p->LastProgInfo,0,sizeof(TLastProgInfo));
		}
	}
}

void Rx_NoEventInfo(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
DWORD Array[15]={0},Data[3]={0};

	switch(p->dwTxDI)
	{
	case REQ_LASTOPENTM1://开端钮盖
		Data[0] = p->dwOpenNum1;
		WriteOpen(0,BIT0,Data,Array);
		break;
	case REQ_LASTOPENTM://开表盖
		Data[0] = p->dwOpenNum;
		WriteOpen(1,BIT0,Data,Array);
		break;
	default:
		break;
	}
}

void Rx_ProNum(void)	
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
//WORD wCount;
DWORD dwCount=0;

	//将BCD转化为二进制
	dwCount = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwCount = DWBcd2Bin(dwCount);
//	ReadMPOther(GetMP(),10,BIT0,&dwCount);
	SetFKSFlag();
	p->dwProgNum	= dwCount;
	p->dwProgFlag	= BIT0;
	WriteOther(1,p->dwProgNum);
}

void Rx_TmProTime(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
//DWORD dwTime;
TTime Time;

	Time.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear= Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000;
	Time.wMSec= 0;
	if(TimeIsValid(&Time))
	{
		WriteOther(25,Time2Sec(&Time));
	}
}

void Rx_TmProNum(void)	
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
//WORD wCount;
DWORD dwCount=0;

	//将BCD转化为二进制
	dwCount = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwCount = DWBcd2Bin(dwCount);
//	ReadMPOther(GetMP(),10,BIT0,&dwCount);
	WriteOther(24,dwCount);
}

//电表清零次数
void Rx_ClrNum(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwCount=0;

	//将BCD转化为二进制
	dwCount = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwCount = DWBcd2Bin(dwCount);
	WriteOther(18,dwCount);
	SetFlag(MSFTMP_CLR_TIME);
}

//电表清零时间
void Rx_ClrTime(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TTime Time;

	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	WriteOther(17,Time2Sec(&Time));
}
//事件清零次数
void Rx_ClrETNum(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwCount=0;

	//将BCD转化为二进制
	dwCount = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwCount = DWBcd2Bin(dwCount);
	WriteOther(20,dwCount);
	SetFlag(MSFTMP_CLRETTIME);
}
//电表事件清零时间
void Rx_ClrETTime(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TTime Time;

	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	WriteOther(19,Time2Sec(&Time));
}

//校时次数
void Rx_CortTMNum(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwCount=0;

	//将BCD转化为二进制
	dwCount = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwCount = DWBcd2Bin(dwCount);
	WriteOther(22,dwCount);
	SetFlag(MSFTMP_CORTTMTIME);
}

//电表最近校时时间
void Rx_CortTMTime(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TTime Time;
	
	pBuf += 4;	//跳过操作者代码
	//校时前时间
	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	WriteOther(23,Time2Sec(&Time));
	pBuf += 6;	
	//校时后时间
	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	WriteOther(21,Time2Sec(&Time));
}

void Rx_TimeSeg(void)
{
TMWs645 *p=(TMWs645 *)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byI,byNum=(BYTE)((pRxFm->byDataLen-4)/3);
DWORD dwData,dwFlag,i;

	for(byI=0;((byI<8) && (byI<byNum));byI++)
	{
		p->dwProgFlag	|= 1<<(byI+6);
		dwData	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData	= DWBcd2Bin(dwData);
		p->Seg[byI] = dwData;	
		pBuf	+= 3;
	}
	//645_2007
	if (byNum < 8)
	{
		for(;byI<8;byI++)
		{
			p->dwProgFlag	|= 1<<(byI+6);
			p->Seg[byI] = 0;
		}
	}
	dwFlag	= (p->dwProgFlag>>6)&0xFF;
	if(dwFlag == 0xFF)
	{
		for(i=0;i<8;i++)
			WriteMeterCfg(i+3,p->Seg[i]);
	}
}

void SetMonFlag(void)
{
	SetFlag(MSFTMP_AP);
	SetFlag(MSFTMP_AR);
	if(IsMutiMeter(GetMP()))
	{
		SetFlag(MSFTMP_RP);
		SetFlag(MSFTMP_RR);
		SetFlag(MSFTMP_R1);
		SetFlag(MSFTMP_R2);
		SetFlag(MSFTMP_R3);
		SetFlag(MSFTMP_R4);
		SetFlag(MSFTMP_APR);
		SetFlag(MSFTMP_APXL);
		SetFlag(MSFTMP_ARXL);
	}
}

void Rx_DxInfoAll(BYTE byPhase)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo,byFlag=0;
TTime TimeS,TimeE;	
DWORD dwTime,dwTmp;
DWORD dwStartDD[4]={0},dwStopDD[4]={0};
DWORD dwData[6]={0};
#if(MD_CSG2015)
WORD wMPNo = GetMP();
TMWs645 *p=(TMWs645 *)GethApp();
#endif
DWORD dwDD,dwVCI;
WORD wVCV;
long Array[23];

	if(pRxFm->byDataLen < 195)
		return;
	for(byNo=0;byNo<195;byNo++)
		pBuf[byNo] -= 0x33;
	TimeS.wYear	= 2000+Bcd2Bin(pBuf[5]);
	TimeS.Mon	= Bcd2Bin(pBuf[4]);
	TimeS.Day	= Bcd2Bin(pBuf[3]);
	TimeS.Hour	= Bcd2Bin(pBuf[2]);
	TimeS.Min	= Bcd2Bin(pBuf[1]);
	TimeS.Sec	= Bcd2Bin(pBuf[0]);

	dwTime = Time2Sec(&TimeS);

	if(TimeIsValid(&TimeS))	
	{
		Array[0] = dwData[0]= Time2Sec(&TimeS);
		dwStartDD[0] = MDW(pBuf[9],pBuf[8],pBuf[7],pBuf[6]);
		dwStartDD[1] = MDW(pBuf[13],pBuf[12],pBuf[11],pBuf[10]);
		dwStartDD[2] = MDW(pBuf[17],pBuf[16],pBuf[15],pBuf[14]);
		dwStartDD[3] = MDW(pBuf[21],pBuf[20],pBuf[19],pBuf[18]);
		for(byNo=0;byNo<4;byNo++)
		{
			Array[1+byNo] = DWBcd2Bin(dwStartDD[byNo])*10;
		}//6
		for(byNo=0;byNo<3;byNo++)
		{
			//三相电压
			wVCV = MW((BYTE)(pBuf[39+byNo*29]),(BYTE)(pBuf[38+byNo*29]));
			wVCV = WBcd2Bin(wVCV)*10;
			Array[5+byNo] = wVCV;
			//三相电流
			dwVCI = MDW(0,(BYTE)(pBuf[42+byNo*29]&0x7f),(BYTE)(pBuf[41+byNo*29]),(BYTE)(pBuf[40+byNo*29]));
			dwVCI = DWBcd2Bin(dwVCI);
			if(((BYTE)(pBuf[42+byNo*29])&0x80)==0x80)		//取符号	
			//保存电流
				Array[8+byNo] = (long)(0-dwVCI);
			else
				Array[8+byNo] = dwVCI;
			//三相有功
			dwVCI	= MDW(0,(BYTE)((pBuf[45+byNo*29])&0x7f),(BYTE)(pBuf[44+byNo*29]),(BYTE)(pBuf[43+byNo*29]));
			dwVCI	= DWBcd2Bin(dwVCI)*10;			
			if(((BYTE)(pBuf[45+byNo*29])&0x80)==0x80)		//取符号	
				Array[11+byNo] = (long)(0-dwVCI);
			else
				Array[11+byNo] = dwVCI;
			Array[14] += Array[11+byNo];
			//三相无功
			dwVCI	= MDW(0,(BYTE)((pBuf[48+byNo*29])&0x7f),(BYTE)(pBuf[47+byNo*29]),(BYTE)(pBuf[46+byNo*29]));
			dwVCI	= DWBcd2Bin(dwVCI)*10;			
			if(((BYTE)(pBuf[48+byNo*29])&0x80)==0x80)		//取符号	
				Array[15+byNo] = (long)(0-dwVCI);
			else
				Array[15+byNo] = dwVCI;
			Array[18] += Array[15+byNo];
			//三相功率因数
			wVCV = MW((BYTE)((pBuf[50+byNo*29])&0x7f),(BYTE)(pBuf[49+byNo*29]));
			wVCV = WBcd2Bin(wVCV)*10;
			if(((BYTE)(pBuf[50+byNo*29])&0x80)==0x80)		//取符号
				Array[19+byNo] = (long)(0-wVCV);
			else
				Array[19+byNo] = wVCV;
			Array[22] += Array[19+byNo];
		}
	}
	else
		byFlag |= BIT0;
	WriteDX(byPhase+8,dwTime);
	//计算总
	if(mpReadDx(GetMP(),8,&dwTmp))
	{
		if(dwTmp < dwTime)
#if(MUSER == MAR_BEI_JING)
			WriteDX_BJ(8,dwTime,Array);
#else
			WriteDX(8,dwTime);
#endif
	}
	else//第一次写
		WriteDX(8,dwTime);
	pBuf	+= 125;
	TimeE.wYear	= 2000+Bcd2Bin(pBuf[5]);
	TimeE.Mon	= Bcd2Bin(pBuf[4]);
	TimeE.Day	= Bcd2Bin(pBuf[3]);
	TimeE.Hour	= Bcd2Bin(pBuf[2]);
	TimeE.Min	= Bcd2Bin(pBuf[1]);
	TimeE.Sec	= Bcd2Bin(pBuf[0]);
	dwTime = Time2Sec(&TimeE);

	if(TimeIsValid(&TimeE))	
	{
		dwData[1]	= Time2Sec(&TimeE);
		dwStopDD[0] = MDW(pBuf[9],pBuf[8],pBuf[7],pBuf[6]);
		dwStopDD[1] = MDW(pBuf[13],pBuf[12],pBuf[11],pBuf[10]);
		dwStopDD[2] = MDW(pBuf[17],pBuf[16],pBuf[15],pBuf[14]);
		dwStopDD[3] = MDW(pBuf[21],pBuf[20],pBuf[19],pBuf[18]);
	}
	else
		byFlag |= BIT1;
	if(!(byFlag&BIT1))
	{
		for(byNo=0;byNo<4;byNo++)
			dwData[byNo+2] = (DWORD)(DWBcd2Bin(dwStopDD[byNo])-DWBcd2Bin(dwStartDD[byNo]))*10;
	}
#if(MD_CSG2015)
	if(!(byFlag&BIT0))//开始时间有效
	{
#if(CSG_PROVINCE != _CGS_GUANGXI_)
//		if(p->bySySlDx&BIT2)
//		mpCSGWriteAlmARD2EX(wMPNo,byPhase+0x1C,Array,1);
#endif
		mpCSGWriteERD3(byPhase+0xA,wMPNo,dwData);
	}
#endif
#if(MUSER == MAR_BEI_JING)
	//将BCD转化为二进制    X相失压结束时刻正向有功总电能 
	dwDD = MDW((BYTE)((pBuf[9])),(BYTE)(pBuf[8]),(BYTE)(pBuf[7]),(BYTE)(pBuf[6]));
	dwDD = DWBcd2Bin(dwDD)*10;
	Array[0] = dwDD;
	WriteDX_BJ(byPhase+12,dwTime,Array);
#else
	WriteDX(byPhase+12,dwTime);
#endif

	//计算总
	if(mpReadDx(GetMP(),12,&dwTmp))
	{
		if(dwTmp < dwTime)
#if(MUSER == MAR_BEI_JING)
			WriteDX_BJ(12,dwTime,Array);
#else
			WriteDX(12,dwTime);
#endif
	}
	else//第一次写
		WriteDX(12,dwTime);
}

void Rx_SYTM(BYTE byPhase)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
TMWs645 *p=(TMWs645 *)GethApp();
BYTE *pBuf=(BYTE*)(pRxFm+1);
BYTE byNo,byFlag=0,byI;
TTime TimeS,TimeE;	
DWORD dwDD,Array[23],dwVCI;
WORD wVCV;
DWORD dwStartDD[4]={0},dwStopDD[4]={0};
DWORD dwData[6]={0};
#if(MD_CSG2015)
WORD wMPNo = GetMP();
#endif

	if(pRxFm->byDataLen < 195)
		return;
	for(byNo=0;byNo<195;byNo++)
		pBuf[byNo] -= 0x33;
	TimeS.wYear	= 2000+Bcd2Bin(pBuf[5]);
	TimeS.Mon	= Bcd2Bin(pBuf[4]);
	TimeS.Day	= Bcd2Bin(pBuf[3]);
	TimeS.Hour	= Bcd2Bin(pBuf[2]);
	TimeS.Min	= Bcd2Bin(pBuf[1]);
	TimeS.Sec	= Bcd2Bin(pBuf[0]);
	if(TimeIsValid(&TimeS))	
	{
		Array[0] = dwData[0]= Time2Sec(&TimeS);
		dwStartDD[0] = MDW(pBuf[9],pBuf[8],pBuf[7],pBuf[6]);
		dwStartDD[1] = MDW(pBuf[13],pBuf[12],pBuf[11],pBuf[10]);
		dwStartDD[2] = MDW(pBuf[17],pBuf[16],pBuf[15],pBuf[14]);
		dwStartDD[3] = MDW(pBuf[21],pBuf[20],pBuf[19],pBuf[18]);
		for(byNo=0;byNo<4;byNo++)
		{
			Array[1+byNo] = DWBcd2Bin(dwStartDD[byNo])*10;
		}//6
		for(byNo=0;byNo<3;byNo++)
		{
			//三相电压
			wVCV = MW((BYTE)(pBuf[39+byNo*29]),(BYTE)(pBuf[38+byNo*29]));
			wVCV = WBcd2Bin(wVCV)*10;
			Array[5+byNo] = wVCV;
			//三相电流
			dwVCI = MDW(0,(BYTE)(pBuf[42+byNo*29]&0x7f),(BYTE)(pBuf[41+byNo*29]),(BYTE)(pBuf[40+byNo*29]));
			dwVCI = DWBcd2Bin(dwVCI);
			if(((BYTE)(pBuf[42+byNo*29])&0x80)==0x80)		//取符号	
			//保存电流
				Array[8+byNo] = (long)(0-dwVCI);
			else
				Array[8+byNo] = dwVCI;
			//三相有功
			dwVCI	= MDW(0,(BYTE)((pBuf[45+byNo*29])&0x7f),(BYTE)(pBuf[44+byNo*29]),(BYTE)(pBuf[43+byNo*29]));
			dwVCI	= DWBcd2Bin(dwVCI)*10;			
			if(((BYTE)(pBuf[45+byNo*29])&0x80)==0x80)		//取符号	
				Array[11+byNo] = (long)(0-dwVCI);
			else
				Array[11+byNo] = dwVCI;
			Array[14] += Array[11+byNo];
			//三相无功
			dwVCI	= MDW(0,(BYTE)((pBuf[48+byNo*29])&0x7f),(BYTE)(pBuf[47+byNo*29]),(BYTE)(pBuf[46+byNo*29]));
			dwVCI	= DWBcd2Bin(dwVCI)*10;			
			if(((BYTE)(pBuf[48+byNo*29])&0x80)==0x80)		//取符号	
				Array[15+byNo] = (long)(0-dwVCI);
			else
				Array[15+byNo] = dwVCI;
			Array[18] += Array[15+byNo];
			//三相功率因数
			wVCV = MW((BYTE)((pBuf[50+byNo*29])&0x7f),(BYTE)(pBuf[49+byNo*29]));
			wVCV = WBcd2Bin(wVCV)*10;
			if(((BYTE)(pBuf[50+byNo*29])&0x80)==0x80)		//取符号
				Array[19+byNo] = (long)(0-wVCV);
			else
				Array[19+byNo] = wVCV;
			Array[22] += Array[19+byNo];
		}
	}
	else
		byFlag |= BIT0;
	pBuf	+= 125;
	TimeE.wYear	= 2000+Bcd2Bin(pBuf[5]);
	TimeE.Mon	= Bcd2Bin(pBuf[4]);
	TimeE.Day	= Bcd2Bin(pBuf[3]);
	TimeE.Hour	= Bcd2Bin(pBuf[2]);
	TimeE.Min	= Bcd2Bin(pBuf[1]);
	TimeE.Sec	= Bcd2Bin(pBuf[0]);
	if(TimeIsValid(&TimeE))	
	{
		dwData[1]= Time2Sec(&TimeE);
		dwStopDD[0] = MDW(pBuf[9],pBuf[8],pBuf[7],pBuf[6]);
		dwStopDD[1] = MDW(pBuf[13],pBuf[12],pBuf[11],pBuf[10]);
		dwStopDD[2] = MDW(pBuf[17],pBuf[16],pBuf[15],pBuf[14]);
		dwStopDD[3] = MDW(pBuf[21],pBuf[20],pBuf[19],pBuf[18]);
	}
	else
		byFlag |= BIT1;
	if(!(byFlag&BIT1))
	{
		for(byNo=0;byNo<4;byNo++)
		{
			dwData[byNo+2] = (DWORD)(DWBcd2Bin(dwStopDD[byNo])-DWBcd2Bin(dwStartDD[byNo]))*10;
			#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
			WriteSYL(byNo+3,dwData[byNo+2]);
			#endif
		}
	}
#if(MD_CSG2015)
	if(!(byFlag&BIT0))//开始时间有效
	{
#if(CSG_PROVINCE != _CGS_GUANGXI_)
//		if(p->bySySlDx&BIT0)
//			mpCSGWriteAlmARD2EX(wMPNo,byPhase+0x15,Array,1);
#endif
		mpCSGWriteERD3(byPhase+0x3,wMPNo,dwData);
	}		
#endif
}

void Rx_LostPW(BYTE byNo)
{//掉电总次数
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
DWORD dwCount=0;
TTime TimeStart,TimeEnd;

	if(byNo == 0)
	{
		dwCount = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwCount = DWBcd2Bin(dwCount);
		WriteMetPowOFFCount_SD(2,dwCount);	
		p->dwTDRecord[0] = dwCount;		
		return;
	}
	else if(byNo == 1)
	{	
		TimeStart.Sec  = Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
		TimeStart.Min  = Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
		TimeStart.Hour = Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
		TimeStart.Day  = Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
		TimeStart.Mon  = Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
		TimeStart.wYear= Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000;

		TimeEnd.Sec  = Bcd2Bin((BYTE)((pBuf[6]-0x33)&0x7f));
		TimeEnd.Min  = Bcd2Bin((BYTE)((pBuf[7]-0x33)&0x7f));
		TimeEnd.Hour = Bcd2Bin((BYTE)((pBuf[8]-0x33)&0x3f));
		TimeEnd.Day  = Bcd2Bin((BYTE)((pBuf[9]-0x33)&0x3f));
		TimeEnd.Mon  = Bcd2Bin((BYTE)((pBuf[10]-0x33)&0x1f));
		TimeEnd.wYear= Bcd2Bin((BYTE)(pBuf[11]-0x33)) + 2000;
		if(TimeIsValid(&TimeStart))
		{
			//.WriteStopPower(1,Time2Sec(&TimeStart));
			p->dwTDRecord[1] = Time2Sec(&TimeStart);
		}
		if(TimeIsValid(&TimeEnd))
		{
			//WriteStopPower(2,Time2Sec(&TimeEnd));
			p->dwTDRecord[2] = Time2Sec(&TimeEnd);
			WriteStopPower(p->dwTDRecord);
		}
	}
}

void Rx_HGQBB(DWORD dwNO)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;

	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);	
	WriteMeterCfg(15+dwNO,dwTmp);
} 

// void Rx_MeterPowOFFCount(void)
// {
// T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
// BYTE *pBuf=(BYTE*)(pRxFm+1);
// DWORD dwTmp;
// 
// 	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
// 	dwTmp	= DWBcd2Bin(dwTmp);
// 	WriteMetPowOFFCount_SD(2,dwTmp);	
// }

void Rx_SYCount(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
//	WriteOther(40,dwTmp);
	WriteSY_SD(3,dwTmp);
}

void Rx_SYTime(void)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;
	
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
//	WriteDX(byPhase,dwTmp);
}

void Rx_DLCount(BYTE byPhase)
{
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
DWORD dwTmp;

	dwTmp = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteDL(byPhase,dwTmp);
}

void Rx_LASTMFREC(void)
{
TMWs645 *p=(TMWs645*)GethApp();
T645FmRxEx *pRxFm=(T645FmRxEx *)GetRxFm();
BYTE *pBuf=(BYTE*)(pRxFm+1);
TTime Time,ETime;
DWORD Array[5],Data[3];

    Time.wMSec = 0;
	Time.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	Time.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	Time.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	Time.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	Time.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	Time.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
    pBuf += 6;

	Data[0]  = 0;
	Data[1]  = Time2Sec(&Time);
		
	ETime.wMSec = 0;
	ETime.Sec	= Bcd2Bin((BYTE)((pBuf[0]-0x33)&0x7f));
	ETime.Min	= Bcd2Bin((BYTE)((pBuf[1]-0x33)&0x7f));
	ETime.Hour	= Bcd2Bin((BYTE)((pBuf[2]-0x33)&0x3f));
	ETime.Day	= Bcd2Bin((BYTE)((pBuf[3]-0x33)&0x3f));
	ETime.Mon	= Bcd2Bin((BYTE)((pBuf[4]-0x33)&0x1f));
	ETime.wYear	= (WORD)(Bcd2Bin((BYTE)(pBuf[5]-0x33))+2000);
	pBuf += 6;
	Data[2] = Time2Sec(&ETime);
	
	Array[0]	= 2;
	Array[2]	= GetAddr();
	Array[1]	= GetAddrEx();
	Array[3]	= 2;
	WriteOpen(2,BIT1,Data,Array);
}
#endif
