/*===============================================
//
//有关系统的应用接口
//
===============================================*/
#ifndef _OS_H_
#define _OS_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/*-----------------------------------------------------------------------------------------*/
/* 定义任务的便栈寄存器内容                                                                */
/*-----------------------------------------------------------------------------------------*/
///////////////////////////////////////////////////////////////
//	宏 名 称 : 各任务的系统寄存器定义宏
//	功    能 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月7日
///////////////////////////////////////////////////////////////
#define TR_TASK		0	//任务句柄
#define TR_PORT		1	//端口句柄
#define TR_GY		2	//规约平台句柄
#define TR_APP		3	//应用句柄

/*---------------------------------------------------------------------*/
/* ev_receive() Definitions                                            */
/*---------------------------------------------------------------------*/
#define EV_NOWAIT       0x00000001  /* Don't wait for events */
#define EV_WAIT         0x00000000  /* Wait for events */
#define EV_ANY          0x00000002  /* Wait for ANY of desired bits */
#define EV_ALL          0x00000000  /* Wait for ALL of desired bits */


/*自封装OS函数*/
void Init_PVTab(void);  //初始化PV操作

BOOL MOS_SetTimer(ULONG dwMSTimes, ULONG events, ULONG *tmid,HPARA hTask);

ULONG ev_receive(ULONG events, ULONG flags, ULONG timeout, ULONG *events_r);
ULONG ev_send(ULONG tid, ULONG events);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
