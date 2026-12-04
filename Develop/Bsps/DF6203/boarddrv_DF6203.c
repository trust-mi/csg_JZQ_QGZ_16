#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 :boarddrv_DF6203.c
//	文件功能 :板级驱动
//	作    者 : 
//	创建时间 : 2010年10月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 : 2014.4.19 将main函数中删除升级文件名由df6203改为df6203b
YBJ 2015-10-08 调试程序 
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "tk.h"
#include "ostype.h"
#include "locale.h"
#include "stdlib.h"

volatile DWORD gdwRunCount;
TTask	*gpTask;
TPort	*gpPort;
TVar    Var;
static void InitSysDev(void);
extern void root(void);
extern void* TK_WatchDog(void *arg);
extern void InitAdc(void);
extern void MakeCrc16Tab(void);
extern BOOL sys_InitAppCfg(BYTE *pBuf);
#if(__WORKSHOP_DEBUG__)
extern void WorkShopDebug(void);
#endif
pthread_t t_Root;
void	*pNvRam=NULLP;
TSysNvRam *pSysNvReg;
TRunInfo *pRI;
pthread_key_t g_thread_key;
pthread_once_t init_done = PTHREAD_ONCE_INIT;
static int gpios_fd;
WORD gCalibrate;
#if(MJC_TYPE==MJC_TYPE_RN8302)
int eeprom_fd = -1,RN8302_fd = -1;
#else
int eeprom_fd = -1,att7022b_fd= -1;
#endif
static WORD ledStatus;
static void GPIOInit(void);
extern WORD gWPortStat;
#if(MOS_MSVC)
int main(void);
void *main_Entry(void*arg)
{
	main();
	return NULLP;
}

void VC_Entry(void)
{
pthread_t t;

	pthread_create(&t, NULLP, main_Entry, NULLP);
}
#endif

void WatchDog(DWORD dwStatus)
{
	gpioSet(GPIO_DOG,dwStatus);
}

void thread_init(void)
{
	pthread_key_create( &g_thread_key, NULLP );
}

int main(void)
{
char szName[]=DATA_PATH"/NVRAM/SYSINFO.NVM";
TFileInfo FI;
TFileRead FR;
DWORD dwFileLen=sizeof(TSysNvRam);
pthread_attr_t attrt;
pthread_t t;
struct sched_param schParam;
int result;
DWORD dwTime;
char szUpDateFile[50]="/DF6203FS/UPDATE/";
	
	pSysNvReg	= (TSysNvRam *)malloc(NVRAM_USER_SIZE+dwFileLen);
	pNvRam		= (void	*)&pSysNvReg[1];
	//1 内存操作是基础
	InitMem();
	//2 必需放在第2位
	Init_PVTab();  
	InitTrace();
	MakeCrc16Tab();
	FileGetInfo(szName,&FI);
	if(FI.FileLen != dwFileLen)
		CreateFixed(szName,dwFileLen,FALSE);
	FR.iszName	= szName;
	FR.idwOffset= 0;
	FR.idwBufLen= dwFileLen;
	FR.ipvBuf	= pSysNvReg;
	FileRead(&FR);
	if((pSysNvReg->dwImagicB != IMAGIC_START) || (pSysNvReg->dwImagicE != IMAGIC_END))
		memset(pSysNvReg,0,sizeof(TSysNvRam));
	pRI		= &pSysNvReg->RI;
	InitSysDev();
	InitLCD();
	WatchDog(ON);
	MakeSystemDir();
	//初始化系统时钟
	GetTime(&gSysTime);
	dwTime	= Time2Sec(&gSysTime);
	Var.dwStartUpTime   = dwTime;	//zhj 2015.1.22
	Var.dwRunTime		= dwTime/60;
	outdw(MREG_Y2KSECS,dwTime);
	WatchDog(ON);
	//启动看门狗任务
	pthread_once( &init_done, thread_init );
	result = pthread_attr_init(&attrt);
	result = pthread_attr_setschedpolicy(&attrt,SCHED_RR);
	pthread_attr_getschedparam( &attrt, &schParam ); 
	schParam.sched_priority = MTPRI_WATCHDOG;
	result = pthread_attr_setschedparam( &attrt, &schParam );  
	//设置线程的调度参数，如果不设置看门狗的默认优先级不是最高的
	result = pthread_attr_setstacksize(&attrt, (PTHREAD_STACK_MIN+8192));
	result = pthread_create(&t, &attrt, TK_WatchDog, NULLP);
	pthread_attr_destroy(&attrt);	
	//删除升级文件
	strcat(szUpDateFile,FILE_UPDATE);
	FileDelete(szUpDateFile);
#if(__WORKSHOP_DEBUG__)
	WorkShopDebug();
#else
	root();
#endif
	Trace("终端启动!!!");
	Var.bySysInit	|= BIT0;
	pthread_join( t, NULLP );
	WatchDog(OFF);
	return 0;
}

