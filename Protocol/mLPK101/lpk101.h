///////////////////////////////////////////////////////////////
//	文 件 名 :lpk101.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.7.18
//	项目名称 :
//	操作系统 :Linux
//	备    注 :用于南网负控的左模块
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _LPK101_H_
#define _LPK101_H_

typedef enum LPK101_Status{										//LPK模块状态
	MODULE_ADDR_CALL					=	0,					//模块地址招回
	MODULE_ADDR_SET,											//模块地址设置	
	FINDICATOR_ADDR_CALL,										//故障指示器地址招	
	FINDICATOR_ADDR_SET,										//故障指示器地址设定
	FINDICATOR_PARA_CALL,										//故障指示器参数召回
	FINDICATOR_PARA_SET,										//故障指示器参数设置
	RLINK_QUERY,												//链路查询
	RLINK_RESET,												//链路复位
	SUM_CALL,													//总召
	REMOTE_CTRL,												//遥控
}TLPK101_Status;

typedef enum sumcall_status{									//总召数据分项状态实际值是根据报文里的byType1来的
	STA_START							= 0x00,
	STA_ENSURE							= 0x64,					//确认帧
    STA_END								= 0x0A,					//结束帧
	STA_YC								= 0x09,					//遥测帧
	STA_YX								= 0x01					//遥信帧
}TSumCallStatus;

#define  MAX_RXLPK101FM_SIZE							1024
#define  MAX_TXLPK101FM_SIZE							256
#define  MIN_GAP_PERMIT_CALL							(1*60*1000)			//总召的最小间隔
#define  MIN_GAP_PERMIT_PARA_PROC						(2*45*1000)			//参数存取的最小间隔
#define  MAX_UNCBUF_SIZE								1024
#define	 MAX_FERR_CNT									3					//电流比对低于阀值次数上限

#if(MOS_MSVC)
#pragma pack(1)
#endif

typedef struct LPK101_Frame{
	BYTE byStart68;
	BYTE byLen1;
	BYTE byLen2;
	BYTE byEnd68;
	BYTE byType0;
	WORD wModuleAddr1;
	BYTE byType1;
	BYTE byType2;
	BYTE byType3;
	WORD wModuleAddr2;
	BYTE byType4;
	BYTE byType5;
	BYTE pData;
}PACK TLPK101_Frame;						//用于组帧的结构体
typedef struct FPPara{
	WORD wSDCur;			//速断电流
	WORD wSDDelay;			//速断延时
	WORD wOverCur;			//过流电流
	WORD wOverDelay;		//过流延时
	WORD wJDZDCur;			//接地暂态电流增量
	WORD wJDPhaseratio;		//接地电场下降比例
	WORD wJDPhaseDelay;		//接地电场下降延时
	WORD wCBackTime	;		//指示器归复时间
	DWORD dwAddr;			//指示器节点地址
	WORD wRFMoTime;			//RF主动发送间隔
	WORD uDefine;			
}PACK TFPPara;//			指示器参数
#if(MOS_MSVC)
#pragma pack()
#endif

typedef struct lpk101
{
	BYTE byPRx[MAX_UNCBUF_SIZE];			//用于补全下一帧的当前帧的尾巴
	DWORD RxWPtr;
	DWORD RxRPtr;
	DWORD dwLastCmpMins;
	WORD wModuleAddr;			//模块站地址
	WORD wModuleRTime;			//模块复位时间
	DWORD dwRFModuleAddr;		//模块RF地址
	DWORD findicator_addr[8];	//故障指示器地址0-3 A0-E0 4-7 A1-E1;
	DWORD dwLastAskTime;		//上次问询时间
	DWORD dwLastParaSendTime;	//上次发送时间
	DWORD dwFICnt;				//故障指示器个数;	
	TLPK101_Status ModuleSta;	//模块状态
	TSumCallStatus SumCallSta;	//总召状态
	TFPPara		theTFPPara[4];
	BYTE		byProcIndex;			//当前抄读的指示器号0-3;
	BYTE		byFErrCnt[4];			//电流对比异常次数
	BYTE		byParaUnSetFlag;		//参数未设置标志
	BYTE		byFErrFlag;				//告警已经生成
}TLPK101;

#endif