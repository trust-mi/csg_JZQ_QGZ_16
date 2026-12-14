//////////////////////////////////////////////////////////////////////////
//	文 件 名 : RouterDriver_CSG.h
//	文件功能 : 路由驱动头文件
//	作    者 : 张顺
//	创建时间 : 2017年1月4日
//	项目名称 : 广东电网2016规范
//////////////////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"
#ifndef _ROUTERDRIVER_CSG_H_
#define _ROUTERDRIVER_CSG_H_
//////////////////////////////////////////////////////////////////////////
#define MAX_FRAME_DEALY		1000		//CPU和模块直接交互的最大延时（不含抄表）
#define MIN_RXFM_SIZE_CSG	8			//报文最小接收长度
#define MAX_CHECKIDTIMES	3			//最大档案同步次数
#define	MAX_DEALIDNUM		10			//单次处理档案参数的档案个数
#define MAX_DEL_NUM			100			//最大待删除从节点数量
#define	MAX_CJTASK_NUM		100			//下行任务总数
#define MIN_TASK_NO			0			//最小任务号
#define MIN_CJTASK_NO		2			//采集任务最小任务号
#define MAX_CJTASK_NO		99			//采集任务最大任务号
#define MAX_TASK_NO			99			//最大任务号
#define BROADTASK_NO		1			//广播任务专用任务号
#define TRANSTASK_NO		0			//透明传输专用任务号
#define MAX_TASK_TIMEOUT	60			//默认任务超时时间..(15*60)
#define NUM_FE				0			//645报文中前导符FE个数
#define DEALY_ID			(30*1000)	//档案更新延时30s
#define	INITERRCNT			3			//初始化错误次数
#define MAX_TRANSLEN_RX		224			//透传接收报文最大长度
#define MAX_TRANSLEN_TX		224			//透传发送报文最大长度
#define MAX_TRANS_TIMEOUT	(90*1000)	//透明传输最长等待时间
#define CYCLE_FRESHINFO		10			//刷新抄表信息周期10s
#define COLLECT_IDLETIME	(15*60*1000)//抄表容错交互时间
#define SEARCH_IDLETIME		(10*60*1000)//搜表容错交互时间
#define	MAXRETRYCNT			3			//最大重试次数
#define MAX_CHECK_TIMEOUT	20			//检查任务超时时间的最大任务数
#define MAX_CORRECT_TIME	(20*1000)	//任务修正时间
#define BROADCAST_TIMEOUT	(30*60*1000)//广播任务执行时间
#define MAX_UPDATE_SIZE		(256)		//文件传输数据包最大长度
//////////////////////////////////////////////////////////////////////////
#if(!__arm)
#pragma pack(1)
#endif

typedef struct  
{
	WORD	wMPNo;								//当前任务对应测量点号
	DWORD	dwStarTime;							//当前任务开始时间，配合超时删除任务使用
	DWORD	dwDI;								//该任务正在抄读的数据标识
	WORD	wTimeOut;							//超时时间
	BYTE	byStatus;							//任务执行状态
	DWORD	dwStatusTime;						//任务状态更新时间
}PACK TaskInfo;

typedef struct 
{
	BYTE		TaskFlag[(MAX_CJTASK_NUM+7)/8];	//当前任务执行情况 0任务未配置，1正在执行任务
	TaskInfo	TInfo[MAX_CJTASK_NUM];			//当前采集信息汇总
}PACK TMpTask;

typedef struct  
{
	BYTE	bySec;
	BYTE	byMin;
	BYTE	byHou;
	BYTE	byDay;
	BYTE	byMon;
	BYTE	byYea;
}PACK DATATYPE_TIME;

typedef struct  
{
	WORD	wTaskID;
	DWORD	dwAddr;
	WORD	wAddr;
	BYTE	byStatus;
}PACK TASK_STATUS;

