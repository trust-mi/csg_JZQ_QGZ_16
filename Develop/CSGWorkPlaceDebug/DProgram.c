///////////////////////////////////////////////////////////////
//	文 件 名 : DProgram.c
//	文件功能 : 车间调试程序
//	作    者 : 游博杰
//	创建时间 : 2015年8月17日
//	项目名称 ：南网项目
//	操作系统 : 
//	备    注 :
//	历史记录 : 版本1.0.0
//  V1.4 zd 增加wifi模块检测，wifi模块时默认参数为主站ip：192.168.1.10 用户名：TEST_WIFI 密码：12345678;
//			测量点1~3规约类型下标默认为11（液晶显示为其他）；修改载波规约号为1（07规约）
//  V1.5 zd 修复设备选择错误时，重新在选择时，先删除之前的参数
///////////////////////////////////////////////////////////////
#include "WDebug.h"
#if(__WORKSHOP_DEBUG__)
extern void UpdateScreen(void);
extern void ShowInitInfo( char *szShow );
extern BOOL GetMiddleStr(char* szString, const char* szStart, char* szEnd, char* szResult);
TWorkShopDebugS sgWSD = {0};
TTLEDebug sTle = {0};
extern BOOL bPFreshed;
extern DWORD dwBT;
 char* szResultsF[]    ={
	"发送不通!",						//0
	"接收不通!",						//1
	"收发不通!",						//2
	"检测中!",							//3
	"失败!",
	"完成!"
};
char* szTerType[] = {
	  "负控 %s",
	  "集中器 %s",
	  "配变 %s",
	  "4G模块 %s",
 };
 char* szResultStrings[] = {
	"485_1:%s",						//0
	"485_2:%s",						//1
	"485_3:%s",						//2
	"RS232串口:%s",					//3
	"红外:%s",						//4	
	"载波:%s",						//5
	"GPRS/WIFI:%s",					//6
	"网络:%s",						//7
	"遥信:%d%d%d%d%d%d",			//8
	"交采:U:%d%d%d A:%d%d%d",		//9
	"时钟电池:%s",					//10
	"掉电电池:%s",					//11
	"USB:%s",						//12
	"eeprom:%s"						//13
};
#define MINSIGNAL		17			//最小信号强度
char* szTleResult[] = {
	"检测SIM卡:%s",					//0
	"检测 信号:%s",					//1
	"检测 注册:%s",					//2
	"注册 网络:%s",					//3
	"非%s案4G模块",					//4
	"检测 结果:%s"					//5
};
char *szTleResultType[] = {
	"...",							//0
	"OK",							//1
	"2G GSM",						//2
	"3G WCDMA",						//3
	"4G LTE",						//4
	"非本方案4G模块 FALE",			//5
	"FALE",							//6
	"合格!!",						//7
	"不合格!!"						//8
};


