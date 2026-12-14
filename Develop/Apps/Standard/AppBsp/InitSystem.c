///////////////////////////////////////////////////////////////
//	文 件 名 :InitSystem.c
//	文件功能 :系统初始化
//	作    者 : jiangjy
//	创建时间 : 2015年3月24日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
zd 2015年8月29日 增加部分参数的增存  
zd 2015年8月29日 修改对3#485做维护口的判断 
zd 2015年9月29日 删除对异常复位的判断
zd 2015年9月29日 修改系统初始化时，部分数据初始化与否，及部分参数的默认
*//////////////////////////////////////////////////////////////
#include "Flats.h"
extern void InitFKCfg(void);
extern void InitGRPs(void);
extern void InitMPs(void);
extern void moduleDaemonInit(void);
extern void InitCSGTaskPara(void);
extern void InitCSGSysCfg(void);
extern void InitCSGTaskCfgs(void);
extern void WriteCSGSystem(void);
THisBuf *pHisBuf;
TSysCfg gSysCfg;
TSysCfgEx gSysCfgEx;

static void InitHisBuf(void)
{
DWORD dwHisbufSize=0;

	if(dwHisbufSize < sizeof(TSysDData))
		dwHisbufSize = sizeof(TSysDData);
	if(dwHisbufSize < sizeof(TSysMData))
		dwHisbufSize = sizeof(TSysMData);
	
	if(dwHisbufSize < sizeof(TMPHAutoDayData))
		dwHisbufSize = sizeof(TMPHAutoDayData);
	if(dwHisbufSize < sizeof(TMPHData))
		dwHisbufSize = sizeof(TMPHData);	
	if(dwHisbufSize < sizeof(TMPHDayData))
		dwHisbufSize = sizeof(TMPHDayData);	
	if(dwHisbufSize < sizeof(TMPHMonData))
		dwHisbufSize = sizeof(TMPHMonData);
	
#if(MAX_ZBMULTIMETER_NUM)
	if(dwHisbufSize < sizeof(TMPVIPHData))
		dwHisbufSize = sizeof(TMPVIPHData);
	if(dwHisbufSize < sizeof(TSingMPHData))
		dwHisbufSize = sizeof(TSingMPHData);
	if(dwHisbufSize < sizeof(TMPVIPHYCData))
		dwHisbufSize = sizeof(TMPVIPHYCData);
#endif
	if(dwHisbufSize < (sizeof(TGRPHData2)*MAX_GRP_NUM+4))
		dwHisbufSize = sizeof(TGRPHData2)*MAX_GRP_NUM+4;
	if(dwHisbufSize < (sizeof(TGRPDayData)*MAX_GRP_NUM+4))
		dwHisbufSize = sizeof(TGRPDayData)*MAX_GRP_NUM+4;
	if(dwHisbufSize < (sizeof(TGRPMonData)*MAX_GRP_NUM+4))
		dwHisbufSize = sizeof(TGRPMonData)*MAX_GRP_NUM+4;
	
	if (dwHisbufSize < (DWORD)((MAX_ZBMULTIMETER_NUM*sizeof(TMultMpLoadDataUnit)*4)+sizeof(WORD)*MAX_ZBMULTIMETER_NUM))
		dwHisbufSize = (DWORD)((MAX_ZBMULTIMETER_NUM*sizeof(TMultMpLoadDataUnit)*4)+sizeof(WORD)*MAX_ZBMULTIMETER_NUM);
	if (dwHisbufSize < (DWORD)(MAX_MP_NUM*sizeof(TSingMpLoadDataUnit)*4))
		dwHisbufSize = (DWORD)(MAX_MP_NUM*sizeof(TSingMpLoadDataUnit)*4);
	if(dwHisbufSize < 0x2000)
		dwHisbufSize = 0x2000;
	dwHisbufSize	+= sizeof(THisBuf);
	pHisBuf	= (THisBuf*)MemAlloc(dwHisbufSize,MMID_HIS);
}

#if(MJC_NULL != MTP_JC)	
void AddSDLT645ToPort(BYTE byPortNo)
{//需在增加完测量点InitMPs()之后调用
TPortCfg PC;
TSerialCfg *pSC=&PC.Cfg.SerialCfg;
TSysCfg *pCfg=&gSysCfg;
int i;

	memset(&PC,0,sizeof(TPortCfg));  
	SM_P(MPV_SYS);
	for(i=0;i<Var.wPortNum;++i)
	{
		if(!gpPort[i].bOpenFlag)
			continue;
		if( (gpPort[i].Cfg.dwID&0xFFFF0000) == MDW(MPT_SERIAL,byPortNo-1,0,0) )
		{//此通道有测量点，不加上行规约
			SM_V(MPV_SYS);
			return;
		}
	}
	SM_V(MPV_SYS);
	//无测量点加上行645
	PC.dwID			= MDW(MPT_SERIAL,byPortNo-1,0,0);
	PC.wDriverID	= MSYSGY_64507;
	pSC->dwBaud		= pCfg->PortSetCfg[byPortNo-1].dwPortRate;
	pSC->byCharSize = 8;
	pSC->dwFlags	|= 0x60;
	PT_AddPort(&PC);
}
#endif

