///////////////////////////////////////////////////////////////
//	文 件 名 :UsrCustomCfg.h
//	文件功能 :特殊用户配置
//	作    者 : 蒋剑跃
//	创建时间 : 2015年3月20日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#ifndef _USR_CUSTOM_CFG_H_
#define _USR_CUSTOM_CFG_H_
#include "_def.h"
#include "module.h"
#include "UserCfg.h"

//国标规约类型
#define GB_DLT698		2	//DLT698.41规约
#define GB_FK376_1		3	//376.1规约

//遥控输出模式
#define MODE_YK_PULSE	0	//遥控输出为脉冲方式
#define MODE_YK_IO		1	//遥控输出为IO方式
//LCD显示方案(负控)
#define LSM_0			0	//标准显示方案
#define LSM_1			1	//显示方案1（华北测试界面）
//LCD显示方案（集中器）
#define LSM_6			6	//显示方案1(重庆方案)
#define LSM_7           7   //青海、江苏
#define LSM_8           8   //北京
#define LSM_STD         9   //新规范标准界面

#define	MD_SK645		NO
///////////////////////////////////////////////////////////////
//	函 数 名 : 广东用户配置
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2015年1月23日
//	返 回 值 : 
//	参数说明 : MUSER == MAR_HU_BEI
///////////////////////////////////////////////////////////////
#if(MUSER == MAR_GUANG_DONG)
#define FUN_SMS					YES
#define	FUN_SMS_EXT				YES
#if(MTP_JC)
#define	MJC_TYPE				MJC_TYPE_RN8302
//..#define	MJC_TYPE				MJC_TYPE_ATT7022
#endif
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : 广西用户配置
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2017年1月11日
//	返 回 值 : 
//	参数说明 : 
///////////////////////////////////////////////////////////////
#if(MUSER == MAR_GUANG_XI)
#define FUN_SMS					YES
#define	FUN_SMS_EXT				YES
#if(MTP_JC)
#define	MJC_TYPE				MJC_TYPE_RN8302
#endif
#endif
///////////////////////////////////////////////////////////////
//	函 数 名 : 贵州用户
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 张东
//	时    间 : 2016年3月11日
//	返 回 值 : 
//	参数说明 : 
///////////////////////////////////////////////////////////////
#if(MUSER == MAR_GUI_ZHOU) 
#define FUN_SMS				YES
	#if(MT_MODULE == MT_DF6203_JZQ)
		#define FUNC_AUTOMATER		YES
		#define SAFETYMODULE		NO
	#endif
#endif

///////////////////////////////////////////////////////////////
//	标准配置方案
//	功    能 : 无谐波电压、电流,2路脉冲输入，4路遥信输入,无级联功能、有交采(带计量功能)
//	备    注 : 160X160液晶、标准国家电网376.1规约、东方标准显示界面
//	备    注 : 8个测量点,8个总加组,100个上行任务,2路遥控,30天（15分钟曲线数据）
//	红外口波特率-1200偶校验 第8路为门节点遥信,232维护口（PS2）波特率9600偶校验
//	有功控、电控功能(DF6203,df6204无此功能)
//	作    者 : jjy
//	时    间 : 2011年1月7日
///////////////////////////////////////////////////////////////
#ifndef FUNC_AUTOMATER		//自动搜表
#define FUNC_AUTOMATER		NO
#endif

#ifndef SAFETYMODULE		//安全模块
#define SAFETYMODULE		NO
#endif

#ifndef	HIS_ST_SAVETIME		//存储时刻（招测日或月的下一天0:00）
#define HIS_ST_SAVETIME		YES
#endif
#ifndef ACD_0_KELU			   //..南网规约里有对ACD的要求，即如果是0则不带告警，1带告警，但附加域里没有事件计数器。但科陆主站如果ACD=1还判断计数器，因此这里ACD=0；
#define ACD_0_KELU			YES
#endif

#ifndef MAX_ALM_NUM
#define MAX_ALM_NUM			400
#endif

#ifndef MAX_EVENT_NUM
#define MAX_EVENT_NUM		256
#endif


#ifndef FUNC_POWERDWNCHK
#define FUNC_POWERDWNCHK	YES
#endif

//默认电能表事件主动上报关闭
#ifndef FUNC_METEREVENT
#define FUNC_METEREVENT		NO 
#endif

//默认曲线密度可设置功能关闭 zhj 2014.8.14
#ifndef FUNC_CURDENSITY
#define FUNC_CURDENSITY		NO 
#endif

//默认抄负荷曲线功能关闭
#ifndef FUN_CURVEFRZ_MET
#define FUN_CURVEFRZ_MET	NO 
#endif

