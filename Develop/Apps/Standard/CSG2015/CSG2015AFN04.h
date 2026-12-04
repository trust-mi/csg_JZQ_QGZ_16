///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN04.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN04_H_
#define _CSG2015AFN04_H_
#if (MOS_MSVC)
#pragma pack(1)
#endif

typedef struct  _ipPort{
	WORD	wPort;							//端口在前
	DWORD	dwMasterIP;					
	WORD	wPadding;
} PACK TCSG_IPPort ;

typedef struct _die0000100{
	union{
		BYTE	byArrMasterNum[8];			//主站号码
		TCSG_IPPort theIPPort;				//主站IP/端口
	}MasterAddr;
	BYTE		byComType;					//通信类型
}PACK TCSG_E0000100;
//通信类型定义
#define		COT_GPRS_CMDA				02
#define		COT_PSTN					03
#define		COT_ETHERNET				04
#define		COT_S485_RS232				06
#define		COT_CSD						07
#define		COT_RADIO					08
typedef  TCSG_E0000100 TCSG_E0000101;
typedef  TCSG_E0000100 TCSG_E0000102;
typedef  TCSG_IPPort   TCSG_E0000103;

typedef	struct _die0000104{
	BYTE	byArrAPN[16];
}PACK TCSG_E0000104;

typedef	struct _die0000105{
	BYTE	byArrUserName[32];
}PACK TCSG_E0000105;

typedef	struct _die0000106{
	BYTE	byArrPassWord[32];
}PACK TCSG_E0000106;

typedef BYTE	TCSG_E0000107;
typedef BYTE	TCSG_E0000108;
typedef BYTE	TCSG_E0000109;
typedef BYTE	TCSG_E000010A;

typedef struct _die0000120{
	BYTE	byArrRCode[3];
}PACK TCSG_E0000120;

typedef struct _die0000121{
	BYTE	byArrTerAddr[3];
}PACK TCSG_E0000121;
typedef BYTE	TCSG_E0000122;
typedef WORD	TCSG_E0000123;
typedef DWORD	TCSG_E0000124;
typedef DWORD	TCSG_E0000125;
typedef DWORD	TCSG_E0000126;
typedef BYTE	TCSG_E0000127;
typedef TCSG_DateTimeSmHDMY TCSG_E0000130;
typedef struct _die0000131{
	WORD wMPNo;								//测量点号
	WORD wTimeRE;							//相对误差
}PACK TCSG_E0000131;
typedef struct _die0000134{
	BYTE	byValid;
	BYTE	byJSNum;
	BYTE	byBroadInterval;
	BYTE	byJSInterval;
	TCSG_DateTimeSmHDMY	JSBeginTime;
	TCSG_DateTimeSmHDMY JSEndTime;
}PACK TCSG_E0000134;
typedef BYTE TCSG_E0000140;
typedef struct _die0000150{
	BYTE byArrZDSBMask[32];					//告警主动上报屏蔽字	
}PACK TCSG_E0000150;	
typedef struct _die0000151{
	BYTE byArrJugeMask[32];					//告警判断屏蔽字	
}PACK TCSG_E0000151;
typedef struct _die0000152{
	BYTE byArrRecordMask[32];				//时间记录屏蔽字
}PACK TCSG_E0000152;
typedef struct _die0000160{
//月冻结电量时间
	BYTE	byHour;							//小时
	BYTE	byDay;							//日
}PACK TCSG_E0000160;
typedef struct _die0000161{
//日冻结电量时间
	BYTE	byHour;							//小时
}PACK TCSG_E0000161;
typedef struct _die0000162{
//月冻电压结合格率时间
	BYTE	byHour;							//小时
	BYTE	byDay;							//日
}PACK TCSG_E0000162;
typedef struct _die0000163{
//日冻结电压合格率时间
	BYTE	byHour;							//小时
}PACK TCSG_E0000163;
typedef BYTE TCSG_E0000170;
typedef struct _e0000171{
	BYTE passWord[16];
}PACK TCSG_E0000171;
typedef TCSG_E0000171 TCSG_E0000172;
typedef TCSG_E0000171 TCSG_E0000173;
typedef TCSG_E0000171 TCSG_E0000174;
typedef BYTE	TCSG_E0000180;
typedef BYTE	TCSG_E0000181;
typedef BYTE	TCSG_E0000182;
typedef BYTE	TCSG_E0000183;
typedef BYTE	TCSG_E0000184;
typedef BYTE	TCSG_E0000185;
typedef BYTE	TCSG_E0000186;
typedef BYTE	TCSG_E0000187;
typedef BYTE	TCSG_E0000188;
typedef BYTE	TCSG_E0000189;
typedef WORD	TCSG_E000018A;
typedef struct	_die000018b{
	BYTE	byArrRAThresHold[3];			//剩余金额不足阈值
}PACK TCSG_E000018B;
typedef struct	_die000018c{
	BYTE	byArrMFlowThresHold[3];			//月通信流量越限值
}PACK TCSG_E000018C;
typedef struct _dieE0000200{
	TCSG_DateTimeYMDHm	meterReadBaseTime;	//抄表基准时间
	BYTE meterReadPeriodUnit;				//定时抄表周期单位
	BYTE meterReadPeriod;					//定时抄表周期

}PACK TCSG_E0000200;						//有效抄表通道定义
typedef TCSG_E0000200 TCSG_E0000201;
typedef TCSG_E0000200 TCSG_E0000202;
typedef TCSG_E0000200 TCSG_E0000203;
typedef TCSG_E0000200 TCSG_E0000204;
typedef TCSG_E0000200 TCSG_E0000205;
typedef TCSG_E0000200 TCSG_E0000206;
typedef TCSG_E0000200 TCSG_E0000207;
typedef TCSG_E0000200 TCSG_E0000208;
typedef TCSG_E0000200 TCSG_E0000209;
typedef TCSG_E0000200 TCSG_E000020A;
typedef TCSG_E0000200 TCSG_E000020B;
typedef TCSG_E0000200 TCSG_E000020C;
typedef TCSG_E0000200 TCSG_E000020D;
typedef TCSG_E0000200 TCSG_E000020E;
typedef TCSG_E0000200 TCSG_E000020F;


