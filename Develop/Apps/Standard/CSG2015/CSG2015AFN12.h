///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN12.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN12_H__
#define _CSG2015AFN12_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif
typedef struct self_described_task{
//自描述 带时间
	BYTE byDataType;							//数据结构方式
	WORD wDataCnt;								//数据组数
	BYTE byContent;								//带信息点标识，数据标识编码，时间，内容
}PACK TCSG_SelfDescribledTask;

typedef struct data_only_task{
//只包含数据内容不带时间
	BYTE byDataType;						//数据结构方式
	BYTE byContent;								//带信息点标志，内容
}PACK TCSG_DataOnlyTask;
//普通任务参数格式
typedef struct commTask{
	BYTE byIsValid;
	TCSG_DateTimeYMDHm upBaseTime;
	BYTE byUpPeriodUnit;
	BYTE byUpPeriod;
	BYTE byUpDataType;
	TCSG_DateTimeYMDHm sampleBaseTime;
	BYTE bySamplePeriodUnit;
	BYTE bySamplePeriod;
	BYTE bySampleRatio;
	WORD wExeCnt;
	BYTE byContent;								//信息点标识组数N n个数据标识 数据标识组数M m个数据标识
}PACK TCSG_CommTaskPara;
//中继任务参数格式
typedef struct RelayTask{
	BYTE byIsValid;
	TCSG_DateTimeYMDHm upBaseTime;
	BYTE byUpPeriodUnit;
	BYTE byUpPeriod;
	TCSG_DateTimeYMDHm sampleBaseTime;
	BYTE bySamplePeriodUnit;
	BYTE bySamplePeriod;
	BYTE bySampleRatio;
	BYTE byRelayType;
	WORD wExeCnt;

	BYTE  byPortNum;				//端口号
	BYTE  byBudNum;					//波特率
	BYTE  byCsType;					//校验方式
	BYTE  byDataBits;				//数据位
	BYTE  byStopBits;				//停止位
	BYTE  byTimeout;				//超时时间
	BYTE  byRMessageLen;			//中继报文长度
	BYTE  byContent;				//报文内容
}PACK TCSG_RelayTaskPara;

typedef union {
	TCSG_RelayTaskPara RealyTaskPara;
	TCSG_CommTaskPara  CommTaskPara;
}PACK TTask_Para;
#if (MOS_MSVC)
#pragma pack()
#endif
void DealAfn12(TCSG_FULL_FRAME_AFN_BASE	*pAfnBase);
void SetSelfTaskDataArr(TCSG_DATA_SHELL_BASE * pShBase,WORD wCnt);
void SetSelfDesDataHead(TCSG_DATA_SHELL_BASE * pShBase,WORD wData);
void SetTaskDataHead(TCSG_DATA_SHELL_BASE * pShBase);
#endif