typedef struct  
{
	DWORD	dwUpDateStartTime;				//升级开始时间
	BYTE	byStep;							//升级步骤
	WORD	wTxSegNo;						//发送段号
	BYTE	byReCnt;						//重试次数
	WORD	wSegSize;						//数据包大小
	WORD	wSegCnt;						//总段数
	DWORD	dwDealStartTime;				//文件处理开始时间
}PACK UpDate;

typedef struct  
{
	char	szFactory[3];					//厂商代码
	char	szChip[3];						//芯片代码
	BYTE	byProRelDate[4];				//通信模块使用的协议发布日期
	BYTE	byChipType;						//芯片类型
	BYTE	byWorkStatus;					//当前工作状态
	BYTE	byInitStatus;					//初始化状态
	BYTE	byCommMode;						//通信方式：1-窄带载波 2-宽带载波 3-微功率无线
	BYTE	byUpdateIdle;					//升级操作等待时间（终端发完最后一个升级数据包后，需要等待模块完成升级的时间长度
	BYTE	bySEQ;							//帧序列号
	BYTE	byRecCtrl;						//接收控制码
	BYTE	byRecSEQ;						//接收SEQ
	BYTE	byCheckTimes;					//无通信检查次数
	WORD	wMainAddr;						//主节点地址
	WORD	wMaxMessSize;					//最大支持的报文长度	
	WORD	wMaxFileSize;					//文件传输支持的最大单个数据包长度	15-F1“文件传输方式1”中支持的最大分包大小
	WORD	wMaxIDNum;						//支持的最大节点数量
	WORD	wIDNum;							//当前从节点数量
	WORD	wMaxRWNum;						//支持单次读写从节点信息的最大数量
	WORD	wVer;							//版本号
	WORD	wTaskNo;						//当前正在处理的任务号
	WORD	wUnCompleteTask;				//未完成任务数量
	DWORD	dwLastResetTime;				//模块复位时间
	DWORD	dwMainAddr;						//主节点地址
	DWORD	dwVerTime;						//版本时间
	DWORD	dwLastCollectTime;				//上次采集时间
	DWORD	dwLastRecTime;					//最后一次接收模块数据时间
	DWORD	dwRxDI;							//接收数据标识
	BOOL	bLogon;							//模块是否登录
	BOOL	bTaskStatus;					//任务状态 TRUE-任务启动 FALSE-任务停止
	BYTE	bySearchType;					//搜表启动类型0-液晶启动 1-手动启动 2-定时启动
	DWORD	dwStarSearchTime;				//搜表开始时间
	BOOL	bStartSearch;					//是否启动搜表
	BOOL	bStopSearch;					//是否停止搜表
	BOOL	bCycleCollect;					//周期采集标志
	WORD	wCollectOkNum;					//采集完成数量
	WORD	wVIPOkNum;						//重点用户采集完成数量
	DWORD	dwStarTime;						//采集开始时间
	DWORD	dwEndTime;						//采集完成时间
	BOOL	bCollectOkFlag;					//采集完成标志
	DWORD	dwFreshIDTime;					//节点参数更新时间
	BOOL	bFreshIDFlag;					//节点参数更新标志
	BYTE	byInitErrCount;					//初始化失败次数
	BYTE	byTransBuf[MAX_TRANSLEN_RX];	//透传接收报文缓冲区
	BYTE	byTransLen;						//透传接收报文长度
	DWORD	dwMetTime[MAX_MP_NUM];			//测量点日历时钟
	WORD	wTimeOut;						//任务超时时间
	BYTE	byTaskCnt;						//抄表任务下发个数
	BOOL	bBroadCast;						//广播任务开关
	WORD	wDealyTime;						//传输延时时间
	BOOL	bPlcCtrl;						//载波端口控制命令
	WORD	wMPNo_Ctrl;						//待执行控制命令的测量点号,0xFFFF为无效测量点号
	BYTE	byCtrlStep;						//控制命令执行步骤
	BYTE	byCtrlCode;						//控制命令
	DWORD	dwTransTime;					//任务开始执行时间
	DWORD	dwCtrlTime;						//操作时间
	TMpTask	MpTask;							//任务信息
	UpDate	UpDateInfo;						//文件传输相关信息
	BOOL	bCurCollect;					//曲线采集标志-96点
	///////分段校时相关///////////
	DWORD		dwLastFDJSTime;				//上次下发分段校时报文的时间
	DWORD		dwMinDelayTime;				//当日最小通信延迟时间
	BYTE		byFDJSNum;					//当前下发校时的次数
	BYTE		byFDJSFlag;					//分段校时下发标志
}PACK TRouter_CSG;

