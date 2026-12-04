#ifndef __WDEBUG_H__
#define __WDEBUG_H__

#include "Flats.h"
#include "tk.h"
#include "ostype.h"
#include "locale.h"
#include "stdlib.h"

#define MAX_DEBUG_PROC	9		
#define MAX_TLESERAIL_BUFFER				128

typedef enum TermType{
	 _FK_T		=		0,			//负控
	 _CON_T		=		1,			//集中器
	 _PB_T		=		2,			//配变
	 _TLE_T		=		3			//4g模块	
}TTermType;
typedef enum DebugType
{
	_DB_T		= 0,				//单板
	_ZJ_T							//整机
}TDebugType;
typedef enum DebugProc
{
	_ING_T		=0,					//进行中
	_FINISH_T,						//完成了
	_FAIL_T		
}TDebugProc;
typedef struct DebugResult
{
	TDebugProc eProc;
	DWORD	dwRc;
}TDebugResult;
enum DRCIndex{
	IND485 = 0,
	INDNET,
	INDYKYX,
	INDJC,
	INDGPRS,
	INDCLKVOLT,
	INDBAKVOLT,
	INDUSB,
	INDFRAM
};
enum TLEIndex{
	CHECK_SIM = 0,			//检查SIM卡 
	CHECK_SIGAL,			//信号强度
	CHECK_CREG,				//当前注册状态
	CHECK_CPSI,				//当前网络
};
typedef enum Module_Typle
{
	Module_Typle_13 = 0,	//13规范模块 
	Module_Typle_16,		//16规范模块
}Module_Typle;

typedef struct WorkShopDebugS
{	
	DWORD dwDebugTimes;			//测试次数
	TTermType terType;			//终端类型
	TDebugType debugType;		//测试类型
	BYTE  keySta;
	TDebugResult DRc[MAX_DEBUG_PROC];				//4850,网络1,遥信YK2，交流采样3,GPRS:4,时钟电池5,掉电电池6,usb 7,Fram 8,
	BOOL b485RX[5];									//4850，1,2,232，3，红外4
	BOOL b485TX[5];
	BOOL bRDKeyStart;
	int nfds[6];
	long AI[6];										//电压ABC电流ABC
	WORD wVoltClk;
	WORD wVoltBack;

	BYTE byGPRSMode;			//网络模式
	BYTE byCardStatus;			//当前状态
	BYTE bySignal;
	Module_Typle ModuleTyple;
}TWorkShopDebugS;

typedef struct TLEDebug
{
	BYTE	CmdRxBuf[MAX_TLESERAIL_BUFFER];
	WORD	wRxCmdRPtr;
	WORD    wRxCmdWPtr;			//接收命令长度
}TTLEDebug;
#define MAX_SHOW_PRO					32
typedef struct _ShowQ{
	struct _ShowInfo
	{
		char* szShowQ[MAX_SHOW_PRO];
		DWORD  showFlag;
	} theShowInfo;
	DWORD dwWPtr;
	DWORD dwRPtr;
}_TShowQ;
#define MAX_RESULT_PAGES				3
#define PERPAGEPRO						6
void TaskInit(void);
void TLEInit(void);
void ShowInfo( BYTE byColumn, char *pdisplay );
#endif