//.typedef TCSG_E0000200 TCSG_E0000210;
typedef TCSG_E0000200 TCSG_E0000211;
typedef TCSG_E0000200 TCSG_E0000212;
typedef TCSG_E0000200 TCSG_E0000213;
typedef TCSG_E0000200 TCSG_E0000214;
typedef TCSG_E0000200 TCSG_E0000215;
typedef TCSG_E0000200 TCSG_E0000216;
typedef TCSG_E0000200 TCSG_E0000217;
typedef TCSG_E0000200 TCSG_E0000218;
typedef TCSG_E0000200 TCSG_E0000219;
typedef TCSG_E0000200 TCSG_E0000210;
typedef TCSG_E0000200 TCSG_E000021A;
typedef TCSG_E0000200 TCSG_E000021B;
typedef TCSG_E0000200 TCSG_E000021C;
typedef TCSG_E0000200 TCSG_E000021D;
typedef TCSG_E0000200 TCSG_E000021E;
typedef TCSG_E0000200 TCSG_E000021F;
typedef TCSG_E0000200 TCSG_E0000220;

typedef BYTE TCSG_E0000221;

typedef struct _attributTable{
	BYTE	byValid;						//有效性
	WORD	bySave;
	BYTE	byType;
	BYTE	byVipAttribute;
	BYTE	byDACnt;
	BYTE	byContent;						//变长内容开始处
}PACK TCSG_E0000230;

typedef struct _DMDataMode{
	DWORD	dwDMDataMode;					//D0-日冻结、D1-月冻结；0-电表冻结、1-实时转存
}PACK TCSG_E00002FE;						//数据采集模式字

//端口参数
typedef struct _port_para{
	BYTE byFF;
	BYTE byBB;
	BYTE byPP;
	BYTE byDD;
	BYTE bySS;
}PACK TCSG_E0000A01;


