///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008AFN10.h
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.7.21  zhj  移值专变电能表事件分级上报功能 
///////////////////////////////////////////////////////////////
#ifndef _GB_2008_AFN_10_H_
#define _GB_2008_AFN_10_H_

#include "GB2008Base.h"
#if(MD_GB2008==YES)


#if(!__arm)
#pragma pack(1)
#endif

//F1：转发命令
typedef struct GB28_DATA_AFN10_F1_DWN
{
	BYTE byPort;//转发通信端口号 BIN 1
	BYTE byCtrlCode;//转发通信控制字 BS8 1
	BYTE byWaitReportTime;//转发接收等待报文超时时间 BIN 10ms 1
	BYTE byWaitByteTime;//转发接收等待字节超时时间 BIN 10ms 1
 WORD byTransLen;//转发内容长度n BIN 字节 2
	BYTE _byDataStartAddr; //转发数据开始地址
}PACK GB28_DATA_AFN10_F1_DWN;

typedef struct GB28_DATA_AFN10_F1_UP
{
	BYTE byPort;//转发通信端口号 BIN 1
 WORD byTransLen;//转发内容长度n BIN 字节 2
	BYTE _byDataStartAddr; //转发数据开始地址
}PACK GB28_DATA_AFN10_F1_UP;

typedef struct GB28_DATA_AFN10_F9_DWN_ARRAY2
{
    GB28_DATA_TYPE_12   relayAddress;        //第n 级中继地址
}PACK GB28_DATA_AFN10_F9_DWN_ARRAY2;
typedef struct GB28_DATA_AFN10_F9_DWN
{
	BYTE byPortNo;                   //所属终端通信端口号 BIN 1
	BYTE byRoutNum;                  //中继路由级数 BIN 1
	GB28_DATA_TYPE_12 aimAddress;	 //转发目标地址 见附录A.12 6									
    BYTE by_TYPE;                    ///转发直接抄读的数据标识类型 BS8 1
 DWORD  dwDataFn;			 //转发直接抄读的数据标识 BIN 4
	BYTE _byArrayStartAddr;          //数组开始地址
}PACK GB28_DATA_AFN10_F9_DWN;
typedef struct GB28_DATA_AFN10_F9_UP
{
	BYTE byPort;					 //转发通信端口号 BIN 1
	GB28_DATA_TYPE_12 aimAddress;	 //转发目标地址 见附录A.12 6
	BYTE byResult;					 //转发结果
	BYTE byTransLen;				//转发直接抄读的数据内容字节数+4
 DWORD dwDataFn;			//转发直接抄读的数据标识 BIN 字节 4
	BYTE _byDataStartAddr;			//转发数据开始地址
}PACK GB28_DATA_AFN10_F9_UP;

typedef struct GB28_DATA_AFN10_F10_DWN_ARRAY4
{
    DWORD dwDataFn;					//转发直接抄读的数据标识 BIN 字节 4
}PACK GB28_DATA_AFN10_F10_DWN_ARRAY4;

typedef struct GB28_DATA_AFN10_F10_DWN_ARRAY3
{
    GB28_DATA_TYPE_12 aimAddress;	 //转发目标地址 见附录A.12 6									
    BYTE byDataFlagType;             ///转发数据标识类型
    BYTE byDataFlagNum;				 //转发数据标识个数	
	BYTE _byDataStartAddr;			 //转发数据开始地址
}PACK GB28_DATA_AFN10_F10_DWN_ARRAY3;

