///////////////////////////////////////////////////////////////
//	文 件 名 : RouterDrv.h
//	文件功能 : 路由驱动头文件
//	作    者 : 赵红军
//	创建时间 : 2009年3月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
// 2014.5.4 zhj 在TRouter结构中增加byBuCaiStep[4]变量用于安徽追补数据
// 2014.5.20 zhj 为TRouter结构中的byCause增加定义6—用于重点用户周期抄表
// 2014.8.20 zhj 增加载波表事件主动上报相关变量、结构定义和函数声明
///////////////////////////////////////////////////////////////
#include "376_2.h"
#include "ZbDef.h"

#define		MAX_MP_ARRAY		16 //节点请求队列支持最大节点数量
#define		MAX_DEL_NUM			100//待删除地址最大数量 zhj 2015.4.7 用于档案同步

typedef struct {
	BYTE	byCtrlStep;
	WORD	wOldMPNo;			//上次测量点号	
	WORD	wMPNo;

	TTime	Time[4];			//电表时间缓存
	WORD	wMSF[4];			//当前数据任务缓存
	BOOL	bNotExist[4];		//当前抄读的数据不存在(追补日冻结用)
	DWORD	dwLastDI[4];		//当前数据标识缓存
	DWORD	dwFrzTime[4];		//日冻结时间缓存
	BYTE	byStatus;
	BYTE	byInitStep;
	BYTE	byClocking;
	DWORD   dwClockTime;		//广播校时后等待时间
	BYTE	byRouterStart;
	WORD	wCllSeqNo;
	BYTE    byChanel;
	DWORD	dwDxDataFlag[4];	//断相已抄读数据标识
	DWORD	dwStuTm;			//学习时间
	BYTE	byLoops;			//工作圈数
	BYTE	byAnsLen;			//预计应答字节数
	BYTE    byRetryCnt;
	BYTE	byMaxIDNumEach;		//每次添加载波节点的最大数量
	BOOL	bStuFirst;			//先学习后抄表
	BYTE	byTx;				//发送计数
	DWORD	dwLastRxTime;		//最后一次收到报文时间
	DWORD	dwLastReqStatus;	//最后一次请求状态时间
	BYTE	bySeq;				//报文序号
	BOOL	bLogon;				//已上报版本信息标志
	BYTE	byModuleType;		//本地模块类型：1集中式路由载波 2分布式路由载波 3宽带载波 10微功率无线

	FV_V fTxMonitor;			//主动抄表
	FV_V fRxMonitor;			//接收处理
	FB_V fCheckIDNum;			//获取路由内节点数量
	FB_V fStartStudy;			//启动学习
	FB_V fSetRTPara;
	FB_DD fSwitchToMP;
	FB_V fClearRouterID;
	FB_V fChkStudySta;
	FB_V fReadyToInit;			//是否可以开始初始化(友讯达用)
	FB_H fAddID;				//添加节点函数
	FB_V fSetClock;				//给主模块校时

	BYTE byAckFirst;			//抄数时是否首先返回确认帧（锐拔用）
	BYTE byChkPeriod;			//无通信时检查路由工作状态的间隔（分钟数）
	BYTE bySearchStart;			//搜表启动标志
	DWORD dwTxDelay;			//发送延时(宏睿抄不到表时等待20秒再发)

	BYTE byCause;				//抄表原因 0－上电启动抄表 1－档案更新触发抄表 2－人工触发重新抄表(抄全部) 3－人工触发重新抄表(仅抄实时) 4－人工触发重新抄表(仅抄日冻结) 5－人工触发重新组网 6－周期抄表(重点表) 255－进入时段例行抄表
	DWORD dwPauseTmStamp;		//暂停发送的时刻（CAC忙时）
	DWORD dwPauseTm;			//暂停发送的秒数（CAC忙时）
	BYTE byTransReady;			//转发命令就绪标志
	BYTE byBusy;				//正在抄表中（此时不能插入透传命令）
	WORD wCommDly;				//通信延时
	
	DWORD	dwLastResetTime;	//上次复位时间
	DWORD	dwOldTransTime;		//最近一次透传命令发出时间
	DWORD	dwOldSBTime;		//最近一次搜表命令发出时间

	DWORD	dwGBMaxDelay;		//广播需要的等待延时
	DWORD	dwOldGBTime;		//上次广播时间
	BYTE	byGBType;			//广播类型 0-广播校时 1-广播搜表 2-广播冻结
	BYTE	byInitErrCount;		//初始化错误计数
	BYTE	byGBSetTime;		//广播校时	
	BYTE	byNewCJTime;		//新的抄表间隔
	BYTE	byNewSearchTime;	//新的搜表时间到
	BYTE	byNewRoundRegTime;	//新一轮注册启动时间到（即时搜表模式下的第2、3轮注册）
	BYTE	bySearchCause;		//搜表原因 0-定时任务 1-命令（即时）启动
	BYTE	bySerchRounds;		//搜表轮次（定时搜表-1轮 即时搜表-3轮）
	BYTE	bySearchLaterFlag;	//延时启动下一轮搜表标志
	BYTE	byFreshF10LaterFlag;//延时更新F10标志
	DWORD	dwSearchEndTime;	//上轮注册结束时间
	DWORD dwTDRecord[3];
	DWORD	dwOldCB;
#if FUNC_METEREVENT	//zhj 2014.8.20		
	BYTE	byEventBufValid;
	TMeterEventBuf	ZBEventBuf;
#if(MUSER == MAR_ZHE_JIANG)
	WORD awMPNo[MAX_MP_ARRAY];		//节点请求队列预告
#endif
#endif
	DWORD	dwRxDI;
	BYTE	RealCJFlag[(MAX_MP_NUM+7)/8];
	DWORD	dwOldReCjTime;			//上次采集时间
	DWORD	dwRxDataCount;

	DWORD	dwCurvCJFlag;			//曲线采集标识
	//待删除地址列表(用于档案同步)  zhj 2015.4.7 
	WORD	wDelNum;				//待删除节点数量
	BYTE	DelAddr[MAX_DEL_NUM][6];//待删除地址列表
}TRouter;

