///////////////////////////////////////////////////////////////
//	文 件 名 : m645_2007.h
//	文件功能 : 
//	作    者 : 
//	创建时间 : 2009年3月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef __M645_2007_H__
#define __M645_2007_H__
#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif	
#endif

//#include "Gy.h"
// ========= 定时任务标志 =========
#define	MSF_DATE			0		//电表时间
#define MSF_AP				1		//正向有功电能（带费率）
#define MSF_AR				2		//反向有功电能（带费率）
#define MSF_RP				3		//正向无功电能（带费率）
#define MSF_RR			    4		//反向无功电能（带费率）
#define MSF_R1				5		//一象限无功电能（带费率）
#define MSF_R2				6		//二象限无功电能（带费率）
#define MSF_R3				7		//三象限无功电能（带费率）
#define MSF_R4				8		//四象限无功电能（带费率）
#define MSF_VT			    9		//电压瞬时量
#define MSF_CT				10		//电流瞬时量
#define MSF_PA				11		//有功功率瞬时量
#define MSF_PR				12		//无功瞬时量
#define MSF_PE				13		//功率因素瞬时量
    
#define MSF_STSMET			14		//电表状态字
#define MSF_STSREST			15		//周休日状态字
	
#define MSF_APXL			16      //正向有功电能需量以及发生时间
#define MSF_ARXL		    17      //反向有功电能需量以及发生时间
#define MSF_RPXL			18      //正向无功电能需量以及发生时间
#define MSF_RRXL			19		//反向无功电能需量以及发生时间
#define MSF_R1XL			20      //一象限无功电能需量以及发生时间
#define MSF_R2XL			21      //二象限无功电能需量以及发生时间
#define MSF_R3XL		    22		//三象限无功电能需量以及发生时间
#define MSF_R4XL			23      //四象限无功电能需量以及发生时间
	
#define MSF_DXCOUNT			24		//断相次数
	
#define MSF_TONGSDD		    25
#define MSF_TIESDD			26
#define MSF_A_AP			27	
#define MSF_A_AR			28
#define MSF_A_RP			29
#define MSF_A_RR		    30
#define MSF_B_AP			31
#define MSF_B_AR			32
#define MSF_B_RP			33
#define MSF_B_RR			34
#define MSF_C_AP		    35
#define MSF_C_AR			36
#define MSF_C_RP			37
#define MSF_C_RR			38
	
#define MSF_SPALL		    39
#define MSF_I0				40
#define MSF_FREQ			41
#define MSF_VIANGLE			42
#define MSF_VXBPER			43
#define MSF_IXBPER		    44
#define MSF_VAXBPER			45
#define MSF_VBXBPER			46
#define MSF_VCXBPER			47
#define MSF_IAXBPER			48
#define MSF_IBXBPER		    49
#define MSF_ICXBPER			50
	
#define	MSF_XLCLRNUM		51		//需量清零次数
#define	MSF_BATTIME			52		//电池工作时间
#define	MSF_PROGNUM		    53		//编程次数

#define	MSF_CLR_NUM			54		//清零次数	
#define	MSF_CLRETNUM		55		//事件清零次数	
#define	MSF_CORTTMNUM		56		//校时次数	
#define	MSF_HOUR_AP			57
#define	MSF_DAY_AP		    58
#define	MSF_DAY_AR			59
#define	MSF_DAY_RP			60
#define	MSF_DAY_RR			61
	
#define	MSF_DXCOUNTA	    62		//645 2次备案
#define MSF_STSMET0			63
#define MSF_SYINFOA			64
#define MSF_SYINFOB			65
#define MSF_SYINFOC			66		
#define MSF_DAY_TM          67
#define MSF_DAY_R1      	68
#define MSF_DAY_R2      	69
#define MSF_DAY_R3      	70
#define MSF_DAY_R4      	71
#define MSF_DAY_XLAP        72
#define MSF_DAY_XLRP    	73
#define MSF_DAY_FRESH		74
#define MSF_OPEN_NUM    	75
#define MSF_OPEN_NUM1   	76
#define MSF_APR			    77		//组合有功电能（带费率）

