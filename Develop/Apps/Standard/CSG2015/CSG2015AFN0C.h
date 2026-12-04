///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0C.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN0C_H__
#define _CSG2015AFN0C_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif
//附录C1终端特有数据
typedef WORD TCSG_E1800001;						//终端状态字
typedef BYTE TCSG_E1800002;						//最大脉冲量路数
typedef WORD TCSG_E1800003;						//串行通信端口数量
typedef WORD TCSG_E1800004;						//支持最大测量点数
typedef WORD TCSG_E1800005;						//测量点总数，所有有效测量点数量
typedef WORD TCSG_E1800006;						//终端普通用户表中暑
typedef WORD TCSG_E1800007;						//终端多功能表总数
typedef WORD TCSG_E1800008;						//终端重点用户电能表总数
typedef struct _e1800009{
	WORD wReadMeterCnt;							//要抄电表总块数
	WORD wRSuccessCnt;							//抄表成功总块数
	TCSG_DateTimeSmHDMY tStart;					//抄表开始时间
	TCSG_DateTimeSmHDMY tEnd;					//抄表结束时间
}PACK TCSG_E1800009;									//终端抄表状态信息
typedef struct _e1800010{
	BYTE	arrTodayLLos[3]	;					//今日线损
}PACK TCSG_E1800010;									
typedef WORD TCSG_E1800011;						//(当前)日通信流量
typedef WORD TCSG_E1800012;						//(冻结)日通信流量
typedef T3Bytes TCSG_E1800013;					//(当前)月通信流量
typedef T3Bytes TCSG_E1800014;					//(冻结)月通信流量
typedef BYTE TCSG_E1800015;						//信号强度
typedef WORD TCSG_E1800016;						//(当前)月终端复位次数
typedef WORD TCSG_E1800017;						//(冻结)月终端复位次数
typedef struct _e1800018{
	char		sIncCode[2];					//厂家代码
	char		sChipCOde[2];					//芯片代码
	BYTE		byDate;
	BYTE		byMon;
	BYTE		byYear;
	WORD		wVersion;
}PACK TCSG_E1800018;									//载波模块程序版本号

typedef  struct _e1800020{
	WORD wVipMPNo[20];
}PACK TCSG_E1800020;									//重点用户电能表N版本号


typedef DWORD TCSG_00000000;				//组合有功电能费率0-3
typedef DWORD TCSG_00000100;
typedef DWORD TCSG_00000200;
typedef DWORD TCSG_00000300;
typedef DWORD TCSG_00000400;

typedef struct _ylfl{
	T3Bytes	XL;
	TCSG_DateTimeYMDHm tYMDHm;
}PACK TCSG_XLFL;									//对应需量费率的通用结构
typedef struct _abcProc{
	T3Bytes AV;
	T3Bytes AT;
	T3Bytes BV;
	T3Bytes BT;
	T3Bytes CV;
	T3Bytes CT;
}PACK TCSG_03010000;
typedef struct _e1000010{
	T3Bytes vMtime;
	T3Bytes vQRate;
	T3Bytes vORate;
	T3Bytes vOTime;
	T3Bytes vDtime;
	WORD	vMax;
	TCSG_DateTimeMDHm vMaxTime;
	WORD	vMin;
	TCSG_DateTimeMDHm vMinTime;
}PACK TCSG_E1000010;
typedef struct _e1000014{
	WORD	cMax;
	TCSG_DateTimeMDHm cMaxTime;
	WORD	cMin;
	TCSG_DateTimeMDHm cMinTime;
}PACK TCSG_E1000014;
typedef struct _e1000018{
	T3Bytes	powMax;
	TCSG_DateTimeMDHm powTime;
	T3Bytes	powMin;
	TCSG_DateTimeMDHm powMinTime;
}PACK TCSG_E1000018;
typedef struct _e100001A{
	WORD	PFMax;
	TCSG_DateTimeMDHm PFMaxTime;
	WORD	PFMin;
	TCSG_DateTimeMDHm PFMinTime;
}PACK TCSG_E100001A;
typedef struct _e100001b{
	WORD	wOr;
	TCSG_DateTimeMDHm orApTime;
	T3Bytes orCalTime;
}PACK TCSG_E100001B;
typedef TCSG_E100001B TCSG_E100001C;
typedef struct _e1000030{
	T3Bytes losOfPhaseCnt;
	T3Bytes ALosOfPhaseCnt;
	T3Bytes BLosOfPhaseCnt;
	T3Bytes CLosOfPhaseCnt;
	T3Bytes	LFPTimeCnt;
	T3Bytes	ALFPTimeCnt;
	T3Bytes	BLFPTimeCnt;
	T3Bytes	CLFPTimeCnt;
	TCSG_DateTimeYMDHmS NLFPSTime;
	TCSG_DateTimeYMDHmS ANLFPSTime;
	TCSG_DateTimeYMDHmS BNLFPSTime;
	TCSG_DateTimeYMDHmS CNLFPSTime;
	TCSG_DateTimeYMDHmS NLFPETime;
	TCSG_DateTimeYMDHmS ANLFPETime;
	TCSG_DateTimeYMDHmS BNLFPETime;
	TCSG_DateTimeYMDHmS CNLFPETime;
}PACK TCSG_E1000030;

