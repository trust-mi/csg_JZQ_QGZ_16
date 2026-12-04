#ifndef _MWS645_H_
#define _MWS645_H_
#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif	
#endif

#define	BROADCAST_TIME		0x08	//广播对时
#define	BROADCAST_SETADDR	0x0A	//广播设置地址

#define	MSF_DATE			0		//电表时间
#define MSF_AP				1       //正向有功电能（带费率）
#define MSF_AR				2       //反向有功电能（带费率）
#define MSF_RP				3       //正向无功电能（带费率）
#define MSF_RR				4       //反向无功电能（带费率）
#define MSF_R1				5       //一象限无功电能（带费率）
#define MSF_R2				6       //二象限无功电能（带费率）
#define MSF_R3				7       //三象限无功电能（带费率）
#define MSF_R4				8		//四象限无功电能（带费率）
#define MSF_VA      		9       //A相电压
#define MSF_VB      		10      //B相电压
#define MSF_VC      		11      //C相电压
#define MSF_CA      		12      //A相电流
#define MSF_CB      		13      //B相电流
#define MSF_CC      		14      //C相电流
#define MSF_PE0     		15      //功率因素
#define MSF_PEA     		16      //A相功率因素
#define MSF_PEB     		17      //B相功率因素
#define MSF_PEC     		18      //C相功率因素
#define MSF_STSMET			19		//电表状态字
#define MSF_STSREST			20		//周休日状态字
#define	MSF_DWSTS			21		//电网状态字
		
#define	MSF_APXL			22
#define	MSF_ARXL			23
#define	MSF_RPXL			24
#define	MSF_RRXL			25
#define	MSF_R1XL			26
#define	MSF_R2XL			27
#define	MSF_R3XL			28
#define	MSF_R4XL			29	
		
#define	MSF_XLCLRNUM		30		//需量清零次数
#define	MSF_BATTIME			31		//电池工作时间
#define	MSF_PROGNUM			32		//编程次数		
#define MSF_TJSYNUM			33		//总失压次数
#define MSF_TJSLNUM			34		//总失流次数
#define MSF_OPENNUM			35		//开盖次数
#define MSF_ERRSTAT			36		//错误信息状态字

#define MSF_INITFKFLAG		37	
#define MSF_LEFTDD			38		//剩余电量标识
#define MSF_HG   			39		//合格率数据项

#define MSF_AP_0			41      //正向有功电能
#define MSF_AR_0			42      //反向有功电能
#define MSF_RP_0			43      //正向无功电能
#define MSF_RR_0			44      //反向无功电能

#define	MSF_VANGLE			45      //电压相位角
#define	MSF_CANGLE			46      //电流相位角
#define	MSF_CO				47      //零序电流

//==============================================
//临时变量标志
#define	MSFTMP_TIME			0
#define	MSFTMP_AUTODAY		1
#define	MSFTMP_AP			2
#define	MSFTMP_AR			3
#define	MSFTMP_RP			4
#define	MSFTMP_RR			5
#define	MSFTMP_R1			6
#define	MSFTMP_R2			7
#define	MSFTMP_R3			8
#define	MSFTMP_R4			9

#define	MSFTMP_APXLTM		10
#define	MSFTMP_APXL			11
#define	MSFTMP_ARXLTM		12
#define	MSFTMP_ARXL			13
#define	MSFTMP_RPXLTM		14
#define	MSFTMP_RPXL			15
#define	MSFTMP_RRXLTM		16
#define	MSFTMP_RRXL			17
#define	MSFTMP_R1XLTM		18
#define	MSFTMP_R1XL			19
#define	MSFTMP_R2XLTM		20
#define	MSFTMP_R2XL			21
#define	MSFTMP_R3XLTM		22
#define	MSFTMP_R3XL			23
#define	MSFTMP_R4XLTM		24	
#define	MSFTMP_R4XL			25

#define MSFTMP_PA0			26
#define MSFTMP_PR0			27
#define MSFTMP_PAA			28		//A相有功功率
#define MSFTMP_PAB			29		//B相有功功率
#define MSFTMP_PAC			30		//C相有功功率
#define MSFTMP_PRA			31		//A相无功功率
#define MSFTMP_PRB			32		//B相无功功率
#define MSFTMP_PRC			33		//C相无功功率

#define	MSFTMP2_APXLTM		34
#define	MSFTMP2_ARXLTM		35
#define	MSFTMP2_RPXLTM		36
#define	MSFTMP2_RRXLTM		37
#define	MSFTMP2_R1XLTM		38
#define	MSFTMP2_R2XLTM		39
#define	MSFTMP2_R3XLTM		40
#define	MSFTMP2_R4XLTM		41	