//结构定义
#if(!__arm)
#pragma pack(1)
#endif

typedef struct{
	BYTE byAddr[6];				//载波从节点地址
	BYTE byRule;				//载波从节点规约
}PACK TRT_ID;

typedef struct{
	BYTE byNum;
	TRT_ID	tID[10];
}PACK TID_Array;

typedef struct{
	BYTE	byS68;
	WORD	wLen;
	BYTE	byCtrl;
	BYTE	byInfoModule;
	BYTE	byInfoChannel;
	BYTE	byInfoPhase;
	BYTE	byInfoSignal;
	BYTE	byEvenFlag;
	BYTE	bySeq;
}PACK T376_2RxFm;

typedef struct{
	BYTE	byS68;
	WORD	wLen;
	BYTE	byCtrl;
	BYTE	byInfoModule;
	BYTE	byInfoChannel;
	BYTE	byInfoAskLen;
	WORD	wInfoBaud;
	BYTE	bySeq;
	BYTE	byAfn;
	BYTE	byDT1;
	BYTE	byDT2;
}PACK T376_2TxFm0;

typedef struct{
	BYTE	byS68;
	WORD	wLen;
	BYTE	byCtrl;
	BYTE	byInfoModule;
	BYTE	byInfoChannel;
	BYTE	byInfoAskLen;
	WORD	wInfoBaud;
	BYTE	bySeq;
}PACK T376_2TxFm1;

typedef struct{
	BYTE	byS68;				//起始68字符
	DWORD dwAddr;				//地址
	WORD wAddEx;				//扩展地址
	BYTE byE68;					//结束68字符
	BYTE byCtrl;				//控制字
	BYTE byDLen;				//数据域长度
}PACK T645Fm;

typedef struct{
	BYTE	byS68;				//起始68字符
	DWORD	dwAddr;				//地址
	WORD    wAddrEx;			//扩展地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	DWORD	dwDI;				//数据类型
}PACK T645FmEx;