typedef struct _e1000031{
	T3Bytes losOfVolCnt;
	T3Bytes ALosOfVolCnt;
	T3Bytes BLosOfVolCnt;
	T3Bytes CLosOfVolCnt;
	T3Bytes	LFVTimeCnt;
	T3Bytes	ALFVTimeCnt;
	T3Bytes	BLFVTimeCnt;
	T3Bytes	CLFVTimeCnt;
	DWORD	LosVPosAcEngInc;
	DWORD	LosVRevAcEngInc;
	DWORD	LosVComBinReacEngInc;
	DWORD   LosVCombinReacEngInc;
}PACK TCSG_E1000031;

typedef struct _e1000032{
	T3Bytes losOfCurCnt;
	T3Bytes ALosOfCurCnt;
	T3Bytes BLosOfCurCnt;
	T3Bytes CLosOfCurCnt;
	T3Bytes	LFCTimeCnt;
	T3Bytes	ALFCTimeCnt;
	T3Bytes	BLFCTimeCnt;
	T3Bytes	CLFCTimeCnt;
	DWORD	LosCPosAcEngInc;
	DWORD	LosCRevAcEngInc;
	DWORD	LosCComBinReacEngInc;
	DWORD   LosCCombinReacEngInc;
}PACK TCSG_E1000032;

typedef struct _e1009d00{
	DWORD					dwDiffSec;
	BYTE					byTimeValid;
	TCSG_DateTimeSmHDMY		T1;//终端下发抄读电表时钟任务的终端时间
	TCSG_DateTimeSmHDMY		T2;//终端接收到电表时钟的终端时间
	TCSG_DateTimeSmHDMY		T3;//电表返回的电表时间
}PACK TCSG_E1009D00;

typedef TCSG_E1000010 TCSG_03100000;			//月
typedef TCSG_E1000014 TCSG_E1004014;
typedef TCSG_E1000018 TCSG_E1004018;			
typedef TCSG_E100001A TCSG_E100401A;
typedef TCSG_E100001B TCSG_E100401B;
typedef TCSG_E100001C TCSG_E100401C;
typedef TCSG_E1000030 TCSG_E1004030;
typedef TCSG_E1000031 TCSG_E1004031;
typedef TCSG_E1000032 TCSG_E1004032;

//新增
typedef struct _e1000033{
	T3Bytes VarTime[11];
}PACK TCSG_E1000033;
typedef TCSG_E1000033 TCSG_E1004033;

#if (MOS_MSVC)
#pragma pack()
#endif
void DealAfn0C(TCSG_FULL_FRAME_AFN_BASE	*pAfnBase);
void MoveNextAfn0C( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
DWORD GetAfn0CDISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MovePreAfn0C( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
#endif
