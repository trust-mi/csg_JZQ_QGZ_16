///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN13.h
//	文件功能 :
//	作    者 :YBJ
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015AFN13_H__
#define _CSG2015AFN13_H__
#if (MOS_MSVC)
#pragma pack(1)
#endif

typedef struct _ard1{
	BYTE	byAlmStatus;
	TCSG_DateTimeSmHDMY	aTime;
}PACK TAlmHead;


typedef TAlmHead TCSG_ARD1;
//用于声明告警类型的宏
//全都需要重新写
typedef struct __ard2{
	DWORD DD[4];
	WORD  YC_V[9];				//电压数据块
	T3Bytes	YC_C[6];			//电流数据块
	T3Bytes YC_ACPW[4];			//有功功率
	T3Bytes	YC_NGPW[4];			//无功
	WORD  YC_PF[4];				//功率因数
}PACK TCSGArd2;
typedef struct __ard3{
//发生前发生前
	DWORD DD[4];
	WORD  YC_V[9];				//电压数据块
	T3Bytes	YC_C[6];			//电流数据块
	T3Bytes YC_ACPW[4];			//有功功率
	T3Bytes	YC_NGPW[4];			//无功
//发生后
	DWORD _DD[4];
	WORD  _YC_V[9];				//电压数据块
	T3Bytes	_YC_C[6];			//电流数据块
	T3Bytes _YC_ACPW[4];			//有功功率
	T3Bytes	_YC_NGPW[4];			//无功
}PACK TCSGArd3;
typedef struct __ard4{
	DWORD DD[4];				
	DWORD dwLeftDD;
}PACK TCSGArd4;

typedef struct __ard5{
	DWORD DD[4];				
	WORD  wPT;
	WORD  wCT;
//发生前发生后
	WORD  _wPT;
	WORD  _wCT;
}PACK TCSGArd5;

typedef struct __ard6{
	DWORD DD[4];				
	T3Bytes wConstP;
	T3Bytes wConstR;
//发生前发生后
	T3Bytes _wConstP;
	T3Bytes _wConstR;
}PACK TCSGArd6;

typedef struct __ard7{
	DWORD DD[4];				
//发生前
	TCSG_XLFL XL[4];
}PACK TCSGArd7;

#define  _ALM_DECLARE(x)				\
	typedef struct TCSG_ARD##x{			\
	TAlmHead	almHead	;			\
	TCSGArd##x	ard##x ;			\
}PACK TCSG_ARD##x
#define  ALM_DECLARE(x)				\
typedef struct TCSG_ARD##x{			\
	TAlmHead	almHead	;			\
	TCsgArd##x	ard##x ;			\
}PACK TCSG_ARD##x									
_ALM_DECLARE(2);								//ARD2
_ALM_DECLARE(3);
_ALM_DECLARE(4);
_ALM_DECLARE(5);
_ALM_DECLARE(6);
_ALM_DECLARE(7);
ALM_DECLARE(8);
typedef struct TCSG_ARD9{
	TAlmHead	almHead	;
	BYTE		byBefstatus[0x0f];
	BYTE		byAftstatus[0x0f];
}PACK TCSG_ARD9;
typedef struct TCSG_ARD10{
	TAlmHead	almHead	;
	T3Bytes		MonFlow;
}PACK TCSG_ARD10;
typedef struct TCSG_ARD11{
	TAlmHead	almHead	;
	BYTE		byOCnt[3];				//开盖次数
	DWORD	BefDD[6];					//发生前电量
	DWORD	AftDD[6];					//发生后电量
}PACK TCSG_ARD11;
ALM_DECLARE(12);
typedef struct TCSG_ARD13{
	TAlmHead	almHead	;
	TCSG_DateTimeYMDW meterDateTime;
	TCSG_CurTimeHmS meterCurTime;
	TCSG_DateTimeSmHDMY TerDateTime; 
}PACK TCSG_ARD13;
ALM_DECLARE(14);
typedef struct TCSG_ARD15{
	TAlmHead	almHead	;
	BYTE		byAEffecCnt[3];
	BYTE		byACTime[3];
	BYTE		byBEffecCnt[3];
	BYTE		byBCTime[3];
	BYTE		byCEffecCnt[3];
	BYTE		byCCTime[3];
}PACK TCSG_ARD15;

typedef TCSG_ARD15 TCSG_ARD16;
typedef TCSG_ARD15 TCSG_ARD17;
typedef struct TCSG_ARD18{
	TAlmHead	almHead	;
	BYTE		byPraCnt[3];				//编程总次数
}PACK TCSG_ARD18;
ALM_DECLARE(19);
ALM_DECLARE(20);
typedef struct _TCSG_ARD21{				
	TAlmHead	almHead;
	BYTE		MPFlag[256];	
}PACK TCSG_ARD21;

typedef struct _TCSG_ARD22{				
	TAlmHead	almHead;
	BYTE		byMeterCnt;
	BYTE		byConStart;					//循环实体，可变参数
}PACK TCSG_ARD22;
#if(MD_LPK101)
typedef struct _TCSG_ARD23{
	TAlmHead    almHead;
	T3Bytes		HCur;						
	T3Bytes		LCur;
	WORD		CurRatio;
	WORD		SettedRatio;
	BYTE		byPhase;
}PACK TCSG_ARD23;
#endif

typedef struct _TCSG_ARD99{				
	TAlmHead	almHead;
	BYTE		byZoneCnt;
	BYTE		byConStart;					//循环实体，可变参数
}PACK TCSG_ARD99;