typedef struct
{
	BYTE	byS68;
	WORD	wLen;
	BYTE	byCtrl;
}PACK TRxFm_Head_CSG;

typedef struct
{
	DWORD	dwAddr_SRC;
	WORD	wAddr_SRC;
	DWORD	dwAddr_DST;
	WORD	wAddr_DST;
}PACK Data_Addr_CSG;

typedef struct
{
	BYTE		byAFN;
	BYTE		bySEQ;
	DWORD		dwDI;
}PACK TRxFm_Data_CSG;

typedef struct
{
	BYTE		byCS;
	BYTE		byE16;
}PACK TRxFm_Tail_CSG;

typedef struct
{
	char		szFac[2];		//厂商代码
	char		szChip[2];		//芯片代码
	BYTE		byVerTime[3];	//版本时间
	BYTE		byVer[2];		//版本
}PACK TLocalModuleVerInfo;

typedef struct
{
	BYTE		byCommMode;		//通信模式字
	WORD		wMaxMessSize;	//最大支持的协议报文长度
	WORD		wMaxFileSize;	//文件传输支持的最大单包长度
	BYTE		byUpdateIdle;	//升级操作等待时间
	DWORD		dwMainAddr;		//主节点地址
	WORD		wMainAddr;		//主节点地址
	WORD		wMaxNodeNum;	//支持的最大从节点数量
	WORD		wCurNodeNum;	//当前从节点数量
	WORD		wMaxReadNum;	//支持单次读写从节点信息的最大数量
	BYTE		byProRelDate[3];//通信模块使用的协议发布日期
	char		szFac[2];		//厂商代码
	char		szChip[2];		//芯片代码
	BYTE		byVerTime[3];	//版本时间
	BYTE		byVer[2];		//版本
}PACK TLocalModuleInfo;

typedef struct  
{
	BYTE byAddr[6];
}PACK IDADDR;

typedef struct  
{
	BYTE	byNum;
	IDADDR	ParaArry[MAX_DEALIDNUM];
}PACK IDPARA;

typedef struct  
{
	BYTE byDelNum;
	IDADDR	ParaArry[MAX_DEL_NUM];
}PACK IDDELARRY;

typedef struct
{
	WORD	wContinueTime;	//持续时间
	BYTE	byRetryCnt;		//重发次数
	BYTE	byTimeSlice;	//时间片个数
}PACK Data_Search_Met;

typedef struct 
{
	WORD	wFilePropertie;	//文件性质
	WORD	wFileSegSum;	//文件总段数
	DWORD	dwFileSize;		//文件大小
	char	szFileName[32];	//文件名
	WORD	wCrc16;			//文件总校验
}PACK UpDateFileInfo;

typedef struct 
{
	BYTE	byFilePropertie;//文件性质
	BYTE	byFileID;		//文件ID
	DWORD	dwAddr;			//目的地址
	WORD	wAddr;			//目的地址
	WORD	wSegCnt;		//文件总段数
	DWORD	dwFileSize;		//文件大小
	WORD	wCrc16;			//文件总校验
	BYTE	byTimeOut;		//文件传输超时时间
}PACK TFileTrans;

typedef struct 
{
	WORD	wSegNo;			//文件段号
	WORD	wSegSize;		//文件段长度
	BYTE	byData;			//文件内容
}PACK TTransFileInfo;