#if(FUNC_METEREVENT)			//电表事件主动上报	zhj 2014.8.20	
typedef struct{
	BYTE	byType;				//事件类型（与485类型定义统一）
	BYTE	byBitNo;			//事件对应主动上报状态字中的BIT位
	DWORD	dwDI1;				//事件记录总次数标识
	DWORD	dwDI2;				//事件记录最近1次发生记录标识
}STS_ZDSB_Cfg;
#endif

#if(!__arm)
#pragma pack()
#endif

//外部函数
extern void MDDWW2Byte(DWORD dwAddr, WORD wAddrEx,BYTE* pBuf);
extern BOOL GetNextCllMeter(DWORD dwAddr, WORD wAddrEx, WORD wSeq, DWORD* pdwCllAddr, WORD* pwCllAddrEx);
extern void mp_ClearData(DWORD dwAddr, WORD wAddr);
extern BOOL mp_WriteData2007(DWORD dwAddr, WORD wAddr, DWORD dwType, BYTE* pBuf,BYTE byLen,BOOL b33);
extern BOOL mp_WriteData(DWORD dwAddr, WORD wAddr, WORD wType, BYTE* pBuf,BYTE byLen,BOOL b33);
extern void ClearTxFlag(TMP *pMP, BYTE byFlag);
extern WORD GetSendSeqNo(DWORD dwAddr,WORD wAddr,WORD wSeqNo);
extern DWORD GetTxDI645(HPARA hPara, WORD wSeqNo);
extern DWORD GetTxDI2007(HPARA hPara, WORD wSeqNo);
extern BOOL IsTimeEnable(void);
extern BOOL SearchRouter645Frame(HPARA hBuf,DWORD dwLen);
extern BOOL IsInPeriod(void);
extern BOOL GetSpeicalDI645(BYTE bySpecialType, BYTE* pbyCtrl, WORD* pwType);
extern BOOL OS_SetTimerEx(DWORD dwTimerID,DWORD dwMSTime,HPARA hTask);
extern void TC_QueryDI(DWORD dwAddr,WORD wAddrEx);
extern WORD GetMPNoByAddr(DWORD dwAddr,WORD wAddrEx);
extern BOOL WriteNewFound(DWORD dwAddr,WORD wAddrEx,DWORD dwCllAddr,WORD wCllAddrEx,BYTE byRule);
extern void ClearAllNewFound(void);
extern BOOL CanAutoFreshF10(void);
#if(FUNC_METEREVENT) //电表事件主动上报	zhj 2014.8.20	
extern DWORD DB_GetEventClass(WORD wMPNo,BYTE byClass);
extern BOOL WriteMeterEvent(TMeterEventBuf *pEventBuf);
void InitZBMPEventCount(BYTE byEventType,DWORD dwSumNum);
void Rx_EventUp(BYTE *pRx, BYTE byLen);
void ZBEventBufDaemon(void);
BOOL DealMetEvUp(WORD wMPNo, BYTE *pCfg, BYTE byEvNum);
void DecEvNum(WORD wMPNo, BYTE byNo);
BYTE GetEvNoFromType(BYTE byType);
BOOL HaveMetEvent(WORD *pwMPNo, BYTE** pCfg, BYTE *pbyEvNum);
#endif
extern void FreshF10Para(void);
//内部函数
static void TC_QueryCllDI(DWORD dwIDAddr,WORD wIDAddrEx);
static void TC_QueryMetDI(DWORD dwIDAddr,WORD wIDAddrEx);
static void OpenRouter(void);
static void InitMainID(void);
static BOOL Init(void);
static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);
static void TxMonitor(void);
static void RxMonitor(void);
static void OnTimeOut(DWORD dwTimerID);
static BOOL startBroadcast(TTime *pTime);
static BYTE GetAnsLen(DWORD dwDI);
static void BroadcastDaemon(void);
BOOL CheckVerInfo(void);
static void CommFailDaemon(void);
static void StaFailInfo(void);
static void CallEvent(T376_2RxFm* pRxFm);
void ReverseCpy(BYTE* outBuf,BYTE* inBuf,BYTE byLen);
BOOL CheckIDPara(void);
BOOL ClearRouterID698(void);
BOOL ChkStudySta(void);
void FC_TxMonitor(void);

