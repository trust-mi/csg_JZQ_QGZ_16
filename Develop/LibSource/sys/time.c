 ///////////////////////////////////////////////////////////////
//	文 件 名 :time.c
//	文件功能 :有关时间的定义与操作
//	作    者 : 吴成谱
//	创建时间 : 2004年1月15日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

#define HourSeconds        (60*60)		  /*时的总秒数*/
#define DaySeconds         (24*60*60)     /*日的总秒数*/
#define MaxMonth           (31*24*60*60)  /*大月份的总秒数*/
#define MinMonth           (30*24*60*60)  /*小月份的总秒数*/
#define Leap2Month         (29*24*60*60)  /*闰月时二月份的总秒数*/
#define NoneLeap2Month     (28*24*60*60)  /*不闰月时二月份的总秒数*/
#define LeapYearSecond     (366*24*60*60) /*闰年时每年的总秒数*/
#define NoneLeapYearSecond (365*24*60*60) /*不闰年时每年的总秒数*/

DWORD gdwMonthSeconds[12]={MaxMonth,NoneLeap2Month,MaxMonth,MinMonth,MaxMonth,MinMonth,MaxMonth,MaxMonth,MinMonth,MaxMonth,MinMonth,MaxMonth};
DWORD gdwMonthDays[12]={31,28,31,30,31,30,31,31,30,31,30,31};

///////////////////////////////////////////////////////////////
//	函 数 名 : Time2Sec
//	函数功能 : 将时间转换为相对于2000/1/1的秒数
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : DWORD
//	参数说明 : TTime *pT，输入项，
///////////////////////////////////////////////////////////////
DWORD Time2Sec(TTime *pT)
{
DWORD dwSeconds=0;
WORD wYear;
BYTE Mon;
DWORD dwTmp;
	
	if(!TimeIsValid(pT))
	{
		return 0;
	}
	for(wYear=2000;wYear<pT->wYear;wYear++)
	{
		if((wYear%4)==0)
			dwTmp=LeapYearSecond;
		else
			dwTmp=NoneLeapYearSecond;
		dwSeconds+=dwTmp;
	}
	for(Mon=0;Mon<pT->Mon-1;Mon++)
	{//闰年2月秒数在非闰年2月秒数基础上加1天
		if((Mon == 1)&&((pT->wYear%4)==0))
			dwTmp=gdwMonthSeconds[Mon]+24*60*60;
		else
			dwTmp=gdwMonthSeconds[Mon];
		dwSeconds+=dwTmp;
	}
	dwSeconds+=(pT->Day-1)*DaySeconds;
	dwSeconds+=pT->Hour*HourSeconds;
	dwSeconds+=pT->Min*60;
	dwSeconds+=pT->Sec;
	return dwSeconds;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Sec2Time
//	函数功能 : 将相对于2000/1/1的秒数转换为系统时间格式
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwSeconds,相对2000/1/1的秒数
//				TTime *pT，输出项，系统时间地址
///////////////////////////////////////////////////////////////
void  Sec2Time(DWORD dwSeconds,TTime *pT)
{
WORD wYear;
BYTE Mon;
DWORD dwTmp;

	for(wYear=2000;wYear<2100;wYear++)
	{
		if((wYear%4)==0)
			dwTmp=LeapYearSecond;
		else
			dwTmp=NoneLeapYearSecond;
		if(dwSeconds<dwTmp)
			break;
		dwSeconds-=dwTmp;
	}
	pT->wYear = wYear; 
	for(Mon=0;Mon<12;Mon++)
	{
		if((Mon == 1)&&((wYear%4)==0))
			dwTmp=gdwMonthSeconds[Mon]+24*60*60;
		else
			dwTmp=gdwMonthSeconds[Mon];
		
		if(dwSeconds<dwTmp)
			break;
		dwSeconds-=dwTmp;
	}
	pT->Mon=Mon+1; 
	pT->Day=(BYTE)(dwSeconds/DaySeconds+1);
	dwSeconds%=DaySeconds;
	pT->Hour=(BYTE)(dwSeconds/HourSeconds);	
	dwSeconds%=HourSeconds;	
	pT->Min=(BYTE)(dwSeconds/60);
	pT->Sec=(BYTE)(dwSeconds%60);
}

DWORD Time2Min(TTime *pT)
{
	return Time2Sec(pT)/60;
}
 
void  Min2Time(DWORD dwMins,TTime *pT)
{
	Sec2Time(dwMins*60,pT);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Time2Dos
//	函数功能 : 将系统时间格式转换为DOS文件系统的时间格式
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月23日
//	返 回 值 : void
//	参数说明 : TTime *ipT,
//				TDosTime *opDT
///////////////////////////////////////////////////////////////
void Time2Dos(TTime *ipT,TDosTime *opDT)
{
	opDT->wDate=((ipT->wYear%100+20)<<9);          //年转换;
	opDT->wDate+=(ipT->Mon<<5);              //月转换;
	opDT->wDate+=ipT->Day;                     //天转换;

	opDT->wTime=(ipT->Hour<<11);      //小时转换;
	opDT->wTime+=(ipT->Min<<5);     //分钟转换;
	opDT->wTime+=(ipT->Sec/2);      //秒转换;
	opDT->by10Msec = ((ipT->Sec%2)*1000 + ipT->wMSec) /10;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Dos2Time
//	函数功能 : 将DOS型的时间格式转换为本系统的时间格式
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月23日
//	返 回 值 : void
//	参数说明 : TDosTime *ipDT,
//				TTime *opT
///////////////////////////////////////////////////////////////
void Dos2Time(TDosTime *ipDT,TTime *opT)
{
	opT->wYear = ((ipDT->wDate>>9)-20);              //年转换;
	opT->Mon =(BYTE)((ipDT->wDate&0x1E0)>>5);    //月转换;
	opT->Day=(BYTE)(ipDT->wDate&0x1F);            //天转换;
	opT->Hour=(BYTE)(ipDT->wTime>>11);            //小时转换;
	opT->Min=(BYTE)((ipDT->wTime&0x7E0)>>5);   //分钟转换;
	opT->Sec=(BYTE)((ipDT->wTime&0x1F)*2);   //秒转换;
	
	opT->Sec += ipDT->by10Msec / 100;
	opT->wMSec = (ipDT->by10Msec % 100)*10;
	opT->wYear +=2000;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetWeek
//	函数功能 : 获取星期数
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月23日
//	返 回 值 : BYTE 7:周日，1-6，周一至周六
//	参数说明 : TTime *pT
///////////////////////////////////////////////////////////////
BYTE GetWeek(TTime *pT)
{
DWORD dwSecs=Time2Sec(pT);
BYTE byWeek;

	byWeek	= (BYTE)((dwSecs/DaySeconds + 6)%7);
	if(byWeek == 0)
		return 7;
	return byWeek;
}