///////////////////////////////////////////////////////////////
//	文 件 名 : sysData.h
//	文件功能 :
//	作    者 : 
//	创建时间 : 2009年3月25日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录 :  
// 2014.05.10 zhj 在TSysData结构中增加byBuCaiFlag、dwBuCaiFlagTime变量用于控制安徽62天数据的补采
///////////////////////////////////////////////////////////////
#ifndef __SYSDATA_H__
#define __SYSDATA_H__
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define	CHINA_INFO_MAX		5
#define	MAX_OVERPLATNUM		10			//跨台区上报最大数量
#define	MAX_UNKNOWNMET		10			//未知电表上报最大数量
//测量点数据
typedef struct _TMPPWOffRec {
	WORD wMPNo;
	DWORD dwCnt;					//掉电总次数
	WORD wFlag;						//标志
	DWORD dwTDTm[10];				//上10次停电时间  秒数,下标0为上1次，下标9为上10次
	DWORD dwSDTm[10];				//上10次上电时间
}TMPPWOffRec;

#define MAX_TD_METER 10
typedef struct{
	DWORD dwTime;					//存贮时间	
	//0供电时间，1复位次数，2月电控跳闸次数
	//3购电控跳闸次数，4--功控跳闸次数，5遥控跳闸次数
	//6停电时间、7停电次数,8日流量统计,9登录次数，10掉线次数
	//11-12电流/电压不平衡越限累计时间 13~14电流/电压不平衡运行时间 15~16电流/电压不平衡度平均值,
	//(17~19 电流零序、正序、负序平均值，20~22 电流零序、正序、负序平均值)
	DWORD Sta[23];
	//0日最小信号强度及发生时间，1日最大信号强度及发生时间 
	//2~3电流/电压不平衡度最大 4~5电流/电压不平衡度最小 6~7电流、电压不平衡度95%概率值 //8~13 电流/电压正序、负序零序最大值、14~19电流/电压 正序、负序零序最小值
	TMM2  MM[20];				

	WORD wFailedMp[MAX_MP_NUM];
	BYTE byTDMeterNum;
	TMPPWOffRec	PWOffRec[MAX_TD_METER];
	DWORD PowerFactor[4][10];							//总ABC 0~9功率因数区段1-9累计时间
}TSysDData;

typedef struct _TSysMData{
	DWORD dwTime;					//存贮时间
	//0供电时间，1复位次数，2月电控跳闸次数
	//3购电控跳闸次数，4--功控跳闸次数，5遥控跳闸次数
	//6停电时间、7停电次数,8日流量统计,9登录次数，10掉线次数
	//11-12电流/电压不平衡越限累计时间 13~14电流/电压不平衡运行时间15~16电流/电压不平衡度平均值,
	//(17~19 电流零序、正序、负序平均值，20~22 电流零序、正序、负序平均值)
	DWORD Sta[23];
	//0~1电流/电压不平衡度最大 2~3电流/电压不平衡度最小 4~5电流、电压不平衡度95%概率值 //6~11 电流/电压正序、负序、零序最大值、12~17电流/电压 正序、负序、零序最小值
	TMM2  MM[18];
	DWORD PowerFactor[4][10];							//总ABC 0~9功率因数区段1-9累计时间
}TSysMData;

typedef struct _TChinaInfo{
	DWORD	dwTime;
	BYTE	byType;
	BYTE	byBNo;
	BYTE	bRead;
	char	Info[201];
}TChinaInfo;

