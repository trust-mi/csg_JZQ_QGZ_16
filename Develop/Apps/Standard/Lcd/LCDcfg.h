#ifndef _LCDCFG_H_
#define _LCDCFG_H_
#if(MD_CSG2015)
//设置查看模式定义
#define		LCD_VS_PARA		0		//查看设置通信参数
#define		LCD_VS_MP		1		//电能表参数维护
#define		LCD_VS_TIME		2		//查看设置时间
#define		LCD_VS_NO		3		//查看设置终端地址
#define		LCD_VS_TC		4		//查看设置测试通道
#define		LCD_VS_JL		5		//查看设置级联参数
#define		LCD_VS_SIG_BAT	6		//查看信号强度、电池电量
#define		LCD_VS_NET		7		//查看网络状态
#define		LCD_VS_SYS		8		//查看系统信息,版本等
#define		LCD_VS_LIMIT	9		//查看限值参数
#define		LCD_VS_STST		10		//查看遥信状态
#define		LCD_VS_PC		11		//查看停电统计
#define		LCD_VS_MODUINFO	12		//本地通信模块信息

//MeterSelect 模式定义
#define		MS_MP_ENGY		0		//查看电量
#define		MS_MP_PARA		1		//显示电能表参数
#define		MS_MP_MODIFY	2		//修改表地址
#define		MS_MP_DEL		3		//删除电表地址
#define		MS_MP_REAL		4		//计量点实时数据
#define		MS_MP_DAY		5		//计量点日数据
#define		MS_MP_MONTH		6		//计量点月数据
#define		MS_MP_HIS		7
#define		MS_MP_STATUS	8
#define		MS_MP_VOL_DAY	9
#define		MS_MP_VOL_MON	10
#define		MS_MP_VIEWALARM 11
#define		MS_MP_LIMIT		12		//测量点限制参数

#define		MS_MP_DYDX		13		//测量点电压断相
#define		MS_MP_DLJX		14		//测量点电流极性
#define		MS_MP_DYXX		15		//测量点电压相序
#define		MS_MP_DIRECT	16		//测量点透传抄表

//液晶调节功能定义
#define		BACKLIGHT_PLUS	0		//背光+
#define		BACKLIGHT_MINUS	1		//背光-
#define		CONTRAST_PLUS	10		//对比度+
#define		CONTRAST_MINUS	11		//对比度-


//日期选择宏定义
#define		TIMETYPE_DAY	0		//日数据
#define		TIMETYPE_MON	1		//月数据
#define		TIMETYPE_HIS	2		//历史数据

//重启功能宏定义
#define		REBOOT_HARDWARE	0		//硬件初始化
#define		REBOOT_DATA		1		//数据初始化
#define		REBOOT_PARA		2		//参数初始化

//通信参数宏定义
#define		LCD_COMM_PARA	0		//通信参数
#define		LCD_COMM_MASTER	1		//主站参数
#define		LCD_COMM_LOCAL	2		//本地参数

//停电统计数据显示
#define		POWER_CUT_CUR	0		//当前停电统计数据
#define		POWER_CUT_DAY	3		//日停电统计数据//跟随日期选择宏定义
#define		POWER_CUT_MON	4		//月停电统计数据


//电能质量监测
#define		ENGY_MON_HARMO	 0		//谐波数据
#define		ENGY_MON_VOLT	 1		//电压监测数据
#define		ENGY_MON_VOL_LMT 2		//电压不平衡度越限统计数据
#define		ENGY_MON_CUR_LMT 3		//电流不平衡度越限统计数据
#define		ENGY_MON_FAC	 4		//功率因数区段统计数据

//控制信息查询
#define		CONTROL_PK		 0		//功控
#define		CONTROL_BEK		 1		//购电控
#define		CONTROL_MEK		 2		//月电控

//事件记录
#define		ERC_PROG		1		//编程事件
#define		ERC_XL			3		//需量清零事件
#define		ERC_LOS_VOL_A	4		//A相失压事件
#define		ERC_LOS_VOL_B	5		//B相失压事件
#define		ERC_LOS_VOL_C	6		//C相失压事件
#define		ERC_LOS_CUR_A	7		//A相失流事件
#define		ERC_LOS_CUR_B	8		//B相失流事件
#define		ERC_LOS_CUR_C	9		//C相失流事件
#define		ERC_POWER_CUT	10		//掉电/上电事件
#define		ERC_OUT_PHR_A	11		//A相断相事件
#define		ERC_OUT_PHR_B	12		//B相断相事件
#define		ERC_OUT_PHR_C	13		//C相断相事件
#define		ERC_CLEAR		15		//清零事件
#define		ERC_TIMING		16		//校时事件
#define		ERC_MP_ON		17		//表端钮盒开启事件
#define		ERC_MP_OPEN		18		//表盖开启事件
#define		ERC_AUTH_ERR	19		//消息认证错误事件
#define		ERC_DOOR_CLOSE	21		//箱门开启事件

//告警事件数目
#define		LCD_ALARM_NUM	400		//400条

//显示规约和表底层规约转换
typedef struct SHOW_DRIVER
{
	BYTE byShow;	//list下拉下标
	BYTE byDrive;	//对应METER参数
	char *szDesc;	//描述
}SHOW_DRIVER;

//告警事件格式
typedef struct TAlmType
{
	BYTE	byAlmNoIndex;	//告警事件编码，后两位
	BYTE	byPageNum;		//需要显示的页数
	char	szAlmName[30];	//告警名称
}TAlmType;

//增加表记、修改表记临时用结构体
typedef struct _TLCDMPStruct
{
	WORD	wMPNo;				//测量点编号
	char	strBMeteraddress[13];	//测量点地址
	char	strBCLLAddress[13];	//采集器地址
	char	strBMpRate[4];			//最大费率数
	char	strBCT[5];				//CT变比
	char	strBPT[5];				//PT变比
	char	strBVol[6];			//额定电压
	char	strBCur[8];			//额定电流
	char	strUser[9];			//用户名
	char	strPwd[9];			//密码
	BYTE	byVailid;			//有效
	WORD	wRule;				//规约
	BYTE	byMPProp;			//测量点性质
	int		iMPType;			//计量点类型
	BYTE	byPorts;				//端口号
	int		iBaud;				//波特率
	int		iChk;				//校验位
	int		iStop;				//停止位
	int		iData;				//数据位
	int		iMaster;			//总表分表
	BYTE	byVIP;			//重点用户属性
	int		iPull;				//拉闸功能
	int		iConn;				//连接方式
}TLCDMPStruct;

#endif

//确认按钮功能定义
#define		BTN_MOD_ADDR	0		//修改终端地址
#define		BTN_MOD_PWD		1		//修改终端密码
#define		BTN_MOD_TIME	2		//修改终端时间
#define		BTN_MOD_TC		3		//修改测试通道

#endif