#if(MD_CSG2015)
void AddCSG2015ToPort(BYTE byPortNo)
{//需在增加完测量点InitMPs()之后调用
TPortCfg PC;
TSerialCfg *pSC=&PC.Cfg.SerialCfg;
TSysCfg *pCfg=&gSysCfg;
int i;

	memset(&PC,0,sizeof(TPortCfg));  
	SM_P(MPV_SYS);
	for(i=0;i<Var.wPortNum;++i)
	{
		if(!gpPort[i].bOpenFlag)
			continue;
		if(gpPort[i].Cfg.dwID == MDW(MPT_SERIAL,byPortNo-1,0xF1,0))
		{//此通道已同样的上行规约
			//判断端口波特率是否需要发生变化
			gpPort[i].Cfg.Cfg.SerialCfg.dwBaud		= pCfg->PortSetCfg[byPortNo-1].dwPortRate;
			gpPort[i].Cfg.Cfg.SerialCfg.byCharSize  = (BYTE)((pCfg->PortSetCfg[byPortNo-1].byPortContrl&0x3)+5);
			if(pCfg->PortSetCfg[byPortNo-1].byPortContrl & BIT3)
			{//有校验
				if(pCfg->PortSetCfg[byPortNo-1].byPortContrl & BIT2)
					gpPort[i].Cfg.Cfg.SerialCfg.dwFlags	= 0x10;
				else
					gpPort[i].Cfg.Cfg.SerialCfg.dwFlags	= 0x20;
			}	
			else
				gpPort[i].Cfg.Cfg.SerialCfg.dwFlags	= 0;
			//停止位
			if(pCfg->PortSetCfg[byPortNo-1].byPortContrl & BIT5)
				gpPort[i].Cfg.Cfg.SerialCfg.dwFlags	|= BIT7;
			gpPort[i].fReset(&gpPort[i]);
			SM_V(MPV_SYS);
			return;
		}
	}
	SM_V(MPV_SYS);
	PC.dwID			= MDW(MPT_SERIAL,byPortNo-1,0xF1,0);
	PC.wDriverID	= MSYSGY_CSG2015;
	if(pCfg->PortSetCfg[byPortNo-1].byFunc == 1)
	{//485级联规约
		pSC->dwBaud		= pCfg->PortSetCfg[byPortNo-1].dwPortRate;
		pSC->byCharSize = (BYTE)((pCfg->PortSetCfg[byPortNo-1].byPortContrl&0x3)+5);
		if(pCfg->PortSetCfg[byPortNo-1].byPortContrl & BIT3)
		{//有校验
			if(pCfg->PortSetCfg[byPortNo-1].byPortContrl & BIT2)
				pSC->dwFlags	= 0x10;
			else
				pSC->dwFlags	= 0x20;
		}	
		//停止位
		if(pCfg->PortSetCfg[byPortNo-1].byPortContrl & BIT5)
			pSC->dwFlags	|= BIT7;
	}
	else
	{//测试通道
		pSC->dwBaud		= 9600;
		pSC->byCharSize = 8;
		pSC->dwFlags	= 0x60;
	}
	PT_AddPort(&PC);
}
#endif

