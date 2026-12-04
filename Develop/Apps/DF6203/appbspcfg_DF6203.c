#if(0)
///////////////////////////////////////////////////////////////
//	文 件 名 :appbspcfg_DF6203.c
//	文件功能 :ARM9260端口资源分配
//	作    者 : jjy
//	创建时间 : 2010年7月2日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	串口0--维护				
//  串口1--4851
//  串口2--4852
//  串口3--4853（和内部模块通信口）
//  串口4--GPRS 通信口
//  串口5--红外维护口
//	串口6--载波通信口
//  串口7--ESAM通信口(为模拟串口)
/*	历史记录： : 
YBJ 2015-08-29 修改终端串口驱动
*//////////////////////////////////////////////////////////////
#endif
#include "Flats.h"
extern BOOL ModuleDrv(HPARA hPort);
extern BOOL SMSDrv(HPARA hPort);
/*SERIAL驱动*/
#if(MOS_MSVC)
TDrvCfg SerDrvCfg[]=
{	/*驱动程序			硬件信息   中断向量		中断入口函数	*/
	/*0*/{RS485Drv, 		0,		0,		0,	"/dev/ttyS0"	},	// 维护口DBGU(PB14、PB15)
	/*1*/{RS485Drv,			0,		0,		0,	"/dev/ttyS2"	},	// 4851 Uart1(PB6,PB7)
	/*2*/{RS485Drv,			0,		0,		0,	"/dev/ttyS2"	},	// 4852 Uart2(PB8,PB9)
	/*2*/{RS485Drv,			0,		0,		0,	"/dev/ttyS7"	},  // 4853 Uart2(PB8,PB9)
#if(MT_HARDTYPE == HT_DF6203F || MT_HARDTYPE == HT_DF6203E || MD_LPK101 == YES)
	/*3*/{RS485Drv, 		0,		0,		0,	"/dev/ttyS1"	},	// 载波 Uart4(PA30,PA31)
#endif
	/*4*/{RS485Drv, 		0,		0,		0,	"/dev/ttyS4"	},	// 红外端口
	/*5*/{ModuleDrv, 		0,		0,		0,	"/dev/ttyS5"	},	// GPRS Uart0(PB4,PB5,PB23~PB27)
#if(FUN_SMS_EXT	== YES)
	/*6*/{SMSDrv, 			0,		0,		0,	"/dev/ttyS6"	},	// 短信，虚拟端口
#endif
}; 
#else
TDrvCfg SerDrvCfg[]=
{	/*驱动程序			硬件信息   中断向量		中断入口函数	*/
	/*0*/{RS485Drv, 		0,		0,		0,	"/dev/ttyS0"	},	// 维护口DBGU(PB14、PB15)
	/*1*/{RS485Drv,			0,		0,		0,	"/dev/ttyS2"	},	// 4851 Uart1(PB6,PB7)
	/*2*/{RS485Drv,			0,		0,		0,	"/dev/ttyS3"	},  // 4852 Uart2(PB8,PB9)
//..三路485 集中器，专变都有
	/*3*/{RS485Drv,			0,		0,		0,	"/dev/ttyS6"	},  // 4853 Uart5
#if(MT_HARDTYPE == HT_DF6203F||MT_HARDTYPE == HT_DF6203E)  //..南网集中器为载波 南网负控为遥信模块通讯，南网配变没有此串口
  /*3/4*/{RS485Drv, 		0,		0,		0,	"/dev/ttyS4"	},	// 载波端口
#endif
  /*4/5*/{RS485Drv, 		0,		0,		0,	"/dev/ttyS5"	},	// 红外 Uart4(PA30,PA31)
  /*5/6*/{ModuleDrv, 		0,		0,		0,	"/dev/ttyS1"	},	// GPRS Uart0(PB4,PB5,PB23~PB27)
#if(FUN_SMS_EXT	== YES) 
  /*6/7*/{SMSDrv, 			0,		0,		0,	"/dev/ttyS10"	},	// 短信，虚拟端口
#endif
};
#endif
