#ifndef _RIFLAT_H_
#define _RIFLAT_H_
//运行信息
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define UPDATE_LCD              BIT0
#define IP_NOCHANGE             (BIT1 | BIT2) 
#define IP_CHANGE			    (BIT1 | BIT3)  
#define UPDATE_CANMASK			BIT4

//6203用
#define MAX_HIS_NUM		70
#define	MAX_HXL_NUM		200

typedef struct{
	DWORD dwMCCnt;
	DWORD dwMCTime;
}PACK TMCDrv;

typedef struct _TMC{
	WORD wPJS;		//平均数
	WORD wPJSNum;

	DWORD dwOldMCCnt;
	DWORD dwMCCnt;
	DWORD dwMCTime;

	DWORD dwHisMCCnt[MAX_HIS_NUM];
	DWORD dwHisMCTime[MAX_HIS_NUM];
}TMC;

typedef struct _TYx{
	DWORD  dwTM;		
	BYTE  byOldStatus;	
}TYx;
typedef struct _TYxTmp
{
	//..因用广西通用，因此这里模拟量等都带着但南网的不用
	//和模块通信相关
	DWORD	dwLastTxTime;		//最后一次发送时间
	DWORD	dwLastRxTime;		//最后一次接收时间
	DWORD	dwRxOKTime;			//最后一次接收到有效数据帧时间
	DWORD	dwPulsNum[5];
	WORD	wAnalogI;
	WORD	wAnalogU;
	WORD    wYXModuleVer;
	BYTE	byOffset;			//发送帧序列号，
	BYTE	byTxCount;
	BYTE	RxBuf[64];			//接收缓冲区
	BYTE	byRxWptr;
	BYTE    byLedStatusToModule;
	BYTE	byYXStatusFromModule;
	BYTE	byYXBWStatusFromModule;	
}TYxTmp;
typedef struct{
	BYTE	cClearNVRAMFlag;			//清NVRAM数据区的标志
	BYTE	byUpDateCtrl;				//系统刷新控制
	BYTE	wLastTaskID;
	BYTE	byACDCFlag;					//交直流供电标志
	DWORD	dwImagicB;
	TYx		Yx[10];
	BYTE	byYXStatus;
	BYTE	byYXBWStatus;
	BYTE	byYXBWStatus2;
	DWORD	PulseCnt[8+1];				//用于脉冲计数及校验码
	TMC		MC[8];
	DWORD	dwMCWptr;	
	BYTE	ActiveBit;	
	BYTE	ChangeBit;
	BYTE	PulseOldState;	
	BYTE	FDCount[8];	
	int		Power[8];
	//需量计算
	DWORD	dwHXLPtr;
	DWORD	XLBuf[8][MAX_HXL_NUM];
	DWORD	PulseXL[8];
	//电能
	DWORD	DD[8][5];
	DWORD	dwDDCheck;	
	DWORD	dwImagicE;
	//..遥信模块需要
	TYxTmp  YxTmp[1];
	DWORD	dwFreshPulseDDFlag;	//刷新脉冲电度标识 BIT0--刷新脉冲， BIT1--刷新脉冲电度
}TRunInfo;

/* 下面结构体只为从内核读取脉冲个数用，ioReadb调用*/
#define IOCTL_SETpRI      _IOW('D', 2, long)   //脉冲设置命令
#define IOCTL_GETpRI      _IOR('D', 3, long)	//读脉冲结构体命令
/*Pulse io define*/
typedef struct _TMCTmp{
	DWORD	dwOldMCCnt;
	DWORD	dwMCCnt;
	DWORD	dwMCTime;
}TMCTmp;

typedef struct _TRunInfoTmp{
	TMCTmp	MC[8];
	BYTE	ActiveBit;
	BYTE	ChangeBit;
	DWORD	PulseOldState;
	BYTE	FDCount[8];
}TRunInfoTmp;

typedef struct{
	DWORD	dwImagicB;
	DWORD	SysReg[0x1000];	
	TRunInfo RI;	
	DWORD	dwImagicE;
}TSysNvRam;

#if(MOS_MSVC)
#pragma pack(1)
#endif
//应用程序配置(固定60字节,大小改变会影响系统)
typedef struct _TAppCfg{
	BYTE	byUserID;					//用户类型
	BYTE	byMin_ReYK;					//跳闸后重新跳闸时间
	BYTE	Reserv[58];
}TAppCfg;
#if(MOS_MSVC)
#pragma pack()
#endif

