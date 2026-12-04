 ///////////////////////////////////////////////////////////////
//	文 件 名 :CSPGP2015TDef.h
//	文件功能 :南网规约类型定义
//	作    者 :YBJ
//	创建时间 :2015.3.2
//	项目名称 :
//	操作系统 :Linux
//	备    注 :
//			  T(Type)类型。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSGP2015TDef_H
#define _CSGP2015TDef_H

#if(MOS_LINUX)
#define INLINE inline			//GCC编译器的内联优化关键字
#elif(MOS_MSVC)
#define INLINE
#endif

//AFN定义
typedef enum AFN_TYPE {
	AT_AFN_NONE = -1,
	AT_AFN_00 = 0x0,			//确认		
	AT_AFN_02 = 0x02,			//链路接口检测
	AT_AFN_04 = 0x04,			//写参数
	AT_AFN_06 = 0x06,			//身份认证及密钥协商	
	AT_AFN_0A = 0x0A,			//读参数
	AT_AFN_0C = 0x0C,			//读当前数据
	AT_AFN_0D = 0x0D,			//读历史数据
	AT_AFN_0E = 0x0E,			//读事件记录
	AT_AFN_0F = 0x0F,			//文件传输
	AT_AFN_10,					//中继转发
	AT_AFN_12 = 0x12,			//读任务数据
	AT_AFN_13,					//读告警数据
	AT_AFN_14,					//级联数据
	AT_AFN_15,					//用户自定义数据
	ATE_UNIT_ID, ATE_EC, ATE_PW, //方便程序编程增加，但不是真正的AFN TYPE
	ATE_Tp, ATE_TAIL,ATE_EDC,
	ATE_APPHEADER,				//应用首部头
	ATE_DA,						//信息点标识
	ATE_DI,						//数据标识
	ATE_RATECNT,				//RATCENT代表费率数
	ATE_DTIME,					//DTIME代表单个时间戳（数据时间1）
	ATE_DTYMDHM,				//YMDHM时间戳
	ATE_DTFIELD,				//DTFIELD代表0D下行时间域(包括数据时间1、2和数据密度)
	ATE_DDENSITY,				//DDENSITY代表数据密度
	ATE_0DCONTCNT			    //0D内容数
} AFN_TYPE;

typedef enum FRAME_RESULT{ 
	FR_ERR, 
	FR_NOT_START_FLAG, 
	FR_LEN_NOT_EQUAL, 
	FR_NOT_END_FLAG,
	FR_LESS, 
	FR_OK 
} FRAME_RESULT;

typedef enum FILEPROPERTIE{ 
	FILE_TERMINAL_UPDATE	= 0x00,	//终端升级文件
	FILE_TERMINAL_NORMAL,			//终端普通文件 
	FILE_REMOTE_UPDATE,				//远程通信模块文件

	FILE_CLEAR_UPDATE		= 0x0F,	//清除正在传输的文件

	FILE_LOCAL_UPDATE		= 0x11,	//集中器本地通信模块文件
	FILE_NODE_UPDATE,				//从节点本地通信模块文件
	FILE_CLL_UPDATE					//采集器文件
} FILEPROPERTIE;		
//时间记录屏蔽类型：告警主动上报，告警判断，事件判断		
typedef enum MASK_TYPE{ALMAUTOUP = (1<<0),ALMJUGE=(1<<1),EVENTJUGE=(1<<2)} TMASK_TYPE;			
typedef enum TRANS_DIR{ TD12, TD21 } TRANS_DIR; //转换方向: TD12:1形参->2形参; TD21:2->1
typedef enum TASK_PARA_TYPE{COMMTASK = 3,RELAYTASK = 4 } TASK_PARA_TYPE;	//任务参数类型普通任务，中继任务
typedef enum COMBIN_TYPE{PNDI,PNONLY,DIONLY}COMBIN_TYPE;//组帧类型 包含信息点和DI，只包含信息点,只包含DI
typedef enum FUNC_TYPE{CALICTIME,RETTIMES}FUNC_TYPE;	//函数功能:校准时间,返回次数
#endif /*_CSGP2015TDef_H*/
