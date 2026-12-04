///////////////////////////////////////////////////////////////
//	文 件 名 :ModuleDrv.c
//	文件功能 :模块驱动
//	作    者 : jjy
//	创建时间 : 2010年10月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :禁止使用TRACE信息
//	历史记录： : 
//2014.4.21 jjy 初始化没有卡时及早退出，避免进入下一个循环判断数据信号
//2014.5.17
// jjy
//	1、在cmdTx中用对无发送只有接收的方式增加用byReTimes来判断是否需要硬延时
// 2014.9.22 zhj 移植湖南专变短信维护功能
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "ModuleDrv.h"
static void _moduleDaemonInit(void);
static void moduleOn(WORD wModuleType);
static void ModuleDaemon(DWORD dwTimerID);
static BOOL moduleInit(void);
//#if(FUNC_WIFI)
static BOOL Entm2Command(BYTE byNum);
static BOOL moduleInit_wifi(void);
static BYTE moduleGetSingnal_Wifi(void);
//#endif
static BOOL IsEnableLink(BYTE byLinkNo);
static void OnMessage(void);
static int moduleRead (HPARA hPort,char *pBuf ,int nLen);
static int moduleWrite (HPARA hPort,char *pBuf ,int nLen);
static BOOL cmdTx(char* szCmd, char* szResult, DWORD dwDelay, BYTE byReTimes);
static BYTE moduleGetSingnal(void);
static void SetURCFlag(BYTE byLinkNo);
static BOOL gprsGetIMSI(char *pBuf);
static void SetConMasterFlag(TModule *p,BYTE byLinkNo);
#if(FUN_SMS	== YES) //zhj 2014.9.22(移植专变)
static void mSMSRead(void);
#endif
#if(FUN_SMS_EXT == YES)
static int smsRead(HPARA hPort,char *pBuf ,int nLen);
static int smsWrite(HPARA hPort,char *pBuf ,int nLen);
static void mSMSWrite(void);
#endif

