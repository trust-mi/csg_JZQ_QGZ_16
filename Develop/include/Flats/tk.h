/*===============================================
//
//有关系统的应用接口
//
===============================================*/
#ifndef __CTASK_H_
#define __CTASK_H_
#if(MOS_MSVC)
#include "VLinuxTypes.h"
#else
#include <pthread.h>
#include <sys/fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <termios.h>
#include <limits.h>
#include <dirent.h>
#include <unistd.h>
#include <utime.h>
#include <asm/ioctl.h>
#include <sys/reboot.h>
#include <linux/rtc.h>
#include <net/if.h>
#include <net/route.h>
#include <net/if_arp.h>
#include <signal.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/time.h>
//#include <stdlib.h>
//#include <fcntl.h>
#include<sys/mman.h>
#endif
#include <stdio.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define	TASK_USR_START	2			//系统预留
#define	MAX_TASK_NUM	30
#define MAX_TIMER       8			//最大为8

#define EV_TIMERSTART   (1<<0)		//定时器对应的起始事件位
#define	EV_TIMERSTOP	(1<<MAX_TIMER)	
#define EV_DRIVER		(1<<9)		//驱动程序事件
#define EV_MESSAGE		(1<<10)		//消息事件

#define	FLAG_TK_GYDBASE (1<<0)
#define	FLAG_TK_PORT	(1<<1)

#if(MFUN_MSG)
typedef struct _TMsg{
	DWORD dwSTKID;					//发送方任务ID
	DWORD dwMsgID;					//消息名称
	DWORD adwArgs[512];				//消息参数
}TMsg;

///////////////////////////////////////////////////////////////
//	函 数 名 : PostMsg
//	函数功能 : 发送消息
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年3月7日
//	返 回 值 : void
//				dwDTKID--目标任务ID
///////////////////////////////////////////////////////////////
void PostMsg(DWORD dwDTKID,TMsg *pMsg);
BOOL RecMsg (TMsg *pMsg);
void ClrMsgBuf(void);
#endif

typedef struct _TTimer{
    DWORD 	hTimer;                 /*PSOS返回的定时器号*/
    DWORD   dwTimerID;              /*程序设置的定时器名称*/
    BOOL	IsUsing;                /*该定时器是否使用标志*/
}TTimer;

#define MAX_MESSAGE_NUM		3

typedef struct _TTask{
	BOOL		bValid;
	char		szName[30];			//任务名称
	HPARA       hPort;				//任务所依附的端口

	DWORD       dwRunTime;  
	DWORD       dwMsgTime;			//最后一次消息的时间,用于临控不发消息的情况死机
	DWORD       dwTxTime;			//最后一次发送的时间,用于临控发送死机

	BYTE		byPri;
	BYTE		byOrgPri;
	pthread_t	tht;				//任务对应的线程ID
	DWORD       dwTKID;				//gpTask 下标

    DWORD       dwMsgReadPtr;		//消息的读指针
    DWORD       dwMsgWritePtr;		//消息的写指针
    TMsg		Message[MAX_MESSAGE_NUM+1]; //消息区
    TTimer		Timer[MAX_TIMER];
//操作接口
	FV_D		OnTimeOut;			//定时事件处理入口
	FV_V		OnDriver;			//驱动事件处理入口 
	FV_V		OnMessage;			//驱动事件处理入口 
	
	BYTE		byEV_DRIVEROn;
	DWORD		dwMinDelay;			//最小任务延时
	DWORD		TickCount[MAX_TIMER+2];
	DWORD		TickSetVal[MAX_TIMER+2];
	DWORD		dwUCosEvent;
	DWORD		TaskReg[8];

	DWORD		dwFlag_Ctrl;
	FV_V		pTaskEntry;
}TTask;

extern TTask *gpTask;
void T_Dispatch(HPARA hTask,DWORD dwEvents);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
