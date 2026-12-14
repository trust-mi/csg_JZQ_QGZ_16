///////////////////////////////////////////////////////////////
//	文 件 名 : fkflat.h
//	文件功能 : 
//	作    者 : 
//	创建时间 : 2009年3月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _FK_FLAT_H_
#define _FK_FLAT_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define MAX_MET_NUM				32					//485端口最多挂表个数
#define	MAX_DIFF_NUM			8
#define	MAX_ANALOG_NUM			8					//直流模拟量个数	
#define	MAX_VPORT_NUM			32					//最多虚拟连接个数
#define	MAX_VIPMET_NUM			20					//最大重点检测用户数（wbw）
#define MAX_METERTASK_NUM		500					//主站下发表任务个数
#define MAX_USER_SMALLNO		5					//支持的用户小类号个数

#define FLAG_SYS_CSG			BIT8				//南网扩充系统参数
#define FLAG_SYS_GDW			BIT9				//国网扩充系统参数	
#define FLAG_TASK_CSG			BIT10
#define FLAG_TASK_GDW			BIT11
#define FLAG_MP_GDW				BIT12
#define FLAG_MP_CSG				BIT13
#define	FLAG_MP					BIT0
#define	FLAG_GRP				BIT1
#define	FLAG_TASK				BIT2
#define	FLAG_SYS				BIT3
#define FLAG_PULSE				BIT4
#define FLAG_PULSEDD			BIT5
#define FLAG_METER				BIT6
#define FLAG_SYS_EX				BIT7

#define	MT_MP_GB				1					//保存表文件类型 公变
#define	MT_MP_VIP				2					//保存表文件类型 三相 重点
#define	MT_MP_PT				3					//保存表文件类型 普通

#define	MT_MP					1					//模块类型
#define	MT_GRP					2
#define	MT_SYS					3
	
#define	MP_METER				(1<<0)
#define	MP_SAMPLE				(1<<1)
#define	MP_PULSE				(1<<2)
#define	MP_ANALOG				(1<<3)
#define	MP_CALCUL				(1<<4)
#define MP_FPOINTER				(1<<5)				//故障指示器
	
#define	MT_YK					1
#define	MT_MEK					2
#define	MT_BEK					3
#define	MT_PDPK					4
#define	MT_BTPK					5
#define	MT_FRPK					6
#define	MT_TMPK					7

typedef struct
{
	WORD	wLoadMode;
	WORD	wLoadGap[6];
	WORD	wLoadFlag;
}TLoadInfo;

typedef struct _TMeterStatus{
	BYTE	byMFlag;								//最近一次抄读标志
	BYTE	byCSQ;									//载波信号强度
	BYTE	byListen;								//侦听次数
	BYTE	byPhase;								//相位
	BYTE    byRelayDeep;							//路由级数
	WORD    wRelayMPNo[3];		
	BYTE	byRelayAddr[3][8];						//路由信息
	DWORD	dwVirAddr;								//电表节点虚地址(LLBYTE用于抄小时冻结指针)
	BYTE	bySuccFlag;								//最近一次抄成功/失败标志(0x01-成功 0xFF-失败)
	DWORD	dwSuccTime;								//最近一次成功时间
	DWORD	dwFailTime;								//最近一次失败时间
	BYTE	byFailNum;								//最近连续未抄到次数
	WORD	wFailDays;								//连续抄表失败天数
	DWORD	dwLastDD[2];							//最近一次抄读成功时的正有功和正无功电能示值
	BYTE	byCtrlType;								//电表控制类型
	DWORD   dwMetPass;								//电表控制密码
	BYTE    abyZbNodeAddr[3][6];            		//載波从节点附属节点地址(wbw)
	BYTE	byRetryCnt;								//重发计数
	char	szSubVer[2];							//从节点版本
#if(FUNC_METEREVENT)								//电表事件主动上报
	BYTE	byIncEvNum[MAX_ZBMETEREVENT_NUM];		//事件新增次数（载波表用）
#endif
	BYTE	byTaskFlag;								//当前任务状态BIT0检验通道发送BIT1数据采集成功BIT2日冻结数据采集成BIT3瞬时数据采集完成
	BYTE	byReCnt;								//发送次数
	BYTE	byFrzFlag;								//5A:允许实时转冻结 其他:不允许实时转冻结
	TLoadInfo LoadInfo;							//负荷记录参数及标志
}TMeterStatus;

//测量点配置____START	
typedef struct _TMetCfg{
	WORD	wNo;									//序号
	WORD	wDrvID;									//通信规约类型
	BYTE	byPortNo;								//通信端口
	char	UserID[8];								//用户名
	char	Pass[8];								//通信密码
	BYTE	byCharSize;								//数据位
	DWORD	dwBaud;									//通信波特率
	DWORD	dwFlags;								//标志（停止位、校验位）
	DWORD	dwAddr;									//地址
	WORD	wAddrEx;								//地址高位
	BYTE	byFvNum;								//费率个数
	BYTE	byBits_Dec;								//小数位个数
	BYTE	byBits_Int;								//整数位个数
	BYTE	byDrvInd;								//通信规约下标
	char	szMeterAssetNo[16];						//电表资产号
	BYTE	byCHLAddr[6];							//采集器地址
#define		__FP_A									0xFA
#define		__FP_B									0xFB
#define		__FP_C									0xFC
#define		__FP_E									0xFE
	BYTE	byUserType;								//用户大类号及用户小类号D7~D4：编码表示本电能表所属的用户大类号，数值范围0~15，依次表示16个用户大类号。
													//D3~D0：编码表示本电能表所属的用户小类号，数值范围0~15，依次表示16套1类和2类数据项的配置
	char	szShowDesc[13];							//当地电能表显示号
	BYTE	byRunOrStop;							//停抄投抄标志							
	BYTE	byMeterLevel;							//电能表数据分级归类参数							
	TMeterStatus tMeterWork;						
}TMetCfg;

