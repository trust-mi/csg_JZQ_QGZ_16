///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0D.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN0D_H__
#define _CSG2015AFN0D_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif
//历史数据
typedef struct  _05060900{
	T3Bytes	XL;
	TCSG_DateTimeYMDHm XLTime;
}PACK TCSG_05060900;
typedef struct _e1008010{
	T3Bytes vMtime;
	T3Bytes vQRate;
	T3Bytes vORate;
	T3Bytes vOTime;
	T3Bytes vDtime;
	WORD	vMax;
	TCSG_DateTimeMDHm vMaxTime;
	WORD	vMin;
	TCSG_DateTimeMDHm vMinTime;
}PACK TCSG_E1008010;
typedef TCSG_E1008010 TCSG_E100C010;
typedef struct _e1008014{
	WORD FreqMtime;
	T3Bytes  FreqQRate;
	T3Bytes  FreqORate;
	WORD FreqOTime;
	WORD FreqDtime;
	WORD	FreqMax;
	TCSG_DateTimeMDHm FreqMaxTime;
	WORD	FreqMin;
	TCSG_DateTimeMDHm FreqMinTime;
}PACK TCSG_E1008014;
typedef TCSG_E1008014 TCSG_E100C014;

typedef struct _e1008015{
	WORD	cMax;
	TCSG_DateTimeMDHm cMaxTime;
	WORD	cMin;
	TCSG_DateTimeMDHm cMinTime;
}PACK TCSG_E1008015;
typedef TCSG_E1008015 TCSG_E100C015;
typedef struct _e1008018{
	T3Bytes	powMax;
	TCSG_DateTimeMDHm powTime;
	T3Bytes	powMin;
	TCSG_DateTimeMDHm powMinTime;
}PACK TCSG_E1008018;
typedef TCSG_E1008018 TCSG_E100C018;
typedef struct _e100801A{
	WORD	PFMax;
	TCSG_DateTimeMDHm PFMaxTime;
	WORD	PFMin;
	TCSG_DateTimeMDHm PFMinTime;
}PACK TCSG_E100801A;
typedef TCSG_E100801A TCSG_E100C01A;
typedef struct _e100801b{
	T3Bytes	CMax;
	TCSG_DateTimeMDHm CMaxTime;
	T3Bytes	CMin;
	TCSG_DateTimeMDHm CMinTime;
}PACK TCSG_E100801B;
typedef TCSG_E100801B TCSG_E100C01B;
typedef struct _e1008020{
	WORD wMaxCUnb;
	TCSG_DateTimeMDHm	tMaxMDhm;
	WORD wMinCUnb;
	TCSG_DateTimeMDHm	tMinMDhm;
	WORD wAvgCUnb;
	WORD wAvgCUnb95;
}PACK TCSG_E1008020;
typedef TCSG_E1008020 TCSG_E100C020;
typedef struct _e1008021{
	WORD wVMTime;				//检测累计时间
	T3Bytes VQRate;				//合格率
	T3Bytes VORate;				//越上限率
	WORD wVUTime;				//越上限累计时间
	WORD wVMaxRate;				//最大值
	TCSG_DateTimeMDHm tMaxMDHm;	//最大值发生时间
	WORD wVMinRate;				//最小值
	TCSG_DateTimeMDHm tMinMDHm;	//最小值发生时间
	WORD wVAvg;					//平均值
	WORD wV95;					//95%概率值
}PACK TCSG_E1008021;
typedef TCSG_E1008021 TCSG_E100C021;
typedef struct _e1008025{
	WORD wVMTime;
	T3Bytes VQRate;
	T3Bytes VORate;
	WORD wVUTime;
	WORD wVMaxRate;
	TCSG_DateTimeMDHm tMaxMDHm;
	WORD wVMinRate;
	TCSG_DateTimeMDHm tMinMDHm;
}PACK TCSG_E1008025;
typedef TCSG_E1008025 TCSG_E100C025;
typedef struct _e1008028{
	T3Bytes VMaxRate;
	TCSG_DateTimeMDHm tMaxMDHm;
	T3Bytes VMinRate;
	TCSG_DateTimeMDHm tMinMDHm;
	T3Bytes vAvg;
	T3Bytes v95;
}PACK TCSG_E1008028;
typedef TCSG_E1008028 TCSG_E100C028;
typedef struct _e1008040{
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
}PACK TCSG_E1008040;
typedef TCSG_E1008040 TCSG_E100C040;
typedef struct _e1008041{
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
}PACK TCSG_E1008041;
typedef TCSG_E1008041 TCSG_E100C041;


typedef struct _e1008042{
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
}PACK TCSG_E1008042;
typedef TCSG_E1008042 TCSG_E100C042;
typedef struct _e1008043{
	T3Bytes VarTime[11];
}PACK TCSG_E1008043;
typedef TCSG_E1008043 TCSG_E100C043;

typedef struct _e1008100{
	WORD wXBData;
}PACK TCSG_E1008100;
typedef TCSG_E1008100 TCSG_E100C100;

typedef struct _e100A000{
	T3Bytes LostPowerCnt;
}PACK TCSG_E100A000;

typedef struct _e100A00C{
	T3Bytes LostPowerTotalTime;
}PACK TCSG_E100A00C;

typedef struct _e100A101{
	TCSG_DateTimeSmHDMY LostPowerHappenTime;
}PACK TCSG_E100A101;

typedef struct _e100A112{
	TCSG_DateTimeSmHDMY LostPowerOverTime;
}PACK TCSG_E100A112;

typedef struct TCSG_LoopGetInfo{
	TCSG_DTField *pDTFiled;
	WORD *pnArray;
	COMBIN_TYPE combinType;
	WORD wMPCnt;
	DWORD tmpDI;
	
	BYTE byDISetsCnt;
	const TDI2Size *pFirstDI2Size;
	AFN_TYPE at;

	DWORD dwTaskNo;					//任务号
	DWORD dwNeedArrySize;//每次循环的最大需求
	WORD wCurFrameSelfCnt;//当前帧的数据组数
	WORD wNextFrameSelfCnt;//下一帧的数据组数
}TCSG_LoopInfo;
#if (MOS_MSVC)
#pragma pack()
#endif
void DealAfn0D(TCSG_FULL_FRAME_AFN_BASE	*pAfnBase);
DWORD GetAfn0DDISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MoveNextAfn0D( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MovePreAfn0D( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
#endif