void InitSysPorts(void)
{//端口配置见appbspcfg_DF6203.c、df6203cfg.h
TPortCfg PC;
TSerialCfg *pSC=&PC.Cfg.SerialCfg;
TEtherNetCfg *pENC=&PC.Cfg.NetCfg; 
TSysCfg *pSysCfg=&gSysCfg;

	//远红外接口
	memset(&PC,0,sizeof(TPortCfg));  
	PC.dwID = MDW(MPT_SERIAL,PORT_INFRARED,0,0);
	pSC->dwBaud		= SCIBAUD; //波特率
	pSC->byCharSize = 8;
	pSC->dwFlags	= SCI_FLAG;
	PC.dwID = MDW(MPT_SERIAL,PORT_INFRARED,2,0);
	PC.wDriverID	= MD_BASEUSER;
	PT_AddPort(&PC);
	//RS232维护口
	memset(&PC,0,sizeof(TPortCfg));  
	PC.dwID = MDW(MPT_SERIAL,PORT_232WEIHU,0,0);
	PC.wDriverID	= MSYSGY_WEIHU;
	pSC->dwBaud		= RS232_BAUD; //波特率
	pSC->byCharSize = 8;
	pSC->dwFlags	= SCI_FLAG;
	PT_AddPort(&PC);
	PC.dwID = MDW(MPT_SERIAL,PORT_232WEIHU,2,0);
	PC.wDriverID	= MD_BASEUSER;
	PT_AddPort(&PC);
	//载波端口
#if(MT_MODULE == MT_DF6203_JZQ)
	memset(&PC,0,sizeof(TPortCfg));  
	PC.dwID = MDW(MPT_SERIAL,PORT_ZB,1,0);
	PC.wDriverID	= MSYSGY_376_2;
	pSC->dwBaud		= 9600; //波特率
	pSC->byCharSize = 8;
	pSC->dwFlags	= 0x60;//偶校验
	PT_AddPort(&PC);
#endif
#if((MT_MODULE == MT_DF6203_FK)&&(MD_LPK101 == YES))
	memset(&PC,0,sizeof(TPortCfg));  
	PC.dwID = MDW(MPT_SERIAL,PORT_LPK,1,0);
	PC.wDriverID	= MSYSGY_LPK_101;
	pSC->dwBaud		= 9600; //波特率
	pSC->byCharSize = 8;
	pSC->dwFlags	= 0x40;//无校验
	PT_AddPort(&PC);
#endif
	//GPRS端口(加载维护和主规约)
	memset(&PC,0,sizeof(TPortCfg));  
	PC.dwID = MDW(MPT_SERIAL,MRF_PORT,0xFE,0);
	PC.wDriverID	= MSYSGY_WEIHU;
	pSC->dwBaud		= 115200; //波特率
	pSC->byCharSize = 8;
	pSC->dwFlags	= 0x40;
	PT_AddPort(&PC);
	PC.dwID = MDW(MPT_SERIAL,MRF_PORT,1,0);
	PC.wDriverID	= MD_BASEUSER;
 	PT_AddPort(&PC);
#if (FUN_SMS_EXT == YES)
	memset(&PC,0,sizeof(TPortCfg));    
	PC.dwID = MDW(MPT_SERIAL,MRF_SMS,1,0);
 	PC.wDriverID	= MD_BASEUSER;
	PT_AddPort(&PC);
#endif	

	//启动网络任务
	memset(&PC,0,sizeof(TPortCfg));  
	PC.dwID = MDW(MPT_ETHERNET,1,1,0);
	PC.wDriverID	= MD_BASEUSER;
	//最高子节（0客户模式，其他 服务器模式），次高子节（0x55-UDP方式，其他 TCP方式）
	pENC->dwMode	= MDW(pSysCfg->byNetMode,pSysCfg->byTCPUDPMode,0,0);
	pENC->dwSelfIP	= pSysCfg->dwNetLIP;
	pENC->dwSideIP	= pSysCfg->dwIP;
	pENC->dwGate	= pSysCfg->dwIP_Gate;
	pENC->dwMask	= pSysCfg->dwNetLMask;

	if(pSysCfg->byNetMode==0) //客户模式
	    pENC->dwPort	= pSysCfg->wPortNo;
	else
        pENC->dwPort	= pSysCfg->wLocalPort;
	PT_AddPort(&PC);

	//模块驱动初始化
	moduleDaemonInit();

	//485 1号端口配置
#if(MD_SK645)
	memset(&PC,0,sizeof(TPortCfg));
	PC.dwID = MDW(MPT_SERIAL,1,0xF0,0);
	PC.wDriverID	= MSYSGY_SKMETER485;
	pSC->dwBaud     = 2400;
	pSC->byCharSize = 8;
	pSC->dwFlags    = 0x60;
	PT_AddPort(&PC);
#endif
	//485端口上加载上行规约
#if(PORT_485WH && (PORT_485WH <= 3))
	memset(&PC,0,sizeof(TPortCfg)); 
	PC.dwID = MDW(MPT_SERIAL,PORT_485WH,0xFE,0);
	PC.wDriverID	= MD_BASEUSER;
	pSC->dwBaud		= PORT_485WH_BAUD;
	pSC->byCharSize = 8;
	pSC->dwFlags	|= 0x60;
	PT_AddPort(&PC);
//..加上这个要注意测试一下单板调试后的第三路485调试，进入整机后会不好用。慎用。
#if(MUSER == MAR_YI_TI_HUA)//广州一体化终端三路485做维护口
	PC.dwID = MDW(MPT_SERIAL,PORT_485WH,0xFD,0);
	PC.wDriverID	= MSYSGY_WEIHU;
	PT_AddPort(&PC);
#endif
#endif
}

static void CheckSysCfg(BOOL bParaOK)
{
TSysCfg *pCfg=&gSysCfg;

	if(!bParaOK)
	{//从铁电中更新通信参数

	}
	if(pCfg->APN[0] == 0)
		DF_sprintf(pCfg->APN,"CMNET");
	if(pCfg->dwNetLMask == 0)
		pCfg->dwNetLMask	= 0xFFFFFF00;
	reSetSIGPIPE();
	if (pCfg->byIPMode)
	{//自动设置IP方式
#if(MOS_LINUX)
		DWORD dwIP=0,dwMask=0;
		system("ifconfig eth0 up");
		MySleep(1000);
		//设置物理地址ZD11-18ZH
		SetIfAddr(dwIP,dwMask,0,1);
		MySleep(1000);
		system("udhcpc  -n -i eth0 -p /var/run/udhcpc.pid");
		MySleep(3000);
#endif
	}
	else if(pCfg->dwNetLIP)
	{//配置终端IP地址（手动设置IP方式）		
		SetIfAddr(pCfg->dwNetLIP, pCfg->dwNetLMask,pCfg->dwIP_Gate,0x07);
	}		
}