static _TShowQ _theShowQ;
extern void SysDogInit(void);
extern BYTE ReadKeyVal(void);
extern void InitSystem(void);
static void InitDebugWin(void);
static void KeyDebug(void);
static void InitShowQ(void);
extern void modulePowerCtrl(DWORD dwFlag);
static void InitTleDebugWin(void);
void GPRSON(void)
{
	gpioSet(MODULE_RELOAD,ON);
	modulePowerCtrl(ON);
	//开机
	gpioSet(MODULE_ON,0);
	MySleep(1000);
	gpioSet(MODULE_ON,1);
}
extern void Net_Task_Init(void);
void Para_Init(void)
{
	TSysCfg *pSysCfg=&gSysCfg;
#define GPRS_MAPN	"CMNET"	//移动APN
	TMP *pMP;
	UMPCfg Cfg;
	WORD wAddrEx;
	DWORD dwAddr;
	BYTE i=0;

	memset(pSysCfg,0,sizeof(TSysCfg));//参数全部清0
	pSysCfg->byMin_Tick	  = 5;			//心跳周期:%d分钟",
	pSysCfg->MediumType[0] = 0x02;		//GPRS
	pSysCfg->wPortNo  = 6208;			//端口:%d
	pSysCfg->dwIP  = MDW(218,201,129,20);// IP 010.130.116.135  218.56.32.11 DA38200B
	pSysCfg->dwNetLIP = MDW(172,20,56,199);
	pSysCfg->dwNetLMask=MDW(255,255,255,0);
	memcpy(pSysCfg->APN,GPRS_MAPN,16);
	memcpy(pSysCfg->LogUser,"card",32); //wbw
	memcpy(pSysCfg->LogPswd,"card",32); //wbw
	

	memset(&Cfg,0,sizeof(UMPCfg)); //2014.07.18 交采固化
	//表地址
	dwAddr=MDW(0x00,0x00,0x00,0x00);
	wAddrEx=MW(0x00,0x00);
	Cfg.Met.byUserType = 0x31;
	Cfg.Met.dwBaud	= 9600;	
	Cfg.Met.wDrvID	= 0; //zhj 2014.6.6
	Cfg.Met.byDrvInd= 10; //zhj 2014.6.6
	Cfg.Met.wAddrEx	= wAddrEx;
	Cfg.Met.dwAddr	= dwAddr;
	Cfg.Met.dwFlags = 0x60;
	Cfg.Met.byPortNo= 0;
	Cfg.Met.byFvNum	= 4;
	Cfg.Met.byBits_Dec = 2;
	Cfg.Met.byBits_Int = 6;
	Cfg.Met.byCharSize = 8;
	pMP	= pGetMP((WORD)0);
	pMP->byType=MP_SAMPLE;
	pMP->byValid=1;
	memcpy(&pMP->Cfg,&Cfg,sizeof(TMetCfg));
	memset(&Cfg,0,sizeof(UMPCfg)); 
	//表地址
	dwAddr=MDW(0x11,0x11,0x11,0x11);
	wAddrEx=MW(0x11,0x11);
	Cfg.Met.byUserType = 0x31;
	Cfg.Met.wDrvID	= MSYSGY_WEIHU;
	Cfg.Met.byDrvInd= 11;//其他规约
	Cfg.Met.dwBaud	= 9600;	
	Cfg.Met.wAddrEx	= wAddrEx;
	Cfg.Met.dwAddr	= dwAddr;
	Cfg.Met.dwFlags = 0x60;
	Cfg.Met.byPortNo= 1;
	Cfg.Met.byFvNum	= 4;
	Cfg.Met.byBits_Dec = 2;
	Cfg.Met.byBits_Int = 6;
	Cfg.Met.byCharSize = 8;
	Cfg.Met.byRunOrStop = 1;
	pMP	= pGetMP((WORD)1);
	pMP->byType=MP_METER;
	pMP->byValid=1;
	memcpy(&pMP->Cfg,&Cfg,sizeof(TMetCfg));
	memset(&Cfg,0,sizeof(UMPCfg));
	//表地址
	dwAddr=MDW(0x22,0x22,0x22,0x22);
	wAddrEx=MW(0x22,0x22);
	Cfg.Met.byUserType = 0x31;
	Cfg.Met.wDrvID	= MSYSGY_WEIHU ;
	Cfg.Met.byDrvInd= 11;//其他规约
	Cfg.Met.dwBaud	= 9600;	
	Cfg.Met.wAddrEx	= wAddrEx;
	Cfg.Met.dwAddr	= dwAddr;
	Cfg.Met.dwFlags = 0x60;
	Cfg.Met.byPortNo= 2;
	Cfg.Met.byFvNum	= 4;
	Cfg.Met.byBits_Dec = 2;
	Cfg.Met.byCharSize = 8;
	Cfg.Met.byBits_Int = 6;
	Cfg.Met.byRunOrStop = 1;
	pMP	= pGetMP((WORD)2);
	pMP->byType=MP_METER;
	pMP->byValid=1;
	memcpy(&pMP->Cfg,&Cfg,sizeof(TMetCfg));
	memset(&Cfg,0,sizeof(UMPCfg)); 

	dwAddr=MDW(0x33,0x33,0x33,0x33);
	wAddrEx=MW(0x33,0x33);
	Cfg.Met.byUserType = 0x31;
	Cfg.Met.wDrvID	= MSYSGY_WEIHU;
	Cfg.Met.byDrvInd= 11;//其他规约
	Cfg.Met.dwBaud	= 9600;
	Cfg.Met.dwFlags = 0x60;
	Cfg.Met.wAddrEx	= wAddrEx;
	Cfg.Met.dwAddr	= dwAddr;
	Cfg.Met.byPortNo= 3;
	Cfg.Met.byFvNum	= 4;
	Cfg.Met.byBits_Dec = 2;
	Cfg.Met.byCharSize = 8;
	Cfg.Met.byBits_Int = 6;
	Cfg.Met.byRunOrStop = 1;
	pMP	= pGetMP((WORD)3);
	pMP->byType=MP_METER;
	pMP->byValid=1;
	memcpy(&pMP->Cfg,&Cfg,sizeof(TMetCfg));
	memset(&Cfg,0,sizeof(UMPCfg)); 
	if(sgWSD.terType == _CON_T)
	{
		for (i=0;i<3;i++)
		{
			memset(&Cfg,0,sizeof(UMPCfg));
			//表地址
			dwAddr=MDW(0,0,0x22+i*0x11,0x22+i*0x11);
			wAddrEx=0;
			Cfg.Met.byUserType = 0x31;
			Cfg.Met.wDrvID	= 28;
			Cfg.Met.byDrvInd= 1;
			Cfg.Met.dwBaud	= 9600;	
			Cfg.Met.dwFlags = 0x60;
			Cfg.Met.wAddrEx	= wAddrEx;
			Cfg.Met.dwAddr	= dwAddr;
			Cfg.Met.byPortNo= 4;
			Cfg.Met.wNo	= 5+i;
			Cfg.Met.byFvNum	= 4;
			Cfg.Met.byBits_Dec = 2;
			Cfg.Met.byBits_Int = 6;
			Cfg.Met.byCharSize = 8;
			Cfg.Met.byRunOrStop = 1;
			pMP	= pGetMP((WORD)(5+i));
			pMP->byType=MP_METER;
			pMP->byValid=1;
			memcpy(&pMP->Cfg,&Cfg,sizeof(TMetCfg));
			memset(&Cfg,0,sizeof(UMPCfg)); 
		}
	}
	else
	{
		for (i=0;i<3;i++)
		{
			pMP = pGetMP(5+i);
			if(NULLP == pMP)
				continue;
			if(pMP->byValid == 0)
				continue;
			sys_DelMP(5+i);
		}
	}
	FreshPara(FLAG_MP);
	WriteMPCfgs();
	FreshPara(FLAG_SYS);
	WriteCSGSystem();
	WriteBaseCfg();
#if(MOS_LINUX)
	sync();
#endif
}
void InitAll(void)
{//所有项目初始化

	SysDogInit();
#if(TLE_TEST)
	#if(MTP_LCD)
	InitFlat_Lcd();
	InitTleDebugWin();
	#endif
	TLEInit();
#else
	Net_Task_Init();
	InitSystem();
	#if(MTP_LCD)
	InitFlat_Lcd();
	InitDebugWin();
	#endif
	Para_Init();
	TaskInit();
#endif
}
extern const char *list_mon[] ;
extern int getMonth(char *str_mon);

