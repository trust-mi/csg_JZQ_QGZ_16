  ///////////////////////////////////////////////////////////////
//	文 件 名 :SysDog.c
//	文件功能 :
//	作    者 : 吴成谱
//	创建时间 : 2004年2月3日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
// jjy 2014.3.24 1、修改充电状态的同时修改充电开关状态；  
///////////////////////////////////////////////////////////////
#include "Flats.h"
#define MTID_PORTDRIVER		101
#define MAX_TASKRUNTIME		(12*60*1000)  //10分钟

TTime  gSysTime;
extern DWORD dwDogDog;
extern BYTE RstDogFlag;		//复位狗状态
BYTE PowerStatus=PWR_AC;	//PWR_AC交流供电\PWR_DC直流供电\PWR_AC_CHARGING充电 //2014.3.24 jjy
static DWORD dwDogInNum,dwRstTime;
static BYTE DisRstDogFlag;	//禁止复位狗状态

static void OnTimeOut(DWORD dwTimeID);
static void TimeDog(void);
static void ChargeCheck(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : SysDogInit
//	函数功能 : 狗狗头儿的初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void SysDogInit(void)
{
	DisRstDogFlag	= 0;	//禁止复位狗状态
	RstDogFlag		= 0;	//复位狗状态
	dwDogInNum		= 0;	//当前进复位狗的次数
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RstDog
//	函数功能 : 系统复位狗，完成复位监控功能
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void RstDog(void)
{
	if((DWORD)(gdwRunCount-dwRstTime)<10*1000)//10秒
	{
		if(DisRstDogFlag)//禁止复位状态
			return;
	}
	RstDogFlag	= 0;
	HW_ReBoot(0);//硬件复位
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DisRstDogOn
//	函数功能 : 置复位看门狗，禁止系统软复位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void DisRstDogOn(void)
{
	DisRstDogFlag=1;
	dwDogInNum++;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DisRstOff
//	函数功能 : 清复位看门狗，允许系统软复位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void DisRstDogOff(void)
{
	if(dwDogInNum)
		dwDogInNum--;
	if(dwDogInNum == 0)
		DisRstDogFlag=0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TaskDog
//	函数功能 : 任务狗，完成任务死机监控功能
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void TaskDog(void)
{
DWORD dwTaskID,dwTmp;
char Buf[100];
TTask *pTK;
BYTE byTaskRunErr=0;
TPort *pPort;

//0：SYSDOG
	pTK=&gpTask[1];
	for(dwTaskID=1;dwTaskID<Var.wTaskNum;dwTaskID++,pTK++)
	{
		if(pTK->bValid == 0)
			continue;
		if(pTK->dwTxTime)
		{
			if((DWORD)(gdwRunCount- pTK->dwTxTime)>7200000)
			{ //超过120分钟没发数据,可以判定任务异常
				DF_sprintf(Buf,"%s 任务不发报文 %d  %d",pTK->szName,pTK->dwMsgTime, pTK->dwTxTime );
				SystemReset(Buf);
				return;
			}
		}
		if(!pTK->dwRunTime)
			continue;
		if((DWORD)(gdwRunCount-pTK->dwRunTime)<MAX_TASKRUNTIME)
			continue;
		MySleep(100);
		if((DWORD)(gdwRunCount-pTK->dwRunTime)<MAX_TASKRUNTIME)
			continue;
		byTaskRunErr++;
		//如果某个任务连续运行超过20秒钟
		dwTmp	= 0;
		if(pTK->hPort)
		{
			pPort	= (TPort *)pTK->hPort;
			dwTmp	= pPort->Cfg.dwID;
		}
		Trace("%s 任务死机-%x",pTK->szName,dwTmp);
	}
	if(byTaskRunErr)
		SystemReset("任务异常");
}

//创建任务　返回任务ＩＤ
void TK_SysDog(void)
{
	OS_SetTimer(MTID_USER,1000);
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
    OS_Run();
}

void OnTimeOut(DWORD dwTimeID)
{
static DWORD dwDogCnt=0;
	dwDogCnt++;
	//读时间
	TimeDog();
	if((dwDogCnt%2)==0)	
	{//2"计算一次CPU负载
		TaskDog();	//任务监控
	}
	if((dwDogCnt%5) == 0)
	{	
		ChargeCheck();
 	}
	dwDogDog=0;		//清监迭DOG
}

void TimeDog(void)
{
static DWORD dwCnt=0;
DWORD dwSecs;
TTime Time;
	
	dwCnt++;
	GetTime(&Time);
	if(dwCnt>=10)
	{
		dwSecs	= Time2Sec(&Time);
		outdw(MREG_Y2KSECS,dwSecs);
		Var.dwRunTime	= dwSecs/60;
		dwCnt	= dwSecs%10;
	}
	else
	{
		adddw(MREG_Y2KSECS,1);
	}
	memcpy(&gSysTime,&Time,sizeof(TTime));
#if(MTST_HISPEED)
	dwSecs	= Time2Sec(&gSysTime);
	dwSecs += MTST_HISPEED;
	Sec2Time(dwSecs,&gSysTime);
	SetTime(&gSysTime);
#endif
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ChargeCheck
//	函数功能 : 刷新充电状态
//	处理过程 : 
//	备    注 : 
//	作    者 : bst
//	时    间 : 2008年11月13日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ChargeCheck(void)
{
DWORD dwAI;
	
	if(!IsACSupply())
	{
		PowerStatus = PWR_DC;
		if(batInCharging())
			batCharge(OFF);
		return;
	}
	if(!sys_ReadAI(1,&dwAI))
	{
		PowerStatus = PWR_AC;
		if(batInCharging())
			batCharge(OFF);
		return;
	}	
	if(!batInCharging())
	{//非充电状态
		if (dwAI < BAT_V_3)
		{
			batCharge(ON);
			PowerStatus = PWR_AC_CHARGING;
		}
		else
			PowerStatus = PWR_AC;
	}
	else
	{//充电状态
		if (dwAI > BAT_V_FULL)
		{
			batCharge(OFF);
			PowerStatus = PWR_AC;
		}
		else if(PowerStatus != PWR_AC_CHARGING) 
		{
			batCharge(ON);
			PowerStatus = PWR_AC_CHARGING;
		}	
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RstDogOn
//	函数功能 : 打开复位监视狗
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void RstDogOn(void)
{
	if(DisRstDogFlag)//禁止复位状态
	{
		RstDogFlag	= 1;	
		dwRstTime	= gdwRunCount;
		return;
	}
	HW_ReBoot(0);
}
