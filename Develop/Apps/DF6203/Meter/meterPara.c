 ///////////////////////////////////////////////////////////////
//	文 件 名 :meterPara.c
//	文件功能 :配变表参数处理
//	作    者 : jjy
//	创建时间 : 2009年4月7日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//	2014.6.11 zhj	修改UseDefaultMeterPara函数，湖北要求默认密码为6个0
//	2014.6.20 zhj	对湖北用户使用用户提供的时段参数
///////////////////////////////////////////////////////////////
#include "Flats.h"

#if(MDB_METER == YES)
#include "meter.h"
TMeterPara MeterPara;

static BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL GetInfo(HPARA hDH,HPARA hPara);
static BOOL meterParaRead(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL meterParaWrite(HPARA hAR,HPARA hPara,HPARA hDH);
static BOOL meterParaInit2(void);

void meterParaInit(void)
{
TMeterPara *pPara=&MeterPara;
char szName[15]="METPARA.DAT";
TParaRead PR;
TFileInfo FI;

	memset(pPara,0,sizeof(TMeterPara));
	if(meterParaInit2())
	{
		if(!FileGetInfo(DATA_PATH"/PARA/METPARA.DAT",&FI))
			meterParaSave();
		return;
	}
	PR.ipszFileName = szName;
	PR.ifDataRead	= DataRead;
	PR.ihPara		= NULL;
	if(ParaRead(&PR))
	{//将读取的文件的数据更新到EEPROM中
		WritePara2(0,(BYTE*)&pPara->WeekStatus,(WORD)(sizeof(TMeterPara)-4));
	}
	else
	{//使用缺省参数
		UseDefaultMeterPara();
#if(MFUN_TRACE)
		Trace("使用缺省电表参数 !!!");
#endif
	}
}

BOOL DataRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	if(pDH->byType == 1)
	{//电表参数
		meterParaRead(hAR,hPara,hDH);
	}
	return TRUE;
}