#define MSFTMP_DXSTM		42      //断相起始时间	
#define MSFTMP_DXETM		43      //断相结束时间	
#define MSFTMP_DXASTM		44      //A相断相起始时间	
#define MSFTMP_DXAETM		45      //A相断相结束时间	
#define MSFTMP_DXBSTM		46      //B相断相起始时间	
#define MSFTMP_DXBETM		47      //B相断相结束时间	
#define MSFTMP_DXCSTM		48      //C相断相起始时间	
#define MSFTMP_DXCETM		49      //C相断相结束时间	
#define MSFTMP_DXNUM		50      //断相次数	
#define MSFTMP_DXANUM		51      //A 断相次数	
#define MSFTMP_DXBNUM		52      //B 断相次数	
#define MSFTMP_DXCNUM		53      //C 断相次数
#define MSFTMP_DXTMSUM		54      //断相时间累计值
#define MSFTMP_DXTMASUM		55      //A 断相时间累计值
#define MSFTMP_DXTMBSUM		56      //B 断相时间累计值
#define MSFTMP_DXTMCSUM		57      //C 断相时间累计值

#define	MSFTMP_XLCLRTM		58		//需量清零时间
	
#define MSFTMP_STARTA		59		//有功电能起始读数
#define MSFTMP_STARTR		60		//无功电能起始读数
#define MSFTMP_CONSTANTA	61		//有功常数
#define MSFTMP_CONSTANTR	62		//无功常数
#define MSFTMP_TIMESEG_1	63
#define MSFTMP_TIMESEG_2	64
#define MSFTMP_TIMESEG_3	65
#define MSFTMP_TIMESEG_4	66
#define MSFTMP_TIMESEG_5	67
#define MSFTMP_TIMESEG_6	68
#define MSFTMP_TIMESEG_7	69
#define MSFTMP_TIMESEG_8	70
#define MSFTMP_PROGTM	    71		//最近一次编程时间
#define	MSFTMP_MMLASTDAY	72		//上日极大极小值
#define	MSFTMP_XB			73		//内蒙谐波数据
//=============================================		

typedef struct  _TMWs645{
	TTime	Time;
	WORD	wAutoDay;				//自动抄表日
	DWORD	XLValue[5];				//需量值
	TTime	MonTime;				//上月自动抄表时间
	BYTE	byMetStatus;			//当前电表状态字	
	BYTE	byDWStatus;				//电网状态字
	WORD	DxNum[4];				//断相次数
	DWORD	dwDxDataFlag;			//断相已抄读数据标识
		
	//电表配置
	DWORD	dwProgNum;				//编程次数
	WORD	wXLClrNum;				//需量清零次数
	DWORD	Seg[8];					//时段参数
	DWORD	dwProgFlag;				//编程标志
	BYTE    byXBFlag;
}TMWs645;

static BOOL Init  (void);
static void RxMonitor(void);
static void TxMonitor(void);
static void WS645SetAllSFlag(void);
static BOOL TxProgCall(void);
static BOOL MeterSet_Tx(void);
static BOOL MonDD_Tx(void);
static BOOL MonXL_Tx(void);
static BOOL MonData_Tx(void);
static BOOL DD_Txd(void);
static BOOL SS_Txd(void);
static BOOL Dx_Tx(void);
static BOOL XL_Txd(void);
static BOOL Other_Txd(void);
static void Rx_MonXL(BYTE byNo);
static void Rx_XL(BYTE byNo);
static void Rx_XLTM(BYTE byNo);
static void Rx_Status(BYTE byNo);
static void Rx_XL(BYTE byNo);
static void Rx_XLTM(BYTE byNo);
static void Rx_DXCOUNT(BYTE byPhase);
static void Rx_DXTMSUM(BYTE byPhase);
static void Rx_DXSTM(BYTE byPhase);
static void Rx_DXETM(BYTE byPhase);
static void Rx_PABJ645(WORD wNo);
static void Rx_PRBJ645(WORD wNo);
static void Rx_Angle645(WORD wNo);
static void SetAllDDSFlag(void);
static void SetAllSSSFlag(void);
static void SetAllOtherSFlags(void);
static void SetMonFlag(void);
static void Rx_XLProAll(void);
static void Rx_BatTime(void);
static void Rx_ClrXLNum(void);
static void Rx_ProNum(void);
static void Rx_ProTime(void);
static void Rx_XLXlrTm(void);
static void SetFKSFlag(void);
static void Rx_Constant(BYTE byNo);
static void Rx_StartDD(BYTE byNo);
static void Rx_TimeSeg(BYTE byNo);
static void Rx_AutoDay(void);
//蓬莱要求的合格率数据
static void Rx_LeftDD(void);
#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif	
#endif

