///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.4.24 wbw 山东广播地址要求应答
//  2014.05.07 wbw CheckAutoTask 函数去掉 pnArray[64];
//  2014.05.10 zhj 增加CheckHisAutoTask函数用于安徽追补62天数据的上报
//			   zhj 修改TxMonitor、CheckAutoTask用于安徽追补62天数据的上报(详见zhj 2014.5.10注释位置)
//jjy 2014.5.17
//  1、修改单收多发帧与帧之间的延时
//	2、修改主动上送帧与帧之间的延时
//  2014.07.21 zhj 移植专变电能表事件分级上报
//  2014.08.14 zhj 修改CheckAutoTask函数，移植专变曲线冻结密度设置功能
//  2014.08.20 zhj 增加事件主动上报10F10中对河南特殊端口定义及对载波端口定义的处理
//  2014.11.04 zhj 终端等待从动站响应的超时时间小于8秒时处理成8秒，避免过小导致GPRS响应不及时
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_GB2008==YES)
#include "GB2008.h"
#include "GB2008Base.h"
#include "GB2008Funs.h"
#include "gy.h"

typedef enum{TKT_EVT,TKT_1T, TKT_2T, TKT_NONE} TASK_TYPE;
#if(MUSER == MAR_BEI_JING && LCD_SHOW_MODE == LSM_8)
extern char LcdBufWatch[4][60];
#endif
#if(MUSER == MAR_SHAN_DONG)
extern void RS232WatchTx(BYTE *pBuf, WORD wLen);
BOOL bRS232InWatch=FALSE; //RS232口状态
DWORD dwRS232WatchSTime=0;//RS232口切换为监测状态的时刻
#endif
#if FUNC_METEREVENT
extern BOOL IsHaveNewEventUp(void);
extern TMeterEventBuf *pGetMeterEventBuf(void);
#endif
extern DWORD GetAfn0DFnSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax, GB28_DATA_SHELL_BASE *pShBaseDwn ,WORD wNum);
static BOOL  Init( void );
static DWORD SearchOneFrame( HPARA hBuf, DWORD dwLen );
static void RxMonitor( void );
static void TxMonitor( void );
static void MakeZDSBFM( AFN_TYPE at, Fn_TYPE ft );
static BOOL CheckLink( void );
static BOOL CheckHaveAutoTask( TASK_TYPE *rTaskType ); 
static BOOL TaskNeedExec( BYTE byTaskNo, BYTE byType, TTkGBCfg *pTkCfg, TTime *pSTm, TTime *pETm, BOOL bTest );
static BOOL CheckFlowLmt( void );

DWORD g_dwGB2008Flag = 0;	//作为维护2008和通讯2008之间协调使用
DWORD g_lastTime;			//重庆最近一次主动上报时间
BOOL g_LcdRegUpFlag = FALSE;//LCD主动注册表信息
BOOL g_LinkClose = TRUE;	//江苏连接关闭 全局变量
# if (MUSER==MAR_AN_HUI)
static BOOL CheckHisAutoTask(BYTE byDate);
#endif
#if MUSER==MAR_ZHE_JIANG
DWORD dwAckTime=0;
#endif
extern BOOL IsHaveNewEventUp(void);
extern TMeterEventBuf *pGetMeterEventBuf(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : TK_GB2008
//	函数功能 : 376.1任务
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年1月5日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_GB2008(void)
{
	StdTaskEntry(Init, sizeof(TGB2008));
}

BOOL Init(void)
{
TGB2008	*p=(TGB2008*)GethApp();
TGyCfg *pGyCfg = GetGyCfg();
DWORD dwValue[2] = {0};
TPort *pPort=(TPort *)GethPort();
WORD wTcpMode;

	pGyCfg->wGyMode		= MGYM_SYS_MASTER;
	pGyCfg->wMinDevNum	= 0;
	pGyCfg->wRxdBufSize = 3800;
	pGyCfg->wTxdBufSize = MAX_TXDFM_SIZE+300;
	pGyCfg->wRxMiniChars= MIN_RXFM_SIZE;
	pGyCfg->wTxdIdleTime	= 300;	//接收帧与发送帧间隔
	pGyCfg->wCommIdleTime	= 2000;	//字符最大间隔 
	pGyCfg->wRxDelayMax		= 0;	//对方最长等待时间
	if(GY_Init() !=TRUE)
		return FALSE;

	if(pPort->byType == MPT_ETHERNET)
		pGyCfg->wCommIdleTime	= 5000;	//字符最大间隔 
	else if(pPort->byPhyNo == MRF_PORT)
		pGyCfg->wCommIdleTime	= 20000;	//字符最大间隔 
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);

	sys_SysParaRead(BIT3,&wTcpMode);
	sys_GDWComParaRead(BIT1,&dwValue[1]);
	SetWorkMode( (BYTE)wTcpMode, (BYTE)dwValue[1] );
	//分配并初始化 TGB28TxCtrl 指针
	p->AckInfo.pTxCtrl = MemAlloc( sizeof(TGB28TxCtrl), MMID_ACKTX );
	CHECKPTR(p->AckInfo.pTxCtrl,FALSE);
	memset( p->AckInfo.pTxCtrl, 0, sizeof(TGB28TxCtrl) );
	p->pGPRSTk = (TTask*)GetTaskByName( "MODULE" );
	p->byNeedXTLogIn = 0x03;	//缺省需要发登录心跳
	p->byPrvState = 0;
	p->byLinkStatPrv = 0;
	p->byLinkAct = 0; //wbw 链接激活江苏暂用
	p->bResetSystem = 0;
	p->byLoginNum = 0;
	p->byFlowFlag = 0;
	p->UpInfo.byRetryNum = 0;
	p->UpInfo.shCurRIndex = -1;
#if(MUSER == MAR_AN_HUI)
//zhj 2014.5.10
	p->byAHLastDate = 1;
#endif
	p->UpInfo.pTxCtrl = MemAlloc( sizeof(TGB28TxCtrl), MMID_UPTX );
	if( NULLP == p->UpInfo.pTxCtrl )
	{
		MemFree(p->AckInfo.pTxCtrl);
		p->AckInfo.pTxCtrl = NULLP;
		return FALSE;
	}
	memset( p->UpInfo.pTxCtrl, 0, sizeof(TGB28TxCtrl) );
	p->pTaskTxCtrl = MemAlloc( sizeof(TGB28TxCtrl), MMID_UPTX );
	if( NULLP == p->pTaskTxCtrl )
	{
		MemFree(p->AckInfo.pTxCtrl);
		MemFree(p->UpInfo.pTxCtrl);
		return FALSE;
	}
	memset( p->pTaskTxCtrl, 0, sizeof(TGB28TxCtrl) );
	memset( p->dwTaskSendTime, 0, sizeof(p->dwTaskSendTime) );

	p->bIsJLReport = 0;
	p->wJLReportLen = 0;

	p->dwLastAckTime = indw( MREG_Y2KSECS );
	return TRUE;
}

DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
TGB2008	*p = (TGB2008*)GethApp();
TPort *pPort = (TPort*)GethPort();
TSysCfg *pSysCfg=&gSysCfg;
GB28_FULL_FRAME_AFN_BASE afnBase;
DWORD dwFrameSize; //帧总字节数
WORD wSAddr;	//下发的从站地址
WORD wSAddrSelf; //自己存的从站地址
WORD wAreaCode; //行政区码
WORD wAreaCodeSelf; //自己存的行政区码
DWORD dwValue[JL_MAX_NUM]; //集中器规约结果
DWORD dwCnt; //从终端个数
BYTE byCheck;	//校验和
TTime Time;		//当前时间
int nTimeDiff;	//时间差
BYTE byInd, bHaveSame;

	CHECKPTR( p, FM_ERR|1 );
	CHECKPTR( pPort, FM_ERR|1 );
	if(dwLen < MIN_RXFM_SIZE)
		return FM_LESS;

	switch( SmockRead( &afnBase, (BYTE*)hBuf ) )
	{
	case FR_NOT_START_FLAG://开始标识符错误
		return FM_ERR | 1;
	case FR_LEN_NOT_EQUAL: //长度不等
#if(_DEBUG_GB2004)
		Trace("Err Length1");
#endif
		return FM_ERR | 1;
//	case FR_NOT_END_FLAG://结束符错误，不能以此判断，可能长度不够
//		return FM_LESS;
	case FR_OK:
	default:
		break;
	};
	dwFrameSize = GetFrameSize( &afnBase );

	if( dwFrameSize >= MAX_RXDFM_SIZE)
	{
#if(_DEBUG_GB2004)
		Trace("Err Length : Up Max Length");
#endif
		return FM_ERR | 1;
	}
	if ( dwFrameSize > dwLen )
	{
		return FM_LESS;
	}
	if ( afnBase.pTail->byEnd != GB28_END_FLAG ) 
	{
#if(_DEBUG_GB2004)
		Trace("No End Code");
#endif
		return FM_ERR | 1;
	}
	if( dwFrameSize < 16 )
	{//最小应用报文长度
		return FM_ERR | 1;
	}
	if ( afnBase.pFrame->Ctrl.byCtrl&CTRL_DIR )	
	{//判断传送方向错误
#if(_DEBUG_GB2004)
		Trace("Err Direction");
#endif
	}
	
	byCheck = CheckSum(&afnBase.pFrame->Ctrl.byCtrl, GetFrameLength(&afnBase) );	//判断校验和
	if(byCheck != afnBase.pTail->byCS )
	{
#if(_DEBUG_GB2004)
		Trace("Err Check Code Rev:%02x [%02X]", afnBase.pTail->byCS, byCheck);
#endif
		return FM_ERR | dwFrameSize;
	}

	p->byRxSeq = afnBase.pFrame->dataHead.bySEQ;
	if( ( p->byRxSeq&(FIR|FIN) ) != (FIR|FIN) )
	{//不是单帧, 不处理
#if (MUSER!=MAR_JIANG_SU)
		return FM_ERR | dwFrameSize;
#endif
	}
#if(MUSER==MAR_CHONG_QING)
	if( HLBYTE(pPort->Cfg.dwID) == PORT_INFRARED)
	{
		if ((pSysCfg->wFlag_Ctrl&BIT5)==BIT5)
		{
			return FM_ERR | 1;
		}
	}
#endif
#ifndef WEIHU_GPRS_DEBUG
	if( HLBYTE(pPort->Cfg.dwID) != PORT_INFRARED)
#endif
	{//非维护口
		sys_SysParaRead( BIT5, &wAreaCodeSelf );
		wAreaCode = WX86(afnBase.pFrame->Addr.wAreaCode);
		if ( (wAreaCodeSelf != wAreaCode) && HLBYTE(pPort->Cfg.dwID) && (HLBYTE(pPort->Cfg.dwID) != MRF_PORT+1) 
			&& (wAreaCode != 0x9999) && (wAreaCode != 0xFFFF))//revise by zd
		{//判断区位码
			return FM_ERR | 1;
		}
		p->byRxAddrType = 0;
		wSAddr = WX86(afnBase.pFrame->Addr.wSAddr); //从站地址
		sys_SysParaRead(BIT6, &wSAddrSelf );
		if ( (wSAddr == 0xFFFF) && (afnBase.pFrame->Addr.byMAddr&BIT0) )
		{//广播地址
			p->byRxAddrType = BIT0;
		}
		else if ( afnBase.pFrame->Addr.byMAddr&BIT0 )
		{//组地址
			if ( !IsGroupAddr(wSAddr) )
			{
				return FM_ERR | dwFrameSize;
			}
			p->byRxAddrType = BIT1;
		}
		else if ( (wSAddrSelf != wSAddr) && HLBYTE(pPort->Cfg.dwID) 
			&& (!((wSAddr==0xFFFF)&&(wAreaCode==0x9999)))
			&& (!((wSAddr==0xFFFF)&&(wAreaCode==0xFFFF))))
		{//站地址
			bHaveSame = 0;
			if(sys_GDWJLCfgRead( BIT7, &dwCnt )
				&&sys_GDWJLCfgRead( 0xF000, dwValue ))
			{
				for(byInd=0; byInd<min(dwCnt,JL_MAX_NUM); ++byInd )
				{
					if (wSAddr == (WORD)dwValue[byInd] )
					{
						bHaveSame = 1;
						p->bIsJLReport = 1;
						p->wJLReportLen = (WORD)GetFrameSize( &afnBase );
						break;
					}
				}
			}			
			if ( 0==bHaveSame )
			{
				p->bIsJLReport = 0;
				return FM_ERR | dwFrameSize;
			}
		}
	}
	p->RxAddr = afnBase.pFrame->Addr;
	p->RxAddr.wSAddr = WX86( wSAddrSelf );
	if ( HLBYTE(pPort->Cfg.dwID)!=PORT_INFRARED && GetTpValid( &afnBase ))
		//..&& HLBYTE(pPort->Cfg.dwID) != 0 )
	{//Tp有效
		p->RxTp = *Tp( &afnBase );
		if ( p->RxTp.byAllowDelayTime != 0 )
		{//校验帧是否过期
			GetTime(&Time);
			nTimeDiff	= abs( 
				(Bcd2Bin(p->RxTp.dtSendTime.byDay)-(char)Time.Day)*86400
				+ (Bcd2Bin(p->RxTp.dtSendTime.byHour)-(char)Time.Hour)*3600
				+ (Bcd2Bin(p->RxTp.dtSendTime.byMin)-(char)Time.Min)*60
				+ ( Bcd2Bin(p->RxTp.dtSendTime.bySec)-(char)Time.Sec )
				);
			if( nTimeDiff > (int)(p->RxTp.byAllowDelayTime*60) )
			{
				return FM_ERR | dwFrameSize; 
			}
		}
	}
	return FM_OK | dwFrameSize;
}

