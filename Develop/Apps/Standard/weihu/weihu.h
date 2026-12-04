#ifndef _WEIHU_H_
#define _WEIHU_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define M_WH_VERSION    1	//维护规约版本号
#define MAX_TXDFM_SIZE  1200//最大发送帧长
#define MAX_RXDFM_SIZE  1200//最大接收帧长
#define	MAX_DATA_LEN	1024 //规约规定的最大数据长度

#define MIN_RXDFM_SIZE  7   //最小接收帧长
#define SOH1			0xEB//启动字符
#define SOH2			0x90//启动字符
#define USE_MIMA		YES

typedef struct {
	char FileName[13];		//正在上传的文件名
	BYTE FunCode;			//命令码
	DWORD dwOffset;			//已上传的文件长度
	DWORD dwOldOffset;		//发送前的Offset
#if(USE_MIMA)
	DWORD dwCount;
	TUserInfo	Destination;
#endif
	DWORD	dwFormatCnt;	//格式化计数
	BOOL bWhGangBo;			//维护广播
}TWeiHu;

#if(MOS_MSVC)
#pragma pack(1)
#endif
typedef struct {			//SWeiHu规约的接收帧结构（头部）
	WORD wStartCode;		//启动字符
    BYTE Code;				//主功能码
    BYTE Version;			//版本号
	WORD wLen;
}PACK TRxFm;

typedef struct {			//SWeiHu规约的发送帧结构（头部）
	WORD wStartCode;		//启动字符
    BYTE Code;				//主功能码
    BYTE Version;			//版本号
	WORD wLen;
}PACK TTxFm;  

typedef struct {			//时间
	WORD wYear;
	BYTE Mon;
	BYTE Day;
	BYTE Hour;
	BYTE Min;
	BYTE Sec;
	WORD wMSec;
}PACK TTXTM,TRXTM;

typedef struct {
	char Name[12];
	DWORD dwOffset;
	BYTE Buf[MAX_DATA_LEN];
}PACK TRXWF;

typedef struct {
	char Name[12];
	DWORD dwLen;
	WORD  wErrID;			//错误代码
}PACK TTXWF;

typedef struct {			//读文件格式
	char Name[12];
	DWORD dwOffset;
	BYTE Buf[MAX_DATA_LEN];
}PACK TRXRF;

typedef struct {
	char Name[12];
	DWORD dwLen;
	DWORD dwOffset;
	BYTE Buf[MAX_DATA_LEN];
}PACK TTXRF;

typedef struct {			//文件列目录格式
	WORD wOffset;
	BYTE Buf[MAX_DATA_LEN];
}PACK TTXDIR;

typedef struct {
	char Name[12];
	DWORD dwLen;
	WORD wYear;
	BYTE Mon;
	BYTE Day;
	BYTE Hour;
	BYTE Min;
	BYTE Sec;
	WORD wMSec;
}PACK TRXWFH;

typedef struct {
	char Name[12];
	DWORD dwLen;
}PACK TTXWFH;

typedef struct {
	char Name[12];
	DWORD dwLen;
	WORD wYear;
	BYTE Mon;
	BYTE Day;
	BYTE Hour;
	BYTE Min;
	BYTE Sec;
	WORD wCRC;
}PACK TRXWFT;

typedef struct {
	char Name[12];
	BYTE ErrID;
}PACK TTXWFT;

typedef struct {			//用户信息
	BYTE ErrID;
	char Name[10];
	char Pwd[8];
	DWORD dwCtrl;
}PACK TTXMIMA;

typedef struct {			//系统信息
	BYTE  MachineID;		//双机编号
	BYTE  MSMode;			//主从模式
	DWORD dwAppVer;			//程序版本
	BYTE  HWType;			//硬件类型
	DWORD dwAppTime;		//程序日期+程序时间
	BYTE  AppMode;			//程序模式
	BYTE  FatType;			//FAT表类型
	DWORD dwCFUsed;			//DOS已用空间
	DWORD dwCFFree;			//剩余空间
	DWORD dwCFBad;			//损坏空间
	DWORD dwRamUsed;		//已用内存
	DWORD dwNvUsed;			//已用NVRam
	BYTE  Chk;				//自检信息
	BYTE  OEMID;			// OEM厂商代号
	BYTE  CPUID[9];			//CPU加密信息
	BYTE  AreaID;			//地区代码
	BYTE  byBiosVer;		//BIOS版本号
	BYTE  byHzType;			//汉字库类型
	BYTE  bySysInfo[16];
}PACK TTXSI;

typedef struct {
 DWORD dwPortID;
 DWORD dwDevAddr;
 WORD  wExDevAddr;
	BYTE  Ctrl;
}PACK TRXWATCH;

typedef struct TRXZD { //系数整定
	DWORD dwDevID;
	BYTE byMode;
	DWORD dwUa;
	DWORD dwIa;
	DWORD dwPa;
	DWORD dwQa;
	DWORD dwUb;
	DWORD dwIb;
	DWORD dwPb;
	DWORD dwQb;
	DWORD dwUc;
	DWORD dwIc;
	DWORD dwPc;
	DWORD dwQc;
}PACK TRXZD;

typedef struct TTXZD {
	DWORD dwDevID;
	BYTE byMode;
}PACK TTXZD;

typedef struct {
	DWORD	dwID;
	BYTE	byYkNo;
	BYTE	byPro;
	BYTE	byType;
}PACK TRXYK;

typedef struct {
	DWORD	dwID;
	BYTE	byCmd;
	BYTE	byResult;
}PACK TTXYK;

typedef struct TRXCAP {
	BYTE	byID;
	BYTE	byActNo;
	BYTE	byPro;
	BYTE	byType;
}PACK TRXCAP;

typedef struct TTXCAP {
	BYTE	byID;
	BYTE	byCmd;
	BYTE	byResult;
}PACK TTXCAP;

typedef struct {
	BYTE byNum;
	BYTE byCF;
	BYTE byRS;
	BYTE byAD;
	BYTE byYX;
	BYTE byMC;
	BYTE byJC;
	BYTE byYK;
	BYTE byGPRS;
	BYTE byRes[5];
	WORD wCrc;
}PACK TBOARD;

typedef struct {
	BYTE byTmp[14];
	WORD wCrc;
}PACK TRECHK;

#if(MOS_MSVC)
#pragma pack()
#endif

typedef struct TZhengDing {//交流采样整定
	DWORD dwDevID;	//当前的ID
	BYTE byMode;	//当前工作模式
	BYTE byStatus;	//当前状态
	BYTE byStep;	//当前进行完成步聚
}TZhengDing;

DWORD WeiHu_SearchOneFrame(HPARA hBuf,DWORD dwLen);
void  WeiHu_RxMonitor(void);
void *WH_TxH(BYTE byCode,BYTE byVersion);//发送开始处理
void  WH_TxT(DWORD dwWptr);				//发送结束处理
void *WH_RxH(void);						//获取接收报文和有效数据域

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