#define MSF_TMPRO_NUM   	78		//时段表编程次数
#define MSF_TMPROTIME   	79		//最近一次时段表编程时间
#define MSF_LASTMFREC   	80		//最近一次磁场干绕记录
#define MSF_SYCOUNT     	81		//失压总次数
#define MSF_SYTIME          82		//失压累计时间
#define MSF_DLCOUNTA    	83		//A相断流总次数
#define MSF_DLCOUNTB    	84		//B相断流总次数
#define MSF_DLCOUNTC    	85		//C相断流总次数
//.#define MSF_TIMEPRO  	86		//电能表费率时段
//.#define MSF_METPOWOFF    87		//电能表掉电总次数
#define MSF_HGQBB_CUR   	88		//电流互感器变比
#define MSF_HGQBB_VOL   	89		//电压互感器变比
#define MSF_QSY_TIME    	90		//全失压总次数 累计时间
#define MSF_LOSTPW_NUM		91		//掉电次数
#define MSF_LOSTPWTIME	    92
//南网扩充
#define MSF_SZ_PDD			93
#define MSF_SZ_RDD			94		
#define MSF_LEFTMONEY		95		//剩余电费
#define MSF_OVERMONEY		96		//透支金额
#define MSF_SL_ATIME		97		//A相失流累计时间
#define MSF_SL_BTIME		98		//B相失流累计时间
#define MSF_SL_CTIME		99		//C相失流累计时间
#define MSF_SL_ACOUNT		100		//A相失流次数
#define MSF_SL_BCOUNT		101		//B相失流次数
#define MSF_SL_CCOUNT		102		//C相失流次数

#define MSF_CL_ATIME		103		//A相潮流反向累计时间
#define MSF_CL_BTIME		104		//B相潮流反向累计时间
#define MSF_CL_CTIME		105		//C相潮流反向累计时间
#define MSF_CL_ACOUNT		106		//A相潮流反向次数
#define MSF_CL_BCOUNT		107		//B相潮流反向次数
#define MSF_CL_CCOUNT		108		//C相潮流反向次数

#define MSF_SY_ATIME		109		//A相失压累计时间
#define MSF_SY_BTIME		110		//B相失压累计时间
#define MSF_SY_CTIME		111		//C相失压累计时间
#define MSF_SY_ACOUNT		112		//A相失压次数
#define MSF_SY_BCOUNT		113		//B相失压次数
#define MSF_SY_CCOUNT		114		//C相失压次数

#define MSF_CHECKSETTIME	115		//检查设置时间
#define MSF_EXINFO			116		//扩充信息
#define MSF_DXCOUNTB		117		//B相断相次数
#define MSF_DXCOUNTC		118		//C相断相次数

#define MSF_STSMET3			119		//状态字3
#define MSF_STSMET4			120		//状态字4
#define MSF_STSMET5			121		//状态字5
#define MSF_STSMET6			122		//状态字6
#define MSF_GY_ACOUNT		123		//A相过压次数
#define MSF_GY_BCOUNT		124		//B相过压次数

#define MSF_CLASS1EVENT		125		//1级数据采集
#define MSF_CLASS2EVENT		126		//2级数据采集
#define MSF_CLASS3EVENT		127		//3级数据采集

#define MSF_GY_CCOUNT		128		//C相过压次数
#define MSF_AP0				129		//正向有功电能总
#define MSF_AR0				130		//反向有功电能总
#define MSF_RP0				131		//正向无功电能总
#define MSF_RR0			    132		//反向无功电能总
//==============================================
//临时变量标志
#define	MSFTMP_TIME			0
#define	MSFTMP_AUTODAY		1
#define	MSFTMP_AP			2
#define	MSFTMP_AR			3
#define	MSFTMP_RP		    4
#define	MSFTMP_RR			5
#define	MSFTMP_R1			6
#define	MSFTMP_R2			7
#define	MSFTMP_R3			8
#define	MSFTMP_R4		    9

#define	MSFTMP_APXL			10
#define	MSFTMP_ARXL			11
#define	MSFTMP_RPXL			12
#define	MSFTMP_RRXL			13
#define	MSFTMP_R1XL		    14
#define	MSFTMP_R2XL			15
#define	MSFTMP_R3XL			16
#define	MSFTMP_R4XL			17
#define MSFTMP_DXAINFO		18
#define MSFTMP_DXBINFO	    19
#define MSFTMP_DXCINFO		20
		
