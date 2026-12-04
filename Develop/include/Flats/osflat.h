#ifndef _OS_FLAT_H_
#define _OS_FLAT_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
//PV操作								   
//========================================/
#define MPV_TASK		0   //任务专用PV	
#define MPV_LOGINFO		1   //LOGERR专用PV	
#define MPV_MEM			2   //MEM专用PV
#define MPV_NVMEM		3   //MEM专用PV
#define MPV_MEMFREE		4   //MEMFREE专用PV
#define MPV_TIMESET		5   //辅助对时专用PV
#define MPV_TIME		6   //时钟驱动专用PV
#define MPV_HIS			7   //历史AI
#define	MPV_MP			8
#define MPV_EEPROM		9	 
#define	MPV_YXINPUT		10	//遥信输入
#define MPV_WRITE_FILE	11	//写文件
#define	MPV_AD			12
#define	MPV_SYS			13	
#define	MPV_MODULE		14	
#define	MPV_ZBPORT		15		
#define	MPV_METEREVENT	16	//电表事件
#define MPV_485SK		17  //485搜表
#define MPV_ALM			18	//告警 
#define MPV_EVENT		19	//事件  	
#define MPV_JL			20	//级联
#define MAX_PVNUM		21	//PV操作总数	

#define MAX_MSGCMD		5
#define MCMD_ONTIMEOUT	1	//定时事件
#define MCMD_ONDRIVER	2	//驱动事件
#define MCMD_ONMESSAGE	3	//消息事件

typedef struct _TTKI{
	char *iszName;
	FV_V ifTaskEntry;
	DWORD iPri;
	DWORD idwStackSize;
	HPARA ihPort;
}TTKI;

typedef struct _TTaskRunInfo{
	DWORD dwStackSize;		//任务堆栈大小
	DWORD dwUsedStackSize;	//任务已用堆栈大小
	DWORD dwSwitchNum;		//切换次数
	char  szName[16];		//任务名称
}TTaskRunInfo;

HPARA InstallTask(TTKI *pTKI);
void InstallWeihuTasks(void);
void InstallAllTask(void);
void InstallDrvTasks(void);

void SM_P(DWORD dwPVID);
void SM_V(DWORD dwPVID);

BOOL OS_SetTimer(DWORD dwTimerID,DWORD dwMSTime);//设置定时器
void OS_KillTimer(DWORD dwTimerID);//取消定时器
void OS_OnCommand(DWORD dwCMDID,HPARA fFun);

BOOL GetTaskInfo(BYTE byPrio,TTaskRunInfo *pTaskInfo);
BYTE GetCPUUsed(void);
void CheckRootTask(void);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