void RT698_PortRxClear(TPort *pPort);
void RT698_TxDirect(void);

BOOL IsByCLL(DWORD dwAddr,WORD wAddrEx);
BYTE DirectControlRouter(DWORD dwAddr,WORD wAddrEx,BYTE byRelay,BYTE* pbyRelayAddr,BYTE byType,BYTE* pPsw,BYTE byPswLen,DWORD dwOpCode);
BYTE DirectReadRouter(BYTE byRule,DWORD dwAddr,WORD wAddrEx,DWORD dwDI,BYTE** pRec,BYTE* pbyRxLen);
BYTE DirectControlRouter97(DWORD dwAddr,WORD wAddrEx,BYTE bySpecialType,BYTE byRelay,BYTE* pbyRelayAddr,BYTE* byTxBuf,BYTE byTxLen);
BOOL ES_Init(void);
BOOL TC_Init(void);
BOOL RC_Init(void);
BOOL XC_CheckIDNum(void);
BOOL XC_StartRouter(void);
BOOL XC_StopRouter(void);
BOOL XC_ResumeRouter(void);
BOOL XC_SwitchToStudy(void);
BOOL RL_SwitchToStudy(void);
BOOL RC_CheckIDNum(void);
BOOL FC_CheckIDNum(void);
BOOL SR_SetRTPara(void);
BOOL MI_StartRouter(void);


static BOOL RouterChk(void);
void ClearRelay(void);

void DealCBIntvl(void);

WORD StaIDNum(void);
void CheckCllAddr(DWORD dwAddr,WORD wAddrEx,DWORD* pdwOAddr,WORD* pwOAddrEx);
void FreshIDPara(BOOL bThisTime);
HPARA GetRouterTask(void);
TRouter* GetRouterApp(void);
BYTE *pGetTransBuf(void);
TTx* GetRouterTx(void);
TRx* GetRouterRx(void);
TPort* GetRouterPort(void);
BOOL SetFoundFlag(WORD wMPNo);
void ClearAllFoundFlag(void);
BOOL IsValidMeter(TMP *pMP);
void ZBSetAllSFlag(BYTE byCJType);
DWORD SearchOneFrameEx(HPARA hBuf,DWORD dwLen);
void IDParaDaemon(void);
void GatherInfoSta(void);
BYTE *RxWait698_42(DWORD dwTime, BYTE* pResult, DWORD* pdwLen);
BYTE TxCmd1(DWORD dwDAddr,WORD wDAddEx,BYTE byRelay, BYTE* pbyRelayAddr, BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr,DWORD* pRecLen);
BOOL TxCmd0(BYTE byAfn,WORD wFn,BYTE* pData,WORD wLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr);
BOOL ExTxCmd0(BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr,DWORD* pRLen);
void Tx_698Fm0(BYTE byAfn, WORD wFn, BYTE* pData, WORD wLen);
void Tx_698Fm1(DWORD dwDAddr,WORD wDAddEx,BYTE byRelay,BYTE* pbyRelayAddr,BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen);
void RT698_TxDirect(void);
WORD GetMPNoByAddr(DWORD dwAddr,WORD wAddrEx);
BOOL OS_SetTimerEx(DWORD dwTimerID,DWORD dwMSTime,HPARA hTask);
void SetDDSingleFlags(BYTE byTyte,BYTE byFlag);
void FoundMeterCheckJS(void);
BOOL CheckMainStatus(void);
BOOL CheckMainID(void);
BOOL CheckMaxTimeout(void);
BOOL CheckIDNum(void);
BOOL SetRTPara(void);
WORD DT2Fn(BYTE DT1,BYTE DT2);
void QueryMeterDI2(DWORD dwAddr, WORD wAddEx);
void ReadMeterData698(BYTE byRule,BYTE* pBuf,BYTE byLen);
WORD GetNextZBXuHao(WORD wSeqNo);
BOOL Tx_LC(BYTE byRule,DWORD dwDI);
void StartVTimer(DWORD dwTimeID, DWORD dwMSTime);
void StopVTimer(DWORD dwTimeID);
void ReStartVTimer(DWORD dwTimeID, DWORD dwMSTime);
BOOL IsVTimerOut(DWORD dwTimeID);
void VTimerDeal(void);
TMP *pGetMPEx(DWORD dwAddr, WORD wAddrEx);
HPARA GetRouterInfo(void);
BOOL IsWorkTime(void);
BOOL GetCllMeter(DWORD dwAddr, WORD wAddrEx, WORD wSeq, DWORD* pdwCllAddr, WORD* pwCllAddrEx);
DWORD GetSendDataDI(void);
BYTE DealInfoField(T376_2RxFm* pRxFm);
BOOL IsCll(DWORD dwAddr,WORD wAddrEx);
BOOL ChkAndRec645Fm(WORD wLen, BYTE *pFm);
WORD GetMetDrv(void);
BOOL Is97RuleDriv(void);
DWORD DWSub33(DWORD dwData);
WORD WSub33(WORD wData);
void Sub33(BYTE *pBuf, WORD wLen);
void InvertBuf(WORD wBufLen, BYTE *pBuf);
BOOL StartRouter(void);
BOOL StopRouter(void);
BOOL ResumeRouter(void);
BYTE GetWorkStatus(void);
void MDDWW2Byte(DWORD dwAddr, WORD wAddrEx,BYTE* pBuf);
void MDByte2DWW(BYTE* pBuf, DWORD* pdwAddr, WORD* pwAddrEx);
BOOL TransparentSend(BYTE* Txd,BYTE byTxLen,BYTE** pRec,BYTE* pbyRxLen);
BOOL ZBSetMPSFlag(WORD wMPNo,BYTE byCJType);
BOOL IsNeedCllAddr(void);
WORD GetLastRelay(WORD wMPNo);
BOOL IsMetFrzVip(void);
BOOL WriteNewFoundJS(DWORD dwAddr, WORD wAddrEx, BYTE byRule, BYTE byBaud, DWORD dwCllAddr, WORD wCllAddrEx);