typedef struct GB28_DATA_AFN10_F10_DWN_ARRAY2
{
    GB28_DATA_TYPE_12   relayAddress;        //第n 级中继地址
}PACK GB28_DATA_AFN10_F10_DWN_ARRAY2;
typedef struct GB28_DATA_AFN10_F10_DWN
{
	BYTE byPortNo;                   //所属终端通信端口号 BIN 1
	BYTE byRoutNum;                  //中继路由级数 BIN 1
//	GB28_DATA_TYPE_12 aimAddress;	 //转发目标地址 见附录A.12 6									
//    BYTE byDataFlag;                    ///遥控跳闸/允许合闸标志1
//    BYTE byPassLen;					//转发直接抄读抄控命令密码字节数 BIN 1	
//	BYTE _byDataStartAddr;			 //转发数据开始地址
	BYTE _byArrayStartAddr;          //数组开始地址
}PACK GB28_DATA_AFN10_F10_DWN;

typedef struct GB28_DATA_AFN10_F10_UP2
{
	BYTE  byFnLen;	
	DWORD dwDataFn;					 //转发直接抄读的数据标识 BIN 字节 4
	BYTE _byArrayStartAddr;          //数组开始地址
}PACK GB28_DATA_AFN10_F10_UP2;

typedef struct GB28_DATA_AFN10_F10_UP
{
	BYTE byPort;					 //转发通信端口号 BIN 1
	GB28_DATA_TYPE_12 aimAddress;	 //转发目标地址 见附录A.12 6
	BYTE byResult;					 //转发结果
//	BYTE byDataFlag;				 //遥控跳闸/允许合闸标识
	BYTE byDataFlagNum;				 //转发数据标识个数
	BYTE _byDataStartAddr;			 //转发数据开始地址
}PACK GB28_DATA_AFN10_F10_UP;

typedef struct GB28_DATA_AFN10_F12_DWN_ARRAY2
{
	BYTE arrMeterNo[8];
	BYTE arrMeterRpt[32];
}PACK GB28_DATA_AFN10_F12_DWN_ARRAY2;
typedef struct GB28_DATA_AFN10_F12_DWN_ARRAY1
{
	WORD wMerteNum;					  //本次配置电表数量n
	BYTE _byArrayStartAddr;          //数组开始地址
}PACK GB28_DATA_AFN10_F12_DWN_ARRAY1;
typedef struct GB28_DATA_AFN10_F12_DWN
{
	WORD wReportType;                 //任务格式 BIN 2
	BYTE byTaskType;                  //任务类型 BIN 1
	WORD wTaskLen;					  //任务数据长度
	BYTE _byDataStartAddr;			 //转发数据开始地址
}PACK GB28_DATA_AFN10_F12_DWN;

typedef struct GB28_DATA_AFN10_F13_UP_ARRAY
{
	BYTE arrMeterNo[8];
}PACK GB28_DATA_AFN10_F13_UP_ARRAY;

typedef struct GB28_DATA_AFN10_F13_UP
{
	BYTE byTaskType;                  //任务类型 BIN 1
	WORD wMerteNum;					  //本次配置电表总数量n
	WORD wMerteSuccessNum;			  //本次配置电表执行成功n
	BYTE _byArrayStartAddr;          //数组开始地址
}PACK GB28_DATA_AFN10_F13_UP;
typedef struct GB28_DATA_AFN10_F13_DWN
{
	BYTE byTaskType;                  //任务类型 BIN 1
}PACK GB28_DATA_AFN10_F13_DWN;
typedef GB28_DATA_AFN10_F10_DWN GB28_DATA_AFN10_F11_DWN;
typedef GB28_DATA_AFN10_F10_UP GB28_DATA_AFN10_F11_UP;
#if(!__arm)
#pragma pack()
#endif

//afn10下行报文移动当前指针
void MoveNextAfn10dwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft );
//afn10上行报文移动当前指针
void MoveNextAfn10up( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft );
//处理AFN10请求
void DealAfn10( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

extern BYTE DirectReadRouter(BYTE byRule,DWORD dwAddr,WORD wAddrEx,DWORD dwDI,BYTE** pRec,BYTE* pbyRxLen);
extern void Sub33(BYTE *pBuf, WORD wLen);
#endif //#if(MD_GB2008==YES)
#endif//_GB_2008_AFN_10_H_

