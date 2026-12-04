 ///////////////////////////////////////////////////////////////
//	文 件 名 :ABC_DF6203.h
//	文件功能 :定义DF6203/6204基本资源配置
//	作    者 : bst
//	创建时间 : 2008年7月16日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#ifndef __ABC_DF6203_H__
#define __ABC_DF6203_H__

//IO输出接口偏移定义
#define OFFT_KEYBOARD				0x00				/* 按键设备 */	
#if(MT_HARDTYPE == HT_DF6203G)
#define OFFT_YX						0x02				/* YX 状态 */
#else	
#define OFFT_YX						0x01				/* YX 状态 */
#endif
#define OFFT_MODULE					0x01				/* 模块类型 *///..南网负控，集中器- 模块识别与yx三路在同一个245中 5，
#define OFFT_PULSE					0x80				/* 虚拟IO口方式0~7代表1到8路脉冲 */

//GPIO端口定义(A、B、C、D口每个32)
#define PA(x)						(x)
#define PB(x)						(32+x)
#define PC(x)						(64+x)

///////////////////////////////////////////////////////////////
//	宏 名 称 : 按键定义
//	功    能 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月6日
///////////////////////////////////////////////////////////////
#define KEY_MASK					0x7B
#define KEY_ENT						BIT4				
#define KEY_NULL					0x00
#define KEY_LEFT					BIT1 					
#define KEY_RIGHT					BIT3	
#define KEY_UP						BIT0 
#define KEY_DOWN					BIT5 									
#define KEY_ESC						BIT6

#define KEY_ADD						(KEY_ESC | KEY_UP)		//..(ESC+UP)//组合键
#define KEY_DEC						(KEY_ESC | KEY_DOWN)	//..(ESC+DOWN)//组合键

#define KEY_LEFT_UP					(KEY_LEFT | KEY_UP)	//组合键
#define KEY_LEFT_DOWN				(KEY_LEFT | KEY_DOWN)	//组合键

#define KEY_RIGHT_UP_LEFT			(KEY_RIGHT | KEY_UP | KEY_LEFT)
#define KEY_RIGHT_UP				(KEY_RIGHT | KEY_UP)	//组合键
#define KEY_RIGHT_DOWN				(KEY_RIGHT | KEY_DOWN)	//组合键

#define KEY_LEFT_RIGHT				(KEY_RIGHT | KEY_LEFT)	//组合键
#define KEY_UP_DOWN					(KEY_UP | KEY_DOWN)	//组合键

#if(MT_HARDTYPE == HT_DF6203G)		//南网配变 与南网负控区别 配变没有遥控，没有左侧遥信小cpu 遥信由左侧小cpu改为cpu板子上的5路io口读取。
#undef  KEY_MASK
#define KEY_MASK					0x7F
#define KEY_PROGRAM					0x04				
//电池电压
#define MAX_BATV					550					// 最高可充电电池电压
#define BAT_V_1						450					// 1/4容量电池电压
#define BAT_V_2						470					// 2/4容量电池电压
#define BAT_V_3						510					// 3/4容量电池电压
#define BAT_V_FULL					530					// 满容量电池电压
#define BAT_V_LOW					410					// 电池电压低

//LED端口定义 
//..#define LED_ALARM					((PC(10)<<8)+0)		// 告警输出
#define LED_4851RX					((PC(15)<<8)+4)		// 4851接收指示
#define LED_4851TX					((PC(19)<<8)+5)		// 4851发送指示
#define LED_4852RX					((PC(7)<<8)+2)		// 4852接收指示
#define LED_4852TX					((PC(18)<<8)+3)		// 4852发送指示
#define LED_BEE						((PC(9)<<8)+1)		// 蜂鸣器输出

#define LED_RUN						((PC(0xFF)<<8))		// 运行灯控制(本次废弃不用,保留用于兼容应用程序)

