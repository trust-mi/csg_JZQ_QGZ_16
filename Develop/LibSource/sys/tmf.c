///////////////////////////////////////////////////////////////
//	文 件 名 :tmf.c
//	文件功能 :有关时间的一些接口函数
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//	2014.4.23 zhj 
//		1. 给read_rtc函数和write_rtc函数加PV操作保护
//		2. 在GetTime函数中增加对rtc小于2000年的判断，小于2000年时返回2000年，防止时钟异常导致GPRS不上线
//		3. 修改SetTime函数，增加写RTC时的重试和回读功能（该函数已在北京和江苏现场验证）
//	2014.5.22 zhj
//		1. 修改GetTime函数，当Year小于2000时则强制置为2000，避免因此导致终端不上线
///////////////////////////////////////////////////////////////
#include <time.h>
#include "Flats.h"
extern BOOL Win_GetTime(TTime *pT);
extern DWORD gdwMonthDays[];
#if(MOS_LINUX)	
#include <linux/rtc.h>
struct linux_rtc_time {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
}linux_rtc_time;
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : TimeIsValid
//	函数功能 : 判断时间是否有效
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 有效返回TRUE，无效返回FALSE
//	参数说明 : TTime *pTm 系统时间
///////////////////////////////////////////////////////////////
BOOL TimeIsValid(TTime *pTm)
{
    if(pTm->Sec>59) 
		return FALSE;
    if(pTm->Min>59)
		return FALSE;
    if(pTm->Hour>23) 
		return FALSE;
    if((BYTE)(pTm->Mon-1)>=12) 
		return FALSE;
	
	if(pTm->wYear <2000)
		return FALSE;

	if((pTm->wYear%4)==0)
	{
		if(pTm->Mon == 2)
		{
			if((BYTE)(pTm->Day-1)>=29)
				return FALSE;
		}
		else if((BYTE)(pTm->Day-1)>=gdwMonthDays[pTm->Mon-1])
			return FALSE;
	}
	else if((BYTE)(pTm->Day-1)>=gdwMonthDays[pTm->Mon-1])
		return FALSE;
	return TRUE;
}

