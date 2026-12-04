/*===============================================
// 面向规约级人员开放的数据结构及定义
===============================================*/
#ifndef _USER_H_
#define _USER_H_

#include "_def.h"
#include "module.h"

#include "ostype.h"
#include "UserCfg.h" 

#include "memid.h"
#include "errid.h"

#include "usertime.h"  //常用函数平台
#include "userfuns.h"  //常用函数平台
#include "userdos.h"  //常用函数平台

#include "DF6203Cfg.h"
#include "CFG_DF6203.h"

#include "gy.h"  //常用函数平台
#include "m645fun.h"  //常用函数平台
#include "undef.h"

#define MTID_USER			100   //定时ＩＤ

void OS_Run(void);
void OS_Quit(void);


WORD  MW(BYTE hi,BYTE Lo);
DWORD MDW(BYTE HH,BYTE HL,BYTE LH,BYTE LL);
DWORD MDW2(WORD H,WORD L);
WORD SwapWord(WORD w);
DWORD SwapDWord(DWORD dw);

BYTE AscII2Bin(BYTE byData);
DWORD Asc2Bin(BYTE * pbyBuf,BYTE byLen);	
BOOL IsNullBuf(BYTE *pBuf, DWORD dwLen);

#endif
