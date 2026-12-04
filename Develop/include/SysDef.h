///////////////////////////////////////////////////////////////
//	文 件 名 : SysDef.h
//	文件功能 : 系统级宏定义
//	作    者 : 吴成谱
//	创建时间 : 2004年2月6日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#ifndef __SYSDEF_H__
#define __SYSDEF_H__

///////////////////////////////////////////////////////////////
//	宏 名 称 : LCD工作模式
//	功    能 : 用于指明LCD工作模式
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#define MLM_NORMAL			1			//普通模式
#define MLM_EXPAND			2			//扩展模式(在以前北京模式基础上更改,界面除标题、状态栏外可显示8个菜单)

///////////////////////////////////////////////////////////////
//	宏 名 称 : 端口类型定义
//	功    能 : 
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#define MPT_SERIAL			1			//串口
#define MPT_ETHERNET		2			//以太网
#define MPT_CANNET			3			//CAN网
#define MPT_V485			4			//虚拟485口
#define MPT_VIRTUAL			5			//虚拟端口

///////////////////////////////////////////////////////////////
//	宏 名 称 : 任务优先级分类定义
//	功    能 : 
//	备    注 : 
//	作    者 : DF6200软件组
//	时    间 : 2004年2月4日
///////////////////////////////////////////////////////////////
#if(MOS_MSVC)
#	define MTPRI_WATCHDOG	-13         //WATCHDOG优先级
#	define MTPRI_SYSDOG		-12         //WATCHDOG优先级
#	define MTPRI_HIGH		-10         //高优先级
#	define MTPRI_NORMAL		0			//中优先级
#	define MTPRI_LOW		13          //低优先级
#	define MTPRI_SYSTEM		MTPRI_HIGH  //默认系统任务优先级
#	define MTPRI_USER		MTPRI_NORMAL//默认用户任务优先级
#	define MTPRI_SAMPLE		12			//采样任务优先级
#else
#	define MTPRI_WATCHDOG	90			//WATCHDOG优先级
#	define MTPRI_SYSDOG		85			//WATCHDOG优先级
#	define MTPRI_HIGH		80			//高优先级
#	define MTPRI_NORMAL		50			//中优先级
#	define MTPRI_LOW		20          //低优先级
#	define MTPRI_SYSTEM		MTPRI_HIGH  //默认系统任务优先级
#	define MTPRI_USER		MTPRI_NORMAL//默认用户任务优先级
#	define MTPRI_SAMPLE		15			//采样任务优先级
#endif

typedef struct _TOldRunTime{
	 DWORD dwTime;						//最后一次运行时间	
	 WORD wDayRunMin;					//日运行计数
	 WORD wMonRunMin;					//月运行
	 WORD wCrc;
}PACK TOldRunTime;

#endif