static void InitSysVar(void)
{
	gdwRunCount	= 0;	
	gCalibrate	= 0;
	memset(&Var,0,sizeof(TVar));
	gpTask = MemAlloc(sizeof(TTask)*MAX_TASK_NUM,MEM_TASKS);
	gpPort = MemAlloc(sizeof(TPort)*MAX_VPORT_NUM,MMID_PORT);
}

void InitSysDev(void)
{
	InitSysVar();
	//启动GPIO驱动，看门狗采用硬件看门狗IO驱动、没有独立的驱动
	gpios_fd= open("/dev/df6203_gpio", O_RDWR);	
	if(gpios_fd < 0)
	{
		Trace("gpio 端口驱动启动失败!");
	}
	else	GPIOInit();
	eeprom_fd = open("/sys/devices/platform/atmel_spi.0/spi0.2/eeprom", O_RDWR);	
	if(eeprom_fd < 0)
	{
		Trace("EEPROM 设备打开失败!");
	}
	if(!eepromReadOldRunTime(&Var.OldRunTime))
		memset(&Var.OldRunTime,0,sizeof(TOldRunTime));
	//初始化应用配置
	if(!sys_InitAppCfg((BYTE*)&Var.AppCfg));
		memset(&Var.AppCfg,0,sizeof(TAppCfg));
#if(MTP_JC	!= MJC_NULL)
#if(MJC_TYPE==MJC_TYPE_RN8302)
	RN8302_fd = open("/dev/rn8302",O_RDWR);
	if(RN8302_fd < 0)
	{
		Trace("RN8302 计量设备打开失败!");
	}
#else
	att7022b_fd = open("/dev/att7022b",O_RDWR);
	if(att7022b_fd < 0)
	{
		Trace("ATT7022B 计量设备打开失败!");
	}
#endif
#endif	
	//默认关闭充电
	batCharge(OFF);
	InitAdc();
}

BYTE ioReadb(BYTE byOfft)
{//按键、模块识别信号、遥信
BYTE  byReadb=0xFF;
DWORD dwTmp;

	dwTmp	= _IOR('G',0xFF,BYTE);
	SM_P(MPV_YXINPUT);
	if(gpios_fd >= 0)
		byReadb	= ioctl(gpios_fd,dwTmp,byOfft);
	SM_V(MPV_YXINPUT);
#if(MOS_MSVC)	
	if(byOfft == OFFT_MODULE)
		byReadb	= MT_AT;
#endif
	return byReadb;
}
#if(MOS_LINUX)
int ioCtrlPhy(void)
{
DWORD dwTmp = _IO('q',0x7f);
	
	if (gpios_fd > 0)
		return ioctl(gpios_fd,dwTmp);
}
#endif
BOOL ioReadMem(BYTE byOfft,TMCDrv *pDrv)
{
DWORD dwTmp;
BOOL bRc=TRUE;

	byOfft	+= OFFT_PULSE;
	dwTmp	= _IOR('I',byOfft,BYTE);
	SM_P(MPV_YXINPUT);
	if(gpios_fd >= 0)
		ioctl(gpios_fd, dwTmp, (DWORD)pDrv);
	else
		bRc	= FALSE;
	SM_V(MPV_YXINPUT);
	return bRc;
}

