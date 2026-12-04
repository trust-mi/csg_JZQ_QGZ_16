#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : Zb645Fun.c
//	文件功能 : 载波抄表相关函数
//	作    者 : 赵红军
//	创建时间 : 2009年3月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
// 2014.5.4 zhj 调整DICfg[]数组中日冻结反有、正无、反无的位置，挪到日冻结正有功之后、增加开端钮盒次数、最近一次开端钮盒时间、掉电次数、最近一次掉电时间的抄读、修改Rec_Date函数，在接收“日期”时再置标志抄读“时间”
// 2014.5.6 zhj 增加DealAnHuiCll函数用于接收安徽采集器协议门节点记录处理
//				修改ChkAndRec645Fm函数以支持安徽采集器协议格式
// 2014.05.10 zhj 修改IsDayDDDI函数，增加对日冻结时间的兼容
//				  修改SpecDeal函数将安徽排除在外（安徽单独追补62天数据直接存盘）
//				  修改GetSendDataDI函数安徽在常规数据抄完后按轮次追被62天数据
//				  对安徽用户重新定义Rec_PreDayDD函数用于接收62天补采数据并存盘
//				  修改RecData函数安徽补采62天数据时如返回D1则清除补采标志
// 2014.05.20 zhj 修改GetSendDataDI函数，重点表不再循环置标志，改为按周期置标志
//				  修改GetSendDataDI函数，主动抄表按总轮次控制补抄，被动抄表按测量点轮次控制补抄
//2014.07.18 wbw  载波部分增加停电时间为0的保护,不写盘按未抄到处理
//2014.07.25 zhj  修正接收电度数据时抹掉最高BIT位的BUG
//2014.08.20 zhj  增加载波表事件上报功能处理
//2014.08.21 zhj  增加载波表事件新增次数的异常防护
//2014.08.25 zhj  为路由工作的关键步骤添加FreshRTSta操作，用于液晶实时监视路由工作状态
//2014.10.29 zhj  追补3天数据增加开关控制，由控制面板dwBitConsole中BIT2控制，默认关闭
//2014.11.08 zhj  增加湖南抄失压断相数据、负荷记录功能
//2014.11.29 zhj  增加浙江电能表（经由采集器）事件主动上报功能
//2015-09-30 zd   增加三相工商用户对组合有功的采集
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "cgy.h"
#include "ZbDef.h"
#include "RouterDrv.h"
extern void AddZBTimeErrMP(WORD wMPNo,DWORD dwErrTime);\
typedef struct{
	WORD  wMSF;
	WORD  w97DI;
	DWORD dw07DI;
}TDICfg;

const TDICfg DICfg[]={
	//wMSF					w97DI		dw07DI
	{MSF_DATE,				0xc010,		0x04000101},	//日期
	{MSF_TIME,				0xc011,		0x04000102},	//时间
	{MSF_APR,				NULLP,		0x0000ff00},	//组合有功
	{MSF_APR0,				NULLP,      0x00000000},    //组合有功(总)
	{MSF_APR1,				NULLP,		0x00000100},    //组合有功(尖)
	{MSF_APR2,				NULLP,		0x00000200},    //组合有功(峰)
	{MSF_APR3,				NULLP,		0x00000300},    //组合有功(平)
	{MSF_APR4,				NULLP,		0x00000400},    //组合有功(谷)
	{MSF_AP,				0x901F,		0x0001ff00},	//正向有功电能
	{MSF_AP0,				0x9010,		0x00010000},	//正向有功电能总
	{MSF_AP1,				0x9011,		0x00010100},	//正向有功电能1
	{MSF_AP2,				0x9012,		0x00010200},	//正向有功电能2
	{MSF_AP3,				0x9013,		0x00010300},	//正向有功电能3
	{MSF_AP4,				0x9014,		0x00010400},	//正向有功电能4

	{MSF_AR,				0x902F,		0x0002ff00},	//反向有功电能
	{MSF_AR0,				0x9020,		0x00020000},	//反向有功电能总 
	{MSF_AR1,				0x9021,		0x00020100},	//反向有功电能1	
	{MSF_AR2,				0x9022,		0x00020200},	//反向有功电能2
	{MSF_AR3,				0x9023,		0x00020300},	//反向有功电能3
	{MSF_AR4,				0x9024,		0x00020400},	//反向有功电能4

	{MSF_RP,				0x911F,		0x0003ff00},	//正向无功电能
	{MSF_RP0,				0x9110,		0x00030000},	//正向无功电能总
	{MSF_RP1,				0x9111,		0x00030100},	//正向无功电能1
	{MSF_RP2,				0x9112,		0x00030200},	//正向无功电能2
	{MSF_RP3,				0x9113,		0x00030300},	//正向无功电能3
	{MSF_RP4,				0x9114,		0x00030400},	//正向无功电能4

	{MSF_RR,				0x912F,		0x0004ff00},	//反向无功电能
	{MSF_RR0,				0x9120,		0x00040000},	//反向无功电能总
	{MSF_RR1,				0x9121,		0x00040100},	//反向无功电能1
	{MSF_RR2,				0x9122,		0x00040200},	//反向无功电能2
	{MSF_RR3,				0x9123,		0x00040300},	//反向无功电能3
	{MSF_RR4,				0x9124,		0x00040400},	//反向无功电能4

	{MSF_R1,				0x913F,		0x0005ff00},	//1象限无功电能
	{MSF_R2,				0x915F,		0x0006ff00},	//2象限无功电能
	{MSF_R3,				0x916F,		0x0007ff00},	//3象限无功电能
	{MSF_R4,				0x914F,		0x0008ff00},	//4象限无功电能	
	{MSF_DAPTM,				NULLP,		0x05060001},	//上1次日冻结时间
#if(MUSER==MAR_HU_NAN)
	{MSF_DAP,				0x9A1F,		0x05060101},	//日冻结正向有功电能及时期
#else
	{MSF_DAP,				NULLP,		0x05060101},	//日冻结正向有功电能
#endif
	{MSF_DAR,				NULLP,		0x05060201},	//日冻结反向有功电能
	{MSF_DRP,				NULLP,		0x05060301},	//日冻结正向无功电能
	{MSF_DRR,				NULLP,		0x05060401},	//日冻结反向无功电能
	{MSF_DR1,				NULLP,		0x05060501},	//日冻结1象限无功电能
	{MSF_DR2,				NULLP,		0x05060601},	//日冻结2象限无功电能
	{MSF_DR3,				NULLP,		0x05060701},	//日冻结3象限无功电能
	{MSF_DR4,				NULLP,		0x05060801},	//日冻结4象限无功电能
	{MSF_DXLAP,				NULLP,		0x05060901},	//日冻结正向有功需量及发生时间
	{MSF_DXLAR,				NULLP,		0x05060A01},	//日冻结反向有功需量及发生时间
	{MSF_DXLRP,				NULLP,		0x05060B01},	//日冻结正向无功需量及发生时间
	{MSF_DXLRR,				NULLP,		0x05060C01},	//日冻结反向无功需量及发生时间

	{MSF_MAP,				NULLP,		0x0001FF01},	//上月正向有功电能
	{MSF_MAR,				NULLP,		0x0002FF01},	//上月反向有功电能
	{MSF_MRP,				NULLP,		0x0003FF01},	//上月正向无功电能
	{MSF_MRR,				NULLP,		0x0004FF01},	//上月反向无功电能
	{MSF_MR1,				NULLP,		0x0005FF01},	//上月1象限无功电能
	{MSF_MR2,				NULLP,		0x0006FF01},	//上月2象限无功电能
	{MSF_MR3,				NULLP,		0x0007FF01},	//上月3象限无功电能
	{MSF_MR4,				NULLP,		0x0008FF01},	//上月4象限无功电能

	{MSF_XLAP,				0xA01F,		0x0101ff00},	//正向有功需量
	{MSF_XLAPTM,			0xB01F,		NULLP	  },	//正向有功需量时间
	{MSF_XLAR,				0xA02F,		0x0102ff00},	//反向有功需量
	{MSF_XLARTM,			0xB02F,		NULLP	  },	//反向有功需量时间
	{MSF_XLRP,				0xA11F,		0x0103ff00},	//正向无功需量
	{MSF_XLRPTM,			0xB11F,		NULLP	  },	//正向无功需量时间
	{MSF_XLRR,				0xA12F,		0x0104ff00},	//反向无功需量
	{MSF_XLRRTM,			0xB12F,		NULLP	  },	//反向无功需量时间
	{MSF_MXLAP,				0xA41F,		0x0101FF01},	//上月正向有功需量及发生时间
	{MSF_MXLAPTM,			0xB41F,		NULLP	  },	//上月正向有功需量时间
	{MSF_MXLAR,				0xA42F,		0x0102FF01},	//上月反向有功需量及发生时间
	{MSF_MXLARTM,			0xB42F,		NULLP	  },	//反向有功需量时间
	{MSF_MXLRP,				0xA51F,		0x0103FF01},	//上月正向无功需量及发生时间
	{MSF_MXLRPTM,			0xB51F,		NULLP	  },	//正向无功需量时间
	{MSF_MXLRR,				0xA52F,		0x0104FF01},	//上月反向无功需量及发生时间
	{MSF_MXLRRTM,			0xB52F,		NULLP	  },	//反向无功需量时间

	{MSF_V,					NULLP,		0x0201ff00},	//三相电压数据块
	{MSF_VA,				0xB611,		0x02010100},	//A相电压
	{MSF_VB,				0xB612,		0x02010200},	//B相电压
	{MSF_VC,				0xB613,		0x02010300},	//C相电压
	{MSF_I,					NULLP,		0x0202ff00},	//三相电流数据块
	{MSF_IA,				0xB621,		0x02020100},	//A相电流
	{MSF_IB,				0xB622,		0x02020200},	//B相电流
	{MSF_IC,				0xB623,		0x02020300},	//C相电流
	{MSF_P,					NULLP,		0x0203ff00},	//有功功率数据块
	{MSF_P0,				0xB630,		NULLP	  },	//总有功功率
	{MSF_PA,				0xB631,		NULLP	  },	//A相有功功率
	{MSF_PB,				0xB632,		NULLP	  },	//B相有功功率
	{MSF_PC,				0xB633,		NULLP	  },	//C相有功功率
	{MSF_Q,					NULLP,		0x0204ff00},	//无功功率数据块
	{MSF_Q0,				0xB640,		NULLP	  },	//总无功功率
	{MSF_QA,				0xB641,		NULLP	  },	//A相无功功率
	{MSF_QB,				0xB642,		NULLP	  },	//B相无功功率
	{MSF_QC,				0xB643,		NULLP	  },	//C相无功功率
	{MSF_PE,				NULLP,		0x0206ff00},	//功率因素数据块
	{MSF_PE0,				0xB650,		0x02060000},	//总功率因数
	{MSF_PEA,				0xB651,		NULLP	  },	//A相功率因数
	{MSF_PEB,				0xB652,		NULLP	  },	//B相功率因数
	{MSF_PEC,				0xB653,		NULLP	  },	//C相功率因数
	{MSF_SPALL,             NULLP,      0x0205ff00},    //视在功率
	{MSF_I0,                NULLP,      0x02800001},    //零序电流
//电表事件采集 zhj 2014.8.20
#if FUNC_METEREVENT
	{MSF_STS_ZDSB,			NULLP,		0x04001501},	//主动上报状态字
#endif	
	{MSF_METSTS,			0xc020,		0x040005FF},	//电表状态字
	{MSF_METSTS3,			NULLP,		0x04000503},	//电表状态字
	{MSF_METSTS4,			NULLP,		0x04000504},	//电表状态字
	{MSF_METSTS5,			NULLP,		0x04000505},	//电表状态字
	{MSF_METSTS6,			NULLP,		0x04000506},	//电表状态字
	{MSF_LAST_PWRON,		0xB680,		0x1E000101},	//最近一次远程控制通电时间
	{MSF_LAST_PWROFF,		0xB670,		0x1D000101},	//最近一次远程控制断电时间
	{MSF_PRGM_TIMES,		0xB212,		0x03300000},	//编程操作次数
	{MSF_LAST_PRGM,			0xB210,		0x03300001},	//最近一次编程时间
	{MSF_OPEN_TIMES,		NULLP,		0x03300D00},	//开盖次数
	{MSF_LAST_OPEN,			NULLP,		0x03300D01},	//最近一次开盖时间
	{MSF_OPEN_TIMES2,		NULLP,		0x03300E00},	//开端钮盒次数
	{MSF_LAST_OPEN2,		NULLP,		0x03300E01},	//最近一次开端钮盒时间
	{MSF_PWRLOS_TIMES,		NULLP,		0x03110000},	//掉电次数
	{MSF_LAST_PWRLOS,		NULLP,		0x03110001},	//最近一次掉电时间
	{MSF_CLOCK_TIMES,		0xB240,		0x03300400},	//校时次数
	{MSF_LAST_CLOCK,		0xB241,		0x03300401},	//最近一次校时时间
	{MSF_SEGPRGM_TIMES,		0xB250,		0x03300500},	//时段编程次数
	{MSF_LAST_SEGPRGM,		0xB251,		0x03300501},	//最近一次时段编程时间
	{MSF_BUYTIMES,			0xE020,		0x03330201},	//累计购电次数
	{MSF_BUYMONEY,			0xE012,		0x03330601},	//累计购电金额
	{MSF_LEFTMONEY,			0xE011,		0x00900200},	//剩余金额
	{MSF_OVERMONEY,			NULLP,		0x00900201},	//透支金额
	{MSF_BATTIME,			NULLP,		0x0280000A},	//电池工作时间

	{MSF_DX_CNT,			0xB310,		NULLP	  },	//总断相次数
	{MSF_DXA_CNT,			0xB311,		0x13010001},	//A断相次数
	{MSF_DXB_CNT,			0xB312,		0x13020001},	//B断相次数
	{MSF_DXC_CNT,			0xB313,		0x13030001},	//C断相次数
	
	{MSF_DX_TIME,			0xB320,		NULLP	  },	//总断相累计时间
	{MSF_DXA_TIME,			0xB321,		0x13010002},	//A断相累计时间
	{MSF_DXB_TIME,			0xB322,		0x13020002},	//B断相累计时间
	{MSF_DXC_TIME,			0xB323,		0x13030002},	//C断相累计时间
	
	{MSF_DX_STIME,			0xB330,		NULLP	  },	//最近一次断相起始时间
	{MSF_DXA_STIME,			0xB331,		0x13010101},	//A最近一次断相起始时间
	{MSF_DXB_STIME,			0xB332,		0x13020101},	//B最近一次断相起始时间
	{MSF_DXC_STIME,			0xB333,		0x13030101},	//C最近一次断相起始时间
	
	{MSF_DX_ETIME,			0xB340,		NULLP	  },	//最近一次断相结束时间
	{MSF_DXA_ETIME,			0xB341,		0x13012501},	//A最近一次断相结束时间
	{MSF_DXB_ETIME,			0xB342,		0x13022501},	//B最近一次断相结束时间
	{MSF_DXC_ETIME,			0xB343,		0x13032501},	//C最近一次断相结束时间
#if(MUSER == MAR_HU_NAN) //zhj 2014.10.25
	{MSF_SY_TIME,			NULLP,		0x10000002},	//总失压累计时间（二次备案）
	{MSF_SYA_TIME,			NULLP,		0x10010002},	//A失压累计时间（二次备案）
	{MSF_SYB_TIME,			NULLP,		0x10020002},	//B失压累计时间（二次备案）
	{MSF_SYC_TIME,			NULLP,		0x10030002},	//C失压累计时间（二次备案）
	{MSF_SYA_TIME2,			NULLP,		0x03010001},	//A失压累计时间（备案前）
	{MSF_SYB_TIME2,			NULLP,		0x03010003},	//B失压累计时间（备案前）
	{MSF_SYC_TIME2,			NULLP,		0x03010005},	//C失压累计时间（备案前）
	{MSF_LOAD_PROFILE,		NULLP,		0x06000001},	//全通道 给定时间记录块方式
#endif
	{MSF_SY_ACOUNT,			NULLP,		0x10010001},
	{MSF_SY_ATIME,			NULLP,		0x10010002},
	{MSF_SY_BCOUNT,			NULLP,		0x10020001},	
	{MSF_SY_BTIME,			NULLP,		0x10020002},
	{MSF_SY_CCOUNT,			NULLP,		0x10030001},
	{MSF_SY_CTIME,			NULLP,		0x10030002},
		
	{MSF_SL_ACOUNT,			NULLP,		0x18010001},
	{MSF_SL_ATIME,			NULLP,		0x18010002},
	{MSF_SL_BCOUNT,			NULLP,		0x18020001},
	{MSF_SL_BTIME,			NULLP,		0x18020002},
	{MSF_SL_CCOUNT,			NULLP,		0x18030001},
	{MSF_SL_CTIME,			NULLP,		0x18030002},
	
	{MSF_CL_ACOUNT,			NULLP,		0x1B010001},	
	{MSF_CL_ATIME,			NULLP,		0x1B010002},
	{MSF_CL_BCOUNT,			NULLP,		0x1B020001},
	{MSF_CL_BTIME,			NULLP,		0x1B020002},
	{MSF_CL_CCOUNT,			NULLP,		0x1B030001},
	{MSF_CL_CTIME,			NULLP,		0x1B030002},	
	{MSF_TIMESEG,			NULLP,		0x04010001},		//时段编程次数	
};