typedef struct TMutiMetCfgEx{
	WORD	wAutoDay;								//自动结算日
	WORD	wI_Max;									//最大电流
	BYTE	byMode_QPCal;							//正向无功计算模式
	BYTE	byMode_QRCal;							//反向无功计算模式
#if(MT_MODULE != MT_DF6203_JZQ)
	WORD	wPT;//zd删除	
#endif
	WORD	wV_Rated;								//额定电压
	DWORD	dwI_Rated_CON;							//额定电流			
	DWORD	dwW_Rated;								//额定负荷 0.1w(用户申报容量)
	BYTE	byConnectMode;							//接线模式
	long	nPower_Transformer;						//变压器容量
	long	nPower_UserReq;							//用户申报容量
#if(MD_CSG2015)	
	WORD	wPer_IUnbalOn;							//三相电流不平衡限值
	WORD	wPer_IUnbalOff;							//三相电流不平衡恢复限值
	WORD	wV_MaxHg;								//合格电压上限
	WORD	wV_MinHg;								//合格电压下限
	WORD	wPer_IExLoad;							//电流过负荷比例
	WORD	wPer_PowerExLoad;						//判断负荷过载相对额定值的比例
	WORD	wPer_PowerExLoadOff;					//负荷过载恢复
	WORD	wPer_I0AlmOn;							//0序电流报警	
	WORD	wPer_I0AlmOff;							//0序电流报警恢复	
	WORD	wPer_IExLoadOff;						//电流过负荷恢复系数
	WORD	wPer_VUnbalOn;							//三相电压不平衡限值
	WORD	wPer_VUnbalOff;							//三相电压不平衡恢复值
	WORD	wPer_VStart;							//启动电压
	WORD	wPer_VResume;							//恢复电压
	WORD	wPer_Istart;							//启动电流
	WORD	wPer_IResume;							//恢复电流
	WORD	wPer_Vdistort;							//电压畸变阀值
	WORD	wPer_Idistort;							//电流畸变阀值
	WORD	wPer_VdistortOff;						//电压畸变恢复阀值
	WORD	wPer_IdistortOff;						//电流畸变恢复阀值
	WORD	wPer_Factor[9];							//功率因素分段限值1~9
	BYTE	byHarmonicNum;							//监测谐波次数
	WORD	wPer_VdeviaionUp;						//电压偏差上限
	WORD	wPer_VdeviaionDwn;						//电压偏差下限
	WORD	wPer_FdeviaionUp;						//频率偏差上限
	WORD	wPer_FdeviaionDwn;						//频率偏差下限
	WORD	wFlick_long;							//电压长闪变
	WORD	wFlick_short;							//电压短闪变
	WORD	wPer_QStart;							//无功过、欠补偿告警发生
	WORD	wPer_QResume;							//无功过、欠补偿告警恢复
#elif(MD_GB2008)	
	WORD	wTT[12];								//ABC电阻R(0.001Ω)、电抗X(0.001Ω)、电导G(0.001S)、电纳B(0.001S)
	WORD	wPer_Factor1;							//功率因素分段限值1
	WORD	wPer_Factor2;							//功率因素分段限值2
	//告警配置						
	WORD	wV_MaxHg;								//合格电压上限
	WORD	wV_MinHg;								//合格电压下限
	WORD	wV_DXOn;								//断相门限
	WORD	wV_Over;								//过压门限
	BYTE	byVOver_Min;							//过压越限持续时间(min)
	WORD	wVOver_ResPer;							//过压越限恢复系数(0.01%)
	WORD	wV_Lack;								//欠压门限
	BYTE	byVLack_Min;							//欠压越限持续时间(min)
	WORD	wVLack_ResPer;							//欠压越限恢复系数(0.01%)
	WORD	wI_Over;								//过流门限
	BYTE	byIOver2_Min;							//过流越限持续时间(min)
	WORD	wIOver2_ResPer;							//过流越限恢复系数(0.01%)
	WORD	wI_Rated;								//额定电流门限
	BYTE	byIOver_Min;							//超额定电流越限持续时间(min)
	WORD	wIOver_ResPer;							//超额定电流越限恢复系数(0.01%)
	WORD	wI_MaxPhase0;							//0序电流上限
	BYTE	byI0Over_Min;							//超零序电流越限持续时间(min)
	WORD	wI0Over_ResPer;							//超零序电流越限恢复系数(0.01%)
	long	nPowerApparent_Max;						//视在功率上上限
	BYTE	byPAppOver2_Min;						//视在功率上上限越限持续时间(min)
	WORD	wPAppOver2_ResPer;						//视在功率上上限越限恢复系数(0.01%)
	long	nPowerApparent_Rated;					//视在功率上限
	BYTE	byPAppOver_Min;							//视在功率上限越限持续时间(min)
	WORD	wPAppOver_ResPer;						//视在功率上限越限恢复系数(0.01%)
	WORD	wPer_VUnbalOn;							//三相电压不平衡限值
	BYTE	byVUnbal_Min;							//电压不平衡越限持续时间(min)
	WORD	wVUnbal_ResPer;							//电压不平衡越限恢复系数(0.01%)	
	WORD	wPer_IUnbalOn;							//三相电流不平衡限值	
	BYTE	byIUnbal_Min;							//电流不平衡越限持续时间(min)
	WORD	wIUnbal_ResPer;							//电流不平衡越限恢复系数(0.01%)
	BYTE	byMin_Sy;								//连续失压时间限值

	//电能数据采集扩展2014.8.11
	BYTE	FnCurvTab[50];							//曲线冻结代号
	BYTE	FnCurvFrz[50];							//曲线冻结密度
#endif
}TMutiMetCfgEx;