void ShowInfo( BYTE byColumn, char *pdisplay )
{
	char nn[20];
	BYTE byLen2;
	if(NULL == pdisplay)
		return;
	memset(nn,' ',19);
	nn[19]	= 0;
	byLen2	= strlen(pdisplay);
	if(byLen2>19)
		byLen2	= 19;
	memcpy(nn,pdisplay,byLen2);
	TxtOutEx(byColumn,PS_WIN_CENT, nn, FONT16);
	UpdateScreen();
}
void ShowDebugProc(const char * cmd)
{
BYTE byCmd[0x100] = {0};

#if(TLE_TEST)
	if(sgWSD.terType > _TLE_T)
#else
	if(sgWSD.terType > _PB_T)
#endif
	{
		return;
	}
	DF_sprintf(byCmd,szTerType[sgWSD.terType],cmd);
	ShowInitInfo(byCmd);
}
void FramDebug(void)
{
DWORD dwI;
#if(!MOS_MSVC)
char Cmd[100];
DWORD dwTmp,dwTmp2;
#endif
	for(dwI=0;dwI<500000;dwI++);//Eeprom 操作前的延时
#if(!MOS_MSVC)
	dwTmp	= 0x5555AAAA;
	dwTmp2	= 0;
	eepromWrite(EEPROM_DEBUGTEST+32,(BYTE*)&dwTmp,4);	
	eepromRead(EEPROM_DEBUGTEST+32,4,(BYTE*)(&dwTmp2));
	
	MySleep(1000);
	if(dwTmp != dwTmp2)	
	{
		sgWSD.dwDebugTimes = ~sgWSD.dwDebugTimes;
		sgWSD.DRc[INDFRAM].eProc = _FAIL_T;
		return;
	}
	sgWSD.DRc[8].eProc = _FINISH_T;
	eepromRead(EEPROM_DEBUGTEST,4,(BYTE*)&sgWSD.dwDebugTimes);
	if(sgWSD.dwDebugTimes > 0xff)
	{
		sgWSD.dwDebugTimes = 0;
	}
#endif	
}
void InitTTDTbyKeySta(BYTE keySta)
{
	switch(keySta)
	{
#if(MT_MODULE == MT_DF6203_JZQ)
	case KEY_UP:
		sgWSD.terType = _CON_T;
		sgWSD.debugType = _DB_T;
		break;
	case KEY_DOWN:
		sgWSD.terType = _CON_T;
		sgWSD.debugType = _ZJ_T;
		break;
	case KEY_LEFT:
		sgWSD.terType = _CON_T;
		sgWSD.ModuleTyple = Module_Typle_13;
		break;
	case KEY_RIGHT:
		sgWSD.terType = _CON_T;
		sgWSD.ModuleTyple = Module_Typle_16;
		break;
#else
	case KEY_LEFT:
		sgWSD.terType = _FK_T;
		sgWSD.debugType = _DB_T;
		break;
	case KEY_RIGHT:
		sgWSD.terType = _FK_T;
		sgWSD.debugType = _ZJ_T;
		break;
	case KEY_ENT:
		sgWSD.terType = _PB_T;
		sgWSD.debugType = _DB_T;
		break;
	case KEY_ESC:
		sgWSD.terType = _PB_T;
		sgWSD.debugType = _ZJ_T;
		break;
#endif
	default:
		break;
	}
}
void InitShowQ(void)
{
	BYTE byI;
	
	_theShowQ.dwRPtr = _theShowQ.dwWPtr = 0;
	for(byI = 0; byI < MAX_SHOW_PRO; byI++)
	{		
		_theShowQ.theShowInfo.szShowQ[byI] = (char*)malloc(128);
		_theShowQ.theShowInfo.showFlag = 0x00;
	}
}
BOOL ISEmptyQ(void)
{
	return (_theShowQ.dwWPtr == _theShowQ.dwRPtr);
}
DWORD CntShowQ(void)
{
	if(_theShowQ.dwWPtr > _theShowQ.dwRPtr)
	{
		return _theShowQ.dwWPtr - _theShowQ.dwRPtr;
	}
	return _theShowQ.dwWPtr+(MAX_DEBUG_PROC-_theShowQ.dwRPtr-1);
}
void InShowQ(const char* ptr,int len)
{
	CHECKPTR0(ptr);
	memcpy(_theShowQ.theShowInfo.szShowQ[_theShowQ.dwWPtr],ptr,len);
	_theShowQ.dwWPtr = (_theShowQ.dwWPtr+1)%MAX_SHOW_PRO;
}
void OutShowQ(char *ptr)
{
	CHECKPTR0(ptr);
	memcpy(ptr,_theShowQ.theShowInfo.szShowQ[_theShowQ.dwRPtr],
		strlen(_theShowQ.theShowInfo.szShowQ[_theShowQ.dwRPtr]));
	_theShowQ.dwRPtr = (_theShowQ.dwRPtr+1)%MAX_SHOW_PRO;
}
void ClearShowQ(void)
{
BYTE byI;

	for (byI = 0; byI < MAX_SHOW_PRO; byI++)
	{
		memset(_theShowQ.theShowInfo.szShowQ[byI],0,128);
	}
	_theShowQ.dwRPtr = _theShowQ.dwWPtr = 0;
}
void InitDebugWin(void)
{
#if(MTP_LCD)
TWin *pWin;
char cmd[100];
TFileRead FR;
char iszNameK[50]="/proc/version";
char BufK[51],BufK2[51];
char verCmd[60],verCmd2[60];
int mon = 0;
DWORD dwDebugTimes;

	memset(BufK2,0,50);	
	FR.iszName		= iszNameK;
	FR.idwOffset	= 95;
	FR.idwBufLen	= 20;
	FR.ipvBuf		= BufK2;
	if(FileRead(&FR) == 0)
	{
		memset(verCmd,0,50);
		mon = getMonth(BufK2);
		if(strstr(BufK2,":"))
		{
			GetMiddleStr(BufK2,list_mon[mon-1],":",verCmd);
		}					
	}
	memset(BufK,0,50);
	FR.iszName		= iszNameK;
	FR.idwOffset	= 115;
	FR.idwBufLen	= 8;
	FR.ipvBuf		= BufK;
	if(FileRead(&FR) == 0)
	{
		memset(verCmd2,0,50);
		sprintf(verCmd2,"内核:%s-%02d-%s",BufK,mon,verCmd);
	}
	pWin=WinOpen();
	if(NULL==pWin)
		return;
	memset(cmd,0,100);
	pWin->ipszTitle="   南网车间调试V1.7";
	WinOnActive(pWin);
	ShowInfo(0,verCmd2);
#if(MT_MODULE == MT_DF6203_JZQ)
	ShowInfo(2,"     !!注意!!");
	ShowInfo(4,"  !!集中器专用!!");
	ShowInfo(8,"     [集中器]");
	ShowInfo(10,"上键单板，下键整机");
#else
	ShowInfo(2,"     !!注意!!");
	ShowInfo(4," !!配变/负控专用!!");
	ShowInfo(6,"     [负控]");
	ShowInfo(8,"左键单板，右键整机");
	ShowInfo(10,"     [配变]");
	ShowInfo(12,"ENT单板，ESC键整机");
#endif
	FramDebug();
	DF_sprintf(cmd,"测试次数%d",sgWSD.dwDebugTimes);
	ShowInitInfo(cmd);
	InitShowQ();
	ClearShowQ();
	while(1)
	{
		sgWSD.keySta = ReadKeyVal();
		InitTTDTbyKeySta(sgWSD.keySta);
#if(MT_MODULE != MT_DF6203_JZQ)
		if((sgWSD.keySta==KEY_LEFT)||(sgWSD.keySta==KEY_RIGHT)||(sgWSD.keySta==KEY_ENT)||(sgWSD.keySta==KEY_ESC))
#else
		if((sgWSD.keySta==KEY_UP)||(sgWSD.keySta==KEY_DOWN))
#endif
			break;
	}
#if(MT_MODULE == MT_DF6203_JZQ)
	ShowInfo(12,"左键13规范,右键16规范");
	while(1)
	{
		sgWSD.keySta = ReadKeyVal();
		InitTTDTbyKeySta(sgWSD.keySta);		
		if((sgWSD.keySta==KEY_LEFT)||(sgWSD.keySta==KEY_RIGHT))
			break;
	}
#endif
	ClearWin();
	UpdateScreen();
	dwDebugTimes = sgWSD.dwDebugTimes + 1;
	eepromWrite(EEPROM_DEBUGTEST,(BYTE*)&dwDebugTimes,4);
	return;
#endif
}