typedef struct 
{
	BYTE	byFilePropertie;//文件性质
	BYTE	byFileID;		//文件ID
	DWORD	dwAddr;			//目的地址
	WORD	wAddr;			//目的地址
	WORD	wSegCnt;		//文件总段数
	DWORD	dwFileSize;		//文件大小
	WORD	wCrc16;			//文件总校验
	WORD	wRxSuccCnt;		//已成功接收段数
}PACK TCheckFile;

#if(!__arm)
#pragma pack()
#endif
//////////////////////////////////////////////////////////////////////////
BOOL Init(void);
void TxMonitor(void);
void RxMonitor(void);
void OnTimeOut(DWORD dwTimerID);
DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);
void OpenRouter(void);
BOOL CheckMainID_CSG(void);
TPort *GetRouterPort_CSG(void);
TTx *GetRouterTx_CSG(void);
TRx *GetRouterRx_CSG(void);
TGy *GetRouterGy_CSG(void);
TTask *GetRouterTask_CSG(void);
TRouter_CSG *GetRouterApp_CSG(void);
void RouterPortRxClear(TPort *pPort);
void MakeRTFrame_CSG(BYTE byAfn,DWORD dwDI,BYTE *pBuf,WORD wLen,BYTE *pSrc,BYTE *pDes);
BYTE *RouterRxDirect(DWORD dwTime,BYTE* pResult,DWORD* pdwLen);
void RouterTxDirect(void);
void RouterPortRxClear(TPort *pPort);
BOOL QueryVerInfo(void);
BOOL ModuleCheck(void);
void RecVerInfo(BYTE *pBuf);
void RecRouFrame_CSG(HPARA pBuf);
void Deal_AFN02(HPARA pBuf);
void Deal_AFN03(HPARA pBuf);
void Deal_AFN05(HPARA pBuf);
void Deal_AFN06(HPARA pBuf);
BOOL RouterTxCmd(BYTE byAfn,DWORD dwDI,HPARA pData,WORD wLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr);
void RouterTxCmdEx(BYTE byAfn,DWORD dwDI,HPARA pData,WORD wLen,BOOL bDelay);
BOOL SetMainAddr(void);
BOOL ModuleInit(void);
BOOL RecFrame_ACK(HPARA pBuf);
BOOL StopTask(void);
BOOL QueryMainAddr(void);
BOOL InitTask(void);
BOOL InitIDPara(void);
BOOL DealIDPara(BOOL bFlag,IDPARA *pBuf);
void DelIDPara(IDDELARRY *pBuf);
void ClearAllSynFlag(void);
WORD GetIDNum(void);
IDPARA *pGetIDInfo(WORD wStartNo,BYTE byNum);
BOOL CheckIDPara_CSG(void);
void RecIDNum(BYTE *pBuf);
void RecUpTaskData(BYTE *pBuf);
void RecUpTaskStatus(BYTE *pBuf);
TMP *pGetMPEx_CSG(DWORD dwAddr,WORD wAddrEx);
BOOL StartTask(void);
void DealTask(void);
void SetAllFlag(void);
void DealRecData(BYTE *pBuf,BYTE byLen,WORD wTaskNo);
BOOL SetCJTaskFlag(WORD wMPNo,BYTE byFlag);
void Task_Clean(WORD wTaskNo);
void SendDeviceTime(void);
BOOL IsInWorkTime(void);
BOOL DeleteTask(WORD wTaskNo);
void CheckUnCompleteTask(void);
void RecUnCompleteTask(BYTE *pBuf);
void ClearAllFoundMet(void);
void WriteFoundMet(BYTE *pAddr,BYTE byFlag);
BOOL StartNewSearch(void);
BOOL StopNewSearch(void);
void RecSearchStop(void);
void CheckSearchInfo(void);
void RecSearchInfo(BYTE *pBuf);
void RecSearchRes(BYTE *pBuf);
void ResetCollect_CSG(void);
BOOL IsMp97Drive(WORD wMPNo);
void FreshGatherInfo(void);
void FreshIDPara_CSG(BOOL bThisTime);
WORD GetMPNoByAddr(DWORD dwAddr,WORD wAddrEx);
BOOL pGetRouterInfo_CSG(TRouterInfo_CSG *pRouInfo);
BOOL bTransReadBuf(WORD wMPNo,DWORD dwDI,BYTE *pData,BYTE byDataLen,DWORD dwTimeOut);
BOOL TransparentBuf(BYTE *pTxBuf,BYTE byTxLen,DWORD dwTimeOut,BYTE **pRxBuf,BYTE *pRxLen);
BOOL TransparentDI(WORD wMPNo,DWORD dwDI,BYTE **pRxBuf,BYTE *pRxLen);
void Rec_DD_CSG(BYTE *pData,BYTE byLen,WORD wNo);
void Rec_DayDD_CSG(BYTE *pData, BYTE byLen,WORD wNo);
void Rec_MonDD_CSG(BYTE *pData,BYTE byLen,WORD wNo);
void Rec_DayDTM_CSG(BYTE *pData,BYTE byLen);
void SetDataDIFlag(BYTE byFlag,BYTE byType);
void SetVIPDIFlag(BYTE byType);
DWORD GetSendDI(WORD wMPNo);
WORD DITOMSF(BOOL bDrvType_07,DWORD dwDI);
void Rec_MetDate(BYTE *pData);
void Rec_MetTime(BYTE *pData);
void Rec_MetDateTime(BYTE *pData);
void Rec_CoverInfo(BYTE *pData,BYTE byType);
void Rec_LossVolInfo(BYTE *pData,BYTE byPhase);
void Rec_LossCurInfo(BYTE *pData,BYTE byPhase);
void Rec_TideReversal(BYTE *pData,BYTE byPhase);
void CheckTaskTimeOut(void);
void DealBoradCastTime(WORD wDealyTime);
BYTE Make645BroadCastFrame(BYTE *pBuf,WORD wDealyTime);
BOOL bBroadCastTask(BYTE *pData,BYTE byDataLen,DWORD dwTimeOut);
BOOL bStartFileTrans(BOOL bClear);
BOOL bFileTrans(WORD wSegNo);
BOOL bCheckFile(BOOL bLocalFile);
BOOL IsLocalModuleUpDate(void);
BOOL IsSubNodeUpDate(void);
void DeleteUpDateFile(void);
void WriteNodeInfo(BYTE *pStr);
void RecNodeInfo(BYTE *pStr);
void CheckNodeInfo(void);
void CheckUnknownMet(void);
void RecOverPlatInfo(BYTE *pBuf);
BOOL EnableEventUp(void);
void SetEventDIFlag(void);
void DealPlcCtrl(void);
BYTE Make645CtrlFrame(WORD wMPNo,BYTE byCtrl,BYTE *pBuf,DWORD dwDI);
BOOL bGetMetSta(BYTE *pBuf,WORD *wSta);
void ClearDataFlag(BYTE byFlag,BYTE byType);
void Rec_LostPowerInfo(BYTE *pData,BYTE byLen,BYTE byNo);
WORD bGetCfgDataDI(DWORD dwDI);
void SetLoadInfoFlag(void);
void SetLoadDIFlag(void);
void SetMpGatherFlag(WORD wMPNo,BYTE byCnt,DWORD *pDI);
void SetMpFlagExpand(WORD wMPNo,DWORD id);
void Rec_Load_Mode(BYTE *pData,BYTE byLen);
void Rec_Load_Gap(BYTE *pData,BYTE byLen,BYTE byType);
void Rec_LoadData(BYTE *pData,BYTE byLen,BYTE byType,BYTE byNo);
void WriteMpLoadData(DWORD dwTime,BYTE byType,BYTE byNo,DWORD dwValue,BOOL block);