static void VersionCheck(void)
{
TSysCfg *pCfg=&gSysCfg;

	if(pCfg->dwOldVer != MVER_SOFTWARE)
	{
#if(MD_GB2008)
        DWORD Para[4];
		Para[0] = Var.dwRunTime*60;
		Para[1] = BIT1;
		Para[2] = pCfg->dwOldVer;
		Para[3] = MVER_SOFTWARE;
		WriteEvent( 1, ON, Para, 4 );		
#endif
#if(MT_MODULE == MT_DF6204)//配变
	#if(CSG_PROVINCE == _CGS_GUIZHOU_)
		//主动上报屏蔽字
		pCfg->AmlUpMask[0]	= 0xFF;
		pCfg->AmlUpMask[1]	= 0x0F;
		pCfg->AmlUpMask[2]	= 0x00;
		pCfg->AmlUpMask[3]	= 0x80;
		pCfg->AmlUpMask[4]	= 0x9F;
		pCfg->AmlUpMask[5]	= 0x00;
		pCfg->AmlUpMask[6]	= 0x2F;
		pCfg->AmlUpMask[7]	= 0x13;
		//告警判断屏蔽字
		pCfg->AmlMask[0]	= 0xFF;
		pCfg->AmlMask[1]	= 0x0F;
		pCfg->AmlMask[2]	= 0x00;
		pCfg->AmlMask[3]	= 0x80;
		pCfg->AmlMask[4]	= 0x9F;
		pCfg->AmlMask[5]	= 0x00;
		pCfg->AmlMask[6]	= 0x2F;
		pCfg->AmlMask[7]	= 0x13;
		//事件屏蔽字
		pCfg->EventMask[0]	= 0xFF;
		pCfg->EventMask[1]	= 0xFF;
		pCfg->EventMask[2]	= 0x1C;
	#endif
#elif(MT_MODULE == MT_DF6203_FK)//负控
#elif(MT_MODULE == MT_DF6203_JZQ)//集中器
	#if(CSG_PROVINCE == _CGS_GUIZHOU_)
		InitCSGTaskPara();
	#endif
#endif
		pCfg->dwOldVer = MVER_SOFTWARE;
		FreshPara(FLAG_SYS);
	}
}

static BOOL SysBaseCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;

	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 216)		//新程序使用
		return FALSE;

	pSysCfg->dwIP		= AR_RDW(hAR);		//主用IP
	pSysCfg->wPortNo	= AR_RW(hAR);
	pSysCfg->dwIP_Bak	= AR_RDW(hAR);		//备用IP
	pSysCfg->wPortNo_Bak= AR_RW(hAR);
	pSysCfg->dwIP_Bak2	= AR_RDW(hAR);		//备用IP
	pSysCfg->wPortNo_Bak2= AR_RW(hAR);
	AR_Read(hAR,pSysCfg->Phone,16);			//主站电话号码
	AR_Read(hAR,pSysCfg->PhoneBak,16);		//主站电话号码1
	AR_Read(hAR,pSysCfg->APN,16);			//APN
	AR_Read(hAR,pSysCfg->SMS,16);			//短信中心号码
	pSysCfg->dwIP_Proxy= AR_RDW(hAR);		//代理服务器IP（在能效采集器中当做行政区划码A1(,(A2/A3合用wCitiCode) A4用负控地址))
	pSysCfg->wPortNo_Proxy= AR_RW(hAR);	
	AR_Read(hAR,pSysCfg->LogUser,32);		//GPRS/CDMA登录用户名和密码
	AR_Read(hAR,pSysCfg->LogPswd,32);		//GPRS/CDMA登录密码
	pSysCfg->byMin_Tick= AR_RB(hAR);		//心跳间隔
	pSysCfg->wSecs_ReDialInterval= AR_RW(hAR);	//永久在线模式重拨间隔(秒)
	pSysCfg->byMaxReDialNum= AR_RB(hAR);	//日最大重拨次数
	pSysCfg->byTCPUDPMode= AR_RB(hAR);		//TCP/UDP模式
	pSysCfg->dwCityCode	= AR_RDW(hAR);		//城市区位码
	pSysCfg->dwFKAddr	= AR_RDW(hAR);		//终端地址
	pSysCfg->byVMode	= AR_RB(hAR);		//虚拟专网工作模式	
	pSysCfg->wLocalPort	= AR_RW(hAR);		//本地端口
	pSysCfg->dwNetLIP	= AR_RDW(hAR);		//网络本地IP
	pSysCfg->dwNetLMask	= AR_RDW(hAR);		//网络本地IPMask
	pSysCfg->dwIP_Gate	= AR_RDW(hAR);		//网络网关
	pSysCfg->byIPMode	= AR_RB(hAR);		//有线网络IP地址获取方式
	pSysCfg->byPSWDNo	= AR_RB(hAR);		//消息认证方案号
	pSysCfg->wPSWD		= AR_RW(hAR);		//密码认证方案参数
	pSysCfg->dwMaxMonFlow= AR_RDW(hAR);
	pSysCfg->byAnalogNum = AR_RB(hAR);	
	pSysCfg->byPulsNum	= AR_RB(hAR);	
	if(pSysCfg->byPulsNum > MAX_PULSE_INPUT)
		pSysCfg->byPulsNum = MAX_PULSE_INPUT;

	pSysCfg->dwAnalogValid = AR_RDW(hAR);
#if(MAX_PULSE_INPUT)	
	pSysCfg->dwPulseValid  = AR_RDW(hAR);	