void InitTleDebugWin(void)
{
#if(MTP_LCD)
TWin *pWin;
char cmd[100];
DWORD dwDebugTimes;

	pWin=WinOpen();
	if(NULL==pWin)
		return;
	memset(cmd,0,100);
	pWin->ipszTitle=" 南网4G模块调试V1.0";
	WinOnActive(pWin);
	ShowInfo(2,"      [有 方]");
//	ShowInfo(4,"");
	ShowInfo(6,"      [S I M]");
//	ShowInfo(8,"");
	ShowInfo(10,"  目前不区分厂家");
	ShowInfo(12," 按任意键开始测试");
	DF_sprintf(cmd,"!!注意模块选择!!");
	ShowInitInfo(cmd);
	InitShowQ();
	ClearShowQ();
	while(1)
	{
		sgWSD.keySta = ReadKeyVal();
		InitTTDTbyKeySta(sgWSD.keySta);
		if((sgWSD.keySta != KEY_NULL)
			&&(sgWSD.keySta != KEY_PROGRAM))
		{
			sgWSD.terType = _TLE_T;
			break;
		}
	}
	ClearWin();
	UpdateScreen();
	return;
#endif
}

void KeyDebug()
{
#if(MOS_LINUX)
BYTE byCnt=0x7f;
#else
BYTE byCnt=0x3f;
#endif
BYTE keySta;

	ClearWin();
	UpdateScreen();
	ShowInfo(0,"     按键测试");
	ShowInfo(2,"左键:      右键:");
	ShowInfo(4,"上键:      下键:");
	ShowInfo(6,"确认:      取消:");
	ShowInfo(8,"编程键:");
	UpdateScreen();
	MySleep(200);
	sgWSD.keySta = 0xff;
	ShowDebugProc("按键测试");
	while(1)
	{
		keySta = ReadKeyVal();
		if(keySta == sgWSD.keySta)
		{
			continue;
		}
		sgWSD.keySta = keySta;
		switch(sgWSD.keySta)
		{
		case KEY_LEFT:
			TxtOutEx(2,6,"OK",FONT16);
			byCnt &= ~BIT0;
			break;
		case KEY_RIGHT:
			TxtOutEx(2,17,"OK",FONT16);
			byCnt &= ~BIT1;
			break;
		case KEY_UP:
			TxtOutEx(4,6,"OK",FONT16);
			byCnt &= ~BIT2;
			break;
		case KEY_DOWN:
			TxtOutEx(4,17,"OK",FONT16);
			byCnt &= ~BIT3;
			break; 
		case KEY_ENT:
			TxtOutEx(6,6,"OK",FONT16);
			byCnt &= ~BIT4;
			break;
		case KEY_ESC:
			TxtOutEx(6,17,"OK",FONT16);
			byCnt &= ~BIT5;
			break;
#if(MOS_LINUX)
		case KEY_PROGRAM:
			TxtOutEx(8,9,"OK",FONT16);
			byCnt &= ~BIT6;
			break;
#endif
		default:
			break;
		}
		UpdateScreen();
		if(byCnt == 0)
		{
			break;
		}
	}
}
extern void _TK_Key(void);
void LedLcdDebug(void)
{
BYTE keySta;
TTKI TKI;		
	ClearWin();
	UpdateScreen();
	ShowInfo(5,"LED/屏幕是否闪烁?");
	ShowInfo(7,"蜂鸣器是否鸣笛?");
	ShowInfo(9,"长按任意键结束。");
	ShowDebugProc("LED/LED测试");
	UpdateScreen();
	sgWSD.keySta = ReadKeyVal();
	do
	{
		keySta = ReadKeyVal();
		CloseBackLight();
	
		LedOn(LED_4851RX);
		LedOn(LED_4852RX);
		LedOn(LED_BEE);
		LedOff(LED_4851TX);
		LedOff(LED_4852TX);
		LedOn(LED_ALARM);
		MySleep(200);
		OpenBackLight();
		LedOn(LED_4851TX);
		LedOn(LED_4852TX);
		LedOff(LED_4851RX);
		LedOff(LED_4852RX);
		LedOff(LED_ALARM);
		LedOff(LED_BEE);
		MySleep(200);
	}while(keySta == sgWSD.keySta);
	sgWSD.keySta = keySta;
	sgWSD.bRDKeyStart = TRUE;
	TKI.idwStackSize = 4096;
	TKI.ifTaskEntry = _TK_Key;
	TKI.ihPort	= NULLP;
	TKI.iPri	= MTPRI_USER;
	TKI.iszName = "按键";
	InstallTask(&TKI);

}
/************************************************************************/
/* @Para: str:填充当前页字符串											
/* @Func: 用于填充当前页下次队列里												
/************************************************************************/
void FullScreenByStr(const char * str)
{
BYTE byI;
BYTE UpBound = (BYTE)(PERPAGEPRO - CntShowQ()%PERPAGEPRO)%PERPAGEPRO;

	for (byI = 0;byI < UpBound;byI++)
	{
		InShowQ(str,strlen(str));
	}

}
static DWORD nLastLines = 0;
void ShowDebuging(DWORD dwFlag,BYTE byPage,BYTE *pResPages)
{
BYTE byI;
BYTE byCmd[128] = {0};
DWORD maxLines;
#define __PRAND(n_, bit_) (sgWSD.DRc[n_].dwRc&(bit_))
#define __PRFOO_(p1_, p2_)  {DF_sprintf(byCmd,p1_,p2_);InShowQ(byCmd,strlen(byCmd));}
#define _LLFOO_(p,p2)	{if(__PRAND(0,p)&&__PRAND(0,(p<<16))){__PRFOO_ (p2,szResultsF[2]);}else if(__PRAND(0,p)){__PRFOO_ (p2,szResultsF[0]);}else if(__PRAND(0,(p<<16))){__PRFOO_ (p2,szResultsF[1]);}}	

	for(byI = 0; byI < MAX_DEBUG_PROC; byI++)
	{
		if(dwFlag &(1<<byI))
		{
			memset(byCmd,0,128);
			switch(byI)
			{
			case IND485:
				{//串口相关
					if(sgWSD.DRc[byI].eProc == _ING_T)
					{
						DF_sprintf(byCmd,"串口相关:%s",szResultsF[3]);
					}
					else
					{//各路串口显示
						_LLFOO_(BIT0,szResultStrings[0]);
						_LLFOO_(BIT1,szResultStrings[1]);
						_LLFOO_(BIT2,szResultStrings[2]);
						_LLFOO_(BIT3,szResultStrings[3]);
						_LLFOO_(BIT4,szResultStrings[4]);
						_LLFOO_(BIT7,szResultStrings[5]);
					}
				}
				break;
			case INDYKYX:
				{
					if(sgWSD.terType == _CON_T)
						break;
					if(sgWSD.DRc[byI].eProc == _ING_T)
					{
						DF_sprintf(byCmd,"遥信遥控:%s",szResultsF[3]);
					}
					else
						DF_sprintf(byCmd,szResultStrings[byI+6],
								!!__PRAND(byI,BIT0),
								!!__PRAND(byI,BIT1),
								!!__PRAND(byI,BIT2),
								!!__PRAND(byI,BIT3),
								!!__PRAND(byI,BIT4),
								!!__PRAND(byI,BIT5));
					InShowQ(byCmd,strlen(byCmd));
				}
				break;
			case INDJC:
				{
					if(sgWSD.terType != _CON_T)
					{
						if(sgWSD.DRc[byI].eProc == _ING_T)
						{
							DF_sprintf(byCmd,"交流采样:%s",szResultsF[3]);
						}
						else
							DF_sprintf(byCmd,szResultStrings[byI+6],
							!!__PRAND(byI,BIT0),
							!!__PRAND(byI,BIT1),
							!!__PRAND(byI,BIT2),
							!!__PRAND(byI,BIT3),
							!!__PRAND(byI,BIT4),
							!!__PRAND(byI,BIT5));
						InShowQ(byCmd,strlen(byCmd));
					}
				}
				break;
			case INDGPRS:
				{
					if(sgWSD.DRc[byI].eProc == _ING_T)
					{
						DF_sprintf(byCmd,szResultStrings[byI+2],szResultsF[3]);
					}
					else
						DF_sprintf(byCmd,szResultStrings[byI+2],szResultsF[4]);
					InShowQ(byCmd,strlen(byCmd));
				}
				break;
			case INDNET:
				{
					if(sgWSD.DRc[byI].eProc == _ING_T)
					{
						DF_sprintf(byCmd,szResultStrings[byI+6],szResultsF[3]);
					}
					else
						DF_sprintf(byCmd,szResultStrings[byI+6],szResultsF[4]);
					InShowQ(byCmd,strlen(byCmd));
				}
				break;
			default:
				if(sgWSD.DRc[byI].eProc == _ING_T)
				{
					DF_sprintf(byCmd,szResultStrings[byI+5],szResultsF[3]);
				}
				else
					DF_sprintf(byCmd,szResultStrings[byI+5],szResultsF[4]);
				InShowQ(byCmd,strlen(byCmd));
				break;
			}
		}
	}

#define _INQJC(A,B,C,D)	do{memset(A,0,128);DF_sprintf(A,B,C,D);InShowQ(A,strlen(A));}while(0)
	
	if((sgWSD.debugType == _ZJ_T)
		&&(sgWSD.terType != _CON_T))
	{
		FullScreenByStr(".");
		InShowQ("交流采样值:",strlen("交流采样值:"));
		_INQJC(byCmd,"电压A:%02d.%02d",sgWSD.AI[0]/1000,sgWSD.AI[0]%1000);
		_INQJC(byCmd,"电压B:%02d.%02d",sgWSD.AI[1]/1000,sgWSD.AI[1]%1000);
		_INQJC(byCmd,"电压C:%02d.%02d",sgWSD.AI[2]/1000,sgWSD.AI[2]%1000);
		_INQJC(byCmd,"电流A:%03d.%03d",sgWSD.AI[3]/1000,sgWSD.AI[3]%1000);	
		_INQJC(byCmd,"电流B:%03d.%03d",sgWSD.AI[4]/1000,sgWSD.AI[4]%1000);
		_INQJC(byCmd,"电流C:%03d.%03d",sgWSD.AI[5]/1000,sgWSD.AI[5]%1000);
	}
	maxLines = CntShowQ();
	if(0 == nLastLines)
	{
		nLastLines = maxLines;
	}
	if(nLastLines!= maxLines)
	{
		nLastLines = maxLines;
		ClearWin();
	}
	*pResPages = (BYTE)(maxLines-1)/PERPAGEPRO+1;
	for (byI = 0; byI < maxLines; byI++)
	{
	BYTE byPage_,byLine;
		
		byPage_ = (BYTE)(byI*2)/(2*PERPAGEPRO);
		byLine  = (BYTE)(byI*2)%(2*PERPAGEPRO)+2;
		memset(byCmd,0,128);
		OutShowQ(byCmd);
		if(byPage_ == byPage)
			ShowInfo(byLine,byCmd);
	}
}