#if(MD_GB2008)
#if(MUSER==MAR_ZHE_JIANG)
typedef struct  _TJQDSDATATMP{
	//..以下为临时变量，不需要存文件中
	long ErrTimeDelay[24];		//..24组数据
	BYTE  bySetTimeSFlag;		//..24次循环开始标志   0 可以开始循环 1 正在循环过程中 2 第一次循环结束，计算对时前误差，根据第一次对时误差判断是否需要对时，如对时，则对时后置3，进行读时钟计算对时后误差值，4对时后读取时钟。
	BYTE  bySetTimeEFlag;		//..24次循环正在接受标志，
	BYTE  bySetTimeCount;		//..24次循环次数
	BYTE  byReDSCount;			//..对时重发次数
	DWORD dwDSFalseTime;		//..一个周期内的上次对时失败时间，相对2000年的秒数
	DWORD dwDSLastTime;			//..上个周期开始对时时间 ，相对2000年的秒数
	DWORD dwDSTimeT1;			//..终端查询(发送查询时)时间
	DWORD dwDSTimeT2;			//..主站接收时间
	DWORD dwDSTimeT3;			//..主站响应时间
	DWORD dwDSTimeT4;			//..终端接收时间
	DWORD dwFrontTimeErr;		//..对时前误差
	DWORD dwLaterTimeErr;		//..对时奒误差
	BYTE  byDSResult;			//..0 -失败 1-成功
}TJQDSDATATMP;
#endif

#endif
typedef struct 
{
	BYTE byAddress[6];
	DWORD CI;
	BOOL bValid;
	BYTE byCLLNo[6]; //采集器地址
	BYTE byRule;	 //规约号
	BYTE byBaud;	 //波特率
	BYTE byPhase;	 //相位信息	
	BYTE byDelFlag;	 //删除标记（每次搜表减1，上报成功置5，到0删除）
}TNewMeter;

typedef struct 
{
	BYTE byAddress[6];
	BOOL bValid;
	BYTE byPortNo;   //所属端口
	BYTE byRule;	 //规约号
	DWORD dwBaud;	 //波特率
}New485Meter;

typedef struct _TSysData{
	DWORD	dwImagicB;
	//状态量及变位标志
	BYTE	byYXStatus;	
//系统保留一份最近一次存贮时间（来确定终端是否异常复位）	
	DWORD	dwLastDSTM;			//存盘时间
	DWORD	dwLastMSTM;			//存盘时间
	//停上电时间(相对于2000年的秒数)
	DWORD	dwStartTime;		//最近一次上电时间
	DWORD	dwStopTime;			//最近一次停电时间
	BYTE	byBDFlag;			//由于上行通道离线导致的保电
	//0-GPRS信号强度,1-时钟电池电压、2-充电电池电压,3-外界温度
	//4-0级中继路由表数 5-1级中继路由表数 6-2级中继路由表数 …… 13-9级中继路由表数	
	DWORD AI[16];	
	DWORD dwAIValid;	
	
	BYTE	byAlmStatus;		//告警状态 BIT0-流量越限,BIT1-时钟电池电压低	
	
	TSysDData	DData;
	TSysMData	MData;

	DWORD	dwLastFreshTime;	//最近一次刷新时间	
#if(MD_CSG2015)
	DWORD	CSGGyApp[512];		//规约专用	
#endif
#if(MD_GB2008)
	//中文信息
	TChinaInfo	ChinaInfo[2][CHINA_INFO_MAX];
	BYTE	byChinaWPtr;		//中文信息写指针
#endif
	//终端电池电量低标识
	BYTE	byBaltLowFlag;

	BYTE	byTimeErrMPNum;		//时间错误测量点个数
	WORD	awTimeErr[MAX_SETTIME_ZBMETER_OF_DAY];		//对时前误差
	WORD	awMPTimeErr[MAX_SETTIME_ZBMETER_OF_DAY];	//需要对时的测量点
	
	BYTE	MPChange[128];		//测量点变更标识 zhj 2014.10.17	
	BYTE	byLastDay;			//上次抄表时间中具体的天数（用于统计抄表失败次数）
	BYTE	abyHour[20+MAX_MULTIMETER_NUM];	//曲线数据补采	
	DWORD	dwImagicE;
	
	WORD    addNewMeterNum;     //搜索的新增表计计数器
	TNewMeter NewMeter[MAX_MP_NUM]; //搜索的新增表计
	BYTE	byPowOffFlag;		//电池电压低标识//zdzh  升完级数据可能丢
#if (MD_SK645)
	New485Meter new485Meter[MAX_MULTIMETER_NUM]; //485搜到的表计
#endif
	long	SeqData[6];					//0~2电流正序、负序、零序，3~5电压正序、负序、零序，
	BYTE	byCTStatus[3];				//ABC当前CT状态
	DWORD   dwPowerOffSecs;							//停电时刻
}TSysData;

