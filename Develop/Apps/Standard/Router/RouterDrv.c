///////////////////////////////////////////////////////////////
//	文 件 名 : RouterDrv.c
//	文件功能 : 载波路由模块驱动
//	作    者 : 赵红军
//	创建时间 : 2009年3月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 对路由主导模式，由于路由会主动向端口发送数据，能否进入_TxMonitor和最大延时关联紧密，不要修改超时时间（蒋剑跃）
//	历史记录 : 
// 2014.5.6 zhj 1. 将抄表轮次由byCircle统一改为dwCircle
//				2. 增加WriteCllMeterRelayInfo函数并修改DealInfoField函数，对于收到的采集器抄表帧
//					将中继信息记录到其下的每个测量点中.
//				3. 增加对安徽采集器协议的支持，修改LoadFm645、DealCllRx、TransparentSend、DirectReadRouter、
//					FC_SendData、TC_SendData、TC_QueryDI函数.
//				4. 增加采集安徽采集器门节点动作记录并生成事件的功能，修改FC_SendData、TC_SendData函数
//				5. 修改ReadRealData函数，以实现安徽部分1类数据进行选择性透抄的功能
//				6. 修改轮次累加的方式，增加对累加溢出的防护
// 2014.05.10 zhj 1. 修改RxMonitor函数，增加SetGyRxDelay函数，收到模块最大监控超时时间时修改规约接收等待延时参数（用于主动抄表）
//				  2. 增加ResetAllMPRounds函数，用于在启动抄表时复归测量点抄表轮次（安徽补抄62天数据用）
//.去掉			  3. 增加CheckBuCaiFlag函数,修改StartRouter函数，对安徽用户增加启动抄表时检查62天数据补采标志、置采集器门节点抄读标志的功能
//				  4. 增加SaveLastDI函数，用于记录上一次抄读数据项（安徽补抄62天数据用）
//				  5. 修改FC_SendData函数，对安徽用户增加每月10日抄采集器门节点事件记录的功能
// 2014.05.20 zhj 1. 修改RxMonitor、TxMonitor、FC_TxMonitor三个函数中对于p->byNewCJTime==TRUE时的处理，对于非取证版本逢抄表周期重置标志而不重启路由
// 2014.05.21 zhj 1. 删除SetGyRxDelay函数，改用其它方式控制主动抄表时的接收超时
//				  2. 修改FC_TxMonitor函数，发送完成后按模块上报的最大监控超时时间来控制接收延时
//				  3. 修改周期抄表处理方法，仅对重点表周期抄，抄表周期为0时按1小时处理
// 2014.06.04 zhj 1. 增加RT_RecFile文件传输函数用于支持本地通信模块升级
// 2014.06.11 zhj 1. 增加gdwPlcCJTime记录载波最近一次抄表时刻，用于液晶任务栏提示
// 2014.08.14 zhj 1. 修改GatherInfoSta函数，增加485表抄表信息的统计（河南总线抄表模式下需显示485表抄表进度）
// 2014.08.15 zhj 1. 修改GatherInfoSta函数，统计抄表成功数量时，485表不判断日冻结数据，485考核表不抄日冻结数据
// 2014.08.20 zhj 1. 增加载波表事件上报功能，以及液晶参数控制载波表循环抄事件功能
// 2014.08.21 zhj 1. 为路由工作的关键步骤添加FreshRTSta操作，用于液晶实时监视路由工作状态
// 2014.09.15 zhj  增加无线抄表先组网后抄表的流程
// 2014.11.29 zhj  增加浙江电能表（经由采集器）事件主动上报功能
// 2015.01.20 zhj  将ReadRealData函数移植到GB2008AFN0C文件中
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "cgy.h"
#include "RouterDrv.h"
#include "ZbDef.h"
extern TSysData *gpSysData;
extern BOOL bSaveErrFrameEn;
extern DWORD gdwLastAskF150Tm; //上一次查询F150的时间
extern DWORD gdwPlcCJTime; //zhj 2014.6.11
static TRouterInfo*  pRouterInfo;
static TRouter *pAppRouter;
static TPort *pPortRouter;
static TTask *pTKRouter;
static TRx *pRxRouter;
static TTx *pTxRouter;
TGy *pGyRouter;
BYTE gbyDeamonFlag;
DWORD gdwFreshTime;
BYTE *pTransBuf; //透明转发缓冲区
static BOOL RouterInit(void);
void ResetCollectEx2(BYTE byType);
#define MAX_FRAME_DEALY			3000	//CPU和模块直接交互的最大延时（不含抄表）
extern void SwitchCheck(WORD wMPNo);
extern WORD GetMPNumByPort(BYTE byPortNo);
extern BOOL IsNeedCJCurv(WORD wMPNo);
BYTE gbyZBSetTimeReset;
extern void ZBSetCJTDSFlag(void);
extern BOOL SetCJMPRealFlag(WORD wMPNo,DWORD dwRound,DWORD dwTmp);
extern BYTE byJSTime;
#if(MD_CSG2015)
extern DWORD GetPortCJInterval(BYTE byPortNo);
#endif

/*************************************************************
 宏 定 义 : 仿真时仅调试645规约
 参数说明 : YES－ 仿真时端口运行645规约，连虚拟表即可
			NO － 仿真时端口运行376.2规约，需外加工装
*************************************************************/
#define VC_DEBUG_645_ONLY		NO

