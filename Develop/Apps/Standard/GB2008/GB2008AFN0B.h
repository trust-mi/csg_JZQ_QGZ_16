#ifndef _GB_2008_AFN_0B_H_
#define _GB_2008_AFN_0B_H_
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


//////////////////////////////////////////////////////////////////////////
#if(!__arm)
#pragma pack(1)
#endif
//////////////////////////////////////////////////////////////////////////
//F1	请求定时上报1类数据任务	任务号
//无数据体
//////////////////////////////////////////////////////////////////////////
//F2	请求定时上报2类数据任务	任务号
typedef struct GB28_DATA_AFN0B_F2_DWN
{
	GB28_DATA_TYPE_15 dtStartTm;	//请求的任务中的数据的起始时间ts：分时日月年	数据格式15	5
}PACK GB28_DATA_AFN0B_F2_DWN;

#if(!__arm)
#pragma pack()
#endif

void MoveNextAfn0B( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
//处理AFN0B请求
void DealAfn0B( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_0B_H_

