#ifndef __METER_PARA__
#define __METER_PARA__

typedef struct{
	//**************************************************
	//时段表描述
	//每项格式为-----时：分：费率号（2、1、0）
	BYTE TimeSeg[MAX_TIME_SEG][3];
}TTimeSeg;

//----------------------------------------------------------
//	时区时段表参数
//----------------------------------------------------------
//时段、时区设置，注意扩充时区时段表，可能会引起FlashBuf处理溢出，扩充不能超过FlashBuf的一半。
typedef struct{
	//**************************************************
	//时区起始日期及时段表号
	//每项格式为-----月：日：时段表号（2、1、0）
	BYTE TimeArea[MAX_TIME_AREA][3];
	TTimeSeg TimeSeg[MAX_TIME_SEG_TABLE];
	//**************************************************
	//公共假日描述
	//每项格式为-----月：日：时段标号（2、1、0）
	BYTE Holiday[MAX_HOLIDAY][3];
	//周修日采用的时段表
	BYTE WeekSeg;
	BYTE Reserve;
}TTimeTable;

//***************************************************
//第一个区域
//为方便规约处理，特意放在一起
typedef struct{
	//表号，BCD
	BYTE MeterNo[6];
	//其它参数
	//用户号，BCD
	BYTE UserNo[6];
	//设备号，BCD
	BYTE DeviceNo[6];
}TFSubPara11;

typedef struct{
	//为规约处理方便,此结构不要变数据大小和数据顺序,2003-12-16 17:03
	//需量周期，BCD码
	BYTE DemandPeriod;
	//需量周期，根据滑差选择，总是滑差的15倍
	//需量控制
	//滑差选择，范围为1、2、4三种滑差，必须为2的整数次幂，与程序有关，BCD
	BYTE DemandControl;
	//轮显时间，单位为秒
	BYTE LcdSwitchTime;
	//按键后暂停时间，单位为秒
	BYTE LcdStopTime;
	//电能小数点，可以删除
	BYTE EnergyFloat;
	//功率（需量）小数点，可以删除
	BYTE DemandFloat;
	//其它参数
	//自动抄表日期，时，BCD，当前月与上月的界线
	BYTE MeterSwitchHour;
	//自动抄表日期，日，BCD
	BYTE MeterSwitchDay;
	//负荷代表日，BCD码，需要保存当前负荷
	BYTE TypicalLoadDay;
	//保留1个字节，为填充偶数边界
	BYTE Reserve;
}TFSubPara12;

typedef struct{
	//年时区数，BCD
	BYTE TimeZoneNum;
	//日时段表数，BCD
	BYTE TimePeriodTableNum;
	//日时段数，BCD
	BYTE TimePeriodNum;
	//费率数，要小于最大费率数，BCD，当前用户设置的最大费率数
	BYTE RatioNumber;
	//公共假日数，BCD
	BYTE HolidayNum;

	BYTE Reserve;
}TFSubPara13;

typedef struct{
	//CRC校验
	DWORD	dwCRC;	//低字为已更新主参数区、高字为备份参数区已更新
	//周休状态字（1-工作，0-休息）
	BYTE WeekStatus;
	BYTE Reserve;
	//D0	周日
	//D1	周一
	//D2	周二
	//D3	周三
	//D4	周四
	//D5	周五
	//D6	周六
    TFSubPara11 FSubPara11;
	//显示控制参数
	//轮显项选择，每位代表一个显示项目
	WORD LcdLoopSelect[10];
	
	TTimeTable	TimeTable;

	//为方便规约处理，特意组合的结构
	TFSubPara12 FSubPara12;
	
	TFSubPara13 FSubPara13;
	
	//密码
	DWORD Password[5];
	//位置0，存储月历史缓冲指针（最近历史月），作加加操作
	//位置1，存储指针指向缓冲所属的月份（16进制）
//..WORD MonthBase[2];
	//电流
	//过流限，单位安培，保留2位小数
	WORD CurrOver;
	//电流上限，单位安培，保留2位小数
	WORD CurrHigh;
	//电流下限，单位安培，保留2位小数
	//失压时电流门限，失压电流门限, HEX,单位安培，保留3位小数,必须电流大于该值时才能判为失压
	WORD LostVCurrZero;
	//电流零点，
	WORD CurrZero;

	//通讯控制参数
	//第一串行口
	BYTE CommPara;
	//D2-D0	拨特率控制
	//		000 -- 300
	//		001 -- 600
	//		010 -- 1200
	//		011 -- 2400
	//		100 -- 4800
	//		101 -- 9600
	//D4-D3	停止位
	//		00 -- 1位停止位
	//		01 -- 1.5位停止位
	//		10 -- 2位停止位
	//D6-D5	校验控制
	//		00 -- 无校验
	//		01 -- 奇校验
	//		10 -- 偶校验
	//D7	硬件控制
	//		0 -- 无硬件控制
	//		1 -- 有硬件控制
	//第二串行口
	BYTE CommPara1;
	//D2-D0	拨特率控制
	//		000 -- 300
	//		001 -- 600
	//		010 -- 1200
	//		011 -- 2400
	//		100 -- 4800
	//		101 -- 9600
	//D4-D3	停止位
	//		00 -- 1位停止位
	//		01 -- 1.5位停止位
	//		10 -- 2位停止位
	//D6-D5	校验控制
	//		00 -- 无校验
	//		01 -- 奇校验
	//		10 -- 偶校验
	//D7	硬件控制
	//		0 -- 无硬件控制
	//		1 -- 有硬件控制
	//精度修正
	//有功
	signed char ModifyActive;
	//以一万分之一为单位的带符号的数
	//无功
	signed char ModifyRActive;
	//以一万分之二为单位的带符号的数

	//有功、无功电能起始读数，十六进制 
	DWORD Active;
	DWORD RActive;

	BYTE QControl[2];		//正向无功控制字\反向无功控制字
	//过电压限值，单位伏特，保留1位小数
	WORD VolOver;
	//电压零点，单位伏特，保留1位小数
	WORD VolZero;
	
	WORD ActiveConstant;	//HEX data
	WORD ReactiveConstant;	//HEX data
	BYTE byXLclean;	//	结算日需量清零
}TMeterPara;