#define MSFTMP_TONGSDD		25
#define MSFTMP_TIESDD		26
#define MSFTMP_A_AP			27	
#define MSFTMP_A_AR			28
#define MSFTMP_A_RP		    29
#define MSFTMP_A_RR			30
#define MSFTMP_B_AP			31
#define MSFTMP_B_AR			32
#define MSFTMP_B_RP			33
#define MSFTMP_B_RR		    34
#define MSFTMP_C_AP			35
#define MSFTMP_C_AR			36
#define MSFTMP_C_RP			37
#define MSFTMP_C_RR			38
    
#define	MSFTMP_XLCLRTM		39		//需量清零时间
#define MSFTMP_CONSTANTA	40		//有功常数
#define MSFTMP_CONSTANTR	41		//无功常数
#define MSFTMP_TIMESEG		42
#define MSFTMP_PROGTM	    43		//最近一次编程时间

#define	MSFTMP_CLR_TIME		44		//清零时间
#define	MSFTMP_CLRETTIME	45		//事件清零时间
#define	MSFTMP_CORTTMTIME	46		//校时时间

//#define MSFTMP_DXCOUNTB		47		//断相次数
//#define MSFTMP_DXCOUNTC		48
#define MSFTMP_DXTIMEA		49		//A相断相累计时间
#define MSFTMP_DXTIMEB		50		//B相断相累计时间
#define MSFTMP_DXTIMEC		51		//C相断相累计时间

#define MSFTMP_DXINFOA		52
#define MSFTMP_DXINFOB		53
#define MSFTMP_DXINFOC		54
#define MSFTMP_OPENTM       55
#define MSFTMP_OPENTM1      56
#define	MSFTMP_APR			57

#define	MSFTMP_AUTODAY2		58
#define	MSFTMP_AUTODAY3		59

#define MSFTMP_SYCOUNTB     60		//B相失压总次数
#define MSFTMP_SYCOUNTC     61		//C相失压总次数
#define MSFTMP_SYTIMEA		62
#define MSFTMP_SYTIMEB		63
#define MSFTMP_SYTIMEC		64

#define MSFTMP_DXINFOAE		67
#define MSFTMP_DXINFOBE		68
#define MSFTMP_DXINFOCE		69
//失压
#define MSFTMP_SYINFOA		70
#define MSFTMP_SYINFOB		71
#define MSFTMP_SYINFOC		72
//失流
#define MSFTMP_SLINFOA		73
#define MSFTMP_SLINFOB		74
#define MSFTMP_SLINFOC		75
//表端钮
#define MSFTMP_DNINFOA		79
//表盖
#define MSFTMP_BGINFOA		80



#if(MOS_MSVC)
#pragma pack(1)
#endif
typedef struct _T645FmTxEx{
	DWORD	dwFE;				//唤醒字符			
	BYTE	 byS68;				//起始68字符
	DWORD	dwAddr;				//地址
	WORD    wAddrEx;			//扩展地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	DWORD	dwDI;				//数据类型
}PACK T645FmTxEx;

typedef struct _T645FmRxEx{
	BYTE	byS68;				//起始68字符
	DWORD	dwAddr;				//地址
	WORD    wAddrEx;			//扩展地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	DWORD	dwDI;				//数据类型
}PACK T645FmRxEx;

#if(MOS_MSVC)
#pragma pack()
#endif


