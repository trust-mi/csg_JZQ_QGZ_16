///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015.c
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.2
//	项目名称 :
//	操作系统 :Linux
//	备    注 :
//	历史记录 :
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#include <math.h>
#if(MD_CSG2015 == YES)
static BOOL Init( void );
static void RxMonitor( void );
static void TxMonitor( void );
static DWORD SearchOneFrame( HPARA hBuf, DWORD dwLen );
static void MakeZDSBFM(AFN_TYPE at, DWORD dwDI);
static DWORD dwAlmDI = 0;
extern BOOL bLocalWriteEnable;
DWORD g_dwLastOnLineTime,g_dwLastOffLineTime;	//最后一次在线,离线时间
DWORD g_dwCSG2015Flag = 0;						//作为维护南网和通讯南网之间协调使用
extern void taskCSGGetCJTime(BYTE byTaskNo,BYTE byType,TTime *pCjTime);
void TK_CSG2015(void)
{
	StdTaskEntry(Init, sizeof(TCSG2015));
}
///////////////////////////////////////////////////////////////
//	函 数 名 : IsJLPort
//	函数功能 : 判断是否是级联端口
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年3月19日
//	返 回 值 : BOOL
//	参数说明 : TPort *pPort
///////////////////////////////////////////////////////////////
static BOOL IsJLPort(TPort *pPort)
{
TSysCfg *pSysCfg=&gSysCfg;

	if(((BYTE)(pPort->byPhyNo-1) < MAX_485_NUM)
		&&(pPort->byType == MPT_SERIAL))
	{//485端口且该端口定义为级联规约		
		if(pSysCfg->PortSetCfg[pPort->byPhyNo-1].byFunc == 1) 
			return TRUE;
	}
	return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : IsSlaveBCPort
//	函数功能 : 判断是否是被抄端口（终端通过485连接，用于台区
//				电量抄取,具体概念见南网规约）
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年3月19日
//	返 回 值 : BOOL
//	参数说明 : TPort *pPort
///////////////////////////////////////////////////////////////
static BOOL IsSlaveBCPort(TPort *pPort)
{//从终端被抄口
TSysCfg *pSysCfg=&gSysCfg;

	if(((BYTE)(pPort->byPhyNo-1) < MAX_485_NUM)
			&&(pPort->byType == MPT_SERIAL))
	{//485端口,且该端口定义为南网规约
		if(pSysCfg->PortSetCfg[pPort->byPhyNo-1].byFunc == 3) 
			return TRUE;
	}
	return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : IsUpComm
//	函数功能 : 是否为上行帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年7月07日
//	返 回 值 : BOOL
//	参数说明 : (TCSG_FULL_FRAME_AFN_BASE *pAfnBase
///////////////////////////////////////////////////////////////
BOOL IsUpComm(TCSG_FULL_FRAME_AFN_BASE *pAfnBase)
{
	CHECKPTR(pAfnBase,FALSE)
		
		if (pAfnBase->pFrame->Ctrl.byCtrl & CTRL_DIR)
		{
			return TRUE;
		}
		
		return FALSE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : IsUpComm
//	函数功能 : 是否为下行帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年7月07日
//	返 回 值 : BOOL
//	参数说明 : TPort *pPort
///////////////////////////////////////////////////////////////
BOOL IsDwnComm(TCSG_FULL_FRAME_AFN_BASE *pAfnBase)
{
	CHECKPTR(pAfnBase,FALSE)
		
		if (pAfnBase->pFrame->Ctrl.byCtrl & CTRL_DIR)
		{
			return FALSE;
		}
		
		return TRUE;
}

BOOL Init(void)
{
TCSG2015 *p=(TCSG2015*)GethApp();
TPort *pPort=(TPort *)GethPort();
TGyCfg *pGyCfg = GetGyCfg();

	pGyCfg->wGyMode			= MGYM_SYS_MASTER;
	pGyCfg->wMinDevNum		= 0;
	pGyCfg->wRxdBufSize		= MAX_RXFM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TXDFM_SIZE+300;
	pGyCfg->wRxMiniChars	= MIN_RXFM_SIZE;
	pGyCfg->wTxdIdleTime	= 300;	//接收帧与发送帧间隔
	pGyCfg->wCommIdleTime	= 3000;	//字符最大间隔 
	pGyCfg->wRxDelayMax		= 0;	//对方最长等待时间
	if(GY_Init() !=TRUE)
		return FALSE;
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);	
	if(pPort->byType == MPT_ETHERNET)
	{
		p->byNeedXTLogIn		= 0x03;
		pGyCfg->wCommIdleTime	= 5000;		//字符最大间隔 
	}	
	else if(pPort->byPhyNo == MRF_PORT)
	{
		p->byNeedXTLogIn		= 0x03;
		pGyCfg->wCommIdleTime	= 20000;	//字符最大间隔 
	}
	else
	{
		TSysCfg *pSysCfg=&gSysCfg;
		if(IsJLPort(pPort))
		{
			DWORD dwTmp=pSysCfg->bySec_MTxTimeOut*1000;
			if(dwTmp == 0)
				dwTmp	= 20000;
			pGyCfg->wCommIdleTime	= (WORD)dwTmp;
		}
		else if(IsSlaveBCPort(pPort))
		{
			DWORD dwTmp=pSysCfg->bySec_STxTimeOut*1000;
			if(dwTmp == 0)
				dwTmp	= 20000;
			pGyCfg->wCommIdleTime	= (WORD)dwTmp;
		}		
		p->byNeedXTLogIn		= 0x00;
	}	
	p->dwLastAckTime		= 0;
	p->dwLastUpTime			= 0;
	p->AckInfo.pTxCtrl		= MemAlloc( sizeof(TCSGTxCtrl), MMID_ACKTX );
	p->UpInfo.pTxCtrl		= MemAlloc( sizeof(TCSGTxCtrl), MMID_UPTX );
	p->dwAttachLen			= 0;		//变长参数记录	
	p->bResetSystem = 0;	
	if( NULLP == p->UpInfo.pTxCtrl )
	{
		MemFree(p->AckInfo.pTxCtrl);
		p->AckInfo.pTxCtrl = NULLP;
		return FALSE;
	}
	//上次缓冲区的读指针备份初始化
	p->UpInfo.shCurRIndex	= -1;
	//上次级联轮询时间初始化
	p->dwLastJLReqTime = 0;
	//上次任务任务号的初始化（0：普通任务，1：中继任务）
	p->byLastAskedTaskNo[0]	=  1;
	p->byLastAskedTaskNo[1]	=  1;
	return TRUE;
}

DWORD SearchOneFrame( HPARA hBuf, DWORD dwLen )
{
TCSG_FULL_FRAME_AFN_BASE afnBase;
TCSG2015 *p=(TCSG2015*)GethApp();
BYTE *pBuf=(BYTE*)hBuf;
DWORD dwI,dwFrameSize;
BYTE byCheckSum;

	if(dwLen < MIN_RXFM_SIZE)
	{
		return FM_LESS;
	}
	for(dwI=0;(dwI<(dwLen-6));dwI++)
	{
		if((pBuf[dwI] == CSG_START_FLAG) && (pBuf[dwI+5] == CSG_START_FLAG))
			break;
	}
	if(dwI)
		return FM_ERR | dwI;
	switch( SmockRead( &afnBase, (BYTE*)hBuf ) )
	{
	case FR_NOT_START_FLAG://开始标识符错误
		return FM_ERR | 1;
	case FR_LEN_NOT_EQUAL: //长度不等
		return FM_ERR | 1;
	case FR_OK:
	default:
		break;
	}	
	dwFrameSize = GetFrameSize( &afnBase );
	if( dwFrameSize >= MAX_RXFM_SIZE)
	{
		return FM_ERR | 1;
	}
	if(dwLen < dwFrameSize)
		return FM_LESS;
	byCheckSum = CheckSum(&afnBase.pFrame->Ctrl.byCtrl, GetFrameLength(&afnBase) );	//判断校验和
	if(byCheckSum != afnBase.pTail->byCs )
	{
		return FM_ERR | 1;
	}	
	if( GetTpValid( &afnBase ))
	{//时间域有效		
		p->RxTp = *Tp( &afnBase );
		if ( p->RxTp.byAllowDelayTime != 0 )
		{//校验帧是否过期
			TTime Time;
			long nTimeDiff;
			GetTime(&Time);
			nTimeDiff	= abs( 
				(Bcd2Bin(p->RxTp.byDay)-(char)Time.Day)*86400
				+ (Bcd2Bin(p->RxTp.byHour)-(char)Time.Hour)*3600
				+ (Bcd2Bin(p->RxTp.byMin)-(char)Time.Min)*60
				+ ( Bcd2Bin(p->RxTp.bySec)-(char)Time.Sec )
				);
			if( nTimeDiff > (int)(p->RxTp.byAllowDelayTime*60) )
			{
				return FM_ERR | dwFrameSize; 
			}
		}		
	}
	//保存控制字
	p->RxCtrl = afnBase.pFrame->Ctrl;
	return FM_OK | dwFrameSize;
}

void RxMonitor(void)
{
TCSG_FULL_FRAME_AFN_BASE afnBase;
TCSG2015	*p=(TCSG2015*)GethApp();
TPort *pPort = (TPort*)GethPort();
AFN_TYPE at;
DWORD dwAreaCode,dwSAddr,dwFrameSize;
DWORD dwSAddrSelf = 0,dwAreaCodeSelf=0;	
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

 	if ( FR_OK != SmockRead( &afnBase, (BYTE*)GetRxFm() ) )
	{//格式错误
		return;
	}
	//判断控制域(方向错误)
	if(IsUpComm(&afnBase)
		&&(!IsJLPort(pPort)))
	{//非主/级联口不存在上报报文
		return;
	}	
	//控制域分析
	at	= GetAFNType( &afnBase );
	if((HLBYTE(pPort->Cfg.dwID) != PORT_INFRARED)
		&&(HLBYTE(pPort->Cfg.dwID) != PORT_232WEIHU)
		)
	{//非维护口		
		dwAreaCode = MDW(0,afnBase.pFrame->Addr.AreaCode[2],afnBase.pFrame->Addr.AreaCode[1],afnBase.pFrame->Addr.AreaCode[0]);
		dwSAddr	   = MDW(0,afnBase.pFrame->Addr.Addr[2],afnBase.pFrame->Addr.Addr[1],afnBase.pFrame->Addr.Addr[0]);
		sys_SysParaRead( BIT5, &dwAreaCodeSelf );
		dwAreaCodeSelf = DWBin2Bcd(dwAreaCodeSelf);
		sys_SysParaRead(BIT6, &dwSAddrSelf );		
		if((pPort->byType == MPT_ETHERNET)
			||(pPort->byPhyNo == MRF_PORT))
		{//先核实是否是上报口
			for(byI=0;byI<4;byI++)
			{
				if((pSysCfg->JLSCode[byI] == dwAreaCode)
					&&((pSysCfg->JLSlavePB[byI] == dwSAddr)||(dwSAddr == 0xFFFFFF)))
				{//是发往级联口的数据转存在中转缓冲区
					dwFrameSize = GetFrameSize( &afnBase );
					csgJLW_M2S((BYTE*)GetRxFm(),dwFrameSize);
					break;
				}
			}			
			//判断是否是发往本终端的报文
			if((0!=memcmp(&dwAreaCode,&dwAreaCodeSelf,3)) 
				|| ((0 != memcmp(&dwSAddr,&dwSAddrSelf,3)) && (dwSAddr != 0xFFFFFF)))
				return;
			if (dwSAddr == 0xFFFFFF)
			{//广播地址
				p->byRxAddrType = BIT0; 
			}
			else
			{//站地址
				p->byRxAddrType	= 0;	
			}
			if(0 == (afnBase.pFrame->dataHead.bySeq & CON))
			{
				//召唤数据时停止从终端上报检测
				CSGJL_SetSlaveUpStatus(FALSE);
				p->dwLastJLReqTime	= gdwRunCount;
			}
		}
		else
		{//级联口或被抄口
			if((0!=memcmp(&dwAreaCode,&dwAreaCodeSelf,3)) 
				|| ((0 != memcmp(&dwSAddr,&dwSAddrSelf,3)) && (dwSAddr != 0xFFFFFF)))
			{//非本终端报文
				if(IsJLPort(pPort))
				{//将数据转往上行端口(接收地址不同的只能是来自从终端的被动应答或主动上报)
					if(IsDwnComm(&afnBase))
						return;
					for(byI=0;byI<4;byI++)
					{
						if((pSysCfg->JLSCode[byI] == dwAreaCode)
							&&((pSysCfg->JLSlavePB[byI] == dwSAddr)))
						{
							break;
						}
					}
					if(byI >= 4)
						return;
					//从终端的上行报文
					if(at != AT_AFN_14)
					{//对主级联口，只有来自应答报文才上送
						dwFrameSize		= GetFrameSize( &afnBase );
						csgJLW_S2M((BYTE*)GetRxFm(),dwFrameSize);
						if(afnBase.pFrame->Ctrl.byCtrl & PRM)
						{//从终端的主动上报报文
							if((BYTE)((CSGJL_GetMStep() & 0x3F)-1) < 2)
								CSGJL_SetMStep(CSG_JL_NEED_SEND_CTRL);//转入流控制
						}
						else
						{//从终端的应答报文
							p->dwSAreaCode	= dwAreaCode;		
							p->dwSAddr		= dwSAddr;			
							CSGJL_SetCurCodeAddr(dwAreaCode,dwSAddr);
							//非广播报文
							if(dwSAddr != 0xFFFFFF)
								CSGJL_SetMTxNext(1);
						}	
						return;
					}					
				}
				else	return;
			}
			else if(IsUpComm(&afnBase))
				return;
			if (dwSAddr == 0xFFFFFF)
			{//广播地址
				p->byRxAddrType = BIT0; 
			}
			else
			{//站地址
				p->byRxAddrType	= 0;	
			}
		}		
	}	
	if( p->RxCtrl.byCtrl & PRM )
	{//对主站主动请求的处理(主站为启动站)
		if( (BYTE)(p->RxCtrl.byCtrl&CTRLCODE) == CC_PRM1_RESET )	
		{//如果是复位命令，需将FCB位置0
			p->RxCtrl.byCtrl	&= ~FCB;
		}
		SetLinkState2(pPort,S_LOG);
	}
	else if( (BYTE)(p->RxCtrl.byCtrl&CTRLCODE) == CC_PRM0_LINK )	
	{//如果是链路检测
		if(at == AT_AFN_00)
			SetLinkState2(pPort,S_LOG);
		p->dwLastAckTime = indw( MREG_Y2KSECS );
	}	
	//红外口在编程键未按下时禁止设置
	if((HLBYTE(pPort->Cfg.dwID) == PORT_INFRARED)
		&&(!bLocalWriteEnable)
		&&(at == AT_AFN_04))
		return;
	//最后一次在线时间
	if(p->dwLastLinkDI != 0xE0001002)
		p->dwLastOnTime	= indw(MREG_Y2KSECS);
	p->byXinTiaoCount	= 0;
	p->byNeedFmDelay	= 0;	
	//更新接收AFN
	p->byRxAFn	= at;
	if(IsSlaveBCPort(pPort))
	{
		if(AT_AFN_14 != at)
		{
			if(p->RxCtrl.byCtrl & PRM)
			{//来自主站的召唤
				p->byJLFramType	= 0;
			}
			else //来自对上报的确认
				p->byJLFramType	= 1;
		}
		p->byJLSDisTxNext	= 0;
	}	
	switch( at )
	{
	case AT_AFN_00:	DealAfn00( &afnBase );		return;	//确认
	case AT_AFN_04:	DealAfn04( &afnBase );		break;	//设置参数
//	case AT_AFN_06:	DealAfn06( &afnBase );		break;	//身份认证及密钥协商
	case AT_AFN_0A:	DealAfn0A( &afnBase );		break ;	//查询参数
	case AT_AFN_0C:	DealAfn0C( &afnBase );		break;	//请求1 类数据（实时数据）
	case AT_AFN_0D:	DealAfn0D( &afnBase );		break;	//请求2 类数据（历史数据）
	case AT_AFN_0E:	DealAfn0E( &afnBase );		break;	//请求3 类数据（事件数据）
	case AT_AFN_0F:	DealAfn0F( &afnBase );		break;	//文件传输
	case AT_AFN_10:	DealAfn10( &afnBase );		break;	//数据转发 11H~FFH 备用
	case AT_AFN_12:	DealAfn12( &afnBase );		break;	//读任务数据
	case AT_AFN_13:	DealAfn13( &afnBase );		break;	//读告警数据
	case AT_AFN_14:	DealAfn14( &afnBase );		break;	//级联命令
//	case AT_AFN_15:	DealAfn15( &afnBase );		break;	//用户自定义数据
	default:	return;
	}	
	//应答数据召唤
	csgCheckTxAckFM();
}

static void MakeLinkFram(DWORD dwDI)
{//心跳，登陆，退出登陆
TSysCfg *pSysCfg=&gSysCfg;
TCSG2015 *p=(TCSG2015*)GethApp();
TTx *pTx=(TTx *)GetTx();
TCSG_EXCEPT_TAIL *pFram=(TCSG_EXCEPT_TAIL *)pTx->pBuf;
DWORD dwAreaCode,dwAddr;
WORD wVer;
BYTE byFmLen=16;
BYTE *pBuf=&pFram->_byDataStartAddr;
TCSG_AFN02_E0001000_t SignCsg={0};
TCSG_AFN02_E0001001_t Heartbeat={0};
TTime Time;

	pFram->Head.byStart_1	= 0x68;
	pFram->Head.byStart_2	= 0x68;
	
	pFram->Ctrl.byCtrl		= (BYTE)(CTRL_DIR | PRM | CC_PRM1_LINK);
	pFram->Addr.byMAddr		= 0;
	sys_SysParaRead( BIT5, &dwAreaCode );
	dwAreaCode = DWBin2Bcd(dwAreaCode);
	memcpy(pFram->Addr.AreaCode,&dwAreaCode,3);
	sys_SysParaRead( BIT6, &dwAddr );
	memcpy(pFram->Addr.Addr,&dwAddr,3);
	pFram->dataUnitID.byDA1	= 0;
	pFram->dataUnitID.byDA2	= 0;
	pFram->dataUnitID.dwDI	= dwDI;

	pFram->dataHead.byAFN	= AT_AFN_02;
	pFram->dataHead.bySeq	=  (p->UpInfo.pTxCtrl->byPFC&PSEQ) | (FIR | FIN | CON);
	
	p->UpInfo.pTxCtrl->byPFC++;

	if(dwDI == 0xE0001000)
	{//登录	
		GetTime(&Time);
		++p->byLoginNum;		
		sys_CSGGetVer(BIT0,&wVer);
		SignCsg.wPVersion	= wVer;
		SignCsg.bySafeModule = SAFETYMODULE;
		CSG_DTToTimeSmHDMY(&SignCsg.LoginTime,&Time,TD21);
		memcpy(pBuf,&SignCsg,sizeof(TCSG_AFN02_E0001000_t));	
		byFmLen	+= sizeof(TCSG_AFN02_E0001000_t);
		pBuf	+= sizeof(TCSG_AFN02_E0001000_t);
	}
	else if(dwDI == 0xE0001001)
	{//心跳
		if(pSysCfg->byHreatTPFlag==1)
		{
			GetTime(&Time);
			CSG_DTToTimeSmHDMY(&Heartbeat.LoginTime,&Time,TD21);
			memcpy(pBuf,&Heartbeat,sizeof(TCSG_AFN02_E0001001_t));	
			byFmLen	+= sizeof(TCSG_AFN02_E0001001_t);
			pBuf	+= sizeof(TCSG_AFN02_E0001001_t);
		}
	}
	pFram->Head.wFmLen_1	= byFmLen;
	pFram->Head.wFmLen_2	= byFmLen;
	pBuf[0]					= CheckSum(&pFram->Ctrl.byCtrl,byFmLen);
	pBuf[1]					= 0x16;
	pTx->dwRptr				= 0;
	pTx->dwWptr				= byFmLen+8;
	p->dwLastLinkDI			= dwDI;
	p->dwLastUpTime			= indw(MREG_Y2KSECS);
}

static BOOL CheckFlowLmt( void )
{
DWORD dwCurFlow, dwFlowLmt=0, dwTime;
TCSG2015 *p=(TCSG2015*)GethApp();
DWORD dwCurTime=indw(MREG_Y2KSECS);
BYTE byLinkStat=GetLinkState();

	if(HIBYTE(Var.wModuleType) == MT_WIFI)
		return FALSE;
	if ((byLinkStat&S_LINK) == 0) 
	{//连接成功后检查流量
		return FALSE;
	}
	sys_SysParaReadEx( BIT0, &dwFlowLmt );
	if (dwFlowLmt == 0)
		return FALSE;	
	sys_ReadRSta( 8,1, &dwCurFlow );
	if (dwCurFlow >= dwFlowLmt)
	{//流量越限
		if(!(p->byFlowFlag&BIT7))
		{//不是短信激活
			if (!(p->byFlowFlag&BIT0))
			{//等待一个时间周期用于上报流量越限事件
				p->dwAutoOffTime = dwCurTime;				
				p->byFlowFlag	|= BIT0;
				return TRUE; //返回上报事件
			}
			else if (dwCurTime < (DWORD)(p->dwAutoOffTime+21)) 
			{//等20秒
				return TRUE;//等上报事件结束
			}
			if(!(p->byFlowFlag&BIT2))
			{
				p->dwAutoOffTime= dwCurTime;
				p->byFlowFlag	|= BIT2;
				MakeLinkFram(0xE0001002 );//退出登录
				return TRUE;
			}
			else
			{//等待 退出登录帧 发送
				if ( dwCurTime < p->dwAutoOffTime+41 ) 
				{//等待40秒
					return TRUE;
				}
				//超30秒
				p->dwAutoOffTime= dwCurTime;
				p->byFlowFlag	&= ~BIT2;
				csgMsg2Link( p, MSGR_LINK_CLOSE );
				Trace( "[超流量]退出登录超时，断开主站连接" );
				return TRUE;
			}
		}
		//运行至此还在线，说明是掉线后短信激活或"退出登录"还没有收到确认
		//短信激活，需判断无通讯时间
		if ((HIBYTE(Var.wModuleType)==MT_AT) 
			&&(LOBYTE(Var.wModuleType) == AT_PSTN))
		{
			dwTime = 180+p->dwLastOnTime;
		}
		else 
			dwTime = 60*max(p->byAutoOffLmt,3)+p->dwLastOnTime;
		if( p->byFlowFlag&BIT1 )
		{//已发送关闭消息，等待关闭
			if(dwCurTime > (DWORD)(p->dwAutoOffTime+20)) 
			{//超时20秒再发关闭消息
				p->dwAutoOffTime = dwCurTime;
				p->byFlowFlag &= ~BIT1;
				p->byFlowFlag &= ~BIT7;
				csgMsg2Link( p, MSGR_LINK_CLOSE );
				Trace( "退出登录超时，断开主站连接" );
			}
			return TRUE;
		}
		if ( dwCurTime>dwTime )
		{//自动断线
			p->byFlowFlag |= BIT1; //防止重发
			p->byFlowFlag &= ~BIT7;
			p->dwAutoOffTime = dwCurTime;
			MakeLinkFram(0xE0001002);//退出登录
			return TRUE;
		}
		return TRUE;
	}
	else
		p->byFlowFlag = 0;
	return FALSE;
}

TX_RESULT csgCheckTxAckFM(void)
{
TCSG2015 *p=(TCSG2015 *)GethApp();
TAckFMInfo	*pAckInfo;
TCSGTxCtrl	*pTxCtrl;
TTx *pTx = GetTx();
TPort *pPort = (TPort*)GethPort();
DWORD dwCurTime;
int nTime;
DWORD dwAckDelay=20;

	pAckInfo	= &p->AckInfo;
	pTxCtrl		= pAckInfo->pTxCtrl;
	dwCurTime	= indw( MREG_Y2KSECS );
	if ( pTx->dwRptr < pTx->dwWptr ) 
	{//底层没有发送完
		p->dwLastAckTime = dwCurTime;
		return TR_SENDING;
	}
	if ( pTxCtrl->byRIndex == pTxCtrl->byWIndex )
	{//无发送报文
		return TR_CAN_SEND;
	}
	//判断连续上报
	if (p->byNeedFmDelay && p->byJLSDisTxNext)
	{
		nTime = dwCurTime - p->dwLastUpTime; //与最后上传的时间差
		if ( ((DWORD)nTime<dwAckDelay) && (nTime>=0) )
		{//时间间隔太小
			return TR_SENDING;
		}
	}
	p->byNeedFmDelay	= 0;
	if((BYTE)(pTxCtrl->byWIndex - pTxCtrl->byRIndex) >= CSG_BUF_NUM )
	{
		pTxCtrl->byRIndex = pTxCtrl->byWIndex - CSG_BUF_NUM;
	}
	if (p->byRxAddrType & BIT0)
	{//广播地址
		p->byRxAddrType	= 0;
		if (pTxCtrl->byRIndex != pTxCtrl->byWIndex) 
		{
			pTxCtrl->byRIndex = pTxCtrl->byWIndex;
		}
		return TR_CAN_SEND;
	}	
	//从终端被抄口
	if(IsSlaveBCPort(pPort))
	{
		if(p->byJLSDisTxNext)
		{//是否处于下一帧的等待中
			TSysCfg *pSysCfg=&gSysCfg;
			DWORD dwTmp=pSysCfg->bySec_STxTimeOut*1000;
			if(dwTmp == 0)
				dwTmp	= 20000;
			if((DWORD)(gdwRunCount-p->dwLastJLSlaveTx) > dwTmp)
			{
				p->byJLSDisTxNext	= 0;
				pTxCtrl->byRIndex	= pTxCtrl->byWIndex;				
				return TR_CAN_SEND;
			}
			return TR_SENDING;
		}	
	}	
	if(pTxCtrl->GBTx[pTxCtrl->byRIndex%CSG_BUF_NUM].wLen < MAX_TXDFM_SIZE)
	{
		memcpy(pTx->pBuf, pTxCtrl->GBTx[pTxCtrl->byRIndex%CSG_BUF_NUM].Buf
			,pTxCtrl->GBTx[pTxCtrl->byRIndex%CSG_BUF_NUM].wLen);
		pTx->dwRptr		= 0;
		pTx->dwWptr		= pTxCtrl->GBTx[pTxCtrl->byRIndex%CSG_BUF_NUM].wLen;
		p->dwLastUpTime = dwCurTime;
		if(((pTx->pBuf[15] & FIN) == 0)&&(pTx->pBuf[0] == 0x68))
			p->byNeedFmDelay = 1;
		p->byJLSDisTxNext	= 1;
		p->dwLastJLSlaveTx	= gdwRunCount;
	}
	if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
		++pTxCtrl->byRIndex;

	return TR_SEND_NEW;
}

extern void TimeMOne(BYTE byFlag, BYTE byType,TTime *pTime);
void MakeZDSBFM(AFN_TYPE at, DWORD dwDI)
{
TCSG2015 *p=(TCSG2015*)GethApp();
TPort *pPort = (TPort*)GethPort();
TCSG_FULL_FRAME_AFN_BASE afnBaseUp; 
TCSG_DATA_SHELL_BASE shBaseUp; 
DWORD dwAlmCnt,dwI,dwJ,dwLSendTime;	//最后为上次发送时间和模拟的上报时间点
TCsgAlm tmpAlm;
TCSG_DATA_UNIT_ID tmpUID;
TCSG_DTField	tmpDTFiled;
TTask_Para		taskPara;
TTime			QTime,_QTime,UpTime,CjTime;
BOOL			bZDSBFrameSuc = FALSE;	//主动上报组帧成功

	if (WR_ERR == SmockWriteAFNup( p->UpInfo.pTxCtrl, &afnBaseUp, &shBaseUp, at, NULLP ))
	{
		return;
	}
	p->UpInfo.byAfn			= at;
	p->UpInfo.dwDISend		= dwDI;
	p->UpInfo.byRetryNum	= 0;	
	switch( at )
	{
	case AT_AFN_13: //告警
		dwAlmCnt = csgGetAlmNum(0x10FF,NULL,NULL);
		dwAlmCnt = (dwAlmCnt > MAX_ALM_PERUP)? MAX_ALM_PERUP: dwAlmCnt;		//每次最多上送MAX_ALM_PERUP条
		dwJ		= 0;	
		for ( dwI = 0; dwI < dwAlmCnt; dwI++ )
		{//对于每项告警
			if(csgReadAlm(0xFFFF,0x10FF,NULL,dwI,&tmpAlm))
			{
				dwDI = (DWORD)(tmpAlm.byAlmNo+0xE2000000);
				AddUnitID( NULLP, &shBaseUp, dwDI, tmpAlm.wMPNo,GetAfn13DISize(NULL,dwDI));
				MoveNext( &shBaseUp, ATE_UNIT_ID,dwDI);
				Alm2Buf(&tmpAlm,(BYTE*)Data(&shBaseUp));
				if(tmpAlm.byType == 22)
					SetAttachSize(tmpAlm.Ard.Ard22.byNum*sizeof(TSMeter));
				else if (tmpAlm.byType == 99)
					SetAttachSize(tmpAlm.Ard.Ard99.byNum*sizeof(TZone));
				MoveNext( &shBaseUp, AT_AFN_13,dwDI);				
				dwJ++;
			}				
		}
		if(dwJ)
		{
			bZDSBFrameSuc = TRUE;
			dwAlmDI = dwDI;
			AddTail( NULLP, &shBaseUp );
		}
		else
			bZDSBFrameSuc = FALSE;
		break;
	case AT_AFN_12: //任务上报
		{
			TASK_PARA_TYPE tType = (TASK_PARA_TYPE)((dwDI>>8)&0xff);
			tmpUID.byDA1	= 0;
			tmpUID.byDA2	= 0;
			tmpUID.dwDI		= dwDI;
			if(TaskInfoGet(tmpUID.dwDI,&taskPara,tType))
			{//首先转换时间
				TimeInOrder((BYTE)dwDI,(BYTE)(tType - COMMTASK),&QTime,&_QTime,&UpTime);
				CSG_DTToTimeYYMDHm(&tmpDTFiled.StartTime,&QTime,TD21);									// 起始时间
				CSG_DTToTimeYYMDHm(&tmpDTFiled.Deadline,&_QTime,TD21);								// 选取当前时间为结束时间*/
				
				CSG_DDESwitch(&tmpDTFiled.byDataDensity ,
					(tType == COMMTASK)?(&taskPara.CommTaskPara.bySamplePeriod) : (&taskPara.RealyTaskPara.bySamplePeriod),									// 采样周期							
					(tType == COMMTASK)?(&taskPara.CommTaskPara.bySamplePeriodUnit) : (&taskPara.RealyTaskPara.bySamplePeriodUnit),								// 采样
					(BYTE)((tType == COMMTASK)?(taskPara.CommTaskPara.bySampleRatio) : (taskPara.RealyTaskPara.bySampleRatio)),									// 抽取倍率
					TD21);		
				CalcTTimesRetMins(&tmpDTFiled,CALICTIME);												// 校准当前时间	
				if(csgTaskDataProcess(tmpUID,&shBaseUp,NULLP,(dwDI>>8)&0xff,&tmpDTFiled,p->pnArray))
				{
					bZDSBFrameSuc = TRUE;
					//由最后一次的上报时间规整
					if(!IsSlaveBCPort(pPort))
					{
						CaliTimeByPara(
							&dwLSendTime,
							(BYTE)((tType == COMMTASK)?(taskPara.CommTaskPara.byUpPeriodUnit):(taskPara.RealyTaskPara.byUpPeriodUnit)),
						(BYTE)((tType == COMMTASK)?(taskPara.CommTaskPara.byUpPeriod): (taskPara.RealyTaskPara.byUpPeriod)));
					}
					else
					{//级联被抄口直接就写入当前时间
						dwLSendTime = indw(MREG_Y2KSECS);
					}
//					Sec2Time(dwLSendTime,&QTime);
					taskCSGWriteUpTime((BYTE)dwDI,(BYTE)((dwDI>>8) - COMMTASK),(Time2Sec(&UpTime)));		//写入当前时间
					if (!((tType == COMMTASK) && (0 == taskPara.CommTaskPara.byUpDataType)))
					{
						taskCSGGetCJTime((BYTE)dwDI,(BYTE)((dwDI>>8) - COMMTASK),&CjTime);//张东-东莞
						CSG_DTToTimeYYMDHm((TCSG_DateTimeYYMDHM*)Data(&shBaseUp),&CjTime,TD21);//_QTime
						MoveNext(&shBaseUp,ATE_DTIME,0);
					}
					AddTail( NULLP, &shBaseUp );
				}
				else
				{	//当前日冻结不存在，设置时间
					taskCSGWriteUpTime((BYTE)dwDI,(BYTE)((dwDI>>8) - COMMTASK),(Time2Sec(&_QTime)));
					bZDSBFrameSuc = FALSE;
				}
				//上报的任务号+1
				if(tType == COMMTASK)
					p->byLastAskedTaskNo[0] = ((BYTE)(dwDI&0xff) == CSG_MAX_TASK_NO)?0:((BYTE)(dwDI&0xff)+1);		//指向下一个任务号
				else
					p->byLastAskedTaskNo[1] = ((BYTE)(dwDI&0xff) == CSG_MAX_TASK_NO)?0:((BYTE)(dwDI&0xff)+1);		//指向下一个任务号
			}
		}
		break;
	default:
		return;
	}
	if(bZDSBFrameSuc)
		p->UpInfo.bySEQ = afnBaseUp.pFrame->dataHead.bySeq;
}

void csgMsg2Link( TCSG2015 *p, DWORD dwCtrl )
{
TPort *pPort=(TPort *)GethPort();	
#if (MOS_MSVC)
	p->byLoginNum = 0;
#else
TMsg msg;
TTask *pTask;

	p->byLoginNum = 0;
	if(pPort->byPhyNo == MRF_PORT)
	{//GPRS端口才需要发消息
		pTask = (TTask*)GetTaskByName("MODULE");
		if(NULL != pTask)
		{
			msg.dwSTKID = ((TTask*)GethTask())->dwTKID;
			msg.dwMsgID = MSG_TO_DRV;
			msg.adwArgs[0] = dwCtrl;
			msg.adwArgs[1] = (DWORD)pPort;
			PostMsg( pTask->dwTKID, &msg );//重连主站
		}
	}
#endif
}

static BOOL CheckLink( void )
{
#define	DEFAULT_OVER_TIME	20
TCSG2015 *p=(TCSG2015*)GethApp();
TUpFMInfo *pUpInfo;
TCSGTxCtrl *pTxCtrl;
DWORD dwTime,dwCurTime,dwTick;
BYTE byLinkState;
TPort *pPort=(TPort *)GethPort();

	pUpInfo		= &p->UpInfo;
	pTxCtrl		= pUpInfo->pTxCtrl;
	dwCurTime	= indw(MREG_Y2KSECS);
	byLinkState	= GetLinkState();
	if ((byLinkState & S_LINK) == 0) 
	{//检查是否已在线 
		p->byLinkStep			= 0;
		pPort->dwLastLoginTime	= dwCurTime-DEFAULT_OVER_TIME+6;
		return FALSE;
	}	
	if ((p->byNeedXTLogIn&BIT0) 
		&& ((byLinkState&S_LOG) == 0)) 
	{//没有登录		
		p->byXinTiaoCount	= 0;
		if(p->byLinkStep == 0) 		
		{//发送登陆帧
			sys_AddSta(9,1);	
			MakeLinkFram(0xE0001000 );//登录
			p->byLinkStep			= 1;
			pPort->dwLastLoginTime	= dwCurTime;	
			return FALSE;
		}
		else if(p->byLinkStep == 1) 		
		{//等待超时
			dwTime	= (DWORD)(dwCurTime - pPort->dwLastLoginTime);
			if(dwTime >= DEFAULT_OVER_TIME)
			{
				if (p->byLoginNum >= 9) 
				{
					csgMsg2Link( p, MSGR_LINK_HOST );
					p->byLinkStep = 9;
					pPort->dwLastLoginTime = dwCurTime;					
					return FALSE;
				}								
				sys_AddSta(9,1);
				MakeLinkFram(0xE0001000 );//登录
				pPort->dwLastLoginTime = dwCurTime;			
				return FALSE;//重发
			}
		}
		else if(p->byLinkStep == 9) 		 
		{//等待挂断
			dwTime	= (DWORD)(dwCurTime - pPort->dwLastLoginTime);
			if ( dwTime >= 60 )
			{
				p->byLinkStep = 0;
			}
		}
		else
		{
			p->byLinkStep	= 0;
		}					
		return FALSE;//继续等待
	}
	//运行至此，已经登录,后面检查是否需要发送心跳
	dwTime = dwCurTime - p->dwLastUpTime; //与最后上传的时间差
#if( XIN_TIAO_TYPE == XTT_ALL )
	dwTime = min( dwTime, (DWORD)(dwCurTime-p->dwLastAckTime) ); //与最后报文的时间差
#endif	
	if ( pUpInfo->shCurRIndex == pTxCtrl->byRIndex )
	{//上帧还没有处理
		if( pUpInfo->bySEQ & CON )
		{//需要主站确认，现在还没有收到确认帧
			if ( dwTime < DEFAULT_OVER_TIME ) 
			{//还没有超时，继续等待
				return FALSE;
			}
			//超时未应答
			++pUpInfo->byRetryNum;
			if ( pUpInfo->byRetryNum >= 3 )
			{//大于重发次数
				pUpInfo->byRetryNum = 0;
				if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
				{
					++pTxCtrl->byRIndex;
					if(pUpInfo->byAfn == AT_AFN_13)
					{
						AlmACDSet(0x55);
					}
				}							
				return FALSE;
			}
			return TRUE; //重发
		}
		else if ( dwTime > 6 )
		{//不需要确认的，等待5秒发送下一帧
			if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
			{
				++pTxCtrl->byRIndex;
			}			
			else //不加此行时，会不上送
				pUpInfo->shCurRIndex	= -1;
			return TRUE;//可以接着发
		}
		return FALSE;//继续等待
	}
	else
	{//检查是否需要发心跳
		sys_SysParaRead(BIT0,&dwTick);
		dwTick	= max(dwTick, 1 );			//心跳至少1分钟
		if ((p->byNeedXTLogIn&BIT1)&&(dwTime >= (DWORD)(dwTick*60)))
		{//心跳周期
			if(p->byXinTiaoCount >= 3)
			{//3次心跳周期无应答则重新登陆
				p->byLinkStep	= 0;
				p->byXinTiaoCount	= 0;
				pPort->dwLastLoginTime	= dwCurTime;
				ClrLinkState2(pPort,S_LOG);	
				return FALSE;
			}			
			p->byXinTiaoCount++;
			MakeLinkFram( 0xE0001001 );		//心跳
			p->dwLastUpTime	= dwCurTime;			
			return FALSE;
		}
	}
	return TRUE;
}

TX_RESULT csgCheckTxUpFM(void)
{
TCSG2015 *p=(TCSG2015*)GethApp();
TPort *pPort=(TPort*)GethPort();
TUpFMInfo *pUpInfo;
TCSGTxCtrl *pTxCtrlUp;
TTx *pTx = GetTx();
DWORD dwCurTime;

	pUpInfo		= &p->UpInfo;
	pTxCtrlUp	= pUpInfo->pTxCtrl;
	dwCurTime	= indw(MREG_Y2KSECS);
	//等待发送结束
	if ( pTx->dwRptr < pTx->dwWptr ) 
	{//底层没有发送完
		p->dwLastUpTime = dwCurTime;
		return TR_SENDING;
	}
	if ( pTxCtrlUp->byRIndex == pTxCtrlUp->byWIndex )
	{//无发送报文
		return TR_CAN_SEND;
	}
#if(MUSER != MAR_GUI_ZHOU)
	if(!IsSlaveBCPort(pPort))
	{//从终端由主终端控制
		if((DWORD)(dwCurTime - p->dwLastUpTime)<20)
		{//时间间隔太小
			return TR_SENDING;
		}
	}
#endif
	if((BYTE)(pTxCtrlUp->byWIndex - pTxCtrlUp->byRIndex) >= CSG_BUF_NUM )
	{
		pTxCtrlUp->byRIndex = (BYTE)(pTxCtrlUp->byWIndex-CSG_BUF_NUM);
	}
	if(pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%CSG_BUF_NUM].wLen < MAX_TXDFM_SIZE)
	{
		memcpy( pTx->pBuf, pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%CSG_BUF_NUM].Buf,
			pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%CSG_BUF_NUM].wLen );
		pTx->dwRptr = 0;
		pTx->dwWptr = pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%CSG_BUF_NUM].wLen;
		pUpInfo->bySEQ = ((TCSG_EXCEPT_TAIL *)pTx->pBuf)->dataHead.bySeq;
	}
	pUpInfo->shCurRIndex = pTxCtrlUp->byRIndex;
	p->dwLastUpTime = dwCurTime;
	return TR_SEND_NEW;
}