//----------------------------------------------------------
//	月转存标志结构
//----------------------------------------------------------
typedef struct{
	//电能转存标记
	DWORD Flag;
	//对于电能
	//0x00000000 -- 无效
	//0x33553355 -- 正在转存（需要转存）
	//对于最大需量
	//0x00000000 -- 无效
	//0x33333333 -- 正在转存（需要转存）
	//0x55555555 -- 正在清零（需要清零）
	//校验
	DWORD CheckSum;
}TMonSwapFlag;

//--------------------------------------------------
//FRAM影子区
//..#define FRAM_SHADOW_ADDR		0x1000//.EEPROM_METER
#define FRAM_SHADOW_ADDR		0x800//.EEPROM_METER
//--------------------------------------------------
//电能物理空间开始（在EEPROM中）
#define METER_MEM_ADDR			(FRAM_SHADOW_ADDR+sizeof(TFRamShadow))

//第一参数区
#define PARA_AREA				0
//电能月转存标志
#define PARA_ENERGY_MON_SWAP_FLAG		(PARA_AREA + sizeof(TMeterPara))
//最大需量转存标志
#define PARA_MAX_DEMAND_MON_SWAP_FLAG	(PARA_ENERGY_MON_SWAP_FLAG + sizeof(TMonSwapFlag))
//月转存月份
#define PARA_MON_SWAP_INFO		(PARA_MAX_DEMAND_MON_SWAP_FLAG + sizeof(TMonSwapFlag))
//参数存储区结束
#define PARA_END_ADDR			(PARA_MON_SWAP_INFO + sizeof(TMonSwapFlag))
//参数空间大小
#define PARA_SIZE				(PARA_END_ADDR-PARA_AREA)

//高精度累计缓冲大小
//在FRAM中需要开辟一个TDBase结构，以存储高精度电能累计，累计够0.01千瓦时就转存到月数据中。
//电能单位焦耳，保留2位小数
#define ENERGY_ACCU_SIZE		(sizeof(TDDDBase) * MAX_ENERGY_PHASE)
//当前电能存储区大小
#define ENERGY_NOW_SIZE			((MAX_RATIO+1)*sizeof(TDDDBase) * MAX_ENERGY_PHASE)
//历史电能存储区大小
#define ENERGY_HISTORY_SIZE		(MAX_MONTH * ENERGY_NOW_SIZE)
//电能存储区大小
#define ENERGY_SIZE				(ENERGY_ACCU_SIZE + ENERGY_NOW_SIZE + ENERGY_HISTORY_SIZE)
//------------------------------------------
//地址
//高精度累计缓冲
#define ENERGY_ACCU_ADDR		0
//当前电能数据
#define ENERGY_NOW_ADDR			(ENERGY_ACCU_ADDR + ENERGY_ACCU_SIZE)
//历史电能
#define ENERGY_HISTORY_ADDR		(ENERGY_NOW_ADDR + ENERGY_NOW_SIZE)
//电能存储区结束
#define ENERGY_END_ADDR			(ENERGY_HISTORY_ADDR + ENERGY_HISTORY_SIZE)

//-----------------------------------------
//当前最大需量（发生时间）存储区大小
#define MAX_DEMAND_NOW_SIZE		((MAX_RATIO+1)*sizeof(TXLDBase))
//历史最大需量（发生时间）存储区大小
#define MAX_DEMAND_HISTORY_SIZE	(MAX_MONTH * MAX_DEMAND_NOW_SIZE)
//最大需量存储区大小
#define MAX_DEMAND_SIZE			(MAX_DEMAND_NOW_SIZE + MAX_DEMAND_HISTORY_SIZE)
//------------------------------------------
//地址

//当前最大需量数据
#define MAX_DEMAND_NOW_ADDR		0
//历史最大需量
#define MAX_DEMAND_HISTORY_ADDR	(MAX_DEMAND_NOW_ADDR + MAX_DEMAND_NOW_SIZE)
//最大需量存储区结束
#define MAX_DEMAND_END_ADDR		(MAX_DEMAND_HISTORY_ADDR + MAX_DEMAND_HISTORY_SIZE)

//--------------------------------------------------
//安全空间定义

//参数存储空间
#define SS_PARA_ADDR			0
//电能存储空间
#define SS_ENERGY_ADDR			(SS_PARA_ADDR + (PARA_SIZE))
//最大需量存储空间
#define SS_MAX_DEMAND_ADDR		(SS_ENERGY_ADDR + (ENERGY_SIZE))
//安全空间结束
#define SS_END_ADDR				(SS_MAX_DEMAND_ADDR + (MAX_DEMAND_SIZE))

//--------------------------------------------------
//连续空间定义

//事件记录空间
#define CS_EVENT_ADDR			(METER_MEM_ADDR + (SS_END_ADDR - SS_PARA_ADDR)*2 )
//连续空间结束地址
#define CS_END_ADDR				(CS_EVENT_ADDR + EVENT_SIZE)



void meterParaInit(void);
void meterParaDeft(void);
void UseDefaultMeterPara(void);
#endif