//路由运行状态定义 zhj 2014.8.25
#define	RTST_ORIGIN				0					//原始状态（上电）
#define	RTST_CHKROUTER			1					//查询模块信息
#define	RTST_IDENTIFYOK			2  					//模块识别成功
#define	RTST_CHKMAINID			3					//查询主节点
#define	RTST_CHKIDNUM			4  					//查询从节点数量
#define	RTST_CHKIDINFO			5  					//查询从节点信息
#define	RTST_START				6  					//启动路由
#define	RTST_STOP				7  					//暂停路由
#define	RTST_RESUME				8  					//恢复路由
#define	RTST_TRANS				9  					//透传
#define	RTST_WORK				10 					//抄表
#define	RTST_BROAD				11 					//广播
#define	RTST_SEARCH				12 					//搜表

typedef struct _TChanelSta{//信息状态
	BYTE byChSta;									//信息状态 0-空闲 1-申请 2-抄读 3-上报数据 4-失败跳过 5-成功跳过 6-上报异常应答(C1/D1) 7-上报工况 8-上报节点
	DWORD dwChPara;									//辅助参数（如：正在申请的表号、正在抄读的DI）
}TChanelSta; 

typedef struct _RTRunSta{
    BYTE byRTSta;									//路由运行状态 0-原始状态（上电） 1-查询模块信息 2...
	TChanelSta CHSta[4];							//信道运行状态 0-不分信道 1~3-信息A~C
}RTRunSta; 