typedef struct _TCSG_TerAddrField{
	BYTE Addr[3];							//终端地址
	BYTE AreaCode[3];						//省地市区县码
}PACK TCSG_JLAddr;
//级联参数
typedef struct  _jlSlaveAddr{
	TCSG_JLAddr jlAddr[4];
}PACK TCSG_E0000A20;

typedef TCSG_JLAddr TCSG_E0000A21;
typedef TCSG_JLAddr TCSG_E0000A22;
typedef BYTE  TCSG_E0000A23;
typedef BYTE  TCSG_E0000A24;
typedef WORD  TCSG_E0000A25;
typedef WORD  TCSG_E0000A26;

//版本参数
typedef WORD  TCSG_E0000B00;
typedef struct _terswVersion{
	WORD wCCCC;
	BYTE byTT;
	BYTE byYYMMDD[3];
}PACK TCSG_E0000B01;

typedef struct _DecInfo{
	char szFactory[4];
	BYTE byYYMMDD[3];
}PACK TCSG_E0000B04;

typedef WORD  TCSG_E0000B02;
typedef BYTE  TCSG_E0000300;
typedef BYTE  TCSG_E0000400;
//运算量参数
//模拟量
typedef BYTE  TCSG_E0000500;
typedef struct _analog_no{
	BYTE		byYP;
	WORD		wMPNo;
}PACK TCSG_AnalogNo;
typedef TCSG_AnalogNo	TCSG_E0000501;
typedef struct _analog_tag{
	BYTE	arrANalogTag[32];				//模拟量状态标记
}PACK TCSG_E00005FE;
//脉量
typedef BYTE TCSG_E0000600;
typedef struct _pulse_no{
	WORD wMPNo;								//测量点号
	BYTE byYY;								//脉冲类型
	BYTE arrPluseConst[3];					//脉冲常数
}PACK TCSG_E0000601;
typedef struct _pulse_tag{
	BYTE	arrPulseTag[32];				//脉冲量状态标记
}PACK TCSG_E00006FE;
//运算量
typedef BYTE TCSG_E0000700;
typedef struct _op{
	BYTE CCn;
	WORD wMPNo;
}PACK TOp;
typedef struct _operation{
	WORD wMPNo;
	DWORD dwDI;
	TOp   Op[8];
}PACK TCSG_E0000701;
typedef struct _operation_tag{
	BYTE	arrOpTag[32];					//运算状态标记
}PACK TCSG_E00007FE;
//差动规则
typedef BYTE TCSG_E0000800;
typedef struct _diff_rule{
	DWORD dwDI;
	WORD wMPNo[2];
	BYTE arrDifAlmAbs[3];
	WORD wDiffRateAlmThreshold;				//差动报警阈值
	WORD wDiffRateAlmRecThreshold;			//差动报警恢复阈值
}PACK TCSG_E0000801;
typedef struct _Diff_tag{
	BYTE	arrDiffTag[32];					//运算状态标记
}PACK TCSG_E00008FE;
typedef struct e0000900{
	BYTE byAcPowSFlag;
	BYTE byReacPowSFlag;
	BYTE byReac2PowSFlag;
} PACK TCSG_E0000900;
//负荷管理参数
typedef BYTE TCSG_E0000C00;
typedef struct e0000c40{
	WORD whhmm;								//遥控拉闸时间
}PACK TCSG_E0000C40;
typedef BYTE TCSG_E0000C50;
typedef BYTE TCSG_E0000C60;
typedef BYTE TCSG_E0000C61;
typedef BYTE TCSG_E0000C62;
typedef BYTE TCSG_E0000C63;
typedef BYTE TCSG_E0000C64;
typedef BYTE TCSG_E0000C65;
typedef struct _e0000c066
{
	BYTE byHour;
	BYTE byMin;
	BYTE bySec;
}PACK TCSG_E0000C66;

typedef TCSG_E0000C66 TCSG_E0000C67;
typedef BYTE TCSG_E0000C68;
typedef struct _e0000c069{
	BYTE byFlag;
	WORD wMPNo[8];
}PACK TCSG_E0000C69;

