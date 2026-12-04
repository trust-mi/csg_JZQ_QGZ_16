#ifndef _GB_2008_AFN_08_H_
#define _GB_2008_AFN_08_H_
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


//////////////////////////////////////////////////////////////////////////
#if(!__arm)
#pragma pack(1)
#endif


#if(!__arm)
#pragma pack()
#endif

//移动当前指针
void MoveNextAfn08( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );

//处理AFN08请求
void DealAfn08( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_08_H_