//GPIO控制输出
#define GPIO_DOG					PB(31)				// 看门狗
#define MODULE_POWER				PC(29)				// 模块电源控制(低电平开机)	
#define MODULE_ON					PB(17)				// 模块开机(低电平1秒开机)
#define MODULE_RESET				PB(19)				// 模块复位(低电平复位)
//#if(FUNC_WIFI)
#define MODULE_RELOAD				PB(24)				// WIFI nReload管脚
//#endif
#define CHARGE						PC(4)				// 充电控制（CHARGE,CHARGE1同时为高电平时为电池充电）
#define CHARGE1						PC(12)				// 充电控制
#define LED_YK1					BIT0		// 轮次LED1输出
#define LED_YK2					BIT1		// 轮次LED2输出
#define LED_YK3					BIT2		// 轮次LED3输出
#define LED_YK4					BIT3		// 轮次LED4输出
#define LED_BD					BIT4		// 保电LED 输出
#define LED_PK					BIT5		// 功控LED 输出
#define LED_EK					BIT6		// 电控LED 输出
#define LED_ALM_MOUDULE			BIT7		// 模块告警灯
#define LED_ALARM					((PC(10)<<8)|0)		// 报警LED 输出
#define LED_ALARM_GX				((PC(10)<<8)+0)		// 告警输出,CPU板上
#define YK_ALARM					PA(5)				//告警遥控
#define YK_EXE_1					PA(29)				//遥控1
#define YK_EXE_2					PA(9)				//遥控2
#define YK_EXE_3					PA(7)				//遥控3
#define YK_EXE_4					PA(10)				//遥控4

#define YK_CHK_1					PA(28)				//遥控使能1
#define YK_CHK_2					PA(25)				//遥控使能2
#define YK_EXE						PA(26)				//遥控执行
//输入端口定义
#define VOL_PRE						PA(6)				//直流掉电检测
//..#define	MJC_TYPE					MJC_TYPE_RN8302		//8032
#define  ST105_RESET                PC(17)						//遥信模块复位(低电平有效)ST105_RESET_7  ????????????????

#if(MJC_TYPE == MJC_TYPE_RN8302)
#define RN8302_RESET				PC(20)				// 8032芯片复位(低电平有效)
#define RN8302_CHANNEL_CTL0			PA(8)				//CT检测功能时模拟开关通道选择0
#define RN8302_CHANNEL_CTL1			PA(11)				//CT检测功能时模拟开关通道选择1
#else
#define AT7022_RESET				PC(20)				//AT7022复位(低电平有效)
#endif
//输入端口定义
//..#define VOL_PRE						PA(6)				//直流掉电检测

//通讯模块
#define	MT_NULL						0xD6				//空模块
#define MT_MASK						0xD6				

#define MT_AT						0xC6				//响应AT的模块 实际应该为1
#define MT_NOAT						0x02				//不响应AT的模块
//#if(FUNC_WIFI)
#define MT_WIFI						0xC4				//WIFI模块
//#endif

#if(FUN_SMS_EXT	== YES) 
#define MNUM_SERIAL					7 
#define MRF_SMS						6					//短信驱动端口
#else
#define MNUM_SERIAL					6 
#endif
#define PORT_232WEIHU				0					//232维护
#define PORT_INFRARED				4					//远红外维护口	
#define MRF_PORT					5
//..#define PORT_YX					4					//遥信通讯端口   //..配变没有
//#define PORT_LPK					3					//数据采集器
#define PORT_LPK					4					//数据采集器
#define MAX_485_NUM					3

#define MAX_DWONPORT_NUM			3					//南网下行端口个数
#define MAX_YK_NUM					0					//最多遥控个数（为0代表禁止遥控功能）

////////////////////////////////////////////////////////////////////////////////////
#elif(MT_HARDTYPE == HT_DF6203E)	//南网负控配置	
#undef  KEY_MASK
#define KEY_MASK					0x7F
#define KEY_PROGRAM					0x04				
//电池电压
#define MAX_BATV					550					// 最高可充电电池电压
#define BAT_V_1						450					// 1/4容量电池电压
#define BAT_V_2						470					// 2/4容量电池电压
#define BAT_V_3						510					// 3/4容量电池电压
#define BAT_V_FULL					530					// 满容量电池电压
#define BAT_V_LOW					410					// 电池电压低

//LED端口定义 
//..#define LED_ALARM					((PC(10)<<8)+0)		// 告警输出
#define LED_4851RX					((PC(15)<<8)+4)		// 4851接收指示
#define LED_4851TX					((PC(19)<<8)+5)		// 4851发送指示
#define LED_4852RX					((PC(7)<<8)+2)		// 4852接收指示
#define LED_4852TX					((PC(18)<<8)+3)		// 4852发送指示
#define LED_BEE						((PC(9)<<8)+1)		// 蜂鸣器输出

#define LED_RUN						((PC(0xFF)<<8))		// 运行灯控制(本次废弃不用,保留用于兼容应用程序)

//GPIO控制输出
#define GPIO_DOG					PB(31)				// 看门狗
#define MODULE_POWER				PC(29)				// 模块电源控制(低电平开机)	
#define MODULE_ON					PB(17)				// 模块开机(低电平1秒开机)
#define MODULE_RESET				PB(19)				// 模块复位(低电平复位)
//#if(FUNC_WIFI)
#define MODULE_RELOAD				PB(24)				// WIFI nReload管脚
//#endif
#define CHARGE						PC(4)				// 充电控制（CHARGE,CHARGE1同时为高电平时为电池充电）
#define CHARGE1						PC(12)				// 充电控制
#define LED_YK1					BIT0		// 轮次LED1输出
#define LED_YK2					BIT1		// 轮次LED2输出
#define LED_YK3					BIT2		// 轮次LED3输出
#define LED_YK4					BIT3		// 轮次LED4输出
#define LED_BD					BIT4		// 保电LED 输出
#define LED_PK					BIT5		// 功控LED 输出
#define LED_EK					BIT6		// 电控LED 输出
#define LED_ALM_MOUDULE			BIT7		// 模块告警灯
#define LED_ALARM					((PC(10)<<8)|0)		// 报警LED 输出
#define LED_ALARM_GX				((PC(10)<<8)+0)		// 告警输出,CPU板上
#define YK_ALARM					PA(5)				//告警遥控
#define YK_EXE_1					PA(29)				//遥控1
#define YK_EXE_2					PA(9)				//遥控2
#define YK_EXE_3					PA(7)				//遥控3
#define YK_EXE_4					PA(10)				//遥控4

#define YK_CHK_1					PA(28)				//遥控使能1
#define YK_CHK_2					PA(25)				//遥控使能2
#define YK_EXE						PA(26)				//遥控执行
//输入端口定义
#define VOL_PRE						PA(6)				//直流掉电检测
//..#define	MJC_TYPE					MJC_TYPE_RN8302		//8032
#define  ST105_RESET                PC(17)						//遥信模块复位(低电平有效)ST105_RESET_7  ????????????????

#if(MJC_TYPE == MJC_TYPE_RN8302)
#define RN8302_RESET				PC(20)				// 8032芯片复位(低电平有效)
#define RN8302_CHANNEL_CTL0			PA(8)				//CT检测功能时模拟开关通道选择0
#define RN8302_CHANNEL_CTL1			PA(11)				//CT检测功能时模拟开关通道选择1
#else
#define AT7022_RESET				PC(20)				//AT7022复位(低电平有效)
#endif
//输入端口定义
//..#define VOL_PRE						PA(6)				//直流掉电检测

//通讯模块
#define	MT_NULL						0xD6				//空模块
#define MT_MASK						0xD6				

#define MT_AT						0xC6				//响应AT的模块 实际应该为1
#define MT_NOAT						0x02				//不响应AT的模块
//#if(FUNC_WIFI)
#define MT_WIFI						0xC4				//WIFI模块
//#endif

#if(FUN_SMS_EXT	== YES) 
#define MNUM_SERIAL					8 
#define MRF_SMS						7					//短信驱动端口
#else
#define MNUM_SERIAL					7 
#endif
#define PORT_232WEIHU				0					//232维护
#define PORT_INFRARED				5					//远红外维护口	
#define MRF_PORT					6
#define PORT_YX						4					//遥信通讯端口
#define PORT_LPK					4					//数据采集器
#define MAX_485_NUM					3

#define MAX_DWONPORT_NUM			3					//南网下行端口个数
#define MAX_YK_NUM					5					//最多遥控个数（为0代表禁止遥控功能）
#elif(MT_HARDTYPE == HT_DF6203F)	//南网集中器特殊配置	
#undef  KEY_MASK
#define KEY_MASK					0x7F				//多了一个编程键	
//电池电压
#define MAX_BATV					550					// 最高可充电电池电压
#define BAT_V_1						450					// 1/4容量电池电压
#define BAT_V_2						470					// 2/4容量电池电压
#define BAT_V_3						510					// 3/4容量电池电压
#define BAT_V_FULL					530					// 满容量电池电压
#define BAT_V_LOW					410					// 电池电压低