BOOL meterParaRead(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;
TMeterPara *pPara=&MeterPara;
BYTE byI;

	if(pDH->byVersion < 1)
		return FALSE;
	if(pDH->wLen < 600)
		return FALSE;
	memset(pPara,0,sizeof(TMeterPara));
	//基本配置
	//周休状态字（1-工作，0-休息）
	pPara->WeekStatus	= AR_RB(hAR);
	AR_Read(hAR,pPara->FSubPara11.MeterNo,6);	//表号
	AR_Read(hAR,pPara->FSubPara11.UserNo,6);	//用户号
	AR_Read(hAR,pPara->FSubPara11.DeviceNo,6);	//设备号
	//显示控制参数
	//轮显项选择，每位代表一个显示项目
	for(byI=0;byI<10;byI++)
		pPara->LcdLoopSelect[byI]	= AR_RW(hAR);
	
	//为方便规约处理，特意组合的结构
	//需量周期，BCD码
	pPara->FSubPara12.DemandPeriod	= AR_RB(hAR);
	//需量周期，根据滑差选择，总是滑差的15倍
	//需量控制
	//滑差选择，范围为1、2、4三种滑差，必须为2的整数次幂，与程序有关，BCD
	pPara->FSubPara12.DemandControl	= AR_RB(hAR);
	//轮显时间，单位为秒
	pPara->FSubPara12.LcdSwitchTime	= AR_RB(hAR);
	//按键后暂停时间，单位为秒
	pPara->FSubPara12.LcdStopTime	= AR_RB(hAR);
	//电能小数点，可以删除
	pPara->FSubPara12.EnergyFloat	= AR_RB(hAR);
	//功率（需量）小数点，可以删除
	pPara->FSubPara12.DemandFloat	= AR_RB(hAR);
	//其它参数
	//自动抄表日期，时，BCD，当前月与上月的界线
	pPara->FSubPara12.MeterSwitchHour= AR_RB(hAR);	
	//自动抄表日期，日，BCD
	pPara->FSubPara12.MeterSwitchDay= AR_RB(hAR);	
	//负荷代表日，BCD码，需要保存当前负荷
	pPara->FSubPara12.TypicalLoadDay= AR_RB(hAR);	

	//年时区数，BCD
	pPara->FSubPara13.TimeZoneNum	= AR_RB(hAR);
	//日时段表数，BCD
	pPara->FSubPara13.TimePeriodTableNum= AR_RB(hAR);	
	//日时段数，BCD
	pPara->FSubPara13.TimePeriodNum	= AR_RB(hAR);
	//费率数，要小于最大费率数，BCD，当前用户设置的最大费率数
	pPara->FSubPara13.RatioNumber	= AR_RB(hAR);
	//公共假日数，BCD
	pPara->FSubPara13.HolidayNum	= AR_RB(hAR);
	//**************************************************
	//时区起始日期及时段表号
	//每项格式为-----月：日：时段表号（2、1、0）
	AR_Read(hAR,pPara->TimeTable.TimeArea,MAX_TIME_AREA*3);
	for(byI=0;byI<MAX_TIME_SEG_TABLE;byI++)
		AR_Read(hAR,pPara->TimeTable.TimeSeg[byI].TimeSeg,MAX_TIME_SEG*3);
	//**************************************************
	//公共假日描述
	//每项格式为-----月：日：时段标号（2、1、0）
	AR_Read(hAR,pPara->TimeTable.Holiday,MAX_HOLIDAY*3);
	//周修日采用的时段表
	pPara->TimeTable.WeekSeg	= AR_RB(hAR);

	//密码
	for(byI=0;byI<4;byI++)
		pPara->Password[byI]	= AR_RDW(hAR);

	//电流
	//过流限，单位安培，保留2位小数
	pPara->CurrOver	= AR_RW(hAR);
	//电流上限，单位安培，保留2位小数
	pPara->CurrHigh	= AR_RW(hAR);
	//电流下限，单位安培，保留2位小数
	//失压时电流门限，失压电流门限, HEX,单位安培，保留3位小数,必须电流大于该值时才能判为失压
	pPara->LostVCurrZero	= AR_RW(hAR);
	//电流零点，
	pPara->CurrZero	= AR_RW(hAR);

	//通讯控制参数
	//第一串行口
	pPara->CommPara=	AR_RB(hAR);
	//第二串行口
	pPara->CommPara1=	AR_RB(hAR);
	//有功
	pPara->ModifyActive=	AR_RB(hAR);
	//以一万分之一为单位的带符号的数
	//无功
	pPara->ModifyRActive=	AR_RB(hAR);
	//以一万分之二为单位的带符号的数

	//有功、无功电能起始读数，十六进制 
	pPara->Active	=	AR_RDW(hAR);
	pPara->RActive	=	AR_RDW(hAR);

	
	//正向无功控制字\反向无功控制字
	AR_Read(hAR,pPara->QControl,2);
	pPara->ActiveConstant	=	AR_RW(hAR);	//HEX data
	pPara->ReactiveConstant=	AR_RW(hAR);	//HEX data
	pPara->Password[4]	= AR_RDW(hAR);
	AR_Skip(hAR,68);
	return TRUE;
}

void meterParaSave(void)
{
TParaWrite PW;
char szName[50]="/PARA/METPARA.DAT";

	PW.ipszFileName = szName;
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULL;
	ParaWrite(&PW);
	//写备份参数
	PW.ipszFileName = "/PARABAK/METPARA.DAT";
	PW.ifDataWrite	= DataWrite;
	PW.ifGetInfo	= GetInfo;
	PW.ihPara		= NULL;
	ParaWrite(&PW);
}

BOOL DataWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TDataHead *pDH=(TDataHead *)hDH;

	if(pDH->byType == 1)
	{
		meterParaWrite(hAR,hPara,hDH);
	}
	return TRUE;
}

BOOL GetInfo(HPARA hDH,HPARA hPara)
{
TDataHead* pDH = (TDataHead*)hDH;

	pDH->byVersion	= 1;
	if(pDH->byType == 1)
		pDH->wNum	= 1;
	else
		pDH->wNum	= 0;
	return TRUE;
}

