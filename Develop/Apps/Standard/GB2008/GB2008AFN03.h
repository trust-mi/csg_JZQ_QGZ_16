#ifndef _GB_2008_AFN_03_H_
#define _GB_2008_AFN_03_H_
/********************************************************************
	created:	2007/06/28
	created:	28:6:2007   16:49
	filename: 	D:\网络表\研发库\Apps\DF6203\GB2008\GB2008AFN03.h
	file path:	D:\网络表\研发库\Apps\DF6203\GB2008
	file base:	GB2008AFN03
	file ext:	h
	author:		王福广
	
	purpose:	中继站命令(AFN=03H)类型定义
*********************************************************************/
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


#if(!__arm)
#pragma pack(1)
#endif

//////////////////////////////////////////////////////////////////////////
//F1 下行上行相同
typedef struct GB28_DATA_AFN03_F1
{
	BYTE byWorkStatCtrl;	//中继站工作状态控制
}PACK GB28_DATA_AFN03_F1;

//////////////////////////////////////////////////////////////////////////
//F2中继站工作状态查询(下行)
//////////////////////////////////////////////////////////////////////////
//F2上行
typedef struct GB28_DATA_AFN03_F2_UP
{
	BYTE byWorkStatQry;	//中继站工作状态查询
}PACK GB28_DATA_AFN03_F2_UP;

//////////////////////////////////////////////////////////////////////////
//F3：中继站工作状态切换记录查询(下行)
//////////////////////////////////////////////////////////////////////////
//F3上行
typedef struct GB28_DATA_AFN03_F3_UP_ARRAY
{
	GB28_DATA_TYPE_15 dtSwitchTime; //切换时间
	BYTE byWorkStatBefore;	//切换前中继站工作状态
	BYTE byWorkStatAfter;	//切换后中继站工作状态
}PACK GB28_DATA_AFN03_F3_UP_ARRAY;

enum{ AFN03_F3_ARRAY_SIZE = 10 };
typedef struct GB28_DATA_AFN03_F3_UP
{
	GB28_DATA_AFN03_F3_UP_ARRAY Array[AFN03_F3_ARRAY_SIZE];
}PACK GB28_DATA_AFN03_F3_UP;

//////////////////////////////////////////////////////////////////////////
//F4：中继站运行状况统计数据查询(下行)
//////////////////////////////////////////////////////////////////////////
//F4中继站运行状况统计数据查询(上行)
typedef struct GB28_DATA_AFN03_F4_UP
{
 WORD wTotalSwitchCnt;	//切换累计次数
 WORD wAOnDutyTime;		//A 机值班累计时间	
 WORD wARunTime;			//A 机正常运行累计时间
 WORD wBOnDutyTime;		//B 机值班累计时间	
 WORD wBRunTime;			//B 机正常运行累计时间	
}PACK GB28_DATA_AFN03_F4_UP;

#if(!__arm)
#pragma pack()
#endif

//afn03下行报文移动当前指针
void MoveNextAfn03dwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft );
//afn03上行报文移动当前指针
void MoveNextAfn03up( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft );
DWORD GetAfn03FnSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax );

//处理AFN03请求
void DealAfn03( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_03_H_

