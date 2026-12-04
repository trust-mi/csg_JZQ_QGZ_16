///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015D.h
//	文件功能 :南网规约数据定义(常量，字符串等)
//	作    者 :YBJ
//	创建时间 :2015.3.2
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSG代表南方电网(China Southern Grid);
//			  D(Data)数据。
//	历史记录 :
///////////////////////////////////////////////////////////////
#ifndef _CSG2015DDef_H
#define _CSG2015DDef_H

#define MAX_TXDFM_SIZE		2048
		//最大发送长度
#define MAX_RXFM_SIZE		2048		//最大接收长度
#define MIN_RXFM_SIZE		12			//最小接收帧长

#define CSG_BUF_SIZE		(MAX_TXDFM_SIZE/2)	//发送缓冲区大小，需小于等于 MAX_TXDFM_SIZE
#define CSG_BUF_LACK_LMT	(15)		//发送缓冲区不足门限，当剩余空间小于此值时以为空间不足，需另组帧，
										//此值不得小于 10(EC+Tp+2)
#define CSG_BUF_NUM			(10)		//发送帧的缓冲区个数，2个，多了无用

#define CSG_START_FLAG		0x68		//起始字符
#define CSG_END_FLAG		0x16		//结束字符
//PRM = 1 时
										//0 — 备用
#define CC_PRM1_RESET		1			//1 发送∕确认 复位命令
										//2~3 — 备用
#define CC_PRM1_NO_ANSWER	4			//4 发送∕无回答 用户数据
										//5~8 — 备用
#define CC_PRM1_LINK		9			//9 请求∕响应帧 链路测试
#define CC_PRM1_CLASS1		10			//10 请求∕响应帧 请求1 级数据以及请求确认
#define CC_PRM1_CLASS2		11			//11 请求∕响应帧 请求2 级数据以及请求数据
										//12~15 — 备用
//PRM = 0 时
#define CC_PRM0_AFFIRM		0			//0 确认 认可
										//1~7 — 备用
#define CC_PRM0_USR_DATA	8			//8 响应帧 用户数据
#define CC_PRM0_NO_DATA		9			//9 响应帧 否认：无所召唤的数据
										//10 — 备用
#define CC_PRM0_LINK		11			//11 响应帧 链路状态

//控制字
#define CTRL_DIR			0x80		//传输方向位 0-下行;1-上行
#define DIR_BIT				7			
#define PRM					0x40		//启动标志位 0-来自从动站;1-来自主动站
#define PRM_BIT				6
#define FCB					0x20		//帧计数位
#define FCB_BIT				5
#define ACD					0x20		//要求访问位
#define ACD_BIT				5
#define FCV					0x10		//帧计数有效位
#define FCV_BIT				4
#define CTRLCODE			0x0F		//功能码
#define PWV					0x10		//上行消息认证码有效位PWV
#define PWV_BIT				4

//帧序列号		
#define TpV					0x80		//帧时间标签有效位
#define TpV_BIT				7
#define FIR					0x40		//首帧标志
#define FIR_BIT				6
#define FIN					0x20		//末帧标志
#define FIN_BIT				5
#define CON					0x10		//请求确认标志位
#define CON_BIT				4
#define PSEQ				0x0F		//启动帧序号
#define RSEQ				0x0F		//响应帧序号
//12~15 — 备用	
#define CSG_NO_DATA			0xFF		//无数据
#define CSG_MAX_TASK_NO		0XFE		//最大任务号
#define MAX_DI_NUM			256			//最多的DI个个数
//出错否定代码
#define EDC_OK						0x00		//正确
#define EDC_RELAY_NO_RET			0X01		//中继无返回
#define EDC_ILLEGAL_SETTING			0x02		//设置内容非法
#define EDC_PWD_NO_PERMISSION		0x03		//密码权限不足
#define EDC_NO_DATA_ITEM			0x04		//无此数据项
#define EDC_CMD_OVERTIME			0x05		//命令时间失效
#define EDC_TARGET_ADDR_NOT_EXIST	0x06		//目标地址不存在
#define EDC_VERIFY_FAILURE			0x07		//校验失败
//数据标识非法定义
#define UNLIGAL_DI					0xFFFFFFFF
//数据集大小位段定义(跳跃数,增量，包含数据标识的个数)			
#define DI_SETS(JUMP,INC,DICNT)						(0xF0000000+((JUMP)<<24)+((INC)<<8)+(DICNT))	//JUMP为数据集挨着的时候
#define IS_SETS(x)								(((x)&0xF0000000)==0xF0000000)
#define GET_DISETS_JUMP(x)						(IS_SETS(x)?	(((x)>>24)&0x0f000000):0	)		//获得跳跃数
#define GET_DISETS_INC(x)						(IS_SETS(x)?	((((x)>>8)&0x0000ffff)):0)			//获得增量。
#define GET_DISETS_CNT(x)						(IS_SETS(x)?    ((x)&0x000000ff):0)					//获得数据集所包含的DI个数	
//变长数据标识大小定义
#define VAR_PARA(x)								(0xE0000000+(x))			//定义大小为sizeof(xxxx)+0xE0000000
#define IS_VAR(x)								(((x)&0xF0000000)==0xE0000000)		
#define GET_VAR_MIN_SIZE(x)						((x) - 0xE0000000)
//数据存储密度
#define		DDE_TER_OWN						0					//终端自己的存储密度
#define		DDE_ONE_MIN   					1					//1分钟
#define		DDE_FIVE_MIN					2					//5分钟
#define		DDE_QUARTER						3					//15分钟（1刻钟）
#define		DDE_THRTY_MIN					4					//30分钟
#define		DDE_OHOUR						5					//一小时
#define		DDE_ODAY						6					//天
#define		DDE_OMON						7					//月
//传输的文件类型
#define		TERMINAL_FILE						1				//终端文件
#define		MODULE_FILE							3				//模块文件