#ifndef MD_JC
#define MD_JC				YES
#endif

#ifndef MD_SDLT645
#define MD_SDLT645			NO
#endif

//英文液晶
#ifndef LCD_EN
#define LCD_EN			    NO
#endif

//巡显开放
#ifndef CYCLE_DISP
#define CYCLE_DISP			YES
#endif

//谐波功能打开 //南网谐波是存在问题的。
#ifndef SEL_DEAL_HARMONY	
#define SEL_DEAL_HARMONY	YES
#endif

#if(MTP_JC)
#ifndef	MJC_TYPE
#define	MJC_TYPE			MJC_TYPE_RN8302 
#endif
#endif

#ifndef MT_START_PULSE
#define MT_START_PULSE		2
#endif

#ifndef MFUN_JL
#define MFUN_JL				YES
#endif

#ifndef MTP_JC			
#define MTP_JC				MJC_NULL
#endif

#if(MTP_JC)
#define MDB_METER			YES
#else
#undef	MDB_METER		
#define MDB_METER			YES
#endif

#ifndef MTP_LCD
#define MTP_LCD				MLCD_160X160
#endif

#ifndef MD_CSG2015
#define MD_CSG2015			NO
#endif

#if MD_CSG2015
#undef	MD_GB2008
#define MD_GB2008			NO
#endif
#else
#ifndef MD_GB2008
#define MD_GB2008			NO
#endif

#ifndef GB_RULE
#define GB_RULE				GB_FK376_1
#endif

#ifndef GB_USER
#define GB_USER				GB_STANDARD
#endif

#ifndef LCD_SHOW_MODE
#define LCD_SHOW_MODE		LSM_CSG_CON
#endif

#ifndef	MAX_GRP_NUM
#define	MAX_GRP_NUM			2
#endif



#ifndef	AI_SAVE_STEP
#define	AI_SAVE_STEP		15
#endif

#ifndef	DAYS_SAVE
#define	DAYS_SAVE			62
#endif

#ifndef	MONS_SAVE
#define	MONS_SAVE			12	//固定
#endif

#ifndef MLCD_CURVE
#define MLCD_CURVE			NO
#endif

//以15分钟为存贮间隔,数据存贮的天数
#ifndef	FLASH_SAVE_DAYS
#define FLASH_SAVE_DAYS		10
#endif

//曲线数据存贮点数 zhj 2014.8.14
#define CURV_POINT_NUM		(FLASH_SAVE_DAYS*96)	

#ifndef	LOAD_SAVE_DAYS
#define LOAD_SAVE_DAYS		5		//0x0610xxxx相关数据存5天
#endif

#ifndef UPDATE_DATA_REVERSE    
#define UPDATE_DATA_REVERSE  YES    //默认升级数据倒序处理（AFN:0F 文件传输)
#endif
 
#ifndef	SCIBAUD
#define	SCIBAUD				1200
#endif
#ifndef	SCI_FLAG
#define SCI_FLAG			0x60	//偶校验
#endif
#ifndef YX_DOOR						//门节点遥信(缺省第8路)
#define YX_DOOR				8
#endif
#ifndef RS232_BAUD
#define RS232_BAUD			9600
#endif

#ifndef MFK_EK
#define	MFK_EK				NO		//有电控功能
#endif

#ifndef MFK_PK
#define	MFK_PK				NO		//有功控功能
#endif
#ifndef MODE_YK
#define MODE_YK				MODE_YK_PULSE
#endif

#ifndef FUNC_CHECKDAYFRZTIME
#define FUNC_CHECKDAYFRZTIME	YES
#endif

//默认向前补2天
#ifndef MAX_BUCAI_DAYS
#define MAX_BUCAI_DAYS			1	
#endif

//默认日冻结数据6轮没有采到后，开始采集实时数据
#ifndef MAX_BUCAI_ROUND
#define MAX_BUCAI_ROUND			5		
#endif



//浙江用户最多允许载波表对时个数
#ifndef MAX_SETTIME_ZBMETER_OF_DAY
#define MAX_SETTIME_ZBMETER_OF_DAY		30 
#endif

#if(MAX_SETTIME_ZBMETER_OF_DAY > 30)
ERROR "载波日对时个数太多，系统异常!!!"
#endif

//国网用户配置
#define GB_STANDARD		0		//国标规约标准用户
#define GB_SHAN_XI		4		//山西国标规约用户
#define GB_HU_BEI		5		//湖北国标规约用户


#define PT_4851			2	

#endif //_USR_CUSTOM_CFG_H_