extern void MDByte2DWW(BYTE* pBuf, DWORD* pdwAddr, WORD* pwAddrEx);
extern void MDDWW2Byte(DWORD dwAddr, WORD wAddrEx,BYTE* pBuf);
extern void InversionBuf(DWORD BufLen, BYTE *pBuf);
extern void Rec_Date(BYTE *pData, BYTE byLen);
extern void Rec_Time(BYTE *pData, BYTE byLen);
extern void Rec_DayDD(BYTE *pData, BYTE byLen,WORD wNo);
extern void Rec_DD(BYTE *pData, BYTE byLen,WORD wNo);
extern void Rec_VCV(BYTE *pData, BYTE byLen,WORD wNo);
extern void Rec_VCI(BYTE *pData, BYTE byLen,WORD wNo);
extern void Rec_PA(BYTE *pData, BYTE byLen,WORD wNo);
extern void Rec_PE(BYTE *pData, BYTE byLen,WORD wNo);
extern void Rec_MonDD(BYTE *pData, BYTE byLen,WORD wNo);
extern void WritePre(DWORD dwNo,DWORD dwValue);
extern BOOL ReadPre(DWORD dwNo,DWORD *pValue);
extern void Sub33(BYTE *pBuf,WORD wLen);
extern WORD WSub33(WORD wData);
extern DWORD DWSub33(DWORD dwData);
extern void csgWriteAlm(WORD wMPNo,TCsgAlm *pAlm);
//////////////////////////////////////////////////////////////////////////
typedef enum
{
	MCHIP_NULL = 0,			//未检测到
	MCHIP_HR,				//中电华瑞（宽带载波）
	MCHIP_TC,				//青岛鼎信（窄带载波）
	MCHIP_FC,				//深圳友讯达（微功率无线）
	MCHIP_UNKNOWN = 0xFF	//未知模块
} MODULETYPE;

