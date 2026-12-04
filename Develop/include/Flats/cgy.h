 ///////////////////////////////////////////////////////////////
//	文 件 名 : cgy.h
//	文件功能 : 有关规的头文件
//	作    者 : 
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录 :  
//	2014.5.4 zhj 因抄表数据项增加将宏定义MAX_FLAGNO由128增加到160
///////////////////////////////////////////////////////////////
#ifndef _CGY_H_
#define _CGY_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define MAX_FLAGNO      170

typedef struct _TMPInfo{
	WORD  wMPNo;
	WORD  TimeStamp[MAX_FLAGNO];		//标志位设置的时间椟记	
	BYTE  Flag[MAX_FLAGNO/8];
}TMPInfo;

typedef struct _TGy{
	BYTE  Flag[MAX_FLAGNO/8];
	BYTE  SFlagMap[MAX_FLAGNO/8];

	BYTE  RetryCnt;						// 重发计数
	BYTE  byMode;						//规约运行模式

	BYTE  byJLFlag;						//级联标志
	BYTE  byJLCanel;					//级联延时取消标识
	DWORD dwOldJLTime;					//上次级联时间	
	BYTE  byEnSetTime;					//是否允许对钟
	WORD  wMPNum;						//设备个数---方便编程
	WORD  wNo;							//当前设备---方便编程

	BOOL  DisableUnLock;				//禁止释放控制权标志
	BOOL  bLocked;						//已锁定

	TGyCfg GyCfg;						//规约配置表

	TMPInfo *apDI;						//设备列表
	TMPInfo *pDI;						//当前正在处理的设备信息

	TTx Rx;								//收缓冲区
	TTx Tx;								//发缓冲区

	FD_HD fSearchOneFrame; 
	FV_V fRxMonitor;					//接收管理
	FV_V fTxMonitor;					//发送管理
	FV_D  fOnTimeOut;					//定时管理
}TGy;

BOOL GY_InitDBase(TGy *pGy);
BOOL GY_InitPort(HPARA hGy);
void GY_FreshDBase(TGy *p,DWORD dwPortID);

void OnDriver(void);
DWORD GetSFlagMap(DWORD dwFlagNo);
void  SetSFlagMap(DWORD dwFlagNo);
void  ClearSFlagMap(DWORD dwFlagNo);

extern TSetAdd		tSetAdd;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif



