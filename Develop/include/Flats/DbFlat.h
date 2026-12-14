#ifndef _DBFLAT_H_
#define _DBFLAT_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#include "mp.h"
#include "grp.h"
#include "sysData.h"

#define MARRAYTMP			100			//动态数组(临时结构)的大小 

typedef struct _THisBuf{
	union
	{
		struct
		{
			BYTE  DataType;						//数据类型
			BYTE  byDevType;					//设备类型	
			BYTE  byDevNo;
		};
		struct
		{
			WORD  wMPNo;						//测量点号
			DWORD dwFrzTime;					//冻结时标
			WORD  wMpList[MAX_ZBMULTIMETER_NUM];//重点用户列表
		};
	};
	DWORD Buf[MARRAYTMP];
}THisBuf;

typedef struct _TFileCheck{
	void *ipvFBuf;						//输入项：文件缓冲区
	DWORD idwFLen;						//输入项：文件长度
}TFileCheck;
//属性字的d7位为1时，该数据无效。
BOOL IsDlt645_07(WORD wDrvID);
BOOL IsDlt645_97(WORD wDrvID);
BOOL IsMeter(WORD wMPNo,BYTE *pbyType,BYTE *pMeterType);

///////////////////////////////////////////////////////////////
//	函 数 名 : GetHisOffset
//	函数功能 : 获取历史数据的存盘点偏移量
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月21日
//	返 回 值 : DWORD 偏移量
//	参数说明 : DWORD dwTime, 相对于2000/1/1的分钟数
//				DWORD dwBlockSize, 数据库大小
//				DWORD dwStep，存盘间隔数（分钟）
///////////////////////////////////////////////////////////////
DWORD GetHisOffset(DWORD dwTime,DWORD dwBlockSize,DWORD dwStep);
void SaveSysNvRam(void);

BOOL DB_AddMeter(WORD wMPNo);
void DB_DelMeter(WORD wMPNo);
//系统部分数据接口
//下行
void sys_WriteAI(DWORD dwNo,DWORD dwVal);
void sys_AddSta(DWORD dwNo,DWORD dwInc);
//电压/电流不平衡
void sys_UIUnbal(void);
WORD sys_GetUUnbal(void);
WORD sys_GetIUnbal(void);
BOOL mpCSGReadUnbal(BYTE byDMType,BYTE byType,DWORD dwNo,BYTE *pData);
//上行
void ResetSysData(void);
BOOL sys_ReadRSta(DWORD dwNo,BYTE byType,DWORD *pData);
BOOL sys_ReadHisDStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData);
BOOL sys_ReadDStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData);
BOOL sys_ReadHisMStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData);
BOOL sys_ReadMStaMM(BYTE byType,TTime *pTime,DWORD dwNo,BYTE *pData);	
BOOL sys_ReadAI(DWORD dwNo,DWORD *pdwVal);
void mpFreshPulseData(BYTE byMPNo);

BYTE sysYXReadFromModule(void);
void sysYXReadDaemon(void);
DWORD sysPulsReadFromModule(BYTE byNo);
WORD sysYXReadVer(BYTE byFlag);
#if(MD_CSG2015)
//南网专用
WORD sysCSGGetStatus(void);
BOOL sysCSGGetYX(BYTE byYXNo,BYTE *pbyStatus);
BOOL sys_CSGCfgYKSw(BYTE byYKNo,BYTE bySwNo);
BOOL sys_CSGGetYKSw(BYTE byYKNo,BYTE *pbySwNo);
BOOL sys_CSGCfgYKTime(BYTE byNo,WORD wTime);
BOOL sys_CSGGetYKTime(BYTE byNo,WORD *pwTime);
void sys_CSGCfgStatus(BYTE byNo,BYTE byType);
BOOL sys_CSGGetStatus(BYTE byNo,BYTE *pbyStatus);
BOOL sys_CSGCfgCtrlSw(BYTE byNo,BYTE bySwFlag);
BOOL sys_CSGGetCtrlSw(BYTE byNo,BYTE *pbySwFlag);
BOOL sysCSGReadTDInfo(BYTE byRStaType,DWORD dwNo,BYTE *pBuf);
BOOL sysCSGReadHisDTD(TTime *pTime,DWORD dwNo,BYTE *pBuf);
BOOL sysCSGReadHisMTD(TTime *pTime,DWORD dwNo,BYTE *pBuf);
void sys_BDCtrl(DWORD dwCtrl);
void sys_TDstat(BYTE byType,DWORD dwSdTime,DWORD dwTdTime);
#elif(MD_GB2008)

DWORD sys_GetStatusInfo(DWORD dwNo);
#endif

//测量点接口
void mpResetData(void);
void mpWriteCI(WORD wMPNo,DWORD dwNo,DWORD dwCI);
BOOL mpReadCI(WORD wMPNo,DWORD dwNo,DWORD *pCI);
BYTE mpGetBCFrzDays(BYTE byPortNo);

BOOL mpResetHisDayCJ(BYTE byPhyNo);
void mpSwitchCheck(BYTE byPhyNo,WORD wMPNo);
void mpAddTxCount(WORD wMPNo);

BOOL mpReadDTDData(WORD wMPNo,TTime *pTime,TMPPWOffRec *pData);
BOOL mpReadPrepaid(WORD wMPNo,DWORD dwNo,DWORD *pCI);
BOOL mpCSGReadHg(WORD wMPNo,DWORD dwNo,BYTE *pBuf);
BOOL mpCSGReadHg_M(WORD wMPNo,DWORD dwNo,BYTE *pBuf);
BOOL mpCSGReadLCDHg(WORD wMPNo,DWORD dwNo,DWORD *pCI);
BOOL mpCSGReadPF(BYTE byType,BYTE byNo,DWORD *pData,int index);
//参数
void FreshPara(DWORD dwType);
void ReqRebootSystem(void);
void paraSaveDaemon(BOOL bFlag);
void WriteMPCfgs(void);
void WriteGRPCfgs(void);
void WriteFKTaskCfgs(void);
BOOL IsEnGPRSOnLine(void);
void InitMetErrDD(void);
void InitMetErrDD2(WORD wNo);

void Init_DiffData(void);
void Init_DiffData2(BYTE wMPNo);
void diff_Daemon(void);
BOOL mpReadALMStat(WORD wMPNO,BYTE byNo);
WORD mpSuccessNum(void);
//新程序


BOOL mpIsMFrzReqOver(WORD wMPNo);
#if(MD_GB2008)
BOOL mpReadRDCI(WORD wMPNo,DWORD dwNo,DWORD *pCI);
BOOL mpReadRMCI(WORD wMPNo,DWORD dwNo,DWORD *pCI);
#endif

void mpWriteOpen(WORD wMPNo,DWORD dwNo,BYTE byNo,DWORD *pdwData,DWORD *pEx);
BOOL mpReadOpenNum(WORD wMPNo,DWORD dwNo,DWORD *pdwData);
void mpWriteZBEvent(WORD wMPNo,DWORD dwNo,DWORD *pdwData,DWORD *pEx);
BOOL mpGetMetMonInfo(WORD wMPNo,TTime *pTime,DWORD *pdwFlag);
void mpWriteMCI(WORD wMPNo,DWORD dwNo,DWORD dwCI);

void mpWriteSumCI(WORD wMPNo,DWORD dwNo,DWORD dwCI);
BOOL mpReadSumCI(WORD wMPNo,DWORD dwNo,DWORD *pCI);

BOOL mpReadMonCI(WORD wMPNo,DWORD dwNo,DWORD *pCI);
void mpWriteDayCI(BYTE byDay,WORD wMPNo,DWORD dwNo,DWORD dwCI);
BOOL mpReadDayCITime(BYTE byDay,WORD wMPNo,BYTE byType,DWORD dwNo,DWORD *pCI);
void mpWriteDayXL(WORD wMPNo,DWORD dwNo,TXL *pXL);
BOOL mpReadDayXL(WORD wMPNo,DWORD dwNo,TXL *pXL);
BOOL mpExistDayCI(WORD wMPNo, DWORD dwNo);

void mpWriteXL(WORD wMPNo,DWORD dwNo,TXL *pXL);
BOOL mpReadXL(WORD wMPNo,DWORD dwNo,TXL *pXL);
void mpWriteMonXL(WORD wMPNo,DWORD dwNo,TXL *pXL);
BOOL mpReadMonXL(WORD wMPNo,DWORD dwNo,TXL *pXL);//二类数据月冻结
BOOL mpReadMonCITime(WORD wMPNo,BYTE byType,DWORD dwNo,DWORD *pCI);
BOOL mpReadMCI(WORD wMPNo,DWORD dwNo,DWORD *pCI);
BOOL mpReadMSumCI(WORD wMPNo,DWORD dwNo,DWORD *pCI);
void mpWritePrepaid(WORD wMPNo,DWORD dwNo,DWORD dwCI);
void mpWriteAI(WORD wMPNo,DWORD dwNo,long nAI);
void InvalidJCData(void);
BOOL mpReadAI(WORD wMPNo,DWORD dwNo,long *pAI);
void mpWriteXB(WORD wMPNo,DWORD dwNo,long nAI);
void mpWriteXB2(WORD wMPNo,DWORD dwNo,WORD nAI);
BOOL mpReadXB(WORD wMPNo,DWORD dwNo,long *pnAI);
BOOL mpReadDMXB(WORD wMPNo,BYTE byType,DWORD dwNo,long *pnAI);
void mpWriteData_SD(WORD wMPNo,DWORD dwNo,DWORD dwData);

void mpWriteDx(WORD wMPNo,DWORD dwNo,DWORD dwData);
BOOL mpReadDx(WORD wMPNo,DWORD dwNo,DWORD *pdwData);
BOOL mpReadDDx(WORD wMPNo,DWORD dwNo,DWORD *pdwData);
BOOL mpReadMDx(WORD wMPNo,DWORD dwNo,DWORD *pdwData);

void mpWriteDxSySl(WORD wMPNo,DWORD dwNo,DWORD dwData);
BOOL mpReadDxSySl(BYTE byType,WORD wMPNo,DWORD dwNo,DWORD *pdwData);

void mpWriteMetCfg(WORD wMPNo,DWORD dwNo,DWORD dwPara);
BOOL mpReadMetCfg(WORD wMPNo,DWORD dwNo,DWORD *pData);
BOOL mpClearDx(WORD wMPNo);
void mpWriteDLInfo(WORD wMPNo,WORD wNo,DWORD dwData);
BOOL mpReadCJTime(WORD wMPNo,DWORD dwNo,DWORD *pdwTime);
void mpWriteHisDayData(WORD wMPNo,DWORD dwTimeNew,BYTE byNo,DWORD dwFlag,DWORD *pdwValue);
#if(FUN_CURVEFRZ_MET)
void mpWriteHisLoadCurve(WORD wMPNo,DWORD dwTimeNew,DWORD dwFlag,DWORD *pdwValue);
#endif

void mpWriteAIEx(WORD wMPNo,DWORD dwNo,DWORD dwAI);
BOOL mpReadAIEx(WORD wMPNo,DWORD dwNo,DWORD *pdwAI);
#if(MD_CSG2015)
void mpCSGWriteAIEx(WORD wMPNo,DWORD dwNo,DWORD dwAI);
BOOL mpCSGReadAIEx(WORD wMPNo,DWORD dwNo,DWORD *pdwAI);
BOOL mpCSGReadHisDHg(WORD wMPNo,TTime *pTime,DWORD dwNo,BYTE *pBuf);
BOOL mpCSGReadHisMHg(WORD wMPNo,TTime *pTime,DWORD dwNo,BYTE *pBuf);
#endif
void mpWriteOther(WORD wMPNo,DWORD dwNo,DWORD dwData);
BOOL mpReadOther(WORD wMPNo,DWORD dwNo,DWORD *pData);
void mpFreshAnalog(WORD wMPNo);
void mpFreshSta(WORD wMPNo,DWORD dwAddMins);
void ClearMPDataFlag(WORD wMPNo);
void XBDaemon(WORD wMPNo);
void InitStopAlmStatus(void);
void InitStopAlmStatus2(WORD wMPNo);
void mpEventDaemon(WORD wMPNo);
void mpPowerOnInit(void);
void mpCalcP15(WORD wMPNo);
WORD mpGetIUnbal(WORD wMPNo);
WORD mpGetVUnbal(WORD wMPNo);
BYTE ReadCTCheckStatus(BYTE byABCNo);
void mpCommErr(WORD wMPNo,DWORD *dwTime);
void mpDataNvRam2File(void);
void mpInitHData(void);
void mpSaveData(DWORD dwTimeNew);
BOOL mpReadHData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData);
BOOL mpReadHLMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData);
BOOL mpReadDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData);
BOOL mpReadStepDCI(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pCI);
BOOL mpReadMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData);
BOOL mpReadStepMCI(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pCI);
BOOL mpReadHStepCI(WORD wMPNo,TTime *pTime,WORD wStep,DWORD dwNo,DWORD *pCI);
BOOL sysReadHXB(WORD wMPNo,TTime *pTime,DWORD dwNo,WORD *pwData);
BOOL mpReadRealMData(WORD wMPNo,BYTE byType,DWORD dwNo,DWORD *pData);
BOOL mpReadRealDData(WORD wMPNo,BYTE byType,DWORD dwNo,DWORD *pData);

BOOL mpReadFreshTime(WORD wMPNo,BYTE byType,DWORD dwNo,DWORD *pData);
BOOL mpReadHMonTimeData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData);

BOOL mpReadPrepaidHisDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData);
BOOL mpReadPrepaidHisMData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData);
BOOL mpWrieTDSysData(WORD wMPNo,DWORD *pdwData);
BOOL mpReadTDSysData(WORD wMPNo,DWORD dwNo,DWORD *pData);
BYTE GetSySlStatus(void);
#if(MAX_CAP_NUM)
BOOL mpReadCapData(WORD wMPNo,DWORD dwNo,DWORD *pdwData);
#endif

//总加组
void grpResetData(void);
BOOL grpReadAI(BYTE byGRPNo,DWORD dwNo,long *pAI);
long grpGetAvgPower(BYTE byGRPNo,BYTE byMins);
void grpSetStatus(BYTE byGRPNo,DWORD dwNo);
BOOL grpReadDCI(BYTE byGRPNo,DWORD dwNo,long *pCI);
BOOL grpReadMCI(BYTE byGRPNo,DWORD dwNo,long *pCI);
void grpDiffDaemon(void);
void grpInitData(void);
void grpSaveData(DWORD dwTimeNew);
void grpNvRam2File(void);
void grpWriteLeftDD(BYTE byGRPNo,long nLeftDD);
BOOL grpReadStepCI(BYTE byGRPNo,TTime *pTime,DWORD dwNo,WORD wStep,long *pCI);
BOOL grpReadHData(BYTE byGRPNo,BYTE byType,TTime *pTime,DWORD dwNo,long *pData);
BOOL grpReadDData(BYTE byGRPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData);
BOOL grpReadMData(BYTE byGRPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData);

BOOL mpReadReadVHg(WORD wMPNo,BYTE byType,BYTE byIsDayFrz,DWORD dwNo,DWORD *pData);
BOOL mpReadDTData(WORD wMPNo,TMPPWOffRec *pData);
long grpGetPower(void);
//测量点
void mpComResume(WORD wMPNo);
BOOL mpReadLostPowerData(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pData);

//电表事件上送缓冲区
//事件定义(0~27代表要求的28个事件)
#define EVENT_GL_A				0		//A相过流
#define EVENT_GL_B				1		//B相过流
#define EVENT_GL_C				2		//C相过流		