//LED端口定义 
#define LED_ALARM					((PC(10)<<8)+0)		// 告警输出
#define LED_4851RX					((PC(15)<<8)+4)		// 4851接收指示
#define LED_4851TX					((PC(19)<<8)+5)		// 4851发送指示
#define LED_4852RX					((PC(7)<<8)+2)		// 4852接收指示
#define LED_4852TX					((PC(18)<<8)+3)		// 4852发送指示
#define LED_BEE						((PC(9)<<8)+1)		// 蜂鸣器输出

#define LED_RUN						((PC(0xFF)<<8))		// 运行灯控制(本次废弃不用,保留用于兼容应用程序)

//GPIO控制输出
#define GPIO_DOG					PB(31)				// 看门狗
#define MODULE_POWER				PC(29)				// 模块电源控制(低电平开机)	
#define MODULE_ON					PB(17)				// 模块开机(低电平1秒开机)
#define MODULE_RESET				PB(19)				// 模块复位(低电平复位)
//#if(FUNC_WIFI)
#define MODULE_RELOAD				PB(24)				// WIFI nReload管脚
//#endif
#define CHARGE						PC(4)				//充电控制（CHARGE,CHARGE1同时为高电平时为电池充电）
#define CHARGE1						PC(12)				//充电控制
#define PLC_SET						PA(27)				//MAC设置(低电平有效)
//..#define ZB_RESET					PC(20)				//载波复位/遥控模块复位(低电平有效)
#define ZB_RESET					PC(17)						//遥信模块复位(低电平有效)ST105_RESET_7  ????????????????

#define KEY_PROGRAM					0x04
//...
#define SIM_HEAT					PB(25)				// SIM卡加热(低电平禁止加热)
#define LCD_HEAT					PC(24)				//液晶加热控制(高电平加热)
#define ESAM_PW_EN2					PA(8)				//ESAM电源控制
#define ATT7022_SEL					PA(10)				//7022模式选择寄存器
#define ESAM_DATA_EN				PA(5)				//ESAM通讯口使能 0-使能导通 1-不导通(与ESAM电源控制配合)
//输入端口定义
#define VOL_PRE						PA(6)				//直流掉电检测

//通讯模块
#define	MT_NULL						0xD6				//空模块
#define MT_MASK						0xD6				

#define MT_AT						0xC6				//响应AT的模块 实际应该为1
#define MT_NOAT						0x02				//不响应AT的模块
//#if(FUNC_WIFI)
#define MT_WIFI						0xC4				//WIFI模块
//#endif

#if(FUN_SMS_EXT	== YES) 
#define MNUM_SERIAL					8 
#define MRF_SMS						7					//短信驱动端口
#else
#define MNUM_SERIAL					7 
#endif
#define MRF_PORT					6
#define PORT_232WEIHU				0					//232维护
#define PORT_INFRARED				5					//远红外维护口	
#define PORT_ZB						4

#define MAX_485_NUM					3

#define MAX_DWONPORT_NUM			4					//南网下行端口个数
#define MAX_YK_NUM					0					//最多遥控个数（为0代表禁止遥控功能）
#elif(MT_HARDTYPE == HT_DF6203D)//国网集中器
//电池电压
#define MAX_BATV					580					//最高可充电电池电压
#define BAT_V_1						510					//1/4容量电池电压
#define BAT_V_2						530					//2/4容量电池电压
#define BAT_V_3						550					//3/4容量电池电压
#define BAT_V_FULL					570					//满容量电池电压
#define BAT_V_LOW					500					//电池电压低

//LED端口定义 
#define LED_ALARM					((PC(7)<<8)+0)		// 告警输出
#define LED_BEE						((PC(9)<<8)+1)		// 蜂鸣器输出
#define LED_4851RX					((PC(15)<<8)+4)		// 4851接收指示
#define LED_4851TX					((PC(18)<<8)+5)		// 4851发送指示
#define LED_4852RX					((PC(17)<<8)+2)		// 4852接收指示
#define LED_4852TX					((PC(19)<<8)+3)		// 4852发送指示
#define LED_RUN						((PC(10)<<8)+6)		// 运行灯控制