typedef struct _TVar{
	BYTE bySysInit;						//系统初始化标识，BIT0-脉冲参数初始化
	BYTE bySysCtrl;						//系统控制标识BIT0-系统复位
	BYTE byUserNum;						//用户个数
	BYTE byMaxUserNum;					//最大用户个数
	BYTE  bySaveDelay;					//存盘时间点延时

	BYTE wMaxTaskNum;					//最大安装的任务数量
	BYTE wTaskNum;						//实际安装的任务数量
	BYTE wMaxPortNum;					//最大安装的端口数量
	BYTE wPortNum;						//实际安装的端口数量
	BYTE bySysStatus;					//BIT0-电池欠压		
	BYTE AppInfo[6];					//年月日时分 201103021623 BCD码
	WORD wAppInfoEx;					//分、秒
	WORD wFreq;							//系统频率(单位:0.01Hz)	

	BYTE byModuleSignal;				//模块信号强度

	BYTE byCardStatus;					//远程无线模块
	BYTE byGPRSMode;					//当前GPRS模式
	BYTE byNetStatus;					//网络模块	
	BYTE byLinkStat;					//连接状态
	BYTE byLogStat;						//上行模块登录状态
	WORD wModuleType;					//模块类型(高字节指名模块是否支持AT命令集，低字节指名具体AT模块)	
	BYTE byPowerStatus;					//PWR_AC交流供电\PWR_DC直流供电\PWR_AC_CHARGING充电

	DWORD dwRunTime;					//最后一次存盘时间
	DWORD dwStartUpTime;				//系统启动时间 zhj 2015.1.22
	
	BYTE  byCJTD;						//采集停电标识	
	DWORD dwSetTime;					//最近一次对钟时间		

	TOldRunTime OldRunTime;				//上次运行时间
	TAppCfg AppCfg;						//应用程序配置信息
	WORD wLedStatus;					//指示灯输出状态	

	DWORD dwDiffTemp[3];				//0终端下发抄读电表时钟任务的终端时间 1终端接收到电表时钟的终端时间 2电表返回的电表时间
	BYTE byRecTimeFlag;					//处理时钟偏差数据标志位，BIT0-直抄接收时间处理，BIT1-任务采集接收时间处理
}TVar;


#define MAX_USERNUM				10		//最多10个用户
#define MUSERNAME				11		//用户名最大长度
#define MPWDLEN					8		//密码最大长度

#if(MOS_MSVC)
#pragma pack(1)
#endif

typedef struct _TUserInfo{
	char szName[MUSERNAME];				//用户名
	char PassWord[MPWDLEN+1];			//密码
	DWORD dwCtrl;						//权限
										//  1<<0   允许对钟
										//  1<<1   允许控制
										//  1<<2　 修改参数
										//  1<<3　　读历史数据
										//  1<<4　　管理用户
										//  1<<5
										//  1<<6
	//以下不是参数
	BYTE byLocked;						//该账户被锁定
	BYTE byErrCnt;						//密码重试次数
}TUserInfo;

#if(MOS_MSVC)
#pragma pack()
#endif

#define MRT_SST  (1<<0)
#define MRT_CTR  (1<<1)
#define MRT_MOD  (1<<2)
#define MRT_HIS  (1<<3)
#define MRT_USR  (1<<4)
#define MRT_RST  (1<<5) //复位
#define MRT_CRD  (1<<6) //清实时库
#define MRT_CHD  (1<<7) //清历史库
#define MRT_VPA  (1<<8) //查看参数
#define MRT_INF  (1<<9) //查看事项
#define MRT_DAT  (1<<10) //查看数据
#define MRT_SUP	 0x8000  //超级

extern TRunInfo *pRI;
extern TVar     Var;
extern volatile DWORD gdwRunCount;//系统运行时间
extern const BYTE BIT8_L1[];
extern const BYTE BIT8_R1[];
extern const WORD BIT16_L1[];
extern const WORD BIT16_R1[];
extern const DWORD BIT32_L1[];
extern const DWORD BIT32_R1[];

#if(MUSER==MAR_ZHE_JIANG)
extern BOOL gbLastSaveErrorFlag;
#endif
BOOL ioReadMem(BYTE byOfft,TMCDrv *pDrv);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
