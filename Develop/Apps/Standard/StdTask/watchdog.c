///////////////////////////////////////////////////////////////
//	文 件 名 :watchdog.c
//	文件功能 :(监控SYSdog任务是否死机、启动系统复位)
//	作    者 : bst
//	创建时间 : 2008年11月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//	2014.6.12 zhj	增加对时钟电池欠压的监测，欠压时使ALARM灯闪烁
///////////////////////////////////////////////////////////////
#include "Flats.h"
extern void RstDog(void);
extern int ioCtrlPhy(void);
DWORD dwDogDog;
BYTE RstDogFlag;  //复位狗状态

void* TK_WatchDog(void *arg)
{
WORD wCount=0;
DWORD dwLastPHYCKTime = 0;

	dwDogDog=0;
	WatchDog(ON);
	while((Var.bySysCtrl&BIT0) == 0)
	{
		MySleep(10);
		gdwRunCount	+= 10;
		wCount++;
		if(dwLastPHYCKTime > 1000*60)
		{
			dwLastPHYCKTime = 0;
#if(MOS_LINUX)
			ioCtrlPhy();
#endif		
		}
		dwLastPHYCKTime += 10;
		if(wCount < 100)
			continue;
		//判断模块是否连接上闪烁
#if(!__WORKSHOP_DEBUG__)
		if(Var.byLogStat&(BIT0|BIT1))//联上主站、闪烁
			LedFlicker(LED_RUN);
		else//常亮
			LedOn(LED_RUN);
#endif
		//判断时钟电池欠压闪烁 
		if(Var.bySysStatus & BIT0)
			LedFlicker(LED_ALARM);
		else//常亮
			LedOff(LED_ALARM);
		wCount	= 0;
		WatchDog(ON);
		if(dwDogDog++>600)
		{//监控 TK_SysDog
			dwDogDog=0;
			Trace("SysDog死机!!!");
			HW_ReBoot(0);
		}
		else if(RstDogFlag )
		{//复位狗监视
			RstDog();
		}
	}
	WatchDog(OFF);
	return NULLP;
}

