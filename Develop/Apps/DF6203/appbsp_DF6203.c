///////////////////////////////////////////////////////////////
//	文 件 名 :appbsp_DF6203.c
//	文件功能 :
//	作    者 : jjy
//	创建时间 : 2014年3月25日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录： :
jjy 2014.3.25 解决读电池电压一段时间就变为一个固定值不再发生变化 
zd  2015-08-29 终端复位时赋值终端最后一次的存储时间为终端当前时间，若为上次掉电时间，终端启动会影响数据的存储
zd  2015-08-29 增加告警蜂鸣器判断
*//////////////////////////////////////////////////////////////
#include "Flats.h"
extern BYTE gbySysCtrl;
extern int eeprom_fd;
DWORD gdwAlmFlag;

typedef struct _TSysPulse{
	WORD	Const[8];				//脉冲常数，数组序号为对应的端口序号
	BYTE	FVType[48];				//以30分钟为间隔的费率类型
	DWORD	dwSum;					//校验和
}PACK TSysPulse;
static TSysPulse PulsePara;

#define MAX_AD_NUM			4
static int adc_fd[MAX_AD_NUM];
static BOOL BAT_Charging=FALSE; 
#define ADCCTL_RESET        _IO ('D', 0)
#define ADCCTL_START        _IO ('D', 1)
#define ADCCTL_SETMODE      _IOW('D', 2, long)
#define ADCCTL_GETMODE      _IOR('D', 3, long)
#define ADCCTL_GETDATA      _IOR('D', 4, int)
#define ADCCTL_GETCNT       _IOR('D', 5, int)
#define ADCCTL_GETSTATUS    _IOR('D', 6, int)

typedef struct {
	DWORD   trigger;
#define ADC_TRIGGER_SOFT   0x00
#define ADC_TRIGGER_TIMER  0x01
#define ADC_TRIGGER_EXT    0x08
	DWORD   trigger_time;
	DWORD   resolution;
#define ADC_M_8BIT  0x01
#define ADC_M_10BIT 0x00
	DWORD   sleep_mode;
	DWORD   adc_clock;
	DWORD   startup_time;
	DWORD   sample_time;
}PACK adc_mode;
extern void ResetSystem_CloseTCP(void);
extern void PowerOnEventCheck(void);

void HW_ReBoot(DWORD FStart)
{
#if(!MOS_MSVC)
	//复位前关机
	ResetSystem_CloseTCP();
	if((Var.bySysCtrl & BIT0) == 0)
	{// 同步磁盘数据,将缓存数据回写到硬盘,以防数据丢失[luther.gliethttp]
		if(FStart == 0)
		{
			if(IsACSupply())//防止停电后手动复位
			{//取当前值与上次停电最小值，目的为防止终端在向后对时后终端复位，因上次终端停电时间未到，终端重新开始统计数据
				Var.OldRunTime.dwTime	=  indw(MREG_Y2KSECS);
				gpSysData->dwStopTime	= Var.OldRunTime.dwTime;
				eepromWriteOldRunTime(&Var.OldRunTime);				
			}						
			sysSaveSysInfo();
			SaveSysNvRam();
		}
		sync(); 
		Var.bySysCtrl	|= BIT0;	 
	}
#endif
}

/**************************************************************
 *	函 数 名 : eepromWrite
 *	函数功能 : 写EEPROM
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月29日
 *	返 回 值 : BOOL
 *	参数说明 : WORD wAddr,
//				BYTE *pBuf,
//				WORD wLen
**************************************************************/
BOOL eepromWrite(WORD wAddr,BYTE *pBuf,WORD wLen)
{
	if(eeprom_fd >= 0)
	{
		SM_P(MPV_EEPROM);	
		lseek(eeprom_fd, wAddr, SEEK_SET);
		write(eeprom_fd,pBuf,wLen);
		SM_V(MPV_EEPROM);
		return TRUE;
	}
	return FALSE;
}