#else
	AR_Skip(hAR,4);
#endif
	pSysCfg->dwLcdPass	= AR_RDW(hAR);	
	pSysCfg->byFlag_YXType = (BYTE)AR_RDW(hAR);	//遥信类型标志
	pSysCfg->dwOldVer	= AR_RDW(hAR);	
	pSysCfg->dwMAC		= AR_RDW(hAR);		//网卡物理地址低4字节
	pSysCfg->wMACEx		= AR_RW(hAR);		//网卡物理地址高2字节
	return TRUE;
}

static BOOL AnalogCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;
	
	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 3)		//新程序使用
		return FALSE;
	for(byI=0;(byI<MAX_ANALOG_NUM)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->AnalogCfg[byI].byYCType	= AR_RB(hAR);
		pSysCfg->AnalogCfg[byI].wMPNo		= AR_RW(hAR);
	}
	return TRUE;
}

static BOOL PulseCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
#if(MAX_PULSE_INPUT)
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;
	
	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 5)		
		return FALSE;
	for(byI=0;(byI<MAX_PULSE_INPUT)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->PulsCfg[byI].byDDType	= AR_RB(hAR);
		pSysCfg->PulsCfg[byI].wConst	= AR_RW(hAR);
		pSysCfg->PulsCfg[byI].wMPNo		= AR_RW(hAR);
	}
#endif
	return TRUE;	
}

static BOOL DwnPortCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;
	
	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 7)		
		return FALSE;
	for(byI=0;(byI<MAX_DWONPORT_NUM)&&(byI<pDH->wNum);byI++)
	{
		pSysCfg->PortSetCfg[byI].byFunc			= AR_RB(hAR);
		pSysCfg->PortSetCfg[byI].byPortContrl	= AR_RB(hAR);
		pSysCfg->PortSetCfg[byI].byPortNo		= AR_RB(hAR);
		pSysCfg->PortSetCfg[byI].dwPortRate		= AR_RDW(hAR);
	}
	return TRUE;	
}

static BOOL SysExCfgRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
	
	if( pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 10)		
		return FALSE;
	pSysCfg->byFrzDelay	= AR_RB(hAR);
	pSysCfg->byDFrzSel	= AR_RB(hAR);
	pSysCfg->byDFrzOffset = AR_RB(hAR);
	pSysCfg->byMFrzOffset = AR_RB(hAR);
	
	AR_Skip(hAR,6);
	return TRUE;	
}
static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return SysBaseCfgRead(hAR,hPara,hDH);			//基本通信信息读
	case 2: return AnalogCfgRead(hAR,hPara,hDH);
	case 3: return PulseCfgRead(hAR,hPara,hDH);
	case 4: return DwnPortCfgRead(hAR,hPara,hDH);
	case 5: return SysExCfgRead(hAR,hPara,hDH);
	}
	return TRUE;
}

static BOOL SysBaseCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
	
	AR_WW(hAR,216);
	AR_WDW(hAR,pSysCfg->dwIP);				//主用IP
	AR_WW(hAR,pSysCfg->wPortNo);
	AR_WDW(hAR,pSysCfg->dwIP_Bak);			//备用IP
	AR_WW(hAR,pSysCfg->wPortNo_Bak);
	AR_WDW(hAR,pSysCfg->dwIP_Bak2);			//备用IP
	AR_WW(hAR,pSysCfg->wPortNo_Bak2);
	AR_Write(hAR,pSysCfg->Phone,16);		//主站电话号码
	AR_Write(hAR,pSysCfg->PhoneBak,16);		//主站电话号码1
	AR_Write(hAR,pSysCfg->APN,16);			//APN
	AR_Write(hAR,pSysCfg->SMS,16);			//短信中心号码
	AR_WDW(hAR,pSysCfg->dwIP_Proxy);		//代理服务器IP（在能效采集器中当做行政区划码A1(,(A2/A3合用wCitiCode) A4用负控地址))
	AR_WW(hAR,pSysCfg->wPortNo_Proxy);	
	AR_Write(hAR,pSysCfg->LogUser,32);		//GPRS/CDMA登录用户名和密码
	AR_Write(hAR,pSysCfg->LogPswd,32);		//GPRS/CDMA登录密码
	AR_WB(hAR,pSysCfg->byMin_Tick);			//心跳间隔
	AR_WW(hAR,pSysCfg->wSecs_ReDialInterval);//永久在线模式重拨间隔(秒)
	AR_WB(hAR,pSysCfg->byMaxReDialNum);		//日最大重拨次数
	AR_WB(hAR,pSysCfg->byTCPUDPMode);		//TCP/UDP模式
	AR_WDW(hAR,pSysCfg->dwCityCode);			//城市区位码
	AR_WDW(hAR,pSysCfg->dwFKAddr);			//终端地址
	AR_WB(hAR,pSysCfg->byVMode);			//虚拟专网工作模式	
	AR_WW(hAR,pSysCfg->wLocalPort);			//本地端口
	AR_WDW(hAR,pSysCfg->dwNetLIP);			//网络本地IP
	AR_WDW(hAR,pSysCfg->dwNetLMask);		//网络本地IPMask
	AR_WDW(hAR,pSysCfg->dwIP_Gate);			//网络网关
	AR_WB(hAR,pSysCfg->byIPMode);			//有线网络IP地址获取方式
	AR_WB(hAR,pSysCfg->byPSWDNo);			//消息认证方案号
	AR_WW(hAR,pSysCfg->wPSWD);				//密码认证方案参数
	AR_WDW(hAR,pSysCfg->dwMaxMonFlow);
	AR_WB(hAR,pSysCfg->byAnalogNum);	
	AR_WB(hAR,pSysCfg->byPulsNum);	
	AR_WDW(hAR,pSysCfg->dwAnalogValid);	