BOOL meterParaWrite(HPARA hAR,HPARA hPara,HPARA hDH)
{
TMeterPara *pPara=&MeterPara;
BYTE Res[80],byI;

	memset(Res,0,80);
	AR_WW(hAR,600);
	//基本配置
	//周休状态字（1-工作，0-休息）
	AR_WB(hAR,pPara->WeekStatus);
	AR_Write(hAR,pPara->FSubPara11.MeterNo,6);	//表号
	AR_Write(hAR,pPara->FSubPara11.UserNo,6);	//用户号
	AR_Write(hAR,pPara->FSubPara11.DeviceNo,6);	//设备号
	//显示控制参数
	//轮显项选择，每位代表一个显示项目
	for(byI=0;byI<10;byI++)
		AR_WW(hAR,pPara->LcdLoopSelect[byI]);
	//为方便规约处理，特意组合的结构
	//需量周期，BCD码
	AR_WB(hAR,pPara->FSubPara12.DemandPeriod);
	//需量周期，根据滑差选择，总是滑差的15倍
	//需量控制
	//滑差选择，范围为1、2、4三种滑差，必须为2的整数次幂，与程序有关，BCD
	AR_WB(hAR,pPara->FSubPara12.DemandControl);
	//轮显时间，单位为秒
	AR_WB(hAR,pPara->FSubPara12.LcdSwitchTime);
	//按键后暂停时间，单位为秒
	AR_WB(hAR,pPara->FSubPara12.LcdStopTime);
	//电能小数点，可以删除
	AR_WB(hAR,pPara->FSubPara12.EnergyFloat);
	//功率（需量）小数点，可以删除
	AR_WB(hAR,pPara->FSubPara12.DemandFloat);
	//其它参数
	//自动抄表日期，时，BCD，当前月与上月的界线
	AR_WB(hAR,pPara->FSubPara12.MeterSwitchHour);	
	//自动抄表日期，日，BCD
	AR_WB(hAR,pPara->FSubPara12.MeterSwitchDay);	
	//负荷代表日，BCD码，需要保存当前负荷
	AR_WB(hAR,pPara->FSubPara12.TypicalLoadDay);	

	//年时区数，BCD
	AR_WB(hAR,pPara->FSubPara13.TimeZoneNum);
	//日时段表数，BCD
	AR_WB(hAR,pPara->FSubPara13.TimePeriodTableNum);	
	//日时段数，BCD
	AR_WB(hAR,pPara->FSubPara13.TimePeriodNum);
	//费率数，要小于最大费率数，BCD，当前用户设置的最大费率数
	AR_WB(hAR,pPara->FSubPara13.RatioNumber);
	//公共假日数，BCD
	AR_WB(hAR,pPara->FSubPara13.HolidayNum);
	//**************************************************
	//时区起始日期及时段表号
	//每项格式为-----月：日：时段表号（2、1、0）
	AR_Write(hAR,pPara->TimeTable.TimeArea,MAX_TIME_AREA*3);
	for(byI=0;byI<MAX_TIME_SEG_TABLE;byI++)
		AR_Write(hAR,pPara->TimeTable.TimeSeg[byI].TimeSeg,MAX_TIME_SEG*3);
	//**************************************************
	//公共假日描述
	//每项格式为-----月：日：时段标号（2、1、0）
	AR_Write(hAR,pPara->TimeTable.Holiday,MAX_HOLIDAY*3);
	//周修日采用的时段表
	AR_WB(hAR,pPara->TimeTable.WeekSeg);
	//密码
	for(byI=0;byI<4;byI++)
		AR_WDW(hAR,pPara->Password[byI]);
	//电流
	//过流限，单位安培，保留2位小数
	AR_WW(hAR,pPara->CurrOver);
	//电流上限，单位安培，保留2位小数
	AR_WW(hAR,pPara->CurrHigh);
	//电流下限，单位安培，保留2位小数
	//失压时电流门限，失压电流门限, HEX,单位安培，保留3位小数,必须电流大于该值时才能判为失压
	AR_WW(hAR,pPara->LostVCurrZero);
	//电流零点，
	AR_WW(hAR,pPara->CurrZero);

	//通讯控制参数
	//第一串行口
	AR_WB(hAR,pPara->CommPara);
	//第二串行口
	AR_WB(hAR,pPara->CommPara1);
	//有功
	AR_WB(hAR,pPara->ModifyActive);
	//以一万分之一为单位的带符号的数
	//无功
	AR_WB(hAR,pPara->ModifyRActive);
	//以一万分之二为单位的带符号的数

	//有功、无功电能起始读数，十六进制 
	AR_WDW(hAR,pPara->Active);
	AR_WDW(hAR,pPara->RActive);

	
	//正向无功控制字\反向无功控制字
	AR_Write(hAR,pPara->QControl,2);
	AR_WW(hAR,pPara->ActiveConstant);	//HEX data
	AR_WW(hAR,pPara->ReactiveConstant);	//HEX data
	AR_WDW(hAR,pPara->Password[4]);
	AR_Write(hAR,Res,68);
	return TRUE;
}