BOOL eepromRead(WORD wAddr,WORD wLen,BYTE *pBuf)
{
	if(eeprom_fd >= 0)
	{
		SM_P(MPV_EEPROM);
		lseek(eeprom_fd, wAddr, SEEK_SET);
		read(eeprom_fd,pBuf,wLen);
		SM_V(MPV_EEPROM);
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : eepromReadOldRunTime
//	函数功能 : 读最近一次存贮时间
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月9日
//	返 回 值 : BOOL
//	参数说明 : TOldRunTime *pOldRunTime
///////////////////////////////////////////////////////////////
BOOL eepromReadOldRunTime(TOldRunTime *pOldRunTime) 
{
WORD Addr[]={EEPROM_RECTIME,(EEPROM_BAK_OFFSET+EEPROM_RECTIME)};
BYTE byI;

	if(NULLP == pOldRunTime)
		return FALSE;
	for(byI=0;byI<2;byI++)
	{
		if(eepromRead(Addr[byI],sizeof(TOldRunTime),(BYTE *)(pOldRunTime)))
		{
			if(pOldRunTime->wCrc == Crc16(0x6203,(BYTE *)pOldRunTime,sizeof(TOldRunTime)-2) )
				return TRUE;
		}
	}
	return FALSE;
}

BOOL eepromWriteOldRunTime(TOldRunTime *pOldRunTime) 
{
WORD Addr[]={EEPROM_RECTIME,(EEPROM_BAK_OFFSET+EEPROM_RECTIME)};
BYTE byI;

	if(NULLP == pOldRunTime)
		return FALSE;
	pOldRunTime->wCrc = Crc16(0x6203,(BYTE *)pOldRunTime,sizeof(TOldRunTime)-2);
	for(byI=0;byI<2;byI++)
	{
		eepromWrite(Addr[byI],(BYTE *)(pOldRunTime),sizeof(TOldRunTime));
	}
	return TRUE;
}

/**************************************************************
 *	函 数 名 : batCharge
 *	函数功能 : 电池充放电控制
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月29日
 *	返 回 值 : void
 *	参数说明 : DWORD dwCtrl
**************************************************************/
void batCharge(DWORD dwCtrl)
{
	if(dwCtrl == ON)	//充电
	{
		BAT_Charging	= TRUE;
		gpioSet(CHARGE,ON);
		gpioSet(CHARGE1,ON);
	}
	else				//停止充电
	{
		gpioSet(CHARGE,OFF);
		gpioSet(CHARGE1,OFF);
		BAT_Charging	= FALSE;
	}
}

BOOL batInCharging(void)
{
	return BAT_Charging;
}

void InitAdc(void)
{
BYTE byI;
adc_mode mode;
WORD wTmp;

	mode.trigger = ADC_TRIGGER_SOFT;
	mode.trigger_time = 1000;
	mode.resolution = 0;
	mode.sleep_mode = 1;
	mode.startup_time = 5;
	mode.sample_time = 8;
	mode.adc_clock = 8;
  	for(byI=0;byI<MAX_AD_NUM;byI++)	
		adc_fd[byI]	= -1;
	adc_fd[0] = open("/dev/at91_adc0", O_RDWR);	//时钟电池
	if(adc_fd[0] != -1)
		ioctl(adc_fd[0], ADCCTL_SETMODE, &mode);
	adc_fd[1] = open("/dev/at91_adc1", O_RDWR);	//可充电电池
	if(adc_fd[1] != -1)
		ioctl(adc_fd[1], ADCCTL_SETMODE, &mode);
	adc_fd[2] = open("/dev/at91_adc2", O_RDWR);	//液晶加热
	if(adc_fd[2] != -1)
		ioctl(adc_fd[2], ADCCTL_SETMODE, &mode);
	MySleep(200);//平衡起机时首次采样不准不能删除
	//启动首次采样
	adResultRead(AD_BAT_VOLT,&wTmp);
	adResultRead(AD_CLOCK_VOLT,&wTmp);
	adResultRead(AD_LCD_VOLT,&wTmp);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : adResultRead
//	函数功能 : 读AD输出
//	处理过程 : 
//	备    注 : (电压精确到0.01V)
//	作    者 : zsm
//	时    间 : 2014年1月2日
//	返 回 值 : BOOL
//	参数说明 : BYTE byChannel,
//				WORD *pwVal
//jjy 2014.3.25 ADCCTL_GETSTATUS和内核冲突
///////////////////////////////////////////////////////////////
BOOL adResultRead(BYTE byChannel,WORD *pwVal)
{
int data;
static DWORD dwOldStart=0xFFFF0000;

#if(MOS_MSVC)
	*pwVal	= 0;
	return TRUE;
#endif
	if((byChannel >= MAX_AD_NUM)
		||(adc_fd[byChannel]<0))
	{
		return FALSE;
	}
	if((DWORD)(gdwRunCount-dwOldStart) > 1000)
	{
		dwOldStart	= gdwRunCount;
		ioctl(adc_fd[byChannel], ADCCTL_START);
	}	
	ioctl(adc_fd[byChannel], ADCCTL_GETDATA, &data);
	if(data > 1023)
	{
		return FALSE;
	}
	if(byChannel == 0)
	{//时钟电池
		*pwVal	= (data*660)/1023;
	}
	else if(byChannel == 1)
	{//充电电池0.264Vbat		
		*pwVal	= (data*770)/1023;		//..电阻值改变330*175/75  zsm
	}
	else if(byChannel == 2)
	{
		*pwVal	= (data*2805)/1023;  //..V2  //..330*85/10 75K 10K V2
	}
	else if(byChannel == 3)
	{
		//直流模拟量
		*pwVal	= data;//(data*1250)/1023;
	}
	return TRUE;
}

static void WritePulsePara(void)
{
DWORD dwSum=0;
BYTE byNo;
	
	for(byNo=0;byNo<8;byNo++)
		dwSum	+= PulsePara.Const[byNo];
	for(byNo=0;byNo<48;byNo++)
		dwSum	+= PulsePara.FVType[byNo];
	PulsePara.dwSum = dwSum;
	eepromWrite(EEPROM_PULSE_PARA,(BYTE *)&PulsePara,sizeof(TSysPulse));
	eepromWrite(EEPROM_PULSE_PARA+EEPROM_BAK_OFFSET,(BYTE *)&PulsePara,sizeof(TSysPulse));
}

/**************************************************************
 *	函 数 名 : pulseFvWrite
 *	函数功能 : 脉冲费率参数
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月30日
 *	返 回 值 : void
 *	参数说明 : 
//				BYTE *pFv(48字节每个字节代表30分钟的费率类型)
**************************************************************/
void pulseFvWrite(BYTE *pFv)
{
	if(memcmp(PulsePara.FVType,pFv,48) == 0)
		return;
	memcpy(PulsePara.FVType,pFv,48);
	WritePulsePara();
}

BOOL IsCJTDEvent(void)
{
#if FUNC_POWERDWNCHK
	if(pRI->byACDCFlag == 0x55)
	{//正在判断停电事件
		return TRUE;
	}
#endif
	return FALSE;
}

void bspSetCtrlLeds(WORD wLedStatus)
{//设置控制模块指示灯
#if(MT_HARDTYPE == HT_DF6203E)

#endif
}

#if((MD_CSG2015)&&(MT_MODULE == MT_DF6203_FK))
void almAlarmDaemon(void)
{//告警声音提示

	if(gdwAlmFlag == 0)
	{
		if(IsAlmStatus())
		{//打开告警继电器
			gdwAlmFlag	= 1;
		}
		return;
	}
	else if(!IsAlmStatus())
	{//关闭告警继电器		
		LedOff(LED_BEE);	
		gdwAlmFlag	= 0;
		return;
	}
	LedFlicker(LED_BEE);
}
#endif