#define EVENT_OPEN_COVER		3		//开表盖		
#define EVENT_CCGR				4		//恒定磁场干绕
#define EVENT_CLEAR				5		//电表清0

#define EVENT_POWER_OFF			6		//电表掉电
#define EVENT_POWER_ERR			7		//电表电源异常

#define EVENT_OPEN_COVEREX		8		//开端钮盖

#define EVENT_SY_A				9		//A相失压
#define EVENT_SY_B				10		//B相失压
#define EVENT_SY_C				11		//C相失压

#define EVENT_SL_A				12		//A相失流
#define EVENT_SL_B				13		//B相失流
#define EVENT_SL_C				14		//C相失流

#define EVENT_V_ERRPHASE		15		//电压逆相序
#define EVENT_V_UNBAL			16		//电压不平衡

#define EVENT_SETTIME			17		//对时

#define EVENT_LOWV_A			18		//A相欠压
#define EVENT_LOWV_B			19		//B相欠压
#define EVENT_LOWV_C			20		//C相欠压

#define EVENT_GV_A				21		//A相过压
#define EVENT_GV_B				22		//B相过压
#define EVENT_GV_C				23		//C相过压

#define EVENT_SY_ALL			24		//全失压

#define EVENT_DX_A				25		//A相断相
#define EVENT_DX_B				26		//B相断相
#define EVENT_DX_C				27		//C相断相

//南网扩充
#define EVENT_CL_A				28		//潮流反向
#define EVENT_CL_B				29		//潮流反向
#define EVENT_CL_C				30		//潮流反向

#define MAX_METEREVNTBUF_NUM	8		//2的n次幂
//电表采集用
#define MAX_METEREVENT_NUM		28		//最多电表事件个数
#define MAX_ZBMETEREVENT_NUM	10		//最多电表事件个数(载波表) zhj 2014.8.20
#define MAX_EVENT_CJ_NUM		3		//单个事件最多上采次数	

typedef struct _TMeterEventBuf{
	WORD	wMPNo;
	BYTE	byEventNum;
	BYTE	byEventType;
	BYTE	byTxLen;		//缓冲区有效数据长度
	BYTE	byDINum;		//数据标识个数
	BYTE	Buf[250*MAX_EVENT_CJ_NUM];	//次数、发生、结束时间
	//1标识长度+数据长度+4字节标识+结果数据
}TMeterEventBuf;

//上行用
typedef struct _TMeterEventBufCtrl{
	BYTE	byRPtr;
	BYTE	byWPtr;
	TMeterEventBuf	EventBuf[MAX_METEREVNTBUF_NUM];
	DWORD	dwEventCountValid[MAX_MULTIMETER_NUM];						//事件计数有效 // zhj 2014.8.20 仅总表
	WORD	EventCount[MAX_MULTIMETER_NUM][MAX_METEREVENT_NUM];			//事件总次数   // zhj 2014.8.20 仅总表
	BYTE	IncEventNum[MAX_MULTIMETER_NUM][MAX_METEREVENT_NUM];		//新增事件次数 // zhj 2014.8.20 仅总表
}TMeterEventBufCtrl;

extern THisBuf *pHisBuf;
void mpSaveLoadData(DWORD dwTimeNew);
BOOL mpReadLoadData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData);
BOOL mpReadCurvData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pdwData);
void GetMpLoadInfo(WORD wMPNo,BYTE byType,WORD *pData);

void AddSDLT645ToPort(BYTE byPortNo);
void AddCSG2015ToPort(BYTE byPortNo);

void taskCSGReadUpTime(BYTE byTaskNo,BYTE byType,DWORD *pdwTime);
void taskCSGWriteUpTime(BYTE byTaskNo,BYTE byType,DWORD dwTime);
void taskCSGGetCJTime(BYTE byTaskNo,BYTE byType,TTime *pCjTime);
void TimeInOrder(BYTE byTaskNo,BYTE byType,TTime *pSTime,TTime *pETime,TTime *pUpTime);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