static TModule ModuleDrvInfo;
TModule	*pModule=&ModuleDrvInfo;
extern void WIFI_Trace(BYTE *pBuf,WORD wLength,const char *pT);
static void SysPara2Drv(void)
{
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	for(byI=0;byI<pModule->byLinkNum;byI++)
	{//更新所有连接下IP地址（如果有多主站在此更改）
		pModule->Links[byI].dwIP	= pSysCfg->dwIP;
		pModule->Links[byI].wPort	= pSysCfg->wPortNo;
		pModule->Links[byI].dwIP_Bak= pSysCfg->dwIP_Bak;
		pModule->Links[byI].wPort_Bak= pSysCfg->wPortNo_Bak;
		pModule->Links[byI].dwIP_Bak2= pSysCfg->dwIP_Bak2;
		pModule->Links[byI].wPort_Bak2= pSysCfg->wPortNo_Bak2;
		pModule->Links[byI].byLinkStatus	= 2;	
	}
//.	if(pModule->byCardType==0)
		memcpy(pModule->szAPN,pSysCfg->APN,16);  //GPRS
//.	else
//.		memcpy(pModule->szAPN,pSysCfg->szAPN1,16); //CDMA
	pModule->szAPN[16]		= '\0';
	memcpy(pModule->szUser,pSysCfg->LogUser,32);
	pModule->szUser[32]		= '\0';
	memcpy(pModule->szPass,pSysCfg->LogPswd,32);
	pModule->szPass[32]		= '\0';
	if(pSysCfg->byTCPUDPMode == 0x55)//UDP模式
		pModule->byTcpUdpMode	= 0;
	else
		pModule->byTcpUdpMode	= 1;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : FreshUartPort
//	函数功能 : 刷新UART端口参数
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年3月23日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void FreshUartPort(void)
{//刷新UART端口参数(液晶调用)
	SysPara2Drv();
	pModule->wLogCount	= 0;
	pModule->byReLinkFlag= 1;
	//上次登录时间
	pModule->dwLogTime	= gdwRunCount-86400000;			
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetModuleStatus
//	函数功能 : 读取模块当前状态
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年3月30日
//	返 回 值 : BOOL
//	参数说明 : 
//				BYTE *pbyCardStatus,
//				char* szIP
///////////////////////////////////////////////////////////////
BOOL GetModuleStatus(BYTE *pbyCardStatus,char* szIP)
{
	//工作状态
	*pbyCardStatus	= pModule->byCardStatus;
	DF_sprintf(szIP,"%s",pModule->szIP);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetModuleImsi
//	函数功能 : 读取模块当前状态
//	处理过程 : 
//	备    注 : 
//	作    者 : zsm
//	时    间 : 2011年10月10日
//	返 回 值 : BOOL
//	参数说明 : char* IMSI,
///////////////////////////////////////////////////////////////
BOOL GetModuleImsi(char* IMSI)
{
	pModule->IMSI[27]	= 0;
	strcpy(IMSI,pModule->IMSI);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : modulePowerCtrl
//	函数功能 : 模块电源控制
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年3月22日
//	返 回 值 : void
//	参数说明 : DWORD dwFlag(ON--开模块电源，OFF--关模块电源)
///////////////////////////////////////////////////////////////
void modulePowerCtrl(DWORD dwFlag)
{
#if(!MOS_MSVC)
	if(dwFlag == ON)
	{		
//#if(FUNC_WIFI)
		if(IsWifiModule())//屏蔽？？？？？？
			gpioSet(MODULE_RELOAD,1);
//#endif
		gpioSet(MODULE_POWER,1);	//高电平打开电源模块
		Var.byCardStatus	= AT_STS_POWERON;
	}
	else
	{
		gpioSet(MODULE_POWER,0);
		Var.byCardStatus	= AT_STS_POWEROFF;
	}
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TK_ModuleDrv
//	函数功能 : 无线通信模块驱动
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年3月23日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static void TK_ModuleDrv(void)
{
	SethApp(pModule);
	while(!IsACSupply())
	{
		MySleep(1000);
	}
	//模块上电
	modulePowerCtrl(ON);
	Var.byCardStatus	= AT_STS_MT_CHECK;	
	//模块开机
	moduleOn(Var.wModuleType);
	pModule->byCardType = 0; //默认GPRS卡
	pModule->byResetFlag= 0;
	pModule->wLogCount	= 0;
	pModule->byOldDay	= gSysTime.Day;					//上次登录日
	pModule->dwLogTime	= gdwRunCount-86400000;			//上次登录时间
	OS_SetTimer(MTID_USER,20); 
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)ModuleDaemon);
	OS_OnCommand(MCMD_ONMESSAGE,(HPARA)OnMessage);
    OS_Run();
}

void moduleDaemonInit(void)
{
TTKI TKI; 
	
	_moduleDaemonInit();
	//安装主端口驱动任务
	TKI.idwStackSize= 4096;
	TKI.ifTaskEntry	= TK_ModuleDrv;
	TKI.ihPort		= NULLP;
	TKI.iPri		= MTPRI_HIGH;		
	TKI.iszName		= "MODULE";
	InstallTask(&TKI);
}

void module232Init(DWORD dwBaute)
{
struct termios new_cfg,old_cfg;
int speed;
TDrvCfg  *pDC=&SerDrvCfg[MRF_PORT];

	if(pModule->nfd < 0)
		pModule->nfd= open(pDC->szDevName,O_RDWR|O_NOCTTY|O_NDELAY);
	if(pModule->nfd < 0)
	{
		return;
	}
	if(dwBaute == 0)
	{
		if(pModule->dwBaud)
			dwBaute	= pModule->dwBaud;
		else
		{
			if(IsWifiModule())
				dwBaute = WIFI_BAUD;
			else
				dwBaute	= MRFPORT_BAUD;
		}
	}
	fcntl(pModule->nfd, F_SETFL, FNDELAY);
	if(tcgetattr(pModule->nfd,&old_cfg) != 0)
		return;
	new_cfg		= old_cfg;
	cfmakeraw(&new_cfg);
	new_cfg.c_cflag	&= ~CSIZE;
	switch(dwBaute)
	{
	default:
//#if(FUNC_WIFI)
		if(IsWifiModule())
			speed	= B115200;
		else
//#endif
			speed	= B19200;
		break;
	case 9600	:	speed	= B9600;	break;
	case 38400	:	speed	= B38400;	break;
	case 57600	:	speed	= B57600;	break;
	case 115200	:	speed	= B115200;	break;
	}
	cfsetispeed(&new_cfg,speed);//GPRSB9600
	cfsetospeed(&new_cfg,speed);//CDMA-B115200
	new_cfg.c_cflag		|= CS8;
	switch('N')
	{
	default:
	case 'E':
		new_cfg.c_cflag		|= PARENB;
		new_cfg.c_cflag		&= ~PARODD;
		new_cfg.c_iflag		|= INPCK;
		break;
	case 'O':
		new_cfg.c_cflag		|= (PARENB | PARODD);
		new_cfg.c_iflag		|= INPCK;
		break;
	case 'N':
		new_cfg.c_cflag		&= ~PARENB;
	//	new_cfg.c_cflag		&= ~INPCK;
		break;
	}
	new_cfg.c_cflag			&= ~CSTOPB;
	new_cfg.c_cc[VTIME]		= 0;
	new_cfg.c_cc[VMIN]		= 0;
	tcflush(pModule->nfd, TCIFLUSH);
	tcsetattr(pModule->nfd, TCSANOW, &new_cfg);
}

static void _moduleBaudSelect(void)
{
DWORD Baud[]={19200,9600,115200,57600,38400};
BYTE byI;

//#if(FUNC_WIFI)
	if(IsWifiModule())
		return;
//#endif
	if(cmdTx("AT\r","OK\r",2000,1))
		return;
	//检查模块波特率并调整串口波特率
	for(byI=0;byI<sizeof(Baud)/sizeof(DWORD);byI++)
	{
		module232Init(Baud[byI]);
		if(cmdTx("AT\r","OK\r",2000,1))
		{
			pModule->dwBaud	= Baud[byI];
			break;
		}
	}
	if(byI >= sizeof(Baud)/sizeof(DWORD))
	{
		pModule->dwBaud	= MRFPORT_BAUD;
		module232Init(MRFPORT_BAUD);
	}
}

static void moduleOn(WORD wModuleType)
{//低电平1秒开机
	if(HIBYTE(wModuleType) == MT_NULL)
		return;
	Var.byCardStatus= AT_STS_MT_ON;	
	gpioSet(MODULE_RESET,1);	//放开复位标识
	MySleep(6000);
	gpioSet(MODULE_RESET,0);	//放开复位标识
	MySleep(1000);
	gpioSet(MODULE_RESET,1);	//放开复位标识
	MySleep(2100);	//开机
	gpioSet(MODULE_ON,0);
	MySleep(1000);
	gpioSet(MODULE_ON,1);
	MySleep(3000);
	if(HIBYTE(wModuleType) == MT_AT)
	{
		_moduleBaudSelect();
	}
}

static void _moduleDaemonInit(void)
{
TSysCfg *pSysCfg=&gSysCfg;
	
	pModule=&ModuleDrvInfo;
	memset(pModule,0,sizeof(TModule));
	//端口描述符
	pModule->nfd	= -1;
	pModule->dwCSQOKTime	= gdwRunCount;
	pModule->dwBaud	= 115200;
	module232Init(0);
	//禁止重拨
#if(MD_GB2008)
	if(pSysCfg->byVRetryNum == 0)
		pModule->dwMaxRetryNum= 1;
	else
		pModule->dwMaxRetryNum= pSysCfg->byVRetryNum;	
#else
	pModule->dwMaxRetryNum= 2;
#endif
	SysPara2Drv();
	//记录上次模块状态	
	Var.wModuleType		= (WORD)((ioReadb(OFFT_MODULE)&MT_MASK)<<8);
}

static void _linkCtrlSet(DWORD dwPort,LINKCTRL_TYPE byType)
{
BYTE byI,byJ;

	for(byI=0;byI<pModule->byLinkNum;byI++)
	{
		for(byJ=0;byJ<pModule->Links[byI].byPortNum;byJ++)
		{
			if(dwPort == pModule->Links[byI].PORTs[byJ])
			{
				pModule->Links[byI].byLinkStatus	= 2;
				return;
			}
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OnMessage
//	函数功能 : 和应用的消息驱动接口
//	处理过程 : 接收来自上层通信规约的任务
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年3月30日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void OnMessage(void)
{
TMsg Msg;

	while(RecMsg(&Msg))
	{
		if(Msg.dwMsgID == MSG_TO_DRV)
		{
			if(Msg.adwArgs[0] == MSGR_LINK_HOST)
			{//连接主站（登录/心跳没有应答）
				_linkCtrlSet(Msg.adwArgs[1],RELINK);
			}
			else if(Msg.adwArgs[0] == MSGR_LINK_CLOSE)
			{//关闭连接,退出登录				
				_linkCtrlSet(Msg.adwArgs[1],LINKCLOSE);
			}
		}
	}
}

void _moduleLinkClose(BYTE byFlag)
{
BYTE byI,byJ,byRc=0;
TPort *pPort;
char szText[50];

	for(byI=0;byI<pModule->byLinkNum;byI++)	
	{
		if(byFlag & (1<<byI))
		{			
			for(byJ=0;byJ<pModule->Links[byI].byPortNum;byJ++)
			{
				pPort	= (TPort *)pModule->Links[byI].PORTs[byJ];
				ClrLinkState2(pPort,S_LINK | S_LOG);
			}						
			if(pModule->Links[byI].byLinkStatus == 1)
			{//已在线
				byRc	= 1;
				pModule->Links[byI].byLinkStatus= 2;
//#if(FUNC_WIFI)
				if(IsWifiModule())
				{
					Entm2Command(1);
					cmdTx("AT+TCPDISB=off\r","ok",2000,0);					
				}
				else
//#endif
				{
					DF_sprintf(szText,"AT$MYNETCLOSE=%d\r",byI);
					cmdTx(szText,"OK\r",2000,0);
				}
				MySleep(1000);
			}		
		}
	}
	if(byRc)
		MySleep(2000);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ModuleDaemon
//	函数功能 : 模块驱动
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2008年1月14日
//	返 回 值 : void
//	参数说明 : DWORD dwTimerID
///////////////////////////////////////////////////////////////
void ModuleDaemon(DWORD dwTimerID)
{
TModule *p=(TModule *)GethApp();
BYTE byNewStatus,byI;
TPort *pPort=(TPort *)p->Links[0].PORTs[0];
#if(MJL_PORT)
	if(!IsMaster())
		return;
#endif	
	//过日后登录次数自动清零
	if((gSysTime.Day != p->byOldDay)
		||(Var.byLogStat & BIT0)&&(Var.byLinkStat & BIT0))
	{
		p->wLogCount	= 0;
		p->byOldDay		= gSysTime.Day;					//上次登录日
		p->dwLogTime	= gdwRunCount-86400000;			//上次登录时间
	}
	for(byI=0;byI<3;byI++)
	{//检测模块类型是否发生变化
		byNewStatus		= ioReadb(OFFT_MODULE)&MT_MASK;
		if(byNewStatus == HIBYTE(Var.wModuleType))
			break;
	}
	if(byI >= 3)
	{
		SM_P(MPV_MODULE);		
		_moduleLinkClose(0xFF);	//关闭所有端口的连接		
		p->byStatus		= MODULE_INIT;
		Var.wModuleType = (WORD)(byNewStatus<<8);
		Var.byCardStatus= AT_STS_MT_CHECK;
		SM_V(MPV_MODULE);
		moduleOn(Var.wModuleType);
	}
	if((HIBYTE(Var.wModuleType) == MT_NULL)
		||(HIBYTE(Var.wModuleType) == MT_NOAT))
	{//没有模块、不响应AT模块		
		return;
	}	
	if((Var.byLogStat & BIT1)&&(Var.byLinkStat & BIT1))
	{//如果网络在线则GPRS退出
		if(p->byStatus	!= MODULE_ONOFF)
		{
			SM_P(MPV_MODULE);
			p->byStatus	= MODULE_ONOFF;						
			_moduleLinkClose(0xFF);	//关闭所有端口的连接
			SM_V(MPV_MODULE);
			//.cmdTx("AT$MYPOWEROFF\r","OK\r",10000,0);
			//.modulePowerCtrl(OFF);
		}
		return;
	}
	//复位监测
	if(p->byResetFlag)
	{
		p->byResetFlag	= 0;
		SystemReset("复位命令");
		return;
	}
	//异常保护
	if(((DWORD)(gdwRunCount-pPort->pDrvInfo->dwFrameOkTime2) > 6000000)
		||(p->dwNoAckNum > 20))
	{//超过100分钟无法登录到主站，则重新刷新IP、端口号,关闭电源重来
		SM_P(MPV_MODULE);		
		_moduleLinkClose(0xFF);	//关闭所有端口的连接		
		SysPara2Drv();		
		p->byStatus	= MODULE_ONOFF;
		//下次超过100分钟再进来一次
		pPort->pDrvInfo->dwFrameOkTime2	= gdwRunCount;
		p->dwNoAckNum	= 0;
		SM_V(MPV_MODULE);
	}	
//#if(FUNC_WIFI)
	if((IsWifiModule())&&(pPort->byWifiReConnect == 2))
	{
		pPort->byWifiReConnect = 0;
		SM_P(MPV_MODULE);
		p->byStatus	= MODULE_ONOFF;						
		_moduleLinkClose(0xFF);	//关闭所有端口的连接
		SM_V(MPV_MODULE);
	}
//#endif
	switch(p->byStatus) {
	case MODULE_ONOFF: //模块开关机
		SM_P(MPV_MODULE);
//#if(FUNC_WIFI)
		if(IsWifiModule())
		{
			Entm2Command(1);
			cmdTx("AT+WIFI=down\r","ok",10000,0);
		}
		else
//#endif

		cmdTx("AT$MYPOWEROFF\r","OK\r",10000,0);
		SM_V(MPV_MODULE);
		MySleep(5000);
		modulePowerCtrl(OFF);
		MySleep(25000);
		modulePowerCtrl(ON);
		p->byStatus		= MODULE_INIT;
		moduleOn(Var.wModuleType);
	default:
	case MODULE_INIT:	//清空，应用层接收、发送缓冲区 
//#if(FUNC_WIFI)
		if(IsWifiModule())
		{
			if(!moduleInit_wifi())
			{
				if(p->byInitCount++ >= 3)
				{//三次不成功软关机重来
					p->byInitCount	= 0;
					p->byStatus		= MODULE_ONOFF;				
				}
				return;
			}
		}
		else
//#endif
		if(!moduleInit())
		{
			SM_P(MPV_MODULE);
#if(FUN_SMS	== YES) //此时终端不在线，参数初始化不成功，进行一次短信判断
			if(p->bySMSRFlag)
				mSMSRead();//读短信数据，格式化，放到规约缓冲区
#if(FUN_SMS_EXT == YES)
			if (p->bySMSTFlag)
				mSMSWrite();//从规约缓冲区取出短信处理结果，组装发送出去
#endif		
#endif
			if(p->byInitCount++ >= 3)
			{//三次不成功软关机重来
				p->byInitCount	= 0;
				p->byStatus		= MODULE_ONOFF;				
			}
			SM_V(MPV_MODULE);
			return;			
		}
		SM_P(MPV_MODULE);
		//关闭所有端口的连接		
		_moduleLinkClose(0xFF);	
#if(FUN_SMS	== YES) //此时终端不在线，对短信读写标志进行判断。
		//读且清空短信		
		mSMSRead();//读短信数据，格式化，放到规约缓冲区
#if (FUN_SMS_EXT==YES)
		if (p->bySMSTFlag)
			mSMSWrite();//从规约缓冲区取出短信处理结果，组装发送出去
#endif		
#endif
		p->byStatus		= MODULE_READY;
		if(p->byCardStatus <= ERR_SINGNAL)
			p->byCardStatus	= 0;
		for(byI=0;byI<p->byLinkNum;byI++)
		{
			p->Links[byI].byLinkStatus	= 0;
			p->Links[byI].byConMasterFlag	= (BIT2 | BIT0 | BIT1);
			p->Links[byI].byRetryNo		= 0;
			p->Links[byI].dwOnLineTime	= gdwRunCount;
		}
		p->byReLinkFlag		= 0;
		SM_V(MPV_MODULE);
	case MODULE_READY: //已经分配好了IP
		//读短信  此时终端已经上线，判断有无待读、写短信，进行处理
#if(FUN_SMS	== YES)			
		if(p->bySMSRFlag)
		{
			SM_P(MPV_MODULE);	
			mSMSRead();//读短信数据，格式化，放到规约缓冲区
			SM_V(MPV_MODULE);	
		}
#if (FUN_SMS_EXT==YES)
		if (p->bySMSTFlag)
		{
			SM_P(MPV_MODULE);	
			mSMSWrite();//从规约缓冲区取出短信处理结果，组装发送出去
			SM_V(MPV_MODULE);	
		}
#endif
#endif	
		if(p->byReLinkFlag)
		{	
			SM_P(MPV_MODULE);
			_moduleLinkClose(0xFF);				
			p->byReLinkFlag	= 0;
			if(p->byReConnectFlag)
			{
				p->byStatus	= MODULE_ONOFF;				
			}
			else
				p->byStatus	= MODULE_INIT;
			SM_V(MPV_MODULE);
		}
		return;
	}
}

//#if(FUNC_WIFI)
BOOL Entm2Command(BYTE byNum)
{
BYTE byI;

	for(byI=0;byI<byNum;byI++)
	{
		if(cmdTx("+++","a",500,0))
		{
			MySleep(500);
			if(cmdTx("a","ok",1000,0))
				break;
		}
	}
	if((byI>=byNum)&&(byNum!=1))
		return FALSE;
	if(!cmdTx("AT+E=off\r","ok",1000,1))
		return FALSE;
	return TRUE;
}


BOOL  moduleInit_wifi(void) 
{
TModule *p=(TModule *)GethApp();
TSysCfg *pSysCfg=&gSysCfg; 
char szText[100];
DWORD dwRc;
BYTE byI,byJ,bySignal,byGprs=0;

	Var.byLinkStat	&= ~BIT0;
	Var.byLogStat	&= ~BIT0;
	Var.wModuleType	&= 0xFF00;
	Var.wModuleType	|= AT_WIFI;
	Var.byCardStatus= AT_STS_MT_CHECK;
	module232Init(0);
	if(!Entm2Command(10))
	{
		cmdTx("AT+Z\r","ok",500,0);
		return FALSE;
	}
	if(pSysCfg->LogUser[0] == 0)
	{
		Var.byCardStatus= WIFI_NO_NAME;
		return FALSE;
	}
	SM_P(MPV_MODULE);
	
	//DF_sprintf(szText,"AT+WAKEY=WPA2PSK,AES,WSD%06d\r",pSysCfg->dwCityCode);
	//cmdTx(szText,"ok",1000,0);//WIFI密码

	Var.byCardStatus= WIFI_NAME_PWD;
	DF_sprintf(szText,"AT+WSSSID=%s\r",pSysCfg->LogUser);
	if(!cmdTx(szText,"ok",1000,0))//WIFI名
	{
		SM_V(MPV_MODULE);
		return FALSE;
	}
	if(pSysCfg->LogPswd[0] != 0)
	{
		DF_sprintf(szText,"AT+WSKEY=WPAPSK,AES,%s\r",pSysCfg->LogPswd);
		if(!cmdTx(szText,"ok",1000,0))//WIFI密码
		{
			SM_V(MPV_MODULE);
			return FALSE;
		}
	}
	if(!cmdTx("AT+WANN\r","ok",1000,0))//动态IP
	{
		SM_V(MPV_MODULE);
		return FALSE;
	}
	Var.byCardStatus= WIFI_STA;
	for(byI=0;byI<5;byI++)
	{
		if(cmdTx("AT+WMODE=STA\r","ok",2000,0))
			break;
	}
	if(byI>=5)
	{
		SM_V(MPV_MODULE);
		return FALSE;
	}
	Var.byCardStatus= WIFI_Z;
	cmdTx("AT+Z\r","ok",2000,0);//参数设置完成复位
	MySleep(10000);
	SM_V(MPV_MODULE);

	if(!Entm2Command(5))
		return FALSE;
	for(byI=0;byI<10;byI++)
	{//+CSQ: 24,0   +ok=Good, 88%
		bySignal = moduleGetSingnal_Wifi();
		if((bySignal >= 20)&&(bySignal <= 100))
		{
			byGprs++;
			if(byGprs > 2)
				break;
		}
		else
			byGprs	= 0;
	}
	if(byI >= 10)
	{
		sys_WriteAI(0,0);
		return FALSE;
	}
	sys_WriteAI(0,bySignal);
	for(byI=0;byI<10;byI++)
	{
		MySleep(500);	
		if(cmdTx("AT+WANN\r","ok",2000,0))
		{//$MYNETACT: 0,1,"10.191.100.212" +ok=DHCP,192.168.191.2
			dwRc	= SearchHead2(p->CmdRxBuf,p->wRxCmdWPtr,0,'C',2,',');
			if(p->CmdRxBuf[dwRc+1] == 'P')
			{
				dwRc	+= 3;
				for(byJ=0;(dwRc<p->wRxCmdWPtr)&&(byJ<17);dwRc++)
				{
					if((p->CmdRxBuf[dwRc] == '.')
						||((p->CmdRxBuf[dwRc] >= '0')&&(p->CmdRxBuf[dwRc] <= '9')))
						p->szIP[byJ++]	= p->CmdRxBuf[dwRc];
					else if(p->CmdRxBuf[dwRc] == ',')
					{
						p->szIP[byJ++]	= 0;
						break;
					}
				}	
				break;
			}			
		}	
	}
	if(byI >= 10)		
		return FALSE;
	return TRUE;
}
//#endif

BOOL  moduleInit(void)
{//模块初始化
TModule *p=(TModule *)GethApp();
BYTE byI,bySignal,byJ,byGprs=0;
#if(FUN_SMS	== YES)	//zhj 2014.9.22(移植专变)
TSysCfg *pSysCfg=&gSysCfg; 
#endif
char szText[100];
DWORD dwRc,dwTmp;
int nRc;
BOOL bCnnect=FALSE;

	Var.byLinkStat	&= ~BIT0;
	Var.byLogStat	&= ~BIT0;
	module232Init(0);
	SM_P(MPV_MODULE);	
	//禁止回显	
	if(!cmdTx("ATE0\r","OK\r",1000,1))
	{
		SM_V(MPV_MODULE);	
		return FALSE;
	}
	//获取模块软件和硬件版本信息
	if(!cmdTx("AT$MYGMR\r","OK\r",1000,1))
	{
		SM_V(MPV_MODULE);	
		return FALSE;
	}
	GetMiddleStr(p->CmdRxBuf,"\r\n","OK",p->szGMR);
	//获取模块软件版本信息
	cmdTx("ATI\r","OK\r",1000,1);
	SM_V(MPV_MODULE);	
	//查询有无SIM卡
	//.添加变量便于液晶
	Var.byCardStatus= AT_STS_MT_SIM;
	for(byI=0;byI<30;byI++)
	{
		SM_P(MPV_MODULE);	
		if(cmdTx("AT$MYCCID\r","OK\r",2000,0))
		{
			SM_V(MPV_MODULE);	
			GetMiddleStr(p->CmdRxBuf,"$MYCCID: \"","\"",pModule->szICCID);
			break;
		}
		SM_V(MPV_MODULE);	
		if(p->dwNoAckNum > 10)
			return FALSE;
	}
	if(byI>=30) //jjy 2014.4.21
		return FALSE;	
	
	Var.byCardStatus= AT_STS_MT_SIGAL;
	Var.byModuleSignal	= 0;
	//查找信号强度
	for(byI=0;byI<60;byI++)
	{//(60秒)
		SM_P(MPV_MODULE);	
		bySignal = moduleGetSingnal();
		SM_V(MPV_MODULE);	
		if((bySignal >= MIN_SINGNAL)&&(bySignal <= MAX_SINGNAL))
		{
			byGprs++;
			if(byGprs > 2)
				break;
		}
		else
			byGprs	= 0;
		MySleep(1000);
	}
	if(byI >= 60)
	{
		sys_WriteAI(0,0);
		return FALSE;
	}
	sys_WriteAI(0,bySignal);
	SM_P(MPV_MODULE);	
#if(FUN_SMS	== YES)	//zhj 2014.9.22(移植专变)
	//设置短信存贮
	cmdTx("AT+CPMS=\"SM\",\"SM\",\"SM\"\r","OK\r",1000,1);
	//设置短信服务中心
#if (MUSER == MAR_ZHE_JIANG)//浙江自动获取短信中心号码
	memset(szText,0,sizeof(szText));
	cmdTx("AT+CSCA?\r","OK\r",2000,3);	
	GetMiddleStr(&p->CmdRxBuf[0],"+CSCA: \"","\",",szText); 
	memcpy(pSysCfg->SMS,szText,16);
	pSysCfg->SMS[16]=0;
#else
	if(pSysCfg->SMS[0])
		DF_sprintf(szText,"AT+CSCA=\"+%s\",129\r",pSysCfg->SMS);
	else
		DF_sprintf(szText,"AT+CSCA=\"+%s\",129\r","8613800535500");
	cmdTx(szText,"OK\r",2000,3); 
#endif
	
	//短信支持
	cmdTx("AT+CSMS=1\r","OK\r",2000,0);
	//禁止显示文本模式参数
	cmdTx("AT+CSDH=\r","OK\r",2000,0);	
	//选择短信格式 1--文本，0--PDU
	cmdTx("AT+CMGF=1\r","OK\r",2000,3);
	//字符集(文本格式需要)
	cmdTx("AT+CSCS=\"GSM\"\r","OK\r",2000,1);
	//新短信提示
	cmdTx("AT+CNMI=2,1,0,0,0\r","OK\r",2000,3);
#endif
	SM_V(MPV_MODULE);	
	Var.byCardStatus= AT_STS_MT_CREG;
	//网络注册状态检查
	for(byI=0;byI<20;byI++)
	{
		SM_P(MPV_MODULE);	
		if(cmdTx("AT+CREG?\r","+CREG: 0,1",2000,0))
		{
			SM_V(MPV_MODULE);	
			break;
		}
		SM_V(MPV_MODULE);	
		//漫游状态判断
		if(strstr(&p->CmdRxBuf[0],"+CREG: 0,5"))
		{
			break;
		}
	}
	if(byI >= 20)
		return FALSE;
	Var.byCardStatus = AT_STS_MT_MODLE;
	/*cmdTx("AT+CPSI?\r","OK",2000,1))
	{
		if(strstr(&p->CmdRxBuf[0],"+CPSI: LTE,"))//4G网络
			Var.byGPRSMode = 4;
		else if(strstr(&p->CmdRxBuf[0],"+CPSI: WCDMA,"))//联通3G网络
			Var.byGPRSMode = 3;
		else if(strstr(&p->CmdRxBuf[0],"+CPSI: GSM,"))//2G网络
			Var.byGPRSMode = 2;
		else
			Var.byGPRSMode = 1;
	}
	else*/
	if(cmdTx("AT$MYSYSINFO\r","OK",2000,1))
	{
		if(strstr(&p->CmdRxBuf[0],"$MYSYSINFO: 4,"))//4G网络
			Var.byGPRSMode = 4;
		else if(strstr(&p->CmdRxBuf[0],"$MYSYSINFO: 3,"))//联通3G网络
			Var.byGPRSMode = 3;
		else if(strstr(&p->CmdRxBuf[0],"$MYSYSINFO: 2,"))//2G网络
			Var.byGPRSMode = 2;
		else
			Var.byGPRSMode = 1;
	}
	else
	{
		Var.byGPRSMode = 5;
	}
	SM_P(MPV_MODULE);
	//查询远程通信单元类型
	if(cmdTx("AT$MYTYPE?\r","OK\r",1000,1))
	{
		nRc	= SearchValue(p->CmdRxBuf,",",",");
		if (nRc >= 0 )
		{
			Var.wModuleType		&= 0xFF00;
			if(nRc & BIT0)			
				Var.wModuleType	|= AT_GPRS;
			else if(nRc & BIT6)			
				Var.wModuleType	|= AT_PSTN;
			else if(nRc & 0x1E)
				Var.wModuleType	|= AT_CDMA;
		}
	}
#if(MUSER==MAR_SHAN_XI)
	if(cmdTx("AT+COPS?\r","OK\r",2000,0))
	{
		GetMiddleStr(p->CmdRxBuf,"\"","\"",szText);
		if( strstr(szText,"UNICOM") )
		{
			pModule->byCardType = 1;
			SysPara2Drv();
		}
		else
		{
			pModule->byCardType = 0;
			SysPara2Drv();
		}
	}
#endif
	for(byI=0;byI<3;byI++)
	{//查询SIM卡的IMSI号
		if( gprsGetIMSI(p->IMSI) )
			break;
	}
	//删除全部认证通道
	cmdTx("AT$MYIPFILTER=0,2\r","OK\r",2000,0);
	//设置网络连接初始化参数
	//设置APN
	Var.byCardStatus	= AT_STS_MT_APN;
	DF_sprintf(szText,"AT$MYNETCON=0,\"APN\",\"%s\"\r",p->szAPN);
	if(!cmdTx(szText,"OK\r",1000,2))
	{
		SM_V(MPV_MODULE);	
		return FALSE;
	}
	//打开内置协议栈主动上报开关
	cmdTx("AT$MYNETURC=1\r","OK\r",1000,1);
#if(MUSER == MAR_HU_NAN) //zhj 2014.9.22(移植专变)
	if((LOBYTE(Var.wModuleType) == AT_CDMA)
		&&((p->szUser[0] == 0)&&(p->szPass[0] == 0)))
	{
	#define HN_CDMA_LOGUSER "cs@dl.vpdn.hn" //CDMA USER
	#define HN_CDMA_LOGPSWD "hn123456"      //CDMA PSWD
		DF_sprintf(szText,"AT$MYNETCON=0,\"USERPWD\",\"%s,%s\"\r",HN_CDMA_LOGUSER,HN_CDMA_LOGPSWD);	
	}
	else
		DF_sprintf(szText,"AT$MYNETCON=0,\"USERPWD\",\"%s,%s\"\r",p->szUser,p->szPass);
#else
	DF_sprintf(szText,"AT$MYNETCON=0,\"USERPWD\",\"%s,%s\"\r",p->szUser,p->szPass);
#endif
	cmdTx(szText,"OK\r",1000,1);
	cmdTx("AT$MYNETCON=0,\"AUTH\",1\r","OK\r",1000,1);
	//激活网络连接
	Var.byCardStatus	= AT_STS_MT_NETACT;
	SM_V(MPV_MODULE);	
	dwTmp	= gdwRunCount;
	for(byI=0;byI<50;byI++)
	{
		SM_P(MPV_MODULE);	
		if(cmdTx("AT$MYNETACT=0,1\r","OK\r",30000,0))
		{
			bCnnect	= TRUE;	
			SM_V(MPV_MODULE);	
			break;	
		}
		SM_V(MPV_MODULE);
		//最长超时2分钟
		if((DWORD)(gdwRunCount-dwTmp) > 120000)
			break;
	}
	if(!bCnnect)
		return FALSE;
	memset(p->szIP,0,sizeof(p->szIP));
	for(byI=0;byI<50;byI++)
	{
		MySleep(500);
		SM_P(MPV_MODULE);	
		if(cmdTx("AT$MYNETACT?\r","OK\r",2000,0))
		{
			dwRc	= SearchHead2(p->CmdRxBuf,p->wRxCmdWPtr,0,',',2,',');
			if(p->CmdRxBuf[dwRc+1] == '1')
			{
				dwRc	+= 3;
				for(byJ=0;(dwRc<p->wRxCmdWPtr)&&(byJ<17);dwRc++)
				{
					if((p->CmdRxBuf[dwRc] == '.')
						||((p->CmdRxBuf[dwRc] >= '0')&&(p->CmdRxBuf[dwRc] <= '9')))
						p->szIP[byJ++]	= p->CmdRxBuf[dwRc];
					else if(p->CmdRxBuf[dwRc] == '\r')
					{
						p->szIP[byJ++]	= 0;
						break;
					}
				}
				SM_V(MPV_MODULE);	
				break;
			}			
		}
		SM_V(MPV_MODULE);	
	}
	if(byI >= 50)
		return FALSE;
	Var.byCardStatus	= AT_STS_MT_READY;
	return TRUE;
}

BOOL IsEnableLink(BYTE byLinkNo)
{//根据工作模式决定下一步做什么
TModule *p=pModule;
TSysCfg *pSysCfg=&gSysCfg;
#if(MD_CSG2015)
WORD wRetrySecs=1800,byMaxReDialNum=3; 

	if (pSysCfg->byMaxReDialNum)
	{//需要重拨
		if(pSysCfg->byMaxReDialNum > 3)
			byMaxReDialNum	= pSysCfg->byMaxReDialNum; 
		//日最大重拨次数
		if(p->wLogCount >= byMaxReDialNum)
			return FALSE;
	}
	//上次登录时间
	if(pModule->Links[byLinkNo].byConMasterFlag == (BIT2 | BIT1 | BIT0))
	{
		if(pSysCfg->wSecs_ReDialInterval)
		{//只有需要重拨的时候
			wRetrySecs	= pSysCfg->wSecs_ReDialInterval;

			if((DWORD)(gdwRunCount-p->dwLogTime)/1000 < wRetrySecs)
			{
				Var.byCardStatus	= AT_MT_WAIT_ToNEXT;
				return FALSE;
			}	
		}
	}
#endif
	if((pSysCfg->byVMode&0x3)	== 2)//(1-永久在线;2-被动激活;3-时段在线)
		p->byWorkMode	= WM_PASSIVE;
#if(MFUN_PERIOD_ONLINE == YES)		
	else if((pSysCfg->byVMode&0x3) == 3)
		p->byWorkMode	= WM_TIME_LINE;
#endif
	else
		p->byWorkMode	= WM_ALWAYS;
	if(p->byWorkMode == WM_PASSIVE)
	{//被动激活
		if(p->Links[byLinkNo].dwLinkCount > p->dwMaxRetryNum)
			return FALSE;
	}
#if(MFUN_PERIOD_ONLINE == YES)
	else if(p->byWorkMode == WM_TIME_LINE)
	{//时段在线
		if(!IsEnGPRSOnLine())
		{//非在线时段，判断短信接收
			if(p->dwLinkCount > p->dwMaxRetryNum)
				return FALSE;
		}
	}
#endif
	if(pSysCfg->byTCPUDPMode != 0x55)
		p->byTcpUdpMode	= 1;
	else
		p->byTcpUdpMode	= 0;
	//判断主站IP是否存在
	if(pModule->Links[byLinkNo].dwIP && pModule->Links[byLinkNo].wPort)
		return TRUE;
	if(pModule->Links[byLinkNo].dwIP_Bak && pModule->Links[byLinkNo].wPort_Bak)
		return TRUE;
	if(pModule->Links[byLinkNo].dwIP_Bak2 && pModule->Links[byLinkNo].wPort_Bak2)
		return TRUE;
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : cmdTx
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年3月22日
//	返 回 值 : BOOL
//	参数说明 : char* szCmd,
//				 char* szResult,-期望正确的结果
//				 DWORD dwDelay,--无应答超时时间
//				 BYTE byReTimes,-重发次数
///////////////////////////////////////////////////////////////
BOOL cmdTx(char* szCmd, char* szResult, DWORD dwDelay, BYTE byReTimes)
{
TModule *p=pModule;
BYTE byReTxNum=(BYTE)(byReTimes+1);
BYTE byStatus,byI,byTmp,byTmp2;
char *pdest,*ps2;
WORD wRxCmdWPtr=0;
DWORD dwInitRunCount,dwTimeOut,dwRc;
int nRc,nError,nLast,nForce;
BOOL bRc=FALSE,bErr=FALSE;

	if(p->nfd < 0)
		return FALSE;
	if(NULLP == szCmd)
	{//空时重发次数用于判断是否需要硬延时 jjy 2014.5.15
		byReTxNum	= 1;
	}
	while(byReTxNum--)
	{//命令发送缓冲区
		if(NULLP != szCmd)
		{
			write(p->nfd,szCmd,strlen(szCmd));
			if(IsInWatching(NULLP))
				WriteTxWatch(szCmd,strlen(szCmd),"[OK]");
		}
		p->wRxCmdRPtr	= 0;
		p->wRxCmdWPtr	= 0;
		dwTimeOut		= 0;
		byStatus		= 0;
		dwInitRunCount	= gdwRunCount;
		nLast			= 0;
		nForce			= 0;
		//检索起始0D0A、结尾ODOA，符合则留住该帧返回,否则如果已连接则将数据送入各个连接的命令缓冲区中
		while(((DWORD)(gdwRunCount-dwInitRunCount) < dwDelay))
		{//不能超过最长时限
			MySleep(20);
			nRc	= read(p->nfd,&p->CmdRxBuf[p->wRxCmdWPtr],(MODULE_BUF_SIZE-p->wRxCmdWPtr));
			//防止没有0D0A结束符的
			if(nLast && (dwTimeOut >= 100))
			{
				nForce	= 1;
				nLast	= 0;
			}
//#if(FUNC_WIFI)
			if((nRc>0)&&(IsWifiModule()))
			{
				WIFI_Trace(&p->CmdRxBuf[p->wRxCmdWPtr],nRc,"接受:");
				if(strstr((char *)&p->CmdRxBuf[0],szResult))
				{
					bRc	= TRUE;
				}
				p->wRxCmdWPtr+= nRc;
			}
			else
//#endif
			if((nRc > 0) || nForce)
			{
				if(nRc > 0) //2014.4.22
				{
					nLast		= 1;
					nForce		= 0;
					dwTimeOut	= 0;
					p->wRxCmdWPtr	+= nRc;
					p->CmdRxBuf[p->wRxCmdWPtr]	= 0;
				}								
				if(byStatus == 0)
				{//搜索第一个0D 0A
					dwRc	= SearchHead2(p->CmdRxBuf,p->wRxCmdWPtr,0,0x0D,1,0x0A);
					if((p->CmdRxBuf[dwRc] == 0x0D) 
						&& (p->CmdRxBuf[dwRc+1] == 0x0A))
					{
						byStatus	= 1;
						wRxCmdWPtr	= (WORD)(dwRc+2);
					}
				}
				while((byStatus == 1)&&((DWORD)((p->wRxCmdWPtr-wRxCmdWPtr)>=2)))
				{//搜索第2个0D 0A
					dwRc = SearchHead2(&p->CmdRxBuf[wRxCmdWPtr],(WORD)(p->wRxCmdWPtr-wRxCmdWPtr),0,0x0D,1,0x0A);
					if(((p->CmdRxBuf[dwRc+wRxCmdWPtr] == 0x0D)&& (p->CmdRxBuf[dwRc+1+wRxCmdWPtr] == 0x0A))
						||nForce)
					{//搜到0D 0A
						if(nForce == 0)
						{
							byTmp2	= p->CmdRxBuf[dwRc+2+wRxCmdWPtr];
							p->CmdRxBuf[dwRc+2+wRxCmdWPtr]	= 0;
						}
						if(!bRc)
						{
							if(strstr((char *)&p->CmdRxBuf[wRxCmdWPtr],szResult))
							{
								p->wRxCmdRPtr	= wRxCmdWPtr;
								bRc	= TRUE;
							}
						}
					#if(FUN_SMS	== YES) //zhj 2014.9.22(移植专变)
						if(strstr((char *)&p->CmdRxBuf[wRxCmdWPtr],"+CMTI:"))
						{
							p->bySMSRFlag	= 1;
						}
					#endif
						//判断是否有上报帧来到
						pdest	= strstr((char *)&p->CmdRxBuf[wRxCmdWPtr],"$MYURCREAD:");
						if(NULLP != pdest)
						{//收到上报读帧
							pdest	+= 11;
							ps2		= strstr(pdest,",");
							if(NULLP == ps2)
							{
								for(byI=0;byI<3;byI++)
								{
									if((pdest[byI] >= '0')&&(pdest[byI] <= '5'))
									{
										byTmp	= pdest[byI]-'0';
										if(byTmp < pModule->byLinkNum)
											SetURCFlag(byTmp);
										break;
									}
								}
							}
						}	
						//连接关闭上报
						pdest	= strstr((char *)&p->CmdRxBuf[wRxCmdWPtr],"$MYURCCLOSE:");
						if(NULLP != pdest)
						{
							pdest	+= 12;
							for(byI=0;byI<3;byI++)
							{
								if((pdest[byI] >= '0')&&(pdest[byI] <= '5'))
								{
									byTmp	= pdest[byI]-'0';
									if(byTmp < pModule->byLinkNum)
									{
										sys_AddSta(10,1);
										pModule->Links[byTmp].byLinkStatus	= 0;										
										for(byI=0;byI<pModule->Links[byTmp].byPortNum;byI++)
											ClrLinkState2((HPARA)pModule->Links[byTmp].PORTs[byI],S_LINK);
									}									
									break;
								}
							}
						}//if(NULLP != pdest)
						nError	= 0;
						pdest	= strstr((char *)&p->CmdRxBuf[wRxCmdWPtr],"ERROR:");
						if(NULLP != pdest)
						{
							pdest	+= 6;
							for(byI=0;byI<5;byI++)
							{
								if((pdest[byI] < '0')||(pdest[byI] > '9'))
								{
									if(byI)
										break;
								}
								else
								{
									nError	*= 10;	
									nError	+= pdest[byI]-'0';	
								}
							}
							bErr	= TRUE;
						}
						if(nError)
						{//出现了错误
							if((nError == 902)&&(NULL != szCmd))
							{
								if(strstr(szCmd,"AT$MYNETACT"))
									bRc	= TRUE;
							}							
						}
						if(nForce == 0)
						{
							p->CmdRxBuf[dwRc+2+wRxCmdWPtr]	= byTmp2;
							wRxCmdWPtr	+= (WORD)(dwRc+2);
						}						
						else
						{
							nForce = 0;	
							break;
						}
					}
					else break;

				}
			}
			else//if(nRc)
			{
				dwTimeOut	+= 20;
				if(dwTimeOut >= 100)
				{
					if(NULL == szCmd)				
					{
						if(byReTimes == 0)//jjy 2014.5.15 用byReTimes来判断是否需要硬延时
							break;
					}
					if(p->wRxCmdWPtr > 2)
					{
						if(bRc || bErr)
							break;
					}
				}				
			}
		}
		if(p->wRxCmdWPtr)
		{
			if(IsInWatching(NULLP))
				WriteRxWatch(&p->CmdRxBuf[0],p->wRxCmdWPtr,"[OK]");
			p->dwNoAckNum	= 0;
			if(bRc || bErr || (NULL == szCmd))
				break;			
		}
		else if(NULLP != szCmd)
		{
			p->dwNoAckNum++;
			//等待一个间隔
			MySleep(100);
		}
		else	break;
	}
	return bRc;
}

static BOOL Port2LinkNo(DWORD dwPort,BYTE *pbyLinkNo)
{
BYTE byI,byJ;

	for(byI=0;byI<pModule->byLinkNum;byI++)
	{
		for(byJ=0;byJ<pModule->Links[byI].byPortNum;byJ++)
		{
			if(dwPort == pModule->Links[byI].PORTs[byJ])
			{
				*pbyLinkNo	= byI;
				return TRUE;
			}
		}		
	}
	return FALSE;
}

static void SetURCFlag(BYTE byLinkNo)
{
BYTE byI;

	for(byI=0;byI<8;byI++)
	{
		if((pModule->Links[byLinkNo].byURCFlag & (1<<byI)) == 0)
		{
			pModule->Links[byLinkNo].byURCFlag |= (1<<byI);
			break;
		}
	}
}

static BOOL CheckCLrURCFlag(BYTE byLinkNo)
{
BYTE byI;

	if(pModule->Links[byLinkNo].byURCFlag)
	{
		for(byI=0;byI<8;byI++)
		{
			if(pModule->Links[byLinkNo].byURCFlag & (1<<byI))
			{
				pModule->Links[byLinkNo].byURCFlag &= ~(1<<byI);
				pModule->dwLastCheckURC	= gdwRunCount;
				return TRUE;
			}
		}
	}
	if((DWORD)(gdwRunCount-pModule->dwLastCheckURC) > 120000)
	{//保护信读
		pModule->dwLastCheckURC	= gdwRunCount;
		return TRUE;
	}
	return FALSE;
}

static void URCStatusDaemon(void)
{//必须包含在PV操作中
BYTE bySignal;
static DWORD dwFreshTime = 0xFFFFFFFF;

	//读串口数据
	cmdTx(NULLP,"$MYURCREAD:",5000,0);
	if ((DWORD)(gdwRunCount-pModule->dwCSQOKTime) < 3*60*1000)
	{
		if (dwFreshTime == 0xFFFFFFFF)
		{
			dwFreshTime = gdwRunCount;
			bySignal = moduleGetSingnal();
			if((bySignal < MIN_SINGNAL)||(bySignal > MAX_SINGNAL))
				bySignal	= 0;
			sys_WriteAI(0,bySignal);
		}
		else
		{
			if ((DWORD)(gdwRunCount-dwFreshTime) > 30*1000)
			{
				dwFreshTime = gdwRunCount;
				bySignal = moduleGetSingnal();
				if((bySignal < MIN_SINGNAL)||(bySignal > MAX_SINGNAL))
					bySignal	= 0;
				sys_WriteAI(0,bySignal);
			}
		}
	}
	if((DWORD)(gdwRunCount-pModule->dwCSQOKTime) > 1800000)
	{//检测信号强度
		pModule->dwCSQOKTime	= gdwRunCount;
		bySignal = moduleGetSingnal();
		if((bySignal < MIN_SINGNAL)||(bySignal > MAX_SINGNAL))
			bySignal	= 0;
		sys_WriteAI(0,bySignal);	
	}	
}

static BOOL ConnectMaster(BYTE byLinkNo,DWORD dwIP,WORD wPortNo)
{
char szText[80];

	if((dwIP == 0) || (wPortNo == 0))
		return FALSE;
	pModule->byReConnectFlag	= 1;
	if((dwIP == pModule->Links[byLinkNo].dwIP) 
		&& (wPortNo == pModule->Links[byLinkNo].wPort))
		Var.byCardStatus	= AT_MT_STS_ToM;
	else if((dwIP == pModule->Links[byLinkNo].dwIP_Bak) 
		&& (wPortNo == pModule->Links[byLinkNo].wPort_Bak))
		Var.byCardStatus	= AT_MT_STS_ToB;
	else
		Var.byCardStatus	= AT_MT_STS_ToB2;
//#if(FUNC_WIFI)
	if(IsWifiModule())
	{
		/*cmdTx("AT+TCPDIS=off\r","ok",2000,0);
		MySleep(3000);
		DF_sprintf(szText,"AT+NETP=TCP,CLIENT,%d,%d.%d.%d.%d\r",wPortNo
					,HHBYTE(dwIP),HLBYTE(dwIP),LHBYTE(dwIP),LLBYTE(dwIP));
		if(cmdTx(szText,"ok",1000,1))
		{//设置模式
			cmdTx("AT+TCPDIS=on\r","ok",60000,0);
		}*/
		cmdTx("AT+TCPDISB=off\r","ok",2000,0);
		MySleep(3000);
		DF_sprintf(szText,"AT+SOCKB=TCP,%d,%d.%d.%d.%d\r",wPortNo
					,HHBYTE(dwIP),HLBYTE(dwIP),LHBYTE(dwIP),LLBYTE(dwIP));
		if(cmdTx(szText,"ok",1000,1))
		{//设置模式
			if(cmdTx("AT+TCPDISB=on\r","ok",60000,0))
			{
				if(cmdTx("AT+ENTM\r","ok",2000,0))
					return TRUE;
			}
		}
	}
	else
//#endif
	{
		DF_sprintf(szText,"AT$MYNETCLOSE=%d\r",byLinkNo);
		cmdTx(szText,"OK\r",2000,0);
		MySleep(3000);
		if(pModule->byTcpUdpMode == 0)//UDP模式
			DF_sprintf(szText,"AT$MYNETSRV=%d,%d,2,0,\"%d.%d.%d.%d:%d\"\r",byLinkNo,byLinkNo
					,HHBYTE(dwIP),HLBYTE(dwIP),LHBYTE(dwIP),LLBYTE(dwIP),wPortNo);
		else if(pModule->Links[byLinkNo].byMode)		
		{//TCP服务器模式
			DF_sprintf(szText,"AT$MYNETSRV=%d,%d,1,0,\"%d.%d.%d.%d:%d\"\r",byLinkNo,byLinkNo
				,HHBYTE(dwIP),HLBYTE(dwIP),LHBYTE(dwIP),LLBYTE(dwIP),wPortNo);
		}
		else
		{
			DF_sprintf(szText,"AT$MYNETSRV=%d,%d,0,0,\"%d.%d.%d.%d:%d\"\r",byLinkNo,byLinkNo
				,HHBYTE(dwIP),HLBYTE(dwIP),LHBYTE(dwIP),LLBYTE(dwIP),wPortNo);
		}
		if(cmdTx(szText,"OK",1000,1))
		{//设置模式
			DF_sprintf(szText,"AT$MYNETOPEN=%d\r",byLinkNo);
			if(cmdTx(szText,"OK\r",60000,1))
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}

void SetConMasterFlag(TModule *p,BYTE byLinkNo)
{
	if(p->Links[byLinkNo].dwIP && p->Links[byLinkNo].wPort)
		p->Links[byLinkNo].byConMasterFlag |= BIT0;
	if(p->Links[byLinkNo].dwIP_Bak && p->Links[byLinkNo].wPort_Bak)
		p->Links[byLinkNo].byConMasterFlag |= BIT1;
	if(p->Links[byLinkNo].dwIP_Bak2 && p->Links[byLinkNo].wPort_Bak2)
		p->Links[byLinkNo].byConMasterFlag |= BIT2;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : moduleRead
//	函数功能 : 上层读数据
//	处理过程 : (已在linkDaemon中将数据传送至上层，此函数主终端不做任何处理)
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年3月31日
//	返 回 值 : int
//	参数说明 : HPARA hPort,
//				char *pBuf ,
//				int nLen
///////////////////////////////////////////////////////////////
int	moduleRead(HPARA hPort,char *pBuf ,int nLen)
{
BYTE byLinkNo,byI;
int nTmp=0,nTT,nRc=0;
char szText[60];
char *ps1,*ps2;
WORD wCmdRPtr;
DWORD dwI,dwRc,dwTmp;
TPort *pPort=(TPort*)hPort;

	if(HIBYTE(Var.wModuleType) == MT_NULL)
		return 0;
	if(HIBYTE(Var.wModuleType) == MT_NOAT)
	{//不响应AT指令		
		SM_P(MPV_MODULE);	
		nRc	= read(pModule->nfd,pBuf,nLen);
		SM_V(MPV_MODULE);	
		return nRc;
	}
	//响应AT指令集
	if(!Port2LinkNo((DWORD)hPort,&byLinkNo))
		return nRc;
	if(pModule->Links[byLinkNo].byLinkStatus >= 2)
	{//请求重新连接
		SM_P(MPV_MODULE);
//#if(FUNC_WIFI)
		if(IsWifiModule())
		{
			Entm2Command(1);
			cmdTx("AT+TCPDISB=off\r","ok",2000,0);
			pPort->byWifiReConnect = 2;//重新开始整个流程
		}
		else
//#endif
		{
			DF_sprintf(szText,"AT$MYNETCLOSE=%d\r",byLinkNo);
			cmdTx(szText,"OK\r",2000,0);
		}
		MySleep(3000);
		for(byI=0;byI<pModule->Links[byLinkNo].byPortNum;byI++)
			ClrLinkState2((HPARA)pModule->Links[byLinkNo].PORTs[byI],S_LINK);
		pModule->Links[byLinkNo].byLinkStatus	= 0;
		SM_V(MPV_MODULE);
		return 0;
	}
	if(pModule->byStatus != MODULE_READY)
	{//底层连接未建立好
		Var.byLinkStat	&= ~BIT0;
		Var.byLogStat	&= ~BIT0;
		return 0;
	}
//#if(FUNC_WIFI)
	if((IsWifiModule())&&(pPort->byWifiReConnect == 1))
	{
		pPort->byWifiReConnect =0;
		pModule->Links[byLinkNo].byLinkStatus = 0;
		pModule->Links[byLinkNo].byConMasterFlag= (BYTE)(BIT0 | BIT1 | BIT2);
		Entm2Command(2);
	}
//#endif
	SM_P(MPV_MODULE);
	if(pModule->Links[byLinkNo].byLinkStatus == 0)
	{//未建立连接
		if(IsEnableLink(byLinkNo))
		{
			if(pModule->Links[byLinkNo].byConMasterFlag & BIT0)
			{				
				pModule->Links[byLinkNo].dwLinkCount++;
				pModule->Links[byLinkNo].byConMasterFlag &= ~BIT0;
				if(ConnectMaster(byLinkNo,pModule->Links[byLinkNo].dwIP,pModule->Links[byLinkNo].wPort))
				{//连接到主IP
					pModule->wLogCount++;
					pModule->dwLogTime		= gdwRunCount;					//上次登录时间									
					pModule->Links[byLinkNo].dwOnLineTime	= gdwRunCount;
					pModule->Links[byLinkNo].byLinkStatus	= 1;
					for(byI=0;byI<pModule->Links[byLinkNo].byPortNum;byI++)
						SetLinkState2((HPARA)pModule->Links[byLinkNo].PORTs[byI],S_LINK);
				}
				SM_V(MPV_MODULE);
				return 0;
			}
			else if(pModule->Links[byLinkNo].byConMasterFlag & BIT1)
			{
				pModule->Links[byLinkNo].byConMasterFlag &= ~BIT1;
				if(ConnectMaster(byLinkNo,pModule->Links[byLinkNo].dwIP_Bak,pModule->Links[byLinkNo].wPort_Bak))
				{//连接到备份IP
					pModule->Links[byLinkNo].dwOnLineTime	= gdwRunCount;
					pModule->Links[byLinkNo].byLinkStatus	= 1;
					for(byI=0;byI<pModule->Links[byLinkNo].byPortNum;byI++)
						SetLinkState2((HPARA)pModule->Links[byLinkNo].PORTs[byI],S_LINK);
				}
				SM_V(MPV_MODULE);
				return 0;
			}
			else if(pModule->Links[byLinkNo].byConMasterFlag & BIT2)
			{
				pModule->Links[byLinkNo].byConMasterFlag &= ~BIT2;
				if(ConnectMaster(byLinkNo,pModule->Links[byLinkNo].dwIP_Bak2,pModule->Links[byLinkNo].wPort_Bak2))
				{//连接到备份IP
					pModule->Links[byLinkNo].dwOnLineTime	= gdwRunCount;
					pModule->Links[byLinkNo].byLinkStatus	= 1;
					for(byI=0;byI<pModule->Links[byLinkNo].byPortNum;byI++)
						SetLinkState2((HPARA)pModule->Links[byLinkNo].PORTs[byI],S_LINK);
				}
				SM_V(MPV_MODULE);
				return 0;
			}
			else
			{
				if(	pModule->Links[byLinkNo].byRetryNo > 2 )
				{
					for(byI=0;byI<pModule->byLinkNum;byI++)
					{
						if(pModule->Links[byI].byLinkStatus == 1)
							break;
					}
					if(byI >= pModule->byLinkNum)
						pModule->byReLinkFlag		= 1;
					else if((DWORD)(gdwRunCount-pModule->Links[byLinkNo].dwOnLineTime) > 30000)
					{
						pModule->Links[byLinkNo].byConMasterFlag	= (BYTE)(BIT2 | BIT1 | BIT0);
						pModule->Links[byLinkNo].dwOnLineTime		= gdwRunCount;
					}	
				}
				else
				{						
					pModule->Links[byLinkNo].byRetryNo++;	
					pModule->Links[byLinkNo].byConMasterFlag = (BYTE)(BIT2 | BIT1 | BIT0);
					pModule->Links[byLinkNo].dwOnLineTime	= gdwRunCount;
				}			
				SM_V(MPV_MODULE);
				return 0;
			}
			pModule->Links[byLinkNo].byErrWriteCount= 0;
			pModule->dwLastCheckURC	= gdwRunCount;
		}
		else//if(IsEnableLink(byLinkNo))
		{
			SM_V(MPV_MODULE);
			return 0;
		}
	}
//#if(FUNC_WIFI)
	if(IsWifiModule())
	{//不响应AT指令		
		nRc	= read(pModule->nfd,pBuf,nLen);
		SM_V(MPV_MODULE);	
		return nRc;
	}
//#endif
	//已有连接
	URCStatusDaemon();	
	if(CheckCLrURCFlag(byLinkNo))
	{//需要读数据
		DF_sprintf(szText,"AT$MYNETREAD=%d,1460\r",byLinkNo);
		if(cmdTx(szText,"OK\r",3000,0))
		{//将数据送连接对应的应用缓冲区中
			wCmdRPtr	= 0;
			while(wCmdRPtr < pModule->wRxCmdWPtr)
			{				
				ps2	= &pModule->CmdRxBuf[wCmdRPtr];
				//1、搜索MYNETREAD=%d,得到实际接收长度
				ps1	= strstr(ps2,"$MYNETREAD:");
				if(NULLP == ps1)
					break;
				wCmdRPtr+= (ps1-ps2)+11;
				ps1		+= 11;
				ps2		= strstr(ps1,",");	
				if(NULLP == ps2)
					break;
				nTT		= (ps2-ps1);
				wCmdRPtr+= nTT+1;
				if(nTT >= 5)
					continue;
				//.wCmdRPtr+= nTT+1;
				nTT		= 0;
				ps2++;		
				for(byI=0;byI<5;byI++)
				{
					if((ps2[byI] < '0')||(ps2[byI] > '9'))
					{
						if(byI)
							break;
						else
							continue;
					}
					nTT	*= 10;
					nTT	+= ps2[byI]-'0';
				}
				//扣除数字及0D0A
				dwRc		= SearchHead2(&pModule->CmdRxBuf[wCmdRPtr],(WORD)(pModule->wRxCmdWPtr-wCmdRPtr),0,0x0D,1,0x0A);
				wCmdRPtr	+= (WORD)(dwRc+2);
				if(((DWORD)(nTT+wCmdRPtr) < pModule->wRxCmdWPtr)&&nTT)
				{//是否指定数据长度后也是0D 0A 是则拷贝数据到应用层，否则重新进行第1步
					if((pModule->CmdRxBuf[wCmdRPtr+nTT] == 0x0D)
						&&((pModule->CmdRxBuf[wCmdRPtr+nTT+1] == 0x0A)))
					{
						sys_AddSta(8,nTT);
						if((MODULE_BUF_SIZE-pModule->Links[byLinkNo].wWptr) < nTT)
						{
							memcpy(&pModule->Links[byLinkNo].AppRx[0],&pModule->CmdRxBuf[wCmdRPtr],nTT);
							pModule->Links[byLinkNo].wRptr	= 0;
							pModule->Links[byLinkNo].wWptr	= nTT;
						}
						else
						{
							memcpy(&pModule->Links[byLinkNo].AppRx[pModule->Links[byLinkNo].wWptr],&pModule->CmdRxBuf[wCmdRPtr],nTT);
							pModule->Links[byLinkNo].wWptr	+= nTT;
						}						
					}
				}//if(((nTT+wCmdRPtr) < 2000)&&nTT)	
				break;
			}
		}
	}
	if(pModule->Links[byLinkNo].wRptr < pModule->Links[byLinkNo].wWptr)
	{
		nTmp	= pModule->Links[byLinkNo].wWptr-pModule->Links[byLinkNo].wRptr;
		if(nLen < nTmp)
			nTmp	= nLen;
		memcpy(pBuf,&pModule->Links[byLinkNo].AppRx[pModule->Links[byLinkNo].wRptr],nTmp);
		pModule->Links[byLinkNo].wRptr	+= nTmp;
		if(pModule->Links[byLinkNo].wRptr)
		{
			for(dwI=0;dwI<(WORD)(pModule->Links[byLinkNo].wWptr-pModule->Links[byLinkNo].wRptr);dwI++)
			{
				pModule->Links[byLinkNo].AppRx[dwI]	= pModule->Links[byLinkNo].AppRx[dwI+pModule->Links[byLinkNo].wRptr];
			}
			pModule->Links[byLinkNo].wRptr	= 0;
			pModule->Links[byLinkNo].wWptr	= (WORD)dwI;
		}
	}
	if(pModule->byReConnectFlag)
	{//已连接上但一直未登陆到主站
		dwTmp	= (DWORD)(gdwRunCount-pModule->Links[byLinkNo].dwOnLineTime);
		if(dwTmp > 60000)
		{//1分钟内没有收到主站的任何数据,断开连接
			if((DWORD)(gdwRunCount-pPort->pDrvInfo->dwFrameOkTime2) < dwTmp)
			{//已连接上,收到主站应答 
				pModule->byReConnectFlag				= 0;
				pModule->Links[byLinkNo].byConMasterFlag= (BYTE)(BIT0 | BIT1 | BIT2);
			}
			else
			{//关闭连接让他去连另外一个IP
				pModule->Links[byLinkNo].byLinkStatus	= 2;
			}
		}
	}
	SM_V(MPV_MODULE);
	return nTmp;
}

int moduleWrite (HPARA hPort,char *pBuf ,int nLen)
{//不可重入，需加保护
char szText[60];
char *pDest;
int nWriteLen=0,nTmp=0,nRc,nOffset;
BYTE byLinkNo,byNo,byI;
DWORD dwInitCount;
	
	//没有模块的情形
	if(HIBYTE(Var.wModuleType) == MT_NULL)
		return nLen;
	if(HIBYTE(Var.wModuleType) == MT_NOAT
//#if(FUNC_WIFI)
	||IsWifiModule()
//#endif
	)
	{//不响应AT指令		
		SM_P(MPV_MODULE);	
		nRc	= write(pModule->nfd,pBuf,nLen);
		SM_V(MPV_MODULE);	
		return nRc;
	}
	//初始化未结束
	if(pModule->byStatus != MODULE_READY)
		return nLen;
	if(!Port2LinkNo((DWORD)hPort,&byLinkNo))
		return nLen;
	if(pModule->Links[byLinkNo].byLinkStatus != 1)
		return nLen;		
//.	if(nLen > 1460)
//.		nWriteLen	= 1460;
//.	else
		nWriteLen	= nLen;
	SM_P(MPV_MODULE);
	//等待端口空闲（300毫秒）
	URCStatusDaemon();
	DF_sprintf(szText,"AT$MYNETWRITE=%d,%d\r",byLinkNo,nWriteLen);
	if(cmdTx(szText,"$MYNETWRITE",2000,0))
	{//搜索可以发送多少个字节		
		//寻找可以写入字节数
		pDest	= strstr(&pModule->CmdRxBuf[pModule->wRxCmdRPtr],",");
		if(pDest)
		{
			for(byNo=1;byNo<6;byNo++)
			{
				if((pDest[byNo] < '0')||(pDest[byNo] > '9'))
					break;
				nTmp	*= 10;
				nTmp	+= (int)(pDest[byNo]-'0');
			}
		}
		if( nTmp > nWriteLen )
			nTmp	= nWriteLen;
		if( nTmp )
		{
			nOffset		= 0;
			dwInitCount	= gdwRunCount;
			while(nOffset < nTmp)
			{
				nRc	= write(pModule->nfd,pBuf,nTmp);
				if(nRc	> 0)
					nOffset	+= nRc;
				if((DWORD)(gdwRunCount-dwInitCount) > 2000)
					break;
			}
			if(IsInWatching(NULLP))
				WriteTxWatch(pBuf,nTmp,"[OK]");
			if(cmdTx(NULLP,"OK\r",5000,1))
			{
				sys_AddSta(8,nTmp);		
				pModule->Links[byLinkNo].byErrWriteCount	= 0;
			}
			else
				pModule->Links[byLinkNo].byErrWriteCount++;
		}
		else//发不出数据
			pModule->Links[byLinkNo].byErrWriteCount++;
	}
	else //连接发生断开
		pModule->Links[byLinkNo].byErrWriteCount++;
	if(pModule->Links[byLinkNo].byErrWriteCount > 5)
	{		
		pModule->Links[byLinkNo].byErrWriteCount	= 0;
//#if(FUNC_WIFI)
		if(IsWifiModule())
		{
			DF_sprintf(szText,"AT+TCPDISB=off\r");
			cmdTx(szText,"ok",2000,0);
		}
		else
//#endif
		{
			DF_sprintf(szText,"AT$MYNETCLOSE=%d\r",byLinkNo);
			cmdTx(szText,"OK\r",2000,0);
		}
		MySleep(3000);
		pModule->Links[byLinkNo].byLinkStatus	= 0;
		for(byI=0;byI<pModule->Links[byLinkNo].byPortNum;byI++)
			ClrLinkState2((HPARA)pModule->Links[byLinkNo].PORTs[byI],S_LINK);
		nTmp	= nLen;
	}
	pModule->dwLastCheckURC	= gdwRunCount;
	SM_V(MPV_MODULE);	
	return nTmp;
}

/**************************************************************
 *	函 数 名 : ModuleDrv
 *	函数功能 : 提供给上层的接口
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年12月8日
 *	返 回 值 : BOOL
 *	参数说明 : HPARA hPort
**************************************************************/
BOOL ModuleDrv(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI,byMode=0;

	if((DWORD)hPort<MNUM_SERIAL)	
	{//在这里添加禁止芯片中断的代码
		return TRUE;
	}
	if(pModule->byLinkNum < MAX_MODULE_LINKS)
	{//（如果有多主站在此更改）
		if(pPort->Cfg.Cfg.SerialCfg.byMode == 0xA5)
			byMode	= 1;
		else
			byMode	= 0;
		SM_P(MPV_MODULE);
		for(byI=0;byI<pModule->byLinkNum;byI++)
		{
			if(pModule->Links[byI].byMode == byMode)
			{//该模式已存在
				if(pModule->Links[byI].byPortNum >= MAX_PROTOCOLS_LINK)
				{
					SM_V(MPV_MODULE);
					Trace("端口无法支持更多协议!!!");
					return FALSE;
				}
				break;
			}
		}
		if(byI >= pModule->byLinkNum)
		{
			pModule->Links[pModule->byLinkNum].byMode	= byMode;
			pModule->Links[pModule->byLinkNum].dwLinkCount	= pModule->dwMaxRetryNum+1;
			pModule->Links[pModule->byLinkNum].dwIP		= pSysCfg->dwIP;
			pModule->Links[pModule->byLinkNum].wPort	= pSysCfg->wPortNo;

			pModule->Links[pModule->byLinkNum].dwIP_Bak	= pSysCfg->dwIP_Bak;
			pModule->Links[pModule->byLinkNum].wPort_Bak= pSysCfg->wPortNo_Bak;

			pModule->Links[pModule->byLinkNum].dwIP_Bak2 = pSysCfg->dwIP_Bak2;
			pModule->Links[pModule->byLinkNum].wPort_Bak2= pSysCfg->wPortNo_Bak2;
			pModule->Links[pModule->byLinkNum].PORTs[pModule->Links[pModule->byLinkNum].byPortNum++]	= (DWORD)hPort;
			pModule->byLinkNum++;
		}		
		else
			pModule->Links[byI].PORTs[pModule->Links[byI].byPortNum++]	= (DWORD)hPort;
		SM_V(MPV_MODULE);
	}
	pPort->fChipRead	= moduleRead;
	pPort->fChipWrite	= moduleWrite;
	return TRUE;
}

BOOL SearchStr(BYTE *pBuf,DWORD dwLen,char *szResult)
{//从缓冲区中查找目标字符串
char *pStr=(char*)pBuf;
WORD wData,wStrLen=strlen(szResult);

	wData = GetTextPosition(pStr,szResult);
	if((wData == 0xFFFF) || ((DWORD)(wData+wStrLen) > dwLen))
		return FALSE;
	return TRUE;
}

WORD GetTextPosition(char* szStr,char* szResult)
{//找到字符串的偏移
char *pStr=szStr;
char *pST;
	
	if((pStr == NULLP) || (szResult == NULLP))
		return 0xFFFF;
	pST = strstr(pStr,szResult);
	if(pST)
		return (pST - pStr);
	return 0xFFFF;
}

BOOL GetMiddleStr(char* szString, char* szStart, char* szEnd, char* szResult)
{//查找夹在指定字符串头尾的字符数据
WORD wLen1,wLen2;

	wLen1 = GetTextPosition(szString,szStart);
	if(wLen1 != 0xFFFF)
	{
		wLen1 += strlen(szStart);
		wLen2 = GetTextPosition(&szString[wLen1], szEnd);
		if(wLen2 != 0xFFFF)
		{
			memcpy((HPARA)szResult, &szString[wLen1], (wLen2));
			szResult[wLen2] = 0;
			return TRUE;
		}
	}
	szResult[0] = 0;
	return FALSE;
}

int SearchValue(char* szString, char* szStart, char* szEnd)	
{//查找夹在指定字符串头尾的字符数据并将之转换成16进制数据
char szTmp[50];

	if(!GetMiddleStr(szString, szStart, szEnd, szTmp))
		return -1;

	return a2i(szTmp,8);
}

DWORD IPString2Dword(char* szIP)
{
char szTmp[30];
DWORD dwIP=0;
BYTE byNo;

	for(byNo=1; byNo<=4; byNo++)
	{
		GetSpecifyString(szIP, ".", byNo, szTmp);
		dwIP += (a2i(szTmp,8)<<(8*(4-byNo)));
	}
	return dwIP;
}

BOOL GetSpecifyString(char* szString, char* szCode, BYTE byNum, char* szResult)
{
char *pCfg=szString;
char *strFind;
BYTE byNo,byLen;

	if((NULLP==pCfg)||(szResult == NULLP)||(szCode == NULLP))
		return FALSE;
	szResult[0] = 0;
	for(byNo=1; byNo<=byNum; byNo++)
	{
		strFind=strstr(pCfg,szCode);
		if(strFind == NULLP)
		{
			if(byNo == byNum)
				strcpy(szResult,pCfg);
			else
				szResult[0]=0;
			break;
		}
		byLen = (strFind - pCfg);
		memcpy((HPARA)szResult,(HPARA)pCfg,byLen);
		szResult[byLen] = 0;
		pCfg = strFind + strlen(szCode);
	}
	return TRUE;
}

BYTE moduleGetSingnal(void)
{
BYTE byInfo=99;

	if(cmdTx("AT+CSQ\r","OK\r",2000,0))
	{
		byInfo = (BYTE)SearchValue(pModule->CmdRxBuf,"+CSQ: ", ",");
	}
	return byInfo;
}

//#if(FUNC_WIFI)
BYTE moduleGetSingnal_Wifi(void)
{
BYTE byInfo=0;
char szTmp[50];

	if(cmdTx("AT+WSLQ\r","ok",2000,0))
	{
 		if(GetMiddleStr(pModule->CmdRxBuf,",", "%",szTmp))
		{
			byInfo=a2i(&szTmp[1],3);
		}
	}
	return byInfo;
}
//#endif

BOOL gprsGetIMSI(char *pBuf)
{
	if(cmdTx("AT+CIMI\r","OK\r",2000,0))
	{
		if(GetMiddleStr((char*)pModule->CmdRxBuf,"460","OK",pBuf))		
		{
			return TRUE;
		}
	}
	return FALSE;
}

/*********************************************
//	函 数 名 : GetModuleInfo
//	函数功能 : 读取模块版本信息
//	处理过程 : 
//	备    注 : 
//	作    者 : myk
//	时    间 : 2013年3月11日
//	返 回 值 : BOOL
//	参数说明 : 
*********************************************/
BOOL GetModuleInfo(char *cBuffer)
{
	if (strlen(pModule->szGMR) == 0)
	{
		return FALSE;
	}
	else
	{
		pModule->szGMR[49]	= 0;
		strcpy(cBuffer,pModule->szGMR);
	}
	return TRUE;
}

/*********************************************
//	函 数 名 : GetModuleCCID
//	函数功能 : 读取模块版本信息
//	处理过程 : 
//	备    注 : 
//	作    者 : myk
//	时    间 : 2013年3月11日
//	返 回 值 : BOOL
//	参数说明 : 
*********************************************/
BOOL GetModuleCCID(char *cBuffer)
{
	if ( strlen(pModule->szICCID) == 0 )
	{
		return FALSE;
	}
	else
	{
		pModule->szICCID[20] = 0;
		strcpy(cBuffer,pModule->szICCID);
	}
	return TRUE;
}

#if(FUN_SMS	== YES) //zhj 2014.9.22(移植专变)
static char szWeihu[280];
char  HexToASCII(unsigned char  data_hex,int offset)
{ 
	char  ASCII_Data;
	int ioffset = 4*offset;
	ASCII_Data = (data_hex>>(4*offset))&0x0F;
	if(ASCII_Data<10) 
		ASCII_Data=ASCII_Data+0x30; //‘0--9’
	else  
		ASCII_Data=ASCII_Data+0x37; //‘A--F’	
	return ASCII_Data;
}

BYTE AscII2Hex(BYTE byData)
{
	if(byData <= 0x39)
		return (byData - '0');
	if(byData >= 0x41 && byData<=0x46)
		return (byData - 'A' + 0x0A);
	if(byData >= 0x61 && byData<=0x66)
		return (byData - 'a' + 0x0A);	
	return 0;
}

DWORD Asc2Hex(BYTE * pbyBuf,BYTE byLen)		
{
BYTE byDate[5]={0,0,0,0,0};
DWORD temp;
BYTE i;

	if(byLen > 5)
		byLen	= 5;
	for(i=0;i<byLen;i++)
	{
		byDate[5-byLen+i] = AscII2Hex(pbyBuf[i]);
	}
	temp=byDate[0]*10000+byDate[1]*1000+byDate[2]*100+byDate[3]*10+byDate[4];
    return temp;
}

void RemoteWeihuCheck(char* pStr, DWORD dwLen)
{
DWORD dwNo,dwI,dwJ;
#if(MUSER == MAR_HU_NAN)
BYTE byHeadLen=6;//strlen("cssdl ")
#else
BYTE byHeadLen=7;//strlen("wisdom ")
#endif

	szWeihu[0]	= 0;
	for(dwJ=0; dwJ<3; dwJ++)
	{
		dwI = 0;
		switch(dwJ)
		{
		case 0:
			for(dwNo=0;dwNo<dwLen/2; dwNo++)
			{
				szWeihu[dwI++] = (BYTE)(Asc2Hex((BYTE*)&pStr[2*dwNo],1)*16 + Asc2Hex((BYTE*)&pStr[2*dwNo+1],1));
				if(dwI >= 200) break;
			}
			szWeihu[dwI] = 0;
			break;
		case 1:
			for(dwNo=0;dwNo<dwLen; dwNo++)
			{
				szWeihu[dwI++] = pStr[dwNo];
				if(dwI >= 200) break;
			}
			szWeihu[dwI] = 0;
			break;
		case 2:
			for(dwNo=0;dwNo<dwLen/4;dwNo++)
			{
				szWeihu[dwI++] = (BYTE)(Asc2Hex((BYTE*)&pStr[4*dwNo+2],1)*16 + Asc2Hex((BYTE*)&pStr[4*dwNo+3],1));
				if(dwI >= 200) break;
			}
			szWeihu[dwI] = 0;
			break;
		}
#if(MUSER == MAR_HU_NAN)
		if(SearchStr((BYTE*)szWeihu,strlen(szWeihu),"cssdl "))	
#else
		if(SearchStr((BYTE*)szWeihu,strlen(szWeihu),"wisdom "))	
#endif
		{
			//字符后面第一个为非数字空格(如：cssdl 1   cssdl 2 )
			if((szWeihu[byHeadLen+1] >= '0')&&(szWeihu[byHeadLen+1] <= '9'))
				return;
			if(szWeihu[byHeadLen] == '0')				
			{//远程复位
				pModule->byResetFlag	= 1;
				//.SystemReset("复位命令");
			}
			else if((szWeihu[byHeadLen] == '1')||(szWeihu[byHeadLen] == '2'))
			{//GPRS远程主站切换功能，即终端收到指定短信命令后，更改原终端的通讯参数，并重新连接主站，完成主站切换的功能
				DWORD dwIP=0,wPortNo;
				char szApn[17];
				char szUser[33],szPass[33];
				char *pTT=&szWeihu[byHeadLen+2];
				BYTE byI,byJ,byTmp;
				//解析IP地址
				for(byI=0;(byI<4);byI++)
				{
					byTmp	= 0;						
					for(byJ=0;byJ<4;byJ++,pTT++)
					{
						if((*pTT >= '0') && (*pTT <= '9'))
						{
							byTmp	*= 10;
							byTmp	+= *pTT-'0';							
						}
						else break;
					}
					if(byJ >= 4) //字符格式不对
						return;					
					dwIP	<<= 8;
					dwIP	|= byTmp;					
					if(*pTT == ':')
						break;
					else 
						pTT++;
				}
				if(byI == 3)
				{//解析端口
					if(*pTT != ':')
						return;
					pTT++;
					wPortNo	= 0;
					for(byJ=0;byJ<6;byJ++,pTT++)
					{
						if((*pTT >= '0') && (*pTT <= '9'))
						{
							wPortNo	*= 10;
							wPortNo	+= *pTT-'0';							
						}
						else break;
					}
					if(*pTT != ':')
						return;
					pTT++;
					if(szWeihu[byHeadLen] == '1')
					{//GPRS APN
						DWORD Arrry[2];
						memcpy(szApn,&pTT[0],16);
						szApn[16]	= 0;
						Arrry[0]	= dwIP;
						Arrry[1]	= wPortNo;
						sys_IPPortWrite(3,Arrry);
						sys_APNParaWrite(BIT0,szApn);
						SysPara2Drv();
						pModule->byReLinkFlag	= 1;
					}
					else if(szWeihu[byHeadLen] == '2')
					{
						DWORD Arrry[2];
						//用户名、密码						
						for(byJ=0;byJ<32;byJ++,pTT++)
						{
							if(*pTT == ':')
								break;
							szUser[byJ]	= *pTT;
						}
						szUser[byJ]	= '\0';
						pTT++;
						for(byJ=0;byJ<32;byJ++,pTT++)
						{
							if(*pTT == 0)
								break;
							szPass[byJ]	= *pTT;
						}
						szPass[byJ]	= '\0';
						Arrry[0]	= dwIP;
						Arrry[1]	= wPortNo;
						sys_IPPortWrite(3,Arrry);
						sys_APNParaWrite(BIT1,szUser);
						sys_APNParaWrite(BIT2,szPass);
						SysPara2Drv();
						pModule->byReLinkFlag	= 1;
					}					
				}				
			}			
			return;
		}
	}//for(dwJ=0; dwJ<3; dwJ++)
}

#if (FUN_SMS_EXT == YES)
/**************************************************************
 *	函 数 名 : SMSDrv
 *	函数功能 : 短信任务虚拟驱动
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : shw
 *	时    间 : 2014年10月14日
 *	返 回 值 : BOOL
 *	参数说明 : HPARA hPort
**************************************************************/
BOOL SMSDrv(HPARA hPort)
{
TPort *pPort=(TPort *)hPort;

	if((DWORD)hPort<MNUM_SERIAL)	
	{//在这里添加禁止芯片中断的代码
		return TRUE;
	}
	pPort->fChipRead	= smsRead;
	pPort->fChipWrite	= smsWrite;
	return TRUE;
}
#endif

/**************************************************************
 *	函 数 名 : mSMSRead
 *	函数功能 : 短信数据读处理
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : shw
 *	时    间 : 2014年10月14日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void mSMSRead(void)
{	
TSysCfg *pSysCfg=&gSysCfg; 
#if (FUN_SMS_EXT == YES)
DWORD dwNo;
char cSMS[60];
#endif
char *pStr;
DWORD dwLen = 0;
WORD wStart1,wStart2;

	pModule->bySMSRFlag	= 0;	
	if(!cmdTx("AT+CMGL=\"REC UNREAD\"\r","+CMGL:",2000,0))
//	if(!cmdTx("AT+CMGL=0\r","+CMGL:",2000,0))
		return;
	pModule->wRxSmsRPtr = 0;
	pModule->wRxSmsWPtr = 0;
	pStr	= &pModule->CmdRxBuf[0];
#if((MUSER != MAR_HU_NAN)&&(FUN_SMS_EXT == YES))//湖南短信不判断电话号码	
	//收短信号码比对，判断是否为主站电话号码
	memset(cSMS,0,sizeof(cSMS));
	GetMiddleStr(pStr,"UNREAD\",\"","\",\"",cSMS);  //(UNREAD",")和(",") 中间的电话号码，收到的号码为+8613********
	if(pSysCfg->Phone[0])//有主站电话，判断主站电话是否正确
	{		
		if(!strstr(cSMS,pSysCfg->Phone))//是否为主站电话，不是的话直接返回
		{
			cmdTx("AT+CMGD=0,4\r","OK\r",1000,0);
			return;
		}
	}
#endif
	wStart1 = GetTextPosition(pStr,"+CMGL:");	
	if(wStart1 != 0xFFFF)
	{
		pStr	+= wStart1;
#if(FUN_SMS_EXT == YES)
		wStart1   = GetTextPosition(pStr,"\r\n");			//查找短信内容开始位置
		wStart1 += 2;
#elif(MUSER == MAR_HU_NAN)
		wStart1 = GetTextPosition(pStr,"cssdl");			//找短信内容
#else
		wStart1 = GetTextPosition(pStr,"wisdom");			//找短信内容
#endif
		if(wStart1 != 0xFFFF)
		{
			pStr+= wStart1;
			wStart2 = GetTextPosition(pStr,"\r\n");			//找到短信尾
			if(wStart2 != 0xFFFF)
			{
				pStr[wStart2] = 0;
#if (FUN_SMS_EXT == YES)
				//格式化短信报文，转换成16进制数据
				for(dwNo=0; dwNo<strlen(pStr); dwNo++)
				{
					if((pStr[dwNo] >='0' && pStr[dwNo] <='9')||(pStr[dwNo] >='A' && pStr[dwNo] <='F')||(pStr[dwNo] >='a' && pStr[dwNo] <='f'))
					{
						pStr[dwLen] = pStr[dwNo];
						dwLen++;
					}
				}
				pStr[dwLen] = '\0';
				if ((strlen(pStr)/2)>SMS_BUF_SIZE)
				{
					cmdTx("AT+CMGD=0,4\r","OK\r",1000,0);
					return;
				}
				//移交到规约缓冲区进行处理
				for(dwNo=0; dwNo<strlen(pStr)/2; dwNo++)
				{
					pModule->SmsRxBuf[pModule->wRxSmsWPtr] = (BYTE)(Asc2Hex((BYTE*)&pStr[2*dwNo],1)*16 + Asc2Hex((BYTE*)&pStr[2*dwNo+1],1));
					pModule->wRxSmsWPtr++;
				}
#elif (MUSER == MAR_HU_NAN)
				RemoteWeihuCheck(pStr,strlen(pStr));
#endif
			}
		}
	}
 	cmdTx("AT+CMGD=0,4\r","OK\r",1000,0);
}


/**************************************************************
 *	函 数 名 : mSMSWrite
 *	函数功能 : 短信数据写
 *	处理过程 : 取TModule中数据，AT命令发送出去
 *	备    注 : 
 *	作    者 : shw
 *	时    间 : 2014年10月14日
 *	返 回 值 : void
 *	参数说明 : void
**************************************************************/
void mSMSWrite(void)
{	
TSysCfg *pSysCfg=&gSysCfg; 
BYTE wNo=0,wLen=0;
char szSMS[300];

	pModule->bySMSTFlag = 0;
 	memset(szSMS,0,sizeof(szSMS));
	//接收规约缓冲区处理的结果，AT发送短信
	DF_sprintf(szSMS,"AT+CMGS=\"%s\"\r",pSysCfg->Phone);
	if(!cmdTx(szSMS,">",2000,3))
	{
		return;
	}
	pModule->SmsTxBuf[pModule->wTxSmsWPtr]	= 0x1A;
	pModule->SmsTxBuf[pModule->wTxSmsWPtr+1] = 0;
	cmdTx(pModule->SmsTxBuf,"CMGS:",15000,1);
	MySleep(3000);
	pModule->wTxSmsWPtr = pModule->wTxSmsRPtr = 0;
}

#if (FUN_SMS_EXT == YES)
/**************************************************************
 *	函 数 名 : smsRead
 *	函数功能 : 短信数据读
 *	处理过程 : 取短信缓冲区数据，存放到pBuf转交到规约
 *	备    注 : 
 *	作    者 : shw
 *	时    间 : 2014年10月14日
 *	返 回 值 : int
 *	参数说明 : HPARA,char,int
**************************************************************/
int smsRead(HPARA hPort,char *pBuf ,int nLen)
{//短信不用再进行处理，有的话就直接放到对应缓冲区就行，没有就不用管
int nLen2 = 0;
	
	if(pModule->wRxSmsWPtr>pModule->wRxSmsRPtr)
	{
		SM_P(MPV_MODULE);
		nLen2 = pModule->wRxSmsWPtr-pModule->wRxSmsRPtr;
		if (nLen2 > nLen)
		{			
			nLen2 = nLen;
		}				
		//有待读数据，复制到对应缓冲区
		memcpy(pBuf,&pModule->SmsRxBuf[pModule->wRxSmsRPtr],nLen2);
		pModule->wRxSmsRPtr +=nLen2;
		SM_V(MPV_MODULE);
	}	
	return nLen2;
}

/**************************************************************
 *	函 数 名 : smsWrite
 *	函数功能 : 短信数据写
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : shw
 *	时    间 : 2014年10月14日
 *	返 回 值 : int
 *	参数说明 : HPARA,char,int
**************************************************************/
int smsWrite(HPARA hPort,char *pBuf ,int nLen)
{
//在这里判断短信发的标志(TModule中增加)和 nLen长度，有的话就处理，没有就不处理
int nNo,nOffset=0;

	if(((pModule->wTxSmsWPtr < pModule->wTxSmsRPtr)&&pModule->bySMSTFlag)
		||(nLen == 0))
		return 0;	
	if(nLen>SMS_BUF_SIZE/2)
		return	nLen;
	SM_P(MPV_MODULE);	
	pModule->wTxSmsWPtr = 0;
	pModule->wTxSmsRPtr	= 0;
	for(nNo =0;nNo<nLen;nNo++)
	{
		pModule->SmsTxBuf[pModule->wTxSmsWPtr] = HexToASCII(pBuf[nNo],1);
		pModule->wTxSmsWPtr ++;
		pModule->SmsTxBuf[pModule->wTxSmsWPtr] = HexToASCII(pBuf[nNo],0);
		pModule->wTxSmsWPtr ++;
	}
	pModule->bySMSTFlag = 1;
	SM_V(MPV_MODULE);
	return nLen;		
}
#endif
#endif

void ResetSystem_CloseTCP(void)
{//本函数用于复位前，关闭TCP连接，调用本函数后，GPRS不再需要返回，故PV操作只有一个P操作
BYTE byI,byRc=0;
char szText[50];

	if(HIBYTE(Var.wModuleType) == MT_AT)
	{
		SM_P(MPV_MODULE);	
		for(byI=0;byI<pModule->byLinkNum;byI++)	
		{
			if(pModule->Links[byI].byLinkStatus == 1)
			{//已在线
				byRc	= 1;
//#if(FUNC_WIFI)
				if(IsWifiModule())
				{
					Entm2Command(1);
					DF_sprintf(szText,"AT+TCPDISB=off\r");
					cmdTx(szText,"ok",2000,0);
				}
				else
//#endif
				{
					DF_sprintf(szText,"AT$MYNETCLOSE=%d\r",byI);
					cmdTx(szText,"OK\r",2000,0);
				}
				MySleep(1000);
			}
		}
		//有方模块执行完AT$MYNETCLOSE=0操作后并没有实际关闭连接，需要等待一段时间，千万不要删除
		if(byRc)
			MySleep(2000);
		//关闭模块电源
//#if(FUNC_WIFI)
		if(IsWifiModule())
			cmdTx("AT+WIFI=down\r","ok",5000,0);
		else
//#endif
		cmdTx("AT$MYPOWEROFF\r","OK\r",10000,0);
		MySleep(5000);
	}		
}
