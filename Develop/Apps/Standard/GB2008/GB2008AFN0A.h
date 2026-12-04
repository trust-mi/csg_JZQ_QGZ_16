#ifndef _GB_2008_AFN_0A_H_
#define _GB_2008_AFN_0A_H_
/********************************************************************
	created:	2007/08/29
	created:	29:8:2007   17:15
	filename: 	D:\SelfMade\GB2008Check\GB2008\GB2008AFN0A.h
	file path:	D:\SelfMade\GB2008Check\GB2008
	file base:	GB2008AFN0A
	file ext:	h
	author:		王福广
	
	purpose:	查询参数
*********************************************************************/
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


#if(!__arm)
#pragma pack(1)
#endif

//////////////////////////////////////////////////////////////////////////
//下行无数据体
//////////////////////////////////////////////////////////////////////////
//
typedef struct GB28_DATA_SEQ_1
{
	BYTE bySeq;
}PACK GB28_DATA_SEQ_1;
typedef struct GB28_DATA_SEQ_2
{
 WORD wSeq;
}PACK GB28_DATA_SEQ_2;
//////////////////////////////////////////////////////////////////////////
//F10: 终端电能表/交流采样装置配置参数
typedef struct GB28_DATA_AFN0A_F10_DWN
{
 WORD wQuryNum;		//本次查询数量
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0A_F10_DWN;
//////////////////////////////////////////////////////////////////////////
//F11: 终端脉冲配置参数
typedef struct GB28_DATA_AFN0A_F11_DWN
{
	BYTE byQuryNum;		//本次查询数量
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0A_F11_DWN;
//////////////////////////////////////////////////////////////////////////
//F13: 终端电压/电流模拟量配置参数
typedef GB28_DATA_AFN0A_F11_DWN GB28_DATA_AFN0A_F13_DWN;
//////////////////////////////////////////////////////////////////////////
//F14: 终端总加组配置参数
typedef GB28_DATA_AFN0A_F11_DWN GB28_DATA_AFN0A_F14_DWN;
//////////////////////////////////////////////////////////////////////////
//F15: 有功总电能量差动越限事件参数设置
typedef GB28_DATA_AFN0A_F11_DWN GB28_DATA_AFN0A_F15_DWN;
//F33: 终端抄表运行参数设置
typedef GB28_DATA_AFN0A_F11_DWN GB28_DATA_AFN0A_F33_DWN;
//F34: 与终端接口的通信模块的参数
typedef GB28_DATA_AFN0A_F11_DWN GB28_DATA_AFN0A_F34_DWN;
//////////////////////////////////////////////////////////////////////////
//F10: 终端电能表/交流采样装置配置参数
typedef struct GB28_DATA_AFN0A_F38_DWN
{
	BYTE byUserHNo;			//本次查询的用户大类号	BIN	1
	BYTE byQuryNum;			//本次查询数量n	BIN	1
	BYTE _byArryStartAddr;	//本次查询的第1个用户小类号	BIN	1
							//……	……	……
							//本次查询的第n个用户小类号	BIN	1
}PACK GB28_DATA_AFN0A_F38_DWN;
typedef GB28_DATA_AFN0A_F38_DWN GB28_DATA_AFN0A_F39_DWN;
#if(GB2008_DEFINE_EX==JIANG_SU_EX)
//F111: 集中器自维护定时任务参数
typedef struct GB28_DATA_AFN0A_F111_DWN
{
	BYTE byPort;
}PACK GB28_DATA_AFN0A_F111_DWN;
#endif

#if(MUSER==MAR_ZHE_JIANG)
typedef struct GB28_DATA_AFN0A_F296_DWN{
	WORD wErrSetTimeBF;	//查询对时前误差m
}PACK GB28_DATA_AFN0A_F296_DWN;
#endif
//////////////////////////////////////////////////////////////////////////
//上行使用AFN04结构

#if(!__arm)
#pragma pack()
#endif

void MoveNextAfn0Adwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft );
//处理AFN0A请求
void DealAfn0A( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_0A_H_

