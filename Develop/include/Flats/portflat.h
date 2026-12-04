#ifndef _PT_FLAT_H_
#define _PT_FLAT_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

///////////////////////////////////////////////////////////////
//	宏 名 称 : 串口的通道类型定义
//	功    能 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年3月22日
///////////////////////////////////////////////////////////////
#define MSA_485				0   //无线电台
#define MSA_232				1   //232
#define MSA_ZHUANXIAN		2   //专线
#define MSA_MODEM			3	//MODEM
#define MSA_NET				4	//232网卡
#define MSA_GPRS			5	//GPSR
#define MSA_CDMA			6	//CDMA
#define MSA_MODEM_OUT       7   //外置MODEM
#define MSA_WIRE_MODEM      8	//电力载波MODEM

#define SERIALNO			1
#define RS485NO				4
#define ENTHERNETNO			2
#define CANNO				3
#define VIRNO				5

#if(MOS_MSVC)
#define MAX_SERIAL_BUF		1024
#else
#define MAX_SERIAL_BUF		1024//2的n次幂
#endif

#define MAX_ETHERNET_BUF    MAX_SERIAL_BUF//(采用内部RAM最大禁止超过1024)

/*底层驱动的工作状态*/
#define MPS_IDLE			0   //处于空闲状态
#define MPS_CONNECT			1   //处于建立链接状态
#define MPS_RTS_ON			2   /*处于开RTS延时状态*/ 
#define MPS_TX				3   /*处于发送状态*/
#define MPS_RTS_OFF			4   /*处于关RTS延时状态*/

typedef struct _TDrvBuf{
	DWORD dwRptr;				//读指针
	DWORD dwWptr;				//写指针
	DWORD dwOldPtr;				//上一处理指针
	DWORD dwOkTime;				//处理正常的时间
	void  *pBuf;//[MAX_DRV_BUF]; //缓冲区
}TDrvBuf;

typedef struct _TDrvInfo{
	//串口用结构
	DWORD dwBaud;				//波特率
	DWORD dwFlags;				//停止位，校验位等信息
	BYTE  byCharSize;			//字符位数
	BYTE  byMedium ;			//通道在型
	BYTE  bySharedNum;			//共享该端口的任务个数
	BYTE  byShareID;			//当前占有该端口的任务序号

	TDrvBuf Tx;					//发送
	TDrvBuf Rx;					//接收
	HPARA   hUser;				//分配给各个芯片级驱动的句柄

	DWORD  dwFrameOkTime;		//上次收到正确帧的时间
	DWORD  dwFrameOkTime2;		//上次收到正确帧的时间

	BOOL	DrvOK;				//驱动已初始化
	BYTE	byResetFlag;		//复位端口	
	BYTE	SendFlag;			//允许发送
	BOOL	bConnect;
	BOOL	bLock_Read;			//正在进行读操作
	DWORD	dwReadLockTime;		//读操作时发生时间
	int		nfd;				//端口描述符
	DWORD dwRPtr;
	
	DWORD	dwUnLockTime;		//上次解锁时间	
}TDrvInfo;

//端口需要设置的参数
/*----------------------------------------------------------------------------------------*/
/* 以太网描述库定义                                                                       */
/*----------------------------------------------------------------------------------------*/
#define MENM_TCP_SERVER   0		//TCP服务器端
#define MENM_TCP_CLIENT   1		//TCP客户端
#define MENM_UDP_ONE	  2		//UDP一对一模式
#define MENM_UDP_MORE	  3		//UDP一对多模式

typedef struct _TEtherNetCfg{
	DWORD dwMode;				//工作模式
	DWORD dwSelfIP;				//本地IP
	DWORD dwSideIP;				//对方IP
	DWORD dwMask;				//子网掩码
	DWORD dwGate;				//网关
	DWORD dwPort;				//端口

//	原始参数 0为主机时的参数, 1为备机时的参数
	DWORD dwSelfIP2[2];			//本机IP
	DWORD dwSideIP2[2];			//对方IP
	DWORD dwMask2[2];			//子网掩码
	DWORD dwGate2[2];			//网关
	DWORD dwPort2[2];			//端口

}TEtherNetCfg;

typedef struct _TSerialCfg{
	DWORD dwBaud;				//波特率
	DWORD dwFlags;				//停止位，校验位等信息
		//7,6:    00：无效 01：1位停止位 10：2位停止位 11：1.5位停止位
		//5,4:  00:无效验  10:偶校验 01：奇校验  
	    //3,2: 工作模式 00：异步模式 01：同步模式 10：HDLC模式
		//1,0: RTS控制模式

	BYTE  byMedium;				//通道类型
	BYTE  byCharSize;			//字符位数
	BYTE  byModemVCol;			//Modem电平参数

	WORD  wRTSOnDelay;			/*从打开RTS到开始发送前的等待时间,以10MS为单位*/
	WORD  wRTSOffDelay;			/*从发送完毕到关闭RTS时间*/
	DWORD dwIP;
	DWORD dwIPMask;
	DWORD dwIPGate;
	BYTE  byMode;				//用于GPRS/CDMA通讯的模式控制 wxy 050713
}TSerialCfg;

typedef union _UPortCfg{
   TSerialCfg     SerialCfg;
   TEtherNetCfg   NetCfg;
}UPortCfg; /*该端口的配置参数*/