typedef TCSG_E0000C69 TCSG_E0000C6A;
typedef BYTE TCSG_E0000C6B;
typedef BYTE TCSG_E0000C6C;
typedef DWORD TCSG_E0000C6D;

typedef struct _e0000c070{
	BYTE byTmpFlag;
	BYTE byTLPFlag;							//临时限电标志
	WORD whhmm; 
}PACK TCSG_E0000C70;
typedef BYTE TCSG_E0000C71;					//功控滑窗时间

typedef BYTE TCSG_E0000D00;					//功控系列1时段数
typedef struct _e0000d01{
	WORD whhmm;								//起始时间
	BYTE byIsInput;							//是否投入
	DWORD dwPwSetting;						//功率定值
}PACK TCSG_E0000D01;	
typedef struct _e0000d09{
	WORD wStartMD;							//开始的月和日期
	WORD wEndMD;							//结束的月和日期
	BYTE byFreq;							//频率
	BYTE byNo[4];							//标识数据
}PACK TCSG_E0000D09;
typedef BYTE TCSG_E0000D10;					//功控系列2时段数
typedef TCSG_E0000D01		TCSG_E0000D11;
typedef TCSG_E0000D09		TCSG_E0000D19;
typedef BYTE TCSG_E0000D20;					//功控系列3时段数
typedef TCSG_E0000D01		TCSG_E0000D21;
typedef TCSG_E0000D09		TCSG_E0000D29;
typedef BYTE TCSG_E0000D30;					//功控系列3时段数
typedef TCSG_E0000D01		TCSG_E0000D31;
typedef TCSG_E0000D09		TCSG_E0000D39;

typedef DWORD				TCSG_E0000E00;	//月电量控(月电量限额)
typedef DWORD				TCSG_E0000E01;	//月电量控制,轮次电量(1次)
typedef struct _e0000e02{
	DWORD	dwPurCrtl;						//购电控(本次购电量)
	BYTE	bySign;							//符号位
}PACK TCSG_E0000E02;
typedef struct _e0000e03{
	BYTE	arrPurCtrl[5];					//购电控(剩余电量)
}PACK TCSG_E0000E03;
typedef struct _e0000e04{
	BYTE byTerRTRCnt[49];					//费率时间段和费率数、				
}PACK TCSG_E0000E04;
typedef BYTE TCSG_E0000E05;

typedef BYTE TCSG_E0000E10;

typedef struct _e0000e11{
	BYTE arrCXCtrl[5];						//厂休控定值
	WORD whhmm;								//限电起始时间
	WORD wMMMM;								//限电线序时间（单位分钟）
	BYTE byFlag;							//每周限电日
}PACK TCSG_E0000E11;

//测量点控制参数
typedef struct _e0001100{
	BYTE arrMeterAddr[6];					//电能表地址
	BYTE szPass[4];							//密码
	BYTE arrOpCode[4];						//操作者代码
	BYTE byCValidTime;						//控制有效时间
}PACK TCSG_E0001100;						//遥控拉闸		

typedef struct _TCSG_E0001101{
	TCSG_E0001100 infoB;
	BYTE	byCType;						//合闸类型
}PACK TCSG_E0001101;						//遥控合闸

typedef TCSG_E0001100 TCSG_E0001102;		//保电
typedef TCSG_E0001100 TCSG_E0001103;		//保电解除
typedef struct _e0001104{
	WORD wMPNo;								//待删除的测量点
	BYTE arrMeterAddr[6];					//测量点地址
}PACK TCSG_E0001104;						//删除测量点
typedef BYTE TCSG_E0001210;					//心跳帧时标开关

#if(FUNC_AUTOMATER)
//定时自动搜表参数
typedef struct _TCSG_E0003000{
	BYTE byAutoStartFlag;					//自动搜表定时任务启动/停止标志 BIT0 0-禁止；1-启动，其他备用
	TCSG_DateTimeDHm autoTime;				//DDHHMM自动搜表时间
	BYTE byAutoHour;						//搜表时长
	BYTE byAutoWaitTime;					//广播采集器搜表后的等待时间
}PACK TCSG_E0003000;
//手动启动搜表
typedef struct _TCSG_E0003001{
	BYTE byHMStartFlag;						//手动启动搜表启动/停止
	BYTE byHMHour;							//搜表时长
	BYTE byHMWaitTime;						//广播采集器搜表后的等待时间
}PACK TCSG_E0003001;
#endif