#if(MOS_LINUX)
///////////////////////////////////////////////////////////////
//	函 数 名 : read_rtc   暂时未用 
//	函数功能 : 读rtc时钟
//	处理过程 : 
//	备    注 : 
//	作    者 : zsm
//	时    间 : 2010年9月26日
//	返 回 值 : BOOL 成功返回TRUE，失败返回FALSE
//	参数说明 : struct linux_rtc_time* rtc_tm RTC时间
///////////////////////////////////////////////////////////////
int read_rtc(struct linux_rtc_time* rtc_tm)
{
int ret, rtc_fd;  

	SM_P(MPV_TIME);
    rtc_fd = open("/dev/rtc0", O_RDWR); 
    if (rtc_fd < 0) 
	{ 
		SM_V(MPV_TIME);
		return 0; 
    } 
     ret=ioctl(rtc_fd, RTC_RD_TIME, rtc_tm); 
    if (ret < 0) 
	{ 
    	close(rtc_fd);
		SM_V(MPV_TIME);
		return 0;
   	 } 
 	close(rtc_fd);
	SM_V(MPV_TIME);
   	return 1;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : write_rtc
//	函数功能 : 设置rtc时钟
//	处理过程 : 
//	备    注 : 
//	作    者 : zsm
//	时    间 : 2010年9月26日
//	返 回 值 : BOOL 成功返回TRUE，失败返回FALSE
//	参数说明 : struct linux_rtc_time* rtc_tm RTC时间
///////////////////////////////////////////////////////////////
int write_rtc(struct linux_rtc_time rtc_tm)
{
int ret, rtc_fd;  

	SM_P(MPV_TIME);
    rtc_fd = open("/dev/rtc0", O_RDWR); 
    if (rtc_fd < 0) 
	{ 
		SM_V(MPV_TIME);
		return 0; 
    } 
    ret=ioctl(rtc_fd, RTC_SET_TIME, &rtc_tm); 
    if (ret < 0) 
	{ 
    	close(rtc_fd);
		SM_V(MPV_TIME);
		return 0;
   	}  
 	close(rtc_fd);
	SM_V(MPV_TIME);
    return 1;
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : GetTime
//	函数功能 : 获取系统时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 成功则返回TRUE，否则返回FALSE
//	参数说明 : TTime *pT 输出项：系统时钟
///////////////////////////////////////////////////////////////
BOOL GetTime(TTime *pT)
{
#if(MOS_MSVC)
static BOOL First=TRUE;
#if(MTST_HISPEED)
	if(!First) 
	{
		memcpy(pT,&gSysTime,sizeof(TTime));
		return TRUE;
	}
#endif
	First=FALSE;
	Win_GetTime(pT);
	return TRUE;
#elif(MOS_LINUX)
static DWORD dwOldRead=0; 
time_t timep;
struct tm *p;
struct tm time2;
struct linux_rtc_time rtc_tm;
TTime Time;
struct timeval tv2;
time_t newtime;
DWORD dwTime,dwTime2;
	
	time(&timep);
	p = localtime(&timep);
	pT->wYear = p->tm_year+1900;
	if(pT->wYear < 2000)
		pT->wYear	= 2000;
	pT->Mon  = p->tm_mon+1;
	pT->Day  = p->tm_mday;
	pT->Hour = p->tm_hour;
	pT->Min  = p->tm_min;
	pT->Sec  = p->tm_sec;
	pT->wMSec = 0;
	
	if(((DWORD)(gdwRunCount-dwOldRead) > 1800000)&&((pT->Sec>9)&&(pT->Sec<50)))
	{//30
		if(read_rtc( &rtc_tm ))
		{
			Time.wYear = rtc_tm.tm_year+1900;
			Time.Mon = rtc_tm.tm_mon+1;
			Time.Day = rtc_tm.tm_mday;
			Time.Hour = rtc_tm.tm_hour;
			Time.Min = rtc_tm.tm_min;
			Time.Sec = rtc_tm.tm_sec;
			Time.wMSec = 0;
			if(TimeIsValid(&Time))
			{
				dwTime  = Time2Sec(pT);
				dwTime2  = Time2Sec(&Time);
				if(dwTime2 > dwTime)
					dwTime = dwTime2-dwTime;
				else
					dwTime = dwTime-dwTime2;
				if((dwTime<9) && (dwTime>1))
				{
					//dwOldRead = gdwRunCount;
					time2.tm_year= Time.wYear-1900;
					time2.tm_mon = Time.Mon-1;
					time2.tm_mday= Time.Day;
					time2.tm_hour= Time.Hour;
					time2.tm_min = Time.Min;
					time2.tm_sec = Time.Sec;
					newtime  = mktime(&time2);
					tv2.tv_sec  = newtime;
					tv2.tv_usec = 0;
					settimeofday(&tv2, NULL);
				}
			}
		}
		dwOldRead	= gdwRunCount;
	}
	//防时钟异常导致GPRS不上线
	if(gdwRunCount > 60000)
	{
		if(pT->wYear < 2000)
			pT->wYear = 2000;
	}
	return TRUE;
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetTime
//	函数功能 : 设置系统时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL
//	参数说明 : HPARA hTask,
//				TTime *pT 
///////////////////////////////////////////////////////////////
BOOL SetTime(TTime *pT )
{
	TTime tTime;
#if(MOS_MSVC)
	if( GetTime(&tTime) ) //记录对时时间
		Var.dwSetTime=Time2Min(&tTime);
	return TRUE;
#else
	struct linux_rtc_time rtc_tm; //起初我用tm结构体设置rtc，而实际tm里比linux_rtc_time多出两项，导致设置rtc不成功
	struct tm time;
	struct timeval tv2;
	time_t newtime;
	DWORD dwTime,dwTime2;
	BYTE byReTimes=10;
	struct linux_rtc_time rtc_tm2;
	TTime tTime2;
#if( !MTST_HISPEED )
	Trace("对钟:%4d-%2d-%2d,%02d:%02d:%02d.%03d",
		pT->wYear,pT->Mon,pT->Day,pT->Hour,
		pT->Min,pT->Sec,pT->wMSec);
#endif	
	
	if(TimeIsValid(pT)!=TRUE)
	{
		return FALSE;
	}
	
	if( GetTime(&tTime) ) //记录对时时间
		Var.dwSetTime=Time2Min(&tTime);
	
	dwTime		= Time2Sec(pT);
	time.tm_year= pT->wYear-1900;
	time.tm_mon	= pT->Mon-1;
	time.tm_mday= pT->Day;
	time.tm_hour= pT->Hour;
	time.tm_min = pT->Min;
	time.tm_sec = pT->Sec;
	newtime		= mktime(&time);
    tv2.tv_sec  = newtime;
    tv2.tv_usec = 0;
    if (settimeofday(&tv2, NULL) == -1) 
		return FALSE;
	//写硬件时钟
	
    rtc_tm.tm_year	= pT->wYear-1900;
    rtc_tm.tm_mon	= pT->Mon-1;
    rtc_tm.tm_mday	= pT->Day;
    rtc_tm.tm_hour	= pT->Hour;
    rtc_tm.tm_min	= pT->Min;
    rtc_tm.tm_sec	= pT->Sec; 
	
	while(byReTimes--)
	{
		if(!write_rtc(rtc_tm))
			continue;
		if(!read_rtc(&rtc_tm2))
			continue;
		tTime2.wYear = rtc_tm2.tm_year+1900;
		tTime2.Mon = rtc_tm2.tm_mon+1;
		tTime2.Day = rtc_tm2.tm_mday;
		tTime2.Hour = rtc_tm2.tm_hour;
		tTime2.Min = rtc_tm2.tm_min;
		tTime2.Sec = rtc_tm2.tm_sec;
		tTime2.wMSec = 0;
		dwTime2 = Time2Sec(&tTime2);
		if(Abs(dwTime2-dwTime) <= 2)
		{
			Var.dwSetTime	= gdwRunCount;
			outdw(MREG_Y2KSECS,dwTime);
			memcpy(&gSysTime,pT,sizeof(TTime));
			return TRUE;
		}
	}
	return FALSE;
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TimeComp
//	函数功能 : 时间比较
//	处理过程 : 
//	备    注 : 
//	作    者 : bst
//	时    间 : 2008年11月14日
//	返 回 值 : long >0 ==0 <0
//	参数说明 : TTime *pT1,
//				TTime *pT2
///////////////////////////////////////////////////////////////
long TimeComp(TTime *pT1,TTime *pT2)
{
DWORD dwTime1 = Time2Sec(pT1);
DWORD dwTime2 = Time2Sec(pT2);
DWORD dwRc;

	if(dwTime1 > dwTime2)
	{
		dwRc	= dwTime1 - dwTime2;
		if(dwRc > 0x7FFFFFFF)
			dwRc = 0x7FFFFFFF;
	}
	else
	{
		dwRc	= dwTime2 - dwTime1;
		if(dwRc > 0x7FFFFFFF)
			dwRc = 0x7FFFFFFF;
		dwRc	= 0-dwRc;
	}	
	return (long)dwRc;
}