typedef enum
{
	CommMode_NULL = 0,		//未知模式
	CommMode_PLC_Narrow,	//窄带载波
	CommMode_PLC_Wide,		//宽带载波
	CommMode_MicroPow_Wire,		//微功率无线
	CommMode_Narrow_MicroPow,	//窄带+微功率无线
	CommMode_Wide_MicroPow		//宽带+微功率无线
} COMMODE;

typedef enum
{
	MODULE_CHECK = 0,
	MODULE_INIT,
	MODULE_READY,
	MODULE_IDLE,
	MODULE_WORK,
	MODULE_STUDY,
	MODULE_UPDATE
} MODULESTATUS;

typedef enum AFN_TYPE
{
	AFN00 = 0x00,
	AFN01,
	AFN02,
	AFN03,
	AFN04,
	AFN05,
	AFN06,
	AFN07,
	AFN08,
	AFN09,
	AFN10 = 0x10,
	AFN11,
	AFN12,
	AFN13,
	AFN14,
	AFNF0 = 0xF0
} AFN_TYPE;

typedef enum 
{
	MAT_INI = 0,
	MAT_OK,
	MAT_NOASW,
	MAT_ERR
} DEAL_RES;

typedef enum 
{
	WORK_COLLECT = 0,
	WORK_SEARCH
} WORKSTATUS;

typedef enum 
{
	SEARCH_STOP = 0,
	SEARCH_NOW
} SEARCHSTATUS;