//////////////////////////////////////////////////////////////////////////
//将接收的级联报文转发到上行通道
//bCtrl - 0:不作任何判断直接转发，BIT0:如果是否认帧不转发
BOOL JL2Gprs(BOOL bCtrl)
{
TGB2008 *p = (TGB2008*)GethApp();
TRx *pJLRx = pGetJLRx();
GB28_FULL_FRAME_AFN_BASE afnBase;

	if ( pJLRx == NULLP )
	{
		Trace( "获取级联接收失败" );
		return FALSE;
	}
	if ( bCtrl&BIT0 )
	{//
		if ( FR_OK != SmockRead( &afnBase, pJLRx->pBuf ) )
		{//格式错误
			return FALSE;
		}
		if ( AT_AFN_00==GetAFNType( &afnBase )&&FT_F2==GetFnType( &afnBase.pFrame->dataUnitID ))
		{//否认报文
			return FALSE;
		}
	}

	p->AckInfo.pTxCtrl->byRIndex = 0;
	p->AckInfo.pTxCtrl->byWIndex = 0;
	p->AckInfo.pTxCtrl->GBTx[p->AckInfo.pTxCtrl->byWIndex%GB28_BUF_NUM].wLen = (WORD)pJLRx->dwWptr;
	memcpy( p->AckInfo.pTxCtrl->GBTx[p->AckInfo.pTxCtrl->byWIndex%GB28_BUF_NUM].Buf, 
		pJLRx->pBuf, p->AckInfo.pTxCtrl->GBTx[p->AckInfo.pTxCtrl->byWIndex%GB28_BUF_NUM].wLen );
	p->AckInfo.pTxCtrl->byWIndex++;
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////
//处理级联报文，如果超时返回否认，否则返回级联口返回的报文
void DealJLReport( void )
{
TGB2008 *p = (TGB2008*)GethApp();
TTx JLTx;

	JLTx.dwRptr = 0;
	JLTx.dwWptr = p->wJLReportLen;
	JLTx.dwSize =  JLTx.dwWptr;
	JLTx.pBuf = (BYTE*)GetRxFm();
	if ( jlWrite( NULLP, &JLTx) )
	{
		JL2Gprs(0);
	}
	else
	{
		Trace( "级联写失败" );
	}
}

void RxMonitor(void)
{
GB28_FULL_FRAME_AFN_BASE afnBase;
TGB2008	*p=(TGB2008*)GethApp();
TPort *pPort = (TPort*)GethPort();
AFN_TYPE at;
Fn_TYPE ft;
#if(MUSER == MAR_SHAN_DONG)
TRx *pRx=GetRx();
	if(bRS232InWatch)
	{
		Trace("进入232监视");
		RS232WatchTx((BYTE*)GetRxFm(),pRx->wFrameLen);
	}
#endif
	CHECKPTR0( p );
	CHECKPTR0( pPort );
	if ( FR_OK != SmockRead( &afnBase, (BYTE*)GetRxFm() ) )
	{//格式错误
		return;
	}
	//控制域分析
	at = GetAFNType( &afnBase );
	ft=GetFnType(&afnBase.pFrame->dataUnitID);
	if(1 == p->bIsJLReport)
	{//从配变
		DealJLReport();
		p->bIsJLReport = 0;
		TxMonitor();
		return;
	}
	p->RxCtrl = afnBase.pFrame->Ctrl;
#ifndef WEIHU_GPRS_DEBUG
	if( HLBYTE(pPort->Cfg.dwID) != PORT_INFRARED )//..&& HLBYTE(pPort->Cfg.dwID) != 0 )
#endif
	{//非维护口//..(考虑新壳232口台体测试)
		if( (p->RxCtrl.byCtrl&PRM) == 0x00 )
		{
			if( ( p->RxCtrl.byCtrl&CTRLCODE ) == CC_PRM0_LINK )	
			{//如果是链路检测
				if( (at==AT_AFN_00) && (ft==FT_F1) )
					SetLinkState2(pPort,S_LOG);
			}
		}
		if( p->RxCtrl.byCtrl&PRM )
		{//对主站主动请求的处理(主站为启动站)
			if( ( p->RxCtrl.byCtrl&CTRLCODE ) == CC_PRM1_RESET )	
			{//如果是复位命令，需将FCB位置0
				p->RxCtrl.byCtrl &= ~FCB;
			}
			//.gbyLog = TRUE;
			SetLinkState2(pPort,S_LOG);
			if( sys_StatusIsOn(3) && (p->byRxAddrType&0X03) )
			{//如处于剔除状态且是广播命令或组地址，除对时命令和剔除解除外的任何命令均不响应
				if ( at != AT_AFN_05 ) 
				{
					return;
				}
				ft = GetFnType( &afnBase.pFrame->dataUnitID );//只取第一个Fn,所以剔除解除必须单个下发或是第一个Fn
				if ( ft != FT_F31 && ft != FT_F36 ) //对时命令和剔除解除命令
				{
					return;
				}
			}
		}
	}
	if (( HLBYTE(pPort->Cfg.dwID) == PORT_INFRARED )  && ((p->RxCtrl.byCtrl&CTRL_DIR) == CTRL_DIR))
		return;
	//AFN分析
	p->dwLastAckTime = indw( MREG_Y2KSECS );
	if ( HLBYTE(pPort->Cfg.dwID) == MRF_PORT )
	{
		dwLastRxTime_GPRS = gdwRunCount;
	}	
	if ( !(AT_AFN_02==p->UpInfo.byAfn && FT_F3==p->UpInfo.ftSend) ) 
	{
		p->dwLastOnTime = indw( MREG_Y2KSECS );
	}

#if(MAR_BEI_JING == MUSER && LCD_SHOW_MODE==LSM_8)
	memset(LcdBufWatch[3],0,60*sizeof(char));
    memcpy(LcdBufWatch[3],&afnBase.pFrame->Head.byStart_1,60*sizeof(char));
#endif 
	//更新接收AFN
	p->byRxAFn	= at;
	switch( at )
	{
	case AT_AFN_00:	//确认
		DealAfn00( &afnBase );
		return;
	case AT_AFN_01:	//复位
		DealAfn01( &afnBase );
		break;
	case AT_AFN_02:	//链路接口检测，下行无此AFN
		DealAfn02( &afnBase );
		break;
	case AT_AFN_03:	//中继站命令
		DealAfn03( &afnBase );
		break;
	case AT_AFN_04:	//设置参数
		DealAfn04( &afnBase );
		break;
	case AT_AFN_05:	//控制设置	
		DealAfn05( &afnBase );
		break;
	case AT_AFN_06:	//身份认证及密钥协商
		DealAfn06( &afnBase );
		break;
	case AT_AFN_08:	//请求被级联终端主动上报
		DealAfn08( &afnBase );
		break;
	case AT_AFN_09:	//请求终端配置
		DealAfn09( &afnBase );
		break;
	case AT_AFN_0A:	//查询参数
		DealAfn0A( &afnBase );
		break;
	case AT_AFN_0B:	//请求任务数据
		DealAfn0B( &afnBase );
		break;
	case AT_AFN_0C:	//请求1 类数据（实时数据）
		DealAfn0C( &afnBase, 0 );
		break;
	case AT_AFN_0D:	//请求2 类数据（历史数据）
		DealAfn0D( &afnBase, 0, 1, NULLP );
		break;
	case AT_AFN_0E:	//请求3 类数据（事件数据）
		DealAfn0E( &afnBase );
		break;
	case AT_AFN_0F:	//文件传输
		DealAfn0F( &afnBase );
		break;
	case AT_AFN_10:	//数据转发 11H~FFH 备用
		DealAfn10( &afnBase );
		break;
	case 0xF0:	//宏睿扩展内部调试接口
		DealAfnF0( &afnBase );
		break;
	default:
#if(_DEBUG_GB2004)
		Trace("未知 AFN %d", at );
#endif
		return;
	}
	//防止命令中有对时
	p->dwLastAckTime = indw( MREG_Y2KSECS );
	if ( !(AT_AFN_02==p->UpInfo.byAfn && FT_F3==p->UpInfo.ftSend) ) 
	{
		p->dwLastOnTime = indw( MREG_Y2KSECS );
	}

	TxMonitor();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxMonitor
//	函数功能 : 发送控制
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年1月5日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TxMonitor(void)
{
TPort *pPort = (TPort*)GethPort();	
TGB2008	*p=(TGB2008*)GethApp();

#if(MUSER == MAR_SHAN_DONG)
	if(bRS232InWatch)
	{
		if((dwRS232WatchSTime==0) || (dwRS232WatchSTime>gdwRunCount))
			dwRS232WatchSTime = gdwRunCount;
		if((gdwRunCount-dwRS232WatchSTime) > (1000*60*1440))
		{
			bRS232InWatch = FALSE;
			Trace("RS232口超时自动恢复为维护状态!");
		}
	}
#endif
	//检查流量
	if(	!CheckFlowLmt() )//如果返回TRUE，只监测主动上报
	{
		//优先处理应答帧
		if ( TR_CAN_SEND != CheckTxAckFM() )
		{//有报文发送
			return;
		}
	}
	if ( (p->bResetSystem&0x07)==0x07 ) 
	{
		p->bResetSystem = 0;
		SystemReset( "硬件初始化" );
		return;
	}
	if ( !IsMaster() )
	{//从级联时，不主动上报,08应答写在主动上报缓冲作为应答
		p->byNeedXTLogIn &= ~0x03;
		if ( CheckLink() ) 
			CheckTxUpFM();
		return;
	}
	//没有应答帧时，除维护口外检测链路、主动任务
#ifdef WEIHU_GPRS_DEBUG
	if( HLBYTE(pPort->Cfg.dwID) == PORT_INFRARED || HLBYTE(pPort->Cfg.dwID) == 0)
#else
	if((HLBYTE(pPort->Cfg.dwID) != PORT_INFRARED) && (HLBYTE(pPort->Cfg.dwID) != 0 )
#if(FUN_SMS_EXT == YES)
		&&(HLBYTE(pPort->Cfg.dwID) != (MRF_PORT+1))
#endif
	)
#endif
	{//非维护口
		if ( CheckLink() ) 
		{//已连接，或有报文上报
			if ( TR_CAN_SEND == CheckTxUpFM() )
			{//没有需要发送的报文
				if ( CheckAutoTask() )
				{//任务上报
					return;
				}
#if (MUSER == MAR_AN_HUI)
//zhj 2014.5.10
 				if( p->byAHLastDate>MAX_BUCAI_DAYS )
 					p->byAHLastDate = 1;
				if(	CheckHisAutoTask(p->byAHLastDate) )
				{
					p->byAHLastDate++;
					return;
				}
#endif				
			}
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckLink
//	函数功能 : 检查链路，如果没有连接需要登录或到心跳间隔时发心跳
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月12日
//	返 回 值 : TRUE-1、已连接,2、有报文上报; 
//			   FALSE-1、无连接且无报文上报(复位GPRS),2、出错
//	参数说明 :	
///////////////////////////////////////////////////////////////
#define DEFAULT_OVER_TIME	20		//缺省超时时间 秒
BOOL CheckLink( void )
{
TGB2008	*p = (TGB2008*)GethApp();
TUpFMInfo *pUpInfo;
TGB28TxCtrl *pTxCtrl;
WORD wValues[3];
int nTime;
DWORD dwCurTime;
WORD wLogOnTm = DEFAULT_OVER_TIME;	//登陆报文间隔(秒)
BYTE byLinkState;
TPort *pPort=(TPort *)GethPort();
TASK_TYPE TaskType = TKT_NONE;
TSysCfg *pSysCfg=&gSysCfg;
static DWORD dwActiveTime=0;
static DWORD dwStopTime=0;

	CHECKPTR( p, FALSE );
	CHECKPTR( pPort, FALSE );
	pUpInfo = &p->UpInfo;
	CHECKPTR( pUpInfo, FALSE );
	pTxCtrl = pUpInfo->pTxCtrl;
	CHECKPTR( pTxCtrl, FALSE );
	//..GetTime( &timeCur );
	dwCurTime = indw(MREG_Y2KSECS);//..Time2Sec( &timeCur );
	COMPARECHK(p->dwLastUpTime,dwCurTime);
	COMPARECHK(p->dwLastAckTime,dwCurTime);
#ifdef WEIHU_GPRS_DEBUG
	//.	gbyLinkStat = TRUE;
	//.if(pPort->byPhyNo == PORT_INFRARED)
	pPort->byLinkState	|= 1;
#endif
#if(MOS_MSVC)
//.	gbyLinkStat = TRUE;
#endif

	byLinkState	= GetLinkState();
#if(MUSER==MAR_JIANG_SU)
	if ( pPort->byPhyNo == MRF_PORT+1 )  //服务器口不主动上报
	{
		p->byNeedXTLogIn = 0;
	}
	if ( (pSysCfg->byNetMode==2) && (p->byLinkAct > 0) && (pPort->byPhyNo == MRF_PORT) ) //混合模式
	{
		if ( CheckHaveAutoTask(&TaskType) )
		 {
			p->byLinkAct = 1;	 
			if( dwCurTime-dwActiveTime>60 && ((byLinkState&S_LINK) == 0) )	  
			 {
				Msg2Link( p, MSGR_DIAL_HOST );
				g_LinkClose = TRUE;
				dwActiveTime = dwCurTime;
				return FALSE;
			 }		 
		 }
	}
	if (p->byLinkAct == 2 && pPort->byPhyNo == MRF_PORT && (g_LinkClose==FALSE))
	{
		return FALSE;
	}
#endif

	/*	CheckBD();*/
	//检查无通讯在线时间
	switch ( CheckWorkMode(dwCurTime) )
	{
	case TR_SEND_NEW:	return TRUE;
	case TR_ERR:		return FALSE;
	default:			break;
	}
	sys_GDWSysParaRead( BIT2|BIT3, wValues );//超时、重发次数、心跳间隔
	if( 0 == wValues[0] )
	{
		wValues[0] = DEFAULT_OVER_TIME;//超时时间
	}
	wValues[0] = min(60, wValues[0]);//限制最长超时时间
	if (wValues[0] < 8)//zs..14-11-4
	{
		wValues[0] = 8;
	}
	if ((HIBYTE(Var.wModuleType) == MT_AT) && (LOBYTE(Var.wModuleType) == AT_PSTN)) 
	{//拨号
		wValues[0] = min(20, wValues[0]);
	}
	if (wValues[0]>DEFAULT_OVER_TIME)
	{//如果设置的超时时间大于 DEFAULT_OVER_TIME，登录等待超时也相应更改
		wLogOnTm = wValues[0];
	}
	sys_SysParaRead(BIT0,&wValues[2]);
	wValues[2] = max( wValues[2], 1 );//心跳至少1分钟
	//.if ( (p->byNeedXTLogIn&BIT0) && !gbyLog ) 
	if ( (p->byNeedXTLogIn&BIT0) && ((byLinkState&S_LOG) == 0) ) 
	{//没有登录
		if(wLogOnTm < 9)
			wLogOnTm	= 9;
		COMPARECHK(pPort->dwLastLoginTime,dwCurTime);
		nTime = dwCurTime - pPort->dwLastLoginTime;		
		if ( !(AT_AFN_02==pUpInfo->byAfn&&FT_F1==pUpInfo->ftSend) && nTime>2 ) 
		{//上次发的不是登录帧，直接发登录帧
			sys_AddSta(9,1);	
			MakeZDSBFM( AT_AFN_02, FT_F1 );//登录
			pPort->dwLastLoginTime = dwCurTime;		
			return TRUE;
		}
		if ( pUpInfo->shCurRIndex == pTxCtrl->byRIndex )
		{//上帧还没有处理
			if ( nTime >= wValues[0] )
			{//登录超时未应答
				++pUpInfo->byRetryNum;
				if ( pUpInfo->byRetryNum > wValues[1] )
				{//大于重发次数
					pUpInfo->byRetryNum = 0;
					if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
					{
						++pTxCtrl->byRIndex;
					}
#					ifndef WEIHU_GPRS_DEBUG
					if ( p->byLoginNum >= 3 ) 
					{//3次登录失败，重新起通信模块(不包含重发次数)
						Msg2Link( p, MSGR_LINK_HOST );
						p->dwReLinkTm = dwCurTime;
					}
#					endif
					return FALSE;
				}
				sys_AddSta(9,1);	
				return TRUE;//重发
			}
		}
		else
		{
			if ( nTime >= wLogOnTm )
			{// wLogOnTm 秒后重新登录
				sys_AddSta(9,1);
				MakeZDSBFM( AT_AFN_02, FT_F1 );//登录
				pPort->dwLastLoginTime = dwCurTime;
				return TRUE;
			}
		}
		//.确保上次组帧数据能发出去
		CheckTxUpFM();
		return FALSE;//继续等待
	}

	//运行至此，已经登录,后面检查是否需要发送心跳
	nTime = dwCurTime - p->dwLastUpTime; //与最后上传的时间差
#if( XIN_TIAO_TYPE == XTT_ALL )
	nTime = min( nTime, (int)(dwCurTime-p->dwLastAckTime) ); //与最后报文的时间差
#endif	
	if ( pUpInfo->shCurRIndex == pTxCtrl->byRIndex )
	{//上帧还没有处理
		if( pUpInfo->bySEQ & CON )
		{//需要主站确认，现在还没有收到确认帧
			if ( nTime < wValues[0] ) 
			{//还没有超时，继续等待
				return FALSE;
			}
			//超时未应答
			++pUpInfo->byRetryNum;
			if ( pUpInfo->byRetryNum > wValues[1] )
			{//大于重发次数
				pUpInfo->byRetryNum = 0;
				if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
				{
					++pTxCtrl->byRIndex;
				}
				ClrLinkState2(pPort,S_LOG);
				//.gbyLog = FALSE;//重新发登录帧
				return FALSE;
			}
			return TRUE; //重发
		}
		else if ( nTime > 5 )
		{//不需要确认的，等待5秒发送下一帧
			if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
			{
				++pTxCtrl->byRIndex;
			}
			return TRUE;//可以接着发
		}
		return FALSE;//继续等待
	}
	else if ( (p->byNeedXTLogIn&BIT1) && nTime >= (int)wValues[2]*60 )
	{//心跳周期
#if(MOS_MSVC)
		Trace("Tx a Xin Tiao");
#endif
		MakeZDSBFM( AT_AFN_02, FT_F3 ); //心跳
		return TRUE;
	}

	if(g_LcdRegUpFlag)
	{
		g_LcdRegUpFlag=FALSE;
		MakeZDSBFM( AT_AFN_02, FT_F8 ); //新增表地址
		return TRUE;
	}
    
#if(MUSER==MAR_JIANG_SU)
	if ( (pSysCfg->byNetMode==2) ) //混合模式
	{
		 TaskType = TKT_NONE;
		 byLinkState = GetLinkState();
		 if ( (!CheckHaveAutoTask(&TaskType)) && ((byLinkState&S_LOG) == S_LOG) && (pPort->byPhyNo == MRF_PORT) && (p->byLinkAct==1))
		 {	 
			if(dwCurTime-pPort->dwLastLoginTime>59)
			 {	
				p->byLinkAct = 2;
				g_LinkClose = FALSE;
				//.ClrLinkState2(pPort,S_LINK);
				Msg2Link( p, MSGR_CSD_HOST );
				memset( p->pTaskTxCtrl, 0, sizeof(TGB28TxCtrl) );
				dwStopTime=dwCurTime;
			 }
		 }
	}
#endif
	//至此，可以上报新任务啦
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckHaveAutoTask
//	函数功能 : 检查是否有任务需要上报
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月12日
//	返 回 值 : TRUE-有需要上报的 FALSE-无
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////
BOOL CheckHaveAutoTask( TASK_TYPE *rTaskType )
{
TTkGBCfg tkCfg;
BYTE byType;
BYTE byI, byTKStat=0;
TTime tmStart, tmEnd;
TPort *pPort = (TPort*)GethPort();

	CHECKPTR( pPort, FALSE );
#if(MUSER==MAR_JIANG_SU)
	if ( pPort->byPhyNo == MRF_PORT+1 )  //服务器口不主动上报
	{
		*rTaskType = TKT_NONE;
		return FALSE;
	}
#endif
	if(!sys_StatusIsOn(4))
	{
		return FALSE;
	}
	if ( GetEventNum(1)>0) 
	{//且允许上报
		*rTaskType = TKT_EVT;
		return TRUE;
	}
	for ( byI = 1; byI <= MAX_FKTASK_NUM; ++byI )
	{
		//检查1类任务
		if ( task_ReadStatus( byI, FKTK_CLASS1, &byTKStat ) && 1 == byTKStat ) 
		{//任务启动
			byType = FKTK_CLASS1;
			if ( !task_ReadCfg( byI, &byType, &tkCfg ) )
			{
				continue;
			}
			if ( !TaskNeedExec( byI, FKTK_CLASS1, &tkCfg, &tmStart, &tmEnd, TRUE ) )
			{
				continue;
			}
			*rTaskType = TKT_1T;
			return TRUE;
		}
	}
	for ( byI = 1; byI <= MAX_FKTASK_NUM; ++byI )
	{
		//检查2类任务
		if ( task_ReadStatus( byI, FKTK_CLASS2, &byTKStat ) && 1 == byTKStat ) 
		{//任务启动
			byType = FKTK_CLASS2;
			if ( !task_ReadCfg( byI, &byType, &tkCfg ) )
			{
				continue;
			}
			if ( !TaskNeedExec( byI, FKTK_CLASS2, &tkCfg, &tmStart, &tmEnd, TRUE ) )
			{
				continue;
			}
			*rTaskType = TKT_2T;
			return TRUE;
		}
	}
	*rTaskType = TKT_NONE;
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckAutoTask
//	函数功能 : 主站设定的任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月12日
//	返 回 值 : TRUE-有任务上报；FALSE-无任务上报
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////
BOOL CheckAutoTask( void )
{
TTkGBCfg tkCfg;
BYTE byType;
DWORD byI=0, byJ=0,byK=0,dwPackNum=0,dwPackModNum=0,byInterval=15;
BYTE byTKStat=0;
GB28_FULL_FRAME_AFN_BASE afnBaseDwn;
GB28_DATA_SHELL_BASE shBaseDwn;
GB28_DATA_UNIT_ID *pDUI;
TTime tmStart, tmEnd;
Fn_TYPE FnArray[8];
//.	WORD pnArray[64]; //wbw 14.05.07 如设置0xFF 0x00为全部测量点
DWORD FnCnt, FnInd,PnCnt,PnInd,dwUPInteral;
DATA_TYPE_DT_UNION dtu;
TGB2008	*p = (TGB2008*)GethApp();
TPort *pPort = (TPort*)GethPort();
#if (MUSER==MAR_ZHE_JIANG) //wbw 141008
TSysCfg *pSysCfg=&gSysCfg;
TSysData *pSysData=gpSysData;
#endif

	CHECKPTR( p, FALSE );
	CHECKPTR( pPort, FALSE );
#if(MUSER==MAR_JIANG_SU)
	if ( pPort->byPhyNo == MRF_PORT+1 )  //服务器口不主动上报
	{
		return FALSE;
	}
#endif

	if(!sys_StatusIsOn(4))   
	{
		return FALSE;
	}
#if (MUSER==MAR_ZHE_JIANG) //wbw 141008
	//时钟电池电压低未测试
	if(((pPort->byPhyNo==MRF_PORT)||(pPort->byType==MPT_ETHERNET))&&gbyRequestTimeFlag)//GPRS口
	{		
		if((gbyRequestTimeFlag == 1)||(gbyRequestTimeFlag == 3)) 
		{
			if(pSysData->JQDSDATATMP.bySetTimeEFlag == 0)
			{
				pSysData->JQDSDATATMP.bySetTimeEFlag = 1;  //已经开始发送，就等接受结束再进入发送
				//..Trace("updata1:%d",gbyRequestTimeFlag);
				MakeZDSBFM( AT_AFN_0A, FT_F299 );
				//如果gbyRequestTimeFlag == 1 ，发送命令后会变成 gbyRequestTimeFlag == 2
				return	TRUE;
			}			
		}
		//add  by zsm 精确对时
		if(((pSysData->JQDSDATATMP.bySetTimeSFlag==1)||(pSysData->JQDSDATATMP.bySetTimeSFlag==3))
			&&(pSysData->JQDSDATATMP.bySetTimeCount<24)
			&&(pSysData->JQDSDATATMP.bySetTimeEFlag==0))
		{
			pSysData->JQDSDATATMP.bySetTimeEFlag = 1;  //已经开始发送，就等接受结束再进入发送
			//..Trace("updata2:%d",gbyRequestTimeFlag);
			MakeZDSBFM( AT_AFN_0A, FT_F299 );
			return	TRUE;	 //..			//执行此步骤gbyRequestTimeFlag不能由1变2 		
		}
	}
#endif
	//电表事件上报检查
#if FUNC_METEREVENT	
	if(IsHaveNewEventUp())
	{
		MakeZDSBFM( AT_AFN_10, FT_F10 );
		return TRUE;
	}
#endif
	//上报重要事件
	if ( GetEventNum(1) > 0 ) 
	{
		MakeZDSBFM( AT_AFN_0E, FT_F1 );
		return TRUE;
	}
	for ( byI = 1; byI <= MAX_FKTASK_NUM; ++byI )
	{
		//检查1类任务
		if ( task_ReadStatus( (BYTE)byI, FKTK_CLASS1, &byTKStat ) && 1 == byTKStat ) 
		{//任务启动
			byType = FKTK_CLASS1;
			if ( !task_ReadCfg( (BYTE)byI, &byType, &tkCfg ) )
			{
				continue;
			}
			if ( !TaskNeedExec( (BYTE)byI, FKTK_CLASS1, &tkCfg, &tmStart, &tmEnd, FALSE ) )
			{
				continue;
			}
			//执行任务
			if ( !SmockWriteAFNdwn( p->pTaskTxCtrl, &afnBaseDwn, &shBaseDwn, AT_AFN_0C ) ) 
			{
				return FALSE;
			}
			for ( byJ=0; byJ<tkCfg.byDataNum; ++byJ )
			{
				AddDwn( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
				pDUI = (GB28_DATA_UNIT_ID*)Data(&shBaseDwn);
				if ( pDUI == NULLP )
				{
					return FALSE;
				}
				pDUI->byDA1 = LOBYTE(tkCfg.Cfg2[byJ].wDA);
				pDUI->byDA2 = HIBYTE(tkCfg.Cfg2[byJ].wDA);
				pDUI->byDT1 = LOBYTE(tkCfg.Cfg2[byJ].wDT);
				pDUI->byDT2 = HIBYTE(tkCfg.Cfg2[byJ].wDT);
				MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
			}
			AddTp( &afnBaseDwn, &shBaseDwn );
			AddTail( NULLP, &shBaseDwn );
			DealAfn0C( &afnBaseDwn, (BYTE)byI );
			return TRUE;
		}
	}
	for ( byI = 1; byI <= MAX_FKTASK_NUM; ++byI )
	{
		//检查2类任务

		if ( task_ReadStatus( (BYTE)byI, FKTK_CLASS2, &byTKStat ) && 1 == byTKStat ) 
		{//任务启动
			byType = FKTK_CLASS2;
			if ( !task_ReadCfg( (BYTE)byI, &byType, &tkCfg ) )
			{
				continue;
			}
			if ( !TaskNeedExec( (BYTE)byI, FKTK_CLASS2, &tkCfg, &tmStart, &tmEnd, FALSE ) )
			{
				continue;
			}
			dwPackNum = (tkCfg.byDataNum/5);
			dwPackModNum = (tkCfg.byDataNum%5);
			for ( byK=0;byK<dwPackNum;byK++ )
			{
				//执行任务
				if ( !SmockWriteAFNdwn( p->pTaskTxCtrl, &afnBaseDwn, &shBaseDwn, AT_AFN_0D ) ) 
				{
					return FALSE;
				}
				for ( byJ=(byK*5); byJ<(byK+1)*5; ++byJ )
				{
					AddDwn( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
					pDUI = (GB28_DATA_UNIT_ID*)Data(&shBaseDwn);
					if ( pDUI == NULLP )
					{
						return FALSE;
					}
					pDUI->byDA1 = LOBYTE(tkCfg.Cfg2[byJ].wDA);
					pDUI->byDA2 = HIBYTE(tkCfg.Cfg2[byJ].wDA);
					pDUI->byDT1 = LOBYTE(tkCfg.Cfg2[byJ].wDT);
					pDUI->byDT2 = HIBYTE(tkCfg.Cfg2[byJ].wDT);
					FnCnt = GetCurFnTypes(&shBaseDwn,FnArray);
					PnCnt = GetCurpns(&shBaseDwn,p->pnArray);
					MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
					for (PnInd=0; PnInd<PnCnt; ++PnInd)
					{
						for ( FnInd=0; FnInd<FnCnt; ++FnInd)
						{
							switch( GetAfn0DTD( &shBaseDwn, FnArray[FnInd] ) ) 
							{
							case TT_D://日冻结
 #if MUSER == MAR_AN_HUI
 //zhj 2014.5.10
 								if( (FnArray[FnInd]==FT_F1) || (FnArray[FnInd]==FT_F2) || (FnArray[FnInd] == FT_F161) || (FnArray[FnInd] ==FT_F163) )
 									return FALSE;
 #endif
								dtu.pDTd = (GB28_Td_d*)Data(&shBaseDwn);
								GB28_DT20ToTime( &dtu.pDTd->dtTime, &tmStart, TD21 );
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray[FnInd] );
								break;
							case TT_M://月冻结
								dtu.pDTm = (GB28_Td_m*)Data(&shBaseDwn);
								GB28_DT21ToTime( &dtu.pDTm->dtTime, &tmStart, TD21 );
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray[FnInd] );
								break;
							case TT_C://曲线冻结
								dtu.pDTc = (GB28_Td_c*)Data(&shBaseDwn);
								GB28_DT15ToTime( &dtu.pDTc->dtTime, &tmStart, TD21 );
								//dtu.pDTc->byDensity 数据密度和数据点数到0D中根据情况处理
								//dtu.pDTc->byPointNum
								byInterval	= mp_GDWGetFnFrzInterval(p->pnArray[PnInd],(BYTE)FnArray[FnInd]);
								dwUPInteral	= tkCfg.byFre_Up*byInterval; //15;
								if(dwUPInteral == 30)
								{
									dtu.pDTc->byDensity	= 2;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+29)/30);
								}
								else if(dwUPInteral == 60)
								{
									dtu.pDTc->byDensity	= 3;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+59)/60);
								}
								else if(dwUPInteral == 15)
								{
									dtu.pDTc->byDensity		= 1;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+14)/15);
								}							
								else if(dwUPInteral == 5)
								{
									dtu.pDTc->byDensity	= 0xFE;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+4)/5);
								}	
								else if(dwUPInteral == 1)
								{
									dtu.pDTc->byDensity	= 0xFF;
									dtu.pDTc->byPointNum	= (BYTE)(Time2Min(&tmEnd)-Time2Min(&tmStart));
								}							
								else if(dwUPInteral)
								{//非对齐10,20,2,3,4
									if((dwUPInteral % 15) == 0)
									{
										dtu.pDTc->byDensity	= 1;									
										dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+14)/15);
									}
									else if((dwUPInteral % 5) == 0)
									{
										dtu.pDTc->byDensity	= 0xFE;									
										dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+4)/5);
									}
									else
									{
										dtu.pDTc->byDensity	= 0xFF;									
										dtu.pDTc->byPointNum	= (BYTE)(Time2Min(&tmEnd)-Time2Min(&tmStart));
									}
								}
								if(dtu.pDTc->byPointNum == 0)
									dtu.pDTc->byPointNum	= 1;
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray[FnInd] );
								break;
							default: //未知，取消此项数据单元标识
								if (FnInd==0)
								{
									MovePrev( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
								}
								break;
							}
						}
					}
				}
				AddTp( &afnBaseDwn, &shBaseDwn );
				AddTail( NULLP, &shBaseDwn );
				DealAfn0D( &afnBaseDwn, 1, /*(BYTE)max(tkCfg.GB.byFre_Up,1)*/1, &tmEnd ); //zhj 2014.10.19
			}
			//for ( byK=0;byK<dwPackModNum;byK++ )
			{
				//执行任务
				if ( !SmockWriteAFNdwn( p->pTaskTxCtrl, &afnBaseDwn, &shBaseDwn, AT_AFN_0D ) ) 
				{
					return FALSE;
				}
				for ( byJ=(dwPackNum*5); byJ<(dwPackModNum+(dwPackNum*5)); ++byJ )
				{
					AddDwn( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
					pDUI = (GB28_DATA_UNIT_ID*)Data(&shBaseDwn);
					if ( pDUI == NULLP )
					{
						return FALSE;
					}
					pDUI->byDA1 = LOBYTE(tkCfg.Cfg2[byJ].wDA);
					pDUI->byDA2 = HIBYTE(tkCfg.Cfg2[byJ].wDA);
					pDUI->byDT1 = LOBYTE(tkCfg.Cfg2[byJ].wDT);
					pDUI->byDT2 = HIBYTE(tkCfg.Cfg2[byJ].wDT);
					FnCnt = GetCurFnTypes(&shBaseDwn,FnArray);
					PnCnt = GetCurpns(&shBaseDwn,p->pnArray);
					MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
					for (PnInd=0; PnInd<PnCnt; ++PnInd)
					{
						for ( FnInd=0; FnInd<FnCnt; ++FnInd)
						{
							switch( GetAfn0DTD( &shBaseDwn, FnArray[FnInd] ) ) 
							{
							case TT_D://日冻结
 #if MUSER == MAR_AN_HUI
 //zhj 2014.5.10
								if( (FnArray[FnInd]==FT_F1) || (FnArray[FnInd]==FT_F2) || (FnArray[FnInd] == FT_F161) || (FnArray[FnInd] ==FT_F163) )
 									return FALSE;
 #endif
								dtu.pDTd = (GB28_Td_d*)Data(&shBaseDwn);
								GB28_DT20ToTime( &dtu.pDTd->dtTime, &tmStart, TD21 );
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray[FnInd] );
								break;
							case TT_M://月冻结
								dtu.pDTm = (GB28_Td_m*)Data(&shBaseDwn);
								GB28_DT21ToTime( &dtu.pDTm->dtTime, &tmStart, TD21 );
								MoveNextAfn0Ddwn( &shBaseDwn, FnArray[FnInd] );
								break;
							case TT_C://曲线冻结
								dtu.pDTc = (GB28_Td_c*)Data(&shBaseDwn);
								GB28_DT15ToTime( &dtu.pDTc->dtTime, &tmStart, TD21 );
								//dtu.pDTc->byDensity 数据密度和数据点数到0D中根据情况处理
								//dtu.pDTc->byPointNum
								byInterval	= mp_GDWGetFnFrzInterval(p->pnArray[PnInd],(BYTE)FnArray[FnInd]);
								dwUPInteral	= tkCfg.byFre_Up*byInterval; //15;
								if(dwUPInteral == 30)
								{
									dtu.pDTc->byDensity	= 2;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+29)/30);
								}
								else if(dwUPInteral == 60)
								{
									dtu.pDTc->byDensity	= 3;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+59)/60);
								}
								else if(dwUPInteral == 15)
								{
									dtu.pDTc->byDensity		= 1;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+14)/15);
								}							
								else if(dwUPInteral == 5)
								{
									dtu.pDTc->byDensity	= 0xFE;
									dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+4)/5);
								}	
								else if(dwUPInteral == 1)
								{
									dtu.pDTc->byDensity	= 0xFF;
									dtu.pDTc->byPointNum	= (BYTE)(Time2Min(&tmEnd)-Time2Min(&tmStart));
								}							
								else if(dwUPInteral)
								{//非对齐10,20,2,3,4
									if((dwUPInteral % 15) == 0)
									{
										dtu.pDTc->byDensity	= 1;									
										dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+14)/15);
									}
									else if((dwUPInteral % 5) == 0)
									{
										dtu.pDTc->byDensity	= 0xFE;									
										dtu.pDTc->byPointNum	= (BYTE)((Time2Min(&tmEnd)-Time2Min(&tmStart)+4)/5);
									}
									else
									{
										dtu.pDTc->byDensity	= 0xFF;									
										dtu.pDTc->byPointNum	= (BYTE)(Time2Min(&tmEnd)-Time2Min(&tmStart));
									}
								}
								if(dtu.pDTc->byPointNum == 0)
									dtu.pDTc->byPointNum	= 1;
									MoveNextAfn0Ddwn( &shBaseDwn, FnArray[FnInd] );
								break;
							default: //未知，取消此项数据单元标识
								if (FnInd==0)
								{
									MovePrev( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
								}
								break;
							}
						}
					}
				}
				AddTp( &afnBaseDwn, &shBaseDwn );
				AddTail( NULLP, &shBaseDwn );
				DealAfn0D( &afnBaseDwn, 1, /*(BYTE)max(tkCfg.GB.byFre_Up,1)*/1, &tmEnd ); //zhj 2014.10.19
			}
			return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TaskNeedExec
