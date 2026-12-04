#include "Flats.h"
extern void InitSystem(void);
extern void ShowInitInfo( char *szShow );
extern void ExInitShowInitInfo(void);
extern void InitSetTimeStatus(void);

void root(void)
{
	//平台初始化
	Init_Flats();
	//创建系统任务
#if(LCD_EN)
	ShowInitInfo("Create Sys Task2...");
#else
	ShowInitInfo("创建系统任务2...");
#endif
	CreateSysTask2();
	//加载主维护口
#if(LCD_EN)
	ShowInitInfo( "Load Vindicate Port..." );
#else
	ShowInitInfo( "加载维护端口..." );
#endif
	//初始化用电信息系统
#if(LCD_EN)
	ShowInitInfo("Create/SysFile...");
#else
	ShowInitInfo("创建/扫描系统文件...");
#endif
	InitSystem();
	//电表对终端对时
#if(SETTIME_FROM_METER)
	InitSetTimeStatus();
#endif
	ExInitShowInitInfo();
}