void GPIOInit(void)
{
	ledStatus	= 0x0;	//全灭
	LedOff(LED_ALARM);
	LedOn(LED_RUN);
	//关闭1、2路485指示灯
	LedOff(LED_4851RX);
	LedOff(LED_4851TX);
	LedOff(LED_4852RX);
	LedOff(LED_4852TX);
	//关闭蜂鸣器
	LedOff(LED_BEE);
	//使模块处于正常状态
	gpioSet(MODULE_RESET,1);
	//关闭GPRS电源(高电平打开)
	gpioSet(MODULE_POWER,0);
#if(MT_HARDTYPE == HT_DF6203D)
	SM_P(MPV_EEPROM);
	gpioSet(ESAM_DATA_EN,0);
	SM_V(MPV_EEPROM);
	//关闭LCD加热 0-关闭 1-打开加热
	gpioSet(LCD_HEAT,0);
	//ESAM电源打开 0-打开  1-关闭电源  数据端口 0-导通 1-高阻
	gpioSet(ESAM_PW_EN2,0);
	//..7022E模式选择，1-三相四线 0-三相三线
 #if(  MTP_JC== MJC_33  )
	gpioSet(ATT7022_SEL,0);
 #else
	gpioSet(ATT7022_SEL,1);
 #endif		
	gpioSet(PLC_SET,1);	
	gpioSet(ZB_RESET,1);	
#elif(MT_HARDTYPE == HT_DF6203F)
	gpioSet(PLC_SET,1);	
	gpioSet(ZB_RESET,1);	
#endif	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : LedOn
//	函数功能 : LED指示灯控制
//	处理过程 : 定义见ABC_df6203.h--LED端口定义
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年7月19日
//	返 回 值 : void
//	参数说明 : WORD wLedType
///////////////////////////////////////////////////////////////
void LedOn(WORD wLedType)
{
BYTE LedPro[]={0,0,0,0,0,0,0};//和ABC_df6203.h灯位置定义一致(0运行，1告警)
BYTE byNo=LOBYTE(wLedType);

#if(MT_HARDTYPE == HT_DF6203F)	
	if(wLedType == LED_RUN)
		return;
#endif
	ledStatus	|= (1<<byNo);
	gpioSet(HIBYTE(wLedType),LedPro[byNo]);
}

void LedOff(WORD wLedType)
{
BYTE LedPro[]={1,1,1,1,1,1,1};//和ABC_df6203.h灯位置定义一致(0运行，1告警)
BYTE byNo=LOBYTE(wLedType);

#if(MT_HARDTYPE == HT_DF6203F)	
	if(wLedType == LED_RUN)
		return;
#endif
	ledStatus	&= ~(1<<byNo);
	gpioSet(HIBYTE(wLedType),LedPro[byNo]);
}

void LedFlicker(WORD wLedType)
{
BYTE byNo=LOBYTE(wLedType);

#if(MT_HARDTYPE == HT_DF6203F)	
	if(wLedType == LED_RUN)
		return;
#endif
	if(ledStatus & (1<<byNo))
	{
		ledStatus	&= ~(1<<byNo);
		gpioSet(HIBYTE(wLedType),OFF);
	}
	else
	{
		ledStatus	|= (1<<byNo);
		gpioSet(HIBYTE(wLedType),ON);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : gpioSet
//	函数功能 : GPIO端口控制
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年7月20日
//	返 回 值 : void
//	参数说明 : BYTE byPinNo DWORD dwStatus ON--高电平 OFF--低电平
///////////////////////////////////////////////////////////////
void gpioSet(BYTE byPinNo,DWORD dwStatus)
{
DWORD dwTmp;

	dwTmp	= _IOW('G',byPinNo,BYTE);
	SM_P(MPV_YXINPUT);
	if(gpios_fd >= 0)
		ioctl(gpios_fd,dwTmp,dwStatus);
	SM_V(MPV_YXINPUT);
}

BOOL IsACSupply(void)
{
#if MOS_MSVC
static BOOL bACDC=TRUE;	
return bACDC;
#else
DWORD dwTmp;
BOOL bRc=FALSE;

	dwTmp	= _IOR('G',VOL_PRE,BYTE);
	if(gpios_fd >= 0)
	{
		SM_P(MPV_YXINPUT);
		if(ioctl(gpios_fd,dwTmp,0) > 0)	
			bRc	= TRUE;
		SM_V(MPV_YXINPUT);
	}
	return bRc;
#endif	
}


BYTE inb(DWORD dwAddr)
{
BYTE *pBYTE=(BYTE*)pSysNvReg->SysReg;

	if(dwAddr >= (sizeof(TSysNvRam)-8))
		return 0;
	return pBYTE[dwAddr];
}

DWORD indw(DWORD dwAddr)
{
DWORD *pDWORD=(DWORD *)pSysNvReg->SysReg;

	if(dwAddr >= (sizeof(TSysNvRam)-8))
		return 0;
	return pDWORD[dwAddr/sizeof(DWORD)];
}

void outw(DWORD dwAddr,WORD wData)
{
WORD *pWORD=(WORD*)pSysNvReg->SysReg;

	if(dwAddr >= (sizeof(TSysNvRam)-8))
		return;
	pWORD[dwAddr/sizeof(WORD)]	= wData;
}

void outdw(DWORD dwAddr,DWORD dwData)
{
DWORD *pDWORD=(DWORD*)pSysNvReg->SysReg;

	if(dwAddr >= (sizeof(TSysNvRam)-8))
		return;
	pDWORD[dwAddr/sizeof(DWORD)]	= dwData;
}

void adddw(DWORD Addr,DWORD x)
{
DWORD y=indw(Addr);
	y+=x;
	outdw(Addr,y);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sysSaveSysInfo
//	函数功能 : 保留TRACE信息等数据
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2010年12月17日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void sysSaveSysInfo(void)
{
DWORD dwFileLen=sizeof(TSysNvRam);
TSysNvRam *p=pSysNvReg;
char szName[]=DATA_PATH"/NVRAM/SYSINFO.NVM";
TFileWrite FW;
	
	p->dwImagicB = IMAGIC_START;
	p->dwImagicE = IMAGIC_END;
	FW.iszName	= szName;
	FW.idwOffset= 0;
	FW.idwBufLen= dwFileLen;
	FW.ipvBuf	= p;
	FileWrite(&FW);
}