#if(MAX_PULSE_INPUT)	
	AR_WDW(hAR,pSysCfg->dwPulseValid);	
#else
	AR_WDW(hAR,0);	
#endif
	AR_WDW(hAR,pSysCfg->dwLcdPass);	
	AR_WDW(hAR,pSysCfg->byFlag_YXType);		//遥信类型标志
	AR_WDW(hAR,pSysCfg->dwOldVer);	
	
	AR_WDW(hAR,pSysCfg->dwMAC);						//网卡物理地址低4字节
	AR_WW(hAR,pSysCfg->wMACEx);						//网卡物理地址高2字节
	return TRUE;
}

static BOOL AnalogCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;

	AR_WW(hAR,3);
	for(byI=0;(byI<MAX_ANALOG_NUM);byI++)
	{
		AR_WB(hAR,pSysCfg->AnalogCfg[byI].byYCType);
		AR_WW(hAR,pSysCfg->AnalogCfg[byI].wMPNo);
	}
	return TRUE;
}

static BOOL PulseCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
#if(MAX_PULSE_INPUT)
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;
	
	AR_WW(hAR,5);
	for(byI=0;(byI<MAX_PULSE_INPUT);byI++)
	{
		AR_WB(hAR,pSysCfg->PulsCfg[byI].byDDType);
		AR_WW(hAR,pSysCfg->PulsCfg[byI].wConst);
		AR_WW(hAR,pSysCfg->PulsCfg[byI].wMPNo);
	}
#endif
	return TRUE;	
}

static BOOL DwnPortCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;
	
	AR_WW(hAR,7);
	for(byI=0;(byI<MAX_DWONPORT_NUM);byI++)
	{
		AR_WB(hAR,pSysCfg->PortSetCfg[byI].byFunc);
		AR_WB(hAR,pSysCfg->PortSetCfg[byI].byPortContrl);
		AR_WB(hAR,pSysCfg->PortSetCfg[byI].byPortNo);
		AR_WDW(hAR,pSysCfg->PortSetCfg[byI].dwPortRate);
	}
	return TRUE;	
}

static BOOL SysExCfgWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TSysCfg *pSysCfg=&gSysCfg;
BYTE Res[10]={0};	

	AR_WW(hAR,10);
	AR_WB(hAR,pSysCfg->byFrzDelay);
	AR_WB(hAR,pSysCfg->byDFrzSel);
	AR_WB(hAR,pSysCfg->byDFrzOffset);//
	AR_WB(hAR,pSysCfg->byMFrzOffset);//
	AR_Write(hAR,Res,6);
	return TRUE;	
}
static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	switch(pDH->byType)
	{
	case 1: return SysBaseCfgWrite(hAR,hPara,hDH);			//基本信息
	case 2: return AnalogCfgWrite(hAR,hPara,hDH);			//模拟量配置
	case 3: return PulseCfgWrite(hAR,hPara,hDH);			//脉冲配置
	case 4: return DwnPortCfgWrite(hAR,hPara,hDH);			//下行端口配置写
	case 5: return SysExCfgWrite(hAR,hPara,hDH);			//扩充配置写
	}
	return TRUE;
}

static BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	switch(pDH->byType)
	{
	case 1: //基本通信参数
		pDH->wNum		= 1;
		return TRUE;
	case 2: //模拟量配置
		pDH->wNum		= MAX_ANALOG_NUM;
		return TRUE;
	case 3: //脉冲配置
		pDH->wNum		= MAX_PULSE_INPUT;
		return TRUE;
	case 4: //下行端口配置
		pDH->wNum		= MAX_DWONPORT_NUM;
		return TRUE;
	case 5: //扩充配置
		pDH->wNum		= 1;
		return TRUE;
	default:
		pDH->wNum = 0;
		return TRUE;
	}
}

void WriteBaseCfg(void)
{
TParaWrite PW;

	PW.ipszFileName = "/PARA/SYSCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);

	PW.ipszFileName = "/PARABAK/SYSCFG.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULLP;
	ParaWrite(&PW);
	//向铁电中更新通信参数
	//.
}

