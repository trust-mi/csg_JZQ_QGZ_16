///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.2
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015_H
#define _CSG2015_H
#include "Flats.h"

#include "CSG2015TDef.h"
#include "CSG2015DDef.h"


#include "CSG2015AFN00.h"
#include "CSG2015AFN04.h"
#include "CSG2015AFN02.h"
#include "CSG2015AFN0A.h"
#include "CSG2015AFN0D.h"
#include "CSG2015AFN0C.h"
#include "CSG2015AFN0E.h"
#include "CSG2015AFN0F.h"
#include "CSG2015AFN10.h"
#include "CSG2015AFN12.h"
#include "CSG2015AFN13.h"
#include "CSG2015AFN14.h"
#include "CSG2015DSDef.h"

typedef struct _TAckFMInfo{
	DWORD	dwTime;			//最近一次应答时间
	TCSGTxCtrl	*pTxCtrl;	//发送缓冲区控制
}TAckFMInfo;

//上报帧信息
typedef struct _TUpFMInfo{
	DWORD	dwTime;			//最近一次应答时间
	BYTE	byRetryNum;		//当前已重发的次数
	BYTE	byCtrl;			//控制码
	BYTE	byAfn;			//上报帧应用层功能码
	BYTE	bySEQ;			//上报帧应用层SEQ
	DWORD	dwDISend;		//上次发送的DI
	TCSGTxCtrl	*pTxCtrl;	//发送缓冲区控制
	short	shCurRIndex;	//当前发送的发送缓冲区读指针
}TUpFMInfo;

typedef enum TX_RESULT{TR_ERR, TR_SENDING, TR_CAN_SEND, TR_LESS_INTVL, TR_SEND_NEW, TR_PREV } TX_RESULT;

typedef struct _TCSG2015{
	BYTE byLinkStep;		//连接
	BYTE byXinTiaoCount;	

	BYTE byJLFramType;		//0-问答式，1-主动上报式	
	DWORD dwLastJLSlaveTx;	//上次级联从发送时间
	DWORD dwLastJLReqTime;	//最近一次请求上报时间	 
	DWORD dwSAreaCode;		//转发的行政区码
	DWORD dwSAddr;			//转发的终端地址
	BYTE  byJLSDisTxNext;
	
	DWORD	dwLastLinkDI;	//上次发送链路DI类型
	//接受帧属性
	BYTE byRxAddrType;		//地址类型，D0=1广播地址；D1=1组地址
	BYTE byRxSeq;			//接收帧的SEQ
	TCSG_Ctrl RxCtrl;		//接收帧的控制域
	TCSG_DATA_Tp RxTp;			//收到的Tp
	TCSG_AddrField RxAddr;	//接收帧的地址域

	TAckFMInfo	AckInfo;	//应答信息	
	TUpFMInfo	UpInfo;		//主动上报信息

	//发送帧属性
	BYTE	byNeedFmDelay;	//是否需要帧延时
	//其他属性
	DWORD dwLastUpTime;		//最后上传帧的时间
	DWORD dwLastAckTime;	//最后回复报文时间
	BYTE byLoginNum;		//登录次数(不包含重发次数)
	BYTE byLinkAct;			//是否处于链接激活状态
	DWORD dwReLinkTm;		//上次发送GPRS重连消息的时间
	BYTE bResetSystem;		//复位系统
	BYTE bAutoOff;			//是否自动断线
	BYTE byFlowFlag;		//流量限制标志
	DWORD dwLastOnTime;		//最近通讯时间(除心跳、自动任务)
	BYTE byAutoOffLmt;		//自动断线时间限制
	DWORD dwAutoOffTime;	//发送自动断线的时间

	BYTE byNeedXTLogIn;		//BIT0 是否需要发登录 BIT1是否需要发心跳 0－不需要 1－需要
	WORD pnArray[MAX_MP_NUM];
				
	BYTE byRxAFn;
	BYTE byTransCnt;		//连续透传次数（用于控制1类数据点抄时的最大吞吐量） zhj 2015.1.19
	DWORD dwAttachLen;		//对于变长的参数，需要解析下行和上行组帧时计算其变长部分的长度
	//当前的升级文件信息
	TUpDataFileInfo	UpDateFileInfo;	
	//上次已经询问过的任务号。
	BYTE byLastAskedTaskNo[2];
	//实时数据直抄要求数据
	TTime Time;
	DWORD XLValue[5];
}TCSG2015;

typedef struct JLCtrlInfo
{	BYTE byJLMStep;			//主终端轮询流程控制0-空闲，1-发送轮询，2-发送控制，3-召唤电度数据
#define CSG_JL_IDLE					0
#define CSG_JL_NEED_SEND_POLL		1
#define CSG_JL_NEED_SEND_CTRL		2
#define CSG_JL_DDCALL				3
#define CSG_JL_AREADY_SEND_POLL		BIT7			//已经发送轮询
#define CSG_JL_AREADY_UP			BIT6			//已经上报
BYTE byJLMTxNext;									//是否可以发送下一帧  
BYTE byReqNo;										//请求的地址序号
BOOL bEnSlaveUp;									//允许从终端上报
BYTE byTxFmSeq;										//召唤从站序号
DWORD dwJLLastCPSendTime;							//级联上次轮询和控制帧发送时间
DWORD dwCurScode;
DWORD dwCurAddr;
}TJLCtrlInfo;

#include "CSG2015Func.h"

TX_RESULT csgCheckTxAckFM(void);
TX_RESULT csgCheckTxUpFM(void);
void csgMsg2Link( TCSG2015 *p, DWORD dwCtrl );
BOOL CheckAlmAndTask(TCSG2015 *p);
BOOL HaveAutoUp(TCSG2015 *p);
BOOL IsUpComm(TCSG_FULL_FRAME_AFN_BASE *pAfnBase);
BOOL IsDwnComm(TCSG_FULL_FRAME_AFN_BASE *pAfnBase);
#endif /*_CSG2015_H*/