//	函数功能 : 判断任务是否需要执行
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月25日
//	返 回 值 : T - 执行任务；F - 不执行任务 
//	参数说明 :	pSTm 返回取数据的开始时间，只用于二类数据
//				pETm 返回取数据的结束时间，只用于二类数据
//				bTest T-测试是否有任务需要上报 F-不是测试
///////////////////////////////////////////////////////////////
//#define TASK_MAX_START_TIME	4320		//二类数据上报补报最大时间(分)
//#define TASK_MAX_START_MON	3			//二类数据(月冻结)上报补报最大月份数
BOOL TaskNeedExec( BYTE byTaskNo, BYTE byType, TTkGBCfg *pTkCfg, TTime *pSTm, TTime *pETm, BOOL bTest )
{
TTime tmCur, tmStart, tmSend;
DWORD dwMinsBase, dwMinsCur=0,/*Var.dwLastSaveTime, */dwMinsStart=0;
DWORD byDiff;
TGB2008	*p = (TGB2008*)GethApp();
DWORD dwInd = (byType==FKTK_CLASS1)?0:1;
DWORD TASK_MAX_START_TIME;	//二类数据上报补报最大时间(分)
BYTE TASK_MAX_START_MON;	//二类数据(月冻结)上报补报最大月份数

	CHECKPTR( pTkCfg, FALSE );
	CHECKPTR( pSTm, FALSE );
	CHECKPTR( pETm, FALSE );
	CHECKPTR( p, FALSE );

	if ( 0 == dwInd )
	{
		if ( !GetTime( &tmCur ) )
		{
			return FALSE;
		}
		dwMinsCur = Time2Min( &tmCur );
	}
	else
	{
		Min2Time( dwMinsCur, &tmCur );//用最后存储时间作为当前时间判断，避免二类数据未存先报
	}
	dwMinsBase = Time2Min( &pTkCfg->BaseTime );
	
	//参数检查
	if(pTkCfg->Interval_Up.byTime == 0)
		return FALSE;
	if ( p->dwTaskSendTime[dwInd][byTaskNo]>dwMinsCur )
		p->dwTaskSendTime[dwInd][byTaskNo] = 0;
	switch( pTkCfg->Interval_Up.byUnit ) 
	{
	case 1://时
//		if ( 0 != ((dwMinsCur-dwMinsBase)/60)%pTkCfg->GB.Interval_Up.byTime ) 
//		{//不在小时周期
//			return FALSE;
//		}
		if ( dwMinsBase > dwMinsCur ) 
		{//未到设定时间
			p->dwTaskSendTime[dwInd][byTaskNo] = ((dwMinsCur-dwMinsBase)/60/pTkCfg->Interval_Up.byTime)*60*pTkCfg->Interval_Up.byTime+dwMinsBase-60*pTkCfg->Interval_Up.byTime;
			return FALSE;
		}
		if (0==p->dwTaskSendTime[dwInd][byTaskNo])
		{//终端刚启动，或任务刚设置，当前时间(规整到分钟)为发送时间
			p->dwTaskSendTime[dwInd][byTaskNo] = ((dwMinsCur-dwMinsBase)/60/pTkCfg->Interval_Up.byTime)*60*pTkCfg->Interval_Up.byTime+dwMinsBase;
			return FALSE;
		}
		if ( dwMinsCur < (p->dwTaskSendTime[dwInd][byTaskNo]+(pTkCfg->Interval_Up.byTime*60)) )
		{//已发送过
			return FALSE;
		}
		if (bTest)
		{//有任务上报
			return TRUE;
		}
		//规整当前时间为理论正点发送时间,只需规整分钟
		dwMinsCur = ((dwMinsCur-dwMinsBase)/60/pTkCfg->Interval_Up.byTime)*60*pTkCfg->Interval_Up.byTime+dwMinsBase;

		TASK_MAX_START_TIME = pTkCfg->Interval_Up.byTime*60;

		dwMinsStart = max( p->dwTaskSendTime[dwInd][byTaskNo], dwMinsCur-TASK_MAX_START_TIME );
		if ( 0 == dwInd )
		{
			p->dwTaskSendTime[dwInd][byTaskNo] = dwMinsCur;
		}
		else
		{
			if ( dwMinsStart%15 ) 
			{//有余数取开始时间后的第一个有效冻结点
				dwMinsStart += 14;
			}
			dwMinsStart = (dwMinsStart/15)*15;
			p->dwTaskSendTime[dwInd][byTaskNo] = min( dwMinsCur, (dwMinsStart + pTkCfg->Interval_Up.byTime*60) );
			Min2Time( dwMinsStart, pSTm );
			Min2Time( p->dwTaskSendTime[dwInd][byTaskNo], pETm );
		}
		
		return TRUE;
	case 2://日
//		if ( 0 != ((dwMinsCur-dwMinsBase)/1440)%pTkCfg->GB.Interval_Up.byTime ) 
//		{//不在日周期
//			return FALSE;
//		}
		if ( dwMinsBase > dwMinsCur ) 
		{//未到设定时间
			p->dwTaskSendTime[dwInd][byTaskNo] = ((dwMinsCur-dwMinsBase)/1440/pTkCfg->Interval_Up.byTime)*1440*pTkCfg->Interval_Up.byTime+dwMinsBase-1440*pTkCfg->Interval_Up.byTime;
			return FALSE;
		}
		if (0==p->dwTaskSendTime[dwInd][byTaskNo])
		{//终端刚启动，或任务刚设置，当前时间(规整到小时)为发送时间
			p->dwTaskSendTime[dwInd][byTaskNo] = ((dwMinsCur-dwMinsBase)/1440/pTkCfg->Interval_Up.byTime)*1440*pTkCfg->Interval_Up.byTime+dwMinsBase;
			return FALSE;
		}
		if ( dwMinsCur < (p->dwTaskSendTime[dwInd][byTaskNo]+(pTkCfg->Interval_Up.byTime*1440)) )
		{//已发送过
			return FALSE;
		}
		if (bTest)
		{//有任务上报
			return TRUE;
		}
		//规整当前时间为理论正点发送时间
		dwMinsCur = ((dwMinsCur-dwMinsBase)/1440/pTkCfg->Interval_Up.byTime)*1440*pTkCfg->Interval_Up.byTime+dwMinsBase;

		TASK_MAX_START_TIME = pTkCfg->Interval_Up.byTime*1440;

		dwMinsStart = max( p->dwTaskSendTime[dwInd][byTaskNo], (dwMinsCur-TASK_MAX_START_TIME) );
		if ( 0 == dwInd ) 
		{
			p->dwTaskSendTime[dwInd][byTaskNo] = dwMinsCur;
		}
		else
		{
			if ( dwMinsStart%15 ) 
			{//有余数取开始时间后的第一个有效冻结点
				dwMinsStart += 14;
			}
			dwMinsStart = (dwMinsStart/15)*15;
			p->dwTaskSendTime[dwInd][byTaskNo] = min( dwMinsCur, (dwMinsStart+pTkCfg->Interval_Up.byTime*1440) );
			Min2Time( dwMinsStart, pSTm );
			Min2Time( p->dwTaskSendTime[dwInd][byTaskNo], pETm );
		}
		return TRUE;
	case 3://一个月为周期，2个以上暂不考虑
		if ( 0 != ( (tmCur.wYear-pTkCfg->BaseTime.wYear)*12
			   + tmCur.Mon - pTkCfg->BaseTime.Mon
			 )%pTkCfg->Interval_Up.byTime
		   )
		{//不是指定月周期
			return FALSE;
		}
		if (0==p->dwTaskSendTime[dwInd][byTaskNo])
		{//终端刚启动，或任务刚设置，当前时间为发送时间
			tmSend = tmCur;
			tmSend.Day = pTkCfg->BaseTime.Day;
			tmSend.Hour = pTkCfg->BaseTime.Hour;
			tmSend.Min = pTkCfg->BaseTime.Min;
			p->dwTaskSendTime[dwInd][byTaskNo] = Time2Min( &tmSend );
			return FALSE;
		}
		Min2Time( p->dwTaskSendTime[dwInd][byTaskNo], &tmSend );
		if (tmCur.Mon>=tmSend.Mon)
		{
			byDiff = tmCur.Mon-tmSend.Mon;
		}
		else
		{
			byDiff = tmCur.Mon+12-tmSend.Mon;
		}
		if ( byDiff < (pTkCfg->Interval_Up.byTime) )
		{//已发送过
			return FALSE;
		}
		//当月，判天、小时、分钟
		if ( tmCur.Day<pTkCfg->BaseTime.Day )
		{
			return FALSE;
		}
		if( (dwMinsCur%1440) < (dwMinsBase%1440) )
		{//已发送过
			return FALSE;
		}
		if (bTest)
		{//有任务上报
			return TRUE;
		}
		//规整当前时间为理论正点发送时间
		tmCur.Day = pTkCfg->BaseTime.Day;
		tmCur.Hour = pTkCfg->BaseTime.Hour;
		tmCur.Min = pTkCfg->BaseTime.Min;
		dwMinsCur = Time2Min( &tmCur );


		TASK_MAX_START_MON = pTkCfg->Interval_Up.byTime;

		if (dwMinsCur > p->dwTaskSendTime[dwInd][byTaskNo]+TASK_MAX_START_MON*44640)
		{//超过TASK_MAX_START_MON个月(按31天算))
			tmStart = tmCur;
			//byTime不会超过12,afn04处限制
			if ( tmStart.Mon > TASK_MAX_START_MON ) 
			{
				tmStart.Mon -= TASK_MAX_START_MON; 
			}
			else
			{
				tmStart.wYear -= 1;
				tmStart.Mon = 12 + tmStart.Mon - TASK_MAX_START_MON;
			}
		}
		else
		{
			Min2Time( p->dwTaskSendTime[dwInd][byTaskNo], &tmStart );
		}
		dwMinsStart = Time2Min( &tmStart );
		if ( 0==dwInd )
		{
			p->dwTaskSendTime[dwInd][byTaskNo] = dwMinsCur;
		}
		else
		{
			if ( dwMinsStart%15 ) 
			{//有余数取开始时间后的第一个有效冻结点
				dwMinsStart += 14;
			}
			dwMinsStart = (dwMinsStart/15)*15;
			(*pETm) = tmStart;
			//不考虑byTime>12
			if ( tmStart.Mon+pTkCfg->Interval_Up.byTime > 12 )
			{
				++pETm->wYear;
				pETm->Mon = tmStart.Mon+pTkCfg->Interval_Up.byTime-12;
			}
			else
			{
				pETm->Mon += pTkCfg->Interval_Up.byTime;
			}
			p->dwTaskSendTime[dwInd][byTaskNo] = min( dwMinsCur, Time2Min(pETm) );
			Min2Time( dwMinsStart, pSTm );
			Min2Time( p->dwTaskSendTime[dwInd][byTaskNo], pETm );
		}
		return TRUE;
	case 0://分
	default:
		if ( dwMinsBase > dwMinsCur ) 
		{//未到设定时间
			p->dwTaskSendTime[dwInd][byTaskNo] = ((dwMinsCur-dwMinsBase)/pTkCfg->Interval_Up.byTime)*pTkCfg->Interval_Up.byTime+dwMinsBase-pTkCfg->Interval_Up.byTime;
			return FALSE;
		}
		if (0==p->dwTaskSendTime[dwInd][byTaskNo])
		{//终端刚启动，或任务刚设置，当前时间(规整到分钟)为发送时间
			p->dwTaskSendTime[dwInd][byTaskNo] = ((dwMinsCur-dwMinsBase)/pTkCfg->Interval_Up.byTime)*pTkCfg->Interval_Up.byTime+dwMinsBase;
			return FALSE;
		}
		if ( dwMinsCur < (p->dwTaskSendTime[dwInd][byTaskNo]+(pTkCfg->Interval_Up.byTime)) )
		{//已发送过
			return FALSE;
		}
		if (bTest)
		{//有任务上报
			return TRUE;
		}
		//规整当前时间为理论正点发送时间
		dwMinsCur = ((dwMinsCur-dwMinsBase)/pTkCfg->Interval_Up.byTime)*pTkCfg->Interval_Up.byTime+dwMinsBase;


		TASK_MAX_START_TIME = pTkCfg->Interval_Up.byTime;

		dwMinsStart = max( p->dwTaskSendTime[dwInd][byTaskNo], dwMinsCur-TASK_MAX_START_TIME );
		if ( dwInd == 0 )
		{
			p->dwTaskSendTime[dwInd][byTaskNo] = dwMinsCur;
		}
		else
		{
			//周期小于15时取15分作为前一个时间点
			if ( dwMinsStart%15 ) 
			{//有余数取开始时间后的第一个有效冻结点
				dwMinsStart += 14;
			}
			dwMinsStart = (dwMinsStart/15)*15;
			p->dwTaskSendTime[dwInd][byTaskNo] = min( dwMinsCur, dwMinsStart+max(15,pTkCfg->Interval_Up.byTime) );
			Min2Time( dwMinsStart, pSTm );
			Min2Time( p->dwTaskSendTime[dwInd][byTaskNo], pETm );
		}
		return TRUE;
	}
	return FALSE;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : CheckTxAckFM
//	函数功能 : 检查回答报文
//	处理过程 : 如果有回答报文，需要立即发送
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月14日
//	返 回 值 :  TR_SENDING - 底层没发完
//			    TR_CAN_SEND - 没有发送的报文
//			    TR_LESS_INTVL - 小于帧间隔
//			    TR_SEND_NEW - 发送报文 
//			    TR_ERR - 出错
//				TR_PREV - 上帧没有处理完毕
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////

TX_RESULT CheckTxAckFM( void )
{
TGB2008	*p=(TGB2008	*)GethApp();
TAckFMInfo	*pAckInfo;
TGB28TxCtrl	*pTxCtrl;
TTx *pTx = GetTx();
TPort *pPort = (TPort*)GethPort();
DWORD dwCurTime;
int nTime;
DWORD dwAckDelay=3;

	CHECKPTR( pPort, TR_ERR );
	CHECKPTR( p, TR_ERR );
	pAckInfo = &p->AckInfo;
	CHECKPTR( pAckInfo, TR_ERR );
	pTxCtrl = pAckInfo->pTxCtrl;
	CHECKPTR( pTxCtrl, TR_ERR );

	if(pPort->byPhyNo == MRF_PORT) //确认延时
		dwAckDelay	= 6;
	//GetTime( &time );
	dwCurTime = indw( MREG_Y2KSECS );//Time2Sec( &time );
	//等待发送结束
	if ( pTx->dwRptr < pTx->dwWptr ) 
	{//底层没有发送完
		p->dwLastAckTime = dwCurTime;
		return TR_SENDING;
	}

	if ( pTxCtrl->byRIndex == pTxCtrl->byWIndex )
	{//无发送报文
		return TR_CAN_SEND;
	}
	if (p->dwLastAckTime < p->dwLastUpTime)
	{//连续上报
		nTime = dwCurTime - p->dwLastUpTime; //与最后上传的时间差
		if ( (nTime<dwAckDelay) && (nTime>=0) )
		{//时间间隔太小
			return TR_SENDING;
		}
	}
	if((BYTE)(pTxCtrl->byWIndex - pTxCtrl->byRIndex) >= GB28_BUF_NUM )
	{
		pTxCtrl->byRIndex = pTxCtrl->byWIndex - GB28_BUF_NUM;
	}
#if (MUSER==MAR_JIANG_SU || MUSER==MAR_SHAN_DONG)
	if( 1==0 )
#else
	if (p->byRxAddrType&0x03)
#endif
	{//广播地址或组地址不应答
		p->byRxAddrType = 0;
		if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
		{
			++pTxCtrl->byRIndex;
		}
		return TR_CAN_SEND;
	}
	memcpy( pTx->pBuf, pTxCtrl->GBTx[pTxCtrl->byRIndex%GB28_BUF_NUM].Buf,
			pTxCtrl->GBTx[pTxCtrl->byRIndex%GB28_BUF_NUM].wLen );
	pTx->dwRptr = 0;
	pTx->dwWptr = pTxCtrl->GBTx[pTxCtrl->byRIndex%GB28_BUF_NUM].wLen;
	p->dwLastUpTime = dwCurTime;
#if(MUSER == MAR_SHAN_DONG)
	if(bRS232InWatch)
		RS232WatchTx(pTx->pBuf,(WORD)pTx->dwWptr);
#endif
#if(MAR_BEI_JING == MUSER && LCD_SHOW_MODE == LSM_8)
	memset(LcdBufWatch[2],0,60*sizeof(char));
	memcpy(LcdBufWatch[2],pTxCtrl->GBTx[pTxCtrl->byRIndex%GB28_BUF_NUM].Buf,60*sizeof(char));
#endif

	if ( pTxCtrl->byRIndex != pTxCtrl->byWIndex ) 
		++pTxCtrl->byRIndex;

	if ( pTxCtrl->byRIndex == pTxCtrl->byWIndex )
		p->dwLastAckTime	= dwCurTime;//防止连续上报时
	else
		p->dwLastAckTime	= dwCurTime-1;//防止连续上报时
	return TR_SEND_NEW;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckTxUpFM
//	函数功能 : 检查主动发送的帧，以及帧控制
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年12月12日
//	返 回 值 :  TR_SENDING - 底层没发完
//			    TR_CAN_SEND - 没有发送的报文
//			    TR_LESS_INTVL - 小于帧间隔
//			    TR_SEND_NEW - 发送报文 
//			    TR_ERR - 出错
//				TR_PREV - 上帧没有处理完毕
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////
TX_RESULT CheckTxUpFM(void)
{
TGB2008	*p = (TGB2008*)GethApp();
	TPort *pPort = (TPort*)GethPort();
TUpFMInfo *pUpInfo;
TGB28TxCtrl *pTxCtrlUp;
TTx *pTx = GetTx();
DWORD dwCurTime;
TTime time;
int nTime;
	DWORD dwUpDelay=5;

	CHECKPTR( pPort, TR_ERR );
	CHECKPTR( p, TR_ERR );
	pUpInfo = &p->UpInfo;
	CHECKPTR( pUpInfo, TR_ERR );
	pTxCtrlUp = pUpInfo->pTxCtrl;
	CHECKPTR( pTxCtrlUp, TR_ERR );

	if(pPort->byPhyNo == MRF_PORT) //确认延时
		dwUpDelay	= 8;
	GetTime( &time );
	dwCurTime = Time2Sec( &time );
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
	if ( IsMaster() )
	{//主级联判断间隔，从级联不判断间隔（作为08应答）
		nTime = dwCurTime - p->dwLastUpTime; //与最后上传的时间差
		nTime = min( nTime, (int)(dwCurTime-p->dwLastAckTime) ); //与最后报文的时间差
		if ( (nTime<dwUpDelay) && (nTime>=0) )
		{//时间间隔太小
			return TR_SENDING;
		}
	}
	else
	{//从级联时，08应答写在主动上报缓冲作为应答，当为广播地址或组地址不应答
		if (p->byRxAddrType&0x03)
		{//
			p->byRxAddrType = 0;
			if ( pTxCtrlUp->byRIndex != pTxCtrlUp->byWIndex ) 
			{
				++pTxCtrlUp->byRIndex;
			}
			return TR_CAN_SEND;
		}
	}
	if((BYTE)(pTxCtrlUp->byWIndex - pTxCtrlUp->byRIndex) >= GB28_BUF_NUM )
	{
		pTxCtrlUp->byRIndex = pTxCtrlUp->byWIndex - GB28_BUF_NUM;
	}
	memcpy( pTx->pBuf, pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%GB28_BUF_NUM].Buf,
			pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%GB28_BUF_NUM].wLen );
	pTx->dwRptr = 0;
	pTx->dwWptr = pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%GB28_BUF_NUM].wLen;
	pUpInfo->shCurRIndex = pTxCtrlUp->byRIndex;
	p->dwLastUpTime = dwCurTime;
