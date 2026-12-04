///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008.h
//	文件功能 :
//	作    者 : 
//	创建时间 : 2009年3月25日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录 :  
// 2014.05.10 zhj 在TGB2008结构中增加dwAHTaskSendTime、byAHLastDate变量用于控制安徽62天数据的上报
///////////////////////////////////////////////////////////////
#ifndef _GB2008_H_
#define _GB2008_H_

#include "GB2008DataDef.h"
#if(MD_GB2008==YES)
#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif
#endif	
DWORD dwLastRxTime_GPRS;//最后一次接收到主站回复报文时间
//规约控制信息
#define _DEBUG_GB2004 YES
//////////////////////////////////////////////////////////////////////////
//发送帧时的状态类型
typedef enum FM_STATUS
{ 
	STS_FINISH, //0
	STS_TXING,
	STS_DELAY
}FM_STATUS;
//////////////////////////////////////////////////////////////////////////
//应答帧信息
typedef struct
{
	DWORD	dwTime;			//最近一次应答时间
	TGB28TxCtrl	*pTxCtrl;		//发送缓冲区控制
}TAckFMInfo;

//上报帧信息
typedef struct
{
	DWORD	dwTime;			//最近一次应答时间
	BYTE	byRetryNum;		//当前已重发的次数
	BYTE	byCtrl;			//控制码
	BYTE	byAfn;			//上报帧应用层功能码
	BYTE	bySEQ;			//上报帧应用层SEQ
	Fn_TYPE ftSend;			//上次发送的Fn
	TGB28TxCtrl	*pTxCtrl;	//发送缓冲区控制
	short	shCurRIndex;	//当前发送的发送缓冲区读指针
}TUpFMInfo;

//////////////////////////////////////////////////////////////////////////
//
typedef struct TGB2008 
{
	//接受帧属性
	BYTE byRxAddrType;	//地址类型，D0=1广播地址；D1=1组地址
	BYTE byRxSeq;		//接收帧的SEQ
	GB28_CTRL RxCtrl;	//接收帧的控制域
	GB28_DATA_Tp RxTp;	//收到的Tp
	GB28_ADDR RxAddr;	//接收帧的地址域
	//发送帧属性

	//其他属性
	TTask *pGPRSTk;		//GPRS任务指针
	DWORD dwLastUpTime; //最后上传帧的时间
	DWORD dwLastAckTime; //最后回复报文时间
//	BYTE bLogin;		//是否登录
	BYTE byLoginNum;	//登录次数(不包含重发次数)
	BYTE byLinkAct;		//是否处于链接激活状态
	DWORD dwReLinkTm;	//上次发送GPRS重连消息的时间
	BYTE bResetSystem;	//复位系统
	BYTE bAutoOff;		//是否自动断线
	BYTE byFlowFlag;	//流量限制标志
	DWORD dwLastOnTime; //最近通讯时间(除心跳、自动任务)
	BYTE byAutoOffLmt;  //自动断线时间限制
	DWORD dwAutoOffTime;  //发送自动断线的时间
	TAckFMInfo	AckInfo;		//应答信息	
	TUpFMInfo	UpInfo;			//主动上报信息

	TGB28TxCtrl *pTaskTxCtrl;	//自动任务发送控制
	DWORD dwTaskSendTime[2][MAX_FKTASK_NUM];		//自动任务实际发生时间MIN,用于防止任务重复发送
#if(MUSER == MAR_AN_HUI)
	DWORD dwAHTaskSendTime[MAX_FKTASK_NUM];  //安徽上报任务最后一次发送时间
	BYTE  byAHLastDate;			//最近一次上报日 (2-62)
#endif
	BYTE byNeedXTLogIn;			//BIT0 是否需要发登录 BIT1是否需要发心跳 0－不需要 1－需要
	DWORD dwLogOffTime;			//最近一次持续掉线开始时间
	DWORD dwLogOnTime;			//最近一次持续上线开始时间
	BYTE byPrvState;			//掉线时保电标志
	BYTE bIsJLReport;			//是否级联报文
	WORD wJLReportLen;			//级联报文长度
	BYTE byLinkStatPrv;			//上一次连接状态
	
	BYTE EsamArray[2048];	
	BYTE EsamArrayEx[2048];
	WORD pnArray[MAX_MP_NUM];
	BYTE byRxAFn;
	BYTE byTransCnt;	//连续透传次数（用于控制1类数据点抄时的最大吞吐量） zhj 2015.1.19
}TGB2008;

//.extern BYTE gbyLinkStat;

typedef enum TX_RESULT{TR_ERR, TR_SENDING, TR_CAN_SEND, TR_LESS_INTVL, TR_SEND_NEW, TR_PREV } TX_RESULT;
TX_RESULT CheckTxAckFM( void );
TX_RESULT CheckTxUpFM( void );
void Msg2Link( TGB2008 *p, DWORD dwCtrl );
void SetWorkMode( BYTE byMode, BYTE byTimeLmt );
TX_RESULT CheckWorkMode( DWORD dwCurTime );
BOOL CheckAutoTask( void );

//
extern BOOL sys_StatusIsOn(DWORD dwNo);
extern BYTE gbyLog;

#ifdef __cplusplus
	#if __cplusplus
	}
	#endif	
#endif
#endif
#endif

