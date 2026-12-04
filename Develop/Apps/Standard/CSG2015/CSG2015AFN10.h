///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN10.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN10_H__
#define _CSG2015AFN10_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif
typedef struct _e3020001dwn{
	BYTE  byRelayType;				//中继类型
	BYTE  byPortNo;					//端口号
	BYTE  byBudNum;					//波特率
	BYTE  byCsType;					//校验方式
	BYTE  byDataBits;				//数据位
	BYTE  byStopBits;				//停止位
	BYTE  byTimeout;				//超时时间
	BYTE  byRMessageLen;			//中继报文长度
	BYTE  byContent;				//报文内容
}PACK TCSG_E3020001dwn;
typedef struct _e3020001up{
	BYTE byRelayType;
	BYTE byRMessageLen;
	BYTE byContent;
}PACK TCSG_E3020001up;
#if (MOS_MSVC)
#pragma pack()
#endif
void DealAfn10(TCSG_FULL_FRAME_AFN_BASE	*pAfnBase);
void MoveNextAfn10up( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MoveNextAfn10dwn( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
DWORD GetAfn10DISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
#endif




