static void InitBaseCfg(void)
{
TSysCfg *pCfg=&gSysCfg;
TParaRead PR;
BOOL bRc=FALSE;
DWORD dwNowTM;

	//告警初始化
	InitAlm();
	memset(pCfg,0,sizeof(TSysCfg));	
	PR.ipszFileName = "SYSCFG.DAT";
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULLP;
	bRc	= ParaRead(&PR);
	//系统端口初始化
#if(!__WORKSHOP_DEBUG__)
	CheckSysCfg(bRc);
	InitSysPorts();
#endif
	//负控集中器配置
#if(MD_CSG2015)
	//南网专用配置参数
	InitCSGSysCfg();
	//任务配置参数
	InitCSGTaskCfgs();
#elif(MD_GB2008)
	//国网专用配置参数
	InitGDWSysCfg();
#endif	
	//初始化测量点配置
	InitMPs();
	//初始化总加组配置参数
	InitGRPs();
	//版本变更记录
	VersionCheck();
	if((Var.OldRunTime.dwTime != gpSysData->dwStopTime)
		&&(gpSysData->dwStopTime!=0)
		)
	{//发生了异常复位
#if(MD_CSG2015)
		dwNowTM = indw(MREG_Y2KSECS);
		if((dwNowTM > Var.OldRunTime.dwTime)&&((dwNowTM-Var.OldRunTime.dwTime)>30))
		{
			pRI->byACDCFlag			= 0xA5;
			gpSysData->dwStopTime	= Var.OldRunTime.dwTime;
			//停电事件
			mpCSGWriteAlmARD2(0,0x33,gpSysData->dwStopTime,1);
		}
#endif
	}
}

void InitSystem(void)
{
#if(MD_CSG2015)	
TSysCfg *pSysCfg=&gSysCfg;
BYTE byI;
#endif

	InitHisBuf();
	//系统基本数据
	InitSysData();
	//负控集中器基本配置
	InitBaseCfg();
	//带交采终端缺省2口上加入645从站规约
#if(MJC_NULL != MTP_JC)	
	InitJCCfg();
#elif(MD_CSG2015)
	{
		TMetCfg Cfg;
		TMP *pMP;
		WORD wMPNo=MP_STARTNO;		
		if (0xFFFF == GetJCMPNo())
		{//已有交采
			memset(&Cfg,0,sizeof(TMetCfg));
			Cfg.wNo		=	GetMetIdleNo(wMPNo);	
			Cfg.wDrvID	= 0; //zhj 2014.6.6
			Cfg.byDrvInd = 10; //zhj 2014.6.6
			Cfg.byUserType = 0x60;//sj 2011.8.16
			Cfg.byBits_Int = 6;
			Cfg.byBits_Dec = 2;
			Cfg.byFvNum = 4;
			Cfg.dwBaud = 2400;
			Cfg.byDrvInd = 0x0B;//其他规约
			Cfg.byBits_Int = 0x30;//其他
			pMP	= pGetMP(wMPNo);
			pMP->Cfg.Met.wNo	= Cfg.wNo;	
			pMP->byValid	= 1;
			sys_AddMP(wMPNo,MP_SAMPLE,&Cfg);
		}
	}
#endif
#if(!__WORKSHOP_DEBUG__)
#if(MJC_NULL != MTP_JC)	
  #if(MD_CSG2015)
	for(byI=0;byI<MAX_DWONPORT_NUM;byI++)
	{//判断是否是645被抄规约
		if(pSysCfg->PortSetCfg[byI].byFunc == 2)
			AddSDLT645ToPort((BYTE)(byI+1));

	}
  #else		
	AddSDLT645ToPort(3);
  #endif
#endif
#if(MD_CSG2015)
	for(byI=0;byI<MAX_DWONPORT_NUM;byI++)
	{
		if((pSysCfg->PortSetCfg[byI].byFunc == 1)
			||(pSysCfg->PortSetCfg[byI].byFunc == 3))
			AddCSG2015ToPort((BYTE)(byI+1));
	}
#endif
#endif
}