BOOL meterParaInit2(void)
{//检查EEPROM中的参数
TMeterPara Para;//*pPara=&MeterPara;
DWORD dwCRCSum;
WORD wTmp=0,wOffset,wLen=sizeof(TMeterPara);

	memset(&Para,0,wLen);
	wOffset	= METER_MEM_ADDR+PARA_AREA;
	if(eepromRead(wOffset,wLen,(BYTE*)&Para))
	{
		wTmp	= Crc16(0x6203,(BYTE*)(&Para.WeekStatus),wLen-4);
		dwCRCSum= ((wTmp<<16)+wTmp);	
		if(dwCRCSum == Para.dwCRC)
		{
			memcpy(&MeterPara,&Para,wLen);
			return TRUE;
		}
	}
	//指向备份区
	//.Trace("EEPROM参数 MeterPara(1)丢失[R 0x%x][C 0x%x--0x%x]",Para.dwCRC,dwCRCSum,wTmp);
	wOffset	= METER_MEM_ADDR+PARA_AREA+(SS_END_ADDR-SS_PARA_ADDR);
	if(eepromRead(wOffset,wLen,(BYTE*)&Para))
	{
		dwCRCSum	= Crc16(0x6203,(BYTE*)&(Para.WeekStatus),wLen-4);
		dwCRCSum= ((dwCRCSum<<16)+dwCRCSum);	
		if(dwCRCSum == Para.dwCRC)
		{
			memcpy(&MeterPara,&Para,wLen);
			return TRUE;
		}
	}
	return FALSE;
}