#define USB_PATH		"/proc/scsi/usb-storage"
void Usb_test(void)
{
#if(!MOS_MSVC)
	DIR *dir;
	if(sgWSD.DRc[INDUSB].eProc != _FINISH_T)
	{
		dir	= opendir(USB_PATH);
		if(0 != dir)
		{
			sgWSD.DRc[INDUSB].eProc = _FINISH_T;
			closedir(dir);
		}
	}
#endif
}
#define  LOBat 350
#define  HIBat 570
void AD_all(void)
{
BYTE byNo;

	for(byNo=0;byNo<6;byNo++)
	{
		if(!adResultRead(AD_BAT_VOLT,&sgWSD.wVoltBack))
			sgWSD.wVoltBack = 0;
		if((sgWSD.wVoltBack<=LOBat)
			||(sgWSD.wVoltBack>HIBat))  
		{
			sgWSD.DRc[INDBAKVOLT].eProc = _FAIL_T;
			break;
		}
		else
			sgWSD.DRc[INDBAKVOLT].eProc = _FINISH_T;
	}
	for(byNo=0;byNo<6;byNo++)
	{
		if(!adResultRead(AD_CLOCK_VOLT,&sgWSD.wVoltClk))
			sgWSD.wVoltClk = 0;
		if((sgWSD.wVoltClk<=300)||(sgWSD.wVoltClk>450))  
		{
			sgWSD.DRc[INDCLKVOLT].eProc = _FAIL_T;
			break;
		}
		else
			sgWSD.DRc[INDCLKVOLT].eProc = _FINISH_T;
	}
}
void JC_Juge(void)
{
BYTE byNo;
TRemoteData *p=&RamDBase.RemoteData;

	for(byNo=0;byNo<3;byNo++)
	{
		
		if((((long)(p->U[byNo][0])>10000)&&((long)(p->U[byNo][0])<300000)))    //通过100--500V
			sgWSD.DRc[INDJC].dwRc |= 1<<byNo;
		
		if(p->I[byNo][0] > 100 )     //0.1A---20A
			sgWSD.DRc[INDJC].dwRc|= 1<<(byNo+3);
		
		sgWSD.AI[byNo] = p->U[byNo][0];
		sgWSD.AI[byNo+3] = p->I[byNo][0];
	}
	
	if(sgWSD.DRc[INDJC].dwRc == 0x3f)
		sgWSD.DRc[INDJC].eProc =_FINISH_T;
	else
		sgWSD.DRc[INDJC].eProc =_FAIL_T;
}
#define _INSHOWQ(str)  InShowQ(str,strlen(str))
void _DebugResult(void)
{
BYTE cmd[128] = {0};
BYTE byI;
BYTE byPages = 0;
BYTE ReslutPages = MAX_RESULT_PAGES;
DWORD dwFlag = 0;

	//EEPROM
	ShowDebugProc("测试结果显示");
	ClearWin();
	while(1)
	{
		Usb_test();
		AD_all();
		JC_Juge();
		for(byI = 0; byI < MAX_DEBUG_PROC; byI++)
		{
			if(sgWSD.DRc[byI].eProc != _FINISH_T)
			{
				dwFlag |= (1 << byI);			
			}
			else
				dwFlag &= (DWORD)~(1 << byI);
		}
		DF_sprintf(cmd,"[%d/%d]长按上下键翻页",byPages+1,ReslutPages);
		ShowInfo(0,cmd);
		ClearShowQ();
		if ((sgWSD.keySta == KEY_UP)&&bPFreshed)
		{
			byPages --;
			if (byPages>ReslutPages)
			{
				byPages = ReslutPages-1;
			}
			ClearWin();
			UpdateScreen();
			bPFreshed = !bPFreshed;
		}
		if ((sgWSD.keySta == KEY_DOWN)&&bPFreshed)
		{
			byPages++;
			if (byPages>=ReslutPages)
			{
				byPages = 0;
			}
			ClearWin();
			UpdateScreen();
			bPFreshed = !bPFreshed;
		}
		
		if(sgWSD.keySta == KEY_LEFT_RIGHT)
		{
#if(MOS_LINUX)
			ClearWin();
			ShowInfo(7,"重启中!");
			UpdateScreen();
			MySleep(1000);
			system("reboot");
#endif
		}
		if(dwFlag == 0)
		{
			_INSHOWQ("    检测均合格!");
			_INSHOWQ(" 长按左右键重启!");
		}

		ShowDebuging(dwFlag,byPages,&ReslutPages);
		UpdateScreen();
		MySleep(20);
	}	
}