typedef struct _TPulsCfg{
	BYTE	byDDType;								//脉冲对应的电度类型
	WORD	wConst;									//脉冲常数
	WORD	wMPNo;
}TPulsCfg;

typedef struct _TAnalogCfg{
	BYTE	byYCType;								//模拟量对应的遥测类型
	WORD	wMPNo;									//对应的测量点号
}TAnalogCfg;

typedef union _UMPCfg{
	TMetCfg	Met;
}UMPCfg;

//测量点公用配置
typedef struct{
	BYTE	byValid;								//测量点状态
	BYTE	byType;	
	BYTE	bySynFlag;								//同步标识
	//临时变量
	DWORD	dwPortID;								//该测量点所属端口
	WORD	wCT;
#if(MT_MODULE == MT_DF6203_JZQ)
	WORD	wPT;
#endif
	//特殊配置
	UMPCfg	Cfg;
}TMP;

//总加组配置____START
typedef struct _TGrpCfg{
	BYTE	byNo;									//总加组序号
	BYTE	byMPNum;								//总加测量点个数 
	BYTE	byCSGAddFlag;							//南网累加标识
	WORD	MP [16];								//总加测量点列表
	BYTE	AddFlag[16];							//总加测量点标志 D6: 0-正向;1-反向 D7:0-加 1-减
}TGrpCfg;

typedef struct _TGrp{
	BYTE	byValid;
	BYTE	byMin_Slide;							//功率计算滑差时间
	TGrpCfg	Cfg;
#if(MAX_YK_NUM)
	BYTE	byFlag_PK;								//功控投入标志
	BYTE	byFlag_EK;								//电控投入标志	
	BYTE	byFlag_PKSw;							//功控轮次标志
	BYTE	byFlag_MEKSw;							//月电控轮次标志(国网规约以此标识为主，启动及设参数时均需将此标识同步到byFlag_BEKSw)
	BYTE	byFlag_BEKSw;							//购电控轮次标志(国网规约此标识为byFlag_MEKSw的副本)	
	//临时限电
	BYTE	byCoft_PDPK;							//%
	long	nPower_PDPKFix;							//功率下浮控时功率值
	DWORD	dwPDOnTime;								//临时限电的起始时间

	//电量控
	long	nDD_MonFix;								//月电度定值
	long	nDD_SWSkp;								//轮次电量
	DWORD	dwBEKSheetNo;							//购电单号
	BYTE	byBEKFlag;								//购电标志
	long	nDD_BEK;								//购电量
 #if(MD_CSG2015)
	long	nLEFT_BEK;								//剩余电量
	WORD	wMins_PD;								//下浮控时间
	long	nDD_BEKAlarm;							//购电控告警值	
	//厂休控制
	long	nPower_FRFix;							//厂休控定值
	WORD	wMins_FRStart;							//厂休控限电起始日期
	WORD	wMins_XD;								//限电时间
	BYTE	byFlag_FRXD;							//厂休限电标志
 #elif(MD_GB2008)
	BYTE    byMin_PDPKSlide;						//临时限电滑差时间
	BYTE	byMin_PDDelay;							//下浮控后控后冻结值
	long	nPower_PDFrz;							//下浮控控后冻结值
	BYTE	byCoftDir_PDPK;							//下浮控方向
 #endif
#endif
}TGrp;

//总加组配置____END
typedef struct _TDiffCfg{
	BYTE	byValid;
	BYTE	byDiffNo;								//差动组号
	BYTE	byGRP_Contrast;							//对比总加组号/对比测量点号
	BYTE	byGRP_Ref;								//参照总加组号/比较测量点号
	BYTE	byDifType;								//差动类型/差动规则
	BYTE	byMin_Interal;							//差动间隔
	BYTE	byLmtRelVal;							//越限相对偏差值
	long    lLmtAbsVal;								//越限绝对偏差值，缺省kWh/差动报警的最小绝对偏差
	WORD	wPer_AlmOn;								//报警阀值(0.01%)
	WORD	wPer_AlmOff;							//报警恢复阀值
	BYTE	byDataType;								//差动数据类型
	BYTE	byDataNo;								//差动数据编号
}TDiffCfg;				

typedef struct _TAnalogExCfg{
	WORD	wCoft;									//变比
	WORD	wMax_Hg;								//直流模拟量上限
	WORD	wMin_Hg;								//直流模拟量下限
	WORD	wZLStart;								//量程起始
	WORD	wZLEnd;									//量程结束
	BYTE	byFrzInterval;							//冻结密度
}TAnalogExCfg;

typedef struct{
	BYTE	byPortNo;								//终端通信端口号(wbw)
	BYTE	byPortContrl;							//与终端接口端的通信控制字
	DWORD   dwPortRate;								//与终端接口对应端的通信速率（bps）
	BYTE	byFunc;									// 0-抄表,1-485总线级联,2-485被抄,3-485上传
}TPortSetCfg;

typedef struct{
	BYTE	byAutoStartFlag;						//自动搜表定时任务启动/停止标志 BIT0 0-禁止；1-启动，其他备用
	DWORD	dwautoTime;								//DDHHMM自动搜表时间：日为0则每日启动，否则每月启动
	BYTE	byAutoHour;								//搜表时长：数值范围0~12，单位小时 0表示不需要设置时长，集中器或路由执行控制进行一个轮次的自动搜表
	BYTE	byAutoWaitTime;							//广播采集器搜表后的等待时间 数值范围0~60，单位为分钟。0表示不广播采集器搜表
}TAutoMater;//自动搜表参数

