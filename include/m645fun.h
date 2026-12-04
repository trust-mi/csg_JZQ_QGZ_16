#ifndef _M645FUN_H_
#define _M645FUN_H_

#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif
#endif

#define DRV_QINGDAO_645		42		//青岛645规约号
#define	DRV_WS645			10		//威胜645
#define DRV_BJ645			20		//北京645规约号
#define DRV_BJ645S			21		//北京645单抄
#define DRV_NM645			24		//内蒙645
#define DRV_TJ645			72		//天津645规约号

#define HALFHOUR			1800    //半小时的秒数
#define HALFDAY				43200   //半天的秒数

#define MAX_TX645FM_SIZE	256		//最大发送帧长
#define MAX_RX645FM_SIZE	256		//最大接收帧长

#define MIN_RX645FM_SIZE	12		//最小接收帧长
#define LEN_645FM_HEAD		10
#define LEN_645FM_TAIL		2
#define LEN_645FM_DATATYPE	2

#define NODATA				0x40	//

#if(!__arm)
#pragma pack(1)
#endif
typedef struct
{
	DWORD	dwFE;				//唤醒字符			
	BYTE	byS68;				//起始68字符
	DWORD	dwAddr;				//地址
	WORD    wAddrEx;			//扩展地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	WORD	wDI;				//数据类型
}PACK T645FmTx;

typedef struct
{
	BYTE	byS68;				//起始68字符
	DWORD	dwAddr;				//地址
	WORD    wAddrEx;			//扩展地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	WORD	wDI;				//数据类型
}PACK T645FmRx;

typedef struct
{
	BYTE	byS68;				//起始68字符
	DWORD	dwAddr;		//地址
	WORD    wAddrEx;	//扩展地址
	BYTE    byE68;				//结束68字符
	BYTE    byCtrl;				//控制字
	BYTE	byDataLen;			//数据域长度
	DWORD	dwDI;		//数据类型
}PACK T645FmRx07;

typedef T645FmRx07 T645FmTx07;

typedef struct
{
	DWORD dwAddr;
	WORD wAddrEx;
}TAddr;

#if(!__arm)
#pragma pack()
#endif
void Tx_645Broadcast(BYTE byCtrl,BYTE *pBuf,BYTE byLen);
#if(MUSER==MAR_ZHE_JIANG)
BOOL CheckClearSetTimeFlag(void);
void Tx_645BCTime(BYTE byType);
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_Syn645Time
//	函数功能 : 标准645规约同步电表时间命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Tx_Syn645Time(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_Fm645
//	函数功能 : 标准645规约召唤数据命令
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wCode-数据类型码
///////////////////////////////////////////////////////////////
void Tx_Fm645(WORD wCode);

///////////////////////////////////////////////////////////////
//	函 数 名 : Search645Frame
//	函数功能 : 检索645规约有效性
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : DWORD
//	参数说明 : HPARA hBuf,
//				DWORD dwLen
///////////////////////////////////////////////////////////////
DWORD Search645Frame(HPARA hBuf,DWORD dwLen);

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_DD645
//	函数功能 : 标准645规约电度数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo-电度数据的起始点号
///////////////////////////////////////////////////////////////
void Rx_DD645(WORD wNo);

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_VC645
//	函数功能 : 标准645规约电压电流数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo-电压电流数据的起始点号
///////////////////////////////////////////////////////////////
void Rx_VC645(WORD wNo);

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PA645
//	函数功能 : 标准645规约有功功率数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo-有功功率数据的起始点号
///////////////////////////////////////////////////////////////
void Rx_PA645(WORD wNo);

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PR645
//	函数功能 : 标准645规约无功功率数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo-无功功率数据的起始点号
///////////////////////////////////////////////////////////////
void Rx_PR645(WORD wNo);

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_PE645
//	函数功能 : 标准645规约功率因素数据接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : WORD wNo-有功功率数据的起始点号
///////////////////////////////////////////////////////////////
void Rx_PE645(WORD wNo);

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_Set645Addr
//	函数功能 : 标准645规约设置电表地址
//	处理过程 : 
//	备    注 : 
//	作    者 : 蒋剑跃
//	时    间 : 2004年8月31日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void Tx_Set645Addr(void);

#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif
#endif
