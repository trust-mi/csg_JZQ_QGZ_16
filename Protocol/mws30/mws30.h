#ifndef _MWS30_H_
#define _MWS30_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
//#define DEBUG_JJY

// ========= 定时任务标志 =========
#define MSF_AP			0			//正向有功电能（带费率）
#define MSF_AR			1			//反向有功电能（带费率）
#define MSF_RP			2			//正向无功电能（带费率）
#define MSF_RR			3			//反向无功电能（带费率）

#define MSF_VT			4			//电压瞬时量
#define MSF_CT			5			//电流瞬时量
#define MSF_PA			6			//有功功率瞬时量
#define MSF_PR			7			//无功瞬时量

#define MSF_APXL		8			//正向有功需量
#define MSF_APXLTM		9			//正向有功需量时间
#define MSF_ARXL		10			//反向有功电能需量
#define MSF_ARXLTM		11			//反向有功电能需量时间

#define	MSF_LEFTDD		12			//剩余电度

#define MSF_R1			13			//1象限无功
#define MSF_R2			14			//2象限无功
#define MSF_R3			15			//3象限无功
#define MSF_R4			16			//4象限无功
#define MSF_SYSTM		17			//系统对钟 
#define MSF_SETADD		18			//设置表地址
#define MSF_READTIME	19			//读电表时间

#define MSF_HG			39			//读合格率
#define MSF_SY			40			//读失压

#define	MSF_MON_DATA    41
#define MSF_MON_AP		42			//正向有功
#define MSF_MON_AR		43			//反向有功
#define MSF_MON_RP		44			//正向无功
#define MSF_MON_RR		45			//反向无功总

#define MAX_TXDFM_SIZE  256			//最大发送帧长
#define MAX_RXDFM_SIZE  256			//最大接收帧长

#define MIN_RXDFM_SIZE  4			//最小接收帧长

#define ENDCODE			0x0D		//结束字符

typedef struct _TWSTxFm{
	BYTE byAddr;					//电表地址
	BYTE byCmd;						//命令字
	BYTE byDILo;					//标志地址低字节
	BYTE byDIHi;					//标志地址高字节
	BYTE byDataLen;					//数据长度
	BYTE byChkSum;					//校验和
	BYTE byEndCode;					//结束码
}TWSTxFm;

typedef struct 
{
	BYTE m_byXLFlag;				//需量暂存标志
	DWORD m_dwXLValue[5][2];
	
	DWORD	m_dwOldSetTime;			//最后一次对钟时间
	BYTE	m_bySetNo;				//对钟次数
	BYTE	m_bySetFlag;			//对钟标识
}TMWs30;

static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);
static void  RxMonitor(void);
static void TxMonitor(void);
static void MWS30_SetAllSFlag(void);
static BOOL DD_Txd(void);
static BOOL SS_Txd(void);
static BOOL XL_Txd(void);
static void SetAllDDSFlag(void);
static void SetAllSSSFlag(void);
static void SetAllXLSFlag(void);
static void Txd_HeadTail(DWORD dwCode);
//电能
static void Rx_DD(WORD wStartNo);
//瞬时量
static void Rx_SS(WORD wStartNo);
static void Rx_PA(BYTE *pDataBuf);
static void Rx_PR(BYTE *pDataBuf);
//需量
static void Rx_APXL(BYTE *pDataBuf);
static void Rx_APXLTM(BYTE *pDataBuf);
static void Rx_ARXL(BYTE *pDataBuf);
static void Rx_ARXLTM(BYTE *pDataBuf);
static void Rx_MetTime(BYTE *pBuf);
static void Rx_LeftDD(void);
static void TempSaveXL(BYTE *pDataBuf);
static void SaveXL(BYTE *pDataBuf,WORD wStartNo);
static WORD WsDD2DF(WORD wNo);
static WORD WsXL2DF(WORD wNo);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