//GPIO控制输出
//.#define IRD_EN					PB(16)				//
#define GPIO_DOG					PB(31)				// 看门狗
#define SIM_HEAT					PB(25)				// SIM卡加热(低电平禁止加热)
#define MODULE_POWER				PB(24)				// 模块电源控制(低电平开机)	
#define MODULE_ON					PB(17)				// 模块开机(低电平1秒开机)
#define MODULE_RESET				PB(19)				// 模块复位(低电平复位)
#define CHARGE						PC(4)				//充电控制（CHARGE,CHARGE1同时为高电平时为电池充电）
#define CHARGE1						PC(12)				//充电控制
#define PLC_SET						PA(27)				//MAC设置(低电平有效)
#define ZB_RESET					PC(20)				//遥控模块复位(低电平有效)

#define AT7022_RESET				PC(21)				//AT7022复位(低电平有效)

#define LCD_HEAT					PC(24)				//液晶加热控制(高电平加热)
#define ESAM_PW_EN2					PA(8)				//ESAM电源控制
#define ATT7022_SEL					PA(10)				//7022模式选择寄存器
#define ESAM_DATA_EN				PA(5)				//ESAM通讯口使能 0-使能导通 1-不导通(与ESAM电源控制配合)
//输入端口定义
#define VOL_PRE						PA(6)				//直流掉电检测

//通讯模块
#define	MT_NULL						9					//空模块
#define MT_MASK						0x09				//取YXD的高5位
#define MT_AT						0x01				//响应AT的模块 实际应该为1
#define MT_NOAT						0					//不响应AT的模块

#if(FUN_SMS_EXT	== YES) 
#define MNUM_SERIAL					7 
#define MRF_SMS						6					//短信驱动端口
#else
#define MNUM_SERIAL					6 
#endif
#define MRF_PORT					5
#define PORT_232WEIHU				0					//232维护
#define PORT_INFRARED				4					//远红外维护口	

#define MJC_TYPE					MJC_TYPE_RN8302
#define KEY_PROGRAM					KEY_UP_DOWN
#define MAX_YK_NUM					0					//最多遥控个数（为0代表禁止遥控功能）
#endif

//面板指示灯定义
#ifndef LED_YK1_RED
#define LED_YK1_RED					0					//遥控轮次1红灯
#endif
#ifndef LED_YK1_GREEN
#define LED_YK1_GREEN				0					//遥控轮次1绿灯
#endif
#ifndef LED_YK2_RED
#define LED_YK2_RED					0					//遥控轮次2红灯
#endif
#ifndef LED_YK2_GREEN
#define LED_YK2_GREEN				0					//遥控轮次2绿灯
#endif
#ifndef LED_PK
#define	LED_PK						0					//功控指示灯
#endif
#ifndef LED_EK
#define	LED_EK						0					//电控指示灯	
#endif
#ifndef LED_BD	
#define	LED_BD						0					//保电指示灯
#endif
#define LEDMASK						(LED_YK1_RED|LED_YK1_GREEN|LED_YK2_RED|LED_YK2_GREEN|LED_PK|LED_EK|LED_BD)

#ifndef MAX_DWONPORT_NUM
#define	MAX_DWONPORT_NUM			3					//集中器下行通信模块参数最大数（wbw）
#endif
//485端口
#ifndef MAX_485_NUM		
#define MAX_485_NUM					2
#endif

#ifndef PORT_ZB
#define PORT_ZB						0xFE	
#endif

//交采
#if(MJC_TYPE==MJC_TYPE_RN8302)
#define	NEW_CAL_I			2500//作为大角度校准点
#define CAL_I_L				300
#else 
#define	NEW_CAL_I					2500	//作为大角度校准点
#define NEW_CAL_I_GAIN				2500
#define CAL_I_L						1000
#endif

#ifndef LCD_DRV
#define LCD_DRV						LCD_DRV_160X160_1698//(可用配置见__def.h)
#endif

//具体配置
#if(LCD_DRV	== LCD_DRV_160X160_1698)
#define MTP_LCD						MLCD_160X160
#endif

#if(MTP_LCD	== MLCD_160X160)
#define MLCD_WIDTH					160		//长
#define MLCD_HEIGHT					160		//宽
#endif