BYTE Var2Num(void)
{
BYTE byNum = 0;

	switch(sgWSD.byCardStatus)
	{
	case CHECK_SIM:		byNum = 0;break;
	case CHECK_SIGAL:	byNum = 1;break;
	case CHECK_CREG:	byNum = 2;break;
	case CHECK_CPSI:	
	default:			byNum = 3;break;
	}
	return byNum;
}
void ShowTleDebuging(DWORD dwFlag,BYTE byResult)
{
BYTE byI;
BYTE byCmd[128] = {0};
DWORD maxLines;
char szBuf[20]={0};

	for(byI = 0; byI < 4; byI++)
	{
		if(dwFlag &(1<<byI))
		{
			memset(byCmd,0,128);
			switch(byI)
			{
			case CHECK_SIM:
				{//检测SIM卡
					if(sgWSD.byCardStatus > CHECK_SIM)
						DF_sprintf(byCmd,szTleResult[0],szTleResultType[1]);
					else
						DF_sprintf(byCmd,szTleResult[0],szTleResultType[0]);
					ShowInfo(0,byCmd);
				}
				break;
			case CHECK_SIGAL:
				{//检查信号强度
					if(sgWSD.byCardStatus> CHECK_SIGAL)
					{
						if(sgWSD.bySignal >= MINSIGNAL)
							DF_sprintf(szBuf,"%02d",sgWSD.bySignal);
						else
						{
							if(byResult%2 == 1)
								DF_sprintf(szBuf,"%02d!!",sgWSD.bySignal);
							else
								DF_sprintf(szBuf," ");
						}
						DF_sprintf(byCmd,szTleResult[1],szBuf);
					}
					else
						DF_sprintf(byCmd,szTleResult[1],szTleResultType[0]);
					ShowInfo(2,byCmd);
				}
				break;
			case CHECK_CREG:
				{
					if(sgWSD.byCardStatus > CHECK_CREG )
					{
						DF_sprintf(byCmd,szTleResult[2],szTleResultType[1]);
					}
					else
						DF_sprintf(byCmd,szTleResult[2],szTleResultType[0]);
					ShowInfo(4,byCmd);
				}
				break;
			case CHECK_CPSI:
				{
					if(sgWSD.byCardStatus > CHECK_CPSI)
					{
						if((sgWSD.byGPRSMode>1)&&(sgWSD.byGPRSMode<=4))
							DF_sprintf(byCmd,szTleResult[3],szTleResultType[sgWSD.byGPRSMode]);
						else if(Var.byCardStatus == 5)
							DF_sprintf(byCmd,szTleResult[4]);
						else
							DF_sprintf(byCmd,szTleResult[3],szTleResultType[6]);
					}
					else
						DF_sprintf(byCmd,szTleResult[3],szTleResultType[0]);
					ShowInfo(6,byCmd);
				}
				break;
			}
		}
	}
	memset(byCmd,0,128);
	if((sgWSD.byCardStatus > CHECK_CPSI)
		||((sgWSD.byCardStatus > CHECK_SIGAL)&&(sgWSD.bySignal < MINSIGNAL)))
	{
		if((sgWSD.byGPRSMode == 4)&&(sgWSD.bySignal >= MINSIGNAL))
			DF_sprintf(byCmd,szTleResult[5],szTleResultType[7]);
		else
		{
			if(byResult%2 == 0)
				DF_sprintf(byCmd,szTleResult[5],szTleResultType[8]);
			else
				DF_sprintf(byCmd,szTleResult[5]," ");
		}
	}
	else
	{
		DF_sprintf(byCmd,szTleResult[5],szTleResultType[0]);
	}
	ShowInfo(9,byCmd);
//	memset(byCmd,0,128);
//	DF_sprintf(byCmd,"波特率:%d",dwBT);
//	ShowInfo(10,byCmd);
	ShowInfo(12,"长按左右键重启");
}
void _TleDebugResult(void)
{
BYTE byI,byNum,byResult=0;
DWORD dwFlag = 0;

	ShowDebugProc("测试结果显示");
	ClearWin();
#if(MOS_MSVC)
	sgWSD.byCardStatus = CHECK_CREG;//CHECK_SIGAL    CHECK_CPSI CHECK_SIM
	sgWSD.byGPRSMode =4;
#endif
	while(1)
	{
		byNum=Var2Num();
		for(byI = 0; byI <= byNum; byI++)
		{
			dwFlag |= (1 << byI);
		}
		ClearShowQ();
		if(sgWSD.keySta == KEY_LEFT_RIGHT)
		{
#if(MOS_LINUX)
			ClearWin();
			ShowInfo(7,"      重启中!");
			UpdateScreen();
			MySleep(1000);
			system("reboot");
			return;
#endif
		}
		ShowTleDebuging(dwFlag,byResult);
		UpdateScreen();
		MySleep(20);
		byResult++;
	}	
}

void WorkShopDebug(void)
{
	InitAll();
#if(!TLE_TEST)
	KeyDebug(); 
	LedLcdDebug();
	_DebugResult();
#else
	_TleDebugResult();
#endif
}
#endif
