#ifndef _MZFB446_H_
#define _MZFB446_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define MAX_TXDFM_SIZE  100	  //最大发送帧长
#define MAX_RXDFM_SIZE  3000   //256	//最大接收帧长

#define ONEMINUTE       60  
#define MIN_RXDFM_SIZE  10		//最小接收帧长
	
#define MSF_ACK         0		//确认应答
#define MSF_LOGON       1		//登陆电表
#define MSF_WTM         2		//写时间
#define MSF_P2			3		//电表编程
#define MSF_B0			4		//中断通信命令
#define MSF_SYSTM       5		//系统对钟

#define SOH             0x01
#define STX             0x02
#define ETX             0x03
#define ACK             0x06
#define CODE_SIZE		10 //兰吉尔功能码长度
typedef struct 
{
	WORD wBaudRate;
	WORD wAckDelay;
	BOOL bRxEnb; 
	BYTE FrameMode; //帧校验模式

	BYTE Program; //编程标志
	BYTE WaitForACK;

	BYTE RetryMax;
	BYTE RetryCnt;

	TTime	Time;
	BYTE	m_byTimeSpiFlag;
	BYTE	m_byRetryNo;

	DWORD	dwRxFlag;
	DWORD	dwTxFlag;
	WORD	wCurBaudRate; //当前波特率
	BYTE	byNeedChBD;		//是否需要更改成300登录
	struct LM_STRUCT
	{
		char szLCode[CODE_SIZE]; //兰吉尔功能号
		DWORD dwMCode; //我方功能码，解释见MZFxx.ini
	}stLMMap[255];
}TMZfb446;

static BOOL Init  (void);
static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);

static void  RxMonitor(void);
static void TxMonitor(void);

static void Txd_Ack(TMZfb446 *p);
void Txd_LogOn(TMZfb446 *p,BYTE bProgram);

static DWORD GetData(char *pData,BYTE *pbyOffset);

static void Rxd_DD(char *pData,int byNo);
static void Rxd_XL(char *pData,int wNo);

static void Rxd_YC(char *pData,int byNo);

static void Txd_B0(TMZfb446 *p);
static void Txd_WTM(TMZfb446 *p);
//static void Zfb446_SaveXL(char *pbyData,WORD wStatrtNo);
static void UnLockPass(TMZfb446 *p,char *pRxFm);
extern void MySleep(DWORD dwMSecond);
static void Rxd_Time(char *pData);
static void Rxd_Date(char *pData);
//static void Rxd_STA(char *pData,int byNo);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