void InitSysParas(BYTE byType)
{//初始化系统参数
TSysCfg *pCfg=&gSysCfg;
DWORD dwMac=pCfg->dwMAC;
WORD wMaxEx=pCfg->wMACEx;

	if(byType)	
	{//除通信参数外的所有参数
		pCfg->dwMaxMonFlow	= 0;					//最大月通信流量	
		pCfg->byAnalogNum	= 0;					//模拟量配置路数
		memset(pCfg->AnalogCfg,0,sizeof(pCfg->AnalogCfg));
		pCfg->dwAnalogValid	= 0;	
		pCfg->byPulsNum		= 0;					//脉冲配置路数
#if(MAX_PULSE_INPUT)		
		memset(pCfg->PulsCfg,0,sizeof(pCfg->PulsCfg));
		pCfg->dwPulseValid	= 0;		
#endif
		memset(pCfg->PortSetCfg,0,sizeof(pCfg->PortSetCfg));
		pCfg->dwLcdPass		= 0;
//南网扩充				
#if(MD_CSG2015)
		memset(pCfg->AmlUpMask,0,sizeof(pCfg->AmlUpMask));
		memset(pCfg->AmlMask,0,sizeof(pCfg->AmlMask));
		memset(pCfg->EventMask,0,sizeof(pCfg->EventMask));
		//默认事件/告警
#if(MT_MODULE == MT_DF6204)//配变
	#if(MUSER == MAR_GUI_ZHOU)
		//主动上报屏蔽字
		pCfg->AmlUpMask[0]	= 0xFF;
		pCfg->AmlUpMask[1]	= 0x0F;
		pCfg->AmlUpMask[2]	= 0x00;
		pCfg->AmlUpMask[3]	= 0x80;
		pCfg->AmlUpMask[4]	= 0x9F;
		pCfg->AmlUpMask[5]	= 0x00;
		pCfg->AmlUpMask[6]	= 0x2F;
		pCfg->AmlUpMask[7]	= 0x13;
		//告警判断屏蔽字
		pCfg->AmlMask[0]	= 0xFF;
		pCfg->AmlMask[1]	= 0x0F;
		pCfg->AmlMask[2]	= 0x00;
		pCfg->AmlMask[3]	= 0x80;
		pCfg->AmlMask[4]	= 0x9F;
		pCfg->AmlMask[5]	= 0x00;
		pCfg->AmlMask[6]	= 0x2F;
		pCfg->AmlMask[7]	= 0x13;
		//事件屏蔽字
		pCfg->EventMask[0]	= 0xFF;
		pCfg->EventMask[1]	= 0xFF;
		pCfg->EventMask[2]	= 0x1C;
	#elif(MUSER == MAR_YI_TI_HUA)
		pCfg->AmlMask[6]	= 0x0C;//停上电告警
		pCfg->AmlUpMask[6]	= 0x0C;//停上电告警
		pCfg->EventMask[1]	= 0x02;//停上电事件记录
		pCfg->byMin_Tick    = 0x05;//心跳周期5分钟
	#endif
#elif(MT_MODULE == MT_DF6203_FK)//负控
#elif(MT_MODULE == MT_DF6203_JZQ)//集中器
		pCfg->byHreatTPFlag = 0;								//出厂默认关闭心跳帧时标
		pCfg->dwCommDelaySec = 30;								//通道通信时间超时阈值默认30秒
		pCfg->byFDJSValid = 0;
		pCfg->byFDJSNum = 20;
		pCfg->byFDBroadInterval = 20;
		pCfg->byFDJSInterval = 4;
		pCfg->dwFDJSStartTime = 0;
		pCfg->dwFDJSEndTime = 0;
		//主动上报屏蔽字
		pCfg->AmlUpMask[6]	= 0x0C;//停上电
		pCfg->AmlUpMask[7]	= 0x38;//电能表拉合闸失败、抄表失败、时钟异常
		//告警判断屏蔽字
		pCfg->AmlMask[6]	= 0x0C;
		pCfg->AmlMask[7]	= 0x38;
#endif
		pCfg->byUp_Min		= 0;					//过载判断时间
		pCfg->byUpRecv_Min	= 0;					//过载恢复判断时间
		pCfg->byDwn_Min		= 0;					//失压失流判断时间
		pCfg->byDwnRecv_Min	= 0;					//失压失流恢复判断时间
		pCfg->byVErrSeq_Min	= 0;					//电压逆相序判断时间
		pCfg->byVErrSeqRecv_Min = 0;				//电压逆相序恢复判断时间
		pCfg->byRevPolar_Min= 0;					//电流反极性判断时间
		pCfg->byRevPolarRecv_Min = 0;				//电流反极性恢复判断时间
		pCfg->byTimeErr_Min	= 0;					//电表时钟异常阀值
		pCfg->byFlyErr		= 0;					//电能表飞走阀值(缺省为10倍)
		pCfg->wDD_MetStop	= 0;					//电表停走阀值(0.1KWh)
		pCfg->dwAlmDD;								//剩余金额不足阀值
		memset(pCfg->CJCfg,0,sizeof(pCfg->CJCfg));
		
		//采集表参数配置表
		memset(pCfg->MeterCJCfg,0,sizeof(pCfg->MeterCJCfg));
		//运算量配置
		pCfg->byCalNum		= 0;					//运算量个数
		pCfg->dwCalValid	= 0;					//运算量有效标识
		memset(pCfg->CalCfgs,0,sizeof(pCfg->CalCfgs));
		//差动配置
		pCfg->byDiffNum		= 0;					//差动量个数
		pCfg->dwDiffValid	= 0;					//差动量有效标识
		memset(pCfg->DiffCfgs,0,sizeof(pCfg->DiffCfgs));

		pCfg->byMaxReDialNum  = 0;        //..zsm 20160520 为了升级前的值为3 每日最多重播3次，不符合实际要求，因此升级后如果做初始化这里初始化为0 ，以后实际应用中再修改
	#if(MAX_YK_NUM)
		pCfg->wMins_YKTime = 5;							//遥控拉闸时间（单位：分钟 0代表遥控后不自动合闸，否则代表延时本时间后自动合闸）
		pCfg->wMins_YKAlm  = 5;							//拉闸命令告警时间
	#endif
		pCfg->byVipNum = 0;
		memset(pCfg->awVipDev,0xFFFF,sizeof(pCfg->awVipDev));
#endif
	}
	else
		memset(pCfg,0,sizeof(TSysCfg));
	pCfg->dwMAC		= dwMac;
	pCfg->wMACEx	= wMaxEx;
	WriteBaseCfg();
#if(MD_CSG2015)
	WriteCSGSystem();		
	InitCSGTaskPara();
#endif
}