#if(MUSER == MAR_SHAN_DONG)
	if(bRS232InWatch)
		RS232WatchTx(pTx->pBuf,(WORD)pTx->dwWptr);
#endif
#if(MAR_BEI_JING == MUSER && LCD_SHOW_MODE == LSM_8)
	memset(LcdBufWatch[2],0,60*sizeof(char));
	memcpy(LcdBufWatch[2],pTxCtrlUp->GBTx[pTxCtrlUp->byRIndex%GB28_BUF_NUM].Buf,60*sizeof(char));
#endif

	return TR_SEND_NEW;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MakeZDSBFM
//	函数功能 : 组织主动上报类的报文
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月26日
//	返 回 值 : 
//	参数说明 : at - AFN 类型；
//				ft - Fn类型,只在at=AT_AFN_02时使用(FT_F1登录、2心跳、3注销)，其他输入FT_NUL
///////////////////////////////////////////////////////////////
void MakeZDSBFM( AFN_TYPE at, Fn_TYPE ft )
{
GB28_FULL_FRAME_AFN_BASE afnBaseUp; 
GB28_DATA_SHELL_BASE shBaseUp; 
DWORD dwValue[2];
TGBEvent2 event;
DATA_TYPE_AFN0E_UNION_UP dtUnionUp;
DATA_TYPE_ERC_UNION ercUnionUp;
TGB2008	*p = (TGB2008*)GethApp();
BYTE byPtr = 0, byIsStart=0;
FLAG_ARRAY_UNION uValue; //数据参数数组
TRouterInfo *pRInfo = (TRouterInfo*)GetRouterInfo();
TTime Time;
#if (GB2008_DEFINE_EX==CHONG_QING_EX)
DATA_TYPE_AFN0C_UNION_UP dtuUp;
DATA_TYPE_AFN0C_UNION_UP_ARRAY dutUpArry; 
WORD wInd,wCnt;
TTime time;
#endif
#if(MUSER==MAR_ZHE_JIANG)
DATA_TYPE_AFN04_UNION dt04UnionUp;
TSysData *pSysData=gpSysData;
TSysCfg *pSysCfg=&gSysCfg;
#endif

	CHECKPTR0( p );
	CHECKPTR0( pRInfo );
	if ( WR_ERR == SmockWriteAFNup( p->UpInfo.pTxCtrl, &afnBaseUp, &shBaseUp, at, NULLP ) )
	{
		return;
	}
	p->UpInfo.byAfn = at;
	p->UpInfo.ftSend = ft;
	p->UpInfo.byRetryNum = 0;
	memset(&uValue,0,sizeof(FLAG_ARRAY_UNION));
	switch( at )
	{
#if FUNC_METEREVENT
	case AT_AFN_10: //主动上报
		{
			TMeterEventBuf *pEventBuf=pGetMeterEventBuf();
			DATA_TYPE_AFN10_UNION_UP dtUnionUp2;
			BYTE Addr[6],*pBB;
			TMP *pMP=pGetMP((BYTE)pEventBuf->wMPNo);
			if(NULL == pMP) //zhj 2014.8.20 增加防护
				break;
			Addr[5]	= HIBYTE(pMP->Cfg.Met.wAddrEx);
			Addr[4]	= LOBYTE(pMP->Cfg.Met.wAddrEx);
			Addr[3]	= HHBYTE(pMP->Cfg.Met.dwAddr);
			Addr[2]	= HLBYTE(pMP->Cfg.Met.dwAddr);
			Addr[1]	= LHBYTE(pMP->Cfg.Met.dwAddr);
			Addr[0]	= LLBYTE(pMP->Cfg.Met.dwAddr);

			afnBaseUp.pFrame->Ctrl.byCtrl	 |= CC_PRM1_CLASS1; //功能码
			afnBaseUp.pFrame->dataHead.bySEQ |= CON;			//需对方确认
			p->UpInfo.bySEQ = afnBaseUp.pFrame->dataHead.bySEQ;
			AddUnitID( NULLP, &shBaseUp, ft, 0, pEventBuf->byTxLen+100 );
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_10, FT_F10 );
			dtUnionUp2.pAfn10F10up = (GB28_DATA_AFN10_F10_UP*)Data( &shBaseUp );
#if(MUSER == MAR_HE_NAN) //zhj 2014.8.20 河南端口定义特殊
			dtUnionUp2.pAfn10F10up->byPort	= (BYTE)(pMP->Cfg.Met.byPortNo);	
#else
			dtUnionUp2.pAfn10F10up->byPort	= (BYTE)(pMP->Cfg.Met.byPortNo+1);	
#endif
			if(pMP->Cfg.Met.byPortNo == PORT_ZB) //zhj 2014.11.29 载波端口
				dtUnionUp2.pAfn10F10up->byPort = 31;
			memcpy(&dtUnionUp2.pAfn10F10up->aimAddress,Addr,6);
			dtUnionUp2.pAfn10F10up->byDataFlagNum = pEventBuf->byDINum;
			dtUnionUp2.pAfn10F10up->byResult= 6;
			pBB	= &dtUnionUp2.pAfn10F10up->_byDataStartAddr;
			memcpy(pBB,pEventBuf->Buf,pEventBuf->byTxLen);
			shBaseUp._pCursor	 = (void*)( (DWORD)shBaseUp._pCursor+ 9+pEventBuf->byTxLen);
		}
		AddEC( NULLP, &shBaseUp );
		AddTp( NULLP,  &shBaseUp );
		AddTail( NULLP, &shBaseUp );
		break;
#endif
	case AT_AFN_02://登录、退出登录、心跳
		

		if( ft == FT_F1 ) 
		{//登录	
			++p->byLoginNum;
		}
		afnBaseUp.pFrame->Ctrl.byCtrl |= CC_PRM1_LINK; //功能码
		afnBaseUp.pFrame->dataHead.bySEQ |= CON; //需对方确认
		p->UpInfo.bySEQ = afnBaseUp.pFrame->dataHead.bySEQ;
		AddUnitID( NULLP, &shBaseUp, ft, 0, 0 );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		if(ft == FT_F3)
		{//心跳
			GetTime(&Time);
			GB28_DT01ToTime( (GB28_DATA_TYPE_01*)&afnBaseUp.pFrame->_byDataStartAddr, &Time, TD21 );
			shBaseUp._pCursor = (void*)((DWORD)shBaseUp._pCursor + 6);
		}
		AddTail( NULLP, &shBaseUp );
		break;
	case AT_AFN_0E: //事件
		if( GetEventNum(1) == 0 )
		{
			return;
		}
		if ( !sys_GDWSysParaRead( BIT4, (WORD*)dwValue ) )
		{
			dwValue[0] = 0;
		}
		if ( dwValue[0]&BIT2 )//3类数据
		{//重要事件需确认
			afnBaseUp.pFrame->Ctrl.byCtrl |= CC_PRM1_CLASS1; //功能码
			afnBaseUp.pFrame->dataHead.bySEQ |= CON; //需对方确认
		}
		else
		{
			afnBaseUp.pFrame->Ctrl.byCtrl |= CC_PRM1_NO_ANSWER; //功能码
			afnBaseUp.pFrame->dataHead.bySEQ &= ~CON; //不需对方确认
		}
		p->UpInfo.bySEQ = afnBaseUp.pFrame->dataHead.bySEQ;
		AddUnitID( NULLP, &shBaseUp, ft, 0, GetAfn0EFnSize(&shBaseUp, FT_F1) );
		MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
		Add( &shBaseUp, AT_AFN_0E, FT_F1 );
		dtUnionUp.pAfn0EF1up = (GB28_DATA_AFN0E_F1_UP*)Data( &shBaseUp );
		dtUnionUp.pAfn0EF1up->byEC1 = GetEventEC( 1 );
		dtUnionUp.pAfn0EF1up->byEC2 = GetEventEC( 0 );
		dtUnionUp.pAfn0EF1up->byPm = 0;
		dtUnionUp.pAfn0EF1up->byPn = 0; //先赋值开始指针
		MoveNextAfn0Eup( &shBaseUp, FT_F1 ); //移动到事件首地址
		while ( ReadEvent( 1, &event, &byPtr ) )
		{
			if ( !byIsStart ) 
			{
				dtUnionUp.pAfn0EF1up->byPm = byPtr;
				byIsStart = 1;
			}
			if ( !GB28BufIsEnough( &shBaseUp, GetERCSize( &shBaseUp, event.byERC, 1 ) ) ) 
			{//缓冲区不足
				//修改本帧的Pn
				dtUnionUp.pAfn0EF1up->byPn = byPtr;
				AddEC( NULLP, &shBaseUp );
				AddTp( NULLP,  &shBaseUp );
				Add(  &shBaseUp , ATE_TAIL, FT_NUL );
				//使用下一个缓冲区重新组帧
				_SmockWrite(  &afnBaseUp, &shBaseUp, FO_MID );
				MoveFirst(  &shBaseUp  );
				AddUnitID( NULLP, &shBaseUp, FT_F1, 0, GetAfn0EFnSize(&shBaseUp, FT_F1) );
				MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
				Add( &shBaseUp, AT_AFN_0E, FT_F1 );
				dtUnionUp.pAfn0EF1up = (GB28_DATA_AFN0E_F1_UP*)Data( &shBaseUp );
				dtUnionUp.pAfn0EF1up->byPm = byPtr;
				dtUnionUp.pAfn0EF1up->byPn = byPtr;
				MoveNextAfn0Eup( &shBaseUp, FT_F1 ); //移动到事件首地址
			}
			//增加事件
			if ( !AddERC( &shBaseUp, event.byERC ) )
			{
				break;
			}
			ercUnionUp.pERCBase = (GB28_DATA_AFN0E_ERC_BASE_UP*)Data( &shBaseUp );
			memcpy( ercUnionUp.pERCBase, &event, event.byLen+2 );
			MoveNextERC( &shBaseUp, event.byERC );
#if(MUSER==MAR_ZHE_JIANG)
			//浙江用户由于主站一包中无法识别多个事项，只能是1个
			break;
#endif
		}//while
		dtUnionUp.pAfn0EF1up->byPn = byPtr+1;
		AddEC( NULLP, &shBaseUp );
		AddTp( NULLP,  &shBaseUp );
		AddTail( NULLP, &shBaseUp );
		break;
#if (MUSER==MAR_ZHE_JIANG)
	case AT_AFN_0A:
		if( ft == FT_F299 ) 
		{	
			TPort *pPort = (TPort*)GethPort();
			TTime Time;
			CHECKPTR0(pPort);
			afnBaseUp.pFrame->Ctrl.byCtrl |= CC_PRM1_LINK; //功能码
			afnBaseUp.pFrame->dataHead.bySEQ &= ~CON; //不需对方确认
			p->UpInfo.bySEQ = afnBaseUp.pFrame->dataHead.bySEQ;
			AddUnitID( NULLP, &shBaseUp, ft, 0, GetAfn04FnSize(&shBaseUp, ft, 1,0 ));
			MoveNext( &shBaseUp, ATE_UNIT_ID, FT_NUL );
			Add( &shBaseUp, AT_AFN_0A, ft );
			dt04UnionUp.pAfn04F299 = (GB28_DATA_AFN04_F299*)Data( &shBaseUp );
			GetTime(&Time) ;			
			
			if(pPort->byType==MPT_ETHERNET)
				dt04UnionUp.pAfn04F299->byType = 3;
			else
				dt04UnionUp.pAfn04F299->byType = 1;
			dt04UnionUp.pAfn04F299->t_QueryTime[8] = Bin2Bcd((BYTE)(Time.wYear/100));
			dt04UnionUp.pAfn04F299->t_QueryTime[7]  = Bin2Bcd((BYTE)(Time.wYear%100));
			dt04UnionUp.pAfn04F299->t_QueryTime[6]  = Bin2Bcd(Time.Mon);
			dt04UnionUp.pAfn04F299->t_QueryTime[5]  = Bin2Bcd(Time.Day);
			dt04UnionUp.pAfn04F299->t_QueryTime[4]  = Bin2Bcd(Time.Hour);
			dt04UnionUp.pAfn04F299->t_QueryTime[3]  = Bin2Bcd(Time.Min);
			dt04UnionUp.pAfn04F299->t_QueryTime[2]  = Bin2Bcd(Time.Sec);
			dt04UnionUp.pAfn04F299->t_QueryTime[1]  = 0;
			dt04UnionUp.pAfn04F299->t_QueryTime[0]  = 0;
			pSysData->JQDSDATATMP.dwDSTimeT1 = Time2Sec(&Time);

			MoveNext( &shBaseUp, AT_AFN_0A, ft );
			AddEC( NULLP, &shBaseUp );
			AddTp( NULLP, &shBaseUp );
			AddTail( NULLP, &shBaseUp );
			if((gbyRequestTimeFlag == 1)
				&&(pSysData->JQDSDATATMP.bySetTimeSFlag == 0))
			{
				gbyRequestTimeFlag	= 2;
			}
			else if((gbyRequestTimeFlag == 3)
				&&(pSysData->JQDSDATATMP.bySetTimeSFlag==0))
			{
				gbyRequestTimeFlag	= 4;
			}
			dwAckTime			= indw(MREG_Y2KSECS);
		}			
		break;
#endif
	default:
		return;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Msg2Link
//	函数功能 : 发送消息连接
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2008年1月3日
//	返 回 值 : 
//	参数说明 :	
//				
///////////////////////////////////////////////////////////////
void Msg2Link( TGB2008 *p, DWORD dwCtrl )
{
TPort *pPort=(TPort *)GethPort();	
#if (MOS_MSVC)
	p->byLoginNum = 0;
//.	gbyLinkStat = TRUE;
	return;
#else
TMsg msg;

//.	ClrLinkState2(pPort,S_LINK);
	CHECKPTR0( p );
	p->byLoginNum = 0;
	if ( p->pGPRSTk == NULLP ) 
	{
		p->pGPRSTk = (TTask*)GetTaskByName("MODULE");
	}
	CHECKPTR0( p->pGPRSTk );
	msg.dwSTKID = ((TTask*)GethTask())->dwTKID;
	msg.dwMsgID = MSG_TO_DRV;
	msg.adwArgs[0] = dwCtrl;
	msg.adwArgs[1] = (DWORD)pPort;
	if(pPort->byPhyNo == MRF_PORT)
		PostMsg( p->pGPRSTk->dwTKID, &msg );//重连主站
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetWorkMode
//	函数功能 : 设置工作模式
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2008年3月6日
//	返 回 值 : 
//	参数说明 :	BYTE byMode: 1-永久在线；2-被动模式
//				BYTE byTimeLmt: 被动模式下无通讯时间门限
///////////////////////////////////////////////////////////////
void SetWorkMode( BYTE byMode, BYTE byTimeLmt )
{
TGB2008	*p = (TGB2008*)GethApp();

	CHECKPTR0(p);
	p->bAutoOff = 0;
	p->byNeedXTLogIn = 0x03; //需要发登录/心跳
	if ( 2 == (byMode&0x03) )
	{//被动激活模式
		p->byNeedXTLogIn = BIT0; //不需要发心跳帧
		p->byAutoOffLmt = byTimeLmt;
		p->dwLastOnTime = indw( MREG_Y2KSECS );
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckWorkMode
//	函数功能 : 检查工作模式
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2008年3月6日
//	返 回 值 : TR_ERR-断开连接, TR_CAN_SEND-继续在线, TR_SEND_NEW-需要发送新报文
//	参数说明 :
///////////////////////////////////////////////////////////////
TX_RESULT CheckWorkMode( DWORD dwCurTime )
{
TGB2008	*p = (TGB2008*)GethApp();
TPort *pPort=(TPort *)GethPort();
DWORD dwLmt, dwMode;
DWORD dwTime=0;
TASK_TYPE TaskType = TKT_NONE;
BYTE byLinkStat=GetLinkState();
WORD wTcpMode;

	CHECKPTR( pPort, TR_ERR );
	CHECKPTR( p, TR_ERR );	
	sys_SysParaRead(BIT3,&wTcpMode);
	sys_GDWComParaRead(BIT1,&dwLmt);
	dwMode			= wTcpMode&0x0f;
	p->byAutoOffLmt = (BYTE)dwLmt;
	if( (p->byLinkStatPrv&BIT0) != (byLinkStat&BIT0) )
	{
		p->byLinkStatPrv = byLinkStat;
		p->byLinkStatPrv |= BIT7;
	}
	else
	{
		p->byLinkStatPrv &= ~BIT7;
	}
	if ((byLinkStat & S_LINK) == 0) 
	{//没有连接
		if ((HIBYTE(Var.wModuleType)==MT_AT)
			&&((LOBYTE(Var.wModuleType) == AT_PSTN)	|| (dwMode==2)||(dwMode==3)))
		{//拨号、被动模式、时段在线模式
			if ( (p->bAutoOff&BIT2)==0 )
			{//没有发过 MSGR_SMS_ACT
				if ( CheckHaveAutoTask(&TaskType) )
				{//有任务需上报
					Trace( "%s模式，有任务上报，连接主站", (p->bAutoOff&BIT0)?"被动":"时段" );
					p->bAutoOff |= BIT2; //防止重发
					p->dwAutoOffTime = dwCurTime;
					Msg2Link( p, MSGR_SMS_ACT );
				}
			}
			else if ( (DWORD)(dwCurTime-p->dwAutoOffTime) >= 180)  
			{//超时3分钟还没连上，再发连接消息
				p->dwAutoOffTime = dwCurTime;
				Msg2Link( p, MSGR_SMS_ACT );
			}
			p->bAutoOff &= ~(BIT1|BIT5);
		}
		return TR_ERR;
	}

	//连通情况下
	if ((byLinkStat & S_LOG) == 0) 
	{//如果没有登录，等待登陆
		return TR_CAN_SEND;
	}
	p->bAutoOff &= ~BIT2;
	if ((p->byLinkStatPrv&BIT7) || p->dwLastOnTime > dwCurTime )
	{
		p->dwLastOnTime = dwCurTime;
	}
	if ( (HIBYTE(Var.wModuleType)==MT_AT) 
		&&((LOBYTE(Var.wModuleType) == AT_PSTN) || (dwMode==2)))
	{//被动模式
		if (LOBYTE(Var.wModuleType) == AT_PSTN)
			dwTime = 180;
		else 
			dwTime = 60*max(p->byAutoOffLmt,3);
		if( p->bAutoOff&BIT1 )
		{//已发送退出登录，等待关闭
			if (p->dwAutoOffTime>dwCurTime)
				p->dwAutoOffTime = dwCurTime;
			if ( (DWORD)(dwCurTime-p->dwAutoOffTime) > 30 ) 
			{//超时30秒再发关闭消息
				p->dwAutoOffTime = dwCurTime;
				Msg2Link( p, MSGR_LINK_CLOSE );
				p->bAutoOff &= ~BIT1;
				return TR_ERR;
			}
			return TR_SEND_NEW;
		}
		if ( (DWORD)(dwCurTime-p->dwLastOnTime) > dwTime )
		{//自动断线
			Trace( "无通讯在线时间超限[%d]min，断开主站连接", max(p->byAutoOffLmt,3) );
			p->bAutoOff |= BIT1; //防止重发
			p->dwAutoOffTime = dwCurTime;
			MakeZDSBFM( AT_AFN_02, FT_F2 );//退出登录
			return TR_SEND_NEW;
		}
	}
	else if ( dwMode==3 )
	{//时段在线模式
		if( p->bAutoOff&BIT5 )
		{//已发送退出登录，等待关闭
			if (p->dwAutoOffTime>dwCurTime)
				p->dwAutoOffTime = dwCurTime;
			if ( dwCurTime > p->dwAutoOffTime+30 ) 
			{//超时30秒再发关闭消息
				p->dwAutoOffTime = dwCurTime;
				Msg2Link( p, MSGR_LINK_CLOSE );
				p->bAutoOff &= ~BIT5;
				return TR_ERR;
			}
			return TR_SEND_NEW;
		}
		if ( !IsEnGPRSOnLine() )
		{//不允许在线
			Trace( "不允许在线时段，断开主站连接" );
			p->bAutoOff |= BIT5; //防止重发
			p->dwAutoOffTime = dwCurTime;
			MakeZDSBFM( AT_AFN_02, FT_F2 );//退出登录
			return TR_SEND_NEW;
		}
	}
	return TR_CAN_SEND;
}

BOOL CheckFlowLmt( void )
{
DWORD dwCurFlow, dwFlowLmt, Para[3], dwTime;
DWORD dwLmt;
TGB2008	*p = (TGB2008*)GethApp();
DWORD dwCurTime = Time2Sec(&gSysTime);
BYTE byLinkStat=GetLinkState();
TPort *pPort=(TPort *)GethPort();

	if (p->dwLastOnTime==0)
	{//第一次上电
		return FALSE;
	}
	if ((byLinkStat&S_LINK) == 0) 
	{//连接成功后检查流量
		return FALSE;
	}
	sys_SysParaReadEx( BIT0, &dwFlowLmt );
	if ( (dwFlowLmt == 0)|| (pPort->byPhyNo != MRF_PORT ))
	{//不限制
		return FALSE;
	}
	sys_GDWComParaRead(BIT1,&dwLmt);
	p->byAutoOffLmt = (BYTE)dwLmt;
	sys_ReadRSta( 8,1, &dwCurFlow );
	if ((dwCurFlow >= dwFlowLmt)&&(pPort->byPhyNo == MRF_PORT ) )
	{//
		if ( !(p->byFlowFlag&BIT7) )
		{//不是短信激活
			if ( !(p->byFlowFlag&BIT0) )
			{
				p->dwAutoOffTime = dwCurTime;
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= dwCurFlow;
				Para[2]	= dwFlowLmt;
				WriteEvent(32, ON, Para, 3);
				p->byFlowFlag |= BIT0;
				return TRUE; //返回上报事件
			}
			else if ( dwCurTime < p->dwAutoOffTime+11 ) 
			{//等10秒
				return TRUE;//等上报事件结束
			}
			if ( !(p->byFlowFlag&BIT2) )
			{
				p->dwAutoOffTime = dwCurTime;
				p->byFlowFlag |= BIT2;
				MakeZDSBFM( AT_AFN_02, FT_F2 );//退出登录
#				if(_DEBUG_GB2004)
				Trace( "[超流量]退出登录，断开主站连接" );
#				endif
				return TRUE;
			}
			else
			{//等待 退出登录帧 发送
				if ( dwCurTime < p->dwAutoOffTime+41 ) 
				{//等待40秒
					return TRUE;
				}
				//超30秒
				p->dwAutoOffTime = dwCurTime;
				p->byFlowFlag &= ~BIT2;
				Msg2Link( p, MSGR_LINK_CLOSE );
				Trace( "[超流量]退出登录超时，断开主站连接" );
				return FALSE;
			}
		}
		//运行至此还在线，说明是掉线后短信激活或"退出登录"还没有收到确认
		//短信激活，需判断无通讯时间
		if ((HIBYTE(Var.wModuleType)==MT_AT) &&(LOBYTE(Var.wModuleType) == AT_PSTN))
		{
			dwTime = 180+p->dwLastOnTime;
		}
		else 
			dwTime = 60*max(p->byAutoOffLmt,3)+p->dwLastOnTime;
		if( p->byFlowFlag&BIT1 )
		{//已发送关闭消息，等待关闭
			if ( dwCurTime > p->dwAutoOffTime+20 ) 
			{//超时20秒再发关闭消息
				p->dwAutoOffTime = dwCurTime;
				p->byFlowFlag &= ~BIT1;
				p->byFlowFlag &= ~BIT7;
				Msg2Link( p, MSGR_LINK_CLOSE );
				Trace( "退出登录超时，断开主站连接" );
			}
			return FALSE;
		}
		if ( dwCurTime>dwTime )
		{//自动断线
#			if(_DEBUG_GB2004)
			Trace( "无通讯在线时间超限[%d]min，断开主站连接", max(p->byAutoOffLmt,3) );
#			endif
			p->byFlowFlag |= BIT1; //防止重发
			p->byFlowFlag &= ~BIT7;
			p->dwAutoOffTime = dwCurTime;
			MakeZDSBFM( AT_AFN_02, FT_F2 );//退出登录
			return TRUE;
		}
	}
	else
	{
		p->byFlowFlag = 0;
	}
	return FALSE;
}

#if(MUSER == MAR_AN_HUI)
///////////////////////////////////////////////////////////////
//	函 数 名 : CheckHisAutoTask
//	函数功能 : 
//	处理过程 : 
//	备    注 : 王本伟
//	作    者 : 王本伟
//	时    间 : 2014年5月10日
//	返 回 值 : BOOL
//	参数说明 :  BYTE  byAHLastDate
///////////////////////////////////////////////////////////////
BOOL CheckHisAutoTask( BYTE  byAHLastDate)
{
DWORD dwIndex=0;
GB28_FULL_FRAME_AFN_BASE afnBaseDwn;
GB28_DATA_SHELL_BASE shBaseDwn;
GB28_DATA_UNIT_ID *pDUI;
TTime tmStart;
DATA_TYPE_DT_UNION dtu;
TGB2008	*p = (TGB2008*)GethApp();
TPort *pPort = (TPort*)GethPort();
BYTE byTaskNo= 0,byTKStat=0,byJ,byIndex,byType,byBITIndex;
TTkGBCfg tkCfg;
TTime tTime;
Fn_TYPE FnArray[8];
TMPSData *pData=gMPSData;
DWORD FnCnt, FnInd,PnCnt,/*PnInd,*/dwUPInteral,dwRepIndex,dwTmp;
TMP *pMP;
BOOL bResult = FALSE;
	CHECKPTR( p, FALSE );
	CHECKPTR( pPort, FALSE );

	if(!sys_StatusIsOn(4))   
	{
		return FALSE;
	}	
	GetTime(&tTime);
	dwUPInteral = Time2Min(&tTime);
	dwUPInteral = (dwUPInteral/1440)*1440; 
	
	for ( byTaskNo = 1; byTaskNo <= MAX_FKTASK_NUM; ++byTaskNo )
	{
		if ( task_ReadStatus( (BYTE)byTaskNo, FKTK_CLASS2, &byTKStat ) && 1 == byTKStat ) 
		{//任务启动
			byType = FKTK_CLASS2;
			if ( !task_ReadCfg( (BYTE)byTaskNo, &byType, &tkCfg ) )
			{
				continue;
			}
			if(p->dwAHTaskSendTime[byTaskNo] > dwUPInteral)
				p->dwAHTaskSendTime[byTaskNo] = dwUPInteral -1440;
			if(dwUPInteral - p->dwAHTaskSendTime[byTaskNo]<1440) 
				continue;
			
			//判断基准时间
			if( (tTime.Hour*60+tTime.Min) > (tkCfg.BaseTime.Hour*60+tkCfg.BaseTime.Min) )	
			{				
				Min2Time(dwUPInteral-(p->byAHLastDate*1440),&tmStart);
											
				for ( byJ=0; byJ<tkCfg.byDataNum; ++byJ )
				{
					//获得FN
					FnCnt = 0;
					for( byBITIndex=0; byBITIndex<8; ++byBITIndex )
					{
						if( (LOBYTE(tkCfg.Cfg2[byJ].wDT))&(1<<byBITIndex) ) 
						{
							DWORD dwTmp = (HIBYTE(tkCfg.Cfg2[byJ].wDT)*8 + byBITIndex+1);
							FnArray[FnCnt++] = (Fn_TYPE)( dwTmp>=FT_MAX ? FT_NUL : dwTmp );
						}
					}
					//获得PN
					PnCnt = 0;
					if( (LOBYTE(tkCfg.Cfg2[byJ].wDA) == 0xFF) && (HIBYTE(tkCfg.Cfg2[byJ].wDA)==0) )
					{
						for(dwTmp=MP_STARTNO;dwTmp<MAX_MP_NUM;dwTmp++)
						{
							pMP = pGetMP((WORD)(dwTmp));
							if(pMP == NULLP || pMP->byValid == 0 || pMP->byType==MP_SAMPLE)
								continue;
								p->pnArray[PnCnt++] = (WORD)dwTmp;
						}
					}
					for( byBITIndex=0; byBITIndex<8; ++byBITIndex )
					{
						if( LOBYTE(tkCfg.Cfg2[byJ].wDA)&(1<<byBITIndex) ) 
						{
							dwTmp =  ( (HIBYTE(tkCfg.Cfg2[byJ].wDA))-1 )*8 + byBITIndex+1;
							if( dwTmp <= 0xFFFF ) 
							{
								p->pnArray[PnCnt++] = (WORD)dwTmp;
							}
						}
					}
					if(p->byAHLastDate == MAX_BUCAI_DAYS)
					{
						p->dwAHTaskSendTime[byTaskNo] = dwUPInteral;
						//.return;
					}
					//执行任务 开始组帧
					if ( !SmockWriteAFNdwn( p->pTaskTxCtrl, &afnBaseDwn, &shBaseDwn, AT_AFN_0D ) ) 
					{
						return FALSE;
					}
					dwRepIndex = 0;
					//.for ( dwIndex=0;dwIndex<MAX_MP_NUM;dwIndex++ )
					for ( dwIndex=0;dwIndex<PnCnt;dwIndex++ )
					{
						TMPStatusEx *pMPStatusEx = &pData->mpStatusEx[p->pnArray[dwIndex]-1];
												
						byIndex = (BYTE) (((dwUPInteral-(p->byAHLastDate*1440))/1440)%(MAX_BUCAI_DAYS+1));
//.						if(( pMPStatusEx->byAHSuccessFlag[byIndex] != 1  ))
//.							continue;
						if(pMPStatusEx->byAHReportFlag[byIndex] & (1<<byTaskNo))
							continue;
						//.if(byTaskNo>=8) byTaskNo = 0;	
						pMPStatusEx->byAHReportFlag[byIndex] |= (1<<byTaskNo);
						dwRepIndex ++;
						for ( FnInd=0; FnInd<FnCnt; ++FnInd)
						{
							AddDwn( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
							pDUI = (GB28_DATA_UNIT_ID*)Data(&shBaseDwn);
							if ( pDUI == NULLP )
							{
								return FALSE;
							}	
							SetDataUnitID(pDUI, FnArray[FnInd], p->pnArray[dwIndex] );						
							MoveNext( &shBaseDwn, ATE_UNIT_ID, FT_NUL );
							switch( GetAfn0DTD( &shBaseDwn, FnArray[FnInd] ) ) 
							{
								case TT_D://日冻结
 								if( ((FnArray[FnInd]==FT_F1) || (FnArray[FnInd]==FT_F2) || (FnArray[FnInd] >= FT_F161&&FnArray[FnInd] <=FT_F164)) )
								{
									dtu.pDTd = (GB28_Td_d*)Data(&shBaseDwn);
									GB28_DT20ToTime( &dtu.pDTd->dtTime, &tmStart, TD21 );
									MoveNextAfn0Ddwn( &shBaseDwn, FnArray[FnInd] );
									//.pMPStatusEx->byAHFlag[byIndex] = 2;
								}
								break;	
							}
						}
						if( (dwRepIndex%30==29) )
						{
							AddTp( &afnBaseDwn, &shBaseDwn );
							AddTail( NULLP, &shBaseDwn );
							DealAfn0D( &afnBaseDwn, 1, 1, NULLP );
							MySleep(200);
							if ( !SmockWriteAFNdwn( p->pTaskTxCtrl, &afnBaseDwn, &shBaseDwn, AT_AFN_0D ) ) 
							{
								return FALSE;
							}
						}	
					}
					if(dwRepIndex > 0)
					{
						AddTp( &afnBaseDwn, &shBaseDwn );
						AddTail( NULLP, &shBaseDwn );
						DealAfn0D( &afnBaseDwn, 1, 1, NULLP );
						MySleep(200);						
					}
					bResult = TRUE;
				}			
			}		
		}
	}
	return bResult;
}
#endif

#endif