#if(FUNC_METEREVENT) //电表事件主动上报 zhj 2014.8.20
const STS_ZDSB_Cfg STS_Cfg[]=
{
// 事件类型			byBitNo	   dwDI1		   dwDI2						点号Index	事件记录长度
	{EVENT_OPEN_COVER,	10,	0x03300D00,		0x03300D01},	//开表盖总次数		0		(60)
	{EVENT_OPEN_COVEREX,11,	0x03300E00,		0x03300E01},	//开端钮盒总次数	1		(60)
	{EVENT_CCGR,		12,	0x03350000,		0x03350001},	//磁场干扰总次数	2		(24)
	{EVENT_POWER_ERR,	13,	0x03370000,		0x03370001},	//电源异常总次数	3		(20)
	{EVENT_GL_A,		20,	0x19010001,		0x1901FF01},	//A相过流总次数		4		(179)
	{EVENT_GL_B,		36,	0x19020001,		0x1902FF01},	//B相过流总次数		5		(179)
	{EVENT_GL_C,		52,	0x19030001,		0x1903FF01},	//C相过流总次数		6		(179)
	{EVENT_POWER_OFF,	69,	0x03110000,		0x03110001},	//掉电总次数		7		(12)
	{EVENT_CLEAR,		81,	0x03300100,		0x03300101},	//电表清零总次数	8		(106)
	{EVENT_SETTIME,		84,	0x03300400,		0x03300401},	//校时总次数		9		(16)
}; //如增加项目需同步更新MAX_ZBMETEREVENT_NUM
#endif

void SaveCurrentMSF(WORD wMSF)
{
TRouter *p=(TRouter *)GethApp();

	if(p->byChanel > 3)
		return;
	p->wMSF[p->byChanel] = wMSF;
}

