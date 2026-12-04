 ///////////////////////////////////////////////////////////////
//	文 件 名 :task.c
//	文件功能 :有关任务的操作
//	作    者 : 王福广
//	创建时间 : 2009年1月5日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"

static HPARA InstallTask_2(char *szTaskName,FV_V TaskEntry,long TaskPri,DWORD dwSysStack,HPARA hPort);
static void OnTimeOut(TTask *pTask,DWORD dwEvents);

extern pthread_key_t g_thread_key;
extern TTask *gpTask;
extern BYTE gbyInit;
///////////////////////////////////////////////////////////////
//	函 数 名 : InstallTask
//	函数功能 : 安装任务并启动该任务
//	处理过程 : 
//	备    注 : 接口类函数
//	作    者 : 王福广
//	时    间 : 2009年1月5日
//	返 回 值 : HPARA 任务句柄
//	参数说明 : TTKI *pTKI 要安装的任务信息
///////////////////////////////////////////////////////////////
HPARA InstallTask(TTKI *pTKI)
{
HPARA hTask;
	
	SM_P(MPV_TASK);
	hTask=InstallTask_2(pTKI->iszName,pTKI->ifTaskEntry,pTKI->iPri,pTKI->idwStackSize,pTKI->ihPort);
	SM_V(MPV_TASK);
	return hTask;
}