//使用默认的参数
void UseDefaultMeterPara(void)
{
TMeterPara *pPara=&MeterPara;
BYTE byI;
	
	memset(pPara,0,sizeof(TMeterPara));
	pPara->WeekStatus	= 0xFF;
	pPara->FSubPara11.MeterNo[0]	= 1;
	pPara->FSubPara11.UserNo[0]		= 1;
	pPara->FSubPara11.DeviceNo[0]	= 1;
	//-----------------------
	//需量周期，单位分钟，BCD码
	pPara->FSubPara12.DemandPeriod	= 15;
	//滑差，单位分钟，BCD码
	pPara->FSubPara12.DemandControl	= 01;
	//轮显时间，单位为秒
	pPara->FSubPara12.LcdSwitchTime	= 5;
	//停显时间
	pPara->FSubPara12.LcdStopTime	= 99;
	//电能小数点
	pPara->FSubPara12.EnergyFloat	= 2;
	//功率小数点
	pPara->FSubPara12.DemandFloat	= 4;
	//自动自动抄表日
	pPara->FSubPara12.MeterSwitchHour= 0;
	pPara->FSubPara12.MeterSwitchDay = 1;
	//负荷代表日
	pPara->FSubPara12.TypicalLoadDay= 1;
	//------------------------
	//年时区数，BCD
	pPara->FSubPara13.TimeZoneNum	= 0x01;
	//日时段表数，BCD
	pPara->FSubPara13.TimePeriodTableNum = 0x01;
	//日时段数，BCD
	pPara->FSubPara13.TimePeriodNum	= 0x05;
	//费率数，要小于最大费率数，BCD，当前用户设置的最大费率数
	pPara->FSubPara13.RatioNumber	= 0x04;
	//公共假日数，BCD
	pPara->FSubPara13.HolidayNum	= 0x00;
	//密码
#if((MUSER == MAR_JIANG_SU) || (MUSER == MAR_HU_BEI)) //zhj 2014.6.11
	memset( &(pPara->Password[0]), 0, sizeof(pPara->Password) );
#else
	memset( &(pPara->Password[0]), 0x11, sizeof(pPara->Password) );
#endif
	pPara->ActiveConstant			= PULSE_CONST;
	pPara->ReactiveConstant			= PULSE_CONST;

	//填充默认值，1月1日第一套时段表
	memset(&pPara->TimeTable.TimeArea[0][0],1,MAX_TIME_AREA*3);
	
	memset(pPara->TimeTable.TimeSeg,0,sizeof(TTimeSeg)*MAX_TIME_SEG_TABLE);
	
	for(byI=0;byI<MAX_TIME_SEG_TABLE;byI++)
	{
#if(MUSER == MAR_HU_BEI) //zhj 2014.6.20
		pPara->TimeTable.TimeSeg[byI].TimeSeg[0][0] = 4;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[0][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[0][2] = 0;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[1][0] = 3;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[1][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[1][2] = 8;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[2][0] = 2;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[2][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[2][2] = 10;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[3][0] = 3;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[3][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[3][2] = 12;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[4][0] = 2;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[4][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[4][2] = 18;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[5][0] = 3;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[5][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[5][2] = 22;
#else
		pPara->TimeTable.TimeSeg[byI].TimeSeg[0][0] = 3;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[0][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[0][2] = 7;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[1][0] = 2;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[1][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[1][2] = 8;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[2][0] = 3;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[2][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[2][2] = 11;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[3][0] = 2;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[3][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[3][2] = 18;
		
		pPara->TimeTable.TimeSeg[byI].TimeSeg[4][0] = 4;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[4][1] = 0;
		pPara->TimeTable.TimeSeg[byI].TimeSeg[4][2] = 23;
#endif	
	}
	memset(pPara->TimeTable.Holiday,0,MAX_HOLIDAY*3);
	pPara->TimeTable.WeekSeg	= 1;
}

void WritePara2(WORD wOffset,void *pBuf,WORD wLen)
{
TMeterPara *pPara=&MeterPara;
WORD wTmp,wOffset2,wPLen=sizeof(TMeterPara);
	
	wOffset += 4;
	if((wOffset+wLen)>wPLen)
	{
		Trace("WritePara2越界[A:0x%x][L:%d][PARA_SIZE:%d]",wOffset,wLen,wPLen);
		return;
	}
	wOffset2	= METER_MEM_ADDR+PARA_AREA;
	wTmp	= Crc16(0x6203,(BYTE *)&pPara->WeekStatus,wPLen-4);
	pPara->dwCRC = ((wTmp<<16)+wTmp);	
	eepromWrite(wOffset2,(BYTE*)&pPara->dwCRC,4);
	eepromWrite((WORD)(wOffset+wOffset2),pBuf,wLen);

	//指向备份区
	wOffset2	= METER_MEM_ADDR+PARA_AREA+(SS_END_ADDR-SS_PARA_ADDR);
	eepromWrite(wOffset2,(BYTE*)&pPara->dwCRC,4);
	eepromWrite((WORD)(wOffset+wOffset2),pBuf,wLen);
	FreshPara(FLAG_METER);
}

//初始化部分默认参数
void meterParaDeft(void)
{
TMeterPara *pPara=&MeterPara;

	if(pPara->CurrZero == 0)
		pPara->CurrZero = CURR_ZERO; 
	if(pPara->VolZero == 0)
		pPara->VolZero = 200;       //默认20V
#if(MTP_JC==MJC_33)
	if(pPara->CurrOver == 0)
		pPara->CurrOver = 20000;//额定1.5A,2A
	if(pPara->VolOver == 0)
		pPara->VolOver = 1200;//额定100V
#else
	if(pPara->CurrOver == 0)
		pPara->CurrOver = 60000;//额定5A,6A
	if(pPara->VolOver == 0)
		pPara->VolOver = 2640;//额定220V
#endif
}


#endif
