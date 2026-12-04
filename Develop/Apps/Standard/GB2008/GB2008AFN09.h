#ifndef _GB_2008_AFN_09_H_
#define _GB_2008_AFN_09_H_
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


//////////////////////////////////////////////////////////////////////////
#if(!__arm)
#pragma pack(1)
#endif
//////////////////////////////////////////////////////////////////////////
//F1	终端版本信息	p0
typedef struct GB28_DATA_AFN09_F1
{
	char szDemo[4];		//厂商代号 ASCII 4
	char szDevNo[8];	//设备编号 ASCII 8
#if MUSER==MAR_SHAN_XI
	char szProductor[4];
	char szChip[2];
#endif
	char szSSoftVer[4];	//终端软件版本号 ASCII 4
	GB28_DATA_TYPE_20 dtSoftRelTime; //终端软件发布日期：日月年 数据格式20 3
	char szSCap[11];	//终端配置容量信息码 ASCII  11
	char szRuleVer[4];	//终端通信规约版本号 ASCII	4
	char szHDVer[4];	//终端硬件版本号	 ASCII	4
	GB28_DATA_TYPE_20 dtHDRelTime;	//终端硬件发布日期：日月年	数据格式20	3
}PACK GB28_DATA_AFN09_F1;

//////////////////////////////////////////////////////////////////////////
//F2	输入、输出及通信端口配置	p0
typedef struct GB28_DATA_AFN09_F2_ARRAY
{
 WORD wPortNo;		//通信端口的端口号及信息字	--	BS16	2
 DWORD dwMaxBaud;	//通信端口支持的最高波特率（bps）		BIN	4
 WORD wMaxDevNum;	//通信端口支持的设备个数	0~2040	BIN	2
 WORD wRevBufSize;	//通信端口支持的最大接收缓存区字节数	256~16383	BIN	2
 WORD wSndBufSize;	//通信端口支持的最大发送缓存区字节数	256~16383	BIN	2
}PACK GB28_DATA_AFN09_F2_ARRAY;

typedef struct GB28_DATA_AFN09_F2
{
	BYTE byPulseNum;		//脉冲量输入路数	0~64	BIN	1
	BYTE bySwitchInNum;		//开关量输入路数	0~64	BIN	1
	BYTE bySimNum;			//直流模拟量输入路数	0~64	BIN	1
	BYTE bySwitchOutNum;	//开关量输出路数（轮次）	0~64	BIN	1
 WORD wMPNumMax;	//支持的抄电能表/交流采样装置最多个数	0~2040	BIN	2
 WORD wUpRevBufSize;//支持的终端上行通信最大接收缓存区字节数	256~16383	BIN	2
 WORD wUpSndBufSize;//支持的终端上行通信最大发送缓存区字节数	256~16383	BIN	2
#if(CUR_RULE==DLT698_BPG)
	BYTE byMACAddr[6];		//终端MAC地址
#endif
	BYTE byComNum;			//通信端口数量n	0~31	BIN	1
	BYTE _byArrayStartAddr; //数组开始地址
}PACK GB28_DATA_AFN09_F2;

//////////////////////////////////////////////////////////////////////////
//F3	其他配置	p0
typedef struct GB28_DATA_AFN09_F3
{
 WORD wMPNumMax;	//支持的测量点最多点数	0~2040	BIN	2
	BYTE byGrpNumMax;		//支持的总加组最多组数	0~8	BIN	1
	BYTE byTaskNumMax;		//支持的任务最多个数	0~64	BIN	1
	BYTE byDiffGrpNumMax;	//支持的有功总电能量差动组最多组数	0~8	BIN	1
	BYTE byFvNumMax;		//支持的最大费率数	0~14	BIN	1
	BYTE byMPFrzDenMax;		//支持的测量点数据最大冻结密度	见附录C BIN	1
	BYTE byGrpWFrzMax;		//支持的总加组有功功率数据最大冻结密度	见附录C BIN	1
	BYTE byGrpvarFrzMax;	//支持的总加组无功功率数据最大冻结密度	见附录C BIN	1
	BYTE byGrpWhFrzMax;		//支持的总加组有功电能量数据最大冻结密度	见附录C BIN	1
	BYTE byGrpvarhFrzMax;	//支持的总加组无功电能量数据最大冻结密度	见附录C BIN	1
	BYTE byDaySaveMax;		//支持的日数据最多存放天数	0~31	BIN	1
	BYTE byMonSaveMax;		//支持的月数据最多存放月数	0~12	BIN	1
	BYTE byTKProjMax;		//支持的时段功控定值方案最多个数	0~3	BIN	1
	BYTE byXBNumMax;		//支持的谐波检测最高谐波次数	0~19	BIN	1
	BYTE byWGBCMax;			//支持的无功补偿电容器组最多组数	0~16	BIN	1
	BYTE byMostUsrMax;		//支持的集中抄表重点户最多户数	0~20	BIN	1
 WORD wUserHFlag;	//支持的用户大类号标志		BS16	2
	BYTE byUsrLNum[16];		//支持0~15号用户大类下的用户小类号个数	0~16	BIN	1
}PACK GB28_DATA_AFN09_F3;