///////////////////////////////////////////////////////////////
//	函 数 名 : TK_376_2
//	函数功能 : 载波路由376.2协议
//	处理过程 :
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_376_2(void)
{
	StdTaskEntry(Init, sizeof(TRouter));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Init
//	函数功能 : 初始化
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL Init(void)
{
TPort *pPort=(TPort *)GethPort();
TGyCfg *pGyCfg=GetGyCfg();
TRouter *p=(TRouter *)GethApp();

	gbyZBSetTimeReset	  = 0;
	pGyCfg->wGyMode		  = MGYM_SYS_MASTER;
	pGyCfg->wMinDevNum	  = 0;
	pGyCfg->wRxdBufSize   = 300;
	pGyCfg->wTxdBufSize   = 256;
	pGyCfg->wTxdIdleTime  = 800;	//接收帧与发送帧间隔
	pGyCfg->wCommIdleTime = 500;	//字符最大间隔 
	pGyCfg->wRxDelayMax	  = MAX_FRAME_DEALY;	//对方最长等待时间
	if(GY_Init() !=TRUE)
		return FALSE;
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
    OS_SetTimer(MTID_USER,1000);

	pRouterInfo = (TRouterInfo*)MemAlloc(sizeof(TRouterInfo),0);
	CHECKPTR(pRouterInfo,FALSE);
	pTransBuf = MemAlloc(MAX_TRANS_BUF_SIZE,0);
	CHECKPTR(pTransBuf,FALSE);
	pPortRouter = pPort;
	pRxRouter  = GetRx();
	pTxRouter  = GetTx();
	pTKRouter  = (TTask *)GethTask();
	pAppRouter = (TRouter *)GethApp();
	pGyRouter  = (TGy *)GethGy();
	pRouterInfo->byChipType = MCHIP_NULL;
	p->bLogon = FALSE;
	p->byMaxIDNumEach = 10;
	p->byModuleType	= 1;//默认为载波模块
	gbyDeamonFlag	= 0;
	p->byRetryCnt	= 0;
	p->byChkPeriod	= 1; //zhj 2014.9.15
	p->dwOldReCjTime= 0;
	memset(p->RealCJFlag,0,sizeof(p->RealCJFlag));
	p->dwCurvCJFlag	= 0;
	OpenRouter();
	InitMainID();
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SearchOneFrame
//	函数功能 : 检索帧格式
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : DWORD
//	参数说明 : HPARA hBuf,DWORD dwLen
///////////////////////////////////////////////////////////////
DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=GetRouterInfo();
BYTE *pBuf=(BYTE *)hBuf;
T376_2TxFm1 *pRxFm=(T376_2TxFm1 *)pBuf;
BYTE *pData= (BYTE *)(pRxFm+1);
TGyCfg *pGyCfg;
DWORD dwRc,dwFmLen;
BYTE byCheck;

	if(dwLen < 15)
		return FM_LESS;
	dwRc = SearchHead1(hBuf,dwLen,0,0x68);
	if(dwRc)
		return FM_ERR | dwRc;
	//检验帧长度是否合格
	dwFmLen = pRxFm->wLen;
	if(dwFmLen >= 256)
		return FM_ERR | 1;
	if(dwFmLen > dwLen)
		return FM_LESS;

	if(!(pRxFm->byCtrl & 0x80))
		return FM_ERR | 1;

	if(0x16 != pBuf[dwFmLen-1])
		return FM_ERR | 1;

	byCheck = CheckSum(&pRxFm->byCtrl,dwFmLen-5);
	if(byCheck != pBuf[dwFmLen-2])
	{
		return FM_ERR | dwFmLen;
	}
	
	if((pRInfo->byChipType==MCHIP_RL) && (p->byAckFirst == 1)) 
	{//锐拔抄数先回确认帧
		p->byAckFirst = 0;
		if(pData[0]==0x00 && pData[1]==0x01 && pData[2]==0x00)
		{
			return	(FM_ERR | dwFmLen); 
		}
	}
	p->dwLastRxTime = gdwRunCount;
	if(pRInfo->byWork == 2)//搜表
		p->dwOldSBTime	= gdwRunCount;
	p->byModuleType = pRxFm->byCtrl&0x3F;
	pGyCfg=GetGyCfg();
	pGyCfg->wRxDelayMax	  = MAX_FRAME_DEALY; //对方最长等待时间
	return FM_OK | dwFmLen;
}

#if(MD_CSG2015)
static BYTE Tx_645CtrlFrame(WORD wMPNo,BYTE byCtrl,DWORD dwCode,BYTE *pBuf2)
{//南网规约控制帧
T645FmRx07 *pTxFm=(T645FmRx07 *)pBuf2;
BYTE *pBuf=&pTxFm->byDataLen;
WORD wI=0;
TMP *pMP=pGetMP(wMPNo);
DWORD dwPass,dwOpcode,dwTime;
BYTE byValidMin,byHHDI,byHLDI,byLHDI,byLLDI;
TTime Time;

	if(NULLP == pMP)
		return 0;	
	pTxFm->byS68	= 0x68;
	pTxFm->dwAddr	= pMP->Cfg.Met.dwAddr;
	pTxFm->wAddrEx	= pMP->Cfg.Met.wAddrEx;
	pTxFm->byE68	= 0x68;
	pBuf++;
	if(dwCode == 0)
	{
		pTxFm->byCtrl	= 0x1C;
		pTxFm->byDataLen= 16;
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
		else return 0;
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
	}
	else
	{
		pTxFm->byCtrl	= 0x11;
		pTxFm->byDataLen= 0x04;
		byHHDI      = HHBYTE(dwCode) + 0x33;
		byHLDI      = HLBYTE(dwCode) + 0x33;
		byLHDI      = LHBYTE(dwCode) + 0x33;
		byLLDI      = LLBYTE(dwCode) + 0x33;
		pTxFm->dwDI	= DWX86(MDW(byHHDI,byHLDI,byLHDI,byLLDI));
		pBuf[wI++] 		= CheckSum(&pTxFm->byS68,14);	
		pBuf[wI++]		= 0x16;
	}
	return (BYTE)(wI+10);
}

static BOOL CSGZBCtrlDaemon(TRouter *p)
{
DWORD dwStatus;
BYTE byCtrl,byCode,byRxLen,byLen,Buf[50];
BYTE *pRec;

	if(p->byCtrlStep == 0)
	{//查询有无下行控制命令				
		if(CSGCtrlIsValid(&p->wMPNo,&byCtrl))
		{	
			p->wOldMPNo	= GetMP();			
			if((byCtrl & BIT6) == 0)
			{//发送控制						
				TMP *pMP=pGetMP(p->wMPNo);
				SwitchToExAddr(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx);
				byCode			= (BYTE)(byCtrl&0x0F);								
				byLen	= Tx_645CtrlFrame(p->wMPNo,byCode,0,Buf);
				TransparentSend(Buf,byLen,&pRec,&byRxLen);				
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
			byLen	= Tx_645CtrlFrame(p->wMPNo,0,0x040005FF,Buf);
			TransparentSend(Buf,byLen,&pRec,&byRxLen);				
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
//	函数功能 : 接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void _TxMonitor(void)
{
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=pRouterInfo;
TSysCfg *pSysCfg=&gSysCfg;
static DWORD dwOldTime=0;
TGy *pGy=(TGy *)GethGy();
DWORD dwTime,dwTmp;
#if(FUNC_METEREVENT) //zhj 2014.8.20
WORD wMPNo;
BYTE* pCfg;
BYTE byEvNum;
#endif
BYTE byBroadTime;
BOOL bRc;

	p->byBusy	= FALSE;
	dwTmp	= MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,0);

	switch(p->byStatus)
	{
	default:
	case MST_RTCHK: //开机初始化状态
		if(!RouterChk())
		{//60秒内在SearchOneFrame中应该能收到切换到MST_INIT的标识
			break;
		}
		p->byInitErrCount	= 0;
		p->byStatus			= MST_INIT;
	case MST_INIT:	//路由初始化(档案同步在此步完成)
		if(RouterInit())
		{
			pRInfo->byWork	= 0;
			p->bySearchCause = 0;
			p->bySearchLaterFlag = 0;
			p->byFreshF10LaterFlag = 0;
			p->byRouterStart = FALSE;	
			p->byNewCJTime	= 0;
			p->byStatus		= MST_REST;
			gbyDeamonFlag	= 0;
			p->byInitErrCount	= 0;
			p->byCause		= 0;
			if(pRInfo->byCBMode == 0x01) //仅支持集中器主导的抄表模式
			{//主动式路由模式，
				p->fTxMonitor = FC_TxMonitor;				
			}
			else
				p->fTxMonitor = NULL;				
		}
		else
		{//异常初始化检查
			p->byInitErrCount++;
			//加入模块重新初始化
			if(p->byInitErrCount > 10)
			{//复位回归到初始化
				OpenRouter();
			}
			break;
		}		
	case MST_REST:		
		if(IsWorkTime())
		{					
	#if FUNC_POWERDWNCHK
			if(Var.byCJTD)
			{//采集停电
				Var.byCJTD	= 0;
				ZBSetCJTDSFlag();
			}	
	#endif
//			dwTmp	= MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,0);
			if(p->dwOldReCjTime	!= dwTmp)
			{
				if(ResetHisDayCJ())
				{			
					p->dwOldReCjTime= dwTmp;	
					p->dwCurvCJFlag	= 0;
					memset(p->RealCJFlag,0,sizeof(p->RealCJFlag));
					ZBSetAllSFlag(BIT1 | BIT3);		//置抄表标志(先抄冻结数据)
				}				
			}		
			//路由启动成功进入工作状态
			if(gbyDeamonFlag)
			{
				TGyCfg *pGyCfg=GetGyCfg();
				pGyCfg->wRxDelayMax = MAX_FRAME_DEALY; //对方最长等待时间
				p->dwOldReCjTime= 0;
				p->byInitStep	= INISTEP_CHKIDPARA;
				p->byStatus		= MST_INIT;
				p->byCause		= 1; //档案更新触发抄表
				p->byTransReady	= 0;
			}			
			else
			{
				bRc	= StartRouter();
				if(bRc || (GetMPNumByPort(PORT_ZB) == 0))			
				{//本次进入抄表的时间				
					p->dwOldCB		= dwTmp;//MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,0);
					p->dwRxDataCount= 0;	
					gbyDeamonFlag	= 0;
					pRInfo->byWork	= 0;
					p->byNewCJTime	= 0; 
					p->bySearchCause= 0;
					p->byFreshF10LaterFlag = 0;	
					p->bySearchLaterFlag = 0;
					p->dwPauseTmStamp = 0;				
					p->byStatus		= MST_WORK;
					p->byTransReady	= 0;
					
					if(p->bStuFirst)		
					{//无线模块要求先组网后抄表 zhj 2014.9.15打开注释
						if((p->byCause == 0) 
							|| (p->byCause == 1) 
							|| (p->byCause == 5)) //档案更新触发
						{
							if(p->fStartStudy)
								p->fStartStudy();
							p->byStatus = MST_STUDY;
							dwOldTime = indw(MREG_Y2KSECS);
							pRInfo->byRunStatuse &= (~BIT0);
							pRInfo->dwNetBuildSTime = indw(MREG_Y2KSECS);
							pRInfo->dwNetBuildETime = 0;
							pRInfo->wNetnum = pRInfo->wDeNetnum = 0;
							break;
						}
					}			
				}
				else
				{//重新检查模块
					p->byInitErrCount++;
					if(p->byInitErrCount > 10)
					{//复位回归到初始化
						TGyCfg *pGyCfg=GetGyCfg();
						pGyCfg->wRxDelayMax	  = MAX_FRAME_DEALY; //对方最长等待时间					
						OpenRouter();
					}
				}			
			}			
		}		
		break;		
	case MST_WORK:
#if(MD_CSG2015)
		if(CSGZBCtrlDaemon(p))
			return;
#endif
		dwTime	= dwTmp;//MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,0);		
		if((!IsWorkTime())||(p->dwOldCB != dwTime)
#if FUNC_POWERDWNCHK
			|| Var.byCJTD
#endif
			)
		{
			TGyCfg *pGyCfg	= GetGyCfg();
			p->dwOldCB		= dwTime;
			pGyCfg->wRxDelayMax	  = MAX_FRAME_DEALY; //对方最长等待时间
			StopRouter();			
			if(Var.byCJTD == 0)
				p->byStatus		= MST_RTCHK;			
			else
				p->byStatus		= MST_REST;			
			p->byCause		= 0xFF; //时段控制例行抄表
			COMPARECHK0(pRInfo->dwETime,Time2Sec(&gSysTime));
			pRInfo->byWork	= 0;
			if(gpSysData->byLastDay	!= gSysTime.Day)
			{
				StaFailInfo(); //统计失败信息
				gpSysData->byLastDay	= gSysTime.Day;
			}
			if((pGy->wMPNum&&(p->dwRxDataCount == 0))
				|| (pRInfo->byChipType == MCHIP_TC)) //zhj 2015.4.7 鼎信建议每日过0点复位模块
			{//1个有效周期没有没有收到数据
				//Trace("载波模块异常,重新启动载波模块!!!");
				OpenRouter();			
			}
			return;
		}
		if((DWORD)(gdwRunCount-p->dwLastRxTime) >= 10800000)
		{//3小时没有通信,关闭模块重来
			OpenRouter();		
			p->dwLastRxTime	= gdwRunCount;
			return;
		}
//		dwTmp	= MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,0);
		if(p->dwOldReCjTime	!= dwTmp)
		{//重置重新采集标识
			if(ResetHisDayCJ())
			{
				p->dwOldReCjTime= dwTmp;
				p->dwCurvCJFlag	= 0;
				memset(p->RealCJFlag,0,sizeof(p->RealCJFlag));				
				ZBSetAllSFlag(BIT1);		//置抄表标志(先抄冻结数据)
			}			
		}		
		if(gbyDeamonFlag)//在INISTEP_CHKIDPARA中删除
		{//1、重新启动参数同步
			DWORD dwDelay=gdwRunCount-gdwFreshTime;
			TGyCfg *pGyCfg=GetGyCfg();
			pGyCfg->wRxDelayMax = MAX_FRAME_DEALY; //对方最长等待时间
			if(dwDelay >= 38000)
			{	
				StopRouter();
				p->dwOldReCjTime= 0;
				p->byInitStep	= INISTEP_CHKIDPARA;
				p->byStatus		= MST_INIT;
				p->byCause		= 1; //档案更新触发抄表
				p->byTransReady	= 0;
			}			
			return;
		}	
		if(p->byTransReady)
		{//透传恢复检查
			if((DWORD)(gdwRunCount-p->dwOldTransTime) >= 90000)
			{//90秒后，恢复路由
				if(p->byRouterStart == 0)
				{
					ResumeRouter();
				}
				p->byTransReady	= 0;
			}
			return;
		}
		if(pRInfo->byWork == 2)
		{//搜表		
#if(MUSER == MAR_STANDARD)
			if((DWORD)(gdwRunCount-p->dwOldSBTime) < 600000) //10分钟无数据等待
				return;
#else
			dwTime = indw(MREG_Y2KSECS);
			COMPARECHK(pRInfo->dwSearchSTime,dwTime);
			if((GetSerchPeriod() && ((DWORD)(dwTime-pRInfo->dwSearchSTime) > (DWORD)(GetSerchPeriod()*60)))
				|| ((p->bySearchCause==0)&&(gSysTime.Hour>=23)))
			{				
				p->bySerchRounds ++;
				if(p->bySearchCause && (p->bySerchRounds<=3)) //还有下一轮注册
				{
					p->dwSearchEndTime	= indw(MREG_Y2KSECS);
					p->bySearchLaterFlag= 1;
					pRInfo->byWork		= 0;
					return;
				}
				p->byFreshF10LaterFlag = 1; //更新F10标志
				pRInfo->byWork		= 0;
				if(p->byRouterStart == 0)
				{
					ResumeRouter();
				}
				return;
			}
			if((DWORD)(gdwRunCount-p->dwOldSBTime) < 60000) //1分钟无数据等待
				return;
#endif
			//.应当考虑一直报的情形
			p->dwOldSBTime	= gdwRunCount;
			//查询状态			
			if(!TxAfn10_F4())
			{
				if(p->byRouterStart == 0)
				{
					ResumeRouter();
				}
				pRInfo->byWork	= 0;				
			}
			else if(pRInfo->byWork == 0)
			{//已结束
#if(MUSER != MAR_STANDARD)			
				p->bySerchRounds ++;
				if(p->bySearchCause && (p->bySerchRounds<=3)) //还有下一轮注册
				{
					p->dwSearchEndTime = indw(MREG_Y2KSECS);
					p->bySearchLaterFlag = 1;
					pRInfo->byWork	= 0;
					return;
				}
				p->byFreshF10LaterFlag = 1; //更新F10标志
#endif
				if(p->byRouterStart == 0)
				{
					ResumeRouter();
				}
			}
			return;
		}
		else if(pRInfo->byWork == 3)
		{//广播对时和广播搜表
			if((DWORD)(gdwRunCount-p->dwOldGBTime) < p->dwGBMaxDelay)
				return;
#if(MUSER != MAR_STANDARD)
			if(p->byGBType == 1)	//广播搜表结束
			{
				p->bySerchRounds = 1;			
				if(StartSearch())		//搜表第二步：启动第1轮注册				
					return;
			}
#endif
			if(p->byRouterStart == 0)
			{
				ResumeRouter();
			}
			pRInfo->byWork	= 0;
		}		
		//是否已到日定时对钟时间
		if(p->byGBSetTime)
		{
			p->byGBSetTime	= 0;
			startBroadcast(&gSysTime);
			return;
		}			
		if((DWORD)(gdwRunCount-p->dwLastRxTime) >= 20*60*1000) //zhj 2014.11.12
		{//20分钟无通信查询路由状态		
			if((DWORD)(gdwRunCount-p->dwLastReqStatus) > 1800000)
			{//首次50分钟，以后是30分钟发送一次
				p->dwLastReqStatus	= gdwRunCount;
				TxAfn03_F1();
				//先恢复路由看看
				if(p->bySearchLaterFlag == 0)
					ResumeRouter();								
			}
		}
		else p->dwLastReqStatus	= gdwRunCount;
		//初始化成功以后执行
		//对主动路由执行下面语句
		if(p->fTxMonitor)
		{
			if(!TxPaused())
				p->fTxMonitor();
		}
		else if(p->byNewCJTime)
		{
#if(MUSER == MAR_STANDARD) //zhj 2014.5.20
			ResetCollectEx2(1); //电科院取证时互换性测试要求周期抄表必须暂停路由再启动路由
			memset(p->RealCJFlag,0,sizeof(p->RealCJFlag));
			ZBSetAllSFlag(BIT0);	
#else
			//现场应用时频繁重启路由对模块有影响，故不重启路由仅重置标志
			p->byCause = 6;
			ZBSetAllSFlag(BIT3);
#endif
			p->byNewCJTime	= 0;			
		}
		else if(p->byNewSearchTime)
		{//新搜表开始
#if(MUSER != MAR_STANDARD)
			if(pRInfo->byWork != 3)
			{
				byBroadTime			= (p->bySearchCause==0)?60:3;
				BroadcastSearch(byBroadTime); //搜表第一步：先广播通知采集器启动搜表
				ClearAllNewFound();
				p->byNewSearchTime	= 0;
			}
#else
			if(pRInfo->byWork != 2)
			{
				StartSearch();
				ClearAllNewFound();
				p->byNewSearchTime = 0;
			}
#endif
		}
		else if(p->byNewRoundRegTime)
		{//新1轮注册时间到
			if(pRInfo->byWork != 3)
			{				
				if(!StartSearch()) //搜表第2、3轮注册
				{//不成功则退出搜表
					if(p->byRouterStart == 0)
						ResumeRouter();
					pRInfo->byWork	= 0;
				}
				p->byNewRoundRegTime = 0;
			}
		}
		else if(p->bySearchLaterFlag == 0)
		{
			//正常抄表时间且没有搜表
			if(p->byRouterStart != TRUE)
				ResumeRouter();
		#if(MUSER == MAR_ZHE_JIANG) //浙江不抄实时数据，借用标识用来读电表时间
			if(gbyZBSetTimeReset)
			{//对时开关开放
				gbyZBSetTimeReset= 0;
				StopRouter();
				memset(p->RealCJFlag,0,sizeof(p->RealCJFlag));
				p->byStatus		= MST_REST;
				//只要求对时标志
				memset(gpSysData->SetTimeFlag,0xff,sizeof(gpSysData->SetTimeFlag));//485表对时标志
				//时间错误测量点个数	
				gpSysData->byTimeErrMPNum	= 0;
				//对时前误差时间
				memset(gpSysData->awTimeErr,0,sizeof(gpSysData->awTimeErr));		
				//需要对时的测量点列表
				memset(gpSysData->awMPTimeErr,0,sizeof(gpSysData->awMPTimeErr));	
				return;
			}
		#endif
		}
#if(FUNC_METEREVENT) //电表事件主动上报 zhj 2014.8.20
		ZBEventBufDaemon();
		if(HaveMetEvent(&wMPNo, &pCfg, &byEvNum))
		{
			if(DealMetEvUp(wMPNo, pCfg, byEvNum))
				return;
		}
#endif
		break;		
	case MST_STUDY:
		dwTime = indw(MREG_Y2KSECS);
		COMPARECHK0(dwOldTime,dwTime);
		COMPARECHK(dwOldTime,dwTime);
		if((DWORD)(dwTime-dwOldTime) > (DWORD)(p->byChkPeriod*60))
		{
			if(ChkStudySta())
			{
				dwOldTime = dwTime;
				if((pRInfo->byRunStatuse&0x01) == 1)
				{
					p->byStatus = MST_WORK;
					pRInfo->dwNetBuildETime = indw(MREG_Y2KSECS);
				}
			}
			//判断组网时间
			if(p->byStatus != MST_WORK)
			{
				if((DWORD)(indw(MREG_Y2KSECS)-pRInfo->dwNetBuildSTime) > 18000)
				{//最长5个小时
					StopRouter();
					//复位路由模块
					OpenRouter();
					COMPARECHK0(pRInfo->dwETime,Time2Sec(&gSysTime));
					pRInfo->byWork = 0;
					break;
				}
			}
		}
		break;	
	}
}

void TxMonitor(void)
{
	SM_P(MPV_ZBPORT);
	_TxMonitor();
	SM_V(MPV_ZBPORT);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxMonitor
//	函数功能 : 接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void RxMonitor(void)
{
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=GetRouterInfo();
T376_2RxFm *pRxFm=(T376_2RxFm *)GetRxFm();
BYTE *pBuf=(BYTE *)(pRxFm+1);
WORD wFn,wAddrEx,wLen=0,wDelay;
DWORD dwAddr;
BYTE byAfn,byErr;
TRx *pRx=GetRx();

#if(MOS_MSVC && VC_DEBUG_645_ONLY)
	ChkAndRec645Fm(pRx->wFrameLen,(BYTE*)pRxFm);
	p->byRetryCnt = 0;
	return;
#endif	
#if(MUSER == MAR_ZHE_JIANG)
	memset(&p->awMPNo[0],0,MAX_MP_ARRAY);	//zhj 2014.11.29 节点请求队列
#endif
	
	if(bSaveErrFrameEn)
		FrameTrace(0,pRx->pBuf,pRx->dwWptr);
	
	wLen+=(WORD)DealInfoField(pRxFm);
	byAfn = pBuf[wLen++];
	wFn = DT2Fn(pBuf[wLen],pBuf[wLen+1]);
	wLen += 2;
	switch(byAfn)
	{
	case AFN03:
		if(wFn == F10) //主动上报运行模式信息
		{
			RxAfn03_F10(&pBuf[wLen],pRxFm->wLen-15);
			p->bySeq		= pRxFm->bySeq;
			p->bLogon		= TRUE;
			TxAfn00_F1(0xFFFFFFFF,0);
			FreshRTSta(RTST_IDENTIFYOK, NULLP, NULLP, NULLP);
			//模块复归发出
			if(p->byStatus != MST_RTCHK)
				Trace("模块异常,载波模块出现复位!!!");			
			p->byStatus		= MST_INIT;
			p->byInitStep	= 0;
			p->byInitErrCount = 0;			
		}	
		break;
	case AFN14:
		p->bySeq = pRxFm->bySeq;
		dwAddr	= MDW(pBuf[wLen+4],pBuf[wLen+3],pBuf[wLen+2],pBuf[wLen+1]);
		wAddrEx = MW(pBuf[wLen+6],pBuf[wLen+5]);
		if(wFn==F1)	//请求抄读内容
		{
			TC_QueryDI(dwAddr,wAddrEx);	
		}
		if(wFn==F2) //请求时钟
		{
			TxAfn14_F2();
		}
		if(wFn==F3) //请求依通信延时修正通信数据
		{
			//!!
		}
		break;
	case AFN06:
		p->bySeq = pRxFm->bySeq;
		if(wFn==F1) //从节点信息主动上报 
		{		
			FreshRTSta(RTST_SEARCH, 0, 8, 2);
			TxAfn00_F1(0xFFFFFFFF,0);
			break;
		}
		if(wFn==F2) //数据主动上报
		{
			wDelay = MW(pBuf[wLen+4],pBuf[wLen+3]);
			if(!ChkAndRec645Fm(pBuf[wLen+5],&pBuf[wLen+6]))
			{
				//Trace("路由上报数据报文格式错误!");
			}
			TxAfn00_F1(0xFFFFFFFF,0);
			break;
		}
		if(wFn==F3) //上报工况变动
		{
			TxAfn00_F1(0xFFFFFFFF,0); //回复确认
			if(pBuf[wLen] == 1)
			{//抄表任务结束
				FreshRTSta(RTST_WORK, 0, 7, 1);
			}
			if(pBuf[wLen] == 2)
			{//搜表结束			
				FreshRTSta(RTST_SEARCH, 0, 7, 2);
				if(pRInfo->byWork == 2)
				{				
					p->bySerchRounds ++;
					if(p->bySearchCause && (p->bySerchRounds<=3)) //还有下一轮注册
					{
						p->dwSearchEndTime = indw(MREG_Y2KSECS);
						p->bySearchLaterFlag = 1;
						pRInfo->byWork	= 0;
						return;
					}
					pRInfo->byWork	= 0;
					p->byFreshF10LaterFlag = 1; //更新F10标志
					if(p->byRouterStart == 0)
					{
						ResumeRouter();
					}
				}				
			}			
			break;
		}
		if(wFn==F4) //上报从节点信息
		{			
			FreshRTSta(RTST_SEARCH, 0, 8, 2);
			DealFoundCll(&pBuf[wLen]);
			TxAfn00_F1(0xFFFFFFFF,0);
			break;
		}
		if(wFn==F5) //上报事件
		{			
			DealAfn06_F5(&pBuf[wLen]); //处理路由主动上报电能表事件
			TxAfn00_F1(0xFFFFFFFF,0);
			break;
		}
		break;
	case AFN02:
		break;
	case AFN13: //主动抄表数据返回
		if(wFn==F1)
		{
			if(!ChkAndRec645Fm(pBuf[wLen+3],&pBuf[wLen+4]))
			{				
				break;
			}
			p->byRetryCnt = 0;
			p->dwPauseTmStamp = 0;
		}
		break;
	case AFN00:
		byErr = pBuf[wLen++];
		if(wFn==F2 && byErr==12) //节点不在网
		{
			p->byRetryCnt = 100;
			ClearRelay();
		}
		if(wFn==F2 && byErr==9) //CAC忙
		{
			PauseTx(60); //抄表暂停120秒
		}
		if(wFn==F2 && byErr==11) //从节点无应答
		{
			p->dwPauseTmStamp = 0;
		}
	}
#if(MUSER == MAR_ZHE_JIANG)
	//节点请求队列非空
	if(!IsNullBuf((BYTE*)(&p->awMPNo[0]),MAX_MP_ARRAY))
	{
		BOOL bRec=0;
		if(p->byRouterStart)
		{
			StopRouter();
			bRec = 1;
		}
		TxAfn11_F8(p->awMPNo);
		if(bRec)
		{
			ResumeRouter();
		}
	}
#endif
	p->byBusy = FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OnTimeOut
//	函数功能 : 定时处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void OnTimeOut(DWORD dwTimerID)
{
TSysCfg *pSysCfg=&gSysCfg;
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=pRouterInfo;
static BYTE byOldMin=0xFF;
static DWORD dwOldCJTime=0xFFFFFFFF,dwOldSetTime=0;
static DWORD dwOldSearchTime=0xFFFFFFFF;
DWORD dwNow,dwDelay,dwTmp;

	//抄表信息统计
	GatherInfoSta();
	if(Var.dwSetTime != dwOldSetTime)
	{
#if(MD_CSG2015)
	if(pRInfo->byCommMode == 3)
		dwOldCJTime = Time2Min(&gSysTime)/GetPortCJInterval(MAX_DWONPORT_NUM-1);
	else
		dwOldCJTime = Time2Min(&gSysTime)/GetPortCJInterval(MAX_DWONPORT_NUM-2);
#else
		dwOldCJTime		= MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,gSysTime.Hour);
#endif
		dwOldSetTime	= Var.dwSetTime;
		dwOldSearchTime	= 0xFFFFFFFF;
	}
#if(MD_GB2008)
#if 0  //.......	
	//广播校时
	if((pSysCfg->wFlag_Ctrl & BIT6)&&(pSysCfg->wCBRunFlag & BIT3)
		&&pSysCfg->wSec_SetTimeMax)
	{
		if(byOldMin != gSysTime.Min)
		{
			byOldMin = gSysTime.Min;
			//判断广播校时时间
			if( ((HLBYTE(pSysCfg->dwSetTmTime)==0) || (HLBYTE(pSysCfg->dwSetTmTime)==gSysTime.Day)) 
				&& (LHBYTE(pSysCfg->dwSetTmTime)==gSysTime.Hour) && (LLBYTE(pSysCfg->dwSetTmTime)==gSysTime.Min) )
			{
				if(p->byStatus == MST_WORK)
					p->byGBSetTime	= 1;				
			}
		}			
	}
#endif
#endif
#if(MD_CSG2015)
	if(byJSTime&(1<<(PORT_ZB-1)))
	{
		if(p->byStatus == MST_WORK)
		{
			byJSTime &= (~(1<<(PORT_ZB-1)));
			p->byGBSetTime = 1;
		}
	}
#endif
	//判断抄表间隔
#if(MD_CSG2015)
	if(pRInfo->byCommMode == 3)
		dwTmp = Time2Min(&gSysTime)/GetPortCJInterval(MAX_DWONPORT_NUM-1);
	else
		dwTmp = Time2Min(&gSysTime)/GetPortCJInterval(MAX_DWONPORT_NUM-2);
	if((dwOldCJTime != dwTmp))
	{//正常情况下不采集任何数据，实验室情况下采集瞬时数据
		dwOldCJTime = dwTmp;
		p->byNewCJTime	= 1;
	}
#else
	dwTmp = MDW((BYTE)(gSysTime.wYear%100),gSysTime.Mon,gSysTime.Day,gSysTime.Hour);
	if(dwOldCJTime != dwTmp)
	{//此处目的是采集曲线
		dwOldCJTime = dwTmp;
		p->byNewCJTime	= 1;
	}
#endif
	COMPARECHK0(pSysCfg->dwSearchTime,0x1400);
	if((gSysTime.Day==HLBYTE(pSysCfg->dwSearchTime)) || (HLBYTE(pSysCfg->dwSearchTime)==0))
	{//判断搜表任务
		if((gSysTime.Hour==LHBYTE(pSysCfg->dwSearchTime)) && (gSysTime.Min==LLBYTE(pSysCfg->dwSearchTime)))
		{
			if(dwOldSearchTime != MDW(gSysTime.Mon,gSysTime.Day,gSysTime.Hour,gSysTime.Min))
			{
				dwOldSearchTime = MDW(gSysTime.Mon,gSysTime.Day,gSysTime.Hour,gSysTime.Min);
				if((pSysCfg->bySearchOnOff==ON) && (pRouterInfo->byWork != 2))
				{
					StartPlcAutoSearch(0);	//定时任务启动
				}
			}
		}
	}
	if(p->bySearchLaterFlag)
	{//延时启动下轮注册（搜表）
		dwDelay = GetSerchDelay();
		dwNow=indw(MREG_Y2KSECS);
		COMPARECHK(p->dwSearchEndTime,dwNow);
		if((DWORD)(dwNow-p->dwSearchEndTime) > dwDelay*60)
		{
			p->bySearchLaterFlag = 0;
			p->byNewRoundRegTime = 1;
		}
	}
#if(MUSER == MAR_ZHE_JIANG)	
	if(p->byFreshF10LaterFlag)
	{//延时更新F10档案
		COMPARECHK(gdwLastAskF150Tm,dwNow);
		if(CanAutoFreshF10())
		{
			p->byFreshF10LaterFlag = 0;
			FreshF10Para(); //放在这里是否合适??
		}
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RouterInit
//	函数功能 : 路由初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2011年4月27日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL RouterInit(void)
{
TRouter *p=(TRouter *)GethApp();

#if(MOS_MSVC && VC_DEBUG_645_ONLY)
	return TRUE;
#endif
	switch(p->byInitStep)
	{
	default:
	case INISTEP_CHKMAINID:	//1、查询并设置主节点地址
		p->bStuFirst = FALSE; 
		if(TxAfn03_F4())
		{
			p->byInitStep	= INISTEP_CHKIDPARA;
		}else break;
	case INISTEP_CHKIDPARA:	//2、查询从节点参数
		if(CheckIDPara())
		{
			p->bStuFirst	= FALSE; 
			p->byInitStep	= INISTEP_SETPARA;
		}
		else break;
	case INISTEP_SETPARA:	//3、特殊模块处理操作，目前未用
		if(SetRTPara())
			p->byInitStep	= INISTEP_READY;
		else break;
	case INISTEP_READY:
		p->byInitStep		= 0xFF;
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : FreshIDPara
//	函数功能 : 刷新路由节点参数
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2011年4月28日
//	返 回 值 : void
//	参数说明 : bThisTime - 1:立即执行同步 0:延时执行
///////////////////////////////////////////////////////////////
void FreshIDPara(BOOL bThisTime)
{
	if(Var.bySysInit & BIT0)
	{		
		if(bThisTime)
			gdwFreshTime = gdwRunCount-30000;
		else
			gdwFreshTime = gdwRunCount;
		gbyDeamonFlag = 1;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GatherInfoSta
//	函数功能 : 抄表信息统计
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年7月8日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void GatherInfoSta(void)
{
TMPSData *p=gMPSData;
TRouterInfo *pRInfo=GetRouterInfo();
WORD wNo,wMPNo,wZBOkNum=0,wVipOkNum=0,w485OkNum=0;
WORD wZBMFrzOkNum=0,wVipMFrzOkNum=0,w485MFrzOkNum=0;
DWORD dwNow=indw(MREG_Y2KSECS);
static DWORD dwOldTM=0;
BOOL bFinished=TRUE;
BYTE byComType;

	COMPARECHK0(dwOldTM,dwNow);
	COMPARECHK(dwOldTM,dwNow);
	if(dwNow - dwOldTM < 10)
		return;
	dwOldTM = dwNow;
	//日冻结抄表成功率,月冻结抄表成功率
	for(wNo=0;wNo<MAX_MP_NUM;wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO); 
		if(!IsMeter(wMPNo,&byComType,NULLP))
			continue;
		if(p->mpSingData1[wNo].DSingMPCI[0].dwValidFlag & BIT0)
		{			
			if(byComType)
				wZBOkNum ++;
			else
				w485OkNum ++;
			if(IsVipMP(wNo))
				wVipOkNum ++;
		}
		else
			bFinished = FALSE;
		if(p->mpSingData1[wNo].MSingMPCI.dwValidFlag & BIT0)
		{
			if(byComType)
				wZBMFrzOkNum ++;
			else
				w485MFrzOkNum ++;
			if(IsVipMP(wNo))
				wVipMFrzOkNum ++;
		}				
	}
	pRInfo->dwZBOkNum	= wZBOkNum;
	pRInfo->dwVipOkNum	= wVipOkNum;
	pRInfo->dw485OkNum	= w485OkNum;
	pRInfo->dwZBMFrzOkNum	= wZBOkNum;
	pRInfo->dwVipMFrzOkNum	= wVipOkNum;
	pRInfo->dw485MFrzOkNum	= w485OkNum;
	if(bFinished)
	{
		COMPARECHK0(pRInfo->dwETime,Time2Sec(&gSysTime));
		pRInfo->byResult	= 1;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RouterChk
//	函数功能 : 检查模块类型
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2010年12月11日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL RouterChk(void)
{
TRouter *p=(TRouter *)GethApp();
BYTE ModeType[]={1,10,2,3,20};
static BYTE byFailCnt=0;

	FreshRTSta(RTST_ORIGIN, NULLP, NULLP, NULLP);
#if(!MOS_MSVC)	
	if((DWORD)(gdwRunCount-p->dwLastResetTime) < 60000) 
	{//启动1min内等待上报版本信息(按互换性要求从复位模块起应为67秒),没有上报则进入主动查询流程
		if(!p->bLogon)
			return FALSE;
	}  
#endif
	//查询版本信息
	if(!CheckVerInfo())
	{//更改类型问宽带、窄带、无线等
		p->byModuleType	= ModeType[byFailCnt%5]; 
		if(++byFailCnt > 50)
		{
			OpenRouter();
			byFailCnt = 0;
		}
		return FALSE;
	}
	byFailCnt	= 0;
	FreshRTSta(RTST_IDENTIFYOK, NULLP, NULLP, NULLP);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : PauseTx
//	函数功能 : CAC忙时暂停发送n秒
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年5月7日
//	返 回 值 : void
//	参数说明 : DWORD dwSeconds
///////////////////////////////////////////////////////////////
void PauseTx(DWORD dwSeconds)
{
TRouter *p=(TRouter *)GethApp();

	p->dwPauseTmStamp = indw(MREG_Y2KSECS);
	p->dwPauseTm = dwSeconds;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxPaused
//	函数功能 : 是否处于发送暂停状态（CAC忙时）
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年5月7日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxPaused(void)
{
TRouter *p=(TRouter *)GethApp();
DWORD dwNow=indw(MREG_Y2KSECS);

	if(p->dwPauseTmStamp == 0)
		return FALSE;
	COMPARECHK(p->dwPauseTmStamp,dwNow);
	if( (DWORD)(dwNow-p->dwPauseTmStamp) > p->dwPauseTm )
	{
		p->dwPauseTmStamp = 0;
		p->dwPauseTm = 0;
		return FALSE;
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DealFoundCll
//	函数功能 : 处理载波从节点主动上报
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年12月24日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf
///////////////////////////////////////////////////////////////
void DealFoundCll(BYTE *pBuf)
{
TRouterInfo *pRInfo=GetRouterInfo();
BYTE byNo,byRule,byLen=0,byCllNum,bySubSum,bySubNum,byDevType,byNo2;
WORD wAddrEx,wCllAddrEx;
DWORD dwAddr,dwCllAddr;
BYTE CllAddr[6]={0};
//68 3F 00 C1 00 01 31 FF 00 05 06 08 00 
//01 99 00 35 05 14 20 00 FF FF 00 05 05 03 90 00 00 00 00 02 10 90 00 00 00 00 02 21 90 00 00 00 00 02 30 00 00 00 00 00 02 99 99 00 00 00 00 02 65 16
//68 23 00 C1 00 01 31 FF 00 CE 06 08 00 
//01 06 00 03 13 99 00 00 FF FF 00 01 01 78 56 34 12 00 00 02 9A 16
	byCllNum = pBuf[byLen++]; //上报从节点数量（采集器）
	for(byNo=0; byNo<byCllNum; byNo++)
	{
		dwCllAddr = MDW(pBuf[byLen+3],pBuf[byLen+2],pBuf[byLen+1],pBuf[byLen]);
		byLen += 4;
		wCllAddrEx = MW(pBuf[byLen+1],pBuf[byLen]);
		byLen += 2;
		byLen ++;	//跳过协议类型
		byLen += 2; //跳过序号
		byDevType = pBuf[byLen++]; //设备类型
		bySubSum = pBuf[byLen++];  //下接从节点总数
		bySubNum = pBuf[byLen++];  //本帧传输下接从节点数量（电表）
		for(byNo2=0; byNo2<bySubNum; byNo2++)
		{
			dwAddr = MDW(pBuf[byLen+3],pBuf[byLen+2],pBuf[byLen+1],pBuf[byLen]);
			byLen += 4;
			wAddrEx = MW(pBuf[byLen+1],pBuf[byLen]);
			byLen += 2;
			byRule = pBuf[byLen++];
			if(byDevType == 0) //采集器
			{
				if(WriteNewFound(dwAddr,wAddrEx,dwCllAddr,wCllAddrEx,byRule))
					pRInfo->wFoundNum ++;
			}
		}
		if((bySubSum==0) || (byDevType==0))
		{//空采集器
			MDDWW2Byte(dwCllAddr,wCllAddrEx,&CllAddr[0]);
			if(NULLP == pGetVirtualMP(CllAddr))
			{//该采集器(虚拟表)不存在
				if(WriteNewFound(0xEEEEEEEE,0xEEEE,dwCllAddr,wCllAddrEx,0))
					pRInfo->wFoundNum ++;
			}
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StartSearch
//	函数功能 : 启动表号搜索
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年12月24日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL StartSearch(void)
{
TRouterInfo *pRInfo=pRouterInfo;
TRouter *p=pAppRouter;
TSysCfg *pSysCfg=&gSysCfg;
TSysData *pSysData=gpSysData;
WORD wSearchMin=GetSerchPeriod();
BOOL bNeeedReCover=FALSE;

	p->dwOldSBTime	= gdwRunCount;
    if(p->byRouterStart)
	{
		StopRouter();
		bNeeedReCover	= TRUE;
	}
	if(TxAfn11_F5(&gSysTime,wSearchMin))
	{
		//新增表计数量清零
		pSysData->addNewMeterNum = 0;
		pRInfo->wFoundNum	= 0;
		pRInfo->dwSearchSTime = Time2Sec(&gSysTime);
		pRInfo->dwSearchETime = 0;
		pRInfo->byWork		= 2;	
		return TRUE;
	}
	pRInfo->byWork		= 0;	
	if(bNeeedReCover)
	{//出错时直接恢复路由
		ResumeRouter();		
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ClearRouterID698
//	函数功能 : 删除所有载波从节点
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2010年9月29日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ClearRouterID698(void)
{	
TRouter *p=pAppRouter;

	if(p->byRouterStart)
		StopRouter();
	if(p->fClearRouterID)
		return p->fClearRouterID();
	//参数区初始化
	return TxAfn01_F2();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StartRouter
//	函数功能 : 启动路由
//	处理过程 : 
//	备    注 : 从头开始抄表
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL StartRouter(void)
{
TRouter *p=pAppRouter;
TRouterInfo *pRInfo=pRouterInfo;

#if(MUSER == MAR_AN_HUI)
	//置采集器门节点抄读标志
	if((p->byCause == 0) //上电时抄采集器门节点事件
		||((p->byCause==0xFF) && (gSysTime.Day==10))) //例行抄表仅每月10日抄采集器门节点事件
	{
		SetAllCllFlag(0);
	}
#endif
	FreshRTSta(RTST_START, NULLP, NULLP, NULLP);
	//仅支持集中器主导的抄表模式
	if(pRInfo->byCBMode == 0x01)
	{		
		TxAfn12_F2();			//暂停路由
		pRInfo->dwSTime		= Time2Sec(&gSysTime)+2;
		pRInfo->dwETime		= 0;
		pRInfo->byResult	= 0;
		p->byRouterStart	= TRUE;
		FreshRTSta(RTST_START, 0, NULLP, 1);
		return TRUE;
	}
	//支持路由主导的抄表模式
	if(TxAfn12_F1())
	{
		pRInfo->dwSTime		= Time2Sec(&gSysTime)+2;
		pRInfo->dwETime		= 0;
		pRInfo->byResult	= 0;
		p->byRouterStart	= TRUE;
		FreshRTSta(RTST_START, 0, NULLP, 1);
		return TRUE;
	}
	FreshRTSta(RTST_START, 0, NULLP, 2);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StopRouter
//	函数功能 : 暂停路由
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL StopRouter(void)
{
TRouter *p=pAppRouter;
TRouterInfo *pRInfo=pRouterInfo;

	FreshRTSta(RTST_STOP, NULLP, NULLP, NULLP);
	//仅支持集中器主导的抄表模式
	if(pRInfo->byCBMode == 0x01)
	{
		p->byRouterStart = FALSE;
		FreshRTSta(RTST_STOP, 0, NULLP, 1);
		return TRUE;
	}
	else
	{
		if(TxAfn12_F2())
		{
			p->byRouterStart = FALSE;
			FreshRTSta(RTST_STOP, 0, NULLP, 1);
			return TRUE;
		}
	}
	FreshRTSta(RTST_STOP, 0, NULLP, 2);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ResumeRouter
//	函数功能 : 恢复路由
//	处理过程 : 
//	备    注 : 恢复抄表
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ResumeRouter(void)
{
TRouter *p=pAppRouter;
TRouterInfo *pRInfo=pRouterInfo;

	FreshRTSta(RTST_RESUME, NULLP, NULLP, NULLP);
	//仅支持集中器主导的抄表模式
	if(pRInfo->byCBMode == 0x01)
	{
		p->byRouterStart = TRUE;
		FreshRTSta(RTST_RESUME, 0, NULLP, 1);
		return TRUE;
	}
	if(TxAfn12_F3())
	{
		p->byRouterStart = TRUE;
		FreshRTSta(RTST_RESUME, 0, NULLP, 1);
		return TRUE;
	}
	FreshRTSta(RTST_RESUME, 0, NULLP, 2);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : startBroadcast
//	函数功能 : 广播校时
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月13日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL startBroadcast(TTime *pTime)
{
TRouter *p=pAppRouter;
TRouterInfo *pRInfo=GetRouterInfo();
BYTE byBuf[22],byLen,byI;
DWORD dwTime;
WORD wJSdata[2];
WORD wDelay=0;
BOOL bRc,bNeedReCover=FALSE;
TTime Time;
TMP *pMP;

	if(p->byRouterStart)
	{
		StopRouter();
		MySleep(3000);	//zhj 2015.5.22 鼎信要求暂停命令与广播命令之间最少间隔3秒
		bNeedReCover	= TRUE;
	}
	MySleep(20);
	byLen = 0;
	sys_CSGJSCfgRead(wJSdata);
	dwTime = Time2Sec(pTime);
	if(wJSdata[1] & BIT15)
		dwTime -= (wJSdata[1]&0x7FFF);
	else
		dwTime += (wJSdata[1]&0x7FFF);
	Sec2Time(dwTime,&Time);
	for(byI=0; byI<2; byI++)
	{
		//组广播校时帧
		byBuf[byLen++] = 0x02;	//2007版645 (新旧645校时命令相同)
		byBuf[byLen++] = 0x12;	//645原始报文长度
		byBuf[byLen++] = 0x68;
		if(wJSdata[0] == 0xFFFF)
		{
			byBuf[byLen++] = 0x99;
			byBuf[byLen++] = 0x99;
			byBuf[byLen++] = 0x99;
			byBuf[byLen++] = 0x99;
			byBuf[byLen++] = 0x99;
			byBuf[byLen++] = 0x99;
		}
		else
		{
			pMP = pGetMP(wJSdata[0]);
			if(NULLP == pMP)
				return;
			byBuf[byLen++] = LLBYTE(pMP->Cfg.Met.dwAddr);
			byBuf[byLen++] = LHBYTE(pMP->Cfg.Met.dwAddr);
			byBuf[byLen++] = HLBYTE(pMP->Cfg.Met.dwAddr);
			byBuf[byLen++] = HHBYTE(pMP->Cfg.Met.dwAddr);
			byBuf[byLen++] = LOBYTE(pMP->Cfg.Met.wAddrEx);
			byBuf[byLen++] = HIBYTE(pMP->Cfg.Met.wAddrEx);
		}
		byBuf[byLen++] = 0x68;
		byBuf[byLen++] = 0x08;
		byBuf[byLen++] = 0x06;
		byBuf[byLen++] = Bin2Bcd(Time.Sec) +0x33;
		byBuf[byLen++] = Bin2Bcd(Time.Min) +0x33;
		byBuf[byLen++] = Bin2Bcd(Time.Hour)+0x33;
		byBuf[byLen++] = Bin2Bcd(Time.Day) +0x33;
		byBuf[byLen++] = Bin2Bcd(Time.Mon) +0x33;
		byBuf[byLen++] = Bin2Bcd((BYTE)(Time.wYear%100))+0x33;
		byBuf[byLen++] = CheckSum(&byBuf[2],16);
		byBuf[byLen++] = 0x16;
		if(byI == 1)
			break;
		//修正广播延时
		if(!TxAfn03_F9(2,(BYTE)(byLen-2),&byBuf[2],&wDelay))
			break;
		if(wDelay)
		{
			dwTime = Time2Sec(&Time)+wDelay;
			Sec2Time(dwTime,&Time);
			byLen = 0;
		}
		else	break;
	}
	bRc = TxAfn05_F3(byLen,byBuf);
	p->byGBType = 0; //广播类型-校时
	if(bRc)
	{
		p->dwGBMaxDelay = (p->dwClockTime==0 ? 60:p->dwClockTime);
		p->dwGBMaxDelay *= 1000;
		p->dwGBMaxDelay	+= 2000;
		p->dwOldGBTime	= gdwRunCount;
		pRInfo->byWork	= 3;
	}
	else if(bNeedReCover)
	{//对时不成功，恢复路由以前状态
		ResumeRouter();
	}	
	return bRc;
}

BOOL BroadcastSearch(WORD wMins)
{
TRouter *p=pAppRouter;
BYTE byBuf[22],byLen;
BOOL bNeeReCover=FALSE;

    if(p->byRouterStart)
	{
		bNeeReCover	= TRUE;
		StopRouter();
	}
	byLen = 0;
	if(pRouterInfo->byChipType == MCHIP_TC)
	{//鼎信模块
		byBuf[byLen++] = 0x02;
		byBuf[byLen++] = 14;
		byBuf[byLen++] = 0x68;
		byBuf[byLen++] = 0xAA;
		byBuf[byLen++] = 0xAA;
		byBuf[byLen++] = 0xAA;
		byBuf[byLen++] = 0xAA;
		byBuf[byLen++] = 0xAA;
		byBuf[byLen++] = 0xAA;
		byBuf[byLen++] = 0x68;
		byBuf[byLen++] = 0x13;
		byBuf[byLen++] = 0x02;
		byBuf[byLen++] = LOBYTE(wMins)+0x33;
		byBuf[byLen++] = HIBYTE(wMins)+0x33;
		byBuf[byLen++] = CheckSum(&byBuf[2],12);
		byBuf[byLen++] = 0x16;
		TxAfn05_F3(byLen,byBuf);
		p->byGBType = 1; //广播类型-搜表
		p->dwGBMaxDelay = wMins*60;
		p->dwGBMaxDelay *= 1000;
		p->dwGBMaxDelay	+= 2000;
		p->dwOldGBTime	= gdwRunCount;
		
		pRouterInfo->byWork	= 3;
		Trace("启动广播搜表[%dmin]成功！",wMins);
		return TRUE; //广播完成(最长5min)才回复确认可能会超时
	}
	if(bNeeReCover)
		ResumeRouter();
	return FALSE;
}

//////////////////////////////////////////////////////////////////////
//	函 数 名 : WriteCllMeterRelayInfo
//	函数功能 : 写采集器下电表中继信息
//	处理过程 : 
//	备    注 : 
//	作    者 : zhj
//	时    间 : 2014年4月30日
//	返 回 值 : void
//	参数说明 : BYTE byRelayNum, BYTE byPhase, BYTE byCSQ -中继级别、相位、信号品质
//////////////////////////////////////////////////////////////////////
void WriteCllMeterRelayInfo(DWORD dwCllAddr, WORD wCllAddrEx, T376_2RxFm* pRxFm)
{
TGy *pGy=(TGy *)GethGy();
TMPInfo *pDI=pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
BYTE byCll[6];
TMP *pMP;

	MDDWW2Byte(dwCllAddr,wCllAddrEx,byCll);
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(!IsValidMeter(pMP))
			continue;
		if(0==memcmp(pMP->Cfg.Met.byCHLAddr,byCll,6))
		{
			//中继级别
			pMP->Cfg.Met.tMeterWork.byRelayDeep = (pRxFm->byInfoModule>>4);
			//发送相位及实测相位
			pMP->Cfg.Met.tMeterWork.byMFlag = ((pRxFm->byInfoChannel&0x03)<<4) + (pRxFm->byInfoPhase&0x0F);
			//接收及发送信号质量
			pMP->Cfg.Met.tMeterWork.byCSQ = pRxFm->byInfoSignal;
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DealInfoField
//	函数功能 : 处理信息域
//	处理过程 : 
//	备    注 : 解析抄表相位、中继、信号强度等信息
//	作    者 : 赵红军
//	时    间 : 2009年11月16日
//	返 回 值 : BYTE
//	参数说明 : T376_2RxFm* pRxFm
///////////////////////////////////////////////////////////////
BYTE DealInfoField(T376_2RxFm* pRxFm)
{
TRouter *p=(TRouter *)GethApp();
BYTE* pAddr=(BYTE*)(pRxFm+1);
DWORD dwAddr;
WORD wAddrEx;
TMP* pMP;

	//信道标识(0-不分信道 1-A相 2-B相 3-C相)
	p->byChanel = (pRxFm->byInfoChannel&0x0F)%4;
	//只处理与电表通信的帧
	if(((pRxFm->byInfoModule>>2)&0x01)==0)
		return 0;
	dwAddr  = MDW(pAddr[3],pAddr[2],pAddr[1],pAddr[0]);
	wAddrEx = MW(pAddr[5],pAddr[4]);
	if(IsCll(dwAddr,wAddrEx) && IsNeedCllAddr())
	{//本节点为采集器
		WriteCllMeterRelayInfo(dwAddr,wAddrEx,pRxFm);
	}
	else //本节点为电表
	{
		pMP = pGetMPEx(dwAddr,wAddrEx);
		if(NULL!=pMP)
		{
			//中继级别
			pMP->Cfg.Met.tMeterWork.byRelayDeep = (pRxFm->byInfoModule>>4);
			//发送相位及实测相位
			pMP->Cfg.Met.tMeterWork.byMFlag = ((pRxFm->byInfoChannel&0x03)<<4) + (pRxFm->byInfoPhase&0x0F);
			//接收及发送信号质量
			pMP->Cfg.Met.tMeterWork.byCSQ = pRxFm->byInfoSignal;
		}
	}

	return 12;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DT2Fn
//	函数功能 : 将信息类DT1/DT2转换为Fn
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月7日
//	返 回 值 : WORD
//	参数说明 : BYTE DT1,BYTE DT2
///////////////////////////////////////////////////////////////
WORD DT2Fn(BYTE DT1,BYTE DT2)
{
BYTE i,byMask;

	for(i=0;i<8;i++)
	{
		byMask = 1<<i;
		if(DT1&byMask)
			break;
	}
	return (i==8)?0xFF:(DT2*8+i+1);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsByCLL
//	函数功能 : 判断节点是否经采集器采集
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月20日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwAddr,
//				WORD wAddrEx
///////////////////////////////////////////////////////////////
BOOL IsByCLL(DWORD dwAddr,WORD wAddrEx)
{
TGy *pGy=pGyRouter;
WORD wNo,wMPNum=pGy->wMPNum;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
TMP *pMP;
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(NULLP == pMP)
			continue;
		if((dwAddr == pMP->Cfg.Met.dwAddr)&&(wAddrEx == pMP->Cfg.Met.wAddrEx))
		{
			if(!IsNullBuf(pMP->Cfg.Met.byCHLAddr,6))
				return TRUE;
			else
				return FALSE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : LoadFm645
//	函数功能 : 处理接收到的透明转发645帧
//	处理过程 : 
//	备    注 : 如转发表号经过采集器则重新组织报文 否则直接拷贝
//	作    者 : 赵红军
//	时    间 : 2009年12月8日
//	返 回 值 : BYTE				//处理长度
//	参数说明 : BYTE* pOutBuf,	//输出重组后的645帧
//				BYTE* pInBuf,	//输入的转发645帧
//				BYTE byLen		//输入的转发645帧长
///////////////////////////////////////////////////////////////
BYTE LoadFm645(BYTE* pOutBuf,BYTE* pInBuf,BYTE byLen)
{
TRouterInfo *pRInfo=pRouterInfo;
T645FmRx* pTxFm68=(T645FmRx*)pInBuf;
TMP* pMP;
#if(MUSER == MAR_AN_HUI)
BYTE aTmp[240];

	if(IsByCLL(pTxFm68->dwAddr,pTxFm68->wAddrEx) && IsNeedCllAddr())
#else
	if((pRInfo->byChipType==MCHIP_ES) && IsByCLL(pTxFm68->dwAddr,pTxFm68->wAddrEx) && IsNeedCllAddr())
#endif
	{
		memcpy(pOutBuf,pInBuf,byLen);
		pMP = pGetMPEx(pTxFm68->dwAddr,pTxFm68->wAddrEx);
		//采集器地址
		pOutBuf[1] = pMP->Cfg.Met.byCHLAddr[0];
		pOutBuf[2] = pMP->Cfg.Met.byCHLAddr[1];
		pOutBuf[3] = pMP->Cfg.Met.byCHLAddr[2];
		pOutBuf[4] = pMP->Cfg.Met.byCHLAddr[3];
		pOutBuf[5] = pMP->Cfg.Met.byCHLAddr[4];
		pOutBuf[6] = pMP->Cfg.Met.byCHLAddr[5];
		//Len
		pOutBuf[9] += 6;
#if(MUSER == MAR_AN_HUI) //安徽规约表地址在DI之前 东软协议表地址在DI之后
		//表地址
		if(pInBuf[9] < 240)
		{
			memcpy(aTmp, &pOutBuf[10], pInBuf[9]);
			memcpy(&pOutBuf[16], aTmp, pInBuf[9]);
		}
		pOutBuf[10] = LLBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[11] = LHBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[12] = HLBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[13] = HHBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[14] = LOBYTE(pTxFm68->wAddrEx)+ 0x33;
		pOutBuf[15] = HIBYTE(pTxFm68->wAddrEx)+ 0x33;
#else
		//表地址
		pOutBuf[10+pInBuf[9]+0] = LLBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[10+pInBuf[9]+1] = LHBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[10+pInBuf[9]+2] = HLBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[10+pInBuf[9]+3] = HHBYTE(pTxFm68->dwAddr) + 0x33;
		pOutBuf[10+pInBuf[9]+4] = LOBYTE(pTxFm68->wAddrEx)+ 0x33;
		pOutBuf[10+pInBuf[9]+5] = HIBYTE(pTxFm68->wAddrEx)+ 0x33;
#endif
		//Tail
		pOutBuf[10+pInBuf[9]+6] = CheckSum(pOutBuf,byLen+6-2);
		pOutBuf[10+pInBuf[9]+7] = 0x16;
		return (byLen+6);
	}
	else
	{
		memcpy(pOutBuf,pInBuf,byLen);
		return byLen;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DealCllRx
//	函数功能 : 处理带采集地址的转发响应报文
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年12月9日
//	返 回 值 : void
//	参数说明 : BYTE* pRx,BYTE byLen
//  示例报文 : 68 01 00 00 00 00 00 68 91 1E 33 32 34 33 B8 C6 44 33 33 9B 47 33 59 67 84 33 78 66 53 33 85 C8 67 33 88 38 33 33 33 33 D7 16
///////////////////////////////////////////////////////////////
void DealCllRx(BYTE* pRx,BYTE byLen)
{
DWORD dwAddr;
WORD wAddrEx;

	if(pRx[0]!=0x68 || pRx[7]!=0x68 || pRx[byLen-1]!=0x16)
		return;
#if(MUSER==MAR_AN_HUI)
	dwAddr  = DWSub33(MDW(pRx[13],pRx[12],pRx[11],pRx[10]));
	wAddrEx = WSub33(MW(pRx[15],pRx[14]));
#else
	dwAddr  = DWSub33(MDW(pRx[byLen-5],pRx[byLen-6],pRx[byLen-7],pRx[byLen-8]));
	wAddrEx = WSub33(MW(pRx[byLen-3],pRx[byLen-4]));
#endif
	if(NULL==pGetMPEx(dwAddr,wAddrEx))
		return;
	//Addr
	pRx[1] = LLBYTE(dwAddr);
	pRx[2] = LHBYTE(dwAddr);
	pRx[3] = HLBYTE(dwAddr);
	pRx[4] = HHBYTE(dwAddr);
	pRx[5] = LOBYTE(wAddrEx);
	pRx[6] = HIBYTE(wAddrEx);
	//Len
	pRx[9] -= 6;
#if(MUSER==MAR_AN_HUI)
	memcpy(&pRx[10],&pRx[16],pRx[9]);
#endif
	//Tail
	pRx[10+pRx[9]] = CheckSum(pRx,(BYTE)(byLen-8));
	pRx[10+pRx[9]+1] = 0x16;
}

BOOL IsTimeRelated(BYTE *pTxFm68)
{
T645FmRx07 *pFm=(T645FmRx07 *)pTxFm68;

	if((pFm->byCtrl==0x08) && (pFm->byDataLen==6)) //广播校时
		return TRUE;
	if((pFm->byCtrl==0x14) && (pFm->byDataLen==19) && (pFm->dwDI==0x3733343F)) //校时
		return TRUE;
#if(MUSER == MAR_ZHE_JIANG)
	if((pFm->dwDI == 0xc011)||(pFm->dwDI == 0x04000102))//请求时间时需要计算延时
		return TRUE;
#endif
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TransparentSend
//	函数功能 : 透明转发
//	处理过程 : 
//	备    注 : 透明转发影响信道号
//	作    者 : 赵红军
//	时    间 : 2009年12月9日
//	返 回 值 : BOOL
//	参数说明 : BYTE* Txd,BYTE byTxLen,		//发送报文
//				BYTE** pRec,BYTE* pbyRxLen	//接收报文
///////////////////////////////////////////////////////////////
BOOL TransparentSend(BYTE* Txd,BYTE byTxLen,BYTE** pRec,BYTE* pbyRxLen)
{
TRouter *p=pAppRouter;
T645FmRx* pTxFm68;
BYTE i,byBuf[120];
BYTE byRc,byLen=0,byChannel;
DWORD dwRLen,dwTmpAddr;
BYTE* pRx;
BOOL bByCll,bRc=FALSE,bTimeRelated,bFind=FALSE;
WORD wTmpAddrEx,wWait=20;
BYTE *pTrBuf=pGetTransBuf();
TTime Time;
	
	if(pPortRouter != GethPort()) //zhj 2014.8.20
		SM_P(MPV_ZBPORT);	
	//等待上次发送结束
	while(wWait --)
	{//13-F1抄表中不能插入转发命令
		MySleep(1000);
		if(p->byBusy == FALSE)
			break;		
	}
	//终止路由
	if(p->byRouterStart)
	{
		StopRouter();
		MySleep(3000);	//zhj 2015.5.22 鼎信要求暂停与广播之间最少间隔3秒 与透传之最少间隔2秒
	}
	byChannel	= p->byChanel;
	memset(pTrBuf,0,MAX_TRANS_BUF_SIZE);
	if(pRouterInfo->byChipType == MCHIP_TC)
	{//鼎信模块升级报文处理
		if( (Txd[0]==0x68) && (Txd[7]!=0x68) )
		{//376.2
			T376_2TxFm0 *pFm=(T376_2TxFm0 *)Txd;
			if(MAT_OK==TxCmd0(pFm->byAfn,DT2Fn(pFm->byDT1,pFm->byDT2),(BYTE*)(pFm+1),(BYTE)(pFm->wLen-15),10000,2,&pRx))
			{
				dwRLen = min(MW(pRx[2],pRx[1]),MAX_TRANS_BUF_SIZE);
				memcpy(pTrBuf,pRx,dwRLen);
				*pRec = pTrBuf;
				*pbyRxLen = (BYTE)dwRLen;				
				p->byChanel	= byChannel;
				if(pPortRouter != GethPort()) //zhj 2014.8.20
				{
					p->byTransReady		= TRUE;
					p->dwOldTransTime	= gdwRunCount;
					SM_V(MPV_ZBPORT);
				}				
				return TRUE;
			}
		}
	}
	//去掉FE
	for(i=0;i<(BYTE)(byTxLen-8);i++)
	{
		if((Txd[i]==0x68) && (Txd[i+7]==0x68))
		{
			bFind	= TRUE;
			break;
		}
	}
	if(bFind)
	{
		pTxFm68 = (T645FmRx*)&Txd[i];
		if((pTxFm68->byCtrl==0x08) && (pTxFm68->byDataLen==6)
#if (MUSER == MAR_ZHE_JIANG)
			&& (pTxFm68->dwAddr == 0x99999999) && (pTxFm68->wAddrEx == 0x9999)//浙江扩展，单点对时不判断会改成广播
#endif
		)
		{//广播命令
			Time.wMSec	= 0;
			Time.Sec	= Bcd2Bin((BYTE)(Txd[i+10]-0x33));
			Time.Min	= Bcd2Bin((BYTE)(Txd[i+11]-0x33));
			Time.Hour	= Bcd2Bin((BYTE)(Txd[i+12]-0x33));
			Time.Day	= Bcd2Bin((BYTE)(Txd[i+13]-0x33));
			Time.Mon	= Bcd2Bin((BYTE)(Txd[i+14]-0x33));
			Time.wYear	= Bcd2Bin((BYTE)(Txd[i+15]-0x33))+2000;
			if(TimeIsValid(&Time))
			{
				startBroadcast(&Time);
			}			
			p->byTransReady = FALSE;
			p->byChanel	= byChannel;			
			if(pPortRouter != GethPort()) //zhj 2014.8.20
			{
				p->byTransReady		= TRUE;
				p->dwOldTransTime	= gdwRunCount; //zhj 2015.5.22 鼎信要求广播与恢复命令最少间隔100秒
				SM_V(MPV_ZBPORT);			
			}	
			return FALSE;
		}
		if((pTxFm68->byCtrl==0x08) && (pTxFm68->byDataLen==6))
			byBuf[byLen++] = 0x0;
		else
			byBuf[byLen++] = (((pTxFm68->byCtrl&0x1F)>0x10)||((pTxFm68->byCtrl&0x1F) == 0x03)) ? 2:1;
		bTimeRelated = IsTimeRelated((BYTE*)pTxFm68);
		byBuf[byLen++] = bTimeRelated; //通信延时相关性标志
		byBuf[byLen++] = 0;
		bByCll = IsByCLL(pTxFm68->dwAddr,pTxFm68->wAddrEx) && IsNeedCllAddr();
#if(MUSER == MAR_AN_HUI)
		byBuf[byLen++] = bByCll?(byTxLen-i+6):(byTxLen-i);
#else
		byBuf[byLen++] = ((pRouterInfo->byChipType==MCHIP_ES)&&bByCll)?(byTxLen-i+6):(byTxLen-i);
#endif
		if((byTxLen-i)<sizeof(byBuf))
		{
			byLen += LoadFm645(&byBuf[byLen],(BYTE*)pTxFm68,(BYTE)(byTxLen-i));
		}
		CheckCllAddr(pTxFm68->dwAddr,pTxFm68->wAddrEx,&dwTmpAddr,&wTmpAddrEx);
		MySleep(500);
		FreshRTSta(RTST_TRANS, 0, 0, dwTmpAddr);
		byRc = TxAfn13_F1(dwTmpAddr,wTmpAddrEx,byBuf,byLen,&pRx,&dwRLen);
		if(byRc == MAT_OK)
		{
			FreshRTSta(RTST_TRANS, 0, 1, dwTmpAddr);
			//Trace("透转发成功!");
			dwRLen = min(dwRLen,MAX_TRANS_BUF_SIZE);
			memcpy(pTrBuf,pRx,dwRLen);
#if(MUSER == MAR_AN_HUI)
			if(IsByCLL(pTxFm68->dwAddr,pTxFm68->wAddrEx) && IsNeedCllAddr())
#else
			if((pRouterInfo->byChipType==MCHIP_ES) && bByCll)
#endif
			{
				DealCllRx(pTrBuf,(BYTE)dwRLen);
				dwRLen -= 6;
			}
			*pRec = pTrBuf;
			*pbyRxLen = (BYTE)dwRLen;
			bRc = TRUE;
		}
		else
			FreshRTSta(RTST_TRANS, 0, 2, dwTmpAddr);
	}
	p->byChanel	= byChannel;
	if(pPortRouter != GethPort()) //zhj 2014.8.20
	{
		p->dwOldTransTime	= gdwRunCount;
		p->byTransReady		= TRUE;
		SM_V(MPV_ZBPORT);
	}
	return bRc;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DirectReadRouter
//	函数功能 : 直抄电表
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月13日
//	返 回 值 : BYTE-0:不能转发 1:接收超时 2:接收错误 3:接收确认 
//					4:接收否认 5:接收数据
//	参数说明 : BYTE byRule,	//0-97版, 1-07版
//				DWORD dwAddr,WORD wAddrEx,DWORD dwDI
//				BYTE** pRec,BYTE* pbyRxLen 返回的68帧
///////////////////////////////////////////////////////////////
BYTE DirectReadRouter(BYTE byRule,DWORD dwAddr,WORD wAddrEx,DWORD dwDI,BYTE** pRec,BYTE* pbyRxLen)
{
BYTE byTxd[20]={0};
T645Fm *pHead=(T645Fm *)byTxd;
WORD wLen=sizeof(T645Fm);
BYTE byTimes=2;

	pHead->byS68  = pHead->byE68 = 0x68;
	pHead->dwAddr = dwAddr;
	pHead->wAddEx = wAddrEx;
	if(byRule==0)
	{
		pHead->byCtrl = 0x01;
		pHead->byDLen  = 0x02;
		byTxd[wLen++] = LLBYTE(dwDI) + 0x33;
		byTxd[wLen++] = LHBYTE(dwDI) + 0x33;
	}
	else
	{
		pHead->byCtrl = 0x11;
		pHead->byDLen  = 0x04;
		byTxd[wLen++] = LLBYTE(dwDI) + 0x33;
		byTxd[wLen++] = LHBYTE(dwDI) + 0x33;
		byTxd[wLen++] = HLBYTE(dwDI) + 0x33;
		byTxd[wLen++] = HHBYTE(dwDI) + 0x33;
	}
	byTxd[wLen++] = CheckSum(byTxd,wLen);
	byTxd[wLen++] = 0x16;
	while(byTimes--)
	{
		if(TransparentSend(byTxd,(BYTE)wLen,pRec,pbyRxLen))
		{
			if((*pbyRxLen) < 13)
				return 2;
			while((*pRec)[0]!=0x68 && (*pbyRxLen)>0)
			{
				(*pRec) ++;
				(*pbyRxLen) --;
			}
			pHead = (T645Fm *)*pRec;
			if(pHead->byS68 != 0x68 || pHead->byE68 != 0x68)
				return 2;
			if(!IsCll(pHead->dwAddr, pHead->wAddEx))
			{
				if(pHead->dwAddr != dwAddr || pHead->wAddEx != wAddrEx)
					return 2;
			}
			if((*pRec)[pHead->byDLen+11] != 0x16)
				return 2;
			if(pHead->byCtrl == 0xC1 || pHead->byCtrl == 0xD1)
				return 4;
			if(byRule==0)
			{
				if(WSub33(MW((*pRec)[11],(*pRec)[10])) != LOWORD(dwDI))
					return 2;
			}
			else
			{
#if(MUSER == MAR_AN_HUI)
				if(IsCll(pHead->dwAddr, pHead->wAddEx) && IsNeedCllAddr())
				{
					if(DWSub33(MDW((*pRec)[19],(*pRec)[18],(*pRec)[17],(*pRec)[16])) != dwDI)
						return 2;
				}
				else
#endif
				if(DWSub33(MDW((*pRec)[13],(*pRec)[12],(*pRec)[11],(*pRec)[10])) != dwDI)
					return 2;
			}

			if(pHead->byCtrl != 0x81 && pHead->byCtrl != 0x91 && pHead->byCtrl != 0xB1)
				return 2;
			//返回数据
			return 5;
		}
	}
	return 1;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : InitMainID
//	函数功能 : 根据终端地址生成主节点地址
//	处理过程 : 
//	备    注 : 主节点地址低8位取终端地址的BCD码 高4位取行政区划码
//	作    者 : 赵红军
//	时    间 : 2010年10月25日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void InitMainID(void)
{
TSysCfg *pCfg=&gSysCfg;
TRouterInfo *pRInfo=GetRouterInfo();
BYTE *pBuf=pRInfo->szMainNet;
DWORD dwAddr;

	if(IsNullBuf(pRInfo->szMainNet,6))
	{
		dwAddr = DWBin2Bcd(pCfg->dwFKAddr);
		COMPARECHK0(dwAddr,0x77777777);
		pBuf[0] = 0;	//鼎信建议尽量缩短主节点地址有效长度
		pBuf[1] = 0;	//鼎信建议尽量缩短主节点地址有效长度
		pBuf[2] = HHBYTE(dwAddr);
		pBuf[3] = HLBYTE(dwAddr);
		pBuf[4] = LHBYTE(dwAddr);
		pBuf[5] = LLBYTE(dwAddr);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OpenRouter
//	函数功能 : 模块硬复位
//	处理过程 : 
//	备    注 : 断电、上电
//	作    者 : Administrator
//	时    间 : 2012年12月27日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void OpenRouter(void)
{
	gpioSet(ZB_RESET,OFF);
	MySleep(1000);
	gpioSet(ZB_RESET,ON);
	if(pAppRouter != NULL)
	{//复位后登陆复归
		TGyCfg *pGyCfg=GetGyCfg();
		pGyCfg->wRxDelayMax		= MAX_FRAME_DEALY;	
		pAppRouter->dwLastResetTime	= gdwRunCount;
		pAppRouter->bLogon		= FALSE;
		pAppRouter->byStatus	= MST_RTCHK;
		pAppRouter->byInitStep	= 0;//jjy
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ResetCollect
//	函数功能 : 重新抄表
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年12月26日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ResetCollect(void)
{
TRouter *p=pAppRouter;
BYTE byWaitSec=10;

	SM_P(MPV_ZBPORT);
	if(p->byStatus == MST_WORK)
	{	
		p->byInitStep	= 0;
		p->byStatus		= MST_INIT;
		while(byWaitSec --)
		{//13-F1抄表中不能插入转发命令
			MySleep(1000);
			if(p->byBusy == FALSE)
				break;		
		}
		if(p->byRouterStart)
		{
			StopRouter();
			MySleep(500);
		}	
	}
	SM_V(MPV_ZBPORT);
}

/////////////////////////////////////////////////////////////////
//	函 数 名 : ResetCollectEx2
//	函数功能 : 选择性重新抄表
//	处理过程 : 
//	备    注 : 北京扩展
//	作    者 : Administrator
//	时    间 : 2012年9月12日
//	返 回 值 : void
//	参数说明 : BYTE byType ：0－抄全部 1－仅抄实时 2－仅抄日冻结
//	                         3－重新组网抄表 4－周期抄表(重点用户)
/////////////////////////////////////////////////////////////////
void ResetCollectEx2(BYTE byType)
{
TRouterInfo *pRInfo=pRouterInfo;
TRouter *p=pAppRouter;
BYTE byWaitSec=30;

	if(p->byStatus != MST_WORK)
		return;
	p->byStatus	= MST_REST;
	while(byWaitSec --)
	{//13-F1抄表中不能插入转发命令
		MySleep(1000);
		if(p->byBusy == FALSE)
			break;		
	}
	if(p->byRouterStart)
	{
		StopRouter();
		MySleep(500);
	}
	p->byCause = byType+2; //人工触发重新抄表
}

BYTE stopZBPort(void)
{//由上一级控制PV
TRouter *p=pAppRouter;
BYTE byWaitSec=120;	

	while(byWaitSec --)
	{
		if(p->byStatus == MST_WORK)
			break;
	}
	byWaitSec		= 30;
	p->dwOldTransTime = gdwRunCount;
	p->byTransReady = TRUE;
	MySleep(2000);
	while(byWaitSec --)
	{//13-F1抄表中不能插入转发命令
		MySleep(1000);
		if(p->byBusy == FALSE)
			break;		
	}
	if(p->byRouterStart)
	{
		StopRouter();
		MySleep(500);
		return 1;
	}		
	return 0;
}

void ResumeZBPort(BYTE byZBStatus)
{//由上一级控制PV
TRouter *p=pAppRouter;

	if(byZBStatus)
	{
		ResumeRouter();
	}
	p->byTransReady = 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetRouterInfo
//	函数功能 : 获取路由检测信息
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : TRouterInfo*
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GetRouterInfo(void)
{
	if(NULL == pRouterInfo)
		return NULL;
	return pRouterInfo;
}

TRouter* GetRouterApp(void)
{
	if(NULL == pAppRouter)
		return NULL;
	return pAppRouter;
}

HPARA GetRouterTask(void)
{
	if(NULL == pTKRouter)
		return NULL;
	return pTKRouter;
}

BYTE *pGetTransBuf(void)
{
	return pTransBuf;
}

TTx* GetRouterTx(void)
{
	return pTxRouter;
}

TRx* GetRouterRx(void)
{
	return pRxRouter;
}

TPort* GetRouterPort(void)
{
	return pPortRouter;
}

void SaveLastDI(DWORD dwDI)
{
TRouter *p=(TRouter *)GethApp();

	if(p->byChanel>3)
		return;
	p->dwLastDI[p->byChanel] = dwDI;
}

#if(MUSER == MAR_AN_HUI)
BYTE LoadCll645Fm(BYTE *pFm, DWORD dwCllAddr, WORD wCllAddrEx, DWORD dwAddr, WORD wAddrEx, DWORD dwDI)
{
BYTE byLen=0;
T645Fm *pHead=(T645Fm *)&pFm[4];

	pFm[byLen++] = 2; //规约
	pFm[byLen++] = 0; //通信延时相关性标志
	pFm[byLen++] = 0;
	pFm[byLen++] = 22; //长度
	pHead->byS68  = pHead->byE68 = 0x68;
	pHead->dwAddr = DWX86(dwCllAddr);
	pHead->wAddEx = WX86(wCllAddrEx);
	pHead->byCtrl = 0x11;
	pHead->byDLen = 6+4;
	byLen += sizeof(T645Fm);

	pFm[byLen++] = LLBYTE(dwAddr) + 0x33;
	pFm[byLen++] = LHBYTE(dwAddr) + 0x33;
	pFm[byLen++] = HLBYTE(dwAddr) + 0x33;
	pFm[byLen++] = HHBYTE(dwAddr) + 0x33;
	pFm[byLen++] = LOBYTE(wAddrEx) + 0x33;
	pFm[byLen++] = HIBYTE(wAddrEx) + 0x33;

	pFm[byLen++] = LLBYTE(dwDI) + 0x33;
	pFm[byLen++] = LHBYTE(dwDI) + 0x33;
	pFm[byLen++] = HLBYTE(dwDI) + 0x33;
	pFm[byLen++] = HHBYTE(dwDI) + 0x33;
	pFm[byLen++] = CheckSum(&pFm[4],byLen-4);
	pFm[byLen++] = 0x16;
	return byLen;
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : FC_SendData
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2011年7月5日
//	返 回 值 : void
//	参数说明 : DWORD dwDI
///////////////////////////////////////////////////////////////
void FC_SendData(DWORD dwDI)
{
TRouter *p=(TRouter *)GethApp();
TMP *pMP=pGetMP(GetMP());
BYTE Fm645[50]={0};
T645Fm *pHead=(T645Fm *)&Fm645[4];
DWORD dwAddr=GetAddr(),dwCllAddr;
WORD wAddrEx=GetAddrEx(),wCllAddrEx;
BOOL IS97Rule=Is97RuleDriv(); 
WORD wLen=0;
#if(MUSER == MAR_AN_HUI)
static DWORD dwOldCircle=0xFFFFFFFF;
static DWORD dwOldAddr=0;
static WORD wOldAddrEx=0;
BYTE FmCll645[50]={0};
DWORD dwNum=1;
#endif
#if(MUSER == MAR_HU_NAN)
TTime Time;
#endif

	if(pMP == NULLP)
		return;
	Fm645[wLen++] = IS97Rule ? 1:2;	//规约
	Fm645[wLen++] = 0; //通信延时相关性标志
	Fm645[wLen++] = 0;
	Fm645[wLen++] = IS97Rule ? 14:16; //长度
	pHead->byS68  = pHead->byE68 = 0x68;
	pHead->dwAddr = DWX86(dwAddr);
	pHead->wAddEx = WX86(wAddrEx);
	pHead->byCtrl = IS97Rule ? 0x01:0x11;
	pHead->byDLen = IS97Rule ? 2:4;
	wLen += sizeof(T645Fm);
	Fm645[wLen++] = LLBYTE(dwDI) + 0x33;
	Fm645[wLen++] = LHBYTE(dwDI) + 0x33;
	if(!IS97Rule)
	{		
		if((0x05060001 == (dwDI&0xFFFF00FF))&&(LHBYTE(dwDI) < 9))
		{//获得向前补抄的天数
			BYTE byFrzDay=mpGetBCFrzDays(PORT_ZB);
			dwDI	&= 0xFFFFFF00;
			dwDI	|= byFrzDay;
		}
		Fm645[wLen++]=HLBYTE(dwDI)+0x33;
		Fm645[wLen++]=HHBYTE(dwDI)+0x33;
#if(MUSER == MAR_HU_NAN) //湖南抄负荷曲线 zhj 2014.10.27
		if(dwDI == 0x06000001)
		{		
			WORD wDevNo;
			if((pMP->Cfg.Met.byUserType&0xF0) == 0x60)
				wDevNo	= MP2PubDev(GetMP())+20;				
			else
				wDevNo	= MP2VipDev(GetMP());
			if(wDevNo < (20+MAX_MULTIMETER_NUM))
			{
				Min2Time(Var.dwRunTime-1440, &Time);
				pHead->byDLen = 10;
				Fm645[wLen++]= 1 + 0x33; //1块
				Fm645[wLen++]= 0 + 0x33; //分
				Fm645[wLen++]= Bin2Bcd(gpSysData->abyHour[wDevNo]) + 0x33; //时
				Fm645[wLen++]= Bin2Bcd(Time.Day) + 0x33; //日
				Fm645[wLen++]= Bin2Bcd(Time.Mon) + 0x33; //月
				Fm645[wLen++]= Bin2Bcd((BYTE)(Time.wYear%100)) + 0x33; //年
			}
		}
#endif
	}
	Fm645[wLen++] = CheckSum(&Fm645[4],wLen-4);
	Fm645[wLen++] = 0x16;

	RT698_PortRxClear((TPort *)GethPort());
	//带采集器地址
	if(!IsNullBuf(pMP->Cfg.Met.byCHLAddr,6) && IsNeedCllAddr())
	{
		MDByte2DWW(pMP->Cfg.Met.byCHLAddr, &dwCllAddr, &wCllAddrEx);
#if(MUSER == MAR_AN_HUI) 
		if(CheckClearCLLFlag(dwCllAddr,wCllAddrEx,0))
		{
			wLen = LoadCll645Fm(FmCll645,dwCllAddr,wCllAddrEx,0xA5A5A5A5,0xA5A5,0x03300D01);
			Tx_698Fm1(dwCllAddr,wCllAddrEx,0,NULLP,AFN13,F1,FmCll645,(BYTE)wLen);
			//Trace("1. 最近1次开箱记录...");
			return;
		}
		if(CheckClearCLLFlag(dwCllAddr,wCllAddrEx,1))
		{
			wLen = LoadCll645Fm(FmCll645,dwCllAddr,wCllAddrEx,0xA5A5A5A5,0xA5A5,0x03300D00);
			Tx_698Fm1(dwCllAddr,wCllAddrEx,0,NULLP,AFN13,F1,FmCll645,(BYTE)wLen);
			//Trace("2. 抄开箱次数...");
			return;
		}
		if(CheckClearCLLFlag(dwCllAddr,wCllAddrEx,2))
		{
			ReadCll(dwCllAddr,wCllAddrEx,0,&dwNum);
			COMPARECHK(dwNum,10);
			wLen = LoadCll645Fm(FmCll645,dwCllAddr,wCllAddrEx,0xA5A5A5A5,0xA5A5,0x03300D00+dwNum);
			Tx_698Fm1(dwCllAddr,wCllAddrEx,0,NULLP,AFN13,F1,FmCll645,(BYTE)wLen);
			//Trace("3. 抄最近%d次开箱记录...",dwNum);
			return;
		}

		wLen = LoadCll645Fm(FmCll645,dwCllAddr,wCllAddrEx,dwAddr,wAddrEx,dwDI);
		Tx_698Fm1(dwCllAddr,wCllAddrEx,0,NULLP,AFN13,F1,FmCll645,(BYTE)wLen);
#else
		Tx_698Fm1(dwCllAddr,wCllAddrEx,0,NULLP,AFN13,F1,Fm645,(BYTE)wLen);
#endif
	}
	else
	{
		Tx_698Fm1(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,0,NULLP,AFN13,F1,Fm645,(BYTE)wLen);
	}	
	gdwPlcCJTime	= gdwRunCount; //zhj 2014.6.11
}

///////////////////////////////////////////////////////////////
//	函 数 名 : FC_TxMonitor
//	函数功能 : 集中器主导的抄表处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2010年7月5日
//	返 回 值 : void
//	参数说明 : void                                                                                                                                                                                     
///////////////////////////////////////////////////////////////
void FC_TxMonitor(void)
{
TRouter *p=(TRouter *)GethApp();
TGy *pGy=(TGy *)GethGy();
TRouterInfo *pRInfo=GetRouterInfo();
static WORD wOldMPNo=0;
WORD wMPNo=GetMP();
TMP *pMP=pGetMP(wMPNo);
DWORD dwTmp,dwDI,dwCount,dwNow=indw(MREG_Y2KSECS);
TGyCfg *pGyCfg;
BYTE byTmp;
TPort *pPort=(TPort *)GethPort();
#if(MUSER == MAR_HU_NAN)
WORD wDevNo;
#endif

	if(pRInfo->bySubMode)
	{//需要下发从节点地址
		if(pRInfo->wIDNum == 0)
			return;
	}
	CHECKPTR0(pGy);
	if(pGy->wMPNum==0)
		return;
	if(p->byRouterStart == FALSE)
		return;
	CHECKPTR0(pMP);
#if(MUSER==MAR_BEI_JING)
	if(p->byCause == 0xFF) //例行抄表
	{
		if(gSysTime.Hour >= 6)
			StopRouter();
	}	
#endif
	dwDI = GetSendDataDI();
	SaveLastDI(dwDI);
	if(dwDI == NULLP)
	{
		if(p->byTx)
		{
			//.查中继信息
			//.查从节点版本
			p->byTx = 0;
		}
		//一块表已抄读结束，切换到下一块表
		SwitchCheck(wMPNo);
		if(!mpDayFrzReqOver(pPort->byPhyNo,wMPNo,&dwTmp,&dwCount))		
		{			
			//补抄前x日冻结数据
			byTmp		= p->byCause;
			p->byCause	= 0;
			if(dwTmp > 1)
				ZBSetMPSFlag(wMPNo,BIT2);			
			else
				ZBSetMPSFlag(wMPNo,BIT1);			
			p->byCause	= byTmp;
		}
#if(MUSER == MAR_HU_NAN)
		if((dwTmp > 1) && (IsDlt645_07(pMP->Cfg.Met.wDrvID))
			&&(((pMP->Cfg.Met.byUserType&0xF0) == 0x60) || IsVipMP(wMPNo)))
		{//重点用户、上日冻结数据抄读结束、07规约			
			if((pMP->Cfg.Met.byUserType&0xF0) == 0x60)
				wDevNo	= MP2PubDev(wMPNo)+20;				
			else
				wDevNo	= MP2VipDev(wMPNo);
			//表内冻结曲线数据
			if((wDevNo < 32) && (wDevNo < (20+MAX_MULTIMETER_NUM))
				&& ((p->dwCurvCJFlag & (1<<wDevNo)) == 0))
			{				
				if(gpSysData->abyHour[wDevNo] < 24)
				{					
					SetSFlag(MSF_LOAD_PROFILE,0);
				}
				p->dwCurvCJFlag |= (1<<wDevNo);			
			}			
		}else 
#endif
		SetCJMPRealFlag(wMPNo,dwCount,dwTmp);		
#if(MUSER == MAR_ZHE_JIANG)
		if(IsNeedSetTime(wMPNo))
		{
			ZBSetTimeCheck(wMPNo);
		}
#endif
		SwitchToNext();		
		return;
	}
	if(p->byRetryCnt++>=3)
	{
		p->byRetryCnt = 0;
		if(p->byTx)
		{
			//.查中继信息
			p->byTx = 0;
		}
		if(pMP->Cfg.Met.tMeterWork.bySuccFlag == 0xFF)
		{
			pMP->Cfg.Met.tMeterWork.dwFailTime = dwNow;		//最近一次抄表失败时间
			if(pMP->Cfg.Met.tMeterWork.byFailNum < 255)
				pMP->Cfg.Met.tMeterWork.byFailNum ++;		//最近连续抄表失败次数
			if(pMP->Cfg.Met.tMeterWork.dwSuccTime >= dwNow) //最近一次抄表成功时间异常保护
				pMP->Cfg.Met.tMeterWork.dwSuccTime = 0;
		}
		SwitchToNext();		
		return;
	}
	if(wMPNo != 0xFFFF)
	{
		if(wMPNo != wOldMPNo)
		{//开始新节点
			pMP->Cfg.Met.tMeterWork.bySuccFlag = 0xFF;		//默认最近一次抄表失败
			wOldMPNo = wMPNo;
		}
	}
#if(MOS_MSVC && VC_DEBUG_645_ONLY)
	SIM_SendData(dwDI);
#else
	FC_SendData(dwDI);
	FreshRTSta(RTST_WORK, p->byChanel, 2, dwDI);
#endif
	p->byTx++; //发送计数
	p->byBusy = TRUE;
	pGyCfg=GetGyCfg();
	pGyCfg->wRxDelayMax	  = (pRInfo->wMaxTimeout<60)?pRInfo->wMaxTimeout*1000:60000; //对方最长等待时间 //zhj 2014.5.21
}

void TC_SendData2(DWORD dwAddr,WORD wAddrEx,DWORD dwDI)
{
BYTE Fm645[50]={0};
T645Fm *pHead=(T645Fm *)Fm645;
DWORD dwCllAddr;
WORD wCllAddrEx;
WORD wLen=sizeof(T645Fm);
TRouter *p=(TRouter *)GethApp();
BOOL IS97Rule = Is97RuleDriv();
TMP *pMP=pGetMP(GetMP());
#if(MUSER == MAR_HU_NAN)
TTime Time;
#endif

	if(!IsNullBuf(pMP->Cfg.Met.byCHLAddr,6) && IsNeedCllAddr())
	{
		MDByte2DWW(pMP->Cfg.Met.byCHLAddr, &dwCllAddr, &wCllAddrEx);
#if(MUSER == MAR_AN_HUI)
		pHead->byS68  = pHead->byE68 = 0x68;
		pHead->dwAddr = DWX86(dwCllAddr);
		pHead->wAddEx = WX86(wCllAddrEx);
		pHead->byCtrl =	IS97Rule	? 0x01:0x11;
		pHead->byDLen = IS97Rule	? 8:10;
		Fm645[wLen++] = LLBYTE(dwAddr)  + 0x33;
		Fm645[wLen++] = LHBYTE(dwAddr)  + 0x33;
		Fm645[wLen++] = HLBYTE(dwAddr)  + 0x33;
		Fm645[wLen++] = HHBYTE(dwAddr)  + 0x33;
		Fm645[wLen++] = LOBYTE(wAddrEx) + 0x33;
		Fm645[wLen++] = HIBYTE(wAddrEx) + 0x33;
		Fm645[wLen++] = LLBYTE(dwDI)    + 0x33;
		Fm645[wLen++] = LHBYTE(dwDI)    + 0x33;
		if(IS97Rule == FALSE)
		{
			Fm645[wLen++]= HLBYTE(dwDI) + 0x33;
			Fm645[wLen++]= HHBYTE(dwDI) + 0x33;
		}
		Fm645[wLen++] = CheckSum(Fm645,wLen);
		Fm645[wLen++] = 0x16;
		//回复抄读内容
		TxAfn14_F1(dwCllAddr,wCllAddrEx,MOP_READ,Fm645,(BYTE)wLen);
		FreshRTSta(RTST_WORK, p->byChanel, 2, dwDI);
		//Trace("[C-%x][%04x%08x][信道%d]抄读DI=%08x...",dwCllAddr,wAddrEx,dwAddr,p->byChanel,dwDI);
#else
		pHead->byS68  = pHead->byE68 = 0x68;
		pHead->dwAddr = DWX86(dwAddr);
		pHead->wAddEx = WX86(wAddrEx);
		pHead->byCtrl =	IS97Rule	? 0x01:0x11;
		pHead->byDLen = IS97Rule	? 2:4;
		Fm645[wLen++] = LLBYTE(dwDI)    + 0x33;
		Fm645[wLen++] = LHBYTE(dwDI)    + 0x33;
		if(IS97Rule == FALSE)
		{
			Fm645[wLen++]= HLBYTE(dwDI) + 0x33;
			Fm645[wLen++]= HHBYTE(dwDI) + 0x33;
		}
		Fm645[wLen++] = CheckSum(Fm645,wLen);
		Fm645[wLen++] = 0x16;
		//回复抄读内容
		TxAfn14_F1(dwCllAddr,wCllAddrEx,MOP_READ,Fm645,(BYTE)wLen);		
		FreshRTSta(RTST_WORK, p->byChanel, 2, dwDI);
#endif
	}
	else
	{
		pHead->byS68  = pHead->byE68 = 0x68;
		pHead->dwAddr = DWX86(dwAddr);
		pHead->wAddEx = WX86(wAddrEx);
		pHead->byCtrl = IS97Rule ? 0x01:0x11;
		pHead->byDLen = IS97Rule ? 2:4;
		if((0x05060001 == (dwDI&0xFFFF00FF))&&(LHBYTE(dwDI) < 9))		
		{
			BYTE byFrzDay=mpGetBCFrzDays(PORT_ZB);
			dwDI		&= 0xFFFFFF00;
			dwDI		|= byFrzDay;
		}
		Fm645[wLen++] = LLBYTE(dwDI) + 0x33;
		Fm645[wLen++] = LHBYTE(dwDI) + 0x33;
		if(IS97Rule == FALSE)
		{
			Fm645[wLen++]=HLBYTE(dwDI)+0x33;
			Fm645[wLen++]=HHBYTE(dwDI)+0x33;
	#if(MUSER == MAR_HU_NAN) //湖南抄负荷曲线 zhj 2014.10.27
			if(dwDI == 0x06000001)
			{
				WORD wDevNo;
				if((pMP->Cfg.Met.byUserType&0xF0) == 0x60)
					wDevNo	= MP2PubDev(GetMP())+20;				
				else
					wDevNo	= MP2VipDev(GetMP());
				if(wDevNo < (20+MAX_MULTIMETER_NUM))
				{
					Min2Time(Var.dwRunTime-1440, &Time);
					pHead->byDLen = 10;
					Fm645[wLen++]= 1 + 0x33; //1块
					Fm645[wLen++]= 0 + 0x33; //分
					Fm645[wLen++]= Bin2Bcd(gpSysData->abyHour[wDevNo]) + 0x33; //时
					Fm645[wLen++]= Bin2Bcd(Time.Day) + 0x33; //日
					Fm645[wLen++]= Bin2Bcd(Time.Mon) + 0x33; //月
					Fm645[wLen++]= Bin2Bcd((BYTE)(Time.wYear%100)) + 0x33; //年
				}
			}
	#endif
		}
		Fm645[wLen++] = CheckSum(Fm645,wLen);
		Fm645[wLen++] = 0x16;
		//回复抄读内容
		TxAfn14_F1(dwAddr,wAddrEx,MOP_READ,Fm645,(BYTE)wLen);
		FreshRTSta(RTST_WORK, p->byChanel, 2, dwDI);
	}
	gdwPlcCJTime	= gdwRunCount; //zhj 2014.6.11
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TC_SendData
//	函数功能 : 模块主导的抄表处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2011年4月26日
//	返 回 值 : void
//	参数说明 : DWORD dwDI
///////////////////////////////////////////////////////////////
void TC_SendData(DWORD dwDI)
{
DWORD dwAddr=GetAddr();
WORD wAddrEx=GetAddrEx();

	TC_SendData2(dwAddr,wAddrEx,dwDI);
}

//////////////////////////////////////////////////////////////////////
//	函 数 名 : TC_QueryDI
//	函数功能 : 处理“路由请求抄读内容”
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2011年4月26日
//	返 回 值 : void
//	参数说明 : DWORD dwAddr,WORD wAddrEx --载波从节点
//////////////////////////////////////////////////////////////////////
void TC_QueryDI(DWORD dwAddr,WORD wAddrEx)
{
	FreshRTSta(RTST_WORK, pAppRouter->byChanel, 1, dwAddr);
	if(IsCll(dwAddr,wAddrEx))
	{
		TC_QueryCllDI(dwAddr,wAddrEx);
	}
	else
	{
		TC_QueryMetDI(dwAddr,wAddrEx);
	}
}

void TC_QueryCllDI(DWORD dwIDAddr,WORD wIDAddrEx)
{
TGy *pGy=(TGy *)GethGy();
TRouter *p=(TRouter *)GethApp();
DWORD dwAddr,dwDI;
WORD wAddrEx,wMPNo;
TRouterInfo *pRInfo=GetRouterInfo();
static WORD wOldMPNo[4]={0};
TMP *pMP;
#if(MUSER == MAR_AN_HUI)
static DWORD dwOldCircle=0;
static DWORD dwOldAddr[4]={0};
static WORD wOldAddrEx[4]={0};
BYTE FmCll645[50]={0};
DWORD dwNum=1;
#endif
DWORD dwTmp,dwRound;
WORD wI;
BYTE byTmp;
BOOL bRc3;
TPort *pPort=(TPort*)GethPort();
#if(MUSER == MAR_HU_NAN)
WORD wDevNo;
#endif

	for(wI=0;wI<100;wI++)
	{//一个采集器下面最多100块表
		if(!GetCllMeter(dwIDAddr,wIDAddrEx,p->wCllSeqNo,&dwAddr,&wAddrEx))
		{
			TxAfn14_F1(dwIDAddr,wIDAddrEx,MOP_FAIL,NULL,0);
			p->wCllSeqNo = 0;
			FreshRTSta(RTST_WORK, p->byChanel, 4, dwAddr);
			return;
		}
		if(!SwitchToExAddr(dwAddr,wAddrEx))
		{//为什么回电表地址？？？？？？？？？？？？？？？
			TxAfn14_F1(dwAddr,wAddrEx,MOP_FAIL,NULL,0);
			FreshRTSta(RTST_WORK, p->byChanel, 4, dwAddr);
			return;
		}
#if(MUSER == MAR_AN_HUI) 	
		if(p->byChanel < 4)
		{//抄采集器开箱门事件
			if(CheckClearCLLFlag(dwIDAddr,wIDAddrEx,0))
			{
				TC_SendData2(0xA5A5A5A5,0xA5A5,0x03300D01);
				//Trace("[C-%x]1. 最近1次开箱记录...",dwIDAddr);
				return;
			}
			if(CheckClearCLLFlag(dwIDAddr,wIDAddrEx,1))
			{
				TC_SendData2(0xA5A5A5A5,0xA5A5,0x03300D00);
				//Trace("[C-%x]2. 抄开箱次数...",dwIDAddr);
				return;
			}
			if(CheckClearCLLFlag(dwIDAddr,wIDAddrEx,2))
			{
				ReadCll(dwIDAddr,wIDAddrEx,0,&dwNum);
				COMPARECHK(dwNum,10);
				TC_SendData2(0xA5A5A5A5,0xA5A5,0x03300D00+dwNum);
				//Trace("[C-%x]3. 抄最近%d次开箱记录...",dwNum,dwIDAddr);
				return;
			}
		}
#endif	
		pMP=pGetMPEx(dwAddr,wAddrEx);
		wMPNo = GetMPNo(pMP->Cfg.Met.wNo);
		if((wMPNo != 0xFFFF) && (p->byChanel<4))
		{
			if(wMPNo != wOldMPNo[p->byChanel])
			{//开始新节点
				pMP->Cfg.Met.tMeterWork.bySuccFlag = 0xFF; //默认最近一次抄表失败
				wOldMPNo[p->byChanel] = wMPNo;
			}
		}
		if(pMP->Cfg.Met.tMeterWork.byRetryCnt++ >= 3)
		{
			pMP->Cfg.Met.tMeterWork.byRetryCnt = 0;
			p->wCllSeqNo ++;
			continue;
		}
		dwDI = GetSendDataDI();
		if(dwDI != NULLP)
		{
			TC_SendData(dwDI);
		}
		else
		{//切换到下一块表
			p->wCllSeqNo ++;
			wMPNo	= GetMPNo(pMP->Cfg.Met.wNo);			
			if((wMPNo <= MAX_MP_NUM) && wMPNo)
				SwitchCheck(wMPNo);
			bRc3	= FALSE;	
			if(!mpDayFrzReqOver(pPort->byPhyNo,wMPNo,&dwTmp,&dwRound))		
			{//补采历史数据尚未请求结束						
				bRc3	= TRUE;
				//补抄前x日前看看实时数据是否已抄读结束				
				byTmp		= p->byCause;
				p->byCause	= 0;
				if(dwTmp > 1)
					ZBSetMPSFlag(wMPNo,BIT2);			
				else
					ZBSetMPSFlag(wMPNo,BIT1);			
				p->byCause	= byTmp;
			}
			else if(dwTmp <= MAX_BUCAI_DAYS) //补抄指定历史日数据也已经结束
				bRc3	= TRUE;
#if(MUSER == MAR_HU_NAN)
			wDevNo	= 0xFFFF;
			if(((dwTmp > 1) || (!bRc3))
				&& (IsDlt645_07(pMP->Cfg.Met.wDrvID))
				&&(((pMP->Cfg.Met.byUserType&0xF0) == 0x60) || IsVipMP(wMPNo)))
			{//重点用户、上日冻结数据抄读结束、07规约			
				if((pMP->Cfg.Met.byUserType&0xF0) == 0x60)
					wDevNo	= MP2PubDev(wMPNo)+20;				
				else
					wDevNo	= MP2VipDev(wMPNo);
			}
			//表内冻结曲线数据
			if((wDevNo < 32) && (wDevNo < (20+MAX_MULTIMETER_NUM))
				&& ((p->dwCurvCJFlag & (1<<wDevNo)) == 0))
			{				
				bRc3	= TRUE;
				if(gpSysData->abyHour[wDevNo] < 24)
				{
					SetSFlag(MSF_LOAD_PROFILE,0);
				}
				p->dwCurvCJFlag |= (1<<wDevNo);			
			}else
#endif			
			if(SetCJMPRealFlag(wMPNo,dwRound,dwTmp)) //zhj 2015.3.31
				bRc3 = TRUE;
	#if(MUSER == MAR_ZHE_JIANG)
			if(IsNeedSetTime(wMPNo))
			{
				bRc3	= TRUE;
				ZBSetTimeCheck(wMPNo);		
			}
	#endif		
		}
	}
	if(wI>=100)
	{
		TxAfn14_F1(dwIDAddr,wIDAddrEx,MOP_FAIL,NULL,0);
		p->wCllSeqNo = 0;
		FreshRTSta(RTST_WORK, p->byChanel, 4, dwAddr);
	}
}

void TC_QueryMetDI(DWORD dwAddr,WORD wAddrEx)
{
TRouter *p=(TRouter *)GethApp();
DWORD dwDI,dwNow=indw(MREG_Y2KSECS),dwTmp,dwRound;
TMP *pMP=pGetMPEx(dwAddr,wAddrEx);
TRouterInfo *pRInfo=GetRouterInfo();
WORD wMPNo;
#if(FUNC_METEREVENT)  //事件循环抄 zhj 2014.8.20
DWORD dwEvCycle=gSysCfgEx.dwBitConsole&BIT1;
#else
DWORD dwEvCycle=0;
#endif
BOOL bRc,bRc2,bRc3;
BYTE byTmp;
TPort *pPort=(TPort *)GethPort();
#if(MUSER == MAR_HU_NAN)
WORD wDevNo;
#endif

	bRc		= IsVirtualMP(dwAddr,wAddrEx);
	bRc2	= SwitchToExAddr(dwAddr,wAddrEx);
	if(bRc)
	{
		TxAfn14_F1(dwAddr,wAddrEx,MOP_SUCC,NULL,0);
		FreshRTSta(RTST_WORK, p->byChanel, 4, dwAddr);
		return;
	}
	if(!bRc2)
	{
		TxAfn14_F1(dwAddr,wAddrEx,MOP_FAIL,NULL,0);
		FreshRTSta(RTST_WORK, p->byChanel, 4, dwAddr);
		FreshIDPara(0);
		StopRouter();
		Trace("异常表号[%04x%08x]申请抄读触发节点同步！",wAddrEx,dwAddr);
		return;
	}
	CHECKPTR0(pMP);
	if((pRInfo->bySwitchMode&BIT0) == 0) //模块不切换
	{
		if(pMP->Cfg.Met.tMeterWork.byRetryCnt++ >= 3)
		{//抄表失败
			pMP->Cfg.Met.tMeterWork.byRetryCnt = 0;
			TxAfn14_F1(dwAddr,wAddrEx,MOP_FAIL,NULL,0);
			FreshRTSta(RTST_WORK, p->byChanel, 4, dwAddr);
			return;
		}
	}
#if(MUSER == MAR_ZHE_JIANG) //zhj 2014.11.29
	if(GetSFlag(MSF_CLR_EVFLAG,0))
	{
		ZJ_SendClr();
		return;
	}
#endif
	dwDI	= GetSendDataDI();
	wMPNo	= GetMPNo(pMP->Cfg.Met.wNo);
	if(dwDI == NULLP)
	{//本表抄完
		if((wMPNo <= MAX_MP_NUM) && wMPNo)
			SwitchCheck(wMPNo);
		bRc3	= FALSE;	
		if(!mpDayFrzReqOver(pPort->byPhyNo,wMPNo,&dwTmp,&dwRound))		
		{//补采历史数据尚未请求结束						
			bRc3	= TRUE;
			//补抄前x日前看看实时数据是否已抄读结束				
			byTmp		= p->byCause;
			p->byCause	= 0;
			if(dwTmp > 1)
				ZBSetMPSFlag(wMPNo,BIT2);			
			else
				ZBSetMPSFlag(wMPNo,BIT1);			
			p->byCause	= byTmp;
		}
		else if(dwTmp <= MAX_BUCAI_DAYS) //补抄指定历史日数据也已经结束
			bRc3	= TRUE;	
	#if(MUSER == MAR_HU_NAN)
		wDevNo	= 0xFFFF;
		if(((dwTmp > 1) || (!bRc3))
			&& (IsDlt645_07(pMP->Cfg.Met.wDrvID))
			&&(((pMP->Cfg.Met.byUserType&0xF0) == 0x60) || IsVipMP(wMPNo)))
		{//重点用户、上日冻结数据抄读结束、07规约			
			if((pMP->Cfg.Met.byUserType&0xF0) == 0x60)
				wDevNo	= MP2PubDev(wMPNo)+20;				
			else
				wDevNo	= MP2VipDev(wMPNo);
		}
		//表内冻结曲线数据
		if((wDevNo < 32) && (wDevNo < (20+MAX_MULTIMETER_NUM))
			&& ((p->dwCurvCJFlag & (1<<wDevNo)) == 0))
		{		
			bRc3	= TRUE;		
			if(gpSysData->abyHour[wDevNo] < 24)
			{					
				SetSFlag(MSF_LOAD_PROFILE,0);
			}
			p->dwCurvCJFlag |= (1<<wDevNo);			
		}else
#endif		//判断实时数据是否已抄读结束
		if(SetCJMPRealFlag(wMPNo,dwRound,dwTmp)) //zhj 2015.3.31
			bRc3 = TRUE;		
#if(MUSER == MAR_ZHE_JIANG)
		if(IsNeedSetTime(wMPNo))
		{
			bRc3	= TRUE;
			ZBSetTimeCheck(wMPNo);		
		}
#endif
		if(((gSysTime.Hour==0)&&(gSysTime.Min<5))	// zhj 2014.8.20
			|| IsNeedCJCurv(GetMP()) || dwEvCycle || bRc3)				
		{
			TxAfn14_F1(dwAddr,wAddrEx,MOP_FAIL,NULL,0);
			FreshRTSta(RTST_WORK, p->byChanel, 4, dwAddr);
		}
		else
		{
			TxAfn14_F1(dwAddr,wAddrEx,MOP_SUCC,NULL,0);
			FreshRTSta(RTST_WORK, p->byChanel, 5, dwAddr);		
		}
		return;
	}
	TC_SendData(dwDI);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StaFailInfo
//	函数功能 : 统计抄表失败信息
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年9月9日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void StaFailInfo(void)
{
TGy *pGy=(TGy *)GethGy();
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
DWORD dwToday=indw(MREG_Y2KSECS)/60/1440;
TMP *pMP;
BOOL bChanged=0;

	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP = pGetMP(pDI->wMPNo);
		if(pMP == NULLP)
			continue;
		//无效测量点
		if(pMP->byValid == 0)
			continue;
		if(pMP->Cfg.Met.tMeterWork.bySuccFlag != 1)
		{//最近一次抄表失败
			if(dwToday != (pMP->Cfg.Met.tMeterWork.dwSuccTime/60/1440))
			{//最近一次抄表成功时间不是今天
				if(++(pMP->Cfg.Met.tMeterWork.wFailDays) >= 3)
				{//补抄失败事件(3天后每天补报一个抄表失败事件)
					if(!IsVirtualMP(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))
					{
				#if(MD_GB2008)
						DWORD Para[6];
						Para[0]	= indw(MREG_Y2KSECS);
						Para[1]	= pDI->wMPNo;
						Para[2]	= pMP->Cfg.Met.tMeterWork.dwSuccTime;
						Para[3]	= pMP->Cfg.Met.tMeterWork.dwLastDD[0];
						Para[4]	= pMP->Cfg.Met.tMeterWork.dwLastDD[1];
						WriteEvent(39,ON,Para,5);
				#endif
					}
				}
				MeterFail(pDI->wMPNo);
				Trace("测量点%d连续%d天通信失败！",pDI->wMPNo,pMP->Cfg.Met.tMeterWork.wFailDays);
			}
			if(gSysCfg.bySearchOnOff==1) //搜表开启并更新F10
			{
				if(pMP->Cfg.Met.tMeterWork.wFailDays >= 30)
				{//连续30天通信失败则删除该测量点
					sys_DelMP(pDI->wMPNo);
					pMP->Cfg.Met.tMeterWork.bySuccFlag	= 0;
					Trace("30天通信失败删除MP%d !!",pDI->wMPNo);
					bChanged = 1;
					if(pDI->wMPNo < 1024) //F150测量点变更标志
						gpSysData->MPChange[pDI->wMPNo/8] |= 1<<(pDI->wMPNo%8);
				}
			}
		}
	}
#if(MD_GB2008)
	if(bChanged)
	{//参数变化写ERC3事件
		DWORD dwData[4];
		dwData[0] = indw(MREG_Y2KSECS);
		dwData[1] = gSysCfg.dwFKAddr;
		dwData[2] = 0x02010000; //00-F10
		dwData[3] = 0x20120000; //00-F150
		WriteEvent(3, ON, dwData, 4); //ERC3
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CallEvent
//	函数功能 : 召测电表主动上报事件
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年9月10日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void CallEvent(T376_2RxFm* pRxFm)
{
BYTE* pAddr=(BYTE*)(pRxFm+1);
DWORD dwAddr;
WORD wAddrEx;
TMP *pMP;
BYTE byRecLen,byStatus[10];
BYTE *pRec;

	//只处理与电表通信的帧
	if(((pRxFm->byInfoModule>>2)&0x01)==0)
		return;
	dwAddr  = MDW(pAddr[3],pAddr[2],pAddr[1],pAddr[0]);
	wAddrEx = MW(pAddr[5],pAddr[4]);
	pMP		= pGetMPEx(dwAddr,wAddrEx);
	CHECKPTR0(pMP);
	//只处理2007规约
	if(!IsDlt645_07(pMP->Cfg.Met.wDrvID))
		return;
	if(5 == DirectReadRouter(1,dwAddr,wAddrEx,0x04001501,&pRec,&byRecLen))
	{
		if(byRecLen < 12)
			return;
		memcpy(&byStatus[0],&pRec[14],10);
		Sub33(&byStatus[0],10);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RT_RecFile
//	函数功能 : 文件传输（模块升级）
//	处理过程 : 
//	备    注 : 
//	作    者 : zhj
//	时    间 : 2014年6月4日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pFile, //升级报文 指向文件标识
//				WORD *pwOkSegNo //接收成功段数标识
///////////////////////////////////////////////////////////////
BOOL RT_RecFile(BYTE *pFile, WORD wLen, WORD *pwOkSegNo)
{
TRouter *p=pAppRouter;
DWORD dwOKNo;
BYTE tmp[11]={0};

	if(p->byRouterStart)
	{
		StopRouter();
	}
	p->byTransReady		= TRUE;
	p->dwOldTransTime	= gdwRunCount;
	if(0 == MDW(pFile[8],pFile[7],pFile[6],pFile[5])) //帧头
	{
		TxAfn15_F1(11, tmp, &dwOKNo);
	}
	if(TxAfn15_F1(wLen, pFile, &dwOKNo))
	{
		*pwOkSegNo = (WORD)dwOKNo;
		return TRUE;
	}
	return FALSE;
}

#if(FUNC_METEREVENT) //电表事件主动上报 zhj 2014.8.20
///////////////////////////////////////////////////////////////
//	函 数 名 : DirectWriteRouter
//	函数功能 : 直设电表
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年8月20日
//	返 回 值 : BYTE-0:不能转发 1:接收超时 2:接收错误 3:接收确认 
//					4:接收否认 5:接收数据
//	参数说明 : BYTE byRule,	//0-97版, 1-07版
//				DWORD dwAddr,WORD wAddrEx,DWORD dwDI
//				BYTE** pRec,BYTE* pbyRxLen 返回的68帧
///////////////////////////////////////////////////////////////
BYTE DirectWriteRouter(BYTE byRule,DWORD dwAddr,WORD wAddrEx,DWORD dwDI,BYTE *pBuf,BYTE byLen,BYTE** pRec,BYTE* pbyRxLen)
{
BYTE byTxd[64]={0};
T645Fm *pHead=(T645Fm *)byTxd;
WORD wLen=sizeof(T645Fm);
BYTE byTimes=2,byI;
DWORD dwPsw=0x02000000,dwUsrID=0x12345678;;

	if(byLen > 40)
		return 0;
	pHead->byS68  = pHead->byE68 = 0x68;
	pHead->dwAddr = dwAddr;
	pHead->wAddEx = wAddrEx;
	if(byRule==0)
	{
		pHead->byCtrl = 0x04;
		pHead->byDLen  = 2+byLen;
		byTxd[wLen++] = LLBYTE(dwDI) + 0x33;
		byTxd[wLen++] = LHBYTE(dwDI) + 0x33;
		for(byI=0; byI<byLen&&byI<40; byI++)
			byTxd[wLen++] = pBuf[byI] + 0x33;
	}
	else
	{
		pHead->byCtrl = 0x14;
		pHead->byDLen  = 4+8+byLen;
		byTxd[wLen++] = LLBYTE(dwDI) + 0x33;
		byTxd[wLen++] = LHBYTE(dwDI) + 0x33;
		byTxd[wLen++] = HLBYTE(dwDI) + 0x33;
		byTxd[wLen++] = HHBYTE(dwDI) + 0x33;
		
		byTxd[wLen++] = HHBYTE(dwPsw) + 0x33;
		byTxd[wLen++] = HLBYTE(dwPsw) + 0x33;
		byTxd[wLen++] = LHBYTE(dwPsw) + 0x33;
		byTxd[wLen++] = LLBYTE(dwPsw) + 0x33;
		
		byTxd[wLen++] = LLBYTE(dwUsrID) + 0x33;
		byTxd[wLen++] = LHBYTE(dwUsrID) + 0x33;
		byTxd[wLen++] = HLBYTE(dwUsrID) + 0x33;
		byTxd[wLen++] = HHBYTE(dwUsrID) + 0x33;
		
		for(byI=0; byI<byLen&&byI<40; byI++)
			byTxd[wLen++] = pBuf[byI] + 0x33;
	}
	byTxd[wLen++] = CheckSum(byTxd,wLen);
	byTxd[wLen++] = 0x16;
	while(byTimes--)
	{
		if(TransparentSend(byTxd,(BYTE)wLen,pRec,pbyRxLen))
		{
			if((*pbyRxLen) < 12)
				return 2;
			while((*pRec)[0]!=0x68 && (*pbyRxLen)>0)
			{
				(*pRec) ++;
				(*pbyRxLen) --;
			}
			pHead = (T645Fm *)*pRec;
			if(pHead->byS68 != 0x68 || pHead->byE68 != 0x68)
				return 2;
			if(!IsCll(pHead->dwAddr, pHead->wAddEx))
			{
				if(pHead->dwAddr != dwAddr || pHead->wAddEx != wAddrEx)
					return 2;
			}
			if(pHead->byCtrl == 0xC4 || pHead->byCtrl == 0xD4)
				return 4;
			//返回数据
			if(pHead->byCtrl == 0x84 || pHead->byCtrl == 0x94 || pHead->byCtrl == 0xB4)
				return 3;
			return 2;
		}
	}
	return 1;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DealMetEvUp
//	函数功能 : 处理电表事件主动上报
//	处理过程 : 直抄方式
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年6月17日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL DealMetEvUp(WORD wMPNo, BYTE *pCfg, BYTE byEvNum)
{
TRouter *p=(TRouter *)GethApp();
BOOL bNeedResume=FALSE,byRc;
TMP *pMP=pGetMP(wMPNo);
STS_ZDSB_Cfg *pDIC=(STS_ZDSB_Cfg *)pCfg;
BYTE *pRx;
BYTE byRLen,byI,byTmp[12];
DWORD dwNum,dwAddr;
WORD wAddrEx;

	memset(byTmp,0xFF,12);
	CHECKPTR(pMP,FALSE);
	dwAddr	= pMP->Cfg.Met.dwAddr;
	wAddrEx = pMP->Cfg.Met.wAddrEx;
	if(p->byRouterStart)
	{
		StopRouter();
		bNeedResume = TRUE;
	}
	//复位主动上报状态字(最多复位2次)
	for(byI=0; byI<2; byI++)
	{
		if(pDIC->byBitNo < 96)
			byTmp[pDIC->byBitNo/8] &= ~(1<<(pDIC->byBitNo%8));
		byRc = DirectWriteRouter(1, dwAddr, wAddrEx, 0x04001503, byTmp, 12, &pRx, &byRLen);
		if((byRc == 3) || (byRc == 4))
			break;
	}
	//透传抄事件
	if(5 == DirectReadRouter(1, dwAddr, wAddrEx, pDIC->dwDI1, &pRx, &byRLen))
	{//抄次数
		dwNum = DWBcd2Bin(DWSub33(MDW(0x33,pRx[16],pRx[15],pRx[14])));
		InitZBMPEventCount(pDIC->byType,dwNum);
		if(5 == DirectReadRouter(1, dwAddr, wAddrEx, pDIC->dwDI2, &pRx, &byRLen))
		{//抄最近1次时间
			Rx_EventUp(pRx, byRLen);
			DecEvNum(wMPNo,pDIC->byType);
			if(byEvNum > 1)
			{
				if(5 == DirectReadRouter(1, dwAddr, wAddrEx, pDIC->dwDI2+1, &pRx, &byRLen))
				{//抄最近2次时间
					Rx_EventUp(pRx, byRLen);
					DecEvNum(wMPNo,pDIC->byType);
				}
			}
			p->byEventBufValid	= 1;
		}
	}
	if(bNeedResume)
		ResumeRouter();
	return TRUE;
}

void ZBEventBufDaemon(void)
{
TRouter *p=(TRouter *)GethApp();

	if(p->byEventBufValid)	
	{
		if(WriteMeterEvent(&p->ZBEventBuf))
		{
			p->byEventBufValid	= 0;
			memset(&p->ZBEventBuf,0,sizeof(TMeterEventBuf));
		}
	}
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : FreshRTSta
//	函数功能 : 刷新路由模块当前工作状态
//	处理过程 : 
//	备    注 : 用于路由监视，便于现场诊断
//	作    者 : 赵红军
//	时    间 : 2014年8月25日
//	返 回 值 : void
//	参数说明 : BYTE byRTSta,BYTE byCh,BYTE byChSta,DWORD dwPara
///////////////////////////////////////////////////////////////
void FreshRTSta(BYTE byRTSta, BYTE byCh, BYTE byChSta, DWORD dwPara)
{
TRouterInfo *p=pRouterInfo;
RTRunSta *pRS=(RTRunSta *)&p->tRTRunSta;

	pRS->byRTSta = byRTSta;
	if(byCh < 4)
	{
		pRS->CHSta[byCh].byChSta	= byChSta;
		pRS->CHSta[byCh].dwChPara	= dwPara;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StartPlcAutoSearch
//	函数功能 : 启动载波自动搜表
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年10月13日
//	返 回 值 : BOOL
//	参数说明 : BYTE byCause 0-定时启动 1-外部命令启动
///////////////////////////////////////////////////////////////
BOOL StartPlcAutoSearch(BYTE byCause)
{
TRouter *p=pAppRouter;
TRouterInfo *pRInfo=pRouterInfo;

	if(byCause == 0)
	{//定时搜表优先级低
		if(((pRInfo->byWork==3)&&(p->byGBType==1)) || (pRInfo->byWork==2))
		{//已经在搜表中
			Trace("收到载波搜表命令,上次搜表未结束!!!");
			return TRUE;
		}
	}
	pAppRouter->byNewRoundRegTime	= 0;
	pAppRouter->byFreshF10LaterFlag	= 0;
	pAppRouter->bySearchLaterFlag	= 0;
	pAppRouter->bySearchCause		= byCause;	//即时启动
	//启动搜表标识
	pAppRouter->byNewSearchTime		= 1;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetSerchPeriod
//	函数功能 : 获取搜表（注册）执行时间
//	处理过程 : 
//	备    注 : 定时搜表-120分钟 即时搜表-1轮:10分 2轮:20分 3轮:0
//	作    者 : 赵红军
//	时    间 : 2014年10月14日
//	返 回 值 : WORD -执行时间(分钟)
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD GetSerchPeriod(void)
{
TRouter *p=(TRouter *)GethApp();

	if(p->bySearchCause == 0)
	{//定时搜表
		if(0==GetMPNumByPort(PORT_ZB))
			return 0;
		else
			return 120;
	}
	else
	{//即时搜表
		return (p->bySerchRounds%3)*10;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetSerchDelay
//	函数功能 : 获取延时启动下轮注册（搜表）的时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年10月14日
//	返 回 值 : BYTE -延时启动时间（分钟）
//	参数说明 : void
///////////////////////////////////////////////////////////////
BYTE GetSerchDelay(void)
{
TRouter *p=(TRouter *)GethApp();

	switch(p->bySerchRounds)
	{
	case 2:		return 10;
	case 3:		return 17;
	default:	return 0;
	}
}

BOOL IsVirtualMP(DWORD dwAddr,WORD wAddrEx)
{
	return ((dwAddr==0xEEEEEEEE)&&(wAddrEx==0xEEEE));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DealAfn06_F5
//	函数功能 : 处理路由主动上报的电能表事件
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年11月24日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf
///////////////////////////////////////////////////////////////
void DealAfn06_F5(BYTE *pBuf)
{
BYTE byDevType,byProtocol,byRxLen;
BYTE byLen=0;

	byDevType  = pBuf[byLen++]; //从节点设备类型
	byProtocol = pBuf[byLen++]; //通信协议类型
	byRxLen	   = pBuf[byLen++]; //报文长度
	if(!ChkAndRec645Fm(byRxLen, &pBuf[byLen]))
	{
		Trace("路由上报电能表事件报文格式错误!");
	}
}


#if(MUSER == MAR_ZHE_JIANG)
void ZJ_SendClr(void)
{
BYTE Fm645[50]={0};
T645Fm *pHead=(T645Fm *)Fm645;
WORD wLen=sizeof(T645Fm);
DWORD dwAddr=GetAddr();
WORD wAddrEx=GetAddrEx();

	pHead->byS68  = pHead->byE68 = 0x68;
	pHead->dwAddr = DWX86(dwAddr);
	pHead->wAddEx = WX86(wAddrEx);
	pHead->byCtrl = 0x1E;
	pHead->byDLen = 8;
	Fm645[wLen++] = 0xC4 + 0x33;
	Fm645[wLen++] = LLBYTE(dwAddr) + 0x33;
	Fm645[wLen++] = LHBYTE(dwAddr) + 0x33;
	Fm645[wLen++] = HLBYTE(dwAddr) + 0x33;
	Fm645[wLen++] = HHBYTE(dwAddr) + 0x33;
	Fm645[wLen++] = LOBYTE(wAddrEx) + 0x33;
	Fm645[wLen++] = HIBYTE(wAddrEx) + 0x33;
	Fm645[wLen++] = 0x00 + 0x33;
	Fm645[wLen++] = CheckSum(Fm645,wLen);
	Fm645[wLen++] = 0x16;
	//回复抄读内容
	TxAfn14_F1(dwAddr,wAddrEx,MOP_READ,Fm645,(BYTE)wLen);
	SaveCurrentMSF(MSF_CLR_EVFLAG);
}
#endif
#endif