//告警数据标识声明宏
#define ALM_DI_DEClAR(x,y)					\
typedef	TCSG_ARD##y		TCSG_E20000##x

ALM_DI_DEClAR(01,2);					//计量装置门开闭
ALM_DI_DEClAR(02,2);					//电流反极性
ALM_DI_DEClAR(03,2);					//电压逆相序
ALM_DI_DEClAR(04,2);					//电流不平衡
ALM_DI_DEClAR(05,2);					//电压不平衡
ALM_DI_DEClAR(06,2);					//零序电流大
ALM_DI_DEClAR(07,2);					//A相二次侧短路
ALM_DI_DEClAR(08,2);					//B相二次侧短路
ALM_DI_DEClAR(09,2);					//C相二次侧短路
ALM_DI_DEClAR(0A,2);					//A相二次侧开路
ALM_DI_DEClAR(0B,2);					//B相二次侧开路
ALM_DI_DEClAR(0C,2);					//C相二次侧开路
ALM_DI_DEClAR(0D,2);					//A相潮流反向
ALM_DI_DEClAR(0E,2);					//B相潮流反向
ALM_DI_DEClAR(0F,2);					//C相潮流反向
ALM_DI_DEClAR(10,2);					//A相电流过流
ALM_DI_DEClAR(11,2);								
ALM_DI_DEClAR(12,2);									
ALM_DI_DEClAR(13,2);					//A相电流失流
ALM_DI_DEClAR(14,2);					
ALM_DI_DEClAR(15,2);
ALM_DI_DEClAR(16,2);					//A相电压失压
ALM_DI_DEClAR(17,2);					
ALM_DI_DEClAR(18,2);
ALM_DI_DEClAR(19,2);					//全失压
ALM_DI_DEClAR(1A,2);					//A相过压
ALM_DI_DEClAR(1B,2);
ALM_DI_DEClAR(1C,2);
ALM_DI_DEClAR(1D,2);					//A相断相
ALM_DI_DEClAR(1E,2);
ALM_DI_DEClAR(1F,2);
ALM_DI_DEClAR(20,14);					//A相电压畸变
ALM_DI_DEClAR(21,14);
ALM_DI_DEClAR(22,14);					
ALM_DI_DEClAR(23,14);					//A相电流畸变									
ALM_DI_DEClAR(24,14);
ALM_DI_DEClAR(25,14);
ALM_DI_DEClAR(26,2);					//无功过补偿
ALM_DI_DEClAR(27,2);					//无功欠补偿
ALM_DI_DEClAR(28,2);					//功率超定值
ALM_DI_DEClAR(29,2);					//负荷过载
ALM_DI_DEClAR(2A,2);					//超合同容量用电
ALM_DI_DEClAR(2B,4);					//剩余电费不足					
ALM_DI_DEClAR(2C,3);					//示度下降
ALM_DI_DEClAR(2D,3);					//电能表飞走
ALM_DI_DEClAR(2E,2);					//电能表停走
ALM_DI_DEClAR(2F,1);					//电能表通讯失败
ALM_DI_DEClAR(30,3);					//差动告警
ALM_DI_DEClAR(31,7);					//最大需量手动复0
ALM_DI_DEClAR(32,1);					//电池电压过低
ALM_DI_DEClAR(33,2);					//终端掉电
ALM_DI_DEClAR(34,2);					//终端上电
ALM_DI_DEClAR(35,2);					//电能表编程时间更改
ALM_DI_DEClAR(36,1);					//电能表时段或费率更改
ALM_DI_DEClAR(37,6);					//电能表脉冲常数更改
ALM_DI_DEClAR(38,5);					//电能表的互感器倍率更改
ALM_DI_DEClAR(39,9);					//遥信变位
ALM_DI_DEClAR(3A,10);					//月通信流量越限制
ALM_DI_DEClAR(3B,12);					//继电器变为
ALM_DI_DEClAR(3C,12);					//电能表拉合闸失败
ALM_DI_DEClAR(3D,21);					//抄表失败
ALM_DI_DEClAR(3E,13);					//电能表时钟异常
ALM_DI_DEClAR(3F,1);					//电能表校时失败
ALM_DI_DEClAR(40,15);					//电能表A、B、C相失压总次数
ALM_DI_DEClAR(41,16);					//电能表A、B、C相失流总次数
ALM_DI_DEClAR(42,17);					//电能表A、B、C相潮流反向总次数
ALM_DI_DEClAR(43,18);					//电能表编程总次数
ALM_DI_DEClAR(44,14);					//A相电压偏差越限
ALM_DI_DEClAR(45,14);
ALM_DI_DEClAR(46,14);			
ALM_DI_DEClAR(47,14);					//频率偏差越限
ALM_DI_DEClAR(48,14);					//A相闪变越限
ALM_DI_DEClAR(49,14);	
ALM_DI_DEClAR(4A,14);	
ALM_DI_DEClAR(4B,14);					//电压不平衡越限
ALM_DI_DEClAR(4C,22);					//发现未知电表
ALM_DI_DEClAR(4D,11);					//表盖扭盒开启告警
ALM_DI_DEClAR(4E,11);					//表盖开启告警
#if(MD_LPK101)
ALM_DI_DEClAR(50,23);					//高低压测电流比对异常
#endif
ALM_DI_DEClAR(FE,99);
#if (MOS_MSVC)
#pragma pack()
#endif
void DealAfn13(TCSG_FULL_FRAME_AFN_BASE	*pAfnBase);
DWORD GetAfn13DISize(TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
void MoveNextAfn13( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI );
#endif