#define		MAX_ALM_PERUP						1
#define     AUTO_UP_DATA_POINT					1				//主动上报数据点最近N点				
typedef struct _TCSGTx
{
	WORD	wLen;	//缓冲区有效数据长度
	BYTE	Buf[CSG_BUF_SIZE*2];
}TCSGTx;

typedef struct _TCSGTxCtrl{
	BYTE byWIndex;						//写缓冲区下标，递增，在用于数组时取模 GB28_BUF_NUM, 可实现循环缓冲
	BYTE byRIndex;						//读缓冲区下标，同 byWIndex
	TCSGTx GBTx[CSG_BUF_NUM+1];			//多1个，但程序不使用。防止溢出导致程序死机，但如果非法长度达到2*MAX_TXDFM_SIZE还会导致程序死机
	BYTE byPFC;							//启动帧帧序号计数器PFC
}TCSGTxCtrl;

#if(MOS_MSVC)
#pragma pack(1)
#endif
#define CSG_PWD_NUM						16			//密码位数16位
//下行附加信息域 密码
typedef struct _TCSG_DATA_PW{
	BYTE szPW[CSG_PWD_NUM];
}PACK TCSG_DATA_PW;

typedef struct _TCSG_Head{
	BYTE byStart_1;
	WORD wFmLen_1;
	WORD wFmLen_2;
	BYTE byStart_2;
}PACK TCSG_Head;//头部

typedef struct _TCSG_Ctrl{
	BYTE byCtrl;				//功能码C
}PACK TCSG_Ctrl;//控制域

typedef struct _TCSG_AddrField{
	BYTE AreaCode[3];			//省地市区县码
	BYTE Addr[3];				//终端地址
	BYTE byMAddr;				//主站地址
}PACK TCSG_AddrField;//地址域

typedef struct _TCSG_APPHead{
	BYTE byAFN;					//应用层功能码
	BYTE bySeq;					//帧序列域
}PACK TCSG_APPHead;	//应用层数据开始头(非重复部分)

typedef struct _TCSG_CStart{
	BYTE byDA1;					//信息点标识DA1
	BYTE byDA2;					//信息点标志DA2
	DWORD dwDI;					//数据标志编码DI
}PACK TCSG_CStart;	//应用层数据区(可能的重复部分)

typedef struct _TCSG_Tail{
	BYTE byCs;					//校验和
	BYTE byFrameEnd;			//帧尾标识
}PACK TCSG_Tail;	//帧尾

typedef struct _TCSG_DateTime{//0x0D使用
	WORD wYear;
	BYTE byMon;
	BYTE byDay;
	BYTE byHour;
	BYTE byMin;	
}PACK TCSG_DateTimeYYMDHM;
typedef struct _TCSG_DateTimeYMDHS{
	BYTE byYear;
	BYTE byMon;
	BYTE byDay;
	BYTE byHour;
	BYTE byMin;
	BYTE bySec;
}PACK TCSG_DateTimeYMDHmS;
//事件时间
typedef struct _TCSG_DateTimeSmHDMY{
	BYTE bySec;
	BYTE byMin;
	BYTE byHour;
	BYTE byDay;
	BYTE byMon;
	BYTE byYear;
}PACK TCSG_DateTimeSmHDMY;
typedef struct _TCSG_DateTimeYMDHm{
	BYTE byMin;
	BYTE byHour;
	BYTE byDay;
	BYTE byMon;
	BYTE byYear;
}PACK TCSG_DateTimeYMDHm;
typedef struct _TCSG_DateTimeDHm{
	BYTE byMin;
	BYTE byHour;
	BYTE byDay;
}PACK TCSG_DateTimeDHm;
//电表日期
typedef struct _TCSG_DateTimeMeter{
	BYTE byWeek;
	BYTE byDay;
	BYTE byMon;
	BYTE byYear;
}PACK TCSG_DateTimeYMDW;
typedef struct _TCSG_DateTimeMMDDHHMM{
	BYTE byMon;
	BYTE byDay;
	BYTE byHour;
	BYTE byMin;
}PACK TCSG_DateTimeMDHm;
//电表当前时间
typedef struct _TCSG_CurTimeMeter
{
	BYTE bySec;
	BYTE byMin;
	BYTE byHour;
}PACK TCSG_CurTimeHmS;
typedef struct _TCSG_DTField{
	TCSG_DateTimeYYMDHM StartTime;	//开始时间
	TCSG_DateTimeYYMDHM Deadline;		//结束时间
	BYTE byDataDensity;			//数据密度
}PACK TCSG_DTField;

