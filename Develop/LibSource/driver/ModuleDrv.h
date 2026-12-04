#ifndef _MODULEDRV_H_
#define _MODULEDRV_H_

#define		MODULE_BUF_SIZE	2048
#define		SMS_BUF_SIZE	140

//工作模式
#define		WM_ALWAYS		1	//永远在线	
#define		WM_PASSIVE		2	//被动激活
#define		WM_TIME_LINE	3	//时段在线

//短信模式
#define		SMS_TEXT		0
#define		SMS_PDU			1

//命令执行结果
#define 	ERR_INIT		1
#define 	ERR_NOCARD		2
#define 	ERR_SINGNAL     3
#define 	ERR_APN			4
#define 	ERR_CAST		5
#define 	ERR_REMOTE		6
#define 	ERR_NET			7
#define 	ERR_WELL		8
#define		ERR_BAUD		9
	
#define 	MIN_SINGNAL		5
#define 	MAX_SINGNAL     31

#define		WIFI_BAUD		115200
#define		MRFPORT_BAUD	19200

#define		MAX_MODULE_LINKS	6
#define		MAX_PROTOCOLS_LINK	3	//每个连接最多支持的端口数

#define		MODULE_CHECK	0	//模块检测
#define		MODULE_INIT		1	//模块初始化
#define		MODULE_READY	2	//模块就绪
#define		MODULE_LINKING	3	//模块连接
#define		MODULE_ONLINE	4	//模块在线
#define		MODULE_ONOFF	5	//模块开关机
#define		MODULE_WAITING  6   //模块等待 服务器模式下暂停

#define		MODULE_SrvREADY	1	//通道就绪
#define		MODULE_SrvLISTEN	2	//通道监听中
#define		MODULE_LINKED	3	//模块已连接

typedef enum LINKCTRL_TYPE
{
	RELINK=0,
	LINKCLOSE
}LINKCTRL_TYPE;

//线路连接
typedef struct _TLink{
	BYTE	byPortNum;			//端口个数	
	DWORD	PORTs[MAX_PROTOCOLS_LINK];	//连接对应端口	(模式、是否已连接均在TPort中)
	BYTE	byMode;				//工作模式0-客户端，1-服务器模式
	DWORD	dwOnLineTime;		//最近一次在线时间	
	BYTE	byForeLink;			//强制连接标识
	BYTE	byLinkStatus;		//连接状态
	DWORD	dwLinkCount;		//连接次数
	BYTE	byErrWriteCount;	//错误写计数
	DWORD	dwIP;				//IP地址
	WORD	wPort;				//端口
	DWORD	dwIP_Bak;			//备份1IP
	WORD	wPort_Bak;			//备份1端口
	DWORD	dwIP_Bak2;			//备份2IP
	WORD	wPort_Bak2;			//备份2端口

	BYTE	byURCFlag;			//主动上报标识

	BYTE	AppRx[MODULE_BUF_SIZE];
	WORD	wRptr;				//读指针
	WORD	wWptr;				//写指针
	BYTE	byConMasterFlag;	//连接到主站标识(BIT0-连到主IP,BIT1-连到备用IP)	
	BYTE	byRetryNo;			//重新登录次数
}TLink;

typedef struct{
	BYTE	byLinkNum;			//模块驱动上启动的上行连接个数
	TLink	Links[MAX_MODULE_LINKS];//通过最后一次接收到数据有效帧时间来判断是否关闭连接

	//模块驱动232的端口描述符
	int		nfd;				//端口描述符	
	DWORD	dwBaud;				//端口波特率
	//工作状态
	BYTE	byStatus;			//当前状态
	BYTE	bySMSRFlag;			//收到短信标识 zhj 2014.9.22(移植专变)
	BYTE	bySMSTFlag;         //有短信发送
	BYTE	byInitCount;		//初始化次数但无法连接主站计数
	char    szIP[18];			//当前获得的IP地址
	char    IMSI[28];           //IMSI
	char    szICCID[21];        //SIM卡ICCID
	BYTE	CmdRxBuf[MODULE_BUF_SIZE];//主动上报信息缓冲区（是否有读数）,临时存贮后直接分发到每个连接的缓冲区
	WORD	wRxCmdRPtr;
	WORD    wRxCmdWPtr;			//接收命令长度
#if (FUN_SMS == YES)
	BYTE	SmsRxBuf[SMS_BUF_SIZE+2];//短信收缓冲区
	BYTE	SmsTxBuf[SMS_BUF_SIZE+2];//短信发缓冲区
	WORD    wRxSmsWPtr;			//短信接收写长度
	WORD    wRxSmsRPtr;			//短信接收读长度
	WORD    wTxSmsWPtr;			//短信发送写长度
	WORD    wTxSmsRPtr;			//短信发送读长度
#endif
	BYTE	byReLinkFlag;		//重连标识
	BYTE	byReConnectFlag;	//重新建立连接标识	
	DWORD	dwNoAckNum;			//无回应次数
	DWORD	dwLastCheckURC;		//上次检查URC时间
	//通信参数
	char	szAPN[17];
	char	szUser[33];			//CDMA用户名
	char	szPass[33];			//CDMA用户密码
	BYTE	byTcpUdpMode;		//Tcp/UDP工作模式
	BYTE	byWorkMode;			//工作模式

	DWORD	dwCSQOKTime;		//上次查询信号强度时间
	//属性
	char	szName[20];			//模块名称
	BYTE	byCardStatus;		//卡当前状态SIM是否存在	0--卡不存在 1--欠费 2--无服务
	DWORD	dwMaxRetryNum;		//被动激活重拨次数
	char	szGMR[100];			//版本信息
	BYTE    byCardType;			//卡类型 0-GPRS 1-CDMA
	BYTE	byResetFlag;		//复位标识（复位时需要关闭GPRS模块，现有湖南模块在读短信中复位会引起嵌套，将复位功能移到PV操作外面）
	
	//登陆次数及重播间隔（主站主地址变化时登录次数清零）
	WORD	wLogCount;
	BYTE	byOldDay;			//上次登录日
	DWORD	dwLogTime;			//上次登录时间
}TModule;

//从缓冲区中查找目标字符串
BOOL SearchStr(BYTE *pBuf,DWORD dwLen,char *szResult);
//找到字符串的偏移
WORD GetTextPosition(char* szStr,char* szResult);
//查找夹在指定字符串头尾的字符数据
BOOL GetMiddleStr(char* szString, char* szStart, char* szEnd, char* szResult);
//查找夹在指定字符串头尾的字符数据并将之转换成16进制数据
int SearchValue(char* szString, char* szStart, char* szEnd);	
DWORD IPString2Dword(char* szIP);
BOOL GetSpecifyString(char* szString, char* szCode, BYTE byNum, char* szResult);
void modulePowerCtrl(DWORD dwFlag);
//extern BYTE g_byLogonIP;
#endif