typedef struct _TRouterInfo{
	//主节点信息(从模块中读出)
	char	szFactory[3];							//厂商代码		03-F1
	BYTE	byChipType;								//芯片类型(方便编程)
	char	szChip[3];								//芯片代码		03-F1
	char	szVer[30];								//版本号		03-F1
	char	szPrgTime[30];							//版本时间		03-F1
	WORD	wMainStatuse;							//主节点状态字	03-F5
	BYTE	byNoise;								//噪声强度		03-F2
	BYTE	byHasTurb;								//干扰状态		03-F6

	//03-F10
	BYTE	byCommMode;								//通信方式：1-窄带载波 2-宽带载波 3-微功率无线
	BYTE	byRTManMode;							//路由管理方式：0-无路由功能（载波猫）1-带路由功能
	BYTE	bySubMode;								//从节点信息模式：0-不需下发从节点信息 1-需要下发从节点信息
	BYTE	byCBMode;								//周期抄表模式：0-保留 1-集中器主导 2-路由主导 3-都支持
	BYTE	byDelaySupport;							//传输延时参数支持：BIT0-路由主动抄表时 BIT1-从节点监控时 BIT2-广播时 （0:支持 1:不支持）
	BYTE	bySwitchMode;							//失败节点切换发起方式：BIT0-模块切换 BIT1-集中器切换
	BYTE	byBroadAckMode;							//广播命令确认方式：0-广播完成回复确认 1-先回复确认再广播
	BYTE	byBroadChanel;							//广播命令信道执行方式：0-执行广播不需要信道标识 1-广播命令要根据报文中信息标识逐个发送
	BYTE	byChanelNum;							//可操作信息（组）数量 0-不需要操作
	BYTE	byBaudNum;								//速率数量：本地通信信道支持的通信速率数量
	BYTE	byPowerDwnInfo;							//低压电网掉电信息（仅对于带有多个逻辑信道的低压电力线载波有效）BIT0~BIT2:A~c相 1-掉电
	WORD	wMaxTimeout;							//从节点监控最大超时时间(单位：s)	03-F7 03-F10
	WORD	wMaxBroadTimeout;						//广播命令最大超时时间(单位：s)	
	WORD	wMaxPackSize;							//最大支持的报文长度（376.2报文）	
	WORD	wMaxFileTransSize;						//文件传输支持的最大单个数据包长度	15-F1“文件传输方式1”中支持的最大分包大小
	BYTE	byUpdateIdle;							//升级操作等待时间（终端发完最后一个升级数据包后，需要等待模块完成升级的时间长度
	BYTE	szMainNet[6];							//主节点地址	03-F4 03-F10
	WORD	wMaxIDNum;								//支持的最大节点数量	10-F1 03-F10
	WORD	wIDNum;									//当前从节点数量		10-F4 03-F10
	BYTE	byRTProTm_YMD[3];						//模块通信协议发布日期 年-月-日
	BYTE	byRTProBATm_YMD[3];						//模块通信协议备案日期 年-月-日
						
	BYTE	byRunStatuse;							//路由运行状态字10-F4
	WORD	wOKIDNum;								//已抄从节点数量10-F4
	WORD	wRelayIDNUm;							//中继抄到数量  10-F4
	BYTE	byRunSwitch;							//工作开关		10-F4
	BYTE	byRunStep[3];							//工作步骤		10-F4
	BYTE	byRelay[3];								//中继级别		10-F4
	WORD	wBoaud;									//通讯速率		10-F4
	//小无线专用					
	BYTE    byNetMode;          					//组网模式
	WORD    wNetnum;								//已入网节点数
	WORD    wDeNetnum;								//未入网节点数
	BYTE	byChlMode;								//信道配置模式 0－自动 1－手动
	BYTE	byChanelNo;								//无线信道号
	BYTE	byCACPower;								//主无线模块发射功率
	BYTE	byCACBaud;								//无线空中波特率
	WORD	wMesh;									//无线网络标识
	BYTE	byCACRouter;							//无线路由方式
	BYTE	byCACPre1;								//无线参数预留1
	BYTE	byCACPre2;								//无线参数预留2
	DWORD	dwRealFreq;								//实际运行的起始频段
	//状态信息(集中器统计)
	BYTE	byWork;									//当前工作状态 0空闲 1 抄表 2搜表 3广播 4故障
	DWORD	dwZBOkNum;								//日冻结载波表抄成功数量
	DWORD	dwVipOkNum;								//日冻结重点表成功数量
	DWORD	dw485OkNum;								//日冻结485表抄成功数量
	DWORD	dwZBMFrzOkNum;							//月冻结载波表抄成功数量
	DWORD	dwVipMFrzOkNum;							//月冻结重点表成功数量
	DWORD	dw485MFrzOkNum;							//月冻结485表抄成功数量
	BYTE	byResult;								//抄表完成标志
	DWORD	dwSTime;								//抄表开始时间
	DWORD	dwETime;								//抄表结束时间
	DWORD	dwSearchSTime;							//搜索开始时间
	DWORD	dwSearchETime;							//搜索结束时间
	WORD	wFoundNum;								//搜索到的表数量
	DWORD	dwNetBuildSTime;						//组网开始时间
	DWORD	dwNetBuildETime;						//组网结束时间
	//运行监视信息（LCD用）zhj 2014.8.25
	RTRunSta tRTRunSta;								//路由模块当前状态
}TRouterInfo;

typedef struct _TRouterInfo_CSG
{
	char	szFactory[3];		//厂商代码
	char	szChip[3];			//芯片代码
	WORD	wVer;				//版本号
	DWORD	dwVerTime;			//版本时间
	WORD	wIDNum;				//当前从节点数量
	WORD	wCollectOkNum;		//采集完成数量
	DWORD	dwStarTime;			//采集开始时间
	DWORD	dwEndTime;			//采集完成时间
	BOOL	bCollectOkFlag;		//采集完成标志
}TRouterInfo_CSG;
					
extern TSysData *gpSysData;

void InitSysData(void);
void sysSaveNvRam(void);
void sysFreshDaemon(void);
void sysYXDaemon(void);
void sys_SaveAI(DWORD dwTimeNow);

BYTE sysYXReadFromModule(void);
void sysYXReadDaemon(void);
DWORD sysPulsReadFromModule(BYTE byNo);
WORD sysYXReadVer(BYTE byFlag);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
