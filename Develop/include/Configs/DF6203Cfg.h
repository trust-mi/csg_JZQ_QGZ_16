 ///////////////////////////////////////////////////////////////
//	文 件 名 :DF6203Cfg.h
//	文件功能 :具体模块软件配置
//	作    者 : jjy
//	创建时间 : 2008年3月28日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "UsrCustomCfg.h"
#ifndef _DF6203CFG_H_
#define _DF6203CFG_H_

//缺省升级文件名
#ifndef FILE_UPDATE			
#define FILE_UPDATE						"df6203c"
#endif

#define MLCDMODE						MLM_NORMAL

//最多上行任务配置个数
#ifndef	MAX_FKTASK_NUM
#define	MAX_FKTASK_NUM					32
#endif


#if(MT_MODULE == MT_DF6204)
#define DESK_SHOW_NAME					"南网配变终端"
#ifndef MAX_MULTIMETER_NUM				//多功能电表（全功能所有数据）
#define MAX_MULTIMETER_NUM				16
#endif
#ifndef MAX_ZBMULTIMETER_NUM			//载波多功能电表
#define MAX_ZBMULTIMETER_NUM			0
#endif
#ifndef MAX_SINGLEPHASEMETER_NUM		//单相电表
#define MAX_SINGLEPHASEMETER_NUM		0
#endif
#if(MD_GB2008)
#define	MAX_GRP_NUM						8
#elif(MD_CSG2015)//南网规约默认就2个总加组
#define	MAX_GRP_NUM						2
#endif
#elif(MT_MODULE == MT_DF6203_FK)		//负控配置
#define DESK_SHOW_NAME					"负荷管理终端"
#ifndef MAX_MULTIMETER_NUM				//多功能电表（全功能所有数据）
#define MAX_MULTIMETER_NUM				16
#endif
#ifndef MAX_ZBMULTIMETER_NUM			//载波多功能电表
#define MAX_ZBMULTIMETER_NUM			0
#endif
#ifndef MAX_SINGLEPHASEMETER_NUM		//单相电表
#define MAX_SINGLEPHASEMETER_NUM		0
#endif
#if(MD_GB2008)
#define	MAX_GRP_NUM						8
#elif(MD_CSG2015)//南网规约默认就2个总加组
#define	MAX_GRP_NUM						2
#endif
//集中器配置
#elif(MT_MODULE == MT_DF6203_JZQ)				
#define DESK_SHOW_NAME					"低压集抄集中器"
//南网集中器表数据基本配置
#if(MD_CSG2015)
#define MAX_MULTIMETER_NUM				9
#define MAX_ZBMULTIMETER_NUM			200
#define MAX_SINGLEPHASEMETER_NUM		800
#endif

#ifndef MAX_MULTIMETER_NUM				//多功能电表（全功能所有数据）
#define MAX_MULTIMETER_NUM				9
#endif
#ifndef MAX_ZBMULTIMETER_NUM			//载波多功能电表
#define MAX_ZBMULTIMETER_NUM			200
#endif
#ifndef MAX_SINGLEPHASEMETER_NUM		//单相电表
#define MAX_SINGLEPHASEMETER_NUM		800
#endif
#endif

//系统中所有的测量点个数
#define MAX_MP_NUM						(MAX_MULTIMETER_NUM+MAX_ZBMULTIMETER_NUM+MAX_SINGLEPHASEMETER_NUM)

//无功补偿用电容器个数
#ifndef MAX_CAP_NUM
#define MAX_CAP_NUM						0
#endif

#if(MTP_JC != MJC_NULL)
#undef  MD_SDLT645
#define MD_SDLT645						YES		//S645
#else
#undef  MD_SDLT645
#define MD_SDLT645						NO		//S645
#endif

//电表对终端对时
#ifndef SETTIME_FROM_METER
#define SETTIME_FROM_METER				NO
#endif
//采集配置表
#if(MD_CSG2015)
#define	MAX_CJCFG_NUM					6
#undef FUNC_POWERDWNCHK
#define FUNC_POWERDWNCHK				NO
#elif(MD_GB2008)
//485 1口起始定义
#define PORT_GB2008_4851				2
#endif


#ifndef MAX_CAL_NUM
#define MAX_CAL_NUM						8
#endif
#endif//结束
