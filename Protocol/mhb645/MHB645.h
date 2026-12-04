#ifndef _MHB645_H_
#define _MHB645_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

// ========= 定时任务标志 =========
#define MSF_DDZ     0         //查询正向数据
#define MSF_DDF     1         //查询反向数据
#define MSF_SS      2         //查询实时数据
#define MSF_HG      3         //查询合格率数据
#define MSF_SYSTM   4
#define MSF_SETADD  5
	
#define	REQ_DDZ     0xE201
#define REQ_DDF     0xE202
#define REQ_SS      0xE207
#define REQ_HG      0xE208

#define	REQ_DD10     0xE211		//电子式电能表10号数据包
#define REQ_DD11     0xE221		//电子式电能表11号数据包
	
#define	BROADCAST_TIME		0x08	//广播对时
#define	BROADCAST_SETADDR	0x0A	//广播设置地址

typedef struct 
{
//	THg	  m_Hg[4];								//合格率数据缓存
	BOOL  m_bHgFlag;
	BYTE  m_byXLFlag;
	BYTE  m_byDataFlag;							//数据标识
//	DWORD m_dwTimer;
//	DWORD m_dwOldTime;
	TTime Time;

}TMHB645;

static BOOL Init(void);
static void  RxMonitor(void);
static void TxMonitor(void);
//static BOOL TxdOnTimer(void);
//static void  OnTimeOut(DWORD dwTimeID);
static void Rx_DDZ(void);
static void Rx_DDF(void);
static void Rx_SS(void);
//static void Rx_HG(void);
static void Rx_DD10(void);
static void Rx_DD11(void);
DWORD GetRxValue(BYTE* pBuf, BYTE byLen, BOOL bSigned);
static BYTE DisCard33(BYTE byData);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
