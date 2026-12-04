#ifndef _MBJ645S_H_
#define _MBJ645S_H_
#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif	
#endif

// ========= 定时任务标志 =========
#define MSF_AP			1       //正向有功电能（带费率）
#define MSF_AR			2       //反向有功电能（带费率）
#define MSF_RP			3       //正向无功电能（带费率）
#define MSF_RR			4       //反向无功电能（带费率）
#define MSF_R1			5       //一象限无功电能（带费率）
#define MSF_R2			6       //二象限无功电能（带费率）
#define MSF_R3			7       //三象限无功电能（带费率）
#define MSF_R4			8		//四象限无功电能（带费率）
#define MSF_VA			9       //A相电压
#define MSF_VB			10      //B相电压
#define MSF_VC			11      //C相电压
#define MSF_CA			12      //A相电流
#define MSF_CB			13      //B相电流
#define MSF_CC			14      //C相电流
#define MSF_PE0			15      //功率因素
#define MSF_PEA			16      //A相功率因素
#define MSF_PEB			17      //B相功率因素
#define MSF_PEC			18      //C相功率因素
#define MSF_STSMET		19		//电表状态字
#define MSF_STSREST		20		//周休日状态字
#define	MSF_DWSTS		21		//电网状态字

#define	MSF_APXL		22
#define	MSF_ARXL		23
#define	MSF_RPXL		24
#define	MSF_RRXL		25
#define	MSF_R1XL		26
#define	MSF_R2XL		27
#define	MSF_R3XL		28
#define	MSF_R4XL		29
//临时标识---------------------------------------
#define MSFTMP_AP1		0
#define MSFTMP_AP2		1
#define MSFTMP_AP3		2
#define MSFTMP_AP4		3

#define MSFTMP_AR1		4
#define MSFTMP_AR2		5
#define MSFTMP_AR3		6
#define MSFTMP_AR4		7

#define MSFTMP_RP1		8
#define MSFTMP_RP2		9
#define MSFTMP_RP3		10
#define MSFTMP_RP4		11

#define MSFTMP_RR1		12
#define MSFTMP_RR2		13
#define MSFTMP_RR3		14
#define MSFTMP_RR4		15

//功率
#define MSFTMP_PA0		16
#define MSFTMP_PR0		17
#define MSFTMP_PAA		18
#define MSFTMP_PAB		19
#define MSFTMP_PAC		20
#define MSFTMP_PRA		21
#define MSFTMP_PRB		22
#define MSFTMP_PRC		23

#define	MSFTMP_APXLTM	24
#define	MSFTMP_ARXLTM	25

#define MSFTMP_DXSTM	26      //断相起始时间	
#define MSFTMP_DXETM	27      //断相结束时间	
#define MSFTMP_DXASTM	28      //A相断相起始时间	
#define MSFTMP_DXAETM	29      //A相断相结束时间	
#define MSFTMP_DXBSTM	30      //B相断相起始时间	
#define MSFTMP_DXBETM	31      //B相断相结束时间	
#define MSFTMP_DXCSTM	32      //C相断相起始时间	
#define MSFTMP_DXCETM	33      //C相断相结束时间	
#define MSFTMP_DXNUM	34      //断相次数	
#define MSFTMP_DXANUM	35      //A 断相次数	
#define MSFTMP_DXBNUM	36      //B 断相次数	
#define MSFTMP_DXCNUM	37      //C 断相次数
#define MSFTMP_DXTMSUM	38      //断相时间累计值
#define MSFTMP_DXTMASUM	39		//A 断相时间累计值
#define MSFTMP_DXTMBSUM	40		//B 断相时间累计值
#define MSFTMP_DXTMCSUM	41      //C 断相时间累计值

#define MSFTMP_SYSTM1	42		//最近1次失压起始数据项
#define MSFTMP_SYETM1	43		//最近1次失压结束数据项 
		
typedef struct _TMBJ645S{
	BYTE  m_byXLFlag;
	BYTE  m_byXLDataFlag;
	BOOL  m_bHXLFlag;	
	DWORD m_dwXLValue;//[5][2];
	BYTE  m_byRxFlag;
	BYTE  m_byTxFlag;
	TTime Time;
	BOOL  bTimeFlag;
	DWORD m_dwXLFlag;
	BYTE  m_bySignFlag;
	BYTE  byMetStatus;
	BYTE  byReqPREx;

	BYTE	byDWStatus;		//电网状态字
	WORD	DxNum[4];		//断相次数
	DWORD	dwDxDataFlag;	//断相已抄读数据标识
}TMBJ645S;

static BOOL Init  (void);
static void  RxMonitor(void);
static void TxMonitor(void);
static void MYD645_SetAllSFlag(void);
static BOOL DD_Txd(void);
static BOOL SS_Txd(void);
static BOOL XL_Txd(void);
static void SetAllDDSFlag(void);
static void SetAllSSSFlag(void);
static void SetAllXLSFlag(void);
static void Rx_XL(BYTE byNo);
static void Rx_XLTM(BYTE byNo);
static void TempSaveXL(void);
static void SaveXL(BYTE byNo);
static void Rx_Status(BYTE byNo);
static void Rx_PRBJ6452(WORD wNo);
static BOOL SD_Txd(void);
static void SetAllSDSFlag(void);

static void Rx_DXCOUNT(BYTE byPhase);
static void Rx_DXTMSUM(BYTE byPhase);
static void Rx_DXSTM(BYTE byPhase);
static void Rx_DXETM(BYTE byPhase);
static void Rx_SYNUM(BYTE byPhase);
static void Rx_SYSTM(void);
static void Rx_SYETM(void);
static void Rx_Time(BYTE byNo);
#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif	
#endif