BOOL Is97RuleDriv(void)
{
    switch(GetMetDrv())
	{
	case 10:	return TRUE;
#if(MUSER == MAR_JIANG_SU)
    case 24:
	case 25:	return TRUE;
#endif
	default:	return FALSE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Hour2Times
//	函数功能 : 给定昨日小时数
//	处理过程 : 转换成其相对于当前为上几次整冻结
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年3月19日
//	返 回 值 : BYTE
//	参数说明 : BYTE byYestHour
///////////////////////////////////////////////////////////////
BYTE Hour2Times(BYTE byYestHour)
{
	return (gSysTime.Hour+1+(24-byYestHour));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SpecDeal
//	函数功能 : 对类型标识进行特殊处理
//	处理过程 : 
//	备    注 : 针对整点冻结等特殊类型
//	作    者 : Administrator
//	时    间 : 2012年3月19日
//	返 回 值 : DWORD
//	参数说明 : dwDI
///////////////////////////////////////////////////////////////
DWORD SpecDeal(dwDI)
{
TRouter *p=(TRouter *)GethApp();
DWORD dwDI2;
TMP *pMP=pGetMP(GetMP());
BYTE byYestHour = LLBYTE(pMP->Cfg.Met.tMeterWork.dwVirAddr);

	if((dwDI&0xFFFFFFF0)==0x0000E860)	//小时冻结
	{
		dwDI2 = 0xE860 | (byYestHour/6);
		return dwDI2;
	}
	if(dwDI==0x0504FF01)				//小时冻结
	{
		dwDI2 = (dwDI&0xFFFFFF00) | Hour2Times(byYestHour);
		return dwDI2;
	}
	if((dwDI==0x13010001) || (dwDI==0x13010002)) //A相断相次数/A相断相累计时间
	{
		p->dwDxDataFlag[p->byChanel%4] = 0;
	}
	return dwDI;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : OffInCtrl
//	函数功能 : 根据F33设置的运行控制字判断当前任务是否被关闭
//	处理过程 : 
//	备    注 : 电表状态字、购用电信息等
//	作    者 : 赵红军
//	时    间 : 2012年8月18日
//	返 回 值 : BOOL
//	参数说明 : WORD wMSF
///////////////////////////////////////////////////////////////
BOOL OffInCtrl(WORD wMSF)
{
#if 0  //.......	
#if(MD_GB2008)	
TSysCfg *pCfg=&gSysCfg;

	//电表状态字
	if(wMSF==MSF_METSTS && (pCfg->wCBRunFlag&BIT5)==0)
		return TRUE;
#if(MUSER==MAR_BEI_JING)
	//购用电信息
	if((wMSF==MSF_LEFTMONEY||wMSF==MSF_OVERMONEY) && (pCfg->wCBRunFlag&BIT7)==0)
		return TRUE;
#endif
#endif
#endif
	return FALSE;
}

DWORD GetSendDataDI(void)
{
WORD wNo,wMPNo;
TRouterInfo *pRInfo=GetRouterInfo();
#if(MUSER==MAR_AN_HUI)
TRouter *p=(TRouter *)GethApp();
TSysData *pSysData=gpSysData;
DWORD dwRound=0;
#endif

	wMPNo = GetMP();
	for(wNo=0;wNo<ArraySize(DICfg);wNo++)
	{
		if(OffInCtrl(DICfg[wNo].wMSF))
			continue;
		//0点附近防护
		if((gSysTime.Hour==0)&&(gSysTime.Min<5))
		{
			if((DICfg[wNo].wMSF==MSF_DAP)||(DICfg[wNo].wMSF==MSF_DAR))
				continue;
		}		
		if(GetSFlag(DICfg[wNo].wMSF,0))
		{
			if(Is97RuleDriv())
			{
				if(NULLP == DICfg[wNo].w97DI)
					continue;
				if(pRInfo->byWork == 0)
					pRInfo->byWork = 1;
				SaveCurrentMSF(DICfg[wNo].wMSF);
				return SpecDeal(DICfg[wNo].w97DI);
			}
			else
			{
				if(NULLP == DICfg[wNo].dw07DI)
					continue;				
				if(pRInfo->byWork == 0)
					pRInfo->byWork = 1;
				SaveCurrentMSF(DICfg[wNo].wMSF);
				return SpecDeal(DICfg[wNo].dw07DI);
			}
		}
	}	
#if(FUNC_METEREVENT)  //事件循环抄 zhj 2014.8.20
	if(gSysCfgEx.dwBitConsole&BIT1)
	{
		if(DB_GetEventClass(wMPNo,1)
			||DB_GetEventClass(wMPNo,2)
			||DB_GetEventClass(wMPNo,3))
			SetSFlag(MSF_STS_ZDSB,0);
	}
#endif
	return NULLP;
}

BOOL GetAssignDataDI(WORD wMSF, DWORD *pData)
{
WORD wNo;
TRouterInfo *pRInfo=GetRouterInfo();

    for(wNo=0;wNo<ArraySize(DICfg);wNo++)
	{
		if(wMSF == DICfg[wNo].wMSF)
			break;
	}
	if(wNo>=ArraySize(DICfg))
		return FALSE;

    *pData = NULLP;
	if(GetSFlag(DICfg[wNo].wMSF,0))
	{
		if(Is97RuleDriv())
		{
			if(NULLP == DICfg[wNo].w97DI)
				return FALSE;
			pRInfo->byWork = 0xFF;
			SaveCurrentMSF(DICfg[wNo].wMSF);
			*pData = SpecDeal(DICfg[wNo].w97DI);
		}
		else
		{
			if(NULLP == DICfg[wNo].dw07DI)
				return FALSE;
			pRInfo->byWork = 0xFF;
			SaveCurrentMSF(DICfg[wNo].wMSF);
			*pData = SpecDeal(DICfg[wNo].dw07DI);
		}
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DI2MSF
//	函数功能 : 根据驱动类型及DI 往回追索标识号
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2014年11月27日
//	返 回 值 : WORD
//	参数说明 : BYTE byDrvType,0-97规约 1-07规约
//				DWORD dwDI
///////////////////////////////////////////////////////////////
WORD DI2MSF(BYTE byDrvType,DWORD dwDI)
{
WORD wNo;

	if(byDrvType)
	{//07规约
		//补召历史日冻结使用和上一日日冻结相同的标识
		if((DWORD)(dwDI&0xFFFF0000) == 0x05060000)
			dwDI	= (dwDI&0xFFFFFF00)+1;
		for(wNo=0;wNo<ArraySize(DICfg);wNo++)
		{
			if(DICfg[wNo].dw07DI == dwDI)
				return DICfg[wNo].wMSF;
		}
	}
	else
	{//97规约
		for(wNo=0;wNo<ArraySize(DICfg);wNo++)
		{
			if(DICfg[wNo].w97DI == (WORD)(dwDI))
				return DICfg[wNo].wMSF;
		}
	}
	return 0xFFFF;
}

void Rec_Date(BYTE *pData, BYTE byLen)
{
TRouter *p=(TRouter *)GethApp();

	if(p->byChanel>3)
		return;
	p->Time[p->byChanel].wYear	= 2000+Bcd2Bin((BYTE)(pData[3]-0x33));
	p->Time[p->byChanel].Mon	= Bcd2Bin((BYTE)(pData[2]-0x33));
	p->Time[p->byChanel].Day	= Bcd2Bin((BYTE)(pData[1]-0x33));
	SetSFlag(MSF_TIME,0);
}

void Rec_Time(BYTE *pData, BYTE byLen)
{
TRouter *p=(TRouter *)GethApp();
DWORD dwTmp;
#if(MUSER == MAR_ZHE_JIANG)	
DWORD dwTmp2=indw(MREG_Y2KSECS);
TSysCfgEx *pSysCfgEx=&gSysCfgEx;
#endif

	if(p->byChanel>3)
		return;
	p->Time[p->byChanel].Hour	= Bcd2Bin((BYTE)(pData[2]-0x33));
	p->Time[p->byChanel].Min	= Bcd2Bin((BYTE)(pData[1]-0x33));
	p->Time[p->byChanel].Sec	= Bcd2Bin((BYTE)(pData[0]-0x33));
	if(!TimeIsValid(&p->Time[p->byChanel]))
		return;
	dwTmp	= Time2Sec(&p->Time[p->byChanel]);
	WriteOther(6,dwTmp);
#if(MUSER == MAR_ZHE_JIANG)	
	if(pSysCfgEx->JQDSCfg.byRTCLmt[1] >= 1) //电科院测试时设置阈值为2秒
	{//防止对时参数错误
		if(dwTmp2 > dwTmp)
			dwTmp2 -= dwTmp;
		else
			dwTmp2 = dwTmp-dwTmp2;
		if(dwTmp2 >= pSysCfgEx->JQDSCfg.byRTCLmt[1]) 		
			AddZBTimeErrMP(GetMP(),dwTmp2);
	}
#endif	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TmpSaveXL
//	函数功能 : 97三相表临时存储需量值
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年2月18日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,	DWORD dwXLVal
///////////////////////////////////////////////////////////////
void TmpSaveXL(DWORD dwNo,DWORD dwXLVal)
{
TMPSData *p=gMPSData;
TVipMPCIXL2 *pVipMPCIXL2;
WORD wNo;
BYTE byTNo=0;

	wNo	= MP2VipDev(GetMP());
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		if(dwNo>=MAX_VIPXL_NUM)
		    return;
        byTNo		= (BYTE)dwNo/5;
		pVipMPCIXL2	= &p->mpVipMetData1[wNo].RVipMPCIXL;
		pVipMPCIXL2->XL[dwNo].dwValue	= dwXLVal;
		pVipMPCIXL2->dwXLValidFlag		|= (1<<dwNo);
		pVipMPCIXL2->dwXLFreshTime[byTNo]= indw(MREG_Y2KSECS);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TmpSaveMXL
//	函数功能 : 97三相表临时存储月需量值
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年2月25日
//	返 回 值 : void
//	参数说明 : DWORD dwNo,	DWORD dwXLVal
///////////////////////////////////////////////////////////////
void TmpSaveMXL(DWORD dwNo,DWORD dwXLVal)
{
TMPSData *p=gMPSData;
TVipMPCIXL2 *pVipMPCIXL2;
WORD wNo;
BYTE byTNo=0;

	wNo	= MP2VipDev(GetMP());
	if(wNo < MAX_ZBMULTIMETER_NUM)
	{
		if(dwNo>=MAX_VIPXL_NUM)
		    return;
        byTNo	= (BYTE)dwNo/5;
		pVipMPCIXL2	= &p->mpVipMetData1[wNo].MonVipMPCIXL;
		pVipMPCIXL2->XL[dwNo].dwValue	= dwXLVal;
		pVipMPCIXL2->dwXLValidFlag		|= (1<<dwNo);
		pVipMPCIXL2->dwXLFreshTime[byTNo]= indw(MREG_Y2KSECS);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_XLTime
//	函数功能 : 97三相表存储需量时间
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年2月18日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf,
//				 BYTE byLen,
//				WORD wNo
///////////////////////////////////////////////////////////////
void Rec_XLTime(BYTE *pBuf, BYTE byLen,WORD wNo)
{
BYTE byDataNum = (BYTE)(byLen/4);
BYTE byNo;
DWORD dwTmp;
TXL XL;

	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{//保存需量		
		if(!mpReadXL(GetMP(),byNo+wNo,&XL))
			continue;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[2]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		dwTmp	= MDW(XL.Time.Mon,XL.Time.Day,XL.Time.Hour,XL.Time.Min);
		XL.Time.wYear	= 2000;
		if(dwTmp == 0)
		{
			XL.Time.Mon = 1;
			XL.Time.Day = 1;
		}
		WriteXL((DWORD)(byNo+wNo),&XL);
		//指向下一数据块
		pBuf += 4;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_XLTime
//	函数功能 : 97三相表存储月需量时间
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年2月25日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf,
//				 BYTE byLen,
//				WORD wNo
///////////////////////////////////////////////////////////////
void Rec_MXLTime(BYTE *pBuf, BYTE byLen,WORD wNo)
{
BYTE byDataNum = (BYTE)(byLen/4);
BYTE byNo;
DWORD dwTmp;
TXL XL;

	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
		//保存需量
		if(!mpReadMonXL(GetMP(),byNo+wNo,&XL))
			continue;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[2]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		dwTmp	= MDW(XL.Time.Mon,XL.Time.Day,XL.Time.Hour,XL.Time.Min);
		XL.Time.wYear	= 2000;
		if(dwTmp == 0)
		{
			XL.Time.Mon = 1;
			XL.Time.Day = 1;
		}
		WriteMonXL((DWORD)(byNo+wNo),&XL);
		//指向下一数据块
		pBuf += 4;
	}
}

void Rec_XL(BYTE *pBuf, BYTE byLen,WORD wNo)
{
BYTE byNo,byDataNum=byLen/8;
TXL XL;
	
	if(Is97RuleDriv()) 
	{//97
		byDataNum = byLen/3;
		for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
		{
			XL.dwValue = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
			XL.dwValue = DWBcd2Bin(XL.dwValue);
			TmpSaveXL(byNo+wNo,XL.dwValue);
			pBuf += 3;
		}
		return;
	}
	//07
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
        XL.Time.wYear= Bcd2Bin((BYTE)(pBuf[7]-0x33))+2000;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[6]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[5]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[4]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		XL.dwValue=DWBcd2Bin(MDW(0,(BYTE)((pBuf[2]-0x33)),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
		
		WriteXL((byNo+wNo),&XL);	
		//指向下一数据块
		pBuf += 8;
	}
}

void Rec_Pre(BYTE *pData, BYTE byLen,WORD wNo)
{
DWORD dwDD;
	
    if(wNo == 3)
	{
		dwDD = MW((BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		if(dwDD == 0xFFFF) //无效数据
			return;
		dwDD = WBcd2Bin((WORD)(dwDD));
		WritePre(wNo,dwDD);
		return;
	}
	//将BCD转化为二进制
	dwDD = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
	if(dwDD == 0xFFFFFFFF) //无效数据
		return;
	dwDD = DWBcd2Bin(dwDD)*10;
	//保存电度
	WritePre(wNo,dwDD);
}

void Rec_VCV(BYTE *pData, BYTE byLen,WORD wNo)
{
BYTE byNo,byDataNum=byLen/2;
WORD wVCV;

	for(byNo=0;(byNo<byDataNum)&&(byNo<3);byNo++)
	{		
		if(((BYTE)(pData[1]-0x33)==0xFF)
			&& ((BYTE)(pData[0]-0x33)==0xFF))
		{//无效数据
			pData += 2;
			continue;
		}
		//将BCD转化为二进制
		wVCV = MW((BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		wVCV = WBcd2Bin(wVCV)*10;
		if(Is97RuleDriv()) //97规约
			wVCV *= 10;
		//保存电压
		WriteYC(byNo+wNo,wVCV);
		//指向下一数据块
		pData += 2;
	}
}

void Rec_VCI(BYTE *pData, BYTE byLen,WORD wNo)
{
BYTE byNo,byDataNum=byLen/3;
DWORD dwVCI;
	
	//97规约
	if(Is97RuleDriv()) 
	{
		dwVCI	= MW((BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		dwVCI	= WBcd2Bin((WORD)dwVCI);
		WriteYC(wNo,dwVCI);
		return;
	}
	//07规约
	for(byNo=0;(byNo<byDataNum)&&(byNo<3);byNo++)
	{		
		if(((BYTE)(pData[2]-0x33)==0xFF)
			&& ((BYTE)(pData[1]-0x33)==0xFF)
			&& ((BYTE)(pData[0]-0x33)==0xFF))
		{//无效数据
			pData += 3;
			continue;
		}
		//将BCD转化为二进制
		dwVCI	= MDW(0,(BYTE)((pData[2]-0x33)&0x7f),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		dwVCI	= DWBcd2Bin(dwVCI);
		if(((BYTE)(pData[2]-0x33)&0x80) == 0x80)		//取符号保存电流
			WriteYC(byNo+wNo,(long)(0-dwVCI));
		else
			WriteYC(byNo+wNo,dwVCI);
		//指向下一数据块
		pData += 3;
	}
}

void Rec_PA(BYTE *pData, BYTE byLen,WORD wNo)
{
DWORD dwData;
BYTE byNo,byDataNum=byLen/3;
	
	if(Is97RuleDriv())
	{//97规约
		if(wNo>=10 && wNo<=13)
		{
			dwData	= MW((BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
			dwData	= DWBcd2Bin(dwData)*100;
		}
		else
		{
			dwData	= MDW(0,(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
			dwData	= DWBcd2Bin(dwData);
		}
		WriteYC(wNo,dwData);
		return;
	}
	//07规约
	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{
		//无效数据
		if(((BYTE)(pData[2]-0x33) == 0xFF) 
			&& ((BYTE)(pData[1]-0x33)==0xFF)
			&& ((BYTE)(pData[0]-0x33)==0xFF))
		{
			pData += 3;
			continue;
		}
		//将BCD转化为二进制
		dwData		= MDW(0,(BYTE)((pData[2]-0x33)&0x7f),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		dwData		= DWBcd2Bin(dwData);
		//保存有功功率
		if(((BYTE)(pData[2]-0x33)&0x80) == 0x80)		//取符号
			WriteYC(byNo+wNo,(long)(0-dwData));
		else
			WriteYC(byNo+wNo,dwData);
		//指向下一数据块
		pData += 3;
	}
}

void Rec_PE(BYTE *pData, BYTE byLen,WORD wNo)
{
WORD wPEVal;
BYTE byNo,byDataNum=byLen/2;

	if((wNo == 14)&&(byDataNum > 1))
		ClearSFlag(MSF_PE0,0);
	for(byNo=0;(byNo<byDataNum)&&(byNo<4);byNo++)
	{		
		if(((BYTE)(pData[1]-0x33) == 0xFF) 
			&& ((BYTE)(pData[0]-0x33)==0xFF))
		{//无效数据
			pData += 2;
			continue;
		}
		//将BCD转化为二进制
		wPEVal = MW((BYTE)((pData[1]-0x33)&0x7f),(BYTE)(pData[0]-0x33));
		wPEVal = WBcd2Bin(wPEVal)*10;
		//保存功率因素
		if(((BYTE)(pData[1]-0x33)&0x80) == 0x80)		//取符号
			WriteYC(byNo+wNo,(long)(0-wPEVal));
		else
			WriteYC(byNo+wNo,wPEVal);
		//指向下一数据块
		pData += 2;
	}
}

void Rec_DD(BYTE *pData, BYTE byLen,WORD wNo)
{
BYTE byNo,byDataNum=byLen/4;
DWORD dwDD,dwNo;
WORD wDrvID = GetMetDrv();
WORD wMPNo=GetMP();
TMP *pMP=pGetMP(wMPNo);
DWORD Para[6];
	
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
		if((pData[3]==0x32)
			&&(pData[2]==0x32)
			&&(pData[1]==0x32)
			&&(pData[0]==0x32))
		{//无效数据0xFFFFFFFF
			pData += 4;
			continue;
		}
		//将BCD转化为二进制
		dwDD = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		dwDD = DWBcd2Bin(dwDD)*10;
		//保存电度
#if(MUSER == MAR_JIANG_SU)
		if(wDrvID == 24 )
        {//规约11
			if((wNo%5) == 0)//块抄或者只抄总
			{
				switch(byNo)
				{
				case 1://峰平谷尖
				case 2:
				case 3:dwNo = wNo+byNo+1;break;
				case 4:dwNo = wNo+byNo-3;break;
				case 0:dwNo = wNo+byNo;break;
				}
			}
			else
			{
				switch(wNo%5)
				{
				case 1://峰平谷尖
				case 2:
				case 3:dwNo = wNo+1;break;
				case 4:dwNo = wNo-3;break;
				}
			}
		}
		else if((wDrvID == 10) && (byDataNum == 3) )
		{//总、峰、谷
			switch(byNo)
			{
			case 1:dwNo = wNo+byNo+1;break;
			case 2:dwNo = wNo+byNo+2;break;
			case 0:dwNo = wNo+byNo;break;
			}          
		}
		else if(wDrvID == 25)
		{//12号规约 只支持单抄
			switch(wNo%5)
			{
			case 1:dwNo = wNo+1;break;
			case 2:dwNo = wNo+2;break;
			case 0:dwNo = wNo;break;
			}
		}
		else if((wDrvID == 10) && (byDataNum == 4))
		{//江苏03年单相表总、峰、平、谷
			switch(byNo)
			{
			case 1:
			case 2:
			case 3:dwNo = wNo+byNo+1;;break;
			case 0:dwNo = wNo+byNo;break;
			}          
		}
		else
#endif
		    dwNo = byNo+wNo;
		WriteDD(dwNo,dwDD);
		if(pMP)
		{
			if(dwNo == 0) //最近一次抄表成功时正向有功示值
				pMP->Cfg.Met.tMeterWork.dwLastDD[0] = dwDD;
			if(dwNo == 10) //最近一次抄表成功时正向无功示值
				pMP->Cfg.Met.tMeterWork.dwLastDD[1] = dwDD;
			if(pMP->Cfg.Met.tMeterWork.wFailDays >= 3)
			{//补抄失败恢复事件
#if(MD_GB2008)
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= wMPNo;
				Para[2]	= pMP->Cfg.Met.tMeterWork.dwSuccTime;
				Para[3]	= pMP->Cfg.Met.tMeterWork.dwLastDD[0];
				Para[4]	= pMP->Cfg.Met.tMeterWork.dwLastDD[1];
				WriteEvent(39,OFF,Para,5);
#endif
			}
			pMP->Cfg.Met.tMeterWork.wFailDays = 0; //最近连续失败天数
		}
		//指向下一数据块
		pData += 4;
	}
}

void Rec_DayDDTm(BYTE *pData, BYTE byLen)
{//68 01 00 00 00 00 00 68 91 09 34 33 39 38 33 33 4A 3B 45 73 16
TTime Time,Time2;
DWORD dwTime,dwTime2;
BYTE byDays;

	memset(&Time,0,sizeof(TTime));
	Time.Min  = Bcd2Bin((BYTE)(pData[0]-0x33));
	Time.Hour = Bcd2Bin((BYTE)(pData[1]-0x33));
	Time.Day  = Bcd2Bin((BYTE)(pData[2]-0x33));
	Time.Mon  = Bcd2Bin((BYTE)(pData[3]-0x33));
	Time.wYear= Bcd2Bin((BYTE)(pData[4]-0x33))+2000;	
	//.if(!TimeIsValid(&Time) || (byLen != 5))
	if(byLen != 5)
	{
		ClearSFlag(MSF_DAP,0);
		ClearSFlag(MSF_DAR,0);
		ClearSFlag(MSF_DRP,0);
		ClearSFlag(MSF_DRR,0);
		ClearSFlag(MSF_DR1,0);
		ClearSFlag(MSF_DR2,0);
		ClearSFlag(MSF_DR3,0);
		ClearSFlag(MSF_DR4,0);
		ClearSFlag(MSF_DXLAP,0);
		ClearSFlag(MSF_DXLAR,0);
		ClearSFlag(MSF_DXLRP,0);
		ClearSFlag(MSF_DXLRR,0);		
		SetRxFrzFlag(GetMP());			
		return;
	}
	dwTime2	= Time2Sec(&Time)/60;
	dwTime2	= ((dwTime2+1439)/1440)*1440*60;
	//时间相同则补抄
	byDays	= mpGetBCFrzDays(PORT_ZB)-1;
	dwTime	= (indw(MREG_Y2KSECS)/86400)*86400-byDays*86400;
	Sec2Time(dwTime,&Time2);
	//.if(dwTime != dwTime2)
	if((dwTime != dwTime2)
//山东、浙江、北京用户要求日冻结时间必须和终端一致
#if(MUSER != MAR_ZHE_JIANG) && (MUSER != MAR_SHAN_DONG) && (MUSER  != MAR_BEI_JING)
		&&(gSysTime.Hour < 1)
#endif
		)
	{
		ClearSFlag(MSF_DAP,0);
		ClearSFlag(MSF_DAR,0);
		ClearSFlag(MSF_DRP,0);
		ClearSFlag(MSF_DRR,0);
		ClearSFlag(MSF_DR1,0);
		ClearSFlag(MSF_DR2,0);
		ClearSFlag(MSF_DR3,0);
		ClearSFlag(MSF_DR4,0);
		ClearSFlag(MSF_DXLAP,0);
		ClearSFlag(MSF_DXLAR,0);
		ClearSFlag(MSF_DXLRP,0);
		ClearSFlag(MSF_DXLRR,0);	
		if(byDays)
			SetRxFrzFlag(GetMP());			
        return;	
	}	
	if((byDays == 0)&&(gSysTime.Day == 1))
	{//抄收月冻结数据
		if(IsCfgMPMonFrz(GetMP(),0))
			ZBSetMPSFlag(GetMP(),BIT4);
	}
}

void Rec_DayDD(BYTE *pData, BYTE byLen,WORD wNo)
{
TRouter *p=(TRouter *)GethApp();
BYTE byNo,byDataNum=byLen/4;
DWORD dwDD;
	
#if(MUSER == MAR_HU_NAN)	
	if(Is97RuleDriv()) 
	{//97
		byDataNum = (byLen-2)/4;
		for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
		{
			dwDD = DWBcd2Bin(MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33)))*10;
			WriteDayDD(1,byNo+wNo,dwDD);
			pData += 4;
		}
		return;
	}
#endif	
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{//07 无效数据0xFFFFFFFF		
		if((pData[3] == 0x32) && (pData[2] == 0x32) &&(pData[1] == 0x32) &&(pData[0] == 0x32))
		{
			pData += 4;
			continue;
		}
		//将BCD转化为二进制
		dwDD = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		dwDD = DWBcd2Bin(dwDD)*10;
		//保存电度
		WriteDayDD((BYTE)(p->dwRxDI&0xFF),byNo+wNo,dwDD);
		//指向下一数据块
		pData += 4;
	}
}

void Rec_MonDD(BYTE *pData, BYTE byLen,WORD wNo)
{
BYTE byNo,byDataNum=byLen/4;
DWORD dwDD;
	
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
		//无效数据0xFFFFFFFF
		if(pData[3]==0x32 && pData[2]==0x32 &&pData[1]==0x32 &&pData[0]==0x32)
		{
			pData += 4;
			continue;
		}
		//将BCD转化为二进制
		dwDD = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		dwDD = DWBcd2Bin(dwDD)*10;
		//保存电度
		WriteMonDD(byNo+wNo,dwDD);
		//指向下一数据块
		pData += 4;
	}
}

void Rec_DayXL(BYTE *pBuf, BYTE byLen,WORD wNo)
{//只召唤上日冻结
BYTE byNo,byDataNum=byLen/8;
TXL XL;
	
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{
        XL.Time.wYear= Bcd2Bin((BYTE)(pBuf[7]-0x33))+2000;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[6]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[5]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[4]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		XL.dwValue=DWBcd2Bin(MDW(0,(BYTE)((pBuf[2]-0x33)),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
		
		WriteDayXL((byNo+wNo),&XL);	
		//指向下一数据块
		pBuf += 8;
	}
}

void Rec_MonXL(BYTE *pBuf, BYTE byLen,WORD wNo)
{
BYTE byNo,byDataNum=byLen/8;
TXL XL;
	
	if(Is97RuleDriv()) 
	{//97
		byDataNum = byLen/3;
		for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
		{
			XL.dwValue = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
			XL.dwValue = DWBcd2Bin(XL.dwValue);
			TmpSaveMXL(byNo+wNo,XL.dwValue);
			pBuf += 3;
		}
		return;
	}	
	for(byNo=0;(byNo<byDataNum)&&(byNo<5);byNo++)
	{//07
        XL.Time.wYear= Bcd2Bin((BYTE)(pBuf[7]-0x33))+2000;
		XL.Time.Mon = Bcd2Bin((BYTE)(pBuf[6]-0x33));
		XL.Time.Day = Bcd2Bin((BYTE)(pBuf[5]-0x33));
		XL.Time.Hour= Bcd2Bin((BYTE)(pBuf[4]-0x33));
		XL.Time.Min = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		XL.Time.Sec = 0;
		XL.Time.wMSec = 0;
		XL.dwValue=DWBcd2Bin(MDW(0,(BYTE)((pBuf[2]-0x33)),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33)));
		
		WriteMonXL((byNo+wNo),&XL);	
		//指向下一数据块
		pBuf += 8;
	}
}

void Rx_MetStatus(BYTE *pData, BYTE byLen)
{
WORD wTmp;
BYTE byNo;

	//97
	if(byLen == 1)
	{
		WriteOther(4,(BYTE)(pData[0]-0x33));
		return;
	}
	//07
	ClearSFlag(MSF_METSTS3,0);
	ClearSFlag(MSF_METSTS4,0);
	ClearSFlag(MSF_METSTS5,0);
	ClearSFlag(MSF_METSTS6,0);
	for(byNo=0;byNo<7;byNo++)
	{
		wTmp = MW((BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
		WriteOther(10+byNo,wTmp);
		pData += 2;
	}
}

void Rx_MetStatus0(BYTE *pData, BYTE byLen,BYTE byNo)
{
WORD wTmp;
DWORD dwOldTmp;

	wTmp	= MW((BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
	WriteOther(10+byNo-1,wTmp);
}


void Rx_PwrOnOff(BYTE *pData, BYTE byLen,BOOL bOnOff)
{
TTime Time;

	Time.wMSec = 0;
	Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
	Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
	Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
	Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
	Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
	Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
	if(bOnOff) //合闸
	{
		WritePre(1,Time2Sec(&Time));
	}
	else //跳闸
	{
		WritePre(2,Time2Sec(&Time));
	}
}

void Rx_LastPrgm(BYTE *pData, BYTE byLen, BYTE byType)
{
TTime Time;
DWORD dwNum;

	if(byType == 0) //次数
	{
		dwNum = DWSub33(MDW(0x33,pData[2],pData[1],pData[0]));
		WriteOther(1,DWBcd2Bin(dwNum));
	}
	else //发生时间
	{
		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
		Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
		Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
		Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
		Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
		Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
		WriteOther(0,Time2Sec(&Time));
	}
}

void Rx_LastOpen(BYTE *pData, BYTE byLen, BYTE byType)
{
TTime Time,ETime;
DWORD dwNum,Array[17],Data[3],dwDD;
DWORD dwNSTime,dwNETime,dwOSTime,dwOETime;
BYTE byI,byLen2=0;

	if(byType == 0) //次数
	{
		dwNum = DWSub33(MDW(0x33,pData[2],pData[1],pData[0]));
 		SetSFlag(MSF_LAST_OPEN, 0);
		WritePre(8,DWBcd2Bin(dwNum));
	}
	else //发生时间
	{
		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		Time.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		Time.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		Time.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		Time.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		Time.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNSTime = Time2Sec(&Time); //本次记录的发生时间
        pData += 6;
		ETime.wMSec = 0;
		ETime.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		ETime.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		ETime.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		ETime.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		ETime.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		ETime.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNETime = Time2Sec(&ETime); //本次记录的结束时间
		pData += 6;
		//开盖前后正向有功总电能
		for(byI=0;byI<12;byI++)
		{
			dwDD = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
			if(dwDD == 0xFFFFFFFF)
				Array[byLen2] = 0xEEEEEEEE;
			else
				Array[byLen2] = 10*DWBcd2Bin(dwDD);
			pData += 4;
			byLen2++;
		}
		//判断事件
		ReadMetPrepaid(GetMP(),8,1,&dwNum);
		Data[0] = dwNum;
		Data[1] = dwNSTime;
		Data[2] = dwNETime;
		for(byI=0; byI<1; byI++)
		{
			if(ReadMetPrepaid(GetMP(),9,1,&dwOSTime)) //本次与上1次记录的发生时间不同
			{
				if((dwOSTime != dwNSTime) && (dwNSTime != 0))
				{
					WriteZBEvent(0,Data,Array);
					break;
				}
			}
#if(MUSER==MAR_AN_HUI)
			else
			{//第1次抄到就报
				if(dwNSTime != 0)
				{
					WriteZBEvent(0,Data,Array);
					break;
				}
			}
#endif
			if(ReadMetPrepaid(GetMP(),24,1,&dwOETime)) //本次与上1次记录的结束时间不同
			{
				if((dwOETime != dwNETime) && (dwNETime != 0))
				{
					WriteZBEvent(0,Data,Array);
					break;
				}
			}
		}
		//数据写库
		WritePre(9,dwNSTime);
		WritePre(24,dwNETime);
	}
}

void Rx_LastOpen2(BYTE *pData, BYTE byLen, BYTE byType)
{
TTime Time,ETime;
DWORD dwNum,Array[17],Data[3],dwDD;
DWORD dwNSTime,dwNETime,dwOSTime,dwOETime;
BYTE byI,byLen2=0;

	if(byType == 0) //次数
	{
		dwNum = DWSub33(MDW(0x33,pData[2],pData[1],pData[0]));
 		SetSFlag(MSF_LAST_OPEN2, 0);
		WritePre(25,DWBcd2Bin(dwNum));
	}
	else //发生时间
	{
		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		Time.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		Time.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		Time.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		Time.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		Time.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNSTime = Time2Sec(&Time); //本次记录的发生时间
        pData += 6;
		ETime.wMSec = 0;
		ETime.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		ETime.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		ETime.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		ETime.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		ETime.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		ETime.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNETime = Time2Sec(&ETime); //本次记录的结束时间
		pData += 6;
		//开盖前后正向有功总电能
		for(byI=0;byI<12;byI++)
		{
			dwDD = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
			if(dwDD == 0xFFFFFFFF)
				Array[byLen2] = 0xEEEEEEEE;
			else
				Array[byLen2] = 10*DWBcd2Bin(dwDD);
			pData += 4;
			byLen2++;
		}
		//判断事件
		ReadMetPrepaid(GetMP(),25,1,&dwNum);
		Data[0] = dwNum;
		Data[1] = dwNSTime;
		Data[2] = dwNETime;
		for(byI=0; byI<1; byI++)
		{
			if(ReadMetPrepaid(GetMP(),26,1,&dwOSTime)) //本次与上1次记录的发生时间不同
			{
				if((dwOSTime != dwNSTime) && (dwNSTime != 0))
				{
					WriteZBEvent(1,Data,Array);
					break;
				}
			}
#if(MUSER==MAR_AN_HUI)
			else
			{//第1次抄到就报
				if(dwNSTime != 0)
				{
					WriteZBEvent(1,Data,Array);
					break;
				}
			}
#endif
			if(ReadMetPrepaid(GetMP(),27,1,&dwOETime)) //本次与上1次记录的结束时间不同
			{
				if((dwOETime != dwNETime) && (dwNETime != 0))
				{
					WriteZBEvent(1,Data,Array);
					break;
				}
			}
		}
		//数据写库
		WritePre(26,dwNSTime);
		WritePre(27,dwNETime);
	}
}

void Rx_LastPwrLos(BYTE *pData, BYTE byLen, BYTE byType)
{
TTime Time,ETime;
DWORD dwNum;
DWORD dwNSTime,dwNETime;
TRouter *p=(TRouter *)GethApp();
#if(FUNC_POWERDWNCHK == YES)
DWORD dwOldNum;
#endif

	if(byType == 0) //次数
	{
		dwNum = DWBcd2Bin(DWSub33(MDW(0x33,pData[2],pData[1],pData[0])));
#if(FUNC_POWERDWNCHK == YES)
		if(ReadMPStopPower(GetMP(),1,&dwOldNum))
		{
			if(dwOldNum != dwNum)
			{
				DWORD Para[3];
				Para[0]	= indw(MREG_Y2KSECS);
				Para[1]	= GetMP();
				Para[2]	= BIT3;
				WriteEvent(13,ON,Para,3);
			}
		}
#elif(MUSER == MAR_AN_HUI)
		//生成电表事件
		if(ReadMetPrepaid(GetMP(),28,1,&dwOldNum))
		{
			if(dwOldNum != dwNum)
			{
				Data[0] = dwNum;
				WriteZBEvent(3,Data,NULLP);
			}
		}
		else if(dwNum != 0)
		{//第1次抄到就报
			Data[0] = dwNum;
			WriteZBEvent(3,Data,NULLP);
		}
		WritePre(28,dwNum);
#endif		
 		SetSFlag(MSF_LAST_PWRLOS, 0);
		p->dwTDRecord[0] = dwNum;
	}
	else //发生时间
	{

		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		Time.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		Time.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		Time.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		Time.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		Time.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNSTime = Time2Sec(&Time); //本次记录的发生时间
        pData += 6;
		ETime.wMSec = 0;
		ETime.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		ETime.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		ETime.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		ETime.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		ETime.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		ETime.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNETime = Time2Sec(&ETime); //本次记录的结束时间
		pData += 6;
#if(FUNC_POWERDWNCHK == YES)
		p->dwTDRecord[1] = dwNSTime;
		p->dwTDRecord[2] = dwNETime;
		//数据写库
		if(dwNSTime>0 && dwNETime>0) //2014.07.18 wbw 载波部分增加停电时间为0的保护,不写盘按未抄到处理
			WriteStopPower(p->dwTDRecord);
#elif(MUSER == MAR_AN_HUI)
		//判断事件
		ReadMetPrepaid(GetMP(),28,1,&dwNum);
		Data[0] = dwNum;
		Data[1] = dwNSTime;
		Data[2] = dwNETime;
		if(ReadMetPrepaid(GetMP(),29,1,&dwOSTime)) //本次与上1次记录的发生时间不同
		{
			if((dwOSTime != dwNSTime) && (dwNSTime != 0))
			{
				WriteZBEvent(2,Data,NULLP);
			}
			else if(ReadMetPrepaid(GetMP(),30,1,&dwOETime)) //本次与上1次记录的结束时间不同
			{
				if((dwOETime != dwNETime) && (dwNETime != 0))
				{
					WriteZBEvent(2,Data,NULLP);
				}
			}
		}
		else if(dwNSTime != 0)
		{//第1次抄到就报
			WriteZBEvent(2,Data,NULLP);
		}		
		//数据写库
		WritePre(29,dwNSTime);
		WritePre(30,dwNETime);
#endif
	}
}

void Rx_LastClock(BYTE *pData, BYTE byLen, BYTE byType)
{
TTime Time;
DWORD dwNum;

	if(byType == 0) //次数
	{
		dwNum = DWSub33(MDW(0x33,pData[2],pData[1],pData[0]));
		WriteOther(22,DWBcd2Bin(dwNum));
	}
	else //发生时间
	{
		pData += 4; //跳过操作者代码
		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
		Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
		Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
		Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
		Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
		Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
		WriteOther(21,Time2Sec(&Time));
	}
}

void Rx_LastSegPrgm(BYTE *pData, BYTE byLen, BYTE byType)
{
TTime Time;
DWORD dwNum;

	if(byType == 0) //次数
	{
		dwNum = DWSub33(MDW(0x33,pData[2],pData[1],pData[0]));
		WritePre(10,DWBcd2Bin(dwNum));
	}
	else //发生时间
	{
		Time.wMSec = 0;
		Time.Sec  = Bcd2Bin((BYTE)(pData[0]-0x33));
		Time.Min  = Bcd2Bin((BYTE)(pData[1]-0x33));
		Time.Hour = Bcd2Bin((BYTE)(pData[2]-0x33));
		Time.Day  = Bcd2Bin((BYTE)(pData[3]-0x33));
		Time.Mon  = Bcd2Bin((BYTE)(pData[4]-0x33));
		Time.wYear= Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000;
		WritePre(11,Time2Sec(&Time));
	}
}

void Rec_BATTime(BYTE *pData, BYTE byLen)
{
DWORD dwTime;

	dwTime = MDW((BYTE)(pData[3]-0x33),(BYTE)(pData[2]-0x33),(BYTE)(pData[1]-0x33),(BYTE)(pData[0]-0x33));
	dwTime = DWBcd2Bin(dwTime);
	WriteOther(7,dwTime);
}

void Rec_DX_Cnt(BYTE *pBuf, BYTE byLen,WORD wNo)
{
DWORD dwVal,dwData[3];
TRouter *p=(TRouter *)GethApp();

	if(Is97RuleDriv()) //97
	{
		dwVal = MW((BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	}
	else //07
	{
		dwVal = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		p->dwDxDataFlag[p->byChanel%4] |= (1<<wNo);
	}
	dwVal = DWBcd2Bin(dwVal);
	WriteDX(wNo,dwVal);
	//计算总
	if((p->dwDxDataFlag[p->byChanel%4]&0x0E) == 0x0E)
	{
		p->dwDxDataFlag[p->byChanel%4] = 0;
		if(0x07 == ReadMPDx(GetMP(),1,0x07,dwData))
			WriteDX(0,dwData[0]+dwData[1]+dwData[2]);
	}
}

void Rec_DX_Time(BYTE *pBuf, BYTE byLen,WORD wNo)
{
DWORD dwVal,dwData[3];
TRouter *p=(TRouter *)GethApp();

	dwVal = MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwVal = DWBcd2Bin(dwVal);
	WriteDX(wNo+4,dwVal);
	if(!Is97RuleDriv()) //07
		p->dwDxDataFlag[p->byChanel%4] |= (1<<wNo);
	//计算总
	if((p->dwDxDataFlag[p->byChanel%4]&0x0E) == 0x0E)
	{
		p->dwDxDataFlag[p->byChanel%4] = 0;
		if(0x07 == ReadMPDx(GetMP(),5,0x07,dwData))
			WriteDX(4,dwData[0]+dwData[1]+dwData[2]);
	}
}

#if(FUN_CURVEFRZ_MET)
//负荷记录
void Rec_Load_Profile(BYTE *pBuf, BYTE byRLen)
{
TRouter *p=(TRouter *)GethApp();
WORD wDevNo,wSFlag,wMPNo=GetMP();
DWORD dwOffset;
DWORD dwValue[26]={0};
BYTE byLen=0;
TTime Time={0};
TMP *pMP=pGetMP(GetMP());
/*68 02 00 00 00 00 00 68 b1 6b [34 33 33 39] 
[d3 d3] //起始码
[95]	//字节数
[63 44 58 43 47] //存储时间
[83 56 36 33 35 33 33 33 33 33 33 33 33 33 33 35 83]   dd  [33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33]  dd  33 43 33 43 33 43 33 43 dd 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 dd 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 33 dd 33 33 33 33 33 33 dd 65 18 8f 16 
*/

	CHECKPTR0(pMP);
	if((pMP->Cfg.Met.byUserType&0xF0) == 0x60)
		wDevNo	= MP2PubDev(wMPNo)+20;				
	else
		wDevNo	= MP2VipDev(wMPNo);
	if(wDevNo < (20+MAX_MULTIMETER_NUM))
	{//重点用户
		if(gpSysData->abyHour[wDevNo] < 23)
		{
			gpSysData->abyHour[wDevNo]++;			
		}
		else
			ClearSFlag(MSF_LOAD_PROFILE,0);
	}
	else	ClearSFlag(MSF_LOAD_PROFILE,0);

	Sub33(pBuf,byRLen);
	wSFlag = MW(pBuf[byLen+1],pBuf[byLen]);
	if(wSFlag != 0xA0A0) //本数据块不正确
		return;
	byLen += 2;  //指向字节数
	if(pBuf[byLen] < 14)
		return;
	byLen ++;	//指向存储时间
	Time.Min	= Bcd2Bin(pBuf[byLen]);
	Time.Hour	= Bcd2Bin(pBuf[byLen+1]);
	Time.Day	= Bcd2Bin(pBuf[byLen+2]);
	Time.Mon	= Bcd2Bin(pBuf[byLen+3]);
	Time.wYear	= Bcd2Bin(pBuf[byLen+4])+2000;
	byLen += 5;  //指向第1类
	if(byRLen < byLen)
		return;
	dwOffset = SearchHead1(&pBuf[byLen],(BYTE)(byRLen-byLen),0,0xAA);
	if((dwOffset!=0) && (dwOffset!=17))
		return;
	if(dwOffset)
	{//三相电压、电流、频率
		dwValue[0] = WBcd2Bin(MW(pBuf[byLen+1],pBuf[byLen]))*10;
		dwValue[1] = WBcd2Bin(MW(pBuf[byLen+3],pBuf[byLen+2]))*10;
		dwValue[2] = WBcd2Bin(MW(pBuf[byLen+5],pBuf[byLen+4]))*10;
		byLen += 6;
		dwValue[3] = DWBcd2Bin(MDW(0,pBuf[byLen+2],pBuf[byLen+1],pBuf[byLen]));
		dwValue[4] = DWBcd2Bin(MDW(0,pBuf[byLen+5],pBuf[byLen+4],pBuf[byLen+3]));
		dwValue[5] = DWBcd2Bin(MDW(0,pBuf[byLen+8],pBuf[byLen+7],pBuf[byLen+6]));
		byLen += 9;
		byLen += 2; //跳过频率
	}
	byLen ++;	//跳过AA 指向第2类
	if(byRLen < byLen)
		return;
	dwOffset = SearchHead1(&pBuf[byLen],(BYTE)(byRLen-byLen),0,0xAA);
	if((dwOffset!=0) && (dwOffset!=24))
		return;
	if(dwOffset)
	{//有功功率、无功功率
		dwValue[6] = DWBcd2Bin(MDW(0,pBuf[byLen+2],pBuf[byLen+1],pBuf[byLen]));
		dwValue[7] = DWBcd2Bin(MDW(0,pBuf[byLen+5],pBuf[byLen+4],pBuf[byLen+3]));
		dwValue[8] = DWBcd2Bin(MDW(0,pBuf[byLen+8],pBuf[byLen+7],pBuf[byLen+6]));
		dwValue[9] = DWBcd2Bin(MDW(0,pBuf[byLen+11],pBuf[byLen+10],pBuf[byLen+9]));
		byLen += 12;
		dwValue[10] = DWBcd2Bin(MDW(0,pBuf[byLen+2],pBuf[byLen+1],pBuf[byLen]));
		dwValue[11] = DWBcd2Bin(MDW(0,pBuf[byLen+5],pBuf[byLen+4],pBuf[byLen+3]));
		dwValue[12] = DWBcd2Bin(MDW(0,pBuf[byLen+8],pBuf[byLen+7],pBuf[byLen+6]));
		dwValue[13] = DWBcd2Bin(MDW(0,pBuf[byLen+11],pBuf[byLen+10],pBuf[byLen+9]));
		byLen += 12;
	}
	byLen ++;	//跳过AA 指向第3类
	if(byRLen < byLen)
		return;
	dwOffset = SearchHead1(&pBuf[byLen],(BYTE)(byRLen-byLen),0,0xAA);
	if((dwOffset!=0) && (dwOffset!=8))
		return;
	if(dwOffset)
	{//功率因数
		dwValue[14] = WBcd2Bin(MW(pBuf[byLen+1],pBuf[byLen]))*10;
		dwValue[15] = WBcd2Bin(MW(pBuf[byLen+3],pBuf[byLen+2]))*10;
		dwValue[16] = WBcd2Bin(MW(pBuf[byLen+5],pBuf[byLen+4]))*10;
		dwValue[17] = WBcd2Bin(MW(pBuf[byLen+7],pBuf[byLen+6]))*10;
		byLen += 8;
	}
	byLen ++;	//跳过AA 指向第4类
	if(byRLen < byLen)
		return;
	dwOffset = SearchHead1(&pBuf[byLen],(BYTE)(byRLen-byLen),0,0xAA);
	if((dwOffset!=0) && (dwOffset!=16))
		return;
	if(dwOffset)
	{//有无功总电能
		dwValue[18] = 10*DWBcd2Bin(MDW(pBuf[byLen+3],pBuf[byLen+2],pBuf[byLen+1],pBuf[byLen]));
		dwValue[19] = 10*DWBcd2Bin(MDW(pBuf[byLen+7],pBuf[byLen+6],pBuf[byLen+5],pBuf[byLen+4]));
		dwValue[20] = 10*DWBcd2Bin(MDW(pBuf[byLen+11],pBuf[byLen+10],pBuf[byLen+9],pBuf[byLen+8]));
		dwValue[21] = 10*DWBcd2Bin(MDW(pBuf[byLen+15],pBuf[byLen+14],pBuf[byLen+13],pBuf[byLen+12]));
		byLen += 8;
	}
	WriteHisLoadCurve(Time2Min(&Time),0x03FFFFF,dwValue);
}
#endif

void Rec_DX_STime(BYTE *pBuf, BYTE byLen,WORD wNo)
{
TTime Time;
DWORD dwVal,dwData[3];

	GetTime(&Time);
	if(Is97RuleDriv()) //97
	{
		Time.wMSec = 0;
		Time.Sec = 0;
		Time.Min = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		Time.Hour= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		Time.Day = Bcd2Bin((BYTE)(pBuf[2]-0x33));
		Time.Mon = Bcd2Bin((BYTE)(pBuf[3]-0x33));
	}
	else //07
	{
		Time.wMSec = 0;
		Time.Sec = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		Time.Min = Bcd2Bin((BYTE)(pBuf[1]-0x33));
		Time.Hour= Bcd2Bin((BYTE)(pBuf[2]-0x33));
		Time.Day = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		Time.Mon = Bcd2Bin((BYTE)(pBuf[4]-0x33));
		Time.wYear = Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000;
	}
	dwVal = Time2Sec(&Time);
	WriteDX(wNo+8,dwVal);
	//计算总
	if((!Is97RuleDriv()) && (wNo==3))
	{
		if(0x03 == ReadMPDx(GetMP(),9,0x03,dwData))
		{
			dwData[2] = min(dwData[0],dwData[1]);
			WriteDX(8,min(dwData[2],dwVal));
		}
	}
}

void Rec_DX_ETime(BYTE *pBuf, BYTE byLen,WORD wNo)
{
TTime Time;
DWORD dwVal,dwData[3];

	GetTime(&Time);
	if(Is97RuleDriv()) //97
	{
		Time.wMSec = 0;
		Time.Sec = 0;
		Time.Min = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		Time.Hour= Bcd2Bin((BYTE)(pBuf[1]-0x33));
		Time.Day = Bcd2Bin((BYTE)(pBuf[2]-0x33));
		Time.Mon = Bcd2Bin((BYTE)(pBuf[3]-0x33));
	}
	else //07
	{
		Time.wMSec = 0;
		Time.Sec = Bcd2Bin((BYTE)(pBuf[0]-0x33));
		Time.Min = Bcd2Bin((BYTE)(pBuf[1]-0x33));
		Time.Hour= Bcd2Bin((BYTE)(pBuf[2]-0x33));
		Time.Day = Bcd2Bin((BYTE)(pBuf[3]-0x33));
		Time.Mon = Bcd2Bin((BYTE)(pBuf[4]-0x33));
		Time.wYear = Bcd2Bin((BYTE)(pBuf[5]-0x33)) + 2000;
	}
	dwVal = Time2Sec(&Time);
	WriteDX(wNo+12,dwVal);
	//计算总
	if((!Is97RuleDriv()) && (wNo==3))
	{
		if(0x03 == ReadMPDx(GetMP(),13,0x03,dwData))
		{
			dwData[2] = max(dwData[0],dwData[1]);
			WriteDX(12,max(dwData[2],dwVal));
		}
	}
}

void WriteYestHDD(DWORD dwTime,DWORD dwDD,DWORD dwDD2)
{
TTime Time;

	Min2Time(dwTime,&Time);
//.	Trace("写昨日整点冻结数据：%d-%d %d:%d  %d  %d",Time.Mon,Time.Day,Time.Hour,Time.Min,dwDD,dwDD2);

}
BYTE DI2Hour(DWORD dwDI)
{
//	Trace("HOUR==[%d]",(gSysTime.Hour+24-(BYTE)(dwDI-0x0504FF01)));
    return (gSysTime.Hour+24-(BYTE)(dwDI-0x0504FF01));
}

void WriteSucessTime(void)
{
TMP *pMP=pGetMP(GetMP());
DWORD dwNow=indw(MREG_Y2KSECS);

	CHECKPTR0(pMP);
	pMP->Cfg.Met.tMeterWork.bySuccFlag	= 1; //最近一次抄表成功
	pMP->Cfg.Met.tMeterWork.dwSuccTime	= dwNow; //最近一次抄表成功时间
	pMP->Cfg.Met.tMeterWork.byFailNum	= 0; //最近连续失败次数
	pMP->Cfg.Met.tMeterWork.wFailDays	= 0; //最近连续失败天数
	if(pMP->Cfg.Met.tMeterWork.dwFailTime >= dwNow) //最近一次抄表失败时间异常保护
		pMP->Cfg.Met.tMeterWork.dwFailTime = 0;
}

#if(FUNC_METEREVENT)
//根据主动上报状态字BIT位号获取数据库存储点号 zhj 2014.8.20
BYTE GetEvNo(BYTE byBitNo)
{
BYTE byI;

	for(byI=0; byI<ArraySize(STS_Cfg); byI++)
	{
		if(STS_Cfg[byI].byBitNo == byBitNo)
			return byI;
	}
	return 0xFF;
}

//根据主动上报状态字BIT位号获取数据库存储点号 zhj 2014.6.16
BYTE GetEvNoFromType(BYTE byType)
{
BYTE byI;

	for(byI=0; byI<ArraySize(STS_Cfg); byI++)
	{
		if(STS_Cfg[byI].byType == byType)
			return byI;
	}
	return 0xFF;
}

//根据点号获取事件类型 zhj 2014.6.16
BYTE GetEvType(BYTE byNo)
{

	if(byNo < MAX_ZBMETEREVENT_NUM)
	{
		return STS_Cfg[byNo].byType;
	}
	return 0xFF;
}

//根据事件类型获取类型标识2 zhj 2014.6.16
DWORD GetDI1FromType(BYTE byType)
{
BYTE byI;

	for(byI=0; byI<ArraySize(STS_Cfg); byI++)
	{
		if(STS_Cfg[byI].byType == byType)
			return STS_Cfg[byI].dwDI1;
	}
	return 0xFFFFFFFF;
}

//写测量点事件新增次数 zhj 2014.6.16
void WriteEvNum(BYTE byNo, BYTE byIncNum)
{
WORD wMPNo=GetMP();
TMP *pMP=pGetMP(wMPNo);
DWORD dwClass1=DB_GetEventClass(wMPNo,1);
DWORD dwClass2=DB_GetEventClass(wMPNo,2);
DWORD dwClass3=DB_GetEventClass(wMPNo,3);
BYTE byType;

	CHECKPTR0(pMP);
	if(byNo < MAX_ZBMETEREVENT_NUM)
	{
		byType = GetEvType(byNo);
		if( (dwClass1&(1<<byType)) || (dwClass2&(1<<byType)) || (dwClass3&(1<<byType)) )
		{//该事件为1级、2级或3级事件
			if(byIncNum > 2)
				byIncNum = 2;
			pMP->Cfg.Met.tMeterWork.byIncEvNum[byNo] = byIncNum;
			//Trace("载波表MP%d,事件[%d],新增次数=%d",GetMP(),byNo,byIncNum);
		}
	}
}

//读测量点事件新增次数 zhj 2014.6.16
BOOL ReadIncEvNum(WORD wMPNo, BYTE byNo, BYTE *pbyIncNum)
{
TMP *pMP=pGetMP(wMPNo);

	CHECKPTR(pMP,FALSE);
	if(byNo < MAX_ZBMETEREVENT_NUM)
	{
		if(pMP->Cfg.Met.tMeterWork.byIncEvNum[byNo] > 2) //zhj 2014.8.21 异常防护
		{
			//Trace("MP%d事件%d新增次数异常%d!!!",wMPNo,byNo,pMP->Cfg.Met.tMeterWork.byIncEvNum[byNo]);
			pMP->Cfg.Met.tMeterWork.byIncEvNum[byNo] = 0;
		}
		*pbyIncNum = pMP->Cfg.Met.tMeterWork.byIncEvNum[byNo];
//		if(*pbyIncNum)
//			Trace("R载波表MP%d,事件[%d],新增次数=%d",GetMP(),byNo,*pbyIncNum);
		return TRUE;
	}
	return FALSE;
}

//测量点事件新增次数减1操作 zhj 2014.6.16
void DecEvNum(WORD wMPNo, BYTE byType)
{
TMP *pMP=pGetMP(wMPNo);
BYTE byNo=GetEvNoFromType(byType);

	CHECKPTR0(pMP);
	if(byNo < MAX_ZBMETEREVENT_NUM)
	{
		if(pMP->Cfg.Met.tMeterWork.byIncEvNum[byNo] > 0)
			pMP->Cfg.Met.tMeterWork.byIncEvNum[byNo]--;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rec_STS_ZDSB
//	函数功能 : 接收电表主动上报状态字
//	处理过程 : 
//	备    注 : 12版为10字节（不带新增次数,自清）、14版为12字节+新增次数
//	作    者 : 赵红军
//	时    间 : 2014年6月16日
//	返 回 值 : void
//	参数说明 : BYTE *pData,BYTE byLen
///////////////////////////////////////////////////////////////
void Rec_STS_ZDSB(BYTE *pData, BYTE byLen)
{
BYTE byI,Len=0;
BYTE *pOffset=&pData[12];

	if(byLen == 10) //12版 zhj 2014.11.29
	{
		Sub33(pData,byLen);
		for(byI=0; byI<80; byI++) //80个BIT位检索
		{
			if(pData[byI/8] & (1<<(byI%8)))
				WriteEvNum(GetEvNo(byI), 1);
		}
		return;
	}
	//14版
	if(byLen < 12)
		return;
	Sub33(pData,byLen);
	if(pOffset[0] == 0xAA) //分隔符
		pOffset ++;
	for(byI=0; byI<96; byI++)
	{//96个BIT位检索
		if(pData[byI/8] & (1<<(byI%8)))
		{
			WriteEvNum(GetEvNo(byI), pOffset[Len++]);
		}
	}
}
#endif

static void Rx_SYTime2(BYTE *pBuf, BYTE byLen,BYTE byPhase)
{
DWORD dwTmp;
	
	//失压时间
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+1,dwTmp);
}

static void Rx_SLTime(BYTE *pBuf, BYTE byLen,BYTE byPhase)
{
DWORD dwTmp;
	
	//失流时间
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+7,dwTmp);
}

static void Rx_CLTime(BYTE *pBuf, BYTE byLen,BYTE byPhase)
{
DWORD dwTmp;
	
	//潮流反向时间
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+13,dwTmp);
}

static void Rx_SYCount2(BYTE *pBuf, BYTE byLen,BYTE byPhase)
{
DWORD dwTmp;
	
	//失压次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2,dwTmp);
}

static void Rx_SLCount(BYTE *pBuf, BYTE byLen,BYTE byPhase)
{
DWORD dwTmp;
	
	//失流次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+6,dwTmp);
}

static void Rx_CLCount(BYTE *pBuf, BYTE byLen,BYTE byPhase)
{
DWORD dwTmp;
	
	//潮流反向次数
	dwTmp	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
	dwTmp	= DWBcd2Bin(dwTmp);
	WriteAIEx((byPhase-1)*2+12,dwTmp);
}

static void Rx_TimeSeg(BYTE *pBuf, BYTE byLen)
{
BYTE byI,byNum=(BYTE)((byLen-4)/3);
DWORD dwData,Seg[8];


	for(byI=0;((byI<8) && (byI<byNum));byI++)
	{
		dwData	= MDW(0,(BYTE)(pBuf[2]-0x33),(BYTE)(pBuf[1]-0x33),(BYTE)(pBuf[0]-0x33));
		dwData	= DWBcd2Bin(dwData);
		Seg[byI] = dwData;	
		pBuf	+= 3;
	}
	//645_2007
	if (byNum < 8)
	{
		for(;byI<8;byI++)
		{			
			Seg[byI] = 0;
		}
	}
	for(byI=0;byI<8;byI++)
		WriteMeterCfg(byI+3,Seg[byI]);
}

void RecData(BYTE byCon, BYTE *pData, BYTE byLen)
{
TRouter *p=(TRouter *)GethApp();
DWORD dwDI;
WORD wMSF;
TMP *pMP=pGetMPEx(GetAddr(),GetAddrEx());
BYTE byFv,byFlag;

	CHECKPTR0(pMP);
	//写最近一次抄成功时间
	WriteSucessTime();	
	if(byCon&BIT6)
	{//异常应答
		//清除数据请求标识
		ClearSFlag(p->wMSF[p->byChanel],0);
		if(pMP != NULLP)
			pMP->Cfg.Met.tMeterWork.byRetryCnt = 0;
		byFv	= pMP->Cfg.Met.byFvNum;
		byFlag	= (byFv<=1)?0x01:0x1F;
		//块抄失败尝试单抄
#if(MUSER == MAR_GUI_ZHOU)
		if(p->wMSF[p->byChanel] == MSF_AP)
			SetSFlag(MSF_AP0,0);		
		else if(p->wMSF[p->byChanel] == MSF_AR)
			SetSFlag(MSF_AR0,0);
		else if(p->wMSF[p->byChanel] == MSF_RP)
			SetSFlag(MSF_RP0,0);		
		else if(p->wMSF[p->byChanel] == MSF_RR)
			SetSFlag(MSF_RR0,0);
#elif(MUSER == MAR_HU_NAN) //zhj 2014.10.25
		if(p->wMSF[p->byChanel] == MSF_SY_TIME)
		{//不支持第一次备案的标识则换老标识
			ClearSFlag(MSF_SY_TIME,0);
			ClearSFlag(MSF_SYA_TIME,0);
			ClearSFlag(MSF_SYB_TIME,0);
			ClearSFlag(MSF_SYC_TIME,0);
			SetSFlag(MSF_SYA_TIME2,0);
			SetSFlag(MSF_SYB_TIME2,0);
			SetSFlag(MSF_SYC_TIME2,0);
		}
#endif
		if(p->wMSF[p->byChanel] == MSF_DAPTM)
		{
			ClearSFlag(MSF_DAP,0);
			ClearSFlag(MSF_DAR,0);
			ClearSFlag(MSF_DRP,0);
			ClearSFlag(MSF_DRR,0);
			ClearSFlag(MSF_DR1,0);
			ClearSFlag(MSF_DR2,0);
			ClearSFlag(MSF_DR3,0);
			ClearSFlag(MSF_DR4,0);
			ClearSFlag(MSF_DXLAP,0);
			ClearSFlag(MSF_DXLAR,0);
			ClearSFlag(MSF_DXLRP,0);
			ClearSFlag(MSF_DXLRR,0);
			SetRxFrzFlag(GetMP());		//冻结时间无效(该测量点数据跳过)
		}
		else if(p->wMSF[p->byChanel] == MSF_DAP)
		{
			SetRxFrzFlag(GetMP());		//冻结时间无效(该测量点数据跳过)
		}
		FreshRTSta(RTST_WORK, p->byChanel, 6, byCon);
		return;
	}
#if(MUSER == MAR_ZHE_JIANG)
	if(((byCon&0x1F) == 0x1E)
		&&GetSFlag(MSF_CLR_EVFLAG,0)) //zhj 2014.11.29 清除事件状态字（标识C4H）
	{
		ClearSFlag(MSF_CLR_EVFLAG,0);
		if(pMP != NULLP)
			pMP->Cfg.Met.tMeterWork.byRetryCnt = 0;
		return;
	}
#endif
	if(Is97RuleDriv())
	{//97规约
		dwDI	= WSub33(MW(pData[1], pData[0]));
		pData	+= 2;
		byLen	-= 2;
		wMSF	= DI2MSF(0,dwDI);
	}
	else
	{//07规约
		dwDI	= DWSub33(MDW(pData[3], pData[2], pData[1], pData[0]));
		pData	+= 4;
		byLen	-= 4;
		wMSF	= DI2MSF(1,dwDI);
	}
	p->dwRxDI	= dwDI;
	FreshRTSta(RTST_WORK, p->byChanel, 3, dwDI);	
	switch(wMSF)
	{
	case MSF_DATE:		Rec_Date(pData,byLen);			break; //时间
	case MSF_TIME:		Rec_Time(pData,byLen);			break; //日期
	case MSF_AP:		Rec_DD(pData,byLen,0);			break; //正向有功
	case MSF_AP0:       Rec_DD(pData,byLen,0);			break; //正向有功总
	case MSF_AP1:       Rec_DD(pData,byLen,1);			break; //正向有功1
	case MSF_AP2:       Rec_DD(pData,byLen,2);			break; //正向有功2	
	case MSF_AP3:       Rec_DD(pData,byLen,3);			break; //正向有功3
    case MSF_AP4:       Rec_DD(pData,byLen,4);			break; //正向有功4
		
	case MSF_AR:		Rec_DD(pData,byLen,5);			break; //反向有功	
	case MSF_AR0:		Rec_DD(pData,byLen,5);			break; //反向有功总
	case MSF_AR1:		Rec_DD(pData,byLen,6);			break; //反向有功1
	case MSF_AR2:		Rec_DD(pData,byLen,7);			break; //反向有功2
	case MSF_AR3:		Rec_DD(pData,byLen,8);			break; //反向有功3
	case MSF_AR4:		Rec_DD(pData,byLen,9);			break; //反向有功4

	case MSF_RP:		Rec_DD(pData,byLen,10);			break; //正向无功
	case MSF_RP0:		Rec_DD(pData,byLen,10);			break; //正向无功总
	case MSF_RP1:		Rec_DD(pData,byLen,11);			break; //正向无功1
	case MSF_RP2:		Rec_DD(pData,byLen,12);			break; //正向无功2
	case MSF_RP3:		Rec_DD(pData,byLen,13);			break; //正向无功3
	case MSF_RP4:		Rec_DD(pData,byLen,14);			break; //正向无功4

	case MSF_RR:		Rec_DD(pData,byLen,15);			break; //反向无功
	case MSF_RR0:		Rec_DD(pData,byLen,15);			break; //反向无功总
	case MSF_RR1:		Rec_DD(pData,byLen,16);			break; //反向无功1
	case MSF_RR2:		Rec_DD(pData,byLen,17);			break; //反向无功2
	case MSF_RR3:		Rec_DD(pData,byLen,18);			break; //反向无功3
	case MSF_RR4:		Rec_DD(pData,byLen,19);			break; //反向无功4

	case MSF_R1:		Rec_DD(pData,byLen,20);			break; //一象限无功
	case MSF_R2:		Rec_DD(pData,byLen,25);			break; //二象限无功
	case MSF_R3:		Rec_DD(pData,byLen,30);			break; //三象限无功
	case MSF_R4:		Rec_DD(pData,byLen,35);			break; //四象限无功

	case MSF_APR:		Rec_DD(pData,byLen,55);			break; //组合有功
	case MSF_APR0:		Rec_DD(pData,byLen,55);			break; //组合有功总
	case MSF_APR1:		Rec_DD(pData,byLen,56);			break; //组合有功尖
	case MSF_APR2:		Rec_DD(pData,byLen,57);			break; //组合有功峰
	case MSF_APR3:		Rec_DD(pData,byLen,58);			break; //组合有功平
	case MSF_APR4:		Rec_DD(pData,byLen,59);			break; //组合有功谷

	case MSF_DAPTM:		Rec_DayDDTm(pData,byLen);		break; //上1次日冻结时间
	case MSF_DAP:		Rec_DayDD(pData,byLen,0);		break; //(日冻结)正向有功
	case MSF_DAR:		Rec_DayDD(pData,byLen,5);		break; //(日冻结)反向有功
	case MSF_DRP:		Rec_DayDD(pData,byLen,10);		break; //(日冻结)正向无功
	case MSF_DRR:		Rec_DayDD(pData,byLen,15);		break; //(日冻结)反向无功
	case MSF_DR1:		Rec_DayDD(pData,byLen,20);		break; //(日冻结)一象限无功
	case MSF_DR2:		Rec_DayDD(pData,byLen,25);		break; //(日冻结)二象限无功
	case MSF_DR3:		Rec_DayDD(pData,byLen,30);		break; //(日冻结)三象限无功
	case MSF_DR4:		Rec_DayDD(pData,byLen,35);		break; //(日冻结)四象限无功
	case MSF_MAP:		Rec_MonDD(pData,byLen,0);		break; //上月正向有功
	case MSF_MAR:		Rec_MonDD(pData,byLen,5);		break; //上月反向有功
	case MSF_MRP:		Rec_MonDD(pData,byLen,10);		break; //上月正向无功
	case MSF_MRR:		Rec_MonDD(pData,byLen,15);		break; //上月反向无功
	case MSF_MR1:		Rec_MonDD(pData,byLen,20);		break; //上月一象限无功
	case MSF_MR2:		Rec_MonDD(pData,byLen,25);		break; //上月二象限无功
	case MSF_MR3:		Rec_MonDD(pData,byLen,30);		break; //上月三象限无功
	case MSF_MR4:		Rec_MonDD(pData,byLen,35);		break; //上月四象限无功

	case MSF_XLAP:		Rec_XL(pData,byLen,0);			break; //正向有功需量及发生时间
	case MSF_XLAPTM:	Rec_XLTime(pData,byLen,0);		break;
	case MSF_XLAR:		Rec_XL(pData,byLen,5);			break; //反向有功需量及发生时间
	case MSF_XLARTM:	Rec_XLTime(pData,byLen,5);		break;
	case MSF_XLRP:		Rec_XL(pData,byLen,10);			break; //正向无功需量及发生时间
	case MSF_XLRPTM:	Rec_XLTime(pData,byLen,10);		break;
	case MSF_XLRR:		Rec_XL(pData,byLen,15);			break; //反向无功需量及发生时间
	case MSF_XLRRTM:	Rec_XLTime(pData,byLen,15);		break;

	case MSF_DXLAP:		Rec_DayXL(pData,byLen,0);		break; //(日冻结)正向有功需量及时间
	case MSF_DXLAR:		Rec_DayXL(pData,byLen,5);		break; //(日冻结)反向有功需量及时间
	case MSF_DXLRP:		Rec_DayXL(pData,byLen,10);		break; //(日冻结)正向无功需量及时间
	case MSF_DXLRR:		Rec_DayXL(pData,byLen,15);		break; //(日冻结)反向无功需量及时间

	case MSF_MXLAP:		Rec_MonXL(pData,byLen,0);		break; //上月正向有功需量及时间
	case MSF_MXLAPTM:	Rec_MXLTime(pData,byLen,0);		break;
	case MSF_MXLAR:		Rec_MonXL(pData,byLen,5);		break; //上月反向有功需量及时间
	case MSF_MXLARTM:	Rec_MXLTime(pData,byLen,5);		break;
	case MSF_MXLRP:		Rec_MonXL(pData,byLen,10);		break; //上月正向无功需量及时间
	case MSF_MXLRPTM:	Rec_MXLTime(pData,byLen,10);	break;
	case MSF_MXLRR:		Rec_MonXL(pData,byLen,15);		break; //上月反向无功需量及时间
	case MSF_MXLRRTM:	Rec_MXLTime(pData,byLen,15);	break;

	case MSF_V:		    ClearSFlag(MSF_VA,0); //zhj 2015.3.5
						ClearSFlag(MSF_VB,0);
						ClearSFlag(MSF_VC,0);
						Rec_VCV(pData,byLen,0);			break;
	case MSF_VA:    	Rec_VCV(pData,byLen,0);         break;
	case MSF_VB:    	Rec_VCV(pData,byLen,1);         break;
	case MSF_VC:	    Rec_VCV(pData,byLen,2);         break;

	case MSF_I :	    ClearSFlag(MSF_IA,0); //zhj 2015.3.5
						ClearSFlag(MSF_IB,0);
						ClearSFlag(MSF_IC,0);
						Rec_VCI(pData,byLen,3);			break;
	case MSF_IA:	    Rec_VCI(pData,byLen,3);         break;
	case MSF_IB:	    Rec_VCI(pData,byLen,4);         break;
	case MSF_IC:	    Rec_VCI(pData,byLen,5);         break;
    case MSF_I0:	    Rec_VCI(pData,byLen,18);        break;       
		
	case MSF_P:		    Rec_PA(pData,byLen,6);          break;//有功功率
	case MSF_P0:	    Rec_PA(pData,byLen,6);          break;
	case MSF_PA:	    Rec_PA(pData,byLen,7);          break;
	case MSF_PB:	    Rec_PA(pData,byLen,8);          break;
	case MSF_PC:	    Rec_PA(pData,byLen,9);          break;

	case MSF_Q:		    Rec_PA(pData,byLen,10);         break;//无功功率
	case MSF_Q0:	    Rec_PA(pData,byLen,10);         break;
	case MSF_QA:	    Rec_PA(pData,byLen,11);         break;
	case MSF_QB:	    Rec_PA(pData,byLen,12);         break;
	case MSF_QC:	    Rec_PA(pData,byLen,13);         break;

	case MSF_SPALL:     Rec_PA(pData,byLen,25);         break;//视在功率 

	case MSF_PE:	    Rec_PE(pData,byLen,14);         break;//功率因数
	case MSF_PE0:	    Rec_PE(pData,byLen,14);         break;
	case MSF_PEA:	    Rec_PE(pData,byLen,15);         break;
	case MSF_PEB:	    Rec_PE(pData,byLen,16);         break;
	case MSF_PEC:	    Rec_PE(pData,byLen,17);         break;

	case MSF_METSTS:		Rx_MetStatus(pData,byLen);		break; //电表状态字
	case MSF_METSTS3:
	case MSF_METSTS4:
	case MSF_METSTS5:
	case MSF_METSTS6:		Rx_MetStatus0(pData,byLen,LLBYTE(wMSF));		break; //电表状态字
	case MSF_LAST_PWRON:	Rx_PwrOnOff(pData,byLen,1);		break; //最近一次远程控制通电时间
	case MSF_LAST_PWROFF:	Rx_PwrOnOff(pData,byLen,0);		break; //最近一次远程控制断电时间
	case MSF_PRGM_TIMES:	Rx_LastPrgm(pData,byLen,0);		break; //编程操作次数
	case MSF_LAST_PRGM:		Rx_LastPrgm(pData,byLen,1);		break; //最近一次编程时间
	case MSF_OPEN_TIMES:	Rx_LastOpen(pData,byLen,0);		break; //开盖次数
	case MSF_LAST_OPEN:		Rx_LastOpen(pData,byLen,1);		break; //最近一次开盖时间
	case MSF_OPEN_TIMES2:	Rx_LastOpen2(pData,byLen,0);	break; //开盖次数
	case MSF_LAST_OPEN2:	Rx_LastOpen2(pData,byLen,1);	break; //最近一次开盖时间
	case MSF_PWRLOS_TIMES:	Rx_LastPwrLos(pData,byLen,0);	break; //开盖次数
	case MSF_LAST_PWRLOS:	Rx_LastPwrLos(pData,byLen,1);	break; //最近一次开盖时间
	case MSF_CLOCK_TIMES:	Rx_LastClock(pData,byLen,0);	break; //校时次数
	case MSF_LAST_CLOCK:	Rx_LastClock(pData,byLen,1);	break; //最近一次校时时间
	case MSF_SEGPRGM_TIMES:	Rx_LastSegPrgm(pData,byLen,0);	break; //时段编程次数
	case MSF_LAST_SEGPRGM:	Rx_LastSegPrgm(pData,byLen,1);	break; //最近一次时段编程时间


	case MSF_BUYTIMES:  Rec_Pre(pData,byLen,3);         break; 
	case MSF_BUYMONEY:  Rec_Pre(pData,byLen,5);         break; 		
	case MSF_LEFTMONEY: Rec_Pre(pData,byLen,4);         break;
	case MSF_OVERMONEY: Rec_Pre(pData,byLen,6);         break;

	case MSF_BATTIME:	Rec_BATTime(pData,byLen);		break;

	case MSF_DX_CNT:	Rec_DX_Cnt(pData,byLen,0);		break;
	case MSF_DXA_CNT:	Rec_DX_Cnt(pData,byLen,1);		break;
	case MSF_DXB_CNT:	Rec_DX_Cnt(pData,byLen,2);		break;
	case MSF_DXC_CNT:	Rec_DX_Cnt(pData,byLen,3);		break;

	case MSF_DX_TIME:	Rec_DX_Time(pData,byLen,0);		break;
	case MSF_DXA_TIME:	Rec_DX_Time(pData,byLen,1);		break;
	case MSF_DXB_TIME:	Rec_DX_Time(pData,byLen,2);		break;
	case MSF_DXC_TIME:	Rec_DX_Time(pData,byLen,3);		break;

	case MSF_DX_STIME:	Rec_DX_STime(pData,byLen,0);	break;
	case MSF_DXA_STIME:	Rec_DX_STime(pData,byLen,1);	break;
	case MSF_DXB_STIME:	Rec_DX_STime(pData,byLen,2);	break;
	case MSF_DXC_STIME:	Rec_DX_STime(pData,byLen,3);	break;

	case MSF_DX_ETIME:	Rec_DX_ETime(pData,byLen,0);	break;
	case MSF_DXA_ETIME:	Rec_DX_ETime(pData,byLen,1);	break;
	case MSF_DXB_ETIME:	Rec_DX_ETime(pData,byLen,2);	break;
	case MSF_DXC_ETIME:	Rec_DX_ETime(pData,byLen,3);	break;
#if(MUSER == MAR_HU_NAN) //zhj 2014.10.25 湖南三相户表取失压累计时间作为断相累计时间
	case MSF_SY_TIME:	Rec_DX_Time(pData,byLen,0);		break;
	case MSF_SYA_TIME:	Rec_DX_Time(pData,byLen,1);		break;
	case MSF_SYB_TIME:	Rec_DX_Time(pData,byLen,2);		break;
	case MSF_SYC_TIME:	Rec_DX_Time(pData,byLen,3);		break;

	case MSF_SYA_TIME2:	Rec_DX_Time(pData,byLen,1);		break;
	case MSF_SYB_TIME2:	Rec_DX_Time(pData,byLen,2);		break;
	case MSF_SYC_TIME2:	Rec_DX_Time(pData,byLen,3);		break;
#endif
		
#if(FUN_CURVEFRZ_MET)
	case MSF_LOAD_PROFILE:	Rec_Load_Profile(pData,byLen);		break;
#endif

#if(FUNC_METEREVENT) //zhj 2014.8.20
	case MSF_STS_ZDSB:	Rec_STS_ZDSB(pData,byLen);		break;	//主动上报状态字
#endif		
	case MSF_SY_ATIME:  Rx_SYTime2(pData,byLen,1);		break;
	case MSF_SY_BTIME:  Rx_SYTime2(pData,byLen,2);		break;
	case MSF_SY_CTIME:	Rx_SYTime2(pData,byLen,3);		break;
	case MSF_SY_ACOUNT: Rx_SYCount2(pData,byLen,1);		break;
	case MSF_SY_BCOUNT: Rx_SYCount2(pData,byLen,2);		break;
	case MSF_SY_CCOUNT: Rx_SYCount2(pData,byLen,3);		break;
	case MSF_SL_ATIME:  Rx_SLTime(pData,byLen,1);		break;
	case MSF_SL_BTIME:	Rx_SLTime(pData,byLen,2);		break;
	case MSF_SL_CTIME:	Rx_SLTime(pData,byLen,3);		break;
	case MSF_SL_ACOUNT:	Rx_SLCount(pData,byLen,1);		break;
	case MSF_SL_BCOUNT:	Rx_SLCount(pData,byLen,2);		break;
	case MSF_SL_CCOUNT: Rx_SLCount(pData,byLen,3);		break;
	case MSF_CL_ATIME:	Rx_CLTime(pData,byLen,1);		break;
	case MSF_CL_BTIME:	Rx_CLTime(pData,byLen,2);		break;
	case MSF_CL_CTIME:	Rx_CLTime(pData,byLen,3);		break;
	case MSF_CL_ACOUNT:	Rx_CLCount(pData,byLen,1);		break;
	case MSF_CL_BCOUNT: Rx_CLCount(pData,byLen,2);		break;
	case MSF_CL_CCOUNT:	Rx_CLCount(pData,byLen,3);		break;	
	case MSF_TIMESEG:   Rx_TimeSeg(pData,byLen);		break;
	default:	break;
	}
	//清除标志
	if(wMSF != MSF_LOAD_PROFILE)
		ClearSFlag(wMSF,0);
	if(pMP != NULLP)
		pMP->Cfg.Met.tMeterWork.byRetryCnt = 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DealESSearched
//	函数功能 : 处理东软主动上报的采集器与电表对应关系
//	处理过程 : 
//	备    注 : 江苏用
//	作    者 : Administrator
//	时    间 : 2012年8月1日
//	返 回 值 : void
//	参数说明 : BYTE *pData
///////////////////////////////////////////////////////////////
void DealESSearched(BYTE *pFm)
{
T645Fm *pHead=(T645Fm *)pFm;
BYTE *pData=(BYTE *)(pHead+1);
BYTE byNo,byRule,byBaud;
DWORD dwCLLAddr;
WORD wCLLAddrEx;

	Sub33(pData,pHead->byDLen);
	pData += 4;
	for(byNo=0; byNo<((pHead->byDLen-4)/8); byNo++)
	{
		byRule = pData[0];
		byBaud = pData[1];
		dwCLLAddr = MDW(pData[5],pData[4],pData[3],pData[2]);
		wCLLAddrEx= MW(pData[7],pData[6]);
		WriteNewFoundJS(pHead->dwAddr,pHead->wAddEx,byRule,byBaud,dwCLLAddr,wCLLAddrEx);
		//.Trace("发现电表：%04X%08X 规约号%d 速率%d 采集器号%04X%08X",pHead->wAddEx,pHead->dwAddr,byRule,byBaud,wCLLAddrEx,dwCLLAddr);
		pData += 8;
	}
}

#if(MUSER == MAR_AN_HUI)
void DealAnHuiCll(DWORD dwAddr, WORD wAddrEx, BYTE *pData, BYTE byLen)
{
TTime STime,ETime;
DWORD dwNSTime,dwNETime,dwOSTime,dwOETime;
DWORD dwDI,dwNum,dwArray[10];

	dwDI = DWSub33(MDW(pData[3],pData[2],pData[1],pData[0]));
	pData += 4;
	if((dwDI==0x03300D01) && (byLen==12))
	{//最近1次开箱门记录
		STime.wMSec = 0;
		STime.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		STime.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		STime.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		STime.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		STime.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		STime.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNSTime = Time2Sec(&STime); //本次记录的发生时间
		// COMPARECHK0(dwNSTime,1);
        pData += 6;
		ETime.wMSec = 0;
		ETime.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		ETime.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		ETime.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		ETime.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		ETime.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		ETime.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwNETime = Time2Sec(&ETime); //本次记录的结束时间
		// COMPARECHK0(dwNETime,1);
		pData += 6;
		//判断是否有变化
		if(ReadCll(dwAddr,wAddrEx,1,&dwOSTime)) //本次与上1次记录的发生时间不同
		{
			//.Trace("[C-%x]上次起始时间:%d<-->本次起始时间:%d",dwAddr,dwOSTime,dwNSTime);
			if((dwOSTime != dwNSTime) && (dwNSTime != 0) /*&& (dwOSTime != 0)*/)
				SetCLLFlag(dwAddr,wAddrEx,1); //抄次数
		}
		if(ReadCll(dwAddr,wAddrEx,2,&dwOETime)) //本次与上1次记录的结束时间不同
		{
			//.Trace("[C-%x]上次结束时间:%d<-->本次结束时间:%d",dwAddr,dwOETime,dwNETime);
			//if((dwOETime != dwNETime) && (dwNETime != 0) && (dwOETime != 0))
			if( (dwOETime != dwNETime) /*&& ((dwNETime != 0) || (dwOETime != 0))*/ ) 
				SetCLLFlag(dwAddr,wAddrEx,1); //抄次数
		}
		WriteCll(dwAddr,wAddrEx,1,dwNSTime);
		WriteCll(dwAddr,wAddrEx,2,dwNETime);
	}
	else if((dwDI==0x03300D00) && (byLen==3))
	{//开箱门总次数
		dwNum = DWBcd2Bin(DWSub33(MDW(0x33,pData[2],pData[1],pData[0])));
		//.Trace("[C-%x]2. 收到开箱次数%d！",dwAddr,dwNum);
		WriteCll(dwAddr,wAddrEx,0,dwNum);
		if(dwNum > 1)
		{
			SetCLLFlag(dwAddr,wAddrEx,2); //抄最早1次记录
		}
		else
		{//次数为1则最近1次记录即为最早1次记录
			if(!ReadCll(dwAddr,wAddrEx,1,&dwNSTime))
				return;
			if(!ReadCll(dwAddr,wAddrEx,2,&dwNETime))
				return;
			dwArray[0] = dwAddr;
			dwArray[1] = wAddrEx;
			dwArray[2] = dwNum;
			dwArray[3] = dwNSTime;
			dwArray[4] = dwNETime;
			dwArray[5] = dwNSTime;
			dwArray[6] = dwNETime;
			WriteEvent(52,ON,dwArray,7);			
		}
	}
	else if(((dwDI&0xFFFFFF00)==0x03300D00) && (byLen==12))
	{//最早1次开箱门记录		
		STime.wMSec = 0;
		STime.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		STime.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		STime.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		STime.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		STime.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		STime.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwOSTime = Time2Sec(&STime); //本次记录的发生时间
        pData += 6;
		ETime.wMSec = 0;
		ETime.Sec  = Bcd2Bin((BYTE)((pData[0]-0x33)&0x7F));
		ETime.Min  = Bcd2Bin((BYTE)((pData[1]-0x33)&0x7F));
		ETime.Hour = Bcd2Bin((BYTE)((pData[2]-0x33)&0x3F));
		ETime.Day  = Bcd2Bin((BYTE)((pData[3]-0x33)&0x3F));
		ETime.Mon  = Bcd2Bin((BYTE)((pData[4]-0x33)&0x1F));
		ETime.wYear= (WORD)(Bcd2Bin((BYTE)(pData[5]-0x33)) + 2000);
		dwOETime = Time2Sec(&ETime); //本次记录的结束时间
		pData += 6;
		//写事件
		if(!ReadCll(dwAddr,wAddrEx,0,&dwNum))
			return;
		if(!ReadCll(dwAddr,wAddrEx,1,&dwNSTime))
			return;
		if(!ReadCll(dwAddr,wAddrEx,2,&dwNETime))
			return;
		dwArray[0] = dwAddr;
		dwArray[1] = wAddrEx;
		dwArray[2] = dwNum;
		dwArray[3] = dwOSTime;
		dwArray[4] = dwOETime;
		dwArray[5] = dwNSTime;
		dwArray[6] = dwNETime;
		WriteEvent(52,ON,dwArray,7);
	}
}
#endif

////////////////////////////////////////////////////////////////////
//	函 数 名 : ChkAndRec645Fm
//	函数功能 : 判断路由上报645报文的有效性并接收数据
//	处理过程 : 
//	备    注 : 同时完成切换设备
//	作    者 : 
//	时    间 : 2011年4月27日
//	返 回 值 : BOOL
//	参数说明 : WORD wLen -- 报文长度
//			   BYTE *pFm -- 报文内容
////////////////////////////////////////////////////////////////////
BOOL ChkAndRec645Fm(WORD wLen, BYTE *pFm)
{
T645Fm *pHead;
BOOL bIsCll;
BYTE byAddLen;
DWORD dwAddr;
WORD wAddrEx;
WORD i;
BYTE *pData;
TRouterInfo *p=GetRouterInfo();
TRouter *pApp=(TRouter *)GethApp();

	//处理唤醒字符
	for(i=0; i<wLen; i++)
	{
		if(pFm[0] != 0xFE)
			break;
		pFm ++;
		wLen --;
	}
	//格式判断
	if(wLen < 12)
		return FALSE;
	pHead	= (T645Fm *)pFm;
	bIsCll	= IsCll(pHead->dwAddr,pHead->wAddEx);
	byAddLen= bIsCll?6:0;
	if(pHead->byS68 != 0x68)
		return FALSE;
	if(pHead->byE68 != 0x68)
		return FALSE;
	if((pHead->byCtrl & BIT7)==0)
		return FALSE;
	if(pHead->byDLen > (wLen-12))
		return FALSE;
//.	if((pHead->byCtrl == 0x81) && (pHead->byDLen < (3+byAddLen)))
//.		return FALSE;
//.	if((pHead->byCtrl == 0x91) && (pHead->byDLen < (5+byAddLen)))
//.		return FALSE;
	if(pFm[10+pHead->byDLen] != CheckSum(pFm,10+pHead->byDLen))
		return FALSE;
	if(pFm[10+pHead->byDLen+1] != 0x16)
		return FALSE;
	pApp->dwRxDataCount++;
	pData = (BYTE *)(pHead+1);
#if(MUSER != MAR_ZHE_JIANG)	
	//东软主动上报搜索到的表号和采集器对应关系
	if((p->byChipType == MCHIP_ES) 
		&& (MDW(pData[3],pData[2],pData[1],pData[0])==0xDFDFDFDF))
	{
		DealESSearched(pFm);
		return TRUE;
	}
#endif
#if(MUSER == MAR_ZHE_JIANG)	//zhj 2014.11.29
	//浙江主动上报采集器抄到的电能表事件
	if((pHead->byCtrl == 0x9E) && (pData[0] == 0xF6)) //浙江采集器扩展协议“C3-读取采集器内电表事件状态”
	{
		DealZJCllEvUp(pData,pHead->byDLen);
		return TRUE;
	}
#endif
	//接收数据
	if(bIsCll)
	{
		dwAddr	= DWSub33(MDW(pData[3],pData[2],pData[1],pData[0]));
		wAddrEx = WSub33(MW(pData[5],pData[4]));
#if(MUSER == MAR_AN_HUI)
		if((wAddrEx==0xA5A5) && (dwAddr==0xA5A5A5A5))
		{
			DealAnHuiCll(pHead->dwAddr,pHead->wAddEx,&pData[6],(BYTE)(pHead->byDLen-10));
			return TRUE;
		}
#endif
 		if(!SwitchToExAddr(dwAddr,wAddrEx))
 			return FALSE;
		RecData(pHead->byCtrl, (BYTE *)(pHead+1)+6, (BYTE)(pHead->byDLen-byAddLen));
	}
	else
	{
		if(!SwitchToExAddr(pHead->dwAddr,pHead->wAddEx))
			return FALSE;
		RecData(pHead->byCtrl, (BYTE *)(pHead+1), (BYTE)(pHead->byDLen-byAddLen));	
	}	
	return TRUE;
}

WORD GetMetDrv(void)
{
TMP *pMP=pGetMP(GetMP());

	if(pMP==NULLP)
		return 0xFFFF;
	
	return pMP->Cfg.Met.wDrvID;
}

BYTE ByteSub33(BYTE byData)
{
	return (BYTE)(byData-0x33);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WSub33
//	函数功能 : 对WORD进行减0x33操作
//	处理过程 : 
//	备    注 : 按字节处理
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : WORD
//	参数说明 : WORD wData
///////////////////////////////////////////////////////////////
WORD WSub33(WORD wData)
{
BYTE byHiByte,byLoByte;

	byHiByte = HIBYTE(wData)-0x33;
	byLoByte = LOBYTE(wData)-0x33;

	return MW(byHiByte,byLoByte);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : DWSub33
//	函数功能 : 对DWORD进行减0x33操作
//	处理过程 : 
//	备    注 : 按字节处理
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : DWORD
//	参数说明 : DWORD dwData
///////////////////////////////////////////////////////////////
DWORD DWSub33(DWORD dwData)
{
BYTE byHHByte,byHLByte;
BYTE byLHByte,byLLByte;

	byHHByte = HHBYTE(dwData)-0x33;
	byHLByte = HLBYTE(dwData)-0x33;
	byLHByte = LHBYTE(dwData)-0x33;
	byLLByte = LLBYTE(dwData)-0x33;

	return MDW(byHHByte,byHLByte,byLHByte,byLLByte);
}

/*****************************************
*	对缓冲区中数据减33
******************************************/
void Sub33(BYTE *pBuf, WORD wLen)
{
WORD i;

	for(i=0; i<wLen; i++)
	{
		pBuf[i] = pBuf[i] - 0x33;
	}
}

#if(FUNC_METEREVENT) //电表事件主动上报  zhj 2014.8.20

///////////////////////////////////////////////////////////////
//	函 数 名 : HaveMetEvent
//	函数功能 : 所有表是否有新增事件
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年8月20日
//	返 回 值 : BOOL
//	参数说明 : 
///////////////////////////////////////////////////////////////
BOOL HaveMetEvent(WORD *pwMPNo, BYTE** pCfg, BYTE *pbyEvNum)
{
TGy *pGy=(TGy *)GethGy();
TMPInfo *pDI=pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
BYTE byI,byData;
TMP *pMP;

	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(!IsValidMeter(pMP))
			continue;
		if(Is97RuleDriv())
			continue;
		for(byI=0; byI<MAX_ZBMETEREVENT_NUM; byI++)
		{
			if(ReadIncEvNum(pDI->wMPNo, byI, &byData))
			{
				if(byData != 0)
				{
					*pwMPNo = pDI->wMPNo;
					*pCfg = (BYTE*)&STS_Cfg[byI];
					*pbyEvNum = byData;
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : InitZBMPEventCount
//	函数功能 : 电能表事件发生次数接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年8月20日
//	返 回 值 : void
//	参数说明 : BYTE byEventType,DWORD dwSumNum
///////////////////////////////////////////////////////////////
void InitZBMPEventCount(BYTE byEventType,DWORD dwSumNum)
{
TRouter *p=(TRouter *)GethApp();
BYTE byTxLen=7,byNo=0;
DWORD dwDI=GetDI1FromType(byEventType);
DWORD dwTmp;

	p->ZBEventBuf.wMPNo	= GetMP();
	p->ZBEventBuf.byDINum++;
	
	p->ZBEventBuf.Buf[byNo++]	= byTxLen;
	p->ZBEventBuf.Buf[byNo++]	= LLBYTE(dwDI);	//累计发生次数DI
	p->ZBEventBuf.Buf[byNo++]	= LHBYTE(dwDI);
	p->ZBEventBuf.Buf[byNo++]	= HLBYTE(dwDI);
	p->ZBEventBuf.Buf[byNo++]	= HHBYTE(dwDI);	

	dwTmp	= DWBin2Bcd(dwSumNum);
	p->ZBEventBuf.Buf[byNo++]	= LLBYTE(dwTmp); //累计发生次数（3字节）
	p->ZBEventBuf.Buf[byNo++]	= LHBYTE(dwTmp);
	p->ZBEventBuf.Buf[byNo++]	= HLBYTE(dwTmp);
	p->ZBEventBuf.byTxLen	= byNo;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Rx_EventUp
//	函数功能 : 电能表事件接收处理
//	处理过程 : 
//	备    注 : 事件发生记录
//	作    者 : 赵红军
//	时    间 : 2014年8月20日
//	返 回 值 : void
//	参数说明 : BYTE *pRx,BYTE byLen
///////////////////////////////////////////////////////////////
void Rx_EventUp(BYTE *pRx, BYTE byLen)
{//事件发生时间
TRouter *p=(TRouter *)GethApp();
T645FmEx *pRxFm=(T645FmEx *)pRx;
BYTE *pBuf=(BYTE*)(pRxFm+1),byI;

	p->ZBEventBuf.byDINum++;
	p->ZBEventBuf.Buf[p->ZBEventBuf.byTxLen++]	= pRxFm->byDataLen;
	p->ZBEventBuf.Buf[p->ZBEventBuf.byTxLen++]	= ByteSub33(LLBYTE(pRxFm->dwDI));	//事件记录DI
	p->ZBEventBuf.Buf[p->ZBEventBuf.byTxLen++]	= ByteSub33(LHBYTE(pRxFm->dwDI));	
	p->ZBEventBuf.Buf[p->ZBEventBuf.byTxLen++]	= ByteSub33(HLBYTE(pRxFm->dwDI));	
	p->ZBEventBuf.Buf[p->ZBEventBuf.byTxLen++]	= ByteSub33(HHBYTE(pRxFm->dwDI));	

	for(byI=0;byI<(BYTE)(pRxFm->byDataLen-4);byI++)
	{
		p->ZBEventBuf.Buf[p->ZBEventBuf.byTxLen++]	= (BYTE)(pBuf[byI]-0x33); //事件记录（变长）
	}
}

#endif

#if(MUSER == MAR_ZHE_JIANG)	
///////////////////////////////////////////////////////////////
//	函 数 名 : DealZJCllEvUp
//	函数功能 : 处理浙江采集器事件主动上报
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年12月1日
//	返 回 值 : void
//	参数说明 : BYTE *pData,
//				 BYTE byLen
///////////////////////////////////////////////////////////////
void DealZJCllEvUp(BYTE *pData, BYTE byLen)
{
TRouter *p=GetRouterApp();
DWORD dwAddr;
WORD wAddrEx;
BYTE byNum,byCnt=0,i;
BOOL bRec=FALSE;

	COMPARECHK(byLen,2+8*8+1);
	Sub33(pData,byLen);
	byNum = pData[2];
	pData +=3;
	for(i=0; (i<byNum)&&(i<8); i++)
	{
		dwAddr = MDW(pData[3],pData[2],pData[1],pData[0]);
		wAddrEx = MW(pData[5],pData[4]);
		if(!SwitchToExAddr(dwAddr,wAddrEx))
		{
			pData += 8;
			continue;
		}
		if((pData[7]&0x0F) == 0)
		{
			pData += 8;
			continue;
		}
		p->awMPNo[byCnt++] = GetMP();
		if(pData[6] != 1) //07规约
		{
			if(pData[7]&BIT0) //事件1：主动上报状态字
			{
				SetSFlag(MSF_STS_ZDSB,0);
			}
			if(pData[7]&BIT1) //事件2：过流总次数
			{
				WriteEvNum(4,1);
			}
			if(pData[7]&BIT2) //事件3：开表盖总次数
			{
				WriteEvNum(0,1);
			}
			if(pData[7]&BIT3) //事件4：电表清零总次数
			{
				WriteEvNum(8,1);
			}
		}
		SetSFlag(MSF_CLR_EVFLAG,0); //清除电表事件状态字（标识C4H）
		pData += 8;
	}
}
#endif
#endif