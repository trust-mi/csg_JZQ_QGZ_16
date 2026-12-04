
#ifndef _GB_2008_AFN_00_H_
#define _GB_2008_AFN_00_H_
/*******************************************************************
	created:	2007/06/28
	created:	28:6:2007   12:53
	filename: 	D:\网络表\研发库\Apps\DF6203\GB2008\GB2008AFN00.h
	file path:	D:\网络表\研发库\Apps\DF6203\GB2008
	file base:	GB2008AFN00
	file ext:	h
	author:		王福广
	
	purpose:	确认∕否认（AFN=00H） 的类型定义
*********************************************************************/

#include "GB2008DataDef.h"
#if(MD_GB2008==YES)

#if(!__arm)
#	pragma pack(1)
#endif

//////////////////////////////////////////////////////////////////////////
//F1：全部确认
//////////////////////////////////////////////////////////////////////////
//F2：全部否认
//////////////////////////////////////////////////////////////////////////
//F3：按数据单元标识确认和否认
typedef struct GB28_DATA_AFN00_F3
{
	BYTE byAFN;
	BYTE _byArrayStartAddr;
}PACK GB28_DATA_AFN00_F3;

typedef struct GB28_DATA_AFN00_F3_ARRAY
{
	GB28_DATA_UNIT_ID dataUnitID;
	BYTE byErr;
}PACK GB28_DATA_AFN00_F3_ARRAY;

//////////////////////////////////////////////////////////////////////////
//F4：硬件安全认证失败
typedef struct GB28_DATA_AFN00_F4
{
	BYTE byErrType;		//错误类型：1-签名校验错；2-密文校验错；3-对称MAC验证失败
	BYTE byErrData[16];	//byErrType=1/2:全部为0xFF; 3-低8字节为当前终端随机数，高8字节模块序列号
}PACK GB28_DATA_AFN00_F4;
DWORD GetAfn00F4Size( void );
void MoveNextAfn00( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );

#if(!__arm)
#pragma pack()
#endif


DWORD GetAfn00F3Size( WORD wDUICnt );

//处理AFN00请求
void DealAfn00( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );
#endif//_GB_2008_AFN_00_H_
#endif //#if(MD_GB2008==YES)