//不带帧尾的帧定义
typedef struct _TCSG_EXCEPT_TAIL{
	TCSG_Head Head;				//帧头
	TCSG_Ctrl Ctrl;		//控制域
	TCSG_AddrField Addr;		//地址域
	TCSG_APPHead dataHead;		//应用层功能码AFN 和帧序列域SEQ
	TCSG_CStart dataUnitID;		//第一个数据结构标识 
	BYTE _byDataStartAddr;		//应用层数据开始地址
}PACK TCSG_EXCEPT_TAIL;

typedef struct _TCSG_DATA_UNIT_ID{
	BYTE byDA1;							//信息点元DA1
	BYTE byDA2;							//信息点元DA2
	DWORD	dwDI;
}PACK TCSG_DATA_UNIT_ID;

typedef struct _TCSG_DATA_Tp{
//BYTE byPFC;							//启动帧帧序号计数器PFC
	BYTE bySec;
	BYTE byMin;
	BYTE byHour;
	BYTE byDay;
	BYTE byAllowDelayTime;				//允许发送传输延时时间
}PACK TCSG_DATA_Tp;

//沿用的数据
typedef struct CSG_DATA_TYPE_METERADDR{
	BYTE by1;	//BCD 码十位 BCD 码个位
	BYTE by2;	//BCD 码千位 BCD 码百位
	BYTE by3;	//BCD 码十万位 BCD 码万位
	BYTE by4;	//BCD 码千万位 BCD 码百万位
	BYTE by5;	//BCD 码十亿位 BCD 码亿位
	BYTE by6;	//BCD 码千亿位 BCD 码百亿位
}PACK TCSG_DATA_TYPE_METERADDR;

typedef struct _3Bytes{
	BYTE by3Bytes[3];
}PACK T3Bytes;
#if(MOS_MSVC)
#pragma pack()
#endif

typedef struct _TCSG_FULL_FRAME_AFN_BASE
{
	TCSG_EXCEPT_TAIL *pFrame;
	TCSG_Tail *pTail;
	TCSGTxCtrl *pTxCtrl;		//缓冲控制，内部处理多帧问题
}TCSG_FULL_FRAME_AFN_BASE;

//数据壳基类
typedef struct _TCSG_DATA_SHELL_BASE{
	TCSG_FULL_FRAME_AFN_BASE *_pFullFrame; //与此shell关联的frame指针
	void* _pDataFirst;			//数据头，对于多帧读指向第一个数据单元标识后的第一个数据单元，对于写，指向第一个数据单元标识
	void* _pDataEnd;			//数据尾，指向AUX（如果有AUX)或Tp(如果有只有Tp）或Tail
	void* _pCursor;				//当前指针
}TCSG_DATA_SHELL_BASE;
//处理结果
typedef struct _deal_result{
	TCSG_DATA_UNIT_ID	unitID;
	BYTE	byEdc;
}TDealResult;
//数据标识对应的数据结构大小
typedef struct di2Size{
	DWORD	dwDI;
	DWORD	dwSize;
}TDI2Size;
//补遗项
typedef struct _appendix{
	DWORD dwStartDI;			//开始大小
	WORD  wInc;					//增量
	WORD  wSize;				//数据项大小
	WORD  wCnt;					//数据项个数
	DWORD dwDISets;				//数据集
}TDIAppendix;
#define FLAG_ARRY_SIZE 32
//如果给小(比如BYTE)数值赋值，用大(比如DWORD)数组取值，则必须转换
typedef union
{
	BYTE byArry[FLAG_ARRY_SIZE*4];
	char szArry[FLAG_ARRY_SIZE*4];
	WORD wArry[FLAG_ARRY_SIZE*2];
	long nArry[FLAG_ARRY_SIZE];
	DWORD dwArry[FLAG_ARRY_SIZE];
	long lArry[FLAG_ARRY_SIZE];
}FLAG_ARRAY_UNION;
//调用底层函数时使用的参数, 注意数据内存是共享的
typedef union{
	BYTE byFlag;
	WORD wFlag;
	DWORD dwFlag;
}FLAG_UNION;
//参数DI数据集的解析
typedef struct _di_analis{
	DWORD dwDISets;						//数据集DI
	DWORD dwDIStart;					//开始项
	DWORD dwDIEnds;						//结束项
	DWORD dwDIInc;						//DI增量（必须增加这一项不然无法确定个数）
}TDIAnalis;
//上报项对应的上报次数下标
#define  MAX_UP_INDEX		2
typedef struct _afn2index
{	
	AFN_TYPE at;
	BYTE byIndex;
} TAFN2Index;

#endif /*_CSG2015DDef_H*/
