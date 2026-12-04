///////////////////////////////////////////////////////////////
//	文 件 名 :os.c
//	文件功能 :有关操作系统的一些基本操作
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
static struct _PV_ID
{
	pthread_mutex_t pmt;
	BYTE	byInit;
}gdwPVID[MAX_PVNUM];
extern pthread_key_t g_thread_key;
DWORD t_setreg(DWORD tid, ULONG regnum, ULONG reg_value);
DWORD t_getreg(DWORD tid, DWORD regnum, DWORD *reg_value);
///////////////////////////////////////////////////////////////
//	函 数 名 : Init_PVTab
//	函数功能 : 集中初始化PV操作所需要的资源
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2010年1月1日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Init_PVTab(void)
{
int i;
	
	for(i=0;i<MAX_PVNUM;i++)
	{
		pthread_mutex_init(&gdwPVID[i].pmt, NULLP);
		gdwPVID[i].byInit = 1;
	}				
}

void SM_P(DWORD dwPVID)
{
	if(gdwPVID[dwPVID].byInit)
	{
		pthread_mutex_lock(&gdwPVID[dwPVID].pmt);
	}
}

void SM_V(DWORD dwPVID)
{
	if(gdwPVID[dwPVID].byInit)
	{
		pthread_mutex_unlock(&gdwPVID[dwPVID].pmt);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : MOS_SetTimer
//	函数功能 : OS级设置定时器封装
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 成历返回TRUE，否则FALSE
//	参数说明 : ULONG dwMSTimes, 定时器的时间，单位MS
//				 ULONG events,  定时器的预定事件
//				 ULONG *tmid，输出项：OS返回的定时器句柄
///////////////////////////////////////////////////////////////
BOOL MOS_SetTimer(ULONG dwMSTimes, ULONG events, ULONG *tmid,HPARA hTask)
{
DWORD dwTicks=dwMSTimes/10;
DWORD i;
TTask *pTask = (TTask*)hTask;
DWORD bitmask=EV_TIMERSTART;

#if(MTST_HISPEED)
	dwTicks /= MTST_HISPEED;
	if(dwTicks==0)
		dwTicks=1;
#endif
	//取任务控制块地址
	if(pTask==NULLP)
		pTask = (TTask *)pthread_getspecific( g_thread_key );
	if(pTask->dwMinDelay > dwMSTimes)
		pTask->dwMinDelay = dwMSTimes;
	if(events == EV_DRIVER)
	{
		pTask->TickCount[9]	= 0;
		pTask->TickSetVal[9]= dwTicks;
		pTask->byEV_DRIVEROn= 1;
		return TRUE;
	}
	for(i=0;i<MAX_TIMER;i++)
    {
  		if(events & (bitmask<<i))
		{
			pTask->TickCount[i]	= 0;
			pTask->TickSetVal[i]= dwTicks;
			break;
		}
	}
	return (i<MAX_TIMER);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SethTask
//	函数功能 : 将任务句柄存到系统椎栈中
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hTask 任务句柄
///////////////////////////////////////////////////////////////
void SethTask(HPARA hTask)
{
TTask *p=(TTask *)hTask;

	t_setreg(p->dwTKID,TR_TASK,(DWORD)hTask);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GethTask
//	函数功能 : 获取当前任务句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : HPARA 任务句柄
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GethTask(void) 
{
DWORD dwTmp;

    t_getreg(-1,TR_TASK,&dwTmp);
	return (HPARA)dwTmp;
}

HPARA GethTaskEx(DWORD thtTaskID) 
{
DWORD dwTmp;

    t_getreg(thtTaskID,TR_TASK,&dwTmp);
	return (HPARA)dwTmp;
}

/**************************************************************
 *	函 数 名 : GetTaskByName
 *	函数功能 : 根据任务名获取任务配置
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : jjy
 *	时    间 : 2007年11月30日
 *	返 回 值 : HPARA
 *	参数说明 : char *szTaskName
**************************************************************/
HPARA GetTaskByName(char *szTaskName)
{
int i;
TTask *pTask=gpTask;

	for(i=0;i<Var.wTaskNum;i++,pTask++)
	{
		if(!pTask->bValid)
			continue;
		if(strcmp(szTaskName,pTask->szName) == 0)
			return pTask;
	}
	return NULLP;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SethGy
//	函数功能 : 存当前规约句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hGy 当前规约名柄
///////////////////////////////////////////////////////////////
void SethGy(HPARA hGy)
{
	t_setreg(-1,TR_GY,(DWORD)hGy);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GethGy
//	函数功能 : 获取当前规约句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : HPARA 规约句柄
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GethGy(void)
{
DWORD dwTmp;
    t_getreg(-1,TR_GY,&dwTmp);
	return (HPARA)dwTmp;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SethApp
//	函数功能 : 存当前应用句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hApp 当前应用名柄
///////////////////////////////////////////////////////////////
void SethApp(HPARA hApp)
{
	t_setreg(-1,TR_APP,(DWORD)hApp);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GethApp
//	函数功能 : 获取当前应用句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : HPARA 应用句柄
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GethApp(void)
{
DWORD dwTmp;
    t_getreg(-1,TR_APP,&dwTmp);
	return (HPARA)dwTmp;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : SethPort
//	函数功能 : 保存任务所处端口
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月7日
//	返 回 值 : void
//	参数说明 :
//				HPARA hPort 端口句柄
///////////////////////////////////////////////////////////////
void SethPort(HPARA hPort)
{
	t_setreg(-1,TR_PORT,(DWORD)hPort);
}
///////////////////////////////////////////////////////////////
//	函 数 名 : GethPort
//	函数功能 : 获取当前应用句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : HPARA 应用句柄
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GethPort(void)
{
DWORD dwTmp;
    t_getreg(-1,TR_PORT,&dwTmp);
	return (HPARA)dwTmp;
}

