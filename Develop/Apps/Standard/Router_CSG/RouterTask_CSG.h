//////////////////////////////////////////////////////////////////////////
//	文 件 名 : RouterTask_CSG.h
//	文件功能 : 路由任务头文件
//	作    者 : 张顺
//	创建时间 : 2017年1月4日
//	项目名称 ：广东电网2016规范
//////////////////////////////////////////////////////////////////////////
#ifndef _ROUTERTASK_CSG_H_
#define _ROUTERTASK_CSG_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#if(MT_MODULE == MT_DF6203_JZQ)
typedef enum TASK_RESULT
{
	TK_ERR = 0, 
	TR_SENDING, 
	TR_CAN_SEND, 
	TR_LESS_INTVL, 
	TR_SEND_NEW, 
	TR_PREV 
} TASK_RESULT;

typedef enum TASK_PRI
{
	TASK_PRI_0 = 0, 
	TASK_PRI_1, 
	TASK_PRI_2, 
	TASK_PRI_3, 
} TASK_PRI;

typedef enum TASK_STA
{
	TASK_SUCC = 0,			//成功
	TASK_NOACK,				//从节点无响应
	TASK_ILLEGAL,			//数据不合法
	TASK_OTHER = 0xFFFF,	//其他错误
} TASK_STA;
//////////////////////////////////////////////////////////////////////////
#if(!__arm)
#pragma pack(1)
#endif

typedef struct
{
	WORD  wMSF;
	WORD  w97DI;
	DWORD dw07DI;
}PACK TDICfg_CSG;

typedef struct 
{
	WORD	wID;
	BYTE	byTaskMode;
	WORD	wTimeOut;
	BYTE	byLen;
}PACK DATA_TASK;

typedef struct
{
	BYTE	 byS68;	//起始68字符
	DWORD	 dwAddr;//地址
	WORD	 wAddEx;//扩展地址
	BYTE	 byE68;	//结束68字符
	BYTE	 byCtrl;//控制字
	BYTE	 byDLen;//数据域长度
}PACK T645Fm;

typedef struct
{
	BYTE	 byS68;	//起始68字符
	DWORD	 dwAddr;//地址
	WORD	 wAddEx;//扩展地址
	BYTE	 byE68;	//结束68字符
}PACK T645Head;

typedef struct
{
	BYTE	 byCS;
	BYTE	 byE16;	
}PACK T645Tail;

#if(!__arm)
#pragma pack()
#endif
//////////////////////////////////////////////////////////////////////////
BOOL SetCJTaskFlag(WORD wMPNo,BYTE byFlag);
WORD GetCJMP(void);
void Task_Send(WORD wTaskNo,WORD wMPNo);
BOOL Task_Check(WORD wTaskNo);
void Task_Init(void);
BOOL AddTask(HPARA pData,WORD wLen,BYTE *pSrc,BYTE *pDes);
BOOL IsHaveTask(WORD wMPNo);
#endif

#ifdef __cplusplus
#if __cplusplus
#endif
#endif

#endif