void *CreateTask(void * arg)
{
DWORD dwTKID = (DWORD)arg;
TTask *pTask = &gpTask[dwTKID];

	pthread_setspecific( g_thread_key, pTask );
	pTask->dwTKID = dwTKID;
	pTask->bValid = TRUE;
	pTask->tht = pthread_self();
	SethTask( pTask );
	SethPort( pTask->hPort );
	while((Var.bySysInit&BIT0) == 0)MySleep(100);
	if (pTask->pTaskEntry) 
		pTask->pTaskEntry();
    return NULLP;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : InstallTask_2
//	函数功能 : InstallTask的内部处理函数
//	处理过程 : 
//	备    注 : 内部类
//	作    者 : 王福广
//	时    间 : 2009年1月5日
//	返 回 值 : HPARA 任务句柄
//	参数说明 : char *szTaskName, 任务名称
//				FV_H TaskEntry,  任务入口函数地址
//				DWORD TaskPri,   优先级
//				DWORD dwSysStack,堆栈大大小
//				HPARA hPort      所处的端口句柄
///////////////////////////////////////////////////////////////
HPARA InstallTask_2(char *szTaskName,FV_V TaskEntry,long TaskPri,DWORD dwSysStack,HPARA hPort)
{
DWORD rc;
DWORD dwTKID;
TTask *pTask;
pthread_t t;
pthread_attr_t attrt;
int nPolicy;
struct sched_param schParam;

	if(NULLP==TaskEntry)//没有定义该任务
	{
		Trace("%s规约未开放",szTaskName);
		return NULLP;
	}
    //判断是否需要系统动态分配任务号
	for(dwTKID=0;(dwTKID<Var.wTaskNum)&&(dwTKID<MAX_TASK_NUM);dwTKID++)
	{
		if(!gpTask[dwTKID].bValid)
		{
			break;
		}
	}
	if (dwTKID>=MAX_TASK_NUM)
	{
		Trace( "任务数量超上限[%d]", MAX_TASK_NUM );
		return NULLP;
	}
	pTask=&gpTask[dwTKID];
	memset(pTask,0,sizeof(TTask));
	pTask->hPort = hPort;
	pTask->bValid = TRUE;
	pTask->dwMinDelay = 100;//默认任务调度时间100毫秒
	pTask->pTaskEntry = TaskEntry;
	pTask->dwTKID	= dwTKID;
	memcpy( pTask->szName, szTaskName, sizeof(pTask->szName) );
    pTask->szName[sizeof(pTask->szName)-1]='\0';
	//创建任务
	rc = pthread_attr_init(&attrt);
	if (rc)
	{
		Trace("%s pthread_attr_init,err=%d",szTaskName,rc);
		pTask->bValid = FALSE;
        return NULLP;
	}
	//堆栈大小
	dwSysStack	*= sizeof(WORD);
	rc = pthread_attr_setstacksize(&attrt, (PTHREAD_STACK_MIN+dwSysStack));
    if(rc)
    {
		Trace("%s规约创建失败,ID=%d",szTaskName,rc);
		pthread_attr_destroy(&attrt);
		pTask->bValid = FALSE;
        return NULLP;
    }
	//设置分离属性
	rc = pthread_attr_setdetachstate(&attrt, PTHREAD_CREATE_DETACHED);
    if(rc)
	{
		Trace("%s规约创建失败,ID=%d",szTaskName,rc);
		pthread_attr_destroy(&attrt);
		pTask->bValid = FALSE;
        return NULLP;
	}
	//优先级
	rc = pthread_attr_getschedpolicy( &attrt, &nPolicy );
	if (rc==0)
	{
		switch(nPolicy)
		{
		default://不支持，尝试
			nPolicy = SCHED_FIFO;
			rc = pthread_attr_setschedpolicy( &attrt, nPolicy );
			if (rc)
			{//失败
				nPolicy = SCHED_RR;
				rc = pthread_attr_setschedpolicy( &attrt, nPolicy );
				if (rc)
				{//失败
					break;
				}
			}
		//支持优先级
		case SCHED_FIFO:
		case SCHED_RR:
			schParam.sched_priority = TaskPri;
			rc = pthread_attr_setschedparam( &attrt, &schParam );
			if (rc)
			{
				Trace( "优先级设定失败 min[%d],max[%d] cur[%d] rc = %d", 
				sched_get_priority_min(nPolicy), sched_get_priority_max(nPolicy), TaskPri, rc );
			}
			break;
		}
	}
	rc = pthread_create( &t, &attrt, CreateTask, (void*)dwTKID );
	pthread_attr_destroy(&attrt);
    if(rc)
    {
		Trace("%s规约创建失败,ID=%d",szTaskName,rc);
		pTask->bValid = FALSE;
        return NULLP;
    }
	//把任务号登记到任务的便栈寄存器
	if(dwTKID>=Var.wTaskNum)
		Var.wTaskNum++;
	return (HPARA)pTask;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OS_OnCommand
//	函数功能 : 向系统内核注册消息处理函数
//	处理过程 : 
//	备    注 : 接口类
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwCMDID,消息ID
//				HPARA fFun,  处理消息的函数入口
///////////////////////////////////////////////////////////////
void OS_OnCommand(DWORD dwCMDID,HPARA fFun)
{
TTask *pTask;

	if(dwCMDID>=MAX_MSGCMD)
		return;
	pTask=(TTask *)GethTask();
	switch(dwCMDID)
	{
	case MCMD_ONTIMEOUT:
		pTask->OnTimeOut=(FV_D)fFun;
		break;
	case MCMD_ONDRIVER:
		pTask->OnDriver =(FV_V)fFun;
		break;
#if(MFUN_MSG)
	case MCMD_ONMESSAGE:
		pTask->OnMessage =(FV_V)fFun;
		break;
#endif
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OS_Run
//	函数功能 : 启动OS内核真正调度该任务
//	处理过程 : 
//	备    注 : 接口类
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hTask 任务句柄
///////////////////////////////////////////////////////////////
void OS_Run(void)
{
TTask *pTK=(TTask *)GethTask();
DWORD dwEvents=0;

	while (1)  
	{
		pTK->dwRunTime = 0;
		outdw(MREG_LASTTASK,0xFF);
		ev_receive(0xFFFFFFFF, EV_WAIT|EV_ANY, 0, &dwEvents);
		outdw(MREG_LASTTASK,pTK->dwTKID);
		pTK->dwRunTime = gdwRunCount;
		T_Dispatch(pTK,dwEvents);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OS_SetTimer
//	函数功能 : 设置定时器
//	处理过程 : 
//	备    注 : 接口类
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL
//	参数说明 : 
//				DWORD dwTimerID, 定时器ID
//				DWORD dwMSTime，定时间隔，单位MS
///////////////////////////////////////////////////////////////
BOOL OS_SetTimer(DWORD dwTimerID,DWORD dwMSTime)
{
TTask *pTask=(TTask *)GethTask();
DWORD bitmask=EV_TIMERSTART;
DWORD i;    
DWORD dwID;

	if(dwTimerID == MTID_DRIVER)
	{
		MOS_SetTimer(dwMSTime,EV_DRIVER,&dwID, pTask);
		return TRUE;
	}	
	for(i=0;i<MAX_TIMER;i++)
    {
		if(pTask->Timer[i].IsUsing && (pTask->Timer[i].dwTimerID ==dwTimerID))
			OS_KillTimer(dwTimerID);
	}
	for(i=0;i<MAX_TIMER;i++)
	{
		if(!pTask->Timer[i].IsUsing)
        {
            bitmask <<= i;
 			if(!MOS_SetTimer(dwMSTime,bitmask,&dwID,pTask))
				return FALSE;
			
			pTask->Timer[i].hTimer=dwID;
            pTask->Timer[i].dwTimerID = dwTimerID;
            pTask->Timer[i].IsUsing = TRUE;
            return TRUE;
        }
    }
	return FALSE;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : OS_KillTimer
//	函数功能 : 取消定时器
//	处理过程 : 
//	备    注 : 接口类
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hTask, 任务句柄
//				DWORD dwTimerID 定时器ID
///////////////////////////////////////////////////////////////
void OS_KillTimer(DWORD dwTimerID)
{
TTask *pTask=(TTask *)GethTask();
DWORD i;
	
	for(i=0;i<MAX_TIMER;i++)
    {
		if(!pTask->Timer[i].IsUsing)
			continue;
		if(pTask->Timer[i].dwTimerID != dwTimerID)
			continue;
		pTask->Timer[i].IsUsing = FALSE;
		return ;
    }
}

///////////////////////////////////////////////////////////////
//	函 数 名 : T_Dispatch
//	函数功能 : 消息解析
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hTask, 任务名柄
//				DWORD dwEvents 事件标志
///////////////////////////////////////////////////////////////
void T_Dispatch(HPARA hTask,DWORD dwEvents)
{
TTask *p=(TTask *)hTask;
	
	if(dwEvents&EV_MESSAGE)
	{
		if(p->OnMessage)
			p->OnMessage(); 
	}
	if(dwEvents&EV_DRIVER)
	{
		p->OnDriver(); 
	}
	if(dwEvents&0xFF)
	{//定时事件
		OnTimeOut(hTask,dwEvents&0xFF);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OnTimeOut
//	函数功能 : 处理定时器事件
//	处理过程 : 
//	备    注 : 内部函数
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : TTask *pTask,任务句柄
//				DWORD dwEvents，事件标志
///////////////////////////////////////////////////////////////
void OnTimeOut(TTask *pTask,DWORD dwEvents)
{
DWORD bitm=EV_TIMERSTART;
DWORD i;

	for(i=0;i<MAX_TIMER;i++)
	{
		if(dwEvents & bitm)
		{
			pTask->OnTimeOut(pTask->Timer[i].dwTimerID ); 
			dwEvents^=bitm;
			if(dwEvents==0)
				return;
		}	
		bitm <<= 1;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OS_Quit
//	函数功能 : 任务退出
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hTask 任务句柄
///////////////////////////////////////////////////////////////
void OS_Quit(void)
{
TTask *pTK=(TTask *)GethTask();

	Trace("任务退出");
	pTK->bValid	= FALSE;
	pthread_exit(0);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StdTaskEntry
//	函数功能 : 标准任务入口
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年8月30日
//	返 回 值 : void
//	参数说明 : FB_V fInit, 初始化函数入口
//				 DWORD dwAppMemSize,分配的内存大小
///////////////////////////////////////////////////////////////
void StdTaskEntry(FB_V fInit, DWORD dwAppMemSize)
{
	if(AppCreate(dwAppMemSize,0)!=TRUE)
	{
		AppDelete();
		return;
	}
	if(fInit)
	{
		if(fInit()!=TRUE)
		{
			AppDelete();
			return;
		}
	}
	OS_Run();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ev_receive
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年10月26日
//	返 回 值 : ULONG
//	参数说明 : ULONG events,
//				 ULONG flags,
//				 ULONG timeout,
//				 ULONG *events_r
///////////////////////////////////////////////////////////////
ULONG ev_receive(ULONG events, ULONG flags, ULONG timeout, ULONG *events_r)
{
DWORD dwNo;
DWORD bitmask=EV_TIMERSTART;
TTask *pTask;

	*events_r = 0;
	while(1)
	{
		pTask = (TTask*)pthread_getspecific( g_thread_key );
		MySleep(pTask->dwMinDelay);
		if(pTask->byEV_DRIVEROn)
		{
			pTask->TickCount[9]	+= pTask->dwMinDelay/10;
			if(pTask->TickCount[9] >= pTask->TickSetVal[9])
			{
				pTask->TickCount[9]	= 0;
				*events_r	|= EV_DRIVER;
			}
		}
		for(dwNo=0;dwNo<MAX_TIMER;dwNo++)
		{
			if(pTask->Timer[dwNo].IsUsing)
			{
				pTask->TickCount[dwNo]+=pTask->dwMinDelay/10;
				if(pTask->TickCount[dwNo] >= pTask->TickSetVal[dwNo])
				{
					pTask->TickCount[dwNo]	= 0;
					*events_r	|= bitmask<<dwNo;
				}
			}
		}
		if(pTask->dwUCosEvent)
		{
			pTask->dwUCosEvent	= 0;
			*events_r	|= EV_MESSAGE;
		}
		if(*events_r)
			break;
	}
	return 0;
}

DWORD t_setreg(DWORD tid, ULONG regnum, ULONG reg_value)
{
TTask *pTask = NULLP;
	if (tid >= MAX_TASK_NUM)
		pTask = (TTask*)pthread_getspecific( g_thread_key );
	else
		pTask = &gpTask[tid];
	if (NULLP== pTask)
		return 1;
	pTask->TaskReg[regnum] = reg_value;
	return 0;
}

DWORD t_getreg(DWORD tid, DWORD regnum, DWORD *reg_value)
{
TTask *pTask=NULLP;

	if(tid >= MAX_TASK_NUM)
		pTask = (TTask*)pthread_getspecific( g_thread_key );
	else
		pTask = &gpTask[tid];
		
	if(NULLP == pTask)
	{
		*reg_value	= 0;
		return 1;
	}
	*reg_value = pTask->TaskReg[regnum];
	return 0;
}

DWORD ev_send(DWORD tid, DWORD events)
{
TTask *pTask;
	
	if(tid >= MAX_TASK_NUM)
		return 0xffffffff;

	pTask = &gpTask[tid];
	pTask->dwUCosEvent = events;
	return 0;
}