typedef struct _TMWs645{
	BYTE	byCtrlStep;
	WORD	wOldMPNo;		//上次测量点号	
	WORD	wMPNo;
	WORD	wErrTime;		//对时前误差
	BYTE	byReqTime;		//主动请求时间标识
	BYTE	bySetTimeCount;	//对时计数
	
	TTime	Time;
	WORD	wAutoDay;		//自动抄表日
	DWORD	XLValue[5];		//需量值
	TTime	MonTime;		//上月自动抄表时间
	BYTE	byMetStatus;	//当前电表状态字	
	BYTE	byDWStatus;		//电网状态字
	BYTE	bySySlDx;		//失压失流断相第一次招测0~2值1有效
	DWORD	DxNum[8];		//断相次数
	DWORD	dwDxDataFlag;	//断相已抄读数据标识
	DWORD	SyNum[8];		//失压次数
	DWORD	dwSyDataFlag;	//失压已抄读数据标识
	DWORD	SlNum[8];		//失流次数
	DWORD	dwSlDataFlag;	//失流已抄读数据标识
	
	DWORD   dwTxDI;			//上次发送的DI
	//电表配置
	DWORD	dwProgNum;		//编程次数
	DWORD	dwXLClrNum;		//需量清零次数
	DWORD	Seg[8];			//时段参数
	DWORD	dwProgFlag;		//编程标志
	BYTE    byXBFlag;
	DWORD   dwOpenNum;      //开表盖
	DWORD   dwOpenNum1;     //开端钮盒
	DWORD	dwTDRecord[3];
	BYTE	byReqUpStatus;	//请求上报状态字
	BYTE	byUpCount;		//上报事件计数
#if FUNC_METEREVENT			
	BYTE	UpStatus[12];
	BYTE	byNeedUpStatus;	//状态字是否需要上报
	DWORD	dwEventCountMask;	//事件个数召唤屏蔽码	
	DWORD	dwOldEventCountMask;
	DWORD	dwEventType;
	BYTE	byClrStatus;	//清除电表状态字
	BYTE	byEventNum;		//事件个数
	BYTE	byEventCount;	//事件召唤计数
	BYTE	byEventBufValid;
	BYTE	byEventStep;	//执行
	TMeterEventBuf	EventBuf;
#endif
	DWORD	dwOldReCjTime;	//重新采集时间
#if(MD_CSG2015)
	TLastProgInfo	 LastProgInfo;								//需要统计标志
	
#endif
	DWORD  dwInitTime;
	DWORD  dwMonInitTime;
}TMWs645;

static BOOL Init  (void);
static void  RxMonitor(void);
static void TxMonitor(void);
static void M645_SetAllSFlag(void);
static BOOL MonData_Tx(void);
static BOOL DayCI_Tx(void);
static BOOL DD_Txd(void);
static BOOL SS_Txd(void);
static BOOL Dx_Txd(void);
static BOOL XL_Txd(void);
static BOOL DL_Txd(void);
static BOOL Other_Txd(void);
static void SetAllDDSFlag(void);
static void SetAllSSSFlag(void);
static void SetAllOtherSFlags(void);
static void Tx_Fm645Ex(DWORD dwCode);
static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);
static void Rx_DD(WORD wNo);
static void Rx_VCV(WORD wNo);
static void Rx_VCI(WORD wNo);
static void Rx_PA(WORD wNo);
static void Rx_PE(WORD wNo);
static void Rx_XL(WORD wNo);

static void Rx_Time(void);
static void Rx_Date(void);
static void Rx_AutoDay(void);
static void Rx_AutoDayEx(BYTE byFlag);
static void Rx_XB(WORD wNo);
static void Rx_ClrXLNum(void);
static void Rx_XLXlrTm(void);
static void Rx_BatTime(void);
static void Rx_Constant(BYTE byNo);
static void Rx_ProTime(void);
static void RX_ProgRet(DWORD dwDataType);
static void Rx_ProNum(void);
static void Rx_TimeSeg(void);
static void SetMonFlag(void);
static void Rx_ClrNum(void);
static void Rx_ClrETNum(void);
static void Rx_CortTMNum(void);
static void Rx_ClrTime(void);
static void Rx_ClrETTime(void);
static void Rx_CortTMTime(void);
static void Rx_DXCount2(BYTE byPhase);
static void Rx_DXTime2(BYTE byPhase);
static void Rx_MetStatus0(BYTE byNo);
static void Rx_LostPW(BYTE byNo);
static void Rx_Open(BYTE byNo);
static void Rx_OpenBox(BYTE byNo);
static void Rx_SYTime2(BYTE byPhase);
static void Rx_SYCount2(BYTE byPhase);
static void Rx_SLCount(BYTE byPhase);
static void Rx_CLCount(BYTE byPhase);
static void Rx_SLTime(BYTE byPhase);
static void Rx_CLTime(BYTE byPhase);
static void Rx_NoEventInfo(void);
static void Rx_GYCount(BYTE byPhase);
#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif
#endif