void PauseTx(DWORD dwSeconds);
BOOL TxPaused(void);
BOOL ReBuildNet(void);

#if(MUSER == MAR_AN_HUI)
BOOL WriteCll(DWORD dwAddr, WORD wAddrEx, BYTE byNo, DWORD dwValue);
BOOL ReadCll(DWORD dwAddr, WORD wAddrEx, BYTE byNo, DWORD *pdwValue);
BOOL SetCLLFlag(DWORD dwAddr, WORD wAddrEx,BYTE byNo);
void SetAllCllFlag(BYTE byNo);
BOOL CheckClearCLLFlag(DWORD dwAddr, WORD wAddrEx,BYTE byNo);
#endif
WORD GetCLLNo(DWORD dwAddr, WORD wAddrEx);
void FreshIDPara(BOOL bThisTime);
void FreshRTSta(BYTE byRTSta, BYTE byCh, BYTE byChSta, DWORD dwPara);
BOOL BroadcastSearch(WORD wMins);
BOOL StartSearch(void);
WORD GetSerchPeriod(void);
BYTE GetSerchDelay(void);
void DealFoundCll(BYTE *pBuf);
BOOL IsVirtualMP(DWORD dwAddr,WORD wAddrEx);
TMP *pGetVirtualMP(BYTE CLL[6]);
BOOL StartPlcAutoSearch(BYTE byCause);
extern void SetRxFrzFlag(WORD wMPNo);
void DealAfn06_F5(BYTE *pBuf);
void DealZJCllEvUp(BYTE *pData, BYTE byLen);
BOOL TxAfn11_F8(WORD awMPNo[MAX_MP_ARRAY]);
void ZJ_SendClr(void);
void SaveCurrentMSF(WORD wMSF);
#if(MUSER == MAR_ZHE_JIANG)
extern BOOL IsNeedSetTime(WORD wMPNo);
extern void ZBSetTimeCheck(WORD wMPNo);
extern void DeleteTimeErrMP(WORD wMPNo);
#endif
