#ifndef _JLFUNS_H_
#define _JLFUNS_H_

#define MIN_FRME_SIZE		13

typedef struct  
{
	BYTE	byMasterPhyNo;		//主级联物理端口
	BYTE	bySlavePhyNo;		//从级联物理端口

	BYTE	byJLType;			//级联类型(1--被动级联，2--主动级联)	
	BYTE	byJLTxEnd;			//级联发送结束
}TJLInfo;

#if(MOS_MSVC)
#pragma pack(1)
#endif

typedef struct
{
	BYTE by68_1;				//启动字符
	BYTE byCCode;				//地市码
	BYTE byDCode;				//区县码
 WORD wSAddr;			//分站地址
 WORD wMAddr_SEQ;		//主站地址和顺序号
	BYTE by68_2;				//启动字符
	BYTE byCtrl;				//功能码
 WORD wLen;				//数据长度
}PACK TJLFM;

#if(MOS_MSVC)
#pragma pack()
#endif

extern TDrvCfg  SerDrvCfg[];
extern TPort jlPort;
void jlInit(void);
#endif