//交采
#if(MTP_JC == MJC_33)
	#define	NEW_CAL_VOL				100
#elif(MTP_JC == MJC_34_57)
	#define	NEW_CAL_VOL				60
#else
	#define	NEW_CAL_VOL				220
#endif

//ESAM芯片类型
#ifndef ESAM_TP
#if(MD_GB2008)
#define ESAM_TP						ESAM_GDW//ESAM芯片
#else
#define ESAM_TP						ESAM_NULL//ESAM芯片
#endif
#endif
	
#define	AD_CLOCK_VOLT				0
#define	AD_BAT_VOLT					1	
#define	AD_ZL_DATA					3	//原来是2 现2改为LCD加热，此去掉
#define AD_LCD_VOLT					2

#define EEPROM_BAK_OFFSET			1024				//参数备份偏移
//脉冲参数
#define	EEPROM_PULSE_PARA_SIZE		80
#define	EEPROM_PULSE_PARA			0
//接收脉冲个数
#define	EEPROM_PULSE_SIZE			32
#define EEPROM_PULSE				(EEPROM_PULSE_PARA+EEPROM_PULSE_PARA_SIZE)
//脉冲电度	
#define	EEPROM_PULSEDD_SIZE			64
#define EEPROM_PULSEDD				(EEPROM_PULSE+EEPROM_PULSE_SIZE)
#if(MJC_TYPE==MJC_TYPE_RN8302)
//交流采样参数
#define EEPROM_JC8302_SIZE		320	
#define EEPROM_JC8302			(EEPROM_PULSEDD+EEPROM_PULSEDD_SIZE)
//交流采样扩充参数
#define EEPROM_JC8302EX_SIZE	64	
#define EEPROM_JC8302EX			(EEPROM_JC8302+EEPROM_JC8302_SIZE)
//总加组剩余电量
#define	EEPROM_GRPSTM_SIZE		48
#define EEPROM_LEFTDD_SIZE		6
#define	EEPROM_GRPSTM			(EEPROM_JC8302EX+EEPROM_JC8302EX_SIZE)
#else
//交流采样参数
#define EEPROM_JC7022_SIZE			320	
#define EEPROM_JC7022				(EEPROM_PULSEDD+EEPROM_PULSEDD_SIZE)
//交流采样扩充参数
#define EEPROM_JC7022EX_SIZE		64	
#define EEPROM_JC7022EX				(EEPROM_JC7022+EEPROM_JC7022_SIZE)
//总加组剩余电量	
#define	EEPROM_GRPSTM_SIZE			48
#define EEPROM_LEFTDD_SIZE			6
#define	EEPROM_GRPSTM				(EEPROM_JC7022EX+EEPROM_JC7022EX_SIZE)
#endif
//液晶对比度	
#define EEPROM_LCD160_SIZE			16
#define EEPROM_LCD160				(EEPROM_GRPSTM+EEPROM_GRPSTM_SIZE)
//OEM标识，便于UBOOT选择启动页面
#define EEPROM_OEMFLAG_SIZE			16
#define EEPROM_OEMFLAG				(EEPROM_LCD160+EEPROM_OEMFLAG_SIZE)

//用于车间调试_Start	
#define EEPROM_DEBUGTEST_SIZE		16
#define EEPROM_DEBUGTEST			(EEPROM_OEMFLAG+EEPROM_OEMFLAG_SIZE)

#define EEPROM_APPTEST_SIZE			16
#define EEPROM_APPTEST				(EEPROM_DEBUGTEST+EEPROM_DEBUGTEST_SIZE)
	
//用于记录最后一次运行时间
#define EEPROM_RECTIME_SIZE     	16
#define EEPROM_RECTIME				(EEPROM_APPTEST+EEPROM_APPTEST_SIZE)
	
//用于记录系统配置信息(64字节 60字节数据4字节校验)
#define EEPROM_SYSAPPCFG_SIZE  		64
#define EEPROM_SYSAPPCFG			(EEPROM_RECTIME+EEPROM_RECTIME_SIZE)

#define EEPROM_END					(EEPROM_SYSAPPCFG+EEPROM_SYSAPPCFG_SIZE)	
			
#if(EEPROM_END > 1024)
ERROR "EEPROM长度太长"	
#endif
//用于车间调试_End
//---------------------------------------------------------------------
#endif