typedef struct{
	BYTE	byHMStartFlag;							//手动启动搜表启动/停止 BIT0 0-停止，1-启动
	BYTE	byHMHour;								//搜表时长数值范围0~12，单位小时 0表示不需要设置时长，集中器或路由执行控制进行一个轮次的自动搜表
	BYTE	byHMWaitTime;							//广播采集器搜表后的等待时间 数值范围0~60，单位为分钟。0表示不广播采集器搜表
}THandMater;//手动搜表参数

typedef struct _TPkTM{
	BYTE	byTmNum;								//时段个数
#if(MD_GB2008)
	WORD	Mins_TMEnd[19];							//时段(相对于0点的结束时间)
	BYTE	Type_TM[19];							//0-不控制 1-控制 2-控制2	
#elif(MD_CSG2015)
	TTime	TimeStart;								//时段执行开始时间
	TTime	TimeEnd;								//时段执行结束时间
	BYTE	byFreq;									//执行频率
	WORD	awStartMin[8];							//时段开始时间
	BYTE	byTMValid;								//时段投入标识
	DWORD   adwFixVal[8];							//时段定值
#endif	
	DWORD	dwFlag;									//标志omm
}TPkTM;				

typedef struct _TEkTM{
#if(MD_GB2008)
	TTime	TimeStart;								//时段执行开始时间
	TTime	TimeEnd;								//时段执行结束时间
	BYTE	byFvNum;								//终端电能费率个数
	BYTE	Type_TM[48];							//时段的费率序号0~13
	long	Fv[48];									//费率
#else
	BYTE	byFvNum;								//终端电能费率个数
	BYTE	Type_TM[48];							//时段的费率序号0~13
#endif
}TEkTM;				

//zdzh
typedef struct _TTDCJCfg{//停电采集配置
	BYTE byCJFlag;									//采集标志 D0 1有效 0无效;D1 1随机选择 0 固定采集点
	BYTE byCJGap;				
	BYTE byTmLmt;									//抄读时间限值  min
	WORD wMPCnt;									//最大6个
	WORD wMPNo[6];
	WORD wTDMinGap;									//停电时间最小有效间隔
	WORD wTDMaxGap;									//停电时间最大有效间隔
	WORD wBETMLmt;									//停电事件起止时间偏差限值
	WORD wTDSectLmt;								//停电事件时间区段偏差限值
	WORD wVOffLmt;									//终端停电发生电压限值
	WORD wVOnLmt;									//终端停电恢复电压限值
	BYTE byUpFlag;									//主动上报标志位
}TTDCJCfg;				

typedef struct _TJQDSCfg{
	BYTE bySTEnFlag[2];								//对时开关  0-关 1-开 (电表的还包括对时方式)
	BYTE bySTCyc[2];								//对时周期，每隔一个周期自动开始一次电表对时操作，单位是一天
	WORD wSTS[2];									//对时开始时间 分时，相对00点秒数
	WORD wSTE[2];									//对时结束时间 分时，相对00点秒数
	BYTE bySTTime_Min;								//对时最短间隔，终端有，电表没有(分钟)
	BYTE bySetTime_Count[2];						//允许对时次数
	BYTE byRTCLmt[2];								//时钟阀值  单位s
	BYTE byMax_TSD;									//上电事件生成最大延时时间
}TJQDSCfg;

//国标2008规约端口采集配置
typedef struct _TGDWCJCfg{
	WORD	wCBRunFlag;								//台区集中抄表运行控制字
	DWORD	dwCBTimeFlag;					
	WORD	wCBStartTime;							//抄表时间
	BYTE	byCjInterval;							//抄表间隔

	BYTE	bySetTimeDay;							//对钟日 0代表每日
	WORD	wGBSetTime;								//广播对钟时间
	BYTE	byCBPerdNum;							//允许抄表时段数m（0≤m≤24）
	WORD	wCBStartTm[24];							//第1~24个允许抄表时段开始时间
	WORD	wCBEndTm[24];							//第1~24个允许抄表时段结束时间
}TGDWCJCfg;				

typedef struct _TCSGCJCfg{
	DWORD	dwCBStartTime;							//采集基准时间（相对于2000年的秒数）
	BYTE	byCjUnit;								//采集间隔单位(0~3 对应分、时、日、月)
	BYTE	byCjInterval;							//抄表间隔
}TCSGCJCfg;				

typedef struct _TCSGMeterCJCfg{
	BYTE	byValid;								//是否有效
	WORD	wSaveNum;								//存贮点个数
	BYTE	byMeterType;							//01-02-03 ff,其余值无效
	BYTE	byMeterAttr;							//重点用户属性
	BYTE	byDANum;
	WORD	awDA[100];
	BYTE	byDINum;
	DWORD	adwDI[100];
}TCSGMeterCJCfg;

typedef struct _TCSGCalCfg{
	DWORD	dwDI;									//所属数据类型
	WORD	wMPNo;									//所属测量点号
					
	WORD	awMPS[8];				
	BYTE	AddFlag[8];								//1-加，0x81-减，0-无效
}TCSGCalCfg;				
				
typedef struct _TCSGDiffCfg{				
	DWORD	dwDI;									//差动数据类型
	WORD	wMP_Comp;								//比较
	WORD	wMP_ByComp;								//被比较
	DWORD	dwAbsErr;				
	WORD	wVal_Happen;							//发生值
	WORD	wVal_Recv;								//恢复值
}TCSGDiffCfg;				
				