typedef enum MSF
{
	MSF_DTM=0,MSF_DAP,MSF_DAR,MSF_DRP,MSF_DRR,
	MSF_AP,MSF_AR,MSF_RP,MSF_RR,
	MSF_V,MSF_I,MSF_P,MSF_Q,MSF_PE,MSF_PE0,MSF_SPALL,MSF_I0,
	MSF_AP0,MSF_AP1,MSF_AP2,MSF_AP3,MSF_AP4,
	MSF_AR0,MSF_AR1,MSF_AR2,MSF_AR3,MSF_AR4,
	MSF_RP0,MSF_RP1,MSF_RP2,MSF_RP3,MSF_RP4,
	MSF_RR0,MSF_RR1,MSF_RR2,MSF_RR3,MSF_RR4,
	MSF_VA,MSF_VB,MSF_VC,
	MSF_IA,MSF_IB,MSF_IC,
	MSF_DATE,MSF_TIME,MSF_DATETIME,
	MSF_APR,MSF_APR0,MSF_APR1,MSF_APR2,MSF_APR3,MSF_APR4,
	MSF_MAP,MSF_MAR,MSF_MRP,MSF_MRR,
	MSF_R1,MSF_R2,MSF_R3,MSF_R4,
	MSF_METSTS1,
	MSF_CNT_COVER,MSF_REC_COVER,
	MSF_CNT_LV_A,MSF_CNT_LV_B,MSF_CNT_LV_C,
	MSF_CNT_LC_A,MSF_CNT_LC_B,MSF_CNT_LC_C,
	MSF_CNT_TR_A,MSF_CNT_TR_B,MSF_CNT_TR_C,
	MSF_LP_CNT,MSF_LP_TIME_TOTAL,MSF_LP_TIME_HAPPEN,MSF_LP_TIME_OVER,
	MSF_LOAD_MODE,MSF_LOAD_GAP_1,MSF_LOAD_GAP_2,MSF_LOAD_GAP_3,MSF_LOAD_GAP_4,MSF_LOAD_GAP_5,MSF_LOAD_GAP_6,
	MSF_LOAD_AP,MSF_LOAD_AR,MSF_LOAD_RP,MSF_LOAD_RR,MSF_LOAD_PR,
	MSF_LOAD_R1,MSF_LOAD_R2,MSF_LOAD_R3,MSF_LOAD_R4,MSF_LOAD_RF,
	MSF_LOAD_V,MSF_LOAD_VA,MSF_LOAD_VB,MSF_LOAD_VC,
	MSF_LOAD_I,MSF_LOAD_IA,MSF_LOAD_IB,MSF_LOAD_IC,
	MSF_LOAD_P,MSF_LOAD_P0,MSF_LOAD_PA,MSF_LOAD_PB,MSF_LOAD_PC,
	MSF_LOAD_Q,MSF_LOAD_Q0,MSF_LOAD_QA,MSF_LOAD_QB,MSF_LOAD_QC,
	MSF_LOAD_PE,MSF_LOAD_PE0,MSF_LOAD_PEA,MSF_LOAD_PEB,MSF_LOAD_PEC,
	MSF_LOAD_XL,MSF_LOAD_XLP,MSF_LOAD_XLQ
} MSF;

typedef enum 
{
	LOCAL_UPDATE = 0x11,	//集中器本地通信模块文件
	NODE_UPDATE,			//从节点模块文件
	CLL_UPDATE,				//采集器文件
} UPDATEPROPERTIE;

typedef enum 
{
	BEGAIN_FILE = 0x00,		//文件传输开始
	CLEAR_FILE,				//清除升级文件
	START_FILE,				//启动文件传输
	TRANS_FILE,				//传输文件内容
	CHECK_FILE,				//查询文件
	DEAL_FILE,				//文件处理
	OVER_FILE,				//文件传输结束
	EXIT_FILE,				//文件传输退出
} UPDATESTATUS;

typedef enum 
{
	FILE_CLEAR = 0x00,		//清除下装文件
	FILE_LOCAL,				//集中器本地通信模块文件
	FILE_NODE,				//从节点模块文件
	FILE_CLL,				//采集器文件
} FILRTRANS;

typedef enum SEARCH_TYPE
{
	SEARCH_LCD = 0, 
	SEARCH_HAND, 
	SEARCH_AUTO
} SEARCH_TYPE;		

typedef enum 
{
	STEP_START = 0,
	STEP_CTRL_TX,
	STEP_CTRL_RX,
	STEP_STA_TX,
	STEP_STA_RX,
	STEP_END
} CTRLSTEP;		
BOOL DealBroadcastSetTime(void);
BOOL GetMinDelayTime(void);
void BroadcastSetTimeDaemon(void);
extern void Rx_MetStatus0(BYTE *pData, BYTE byLen,BYTE byNo);
#endif
