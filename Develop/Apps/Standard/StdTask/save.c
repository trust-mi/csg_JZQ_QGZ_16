#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : save.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 : 版本管理
//	操作系统 : 
//	备    注 : 
/*	历史记录 : 
zd  2015年9月30日 终端上电后进行保电检查，若处于保电解除，则将终端保电，十分钟之后自动解除。若终端处于掉线状态，终端自动保电，上线后自动解除
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#define MTID_YX			101				//遥信采集	
DWORD gdwTDMPS,gdwCJMPSOK;//发生停电、抄读结束
extern TSysData* gpSysData;
extern void grpFreshDataDaemon(void);
extern void CtrlDaemon(void);
BYTE gbyFreshTDSta=0;
DWORD gadwFreshTDSta[2];
extern DWORD gdwMonthDays[];
extern WORD gWPortStat;
static void _dataFresh(void)
{//定时数据刷新
	sysFreshDaemon();
	grpFreshDataDaemon();
	mpFreshDataDaemon();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : sys_PowerBD
//	函数功能 : 上电检查上次保电状态
//	处理过程 : 终端上电前15分钟或者终端处于离线状态，若终端上电之前是非保电，则将终端保电
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2015年9月4日
//	返 回 值 : void
//	参数说明 :  void 
///////////////////////////////////////////////////////////////
static void sys_PowerBD(void)
{
#if((MD_CSG2015 == YES)&&(MT_DF6203_FK == MT_MODULE))
BYTE byBDFlag;
DWORD dwNowTime = indw(MREG_Y2KSECS);
static DWORD dwUnLogCount = 0;
BOOL bLog = TRUE;
	
	if(!(((Var.byLinkStat & BIT1)&&(Var.byLogStat & BIT1))||((Var.byLinkStat & BIT0)&&(Var.byLogStat & BIT0))))
	{//终端不在线
		bLog = FALSE;	
		if(gpSysData->byBDFlag == 0x1F)
		{//人为保电解除，给2分钟的时间
			if(dwUnLogCount == 0)
				dwUnLogCount = dwNowTime;
			if((dwNowTime-dwUnLogCount)>(2*60))//持续掉线2分钟
			{
				gpSysData->byBDFlag = 0;
				dwUnLogCount		= 0;
			}
		}
	}
	if(((dwNowTime - gpSysData->dwStartTime) > 15*60)&&(bLog))
	{
		if(gpSysData->byBDFlag == 0xF1)
		{//上次是保电状态
			sys_BDCtrl(OFF);				
			gpSysData->byBDFlag = 0;
		}
	}
	else 
	{
		if(sys_CSGGetStatus(0,&byBDFlag))
		{
			if ((0 == byBDFlag) //未处于保电状态
				&&(gpSysData->byBDFlag != 0x1F))//非人为保电解除
			{//进入自动保电状态
				if(gpSysData->byBDFlag == 0)
				{
					gpSysData->byBDFlag = 0xF1;
					sys_BDCtrl(ON);					
				}
			}
		}
	}	
#endif
}

static void _dataSave(void)
{
static DWORD dwOldTime=0;

	if(dwOldTime != Var.dwRunTime)
	{//1分钟分钟进一次		
		dwOldTime	= Var.dwRunTime;
		//存贮终端本身设备数据
		sys_SaveAI(dwOldTime);
		//存贮测量点数据
		mpSaveData(dwOldTime);
		//总加组存贮数据
		grpSaveData(dwOldTime);
		if(gbyFreshTDSta & BIT0)
		{//日冻结补存跨日停电时间
			if(gpSysData->DData.Sta[6] == 0)
			{//保存当前日
				gpSysData->DData.Sta[6]	= gadwFreshTDSta[0];
				gbyFreshTDSta	&= ~BIT0;
			}			
		}	
		if(gbyFreshTDSta & BIT1)
		{//月冻结补存跨月停电时间
			if(gpSysData->MData.Sta[6] == 0)
			{//保存当前日
				gpSysData->MData.Sta[6]	= gadwFreshTDSta[1];
				gbyFreshTDSta	&= ~BIT1;
			}						
		}
		//更新NVRAM
		if(dwOldTime%1440 == 2)	
			mpDataNvRam2File();	
	}
}

void PowerDaemon(void)
{//0x5A-交流、0xA5-直流
static DWORD dwLastStopTime=0,dwLastStartTime=0;
static BYTE byCount=0;
DWORD dwTmp;
BOOL bAc=TRUE; 
#if(MD_CSG2015)
#define SECS_JUDGE 60
#else
#define SECS_JUDGE 6
#endif
BYTE byI;
TSysCfg *pSysCfg=&gSysCfg;

	if(IsACSupply())
	{
		long nV[3] = {0};		
		long nRatedV,nMaxV=0;
		long nRateCur;

		Var.OldRunTime.dwTime	= indw(MREG_Y2KSECS);
		byCount++;
		if(byCount >= 10)
		{
			byCount	= 0;
			if(!(Var.bySysCtrl& BIT0))	//未处于复位保存状态
				eepromWriteOldRunTime(&Var.OldRunTime);	
		}
		GetRatedCurVol(0,&nRatedV,&nRateCur);
		for(byI = 0; byI < 3; byI++)	
		{
			if(mpReadAI(0,byI,&nV[byI]))
			{//获取电压与电流
				if(nMaxV < nV[byI])
					nMaxV = nV[byI];
			}
		}
		if((nMaxV < (6*nRatedV)/10)&&nMaxV)
		{//小于启动电压
			bAc	= FALSE;
		}
	}
	else
	{
		byCount		= 0;
		bAc			= FALSE;		
	}		
	if(!bAc)
		dwLastStartTime	= gdwRunCount;
	else if(pRI->byACDCFlag != 0x5A)
	{//已处于停电状态
		dwTmp	= (DWORD)(gdwRunCount-dwLastStartTime);
		if(dwTmp >= SECS_JUDGE)
		{//快速上电判断（SECS_JUDGE的千分之一）
			if(gpSysData->dwStopTime)
			{//计算停电时间
				TTime Time2,Time;
				DWORD dwTime=0;
				GetTime(&Time2);				
				Sec2Time(gpSysData->dwStopTime,&Time);
				if(TimeComp(&Time,&Time2)<0)
					dwTime	= indw(MREG_Y2KSECS)-gpSysData->dwStopTime;				
				if((Time2.wYear == Time.wYear) 
					&& (Time2.Mon == Time.Mon)
					&& (Time2.Day == Time.Day))
				{//同一天
					dwTime	/= 60;
					gbyFreshTDSta	&= ~BIT0;
				}
				else
				{
					if(indw(MREG_Y2KSECS)/(60*1440)-gpSysData->dwStopTime/(60*1440) > 1)
						dwTime = 1440;
					else
						dwTime	= (23-Time.Hour)*60+(60-Time.Min);
					//需要加到新月份的
					gadwFreshTDSta[0]	= Time2.Hour*60+Time2.Min;
					gbyFreshTDSta	|= BIT0;
				}
				gpSysData->DData.Sta[6] += dwTime;
				if(gpSysData->DData.Sta[6] > 1440)
					gpSysData->DData.Sta[6] = 1440;
				//月数据
				if((Time2.wYear == Time.wYear) 
					&& (Time2.Mon == Time.Mon))
				{
			//..		dwTime	/= 60;               //..zsm 20160507
					gbyFreshTDSta	&= ~BIT1;
				}
				else
				{
					TTime Time3;
					memcpy(&Time3,&Time,sizeof(TTime));
					Time3.Mon++;
					Time3.Day	= 1;
					Time3.Hour	= 0;
					Time3.Min	= 0;
					if(Time3.Mon > 12)
					{
						Time3.Mon	= 1;
						Time3.wYear++;
					}
					dwTime	= Time2Min(&Time3)-Time2Min(&Time);
					gadwFreshTDSta[1]	= (Time2.Day-1)*1440+Time2.Hour*60+Time2.Min;
					gbyFreshTDSta	|= BIT1;
				}
				gpSysData->MData.Sta[6] += dwTime;
				if(gpSysData->MData.Sta[6] > gdwMonthDays[Time.Mon-1]*1440)
				{
					if(Time.Mon == 2)
					{
						if((Time.wYear%4)==0) 
						{
							if(gpSysData->MData.Sta[6] > (gdwMonthDays[Time.Mon-1]*1440+1440))
								gpSysData->MData.Sta[6] = (gdwMonthDays[Time.Mon-1]*1440+1440);
						}
						else
							gpSysData->MData.Sta[6] = (gdwMonthDays[Time.Mon-1]*1440);						
					}
					else
						gpSysData->MData.Sta[6] = (gdwMonthDays[Time.Mon-1]*1440);
				}
			}
			pRI->byACDCFlag = 0x5A;
			gpSysData->dwStartTime	= indw(MREG_Y2KSECS);
	#if(MD_CSG2015)
			mpCSGWriteAlmARD2(0,0x34,gpSysData->dwStartTime,1);
	#endif
			SaveSysNvRam();
#if(!MOS_MSVC)
			sync();
			MySleep(1000);
#endif
		}
	}	
	if(bAc)
		dwLastStopTime	= gdwRunCount;
	else if(pRI->byACDCFlag != 0xA5)
	{		
		dwTmp		= (DWORD)(gdwRunCount-dwLastStopTime)/1000;
		if(dwTmp >= SECS_JUDGE)
		{//生成停电事件			
			pRI->byACDCFlag			= 0xA5;
			gpSysData->dwStopTime	= indw(MREG_Y2KSECS)-SECS_JUDGE;
			Var.OldRunTime.dwTime	= gpSysData->dwStopTime;
			sys_AddSta(7,1);
	#if(MD_CSG2015)
			mpCSGWriteAlmARD2(0,0x33,gpSysData->dwStopTime,1);
	#endif
			eepromWriteOldRunTime(&Var.OldRunTime);	
			paraSaveDaemon(FALSE);
			sysSaveSysInfo();
			SaveSysNvRam();
#if(MT_MODULE == MT_DF6203_FK)			
			if(pSysCfg->byPulsNum)
			{
				for(byI=MP_STARTNO;byI<=MAX_MP_NUM;byI++)
				{
					TMP *pMP;
					pMP	= pGetMP(byI);
					if(pMP->byValid == 0)
						continue;
					if(pMP->byType == MP_PULSE)
						mpFreshPulseData(byI);
				}
			}
#endif
		#if(!MOS_MSVC)
			sync();
			MySleep(1000);
		#endif
		}
	}
}

static void OnTimeOut(DWORD dwTimerID)
{
static DWORD gdwOldRunCount=0;
DWORD dwTmp=gdwRunCount;
DIR *dir;

	if(dwTimerID == MTID_YX)
	{
#if(( MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)&&(MD_LPK101 != YES))
	#if(MT_MODULE == MT_DF6203_FK)
		sysYXReadDaemon();
	#endif
		sysYXDaemon();
		if((Var.bySysInit & BIT1)&&((DWORD)(dwTmp-gdwOldRunCount)>=1000)&&(Var.bySysInit & BIT2))
		{
			gdwOldRunCount	= dwTmp-dwTmp%1000;
		}
#endif
		
		if((dir = opendir("/proc/scsi/usb-storage" )) != NULL)  //存储设备是插上了
		{
			gWPortStat |=BIT7;
			closedir(dir);
		}
		else
			gWPortStat &=(~BIT7);
	}
	else if(dwTimerID == MTID_USER)
	{
		//写参数文件监视
		paraSaveDaemon(TRUE);
		//电源监控
		PowerDaemon();
		//遥控执行
	#if(MAX_YK_NUM)
		CtrlDaemon();
	#endif		
		//定时存贮监控
		if(pRI->byACDCFlag == 0x5A)
		{
			//数据刷新
			_dataFresh();
			_dataSave();
		}	
#if(MT_MODULE == MT_DF6203_FK)
		sys_PowerBD();
#endif
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TK_Save
//	函数功能 : 存储任务
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2013年1月4日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TK_Save(void)
{//根据起机时标志判断起机时是否为直流	
#if((MT_DF6203_FK == MT_MODULE)&&(!MD_LPK101))
	YXInit(); //必须在脉冲初始化之前，否则会出问题
#endif
	gbyFreshTDSta	= 0;
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
	OS_SetTimer(MTID_YX,100); 
	OS_SetTimer(MTID_USER,1000); 
    OS_Run();
}