//测量点参数定义
typedef BYTE TCSG_E0800000;					//测量点状态
typedef BYTE TCSG_E0800001;					//测量点性质
typedef struct  _e0800002{
	BYTE arrMeterAddr[6];					
}PACK TCSG_E0800002;						//测量点地址
typedef BYTE TCSG_E0800003;					//测量点通信规约
typedef BYTE TCSG_E0800004;					//电能表类型
typedef BYTE TCSG_E0800005;					//总分类型
typedef BYTE TCSG_E0800006;					//重点用户属性
typedef BYTE TCSG_E0800007;					//拉闸功能
typedef BYTE TCSG_E0800008;					//最大费率数
typedef TCSG_E0800002 TCSG_E0800009;		//采集器地址
typedef BYTE TCSG_E080000A;					//测量点端口号
typedef struct _e080000b{
	BYTE byBuadRate;						//波特率
	BYTE byPP;								 //校验方式
	BYTE byDD;								//数据位
	BYTE bySS;								//停止位
}PACK TCSG_E080000B;						
typedef WORD  TCSG_E080000C	;				//CT变比
typedef WORD  TCSG_E080000D	;				//PT变比
typedef BYTE  TCSG_E0800010	;				//测量点接线方式
typedef WORD  TCSG_E0800011	;				//额定电压
typedef struct _e0800012{
	BYTE	byRatedCur[3];					//额定电流

}PACK TCSG_E0800012;
typedef WORD  TCSG_E0800013	;				//用户申报容量
typedef WORD  TCSG_E0800014	;				//变压器容量
typedef struct _e0800021{
	BYTE szPass[8];							//电能表通讯密码
}PACK TCSG_E0800021;
typedef struct _e0800022{
	BYTE szUser[8];							//电能表通讯用户名
}PACK TCSG_E0800022;
typedef WORD		TCSG_E0800100;
typedef WORD		TCSG_E0800101;
typedef WORD		TCSG_E0800102;
typedef WORD		TCSG_E0800103;
typedef WORD		TCSG_E0800104;
typedef WORD		TCSG_E0800105;
typedef WORD		TCSG_E0800106;
typedef WORD		TCSG_E0800107;
typedef WORD		TCSG_E0800108;
typedef WORD		TCSG_E0800109;
typedef WORD		TCSG_E080010A;
typedef WORD		TCSG_E080010B;
typedef struct _e080010c{
	WORD wYC[4];							//0启动电压，1返回电压，2启动电流，3返回电流
}PACK TCSG_E080010C;
typedef WORD		TCSG_E0800200;
typedef WORD		TCSG_E0800201;
typedef WORD		TCSG_E0800202;
typedef WORD		TCSG_E0800203;
//typedef BYTE		TCSG_E0800204;
typedef struct _e0800205{
	BYTE byPwValue[9];						//功率因数区段；
}PACK TCSG_E0800205;
typedef struct _e080020f{
	DWORD dwDelayTime;
}PACK TCSG_E080020F;
typedef BYTE		TCSG_E0800206;
typedef WORD		TCSG_E0800207;
typedef WORD		TCSG_E0800208;
typedef WORD		TCSG_E0800209;
typedef WORD		TCSG_E080020A;
typedef WORD		TCSG_E080020B;
typedef WORD		TCSG_E080020C;
typedef WORD		TCSG_E080020D;
typedef WORD		TCSG_E080020E;
typedef BYTE		TCSG_E0800030;
#if (MOS_MSVC)
#pragma pack()
#endif
void DealAfn04(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn);
void CSGAfn04EventWrite(TDealResult *pDR,WORD DrCnt);
DWORD GetAfn04DISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MoveNextAfn04( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
#endif