//////////////////////////////////////////////////////////////////////////
//F4	参数配置（本终端软硬件版本支持的参数）	p0
typedef struct GB28_DATA_INFO_CELL
{
	BYTE byInfoFlag;		//支持的信息类组所对应的信息类元标志位	BS8	1
}PACK GB28_DATA_INFO_CELL;

typedef struct GB28_DATA_AFN09_F4
{
	BYTE byInfoNum;		//支持的信息类组数n	BIN	1 0~31
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN09_F4;
/////////////////////////////////////////////////////////////////////////
//F5	控制配置（本终端软硬件版本支持的控制命令）	p0
typedef GB28_DATA_AFN09_F4 GB28_DATA_AFN09_F5;

#if(CUR_RULE==DLT698_BPG)
//////////////////////////////////////////////////////////////////////////
//F6	1类数据配置（本终端软硬件版本支持的1类数据）	p0
typedef struct GB28_DATA_AFN09_F6
{
 WORD wUserHFlag;	//支持的用户大类号标志(flag)	BS16	2
	BYTE byInfoNum;			//支持的信息类组数n	BIN	1 0~31
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN09_F6;
//////////////////////////////////////////////////////////////////////////
//F7	2类数据配置（本终端软硬件版本支持的2类数据）	p0
typedef GB28_DATA_AFN09_F6 GB28_DATA_AFN09_F7;
#else
//////////////////////////////////////////////////////////////////////////
//F6	1类数据配置（本终端软硬件版本支持的1类数据）	p0
typedef GB28_DATA_AFN09_F4 GB28_DATA_AFN09_F6;
//////////////////////////////////////////////////////////////////////////
//F7	2类数据配置（本终端软硬件版本支持的2类数据）	p0
typedef GB28_DATA_AFN09_F4 GB28_DATA_AFN09_F7;
#endif
//////////////////////////////////////////////////////////////////////////
//F8	事件记录配置（本终端软硬件版本支持的事件记录）	p0
typedef struct GB28_DATA_AFN09_F8
{
	BYTE byEventFlag[8];		//支持的事件记录标志位
}PACK GB28_DATA_AFN09_F8;
typedef struct GB28_DATA_AFN09_F9
{
	char szCtdDev[4];   //厂商代号	 ASCII  4
	char szModType[8];  //模块型号   ASCII  8
	char szSoftVer[4];  //软件版本号 ASCII  4
	GB28_DATA_TYPE_20 dtSoftRelTime; //软件发布日期：日月年 数据格式20 3
	char szHWVer[4];    //硬件版本号	ASCII	4
	GB28_DATA_TYPE_20 dtHWRelTime;  //硬件发布日期：日月年 数据格式20 3
	char szSIMId[20];   //SIM卡ICCID
}PACK GB28_DATA_AFN09_F9;

typedef struct GB28_DATA_AFN09_F10
{
	GB28_DATA_TYPE_12 Address;//模块地址
	char RouDemo[2];//厂商代码
	char RouChip[2];//芯片代码
	GB28_DATA_TYPE_20 VerTime;//版本时间
	BYTE Ver1;//软件版本
	BYTE Ver2;
}PACK GB28_DATA_AFN09_F10;

#if (MUSER==MAR_SHAN_DONG)
typedef struct GB28_DATA_INFO_POINT
{
 WORD wInfoDA;   //信息点 DA
}PACK GB28_DATA_INFO_POINT;


typedef struct GB28_DATA_AFN09_F11
{
 WORD wMPCnt;  //有效测量点数量
 WORD wMPTabLen;  //测点列表长度
	BYTE byArryAddress;   //列表起始地址
}PACK GB28_DATA_AFN09_F11;
#endif

#if(!__arm)
#pragma pack()
#endif

//移动当前指针
void MoveNextAfn09Up( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
void MoveNextAfn09Dwn( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
//处理AFN09请求
void DealAfn09( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_09_H_

