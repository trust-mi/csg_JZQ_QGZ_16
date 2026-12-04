#include "Flats.h"
extern void HWDev_Create(void);
extern void SysDogInit(void);
extern void Init_Ports(void);
extern void ShowInitInfo( char *szShow );

WORD    gWPortStat;			//端口状态 0、网络 1、串口 2、gprs
BYTE	gbyLcdTrace=0;		//车间调试lcd// 3、载波 4、1#485 5、2#485 6、3#485 7、usb 8、
BOOL    bTraceShow=FALSE;

void Init_Flats(void)
{//初始化全局变量
	//OS级初始化
	SysDogInit();
#if(MTP_LCD)
	InitFlat_Lcd();
#endif
	HWDev_Create();//设备驱动的变量
#if(LCD_EN)
	ShowInitInfo( "Init Port..." );
#else
	ShowInitInfo( "初始化端口..." );
#endif
	//分配驱动用端口缓冲区
	Init_Ports();
	//初始化监视信息
#if(MFUN_GYWATCH)
	InitWatch();
#endif	
	//ESAM端口初始化
#if((ESAM_TP == ESAM_GDW)&&(!MOS_MSVC))
	InitESAM();
#endif	
	//初始化级联配置
	jlInit();		
}

