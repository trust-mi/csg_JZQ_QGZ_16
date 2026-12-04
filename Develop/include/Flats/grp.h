#ifndef _GRP_H_
#define _GRP_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define		MAX_DIFF_NUM2	32

typedef struct{
	long	Power[2];			//总加组功率
	long	PowerBuf[2][256];	//用于计算n分钟平均功率
	DWORD	dwFlag;				//告警标志BIT0功率为0、BIT1超功率定植、BIT2超电量定植
	long	OldVal[16][10];
	DWORD	DDInc[60];			//用于差动计算
	DWORD	DDTmp[2];
	WORD	LeftDD[10];
	WORD	FlagValid[16];		//最大16个测量点累加
	BYTE	byPaWPtr;
	BYTE	byPqWPtr;
}TGRPRData2;					//测量点实时数据

typedef struct{					//测量点历史曲线数据
	long    Power[2];			//功率	
	long	CI[10];				
}TGRPHData2;

typedef struct{
	TMM2  MM[2];				//0最大有功功率、1最小有功功率
	DWORD Mins_Sta[3];			//0功率为零累计时间、1超功率定值累计时间、2超电量定值累计时间
	DWORD DDOver[2];			//0超功率定值累计电度、1超电量定值累计电度			
	long  CI[10];				//总加组数据
}TGRPDayData;

typedef struct{
	TMM2  MM[2];				//0最大有功功率、1最小有功功率
	DWORD Mins_Sta[3];			//0功率为零累计时间、1超功率定值累计时间、2超电量定值累计时间
	DWORD DDOver[2];			//0超功率定值累计电度、1超电量定值累计电度			
	DWORD	CI[10];
}TGRPMonData;

typedef struct{
	//需保存到EEPROM中
	TGRPDayData	DayData;
	TGRPMonData	MonData;
}TGRPData2;

typedef struct _TYk{
	DWORD	dwStatus;			//当前状态
	BYTE 	bySwNo;				//控制开关
	DWORD	dwTime;				//遥控命令投入时间(秒)
	DWORD	dwATime;			//告警倒计时
	DWORD	dwDelay;			//告警延时
	DWORD	dwXDTime;			//限电时间
	DWORD	dwJumpTime;			//跳闸时间
}TYk;

typedef struct _TSwStatus{
	BYTE	byStatus;			//状态0-合/1-开
	BYTE	byYKFlag;			//遥控对应属性
	DWORD	dwGRPMEKFlag;		//总加组电控对应属性(是否已跳闸)
	DWORD	dwGRPBEKFlag;		//总加组电控对应属性(是否已跳闸)
	DWORD	GRPPKFlag[4];		//总加组功控对应属性(是否已跳闸)
	BYTE	TMNo[MAX_GRP_NUM];	//总加组跳闸时段号

	BYTE	byYKJump;			//跳闸类型
	BYTE	byJumpGRPNo;		//跳闸总加组号
	BYTE	byXDFlag;			//限电标志(0-临时限电,1-永久限电)
	DWORD	dwSecs_XDStart;		//限电起始时间
	DWORD	dwMins_XD;			//限电持续时间

	BYTE	byEventRecFlag;		//事件记录表示
	BYTE	byPDPKRecFlag;		//下浮控记录标识
	long	nJumpPower;			//跳闸时功率
	long	nPKFix;				//功率定值	
	DWORD	dwCount_Jump;		//跳闸时刻
	DWORD	dwSecs_Jump;		//上次跳闸时间(5分钟跳一次)
	
	DWORD	dwSecs_AckResume;	//跳闸后恢复的时间	
	DWORD	dwDay_Alm;			//上报告警的日期	
}TSwStatus;

typedef struct _TGrpStatus2{
	DWORD	dwBEKStatus;
	DWORD	dwMEKStatus;
	DWORD	dwPKStatus;			//功控状态
	DWORD	dwAlarmCount;		//告警计数
	BYTE	byPKSwNo;
	BYTE	byMEKSwNo;			//月电控轮次号
	BYTE	byPKType;			

	BYTE	byPKJump;
	BYTE	byMEKJump;
	BYTE	byBEKJump;			
	BYTE	byPKAlm;			//功控告警	
	BYTE	byEKAlm;			//电控告警
	BYTE	byEKAlmEx;			//扩充电控告警(BIT0-20%告警,BIT1--10%,BIT2--5%)

	BYTE	byOldMEKAlmDay;
	BYTE	byOldBEKAlmDay;

	DWORD	dwJumpTime;			//跳闸时间
	BYTE	byBEKVSwStatus;		//购电控虚拟开关跳闸状态
	DWORD	dwJumpHFCount;		//功率越限恢复计数
}TGrpStatus2;

typedef struct{
	DWORD	dwImagicB;
	DWORD	dwLastRunMins;		//最后一次进入存贮的时间
	DWORD   dwLastSTM;			//最后一次存盘的时间(相对于20001/1/的秒数)
	DWORD   dwLastDSTM;			//最后一次存盘的时间(相对于20001/1/的秒数)
	DWORD   dwLastMSTM;			//最后一次存盘的时间(相对于20001/1/的秒数)
	long	LeftDD[MAX_GRP_NUM];//总加组剩余电度
	TGRPData2  StaData[MAX_GRP_NUM];
	DWORD	dwLastFreshTime;
	//控制部分相关
#if(MAX_YK_NUM)
	BYTE	YkSeq[MAX_YK_NUM];
	TYk		Yk[MAX_YK_NUM];
	BYTE	byFlag_YKSW;
	BYTE	byYKRPtr;
	BYTE	byYKWPtr;
	BYTE	byEnBHCtrl;
	TGrpStatus2	GrpStatus[MAX_GRP_NUM];
	//YK开关状态
	BYTE	bySwValid;			//当前轮次有效状态	
	TSwStatus	SwStatus[MAX_YK_NUM+1];
	BYTE	bySwStatusOk;		//开关回路是否接入
	BYTE	bySwBWRemark;		//开关回路变位标识

	DWORD	dwYKStatus;				//..遥控执行到的步骤
	DWORD	YKLastTime[MAX_YK_NUM];
	BYTE	YKStatus[MAX_YK_NUM];	//遥控状态 0xA5-跳闸开始计时

	//LED 当前状态
	BYTE	byGREENLedStatus;	//状态指示灯BIT0-功控、BIT1-电控、BIT2-时控、BIT3--遥控
	BYTE	byREDLedStatus;		//轮次指示灯
	BYTE	byREDLedGliStatus;	//闪烁
#endif
	DWORD	dwImagicE;
	DWORD	dwRamFileEnd;
	//只需保存在NvRAM中
	DWORD	LastDiffTime[MAX_DIFF_NUM2];	//上次差动开始时间
	TGRPRData2 RData[MAX_GRP_NUM];
	DWORD	dwDiffFlag;			//差动标识	
}TGRPSData;

typedef struct{
	DWORD	dwTime;
	TGRPHData2	aVal[100];	//曲线数据
}TGRPHData;

extern TGRPSData *gpGRPSData;
void InitGrpParas(void);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