typedef struct TPortCfg
{
	DWORD  dwID;
	DWORD  dwCtrl;				//控制信息
	UPortCfg Cfg;

    char   szName[20];			//连接名称
	BYTE   byGyMode;			//规约模式 wcp 2004-6-15
	BYTE   RetryCnt;			//重发次数
	WORD   wDriverID;			//端口规约类型定义
	WORD   wTxIdle ;			//发送间隔
	WORD   wRxDelay;			//接收延时
	WORD   wCharIdle;			//字符间隔	
}TPortCfg;

///////////////////////////////////////////////////////////////
//	宏 名 称 : 端口属性
//	功    能 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月27日
//	参数说明 : 1<<0
///////////////////////////////////////////////////////////////
#define MPC_SST		(1<<0)		//是否允许对钟 1 允许

typedef struct _TPort{
	TPortCfg Cfg;				//端口配制
	BOOL   bOpenFlag;			//打开状态
	BYTE   byLinkState;			//BIT0-连接，BIT1--登录
	BOOL   bNetReset;			//网络复位标识
	BYTE   byStatus;			//当前工作状态
	BYTE   RTSON;				//RTSON的状态
	BYTE   RTSOFF;				//RTSOFF的状态
	
	DWORD  dwCtrlTime;			//当前工作状态的起始时间,兼作TxIdle时间
	DWORD  dwSSTTime;			//记录该端口对钟的时刻

	BYTE   byShareID;			//共享端口时分配的ID号
    BYTE   byType;				//端口类型 MTP_SERIAL/CANNET/ETHERNET/V485/485NET
    BYTE   byPhyNo;				//物理端口在同一类型中的序号 0。。。。
	BYTE   byVirNo;				//虚拟端口号

	DWORD dwLastLoginTime;		//最近登陆时间	
	DWORD	dwFrameOKTime;	
	TDrvInfo *pDrvInfo;


	FD_HH   fRead;				//读
	FD_HH   fWrite;				//写
	
	ID_HHI  fChipRead;			//读
	ID_HHI  fChipWrite;			//写
	
	FV_HD   fRtsCtrl;			//Rts控制

	FV_H	fReset;				//复位
	FV_H	fChipReset;			//复位
	FV_H	fChipClose;
	FV_H    fTxStart;			//开始发送

	FV_HD    fModifyBaud;		//修改通道波特率

	//MDM专用
	FV_B	fRstMDM;			//MDM复位线控制
	FD_H    fCDStatus;			//CD载波状态

	FB_V	fRing;				//是否有振铃

	FV_HB    fDtrCtrl;			//DTR信号控制
	FB_V	fDsrCtrl;			//DSR信号输入

	HPARA  hGy;					//所绑定的规约
	//以太网驱动用
	BYTE byNetReConnect;		//重新连接以太网
	BYTE byConMasterFlag;		//连接主站标识	
	BYTE byReConnectFlag;	
	DWORD dwOnLineTime;			//上线时间
	int iSocket;				//Listen Socket
	int iASocket;				//活动Socket
	FB_H	fEtherNetDrv;		//以太网驱动
	DWORD   dwNetWriteBlockNum;
	DWORD	dwNetError;
	DWORD dwRxPortNo;
	DWORD dwRxIP;
	//485搜表专用
	BYTE  byskCause;			//1-F149启动的搜表 2-时段启动搜表
	BYTE  byskStatus;
	BYTE  byFreshMPFlag;		//0xA5-更新表档案
//#if(FUNC_WIFI)
	BYTE byWifiReConnect;		//WIFI重连专用
//#endif
}TPort;

//安装端口
BOOL PT_AddPort(TPortCfg *pPPI);
BOOL PT_DeletePort(DWORD dwPortID);
BOOL AddParaPort(TPortCfg *pPPI);
void RtsCtrl(HPARA hPort,DWORD dwStatus);
BOOL PT_Open (HPARA hPort,HPARA hGy); /*打开*/
BOOL PT_Close(HPARA hPort,HPARA hGy); /*关闭*/
void ResetModem(HPARA hPort);

#define S_LINK		BIT0		//连接
#define S_LOG		BIT1		//登录	
BYTE GetLinkState(void);
void ClrLinkState(BYTE byFlag);
void SetLinkState2(HPARA hPort,BYTE byFlag);
void ClrLinkState2(HPARA hPort,BYTE byFlag);

//#if(FUNC_WIFI)
BOOL IsWifiModule(void);
//#endif
extern TPort *gpPort;
extern BOOL bHaveEtherNet;		//有网络

typedef struct _TDrvCfg{		//驱动硬件信息
	FB_H   ChipOpen;
	HPARA  hIOInfo;				//物理地址相关信息
	DWORD  dwVectNo;			//中断向量号
	void   *IsrFun;				//中断处理函数

	char   szDevName[30];		//驱动设备名	
	FV_B   fResetMDM;			// 复位Modem命令
	FD_H   fGetDCD;				//获取DCD状态
}TDrvCfg;

extern TDrvCfg  SerDrvCfg[];
extern TDrvInfo SerDrvInfo[];
extern BOOL  gbEtherNetInstalled;

void FreshUartPort(void);
void FreshNetPort(void);
BOOL GetModuleStatus(BYTE *pbyCardStatus,char* szIP);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
