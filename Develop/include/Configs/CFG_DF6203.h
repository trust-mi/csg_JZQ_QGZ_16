///////////////////////////////////////////////////////////////
//	文 件 名 :CFG_DF6203.h
//	文件功能 :软件平台功能配置 
//	作    者 : 蒋剑跃
//	创建时间 : 2015年3月20日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#ifndef _DF6203_CONFIG_H_
#define _DF6203_CONFIG_H_

#define MFUN_GYWATCH			YES		//功能—规约报文查看 2K
#define MFUN_MSG				YES		//消息功能

#if(MT_MODULE == MT_DF6203_JZQ)
	#if(MD_CSG2015)
		#define MAX_YX_INPUT			0		//最多遥信输入路数
	#else
		#define MAX_YX_INPUT			5		//最多遥信输入路数
	#endif
	#define MAX_PULSE_INPUT			0
#elif(MT_MODULE == MT_DF6203_FK)
	#if(MD_CSG2015)
		#define MAX_YX_INPUT			5		//最多遥信输入路数
	#else
		#define MAX_YX_INPUT			5		//最多遥信输入路数
	#endif
	#define MAX_PULSE_INPUT				4
#elif(MT_MODULE == MT_DF6204)
	#if(MD_CSG2015)
	 #define MAX_YX_INPUT				6		//最多遥信输入路数
	 #define MAX_PULSE_INPUT			5
	#else
	 #define MAX_YX_INPUT				5		//最多遥信输入路数
	 #define MAX_PULSE_INPUT			4
	#endif
#endif

//液晶显示配置
#define BAR_WIDTH				7		//状态条宽度(点阵)
#define BAR_HEIGHT				7		//状态条高度
#define MLCD_BAR				YES		//控制条
#define MLCD_CHKBOX				YES		//复选框控件
#define MLCD_EDIT				YES		//编辑框控件
#define MLCD_KEYBOARD			YES		//键盘控件
#define MLCD_LIST				YES		//列表框控件
#define MLCD_MSGBOX				YES		//消息框控件
#define MLCD_SELECTBOX			YES		//选择框控件
#if(MD_CSG2015)
#define	MP_STARTNO				0		//最小有效测量点号
#define MENUS_SIZE				30		//lcd菜单个数
//南网只有一个总加，但为区分功率控和电量控，用2个总加组识别
#define GRP_PK					1		//功控用总加组号
#define GRP_EK					2		//电控用总加组号
#elif(MD_GB2008)
#define	MP_STARTNO				1		//最小有效测量点号
#define MENUS_SIZE				25
#endif

#if(MD_CSG2015)
 #ifndef	HAVE_CI_FV
	#define HAVE_CI_FV	YES
 #endif
#endif

//默认关闭级联功能
#ifndef MJL_PORT
#define MJL_PORT				0
#endif

//表计配置
//分费率支持
#ifndef MAX_ENERGY_PHASE
 #define MAX_ENERGY_PHASE		4
#endif
// 启动功率，单位瓦特，保留3位小数，固定为1.1瓦特 
#define STD_CURR				1.5		//互感器电流
#define RATING_I				5
#if( (MTP_JC == MJC_33) || (MTP_JC == MJC_34_57))
#ifndef PULSE_CONST
#define PULSE_CONST				16000
#endif
#ifndef	PULSE_CONST_RACTIVE
#define PULSE_CONST_RACTIVE		PULSE_CONST	
#endif 
#else
#ifndef PULSE_CONST
#define PULSE_CONST				5000
#endif
#ifndef	PULSE_CONST_RACTIVE
#define PULSE_CONST_RACTIVE		PULSE_CONST	
#endif 
#endif
#define DD1_PULSE_NUM		(PULSE_CONST/100)//一个字的脉冲个数

#ifndef P_QIAN_DONG			//暂时按1.5(6)的表配置，如果有客户用5(10)的再客户配置中再配置
#define P_QIAN_DONG				495		//1.5(6)的表，启动电流为1.5毫安，防潜电流为0.75毫安，则功率为0.00075*220*3=0.495瓦特
#endif

#ifndef CURR_ZERO			//暂时按1.5(6)的表配置，如果有客户用5(10)的再客户配置中再配置
#define CURR_ZERO				15		//1.5(6)的表，启动电流为1.5毫安
#endif

#if(MTP_JC==MJC_34_57)
	#define START_POWER			86		//1.5(6)的表，启动电流为1.5毫安，电压220V,则单相启动功率为0.0015*57=0.086瓦特 
	#define STD_VOL				57		//额定电压
	#define Nb_ABC				3		//三相四线是三相相加得出总功率
#elif(MTP_JC==MJC_34_220)
	#ifndef START_POWER
		#define START_POWER		330		//1.5(6)的表，启动电流为1.5毫安，电压220V,则单相启动功率为0.0015*220=0.33瓦特 
	#endif
	#define STD_VOL				220		//额定电压
	#define Nb_ABC				3		//三相四线是三相相加得出总功率
#elif(MTP_JC==MJC_33)
	#ifndef START_POWER
		#define START_POWER		150		//1.5(6)的表，启动电流为1.5毫安，电压100V,则单相启动功率为0.0015*100=0.15瓦特 
	#endif
	#define STD_VOL				100		//额定电压
	#define Nb_ABC				2		//三相三线是两相相加得出总功率
#endif

//系统端口的主规约
#if(MD_GB2008)
#define	MD_BASEUSER				MSYSGY_GB2008
#elif(MD_CSG2015)
#define	MD_BASEUSER				MSYSGY_CSG2015
 #if(MT_MODULE == MT_DF6203_JZQ)
	#define LCD_SHOW_MODE		LSM_CSG_CON
 #elif(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)	
	#define LCD_SHOW_MODE		LSM_CSG_LCT
 #endif
#endif

#define MAX_SLAVE_GYNO			10		//最大从站规约号

#if(MOS_MSVC)
//485维护端口(0时禁止)
	#ifndef PORT_485WH
	#define PORT_485WH				3
	#endif
#else
	#ifndef PORT_485WH
	#define PORT_485WH				3
	#endif
#endif
//485口维护波特率
#ifndef PORT_485WH_BAUD
#define PORT_485WH_BAUD			9600//2400
#endif

//软件平台缺省开放规约
#ifndef MD_MWS30
#define MD_MWS30				YES     
#endif

#ifndef MD_MWS645
#define MD_MWS645				YES     
#endif
//南网负控左模块
#ifndef MD_LPK101
#define MD_LPK101				NO
#endif

#ifndef MD_XDLT645
#define MD_XDLT645				YES
#endif

#ifndef MD_GB2008
#define MD_GB2008				NO
#endif

#ifndef MD_CSG2015
#define MD_CSG2015				NO
#endif

#if(MD_GB2008)
 #ifndef	HAVE_CI_FV
	#define HAVE_CI_FV	NO
 #endif
#endif

#if(HAVE_CI_FV == YES)
	#define	CI_NUM				40
#else
	#define	CI_NUM				8
#endif
#define	YC1_NUM					18
#define YC2_NUM					16	

//时段在线功能
#ifndef MFUN_PERIOD_ONLINE
#define MFUN_PERIOD_ONLINE		NO
#endif

//短信支持
#ifndef FUN_SMS				
#define FUN_SMS					YES
#endif
#ifndef FUN_SMS_EXT					//浙江短信扩展
#define FUN_SMS_EXT				NO
#endif
#endif