//终端基本参数
typedef struct _TSysCfg{
	DWORD	dwOldVer;								//上一次版本
//南网、国网公用参数(在铁电RAM中存贮通讯参数,IP、端口、APN、终端地址、行政区码)
	DWORD	dwIP;
	WORD	wPortNo;
	DWORD	dwIP_Bak;								//备用1IP
	WORD	wPortNo_Bak;							//备用1端口
	DWORD	dwIP_Bak2;								//备用2IP
	WORD	wPortNo_Bak2;							//备用2端口
	char	Phone[17];								//主站电话号码
	char	PhoneBak[17];							//主站电话号码1
	char	APN[17];								//APN
	char	SMS[17];								//短信中心号码
	DWORD	dwIP_Proxy;								//代理服务器IP（在能效采集器中当做行政区划码A1(,(A2/A3合用wCitiCode) A4用负控地址))
	WORD	wPortNo_Proxy;					
	char	LogUser[33];							//GPRS/CDMA登录用户名和密码
	char	LogPswd[33];							//GPRS/CDMA登录密码
	BYTE	byMin_Tick;								//心跳间隔
	WORD	wSecs_ReDialInterval;					//永久在线模式重拨间隔(秒)
	BYTE	byMaxReDialNum;							//日最大重拨次数
	BYTE	byTCPUDPMode;							//TCP/UDP模式
	DWORD	dwCityCode;								//城市区位码
	DWORD	dwFKAddr;								//终端地址
	BYTE	byVMode;								//虚拟专网工作模式	
	WORD	wLocalPort;								//本地端口
	DWORD	dwNetLIP;								//网络本地IP
	DWORD	dwNetLMask;								//网络本地IPMask
	DWORD	dwIP_Gate;								//网络网关
	BYTE	byIPMode;								//有线网络IP地址获取方式
	BYTE	byPSWDNo;								//密码算法编号
	WORD	wPSWD;									//密码认证方案参数
	DWORD	dwMaxMonFlow;							//最大月通信流量	
	BYTE	byAnalogNum;							//模拟量配置路数
	TAnalogCfg	AnalogCfg[MAX_ANALOG_NUM];
	DWORD	dwAnalogValid;	
	BYTE	byPulsNum;								//脉冲配置路数
#if(MAX_PULSE_INPUT)		
	TPulsCfg	PulsCfg[MAX_PULSE_INPUT];
	DWORD	dwPulseValid;		
#endif
	TPortSetCfg PortSetCfg[MAX_DWONPORT_NUM];		//下行通信模块配置
	DWORD	dwLcdPass;
	BYTE	byFlag_YXType;							//遥信类型标志
	//.				
	long	nPower_Safe;							//终端保安定值
	DWORD   dwMAC;									//网卡物理地址低4字节
	WORD    wMACEx;									//网卡物理地址高2字节
//南网扩充				
#if(MD_CSG2015)
	BYTE	MediumType[3];							//介质类型
	BYTE	AmlUpMask[32];							//告警上报屏蔽字
	BYTE	AmlMask[32];							//告警判断屏蔽字
	BYTE	EventMask[32];							//事件记录屏蔽字
	WORD	wAccountMDD;							//月电量结算日时（高字节日，低字节时）
	WORD	wAccountMHG;							//月电压合格率结算日时（高字节日，低字节时）
	BYTE	byAccountDayDD;							//日电量结算时
	BYTE	byAccountDayHG;							//日电压合格率结算时

	BYTE	byUp_Min;								//过载判断时间
	BYTE	byUpRecv_Min;							//过载恢复判断时间
	BYTE	byDwn_Min;								//失压失流判断时间
	BYTE	byDwnRecv_Min;							//失压失流恢复判断时间
	BYTE	byVErrSeq_Min;							//电压逆相序判断时间
	BYTE	byVErrSeqRecv_Min;						//电压逆相序恢复判断时间
	BYTE	byRevPolar_Min;							//电流反极性判断时间
	BYTE	byRevPolarRecv_Min;						//电流反极性恢复判断时间
	BYTE	byTimeErr_Min;							//电表时钟异常阀值
	BYTE	byFlyErr;								//电能表飞走阀值(缺省为10倍)
	WORD	wDD_MetStop;							//电表停走阀值(0.1KWh)
	DWORD	dwAlmDD;								//剩余金额不足阀值
	TCSGCJCfg CJCfg[MAX_DWONPORT_NUM]; 	
	//采集表参数配置表
	TCSGMeterCJCfg MeterCJCfg[MAX_CJCFG_NUM];
	//运算量配置
	BYTE	byCalNum;								//运算量个数
	DWORD	dwCalValid;								//运算量有效标识
	TCSGCalCfg	CalCfgs[MAX_CAL_NUM];
	//差动配置
	BYTE	byDiffNum;								//差动量个数
	DWORD	dwDiffValid;							//差动量有效标识
	TCSGDiffCfg	DiffCfgs[MAX_DIFF_NUM];
	DWORD	dwMode_APQ;								//终端组合有功LL,组合无功1LH、组合无功2HL标识
	//级联控制 
	DWORD	JLSlavePB[4];
	DWORD	JLSCode[4];
	DWORD	dwJLMAddr;
	DWORD	dwJLMCode;
	DWORD	dwJLSAddr;
	DWORD	dwJLSCode;
	BYTE	bySec_MTxTimeOut;						//主终端等待从终端超时
	BYTE	bySec_STxTimeOut;						//从终端等待从终端超时
	WORD	wJLCT;				
	WORD	wJLPT;		
	BYTE	byCompression;							//压缩模式
#if(FUNC_AUTOMATER)
	TAutoMater AutoMater;							//自动搜表参数
	THandMater HandMater;							//手动搜表参数
#endif
#if(MD_LPK101)
	BYTE	byFCpTType;								//对比时间模式(0:15,1:30,2:45,3:60)
	BYTE	byFTCnt;								//对比时段个数
	WORD	wFValue;								//对比阈值
	WORD	wCmpMPNo;								//对比的测量点号
	DWORD   dwLPKRFAddr;							//RF模块地址

	WORD wSDCur;			//速断电流
	WORD wSDDelay;			//速断延时
	WORD wOverCur;			//过流电流
	WORD wOverDelay;		//过流延时
	WORD wJDZDCur;			//接地暂态电流增量
	WORD wJDPhaseratio;		//接地电场下降比例
	WORD wJDPhaseDelay;		//接地电场下降延时
	WORD wCBackTime	;		//指示器归复时间
	WORD wRFMoTime;			//RF主动发送间隔
#endif
//参数初始化时注意初始化相关参数
 #if(MAX_YK_NUM)
	BYTE	Sw2YK[MAX_YK_NUM];						//轮次和开关号（数组中为实际的开关号）
	WORD	wMins_YKTime;							//遥控拉闸时间（单位：分钟 0代表遥控后不自动合闸，否则代表延时本时间后自动合闸）
	WORD	wMins_YKAlm;							//拉闸命令告警时间
	DWORD	dwSecs_PKJumpAlm;						//功控跳闸告警时间
	DWORD	dwSecs_PKResume;						//功控跳闸恢复时间
	WORD	wPer_MEKCoft;							//月电控浮动系数
	BYTE	byDir_MEKCoft;
	TEkTM	EkTM;
 #endif
#if((MAX_YK_NUM)||(MT_MODULE == MT_DF6204))
	TPkTM	PkTM[4];
	BYTE	byDir_PKCoft;							//上下浮标志
	WORD	wPer_PKCoft;							//时段功控浮动系数	
#endif
	DWORD	dwCTInfo[3];							//ABC三相判据

//国网扩充
#elif(MD_GB2008)
	WORD	wMs_RTSDelay;							//终端数传机延时时间
	WORD	wSecs_TxDelay;							//终端作为启动站允许的发送延时
	WORD	wSec_AckTimeOut;						//确认超时时间
	BYTE	byRetryNum;								//重发次数
	BYTE	byFlag_SOEAck;							//需要主站确认的通信服务标志
	//中继				
	BYTE	byState_FWD;							//中继使能禁止标志
	BYTE	byFlag_FWD;								//中继地址有效标识
	WORD	Addr_FWD[16];							//中继地址
	//总加组				
	WORD	Addr_Group[8];							//组地址
				
	//代理端口	
	BYTE	byProxyType;							//代理类型
	BYTE	byProxyConMode;							//代理服务器连接方式
	char	szProxyUsr[21];							//代理用户名
	char	szProxyPwd[21];							//代理密码

	BYTE	Flag_EventRec[8];						//事件记录标志
	BYTE	Flag_EventLev[8];						//事件等级标志
				
	BYTE	byVRetryNum;							//被动激活重拨次数
	BYTE	byMins_NoComData;						//被动模式连续无通信自动断线时间(分)
	DWORD	dwPerdFlag;								//D0~D23(0~23h) 允许在线时段

	TGDWCJCfg	CJCfg[MAX_DWONPORT_NUM];			//交流位于0口

	TDiffCfg	DiffCfgs[MAX_DIFF_NUM];				//差动配置表
	//级联配置
	BYTE	byJLType;								//级联类型0x5a-为从终端
	BYTE	byJLPortNo;								//终端级联通信端口号
	//D7-D5 Baud（bps）：0~7依次表示300，600，1200，2400，4800，7200，9600，19200	
	//D4 0/1：1/ 2停止位 D3 0/1：无/有校验 D2 0/1：偶/奇校验 D1D0 0~3：5-8位数
	BYTE	byJLCtrl;								//级联通信控制字
	WORD	wJLReportTmLmt;							//接收等待报文超时时间	ms	
	WORD	wJLByteTmLmt;							//接收等待字节超时时间	ms
	BYTE	byJLReCnt;								//级联方（主动站）接收失败重发次数 次
	BYTE	byJLPeriod;								//级联巡测周期min
	BYTE	byJLNum;								//终端级联个数
	WORD	Addr_SlavePB[4];						//从配变终端地址列表
	WORD	ACode_SlavePB[4];						//从配变终端行政区码
//.
	BYTE	byFlag_YXValid;							//遥信有效标志(D0-D3对应遥信输入D4--为门节点 0--常开,1--常闭)
	BYTE	Min_PKAlarm[4];							//功控轮次告警时间
	DWORD	dwFlag_CFAlarm;							//催费告警标识
	
	BYTE	byUsrTypeF3[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的1类数据Fn
	BYTE	byUsrTypeF4[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的1类数据Fn
	BYTE	byUsrTypeF5[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的1类数据Fn
	BYTE	byUsrTypeF6[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的1类数据Fn
	BYTE	byUsrType2F3[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的2类数据Fn
	BYTE	byUsrType2F4[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的2类数据Fn
	BYTE	byUsrType2F5[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的2类数据Fn
	BYTE	byUsrType2F6[MAX_USER_SMALLNO][33];		//BYTE[0]大类号BYTE[1]小类号BYTE[2-32]支持的2类数据Fn




	char    szAPN1[17];				//APN1
	
	
	
	TTDCJCfg TdCJCfg;				//停电配置参数
	TAnalogExCfg	AnExCfg[MAX_ANALOG_NUM];
#endif
	//未写入文件中
#define  YK_MASK_OFFLAG				0x1F00			//0001111100000000
	WORD	wFlag_Ctrl;				//BIT0 保电投入 //BIT9,10,11,12,13为遥控投入 15配变功控
	DWORD	dwSecs_BDStart;			//保电投入起始时间
	DWORD	dwMins_BD;				//保电时间
	BYTE	byHour_AutoBD;			//自动保电时间








	//基本配置
	BYTE	byRollScreenTm;			//翻屏时间（循显时）
  	WORD	wMins_AutoDay;			//终端抄表时间
	BYTE	byGRPNum;				//总加组配置路数
	BYTE	byTaskNum;				//任务个数	
	//告警配置	
	DWORD	dwPer_Vxb0;				//总畸变电压含有率上限GB
	DWORD	dwPer_VxbJ;				//奇次谐波电压含有率上限GB
	DWORD	dwPer_VxbO;				//偶次谐波电压含有率上限
	DWORD	dwPer_VxbLmt[18];		//2-19次谐波电压含有率上限
	WORD	Imaxxb[20];				//谐波电流上限	
	int		nDD_MaxErr;				//电能量超差阀值
	int		nDD_FlyErr;				//电能表飞走阀值
	WORD	wMin_MetStop;			//电表停走阀值
	WORD	wMin_MetTimeErr;		//电表误差阀值
	WORD	wSec_SetTimeMax;		//电表对时阀值
	
	//遥控
	BYTE    byFlag_YK;				//遥控投入标志
	BYTE	Fv[48];					//费率表
	DWORD	dwFlag_VoiceAlarm;		//终端声音告警

//以太网本地IP配置	
	BYTE	byNetMode;				//网络工作模式，0-客户端；1-服务器 2-混合模式
//由测量点参数文件更新	
	BYTE    byVipNum;            //台区集中抄表重点户个数(wbw)
#if(MAX_ZBMULTIMETER_NUM)	
    WORD    awVipDev[MAX_ZBMULTIMETER_NUM];      //重点户的电能表 + 三相工商业用户使用
#endif
	WORD	awPubDev[MAX_MULTIMETER_NUM];	//公用配变设备对应表
	WORD	MetNoMP[MAX_MP_NUM];	//表计测量点序号列表 
	
	//载波相关
	BYTE	byRouter;		//(BIT0)实时数据模式： 0-定时抄表  1-即时抄表

	
	
	WORD	wSeachingTime;	//搜索持续时间（分钟）//重庆F99
	WORD	wWorkingTime;	//抄表时间（分钟）	  //重庆F99
	WORD	wLeaningTime;	//学习路由时间（分钟）//重庆F99
	BYTE	bySearchOnOff;	//自维护定时任务启停标志				//江苏
	DWORD	dwSearchTime;	//自维护起始时间(4字节：预留|日|时|分)	//江苏
	BYTE	bySearchHour;	//自维护允许执行时间(小时数)			//江苏  //停用zhj2014.10.13

	

//电能数据采集扩展2014.6.25
	DWORD  DI[4][MAX_METEREVENT_NUM];	
	BYTE   DILevel[4][MAX_METEREVENT_NUM];	
	WORD   awEventCjUnit[3];		//高字节周期数值，低字节周期单位
//电能表对终端对时开关
	DWORD  dwSwitchCtrl;	//0x12345678 代表对时开关打开，其余值为关闭		
	DWORD	dwPwdErrTime;
	BYTE	byPwdFlag;
	BYTE	byFrzDelay;		//抄冻结数据延时
	BYTE	byDFrzSel;		//冻结选择方案 0-电表没有冻结时取终端冻结，1-电表冻结
	BYTE	byDFrzOffset;
	BYTE	byMFrzOffset;
	WORD	wJSMPNo;		//校时测量点
	WORD	wJSrelativeTime;//校时相对误差
	BYTE	byHreatTPFlag;							//心跳帧时标开关：0-关、1-开
	DWORD	dwCommDelaySec;							//通信通道时间超时阈值
	DWORD	dwDMDataMode;							//日月冻结数据采集模式字

	//分段校时参数
	BYTE byFDJSValid;								//分段广播校时开关
	BYTE byFDJSNum;									//分段对时执行总次数
	BYTE byFDBroadInterval;							//两次广播间隔，默认20分钟
	BYTE byFDJSInterval;							//两次校时间隔，默认4分钟
	DWORD dwFDJSStartTime;							//分段广播对时开始时间
	DWORD dwFDJSEndTime;							//分段广播对时结束时间
	DWORD dwMetCurvInterval[8];						//数据标识采集间隔0610xxxx
}TSysCfg;

typedef struct MeterTask
{
    BYTE byMeterNo[8];
	BYTE byMeterKey[32];
	BYTE byAuth[32];
	BYTE byStatus;  //完成标志
}MeterTask; 

typedef struct{
	BYTE  byArray1[16][16][34]; //16个大类 16个小类 C配置
	BYTE  byArray2[16][16][34]; //16个大类 16个小类 D配置
	BYTE  byChannel;	//无线信道号：BIT7:模式(0-自动,1-手动)	BIT6~0:信道号
//以下为国网新规范扩充
	BYTE byLong[5]; //经度
	BYTE byLat[5];  //纬度
	BYTE  byFinished;   //任务是否完成标志
	WORD  wP0P1;      //任务格式
	WORD  wTaskType;  //任务类型
	WORD  wTaskLen[2];  //任务长度
	BYTE  byTaskContent[2][256];
	WORD  wAuthTaskNum; 
	WORD  wCheckTimeTaskNum; 
	MeterTask meterTask[500]; 

	BYTE  byAAStatus;// 0,表号，1全a
	BYTE  byAllMeterAuth[32];
	BYTE byFileFlag[129];
	DWORD dwOldVer;
	/*************************************************
	* dwBitConsole:按位控制的参数开关 1－开 0－关
	*	-BIT0：总线抄表模式开关(河南郑州局)
	*	-BIT1：电表事件循抄开关(电表事件上报) zhj 2014.8.20
	*	-BIT2：追补3天数据开关 zhj 2014.10.29
	*************************************************/
	DWORD dwBitConsole;		//zhj 2014.7.12
	//巡显设置
	DWORD	dwDisplayCtrl;	//shw 2014.11.8 显示控制字（对应位为0时，允许显示[避免老程序升级时该项参数为0导致不巡显]）
	TJQDSCfg JQDSCfg;			//..需要保存到文件中的参数包括终端精确对时，电表精确对时
}TSysCfgEx;



//负控系统配置____END
#define		FKTK_CLASS1		1		//1类任务
#define		FKTK_CLASS2		2		//2类任务
#define		MAX_GBTASK_DINUM		100

typedef struct _TTkGBCfg2{
	WORD	wDA;
	WORD	wDT;
}TTkGBCfg2;

typedef struct _TTkTime{
	BYTE	byTime;					//时间
	BYTE	byUnit;					//时间单位 0-3 分、时、日、月
}TTkTime;

typedef struct _TTkGBCfg{
	TTime	BaseTime;				//发送基准时间
	TTkTime	Interval_Up;			//上送数据间隔
	BYTE	byFre_Up;				//上送数据抽取倍率
	BYTE	byDataNum;				//数据项个数
	TTkGBCfg2 Cfg2[MAX_GBTASK_DINUM];	//数据项内容
}TTkGBCfg;

//普通任务配置
typedef struct _TCSGGTaskCfg{
	BYTE	byValid;				//有效标识
	BYTE	byTaskNo;				//任务号
	DWORD	dwUpBaseTime;			//上报基准时间
	WORD	wUpInterval;			//上报间隔(高字节单位0~3 低字节时间间隔)				
	BYTE	byUpAttr;				//上报属性
	DWORD	dwCjBaseTime;			//采集基准时间
	WORD	wCjInterval;			//上报间隔(高字节单位0~3 低字节时间间隔)				
	BYTE	byFre_Up;				//数据抽取频率
	WORD	wExeTimes;				//任务执行次数
	BYTE	byDANum;				//信息点组数
	BYTE	byDINum;				//DI个数
	WORD	awDA[100];				//信息点组
	DWORD	adwDI[100];				//DI点组
}TCSGGTaskCfg;

//中继任务配置
typedef struct _TCSGFwdTaskCfg{
	BYTE	byValid;				//有效标识
	BYTE	byTaskNo;				//任务号
	DWORD	dwUpBaseTime;			//上报基准时间
	WORD	wUpInterval;			//上报间隔(高字节单位0~3 低字节时间间隔)				
	BYTE	byUpAttr;				//上报属性
	DWORD	dwCjBaseTime;			//采集基准时间
	WORD	wCjInterval;			//上报间隔(高字节单位0~3 低字节时间间隔)				
	BYTE	byFre_Up;				//数据抽取频率
	WORD	wExeTimes;				//任务执行次数

	BYTE	byPortNo;				//端口号
	BYTE	byBaud;					//端口波特率
	BYTE	byChkMode;				//校验方式
	BYTE	byCharSize;				//字符大小
	BYTE	byStopBits;
	BYTE	byTimeOut;				//超时时间（秒）
	BYTE	byLen;
	BYTE	FwdData[100];			//中继数据
}TCSGFwdTaskCfg;

typedef struct _TCSGTaskCtrl{
	TCSGGTaskCfg	GCfg[MAX_FKTASK_NUM];
	TCSGFwdTaskCfg  FwCfg[MAX_FKTASK_NUM];
}TCSGTaskCtrl;

typedef struct _TFKTask{
	BYTE	byTaskNo;		//任务号
	BYTE	byType;			//任务类型
	BYTE	byFlag_Ctrl;	//任务启动停止标志	

	TTkGBCfg Cfg;		//任务配置
}TFKTask;
extern TMutiMetCfgEx gMutiMetCfgEx[];

extern TSysCfg gSysCfg;
extern TSysCfgEx gSysCfgEx;
extern TFKTask gFKTask[MAX_FKTASK_NUM];
#if(MUSER==MAR_ZHE_JIANG)
extern BYTE gbyRequestTimeFlag;
#endif
extern DWORD gdwAlmFlag;

TMP *pGetMP(WORD wMPNo);
WORD GetMPNo(WORD wNo);
BOOL IsVipMP(WORD wMPNo);
WORD MP2PubDev(WORD wMPNo);
WORD PubDev2MP(WORD wI);
WORD MP2VipDev(WORD wMPNo);
WORD MP2VipDevEx(WORD wMPNo);
WORD VipDev2MP(WORD wI);
TMutiMetCfgEx *pGetMetCfgEx(WORD wMPNo);
WORD GetMetIdleNo(WORD wDefMPNo);
BOOL DB_AddMP(WORD wMPNo,BYTE byType,UMPCfg *pMPCfg);
void DB_DeleteMP(WORD byMPNo);
WORD GetJCMPNo(void); 
WORD GetMPTab(DWORD dwPortID,WORD *pMPTab);
TMP *GetNextValidMp(WORD wMPNo);
WORD GetAllMeterSum(void);
void WriteMPCfgs(void);
HPARA GetRouterInfo(void);
TGrp *pGetGrp(BYTE byGRPNo);
void grp_ClrData(BYTE byGRPNo);
static DWORD grpStatusRead2(BYTE byGRPNo,DWORD dwNo);

BOOL IsAlmStatus(void);
BOOL IsAlmStatusEX(void);
void popInfoWrite(DWORD dwNo,DWORD dwArg0,DWORD dwArg1);
void AlmInfoWrite(BYTE byType,BYTE byGRPNo,DWORD *pPara);
BOOL MeterIsOK(WORD wMPNo);
void MeterFail(WORD wMPNo);
void InitPara(BYTE byType);
void InitFKData(void);

WORD GetMPNumByPort(BYTE byPortNo);
extern BOOL ClearMaxDemand(void);
#include "sysPara.h"
#include "taskPara.h"
#include "mpPara.h"
#include "grpPara.h"
#include "sysEvent.h"

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
