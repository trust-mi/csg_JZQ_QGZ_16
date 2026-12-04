/*===============================================
//
//有关系统的应用接口
//
===============================================*/
#ifndef _FLATS_H_
#define _FLATS_H_

#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif
#endif

#include "appcfg.h"

#include "memid.h"
#include "errid.h"

#include "usertime.h"  //时钟平台

#include "funFlat.h"  //操作系统平台
#include "osflat.h"  //操作系统平台
#include "hwflat.h"  //硬件平台
#include "dosflat.h" //DOS平台

#include "user.h"  //常用函数平台
#include "appbsp.h"

#include "DbFlat.h"		//数据库平台
#include "fkflat.h"	//设备平台

#include "portflat.h"	//端口平台

#include "lcdflat.h"

//#include "zbFlat.h"
#include "riflat.h" //运行信息平台

#include "os.h"
#include "tk.h"
#include "paradef.h"
#include "jlFuns.h"
//获取规约信息
BOOL GetGyInfo(WORD wProID,TProCfg *pTC);
//规约缺省通信配置
BOOL GetGyComInfo(WORD wProID,WORD *pwBaud,BYTE *pbyCharSize,DWORD *pdwFlag);
void InstallUserTask(void);//安装用户自定义任务
void InitMem(void); //1 内存操作是基础，必需放在第一个 吴成谱
void Init_Flats(void);
void InitFlat_Lcd(void);
void CreateSysTask2(void);

///////////////////////////////////////////////////////////////
//	宏 名 称 : MTID_DRIVER
//	功    能 : 驱动定时器的特别ＩＤ
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月7日
///////////////////////////////////////////////////////////////
#define MTID_DRIVER  0xDF6226FD

void SethTask(HPARA hTask);			//设置当前任务句柄
HPARA GethTask(void);				//获取当前任务句柄
HPARA GethTaskEx(DWORD dwTaskID);	//获取指定任务ID配置
HPARA GetTaskByName(char *szTaskName);
void SethGy(HPARA hGy); //设置当前规约名柄
HPARA GethGy(void); //获取当前规约名柄

///////////////////////////////////////////////////////////////
//	函 数 名 : GethPort
//	函数功能 : 获取当前端口句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : HPARA 端口句柄
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GethPort(void);
void SethPort(HPARA hPort);

extern char *strSoftName;
void TK_Save(void);
void TK_LCD(void);
#ifndef max
#define max(a,b)	(((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#define min(a,b)	(((a) < (b)) ? (a) : (b))
#endif

#ifndef DEFAULT_VAL
#define DEFAULT_VAL(v, dv) ((v)?(v):(dv))	//如果v为0，取dv
#endif

#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif

#endif