static BOOL HaveAutoUpAlm(TCSG2015 *p,AFN_TYPE *pAt,DWORD *pDI)
{
	VAR_RESERVATION(p);
	//检查告警
	if (AlmNeedsUp())
	{
		*pAt = AT_AFN_13;
		return TRUE;
	}
	return FALSE;
}

static BOOL HaveAutoUpTask(TCSG2015 *p,AFN_TYPE *pAt,DWORD *pDI)
{
BYTE byI;
	//检查任务
	if (CurTaskIsUpTime(p,&byI,COMMTASK))
	{//普通任务
		*pAt = AT_AFN_12;
		*pDI = byI + 0xe0000300;
		return TRUE;
	}
	if (CurTaskIsUpTime(p,&byI,RELAYTASK))
	{//中继任务
		*pAt = AT_AFN_12;
		*pDI = byI + 0xe0000400;
		return TRUE;
	}
	return FALSE;
}

BOOL HaveAutoUp(TCSG2015 *p)
{
AFN_TYPE at;
DWORD dwDI=0;
	
	if(HaveAutoUpAlm(p,&at,&dwDI))
	{
		return TRUE;
	}
	if(HaveAutoUpTask(p,&at,&dwDI))
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CheckAlmAndTask(TCSG2015 *p)
{
AFN_TYPE at;
DWORD dwDI=0;
	
	if(HaveAutoUpAlm(p,&at,&dwDI))
	{//和上面函数分开的原因在于254个任务，
		//如果轮询上报，很可能告警任务就上报不上去了。
		MakeZDSBFM(at,dwDI);
		if((dwAlmDI == 0xE2000033)||(dwAlmDI == 0xE2000034))
		{
			SaveSysNvRam();//防止不带电池掉电会重复上报之前的告警
#if(!MOS_MSVC)
			sync();
#endif
			dwAlmDI = 0;
		}
	}
	else if(HaveAutoUpTask(p,&at,&dwDI))
	{
		MakeZDSBFM(at,dwDI);
	}
	else return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 发送
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2015年3月19日
//	返 回 值 : void
//	参数说明 :  void 
///////////////////////////////////////////////////////////////
void TxMonitor( void )
{
TPort *pPort=(TPort*)GethPort();	
TCSG2015 *p=(TCSG2015*)GethApp();

	//优先处理应答帧
	if ( TR_CAN_SEND != csgCheckTxAckFM() )
	{//有报文发送
		return;
	}

	if (p->bResetSystem & BIT0)
	{
		p->bResetSystem &= ~BIT0;
		SystemReset( "硬件初始化" );
		return;
	}
	
	if(p->byNeedXTLogIn)
	{//该口执行主动上报
		if ( CheckLink() ) 
		{//已连接，或有报文上报
			if ( TR_CAN_SEND == csgCheckTxUpFM() )
			{//没有需要发送的报文
				if ( CheckAlmAndTask(p) )
				{//任务上报
					p->dwLastJLReqTime	= gdwRunCount;
					return;
				}
				//级联数据上送
				JLSDevUpDaemon();
			}
		}
	}
	else if(IsJLPort(pPort))
	{//将数据发送出去
		JLSDevDwnDaemon();
	}
}
void TimeMOne(BYTE byFlag, BYTE byType,TTime *pTime)
{//byFlag :0减，1加
	if(byFlag == 0)
	{
		switch(byType)
		{
		case 2:
			Sec2Time((Time2Sec(pTime)-3600*24),pTime);
			break;
		case 3:
			(pTime->Mon == 1)?(pTime->Mon =12,pTime->wYear-=1):pTime->Mon--;
			break;
		}
	}
	else if(byFlag == 1)
	{
		switch(byType)
		{
		case 2:
			Sec2Time((Time2Sec(pTime)+3600*24),pTime);
			break;
		case 3:
			(pTime->Mon == 12)?(pTime->Mon =1,pTime->wYear+=1):pTime->Mon++;
			break;
		}
	}
}
#endif
