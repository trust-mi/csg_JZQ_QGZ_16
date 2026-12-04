#ifndef _GB_2008_AFN_04_H_
#define _GB_2008_AFN_04_H_
/********************************************************************
	created:	2007/06/28
	created:	28:6:2007   22:48
	filename: 	D:\网络表\研发库\Apps\DF6203\GB2008\GB2008AFN04.h
	file path:	D:\网络表\研发库\Apps\DF6203\GB2008
	file base:	GB2008AFN04
	file ext:	h
	author:		王福广
	
	purpose:	设置参数（AFN=04H）,本格式全部都是下行报文,上行报文为AFN00
*********************************************************************/

#include "GB2008DataDef.h"
#if(MD_GB2008==YES)
#include "GB2008AFN0A.h"
//////////////////////////////////////////////////////////////////////////
#if(!__arm)
#pragma pack(1)
#endif
//////////////////////////////////////////////////////////////////////////
//F1：终端通信参数设置
typedef struct GB28_DATA_AFN04_F1
{
	BYTE byRTS;				//终端数传机延时时间RTS BIN 20ms 1
	BYTE byUpRTS;			//终端作为启动站允许发送传输延时时间 BIN min 1
 WORD wTOandReCnt;		//终端等待从动站响应的超时时间和重发次数 BIN 秒、次 2
	BYTE byCONFlag;			//需要主站确认的通信服务（CON=1）的标志 BS8 1
	BYTE byPeriod;			//心跳周期 BIN min 1
}PACK GB28_DATA_AFN04_F1;

//////////////////////////////////////////////////////////////////////////
//F2 终端中继转发设置
typedef struct GB28_DATA_AFN04_F2_ARRAY
{
 WORD wTransSAddr;			//被转发终端地址i（i=1~n） 2*n
}PACK GB28_DATA_AFN04_F2_ARRAY;

typedef struct GB28_DATA_AFN04_F2
{
	BYTE byTransCnt;			//d7允许∕禁止  d6-d0: 被转发的终端地址数n 1
	BYTE _byArrayStartAddr;		//ARRAY起始地址
}PACK GB28_DATA_AFN04_F2;

/////////////////////////////////////////////////////////////////////////
//F3：主站IP 地址和端口
typedef struct GB28_DATA_AFN04_F3
{
	//主用
 DWORD dwMainIP;
 WORD wMainPort;		//端口地址 BIN 2
	//备用
 DWORD dwBakIP;
 WORD wBakPort;		//端口地址 BIN 2
	char szAPN[16];		//APN ASCII 16
}PACK GB28_DATA_AFN04_F3;
//////////////////////////////////////////////////////////////////////////
//F4 主站电话号码和短信中心号码 p0
typedef struct GB28_DATA_AFN04_F4
{
	//主站电话号码或主站手机号码 bin
	BYTE byZ[8];
	//短信中心号码 bin
	BYTE bySM[8];
}PACK GB28_DATA_AFN04_F4;

//////////////////////////////////////////////////////////////////////////
//F5 终端密码设置 p0(2004); 终端消息认证参数设置 p0 (2008)
typedef struct GB28_DATA_AFN04_F5
{
	BYTE byPwdArithNo;	//密码算法编号 BIN 1(2004)； 消息认证方案号(2008)
 WORD wPwd;		//密钥 BIN 2(2004)；消息认证方案参数(2008)
}PACK GB28_DATA_AFN04_F5;

//////////////////////////////////////////////////////////////////////////
//F6 终端组地址设置 p0
typedef struct GB28_DATA_AFN04_F6
{
 WORD wGroupAddr[8];		//终端组地址1~8 BIN 2
}PACK GB28_DATA_AFN04_F6;

//////////////////////////////////////////////////////////////////////////
//F7：终端IP地址和端口
typedef struct GB28_DATA_AFN04_F7_ARRAY
{//
	//用户名	ASCII	m//密码长度n	BIN	1	//密码	ASCII	n
	//密码长度n：数值范围0~20，当为0时，表示无密码，当为非0时，表示连接方式需要密码验证。
	//终端侦听端口	BIN	2	
	BYTE DataSet[43];//20+1+20+2
}PACK GB28_DATA_AFN04_F7_ARRAY;
typedef struct GB28_DATA_AFN04_F7
{//
 DWORD dwSelfIP;	//终端IP地址
 DWORD dwSelfMask;	//子网掩码
 DWORD dwNGIP;		//网关地址
	BYTE byPrxyType;		//代理类型：数值范围0~3，依次表示：不使用代理、http connect代理、socks4代理、socks5代理。
 DWORD dwPrxyIP;	//代理服务器	
 WORD wPrxyPort;	//代理服务器端口 BIN 2
	BYTE byPrxyConMode;		//代理服务器连接方式 数值范围0~1，依次表示：无需验证、需要用户名/密码。
	BYTE byPrxyUsrLen;		//用户名长度m 数值范围0~20，当为0时，表示无用户名，当为非0时，表示连接方式需要用户名验证
	BYTE _byArrayStartAddr;		//用户名	ASCII	m//密码长度n	BIN	1	//密码	ASCII	n
							//密码长度n：数值范围0~20，当为0时，表示无密码，当为非0时，表示连接方式需要密码验证。
							//终端侦听端口	BIN	2	
}PACK GB28_DATA_AFN04_F7;
//////////////////////////////////////////////////////////////////////////
//F8 终端上行通信工作方式（以太专网或虚拟专网）
typedef struct GB28_DATA_AFN04_F8
{
	BYTE byWorkMode;	//工作模式 	D7：按位表示TCP/UDP，置"0"为TCP；置"1"为UDP。
						//D6：备用。
						// 	D5~D4：编码表示终端的三种工作模式，取值范围0~2依次表示混合模式、客户机模式、服务器模式，具体说明如下：
						//混合模式：终端在未建立任何网络连接的状态下，可接收其他网络节点发起的连接请求，也可以由特定条件触发连接动作，主动连接主站。
						//注：主动连接主站指主动连接本部分5.5.1.3.3"F3：主站IP地址和端口"中指定的服务器IP和端口。
						//客户机模式：在特定条件下主动连接主站。
						//服务器模式：等待其他网络节点主动连接终端。
						//D3~D2：备用。
						//D1~D0：编码表示当终端工作在客户机模式下的三种在线模式，取值范围1~3依次表示永久在线模式、被动激活模式、时段在线模式。
						//永久在线模式：即终端在上电后就主动连接主站。
						//被动激活模式：即终端等待主站激活信息，接收到激活信息后主动连接主站。
						//时段在线模式：即终端根据主站设置的允许在线时段主动连接主站。
 WORD wRedialInv;	//永久在线、时段在线模式重拨间隔 BIN	秒	2
	BYTE byRedialCnt;	//被动激活模式重拨次数	BIN	次	1

	BYTE byAutoOffTime;	//被动激活模式连续无通信自动断线时间	BIN	min	1
	BYTE byPerdFlag[3];	//时段在线模式允许在线时段标志 D0~D23按位顺序对应表示0~23点 1-在线 0-不在线
}PACK GB28_DATA_AFN04_F8;
//////////////////////////////////////////////////////////////////////////
//F9 终端事件记录配置设置 p0
typedef struct GB28_DATA_AFN04_F9
{
	BYTE byEventValidFlag[8]; //事件记录有效标志位 BS64 8
	BYTE byEventGradeFlag[8]; //事件重要性等级标志位 BS64 8
}PACK GB28_DATA_AFN04_F9;
//////////////////////////////////////////////////////////////////////////
//F10 终端电能表/交流采样装置配置参数 p0
typedef struct GB28_DATA_AFN04_F10_ARRAY
{
//改成WORD类型，纯粹是为规约层兼容
 WORD wMPSeq;	//电能表/交流采样装置序号 BIN 2 
 WORD wMPNo;	//所属测量点号 BIN 2
	BYTE byPortandBaud;	//通信端口号及速率 BIN 1
	BYTE byProtType;	//通信规约类型 BIN 1
	GB28_DATA_TYPE_12 dtAddr;//通信地址 数据格式12 6
	BYTE byPwd[6];		//通信密码 BIN 6
	BYTE byRC;					//电能费率个数BIN 1
	BYTE byRCandICandDC;		//有功电能示值整数位及小数位个数BIN 1
	GB28_DATA_TYPE_12 dtCJAddr;	//采集器地址
	BYTE byUserType;			//用户大类号及用户小类号
}PACK GB28_DATA_AFN04_F10_ARRAY;

typedef struct GB28_DATA_AFN04_F10
{
 WORD wMeterCnt;			//本次电能表/交流采样装置配置数量n BIN 2
   BYTE _byArrayStartAddr;		//ARRAY起始地址
}PACK GB28_DATA_AFN04_F10;

//////////////////////////////////////////////////////////////////////////
//F11 终端脉冲配置参数 p0
typedef struct GB28_DATA_AFN04_F11_ARRAY
{
	BYTE byPortNo;		//脉冲输入端口号 BIN 1
	BYTE byMPNo;		//所属测量点号 BIN 1
	BYTE byProp;		//脉冲属性 BS8 1
 WORD wMeterConst;	//电表常数k BIN 2
}PACK GB28_DATA_AFN04_F11_ARRAY;
typedef struct GB28_DATA_AFN04_F11
{
	BYTE byPulseCnt;	//本次脉冲配置路数 BIN 1
	BYTE _byArrayStartAddr;	//
}PACK GB28_DATA_AFN04_F11;

//////////////////////////////////////////////////////////////////////////
//F12 终端状态量输入参数 p0
typedef struct GB28_DATA_AFN04_F12
{
	BYTE byStateConFlag;  //状态量接入标志位（对应1~8 路状态量） BS8 1
	BYTE byStatePropFlag; //状态量属性标志位（对应1~8 路状态量） BS8 1
}PACK GB28_DATA_AFN04_F12;

//////////////////////////////////////////////////////////////////////////
//F13 终端电压/电流模拟量配置参数 p0
typedef struct GB28_DATA_AFN04_F13_ARRAY
{
	BYTE bySimPortNo; //电压/电流模拟量输入端口号 BIN 1
	BYTE byMPNo;	  //所属测量点号 BIN 1
	BYTE bySimProp;	  //电压/电流模拟量属性 BS8 1
}PACK GB28_DATA_AFN04_F13_ARRAY;
typedef struct GB28_DATA_AFN04_F13
{
	BYTE bySimCnt;	//本次电压/电流模拟量配置路数n BIN 1 
	BYTE _byArrayStartAddr;	//
}PACK GB28_DATA_AFN04_F13;

//////////////////////////////////////////////////////////////////////////
//F14 终端总加组配置参数 p0
typedef struct GB28_DATA_AFN04_F14_ARRAY2
{
	BYTE byMpandGrpFlag; //测量点号及总加标志 BIN 1
}PACK GB28_DATA_AFN04_F14_ARRAY2;
typedef struct GB28_DATA_AFN04_F14_ARRAY
{
	BYTE byGroupNo;		//总加组序号 BIN 1
	BYTE byGroupMPCnt;	//总加组的测量点数量m1 BIN 1
	BYTE _byArrayStartAddr;//
}PACK GB28_DATA_AFN04_F14_ARRAY;

typedef struct GB28_DATA_AFN04_F14
{
	BYTE byGroupCnt;	//本次总加组数量n BIN 1
	BYTE _byArrayStartAddr;	//
}PACK GB28_DATA_AFN04_F14;
//////////////////////////////////////////////////////////////////////////
//F15 有功总电能量差动越限事件参数设置 p0
typedef struct GB28_DATA_AFN04_F15_ARRAY
{
	BYTE byGrpNo;		//差动组号 BIN 1
	BYTE byDBGroupNo;	//对比总加组号 BIN 1
	BYTE byCZGroupNo;	//参照总加组号 BIN 1
	BYTE byFlag;		//参与差动的电能量的时间区间及对比方法标志 BS8 1
	BYTE byRelatValue;	//差动越限相对偏差值 BIN % 1
	GB28_DATA_TYPE_03 dtAbsValue; //差动越限绝对偏差值 数据格式03 kWh 4
}PACK GB28_DATA_AFN04_F15_ARRAY;

typedef struct GB28_DATA_AFN04_F15
{
	BYTE byGroupCnt;	//有功总电能量差动组数量n BIN 1
	BYTE _byArrayStartAddr;	//
}PACK GB28_DATA_AFN04_F15;

//////////////////////////////////////////////////////////////////////////
//F16 虚拟专网用户名、密码 p0
#	define USR_NAME_BYTE_CNT 32
#	define USR_PWD_BYTE_CNT 32

typedef struct GB28_DATA_AFN04_F16
{
	char szUserName[USR_NAME_BYTE_CNT];
	char szPwd[USR_PWD_BYTE_CNT];
}PACK GB28_DATA_AFN04_F16;
//////////////////////////////////////////////////////////////////////////
//组3
//////////////////////////////////////////////////////////////////////////
//F17 终端保安定值 p0
typedef struct GB28_DATA_AFN04_F17
{
	GB28_DATA_TYPE_02 dtBADValue; //保安定值 数据格式02 kW 2
}PACK GB28_DATA_AFN04_F17;
//////////////////////////////////////////////////////////////////////////
//F18 终端功控时段 p0
typedef struct GB28_DATA_AFN04_F18
{
	BYTE byGKStat[12]; //控制状态标识
}PACK GB28_DATA_AFN04_F18;
//////////////////////////////////////////////////////////////////////////
//F19 终端时段功控定值浮动系数 p0
typedef struct GB28_DATA_AFN04_F19
{
	GB28_DATA_TYPE_04 dtModulus; //时段功控定值浮动系数 数据格式04 % 1
}PACK GB28_DATA_AFN04_F19;
//////////////////////////////////////////////////////////////////////////
//F20 终端月电能量控定值浮动系数 p0
typedef struct GB28_DATA_AFN04_F20
{
	GB28_DATA_TYPE_04 dtModulus; //月电能量控定值浮动系数 数据格式04 % 1
}PACK GB28_DATA_AFN04_F20;
//////////////////////////////////////////////////////////////////////////
//F21 终端电能量费率时段和费率数 p0
typedef struct GB28_DATA_AFN04_F21
{
	BYTE byFLPeriod[48];	//费率时段
	BYTE byFLCnt;			//费率数
}PACK GB28_DATA_AFN04_F21;
//////////////////////////////////////////////////////////////////////////
//F22 终端电能量费率 p0
typedef struct GB28_DATA_AFN04_F22
{
	BYTE byFvNum;
	BYTE _byStartAddr; //第i 费率 数据格式03 厘/元 4
}PACK GB28_DATA_AFN04_F22;
//////////////////////////////////////////////////////////////////////////
//F23 终端催费告警参数 p0
typedef struct GB28_DATA_AFN04_F23
{
	BYTE byCFWarnFlag[3];	//催费告警允许∕禁止标志位 BS24 3
}PACK GB28_DATA_AFN04_F23;

//////////////////////////////////////////////////////////////////////////
//F24 终端抄表间隔设置 p0
typedef struct GB28_DATA_AFN04_F24
{
	BYTE byCBIntvl;	//终端抄表间隔时间 BIN min 1
}PACK GB28_DATA_AFN04_F24;
//////////////////////////////////////////////////////////////////////////
//组4
//////////////////////////////////////////////////////////////////////////
//F25 测量点基本参数 测量点号
typedef struct GB28_DATA_AFN04_F25
{
 WORD wDYBL;	//电压互感器倍率 BIN 2
 WORD wDLBL;	//电流互感器倍率 BIN 2
	GB28_DATA_TYPE_07 dtRatedV; //额定电压 数据格式07 V 2
	GB28_DATA_TYPE_22 dtRatedA;	//额定电流 数据格式22 A 1
	GB28_DATA_TYPE_23 dtRatedCharge;	//额定负荷 数据格式23 A 3
	BYTE byLineMode;	//电源接线方式 BS8 1
}PACK GB28_DATA_AFN04_F25;
//////////////////////////////////////////////////////////////////////////
//F26 测量点限值参数 测量点号
typedef struct GB28_DATA_AFN04_F26
{
	GB28_DATA_TYPE_07 dtVHGUpLmt;	//电压合格上限 数据格式07 V 2
	GB28_DATA_TYPE_07 dtVHGLowLmt;	//电压合格下限 数据格式07 V 2
	GB28_DATA_TYPE_07 dtVDXLmt;		//电压断相门限 数据格式07 V 2
	GB28_DATA_TYPE_07 dtVHGUp2Lmt;	//电压上上限（过压门限） 数据格式07 V 2
	BYTE	byVHGUp2TmLmt;				//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtVHGUp2ResPer;	//越限恢复系数	见附录A.5	%	2
	GB28_DATA_TYPE_07 dtVHGLow2Lmt; //电压下下限（欠压门限） 数据格式07 V 2
	BYTE	byVHGLow2TmLmt;				//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtVHGLow2ResPer;	//越限恢复系数	见附录A.5	%	2
	GB28_DATA_TYPE_25 dtAUp2Lmt;	//相电流上上限（过流门限） 数据格式25 A 3
	BYTE	byAUp2TmLmt;			//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtAUp2ResPer;	//越限恢复系数	见附录A.5	%	2
	GB28_DATA_TYPE_25 dtAUpLmt;		//相电流上限（额定电流门限） 数据格式25 A 3

	BYTE	byAUpTmLmt;				//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtAUpResPer;	//越限恢复系数	见附录A.5	%	2

	GB28_DATA_TYPE_25 dtA0UpLmt;	//零序电流上限 数据格式25 A 3

	BYTE	byA0UpTmLmt;			//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtA0UpResPer;	//越限恢复系数	见附录A.5	%	2
	GB28_DATA_TYPE_23 dtSZWUp2Lmt;	//视在功率上上限 数据格式23 kVA 3

	BYTE	bySZWUp2TmLmt;				//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtSZWUp2ResPer;	//越限恢复系数	见附录A.5	%	2

	GB28_DATA_TYPE_23 dtSZWUpLmt;	//视在功率上限 数据格式23 kVA 3

	BYTE	bySZWUpTmLmt;				//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtSZWUpResPer;	//越限恢复系数	见附录A.5	%	2

	GB28_DATA_TYPE_05 dtVImbalanceLmt;	//三相电压不平衡限值 数据格式05 % 2

	BYTE	byVImbalanceTmLmt;				//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtVImbalanceResPer;	//越限恢复系数	见附录A.5	%	2

	GB28_DATA_TYPE_05 dtAImbalanceLmt;	//三相电流不平衡限值 数据格式05 % 2

	BYTE	byAImbalanceTmLmt;				//越限持续时间	BIN	min	1
	GB28_DATA_TYPE_05 dtAImbalanceResPer;	//越限恢复系数	见附录A.5	%	2

	BYTE bySYTimeLmt;	//连续失压时间限值 BIN min 1

}PACK GB28_DATA_AFN04_F26;
//////////////////////////////////////////////////////////////////////////
//F27：测量点铜损、铁损参数
//typedef struct GB28_DATA_AFN04_F27_ARRAY
//{
//	GB28_DATA_TYPE_26 dtR;	//ABC相电阻R	数据格式26	Ω	2
//	GB28_DATA_TYPE_26 dtX;	//ABC相电抗X	数据格式26	Ω	2
//	GB28_DATA_TYPE_26 dtG;	//ABC相电导G	数据格式26	S	2
//	GB28_DATA_TYPE_26 dtB;	//ABC相电纳B	数据格式26	S	2
//}GB28_DATA_AFN04_F27_ARRAY;
typedef struct GB28_DATA_AFN04_F27
{
	GB28_DATA_TYPE_26 dtTT[12];		//测量点铜损、铁损参数
//	GB28_DATA_AFN04_F27_ARRAY aTT[3]; //测量点铜损、铁损参数
}PACK GB28_DATA_AFN04_F27;

typedef struct GB28_DATA_AFN04_F27_ARRAY
{
	BYTE byFreezeFlag;	//冻结信息类标识  从请求1 类数据（AFN=0CH）报文中F81~F121 中选取
	BYTE byFreezeDensity; //冻结密度
}PACK GB28_DATA_AFN04_F27_ARRAY;

///////////////////////////////////////////////
//F28 测量点功率因数分段限值 测量点号
typedef struct GB28_DATA_AFN04_F28
{
	GB28_DATA_TYPE_05 dtFactorLmt1;	//功率因数分段限值1 数据格式05 % 2
	GB28_DATA_TYPE_05 dtFactorLmt2;	//功率因数分段限值2 数据格式05 % 2
}PACK GB28_DATA_AFN04_F28;


typedef struct GB28_DATA_AFN04_F29
{//F29：终端当地电能表显示号
	char szLoclMeterNo[12];			//终端当地电能表显示号	ASCII	12
}PACK GB28_DATA_AFN04_F29;

typedef struct GB28_DATA_AFN04_F30
{//F30：台区集中抄表停抄/投抄设置
	BYTE runOrStop;		//台区集中抄表停抄/投抄设置	BIN 1
}PACK GB28_DATA_AFN04_F30;

typedef struct GB28_DATA_AFN04_F31_ARRAY
{
	GB28_DATA_TYPE_12 zbPortNo;				//载波从节点附属节点地址	数据格式12
}PACK GB28_DATA_AFN04_F31_ARRAY;

typedef struct GB28_DATA_AFN04_F31
{//F31：载波从节点附属节点地址
	BYTE byNum;		//本次设置的载波从节点附属节点地址个数	BIN 1
	BYTE _byArrayStartAddr;//数组开始地址
}PACK GB28_DATA_AFN04_F31;

//////////////////////////////////////////////////////////////////////////
//31-32备用
//////////////////////////////////////////////////////////////////////////
//组5
//////////////////////////////////////////////////////////////////////////
//F33：终端抄表运行参数设置
typedef struct GB28_DATA_AFN04_F33_ARRAY
{
	BYTE byPortNo;				//终端通信端口号	BIN	1
 WORD wRunCtrlFlag;		//台区集中抄表运行控制字	BS16	2	
 DWORD dwCBDate;		//抄表日-日期	BS32	4	
	GB28_DATA_TYPE_19 dtCBTime;	//抄表日-时间	见附录A.19	2	
	BYTE byCBIntvl;				//抄表间隔时间	BIN	1 （分钟）
	GB28_DATA_TYPE_18 dtAdjustTm;//对电表广播校时定时时间	见附录A.18	3
	BYTE byCBPerdNum;			//允许抄表时段数m（0≤m≤24）	BIN	1	
	BYTE _byArryStartAddr2;		//第1个允许抄表时段开始时间	见附录A.19	2	
								//第1个允许抄表时段结束时间	见附录A.19	2	
								//……	……	……	
								//第m个允许抄表时段开始时间	见附录A.19	2	
								//第m个允许抄表时段结束时间	见附录A.19	2	
}PACK GB28_DATA_AFN04_F33_ARRAY;
typedef struct GB28_DATA_AFN04_F33
{
	BYTE byNum;			//本次设置的参数块个数n	BIN	1	
	BYTE _byArrayStartAddr;//数组开始地址
}PACK GB28_DATA_AFN04_F33;

#if(MUSER == MAR_HU_BEI)	//zhj 2014.5.24
typedef struct GB28_DATA_AFN04_F801
{
 DWORD dwCBDate;   //抄表日期
    BYTE byCBPerdNum;      //时段个数	
	BYTE _byArrayStartAddr;//第1个允许抄表时段开始时间	见附录A.19	2
}PACK GB28_DATA_AFN04_F801;
#endif

//
typedef struct GB28_DATA_AFN04_F34_ARRAY
{ 
	BYTE byPortNo;				    //端口号 BIN 1
	BYTE byPortContrl;				//与终端接口端的通信控制字 BS8 1
 DWORD dwPortRate;			//与终端接口对应端的通信速率（bps） BIN 4
	//TPortSetCfg portSetCfg;
}PACK GB28_DATA_AFN04_F34_ARRAY;
typedef struct GB28_DATA_AFN04_F34
{//F34：集中器下行通信模块参数设置
	BYTE byNum;		         //本次设置的参数块个数	BIN 1
	BYTE _byArrayStartAddr;//数组开始地址
}PACK GB28_DATA_AFN04_F34;

typedef struct GB28_DATA_AFN04_F35_ARRAY
{ 
	WORD wVipMpNo;				//重点户的电能表/交流采样装置序号 BIN 2
}PACK GB28_DATA_AFN04_F35_ARRAY;
typedef struct GB28_DATA_AFN04_F35
{//F30：台区集中抄表停抄/投抄设置
	BYTE byVipNum;		//台区集中抄表重点户个数	BIN 1
	BYTE _byArrayStartAddr;//数组开始地址
}PACK GB28_DATA_AFN04_F35;
//F36 通信流量保护门限
typedef struct GB28_DATA_AFN04_F36
{
	DWORD dwFlowLmt; //BIN	字节	4
}PACK GB28_DATA_AFN04_F36;
//F37终端级联通信参数
typedef struct GB28_DATA_AFN04_F37_ARRAY
{
	WORD wAreaCode;		//被级联的行政区域码 BCD 2
	WORD wSAddr;		//被级联的终端地址 BIN 2
}PACK GB28_DATA_AFN04_F37_ARRAY;
typedef struct GB28_DATA_AFN04_F37
{
	BYTE byPortNo;		//终端级联通信端口号	BIN		1
	BYTE byCtrlFlag;	//终端级联通信控制字	BS8		1
	BYTE byReportTmLmt;	//接收等待报文超时时间	BIN	100ms	1
	BYTE byByteTmLmt;	//接收等待字节超时时间	BIN	10ms	1
	BYTE byReCnt;		//级联方（主动站）接收失败重发次数	BIN	次	1
	BYTE byCyc;			//级联巡测周期	BIN	min	1
	BYTE byJLNum;		//级联/被级联标志、及其对应的被级联/级联的终端个数n	BIN		1
	BYTE _byArryStartAddr;//数组开始地址
}PACK GB28_DATA_AFN04_F37;

typedef struct GB28_DATA_AFN04_F38_ARRAY2
{
	BYTE byInfoFlag;	//第1组信息类组所对应的信息类元标志位	BS8	1
						//……	……	1
						//第n组信息类组所对应的信息类元标志位	BS8	1
}PACK GB28_DATA_AFN04_F38_ARRAY2;
typedef struct GB28_DATA_AFN04_F38_ARRAY
{
	BYTE byUseLNo;		//用户小类号	BIN	1
	BYTE byInfoNum;		//信息类组数n	BIN	1
	BYTE _byArry2StartAddr;//
}PACK GB28_DATA_AFN04_F38_ARRAY;
typedef struct GB28_DATA_AFN04_F38
{
	BYTE byUsrHNo;		//本次设置所对应的用户大类号	BIN	1
	BYTE byUsrLNum;		//本次设置的组数m（m≤该用户大类号下支持的用户小类号个数）	BIN	1
	BYTE _byArryStartAddr;//
}PACK GB28_DATA_AFN04_F38;
typedef GB28_DATA_AFN04_F38 GB28_DATA_AFN04_F39;

//////////////////////////////////////////////////////////////////////////
//组6
#if(MFK_EK || MFK_PK)
//////////////////////////////////////////////////////////////////////////
//F41 时段功控定值 总加组号
typedef struct GB28_DATA_AFN04_F41_ARRAY2
{
	GB28_DATA_TYPE_02 dtGKConstant;	//时段 i 功控定值 数据格式02 kW 2
}PACK GB28_DATA_AFN04_F41_ARRAY2;
typedef struct GB28_DATA_AFN04_F41_ARRAY
{
	BYTE byPerNo;	//时段号 BS8 1
	BYTE _byArray2StartAddr;	//数组2开始地址
}PACK GB28_DATA_AFN04_F41_ARRAY;
typedef struct GB28_DATA_AFN04_F41
{
	BYTE byFlag;	//方案标志 BS8 1
	BYTE _byArrayStartAddr;	//数组1开始地址
}PACK GB28_DATA_AFN04_F41;
///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F41FirstArray
//	函数功能 : 获取第一套方案
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : 
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F41_ARRAY* GetGB28Afn04F41FirstArray( GB28_DATA_AFN04_F41* );

///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F41NextArray
//	函数功能 : 获取下一套方案
//	处理过程 : 
//	备    注 : 
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : 参数GB28_DATA_AFN04_F41_ARRAY*为上次获取的指针
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F41_ARRAY* GetGB28Afn04F41NextArray( GB28_DATA_AFN04_F41_ARRAY* );

///////////////////////////////////////////////////////////////
//	函 数 名 : GetGB28Afn04F41FirstArray2
//	函数功能 : 获取第一个时段
//	处理过程 : 
//	备    注 : 后续的指针直接++即可
//	作    者 : 王福广
//	时    间 : 2007年11月20日
//	返 回 值 : 如果没有返回NULLP
//	参数说明 : GB28_DATA_AFN04_F41_ARRAY*为上次获取的指针
///////////////////////////////////////////////////////////////
GB28_DATA_AFN04_F41_ARRAY2* GetGB28Afn04F41FirstArray2( GB28_DATA_AFN04_F41_ARRAY* );

//////////////////////////////////////////////////////////////////////////
//F42 厂休功控参数 总加组号
typedef struct GB28_DATA_AFN04_F42
{
	GB28_DATA_TYPE_02 dtValue;		//厂休控定值 数据格式02 kW 2
	GB28_DATA_TYPE_19 dtStartTime;	//限电起始时间 数据格式19 分时 2
	BYTE byConTime;			//限电延续时间（范围1~48） BIN 0.5h 1
	BYTE byWeekDayFlag;		//每周限电日：D1~D7 表示星期一~星期日，D0=0 BS8 1
}PACK GB28_DATA_AFN04_F42;

//////////////////////////////////////////////////////////////////////////
//F43 功率控制的功率计算滑差时间 总加组号
typedef struct GB28_DATA_AFN04_F43
{
	BYTE byHCTime;		//功率控制的功率计算滑差时间（范围：1~60）BIN min 1
}PACK GB28_DATA_AFN04_F43;
//////////////////////////////////////////////////////////////////////////
//F44 营业报停控参数 总加组号
typedef struct GB28_DATA_AFN04_F44
{
	GB28_DATA_TYPE_20 dtBTStartTime;	//报停起始时间 数据格式20 日月年 3
	GB28_DATA_TYPE_20 dtBTEndTime;	//报停结束时间 数据格式20 日月年 3
	GB28_DATA_TYPE_02 dtBTValue;	//报停控功率定值 数据格式02 kW 2
}PACK GB28_DATA_AFN04_F44;

//////////////////////////////////////////////////////////////////////////
//F45 功控轮次设定 总加组号
typedef struct GB28_DATA_AFN04_F45
{
	BYTE byLCFlag;		//功控轮次标志位 BS8 1
}PACK GB28_DATA_AFN04_F45;

//////////////////////////////////////////////////////////////////////////
//F46 月电量控定值 总加组号
typedef struct GB28_DATA_AFN04_F46
{
	GB28_DATA_TYPE_03 dtValue;	//月电量控定值 数据格式03 kWh/MWh 4
}PACK GB28_DATA_AFN04_F46;

//////////////////////////////////////////////////////////////////////////
//F47 购电量（费）控参数 总加组号
typedef struct GB28_DATA_AFN04_F47
{
 DWORD dwNoteNo;	//购电单号 BIN 4
	BYTE byFreshFlag;		//追加/刷新标志 BIN 1
	GB28_DATA_TYPE_03 dtBuyValue;	//购电量（费）值 数据格式03 kWh/厘 4
	GB28_DATA_TYPE_03 dtWarnLmt;	//报警门限值 数据格式03 kWh/厘 4
	GB28_DATA_TYPE_03 dtCutLmt;		//跳闸门限值 数据格式03 kWh/厘 4
}PACK GB28_DATA_AFN04_F47;

//////////////////////////////////////////////////////////////////////////
//F48 电控轮次设定 总加组号
typedef struct GB28_DATA_AFN04_F48
{
	BYTE byDKLCFlag;		//电控轮次标志位 BS8 1
}PACK GB28_DATA_AFN04_F48;

//////////////////////////////////////////////////////////////////////////
//组7
//////////////////////////////////////////////////////////////////////////
//F49 功控告警时间 控制轮次
typedef struct GB28_DATA_AFN04_F49
{
	BYTE byGKWarnTime;		//功控告警时间 BIN min 1
}PACK GB28_DATA_AFN04_F49;
//////////////////////////////////////////////////////////////////////////
//F50~F56 备用
//////////////////////////////////////////////////////////////////////////
//组8
#endif//#if(MFK_EK || MFK_PK)
//////////////////////////////////////////////////////////////////////////
//F57 终端声音告警允许∕禁止设置 p0
typedef struct GB28_DATA_AFN04_F57
{
	BYTE byVoiceWarn[3];		//声音告警允许∕禁止标志位 BS24 3
}PACK GB28_DATA_AFN04_F57;
//////////////////////////////////////////////////////////////////////////
//F58 终端自动保电参数 p0
typedef struct GB28_DATA_AFN04_F58
{
	BYTE byNoComTime;		//允许与主站连续无通信时间 BIN h 1
}PACK GB28_DATA_AFN04_F58;

//////////////////////////////////////////////////////////////////////////
//F59 电能表异常判别阈值设定 p0
typedef struct GB28_DATA_AFN04_F59
{
	GB28_DATA_TYPE_22 dtCCLmt;	//电能量超差阈值 数据格式22 1
	GB28_DATA_TYPE_22 dtFZLmt;	//电能表飞走阈值 数据格式22 1
	BYTE byTZLmt;		//电能表停走阈值 BIN 15min 1
	WORD wXSLmt;		//电能表校时阈值 BIN sec 2
}PACK GB28_DATA_AFN04_F59;

//////////////////////////////////////////////////////////////////////////
//F60 谐波限值 p0
typedef struct GB28_DATA_AFN04_F60
{
	GB28_DATA_TYPE_05 dtDYUpLmtTotl;	//总畸变电压含有率上限 数据格式05 % 2
	GB28_DATA_TYPE_05 dtDYUpLmtOdd;		//奇次谐波电压含有率上限 数据格式05 % 2
	GB28_DATA_TYPE_05 dtDYUpLmtEven;	//偶次谐波电压含有率上限 数据格式05 % 2

	GB28_DATA_TYPE_05 dtDYUpLmtEvenArry[9];	//偶[2~18]次谐波电压含有率上限 数据格式05 % 2
	GB28_DATA_TYPE_05 dtDYUpLmtOddArry[9];	//奇[3~19]次谐波电压含有率上限 数据格式05 % 2

	GB28_DATA_TYPE_06 dtDLUpLmtTotl;	//总畸变电流有效值上限 数据格式06 A 2
	GB28_DATA_TYPE_06 dtDLUpLmtEven[9];	//偶[2~18]次谐波电流有效值上限 数据格式06 A 2 
	GB28_DATA_TYPE_06 dtDLUpLmtOdd[9];	//奇[3~19]次谐波电流有效值上限 数据格式06 A 2 
}PACK GB28_DATA_AFN04_F60;
//////////////////////////////////////////////////////////////////////////
//F61 直流模拟量接入参数 p0
typedef struct GB28_DATA_AFN04_F61
{
	BYTE bySimFlag;		//直流模拟量接入标志位 BS8 1
}PACK GB28_DATA_AFN04_F61;
//63~F64 备用
//////////////////////////////////////////////////////////////////////////
//F63 通信流量保护门限
//////////////////////////////////////////////////////////////////////////
//组9
//////////////////////////////////////////////////////////////////////////
//F65 定时发送1 类数据任务设置 任务号
typedef struct GB28_DATA_AFN04_F65_ARRAY
{
	GB28_DATA_UNIT_ID dataUnitID;	//数据单元标识
}PACK GB28_DATA_AFN04_F65_ARRAY;

typedef struct GB28_DATA_AFN04_F65
{
	BYTE byCycle;			//D6~D7周期单位 D0~D5 定时发送周期 BIN 1
	GB28_DATA_TYPE_01 dtSendPt;//发送基准时间：秒分时日月年 数据格式1 6
	BYTE byCurveR;			//曲线数据抽取倍率R BIN 1 
	BYTE byDUIDCnt;			//数据单元标识个数n BIN 1 
	BYTE _byArrayStartAddr;	//数组开始地址
}PACK GB28_DATA_AFN04_F65;
//////////////////////////////////////////////////////////////////////////
//F66 定时发送2 类数据任务设置 任务号
typedef GB28_DATA_AFN04_F65_ARRAY GB28_DATA_AFN04_F66_ARRAY;
typedef GB28_DATA_AFN04_F65 GB28_DATA_AFN04_F66;

//////////////////////////////////////////////////////////////////////////
//F67 定时发送1 类数据任务启动/停止设置 任务号
typedef struct GB28_DATA_AFN04_F67
{
	BYTE byTaskFlag;			//置“55H”：启动；置“AAH”停止；其它数值无效
}PACK GB28_DATA_AFN04_F67;
//////////////////////////////////////////////////////////////////////////
//F68 定时发送2 类数据任务启动/停止设置 任务号
typedef GB28_DATA_AFN04_F67 GB28_DATA_AFN04_F68;

//////////////////////////////////////////////////////////////////////////
//F69~F72 备用
//////////////////////////////////////////////////////////////////////////
//组10
//////////////////////////////////////////////////////////////////////////
#if(MAX_CAP_NUM)
//F73 电容器参数 测量点号
typedef struct GB28_DATA_AFN04_F73_ARRAY
{
	BYTE byParamFlag;			//D7-D6共补/分补 D5-D3备用=0 D2-D0分补相A、B、C BS8 1
	GB28_DATA_TYPE_02 dtCap;	//电容装见容量 数据格式02 kVA 2
}PACK GB28_DATA_AFN04_F73_ARRAY;
#	define AFN04_F73_ARRY_SIZE 16
typedef struct GB28_DATA_AFN04_F73
{
	GB28_DATA_AFN04_F73_ARRAY arrayParam[AFN04_F73_ARRY_SIZE];
}PACK GB28_DATA_AFN04_F73;


//////////////////////////////////////////////////////////////////////////
//F74 电容器投切运行参数 测量点号
typedef struct GB28_DATA_AFN04_F74
{
	GB28_DATA_TYPE_05 dtFactor;		//目标功率因数 数据格式05 % 2
	GB28_DATA_TYPE_23 dtEnterLmt;	//投入无功功率门限 数据格式23 kvar 3
	GB28_DATA_TYPE_23 dtCutLmt;		//切除无功功率门限 数据格式23 kvar 3
	BYTE byDelayTime;				//延时时间 BIN sec 1
	BYTE byActIntvl;				//动作时间间隔 BIN min 1
}PACK GB28_DATA_AFN04_F74;

//////////////////////////////////////////////////////////////////////////
//F75 电容器保护参数 测量点号
typedef struct GB28_DATA_AFN04_F75
{
	GB28_DATA_TYPE_07 dtOverV;		//过电压 数据格式07 V 2
	GB28_DATA_TYPE_07 dtOverVDif;	//过电压回差值 数据格式07 V 2
	GB28_DATA_TYPE_07 dtOweV;		//欠电压 数据格式07 V 2
	GB28_DATA_TYPE_07 dtOweVDif;	//欠电压回差值 数据格式07 V 2
	GB28_DATA_TYPE_05 dtAUpLmt;		//总畸变电流含有率上限 数据格式05 % 2
	GB28_DATA_TYPE_05 dtALmtDif;	//总畸变电流含有率越限回差值 数据格式05 % 2
	GB28_DATA_TYPE_05 dtVUpLmt;		//总畸变电压含有率上限 数据格式05 % 2
	GB28_DATA_TYPE_05 dtVLmtDif;	//总畸变电压含有率越限回差值 数据格式05 % 2
}PACK GB28_DATA_AFN04_F75;
//////////////////////////////////////////////////////////////////////////
//F76 电容器投切控制方式 测量点号
typedef struct GB28_DATA_AFN04_F76
{
	BYTE byCtrlMode;	//控制方式 BIN 1 : 1：当地控制；2：远方遥控；3：闭锁：4：解锁；其它：备用
}PACK GB28_DATA_AFN04_F76;
#endif//#if(MAX_CAP_NUM)

//////////////////////////////////////////////////////////////////////////
//F77~F80 备用
//////////////////////////////////////////////////////////////////////////
//组11
//////////////////////////////////////////////////////////////////////////
//F81 直流模拟量变比 直流模拟量点号
typedef struct GB28_DATA_AFN04_F81
{
	GB28_DATA_TYPE_02 wZLStart;	//直流模拟量量程起始值 数据格式02 2
	GB28_DATA_TYPE_02 wZLEnd;	//直流模拟量量程终止值 数据格式02 2
}PACK GB28_DATA_AFN04_F81;

//////////////////////////////////////////////////////////////////////////
//F82 直流模拟量限值 直流模拟量点号
typedef struct GB28_DATA_AFN04_F82
{
	GB28_DATA_TYPE_02 dtSimUpLmt;	//直流模拟量上限 数据格式02 2
	GB28_DATA_TYPE_02 dtSimLowLmt;	//直流模拟量下限 数据格式02 2
}PACK GB28_DATA_AFN04_F82;

//////////////////////////////////////////////////////////////////////////
//F83 直流模拟量冻结参数 直流模拟量点号
typedef struct GB28_DATA_AFN04_F83
{
	BYTE bySimDensity;	//直流模拟量冻结密度 BIN 1
}PACK GB28_DATA_AFN04_F83;

#if(MUSER == MAR_SHAN_DONG)
//F88 电能表资产编号 测量点号
typedef struct GB28_DATA_AFN04_F88
{
	BYTE byMeterAssNo[15];   //BCD
}PACK GB28_DATA_AFN04_F88;
#endif

//////////////////////////////////////////////////////////////////////////
//F84~F248 备用
typedef struct GB28_DATA_AFN04_F89
{
	WORD wAreaCode;		//行政区划 BCD
	WORD wFKAddr;		//终端地址 BIN
}PACK GB28_DATA_AFN04_F89;

typedef struct GB28_DATA_AFN04_F90
{
	BYTE byChanel;		//无线信道组 BIN
	BYTE byW;		    //无线信道发射功率 BIN
}PACK GB28_DATA_AFN04_F90;

typedef struct GB28_DATA_AFN04_F91
{
	GB28_DATA_TYPE_28 dtLong;//经度
	GB28_DATA_TYPE_28 dtLat; //纬度
}PACK GB28_DATA_AFN04_F91;

typedef struct GB28_DATA_AFN04_F150
{
	BYTE byValidFlag[256];  //有效标志
	BYTE byChangeFlag[256]; //变更标志
}PACK GB28_DATA_AFN04_F150;
typedef struct GB28_DATA_AFN04_F97_ARRAY
{
  WORD wMPNo;
}PACK GB28_DATA_AFN04_F97_ARRAY;
typedef struct GB28_DATA_AFN04_F97
{
	BYTE byFlagCJ; //停电采集标志 D0:1有效,D0:0无效，D1~7备用
	BYTE byCJGap; //采集间隔  单位:小时
	BYTE byCJTmLmt;  //停电事件抄读时间限值  单位: min
 WORD wNum;  //数量
	BYTE byArrayAddres; //数组开始地址
}PACK GB28_DATA_AFN04_F97;

typedef struct GB28_DATA_AFN04_F98
{
 WORD wTDTMMinGap; //停电时间最小有效间隔  单位：分钟
 WORD wTDTMMaxGap; //最大有效间隔  单位：分钟
 WORD wTMBELmt; //起止时间偏差限值 单位：分钟
 WORD wTmSecLmt;//时间区段限值   单位：秒
	GB28_DATA_TYPE_07 dtVOffLmt;  //单位: V
	GB28_DATA_TYPE_07 dtVOnLmt;
	BYTE byUPFlag;  //停电事件主动上报标志位 D0: 置1判断ERC14上电事件的DO,置0 不判断;D1:置1判断ERC14上电事件的D1,置0 不判断.D2~7备用
}PACK GB28_DATA_AFN04_F98;
//因为电表事件采集加入
//曲线数据冻结密度
typedef struct GB28_DATA_AFN04_F104_UP{
	BYTE byFnCurveNum;		//曲线个数
	BYTE byArrayStartAddr;	
}PACK GB28_DATA_AFN04_F104_UP;

typedef struct GB28_DATA_AFN04_F104{
	BYTE byFnType;			//曲线代号
	BYTE byFrzType;			//冻结密度
}PACK GB28_DATA_AFN04_F104;

//电能表数据分类参数
typedef struct GB28_DATA_AFN04_F105{
	BYTE byDataType;		//数据分类
}PACK GB28_DATA_AFN04_F105;

//电能表数据分级参数
typedef struct GB28_DATA_AFN04_F106_ARRAY{
	DWORD dwDI;				//数据标识
	BYTE  byLevel;			//数据级别(1~3)	
}PACK GB28_DATA_AFN04_F106_ARRAY;

typedef struct GB28_DATA_AFN04_F106{
	BYTE byMeterNum;		//本次设置的电能表个数
	BYTE byArrayStartAddr;	//数组起始地址	
}PACK GB28_DATA_AFN04_F106;

//数据分级周期
typedef struct GB28_DATA_AFN04_F107{
	BYTE byPeriod;			//周期
	BYTE byUnit;			//周期单位	
}PACK GB28_DATA_AFN04_F107;

/*#if(GB2008_DEFINE_EX==BEI_JING_EX)
//F112 采集器与电能表参数对应关系 p0
typedef struct GB28_DATA_AFN04_F89
{
	BYTE byChanel;		//无线信道号
	BYTE byPower;		//主无线模块发射功率
	BYTE byBaud;		//无线空中波特率
	WORD wNetFlag;		//无线网络标识
	BYTE byRouterMode;	//路由方式
	WORD wReserve;		//保留
}PACK GB28_DATA_AFN04_F89;
#endif*/

#if(GB2008_DEFINE_EX==JIANG_SU_EX)
//F112 采集器与电能表参数对应关系 p0
typedef struct GB28_DATA_AFN04_F112_ARRAY
{
 WORD wMPSeq;	//序号 BIN 2 
	BYTE byAddr[6];		//电能表地址
	BYTE byCLLAddr[6];	//采集器资产号
	BYTE byStatus;		//变更状态
}PACK GB28_DATA_AFN04_F112_ARRAY;

typedef struct GB28_DATA_AFN04_F111
{
	BYTE byPort;	//端口号
	BYTE bySearchOnOff;		//自维护任务启停标志
	GB28_DATA_TYPE_18 dtSearchTm;		//自维护起始时间 数据格式18 分时日 3
	BYTE bySearchHour;	//自维护允许执行时间(小时数)
}PACK GB28_DATA_AFN04_F111;

typedef struct GB28_DATA_AFN04_F112
{
	 WORD wNum;		   //本次数量N	
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN04_F112;
#endif

//电表对终端对时开关(WSD扩充)
typedef struct GB28_DATA_AFN04_F238{
	DWORD dwCtrl;			//控制标识字	
}PACK GB28_DATA_AFN04_F238;

#if(MUSER==MAR_ZHE_JIANG)
typedef struct GB28_DATA_AFN04_F296
{
	BYTE bySTSetTime[256];		//电表对时误差状态：按位表示符合查询条件的测量点的误差状态，1表示符合查询条件的测量点，0表示不符合查询条件的测量点。Dn表示n号测量点。
}PACK GB28_DATA_AFN04_F296;
typedef struct GB28_DATA_AFN04_F297
{
	BYTE bySetTimeEN;			//是否允许终端自动对时
	BYTE bySetTimeCyc;			//对时周期
	GB28_DATA_TYPE_19 dtSetTimeS;	//对时开始时间	见附录A.19	2	
	GB28_DATA_TYPE_19 dtSetTimeE;	//对时结束时间	见附录A.19	2
	BYTE byMin_Time;				//对时最短间隔
	BYTE bySetTimeNum;				//允许对时次数
	BYTE byRTCTimeLmt;					//时钟误差阀值
	BYTE byMax_TimeSD;				//上电时间生成生成最大延时时间
}PACK GB28_DATA_AFN04_F297;
typedef struct GB28_DATA_AFN04_F298
{
	BYTE bySetTimeEN;			//是否允许终端自动对时
	BYTE bySetTimeCyc;			//对时周期
	GB28_DATA_TYPE_19 dtSetTimeS;	//对时开始时间	见附录A.19	2	
	GB28_DATA_TYPE_19 dtSetTimeE;	//对时结束时间	见附录A.19	2
	BYTE bySetTimeNum;				//允许对时次数
	BYTE byRTCTimeLmt;					//时钟误差阀值
}PACK GB28_DATA_AFN04_F298;
typedef struct GB28_DATA_AFN04_F299
{
	BYTE byType;	//通道类型 1GPRS 2CDMA 3Ethernet 4Phone 5PLC
	BYTE t_QueryTime[9];		//集中器查询时间 9 
	BYTE t_ReceiverTime[9];		//主站接收时间9
	BYTE t_ResponseTime[9];	 //主站响应时间9
}PACK GB28_DATA_AFN04_F299;
#endif

//////////////////////////////////////////////////////////////////////////

#if(!__arm)
#pragma pack()
#endif


//移动当前指针
void MoveNextAfn04( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
DWORD GetAfn04FnSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax, WORD pn );
BOOL Afn04pnIsValid( Fn_TYPE ft, WORD pn );
//处理AFN04请求
void DealAfn04( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

//转换函数

BOOL GB28A04F3839Trans( GB28_DATA_AFN04_F38 *pA04F38, GB28_DATA_AFN0A_F38_DWN *pA0AF38, BYTE byFn, TRANS_DIR td );

#if(MFK_EK || MFK_PK)
BOOL GB28A04F41Trans( GB28_DATA_AFN04_F41 *pF41, BYTE byGrpNo, DWORD *pdwFlag, long *pArray, TRANS_DIR td );
BOOL GB28A04F18ToPkTM( GB28_DATA_AFN04_F18 *pF18, TPkTM *pCfg, TRANS_DIR td );
BOOL GB28A04F21ToEkTM( GB28_DATA_AFN04_F21 *pF21, TEkTM *pCfg, TRANS_DIR td );
#endif//#if(MFK_EK || MFK_PK)

void GB28PhoneByte2Char( BYTE byBuf[8], char szPhone[17], TRANS_DIR td );
BOOL GB28A04F10ToMetCfg( GB28_DATA_AFN04_F10_ARRAY *pF10Arry, TMetCfg *pCfg, TRANS_DIR td );
BOOL GB28A04F14ToGrpCfg( GB28_DATA_AFN04_F14_ARRAY *pF14Arry, TGrpCfg *pCfg, TRANS_DIR td );
BOOL GB28A04F15ToDifCfg( GB28_DATA_AFN04_F15_ARRAY *pF15Arry, TDiffCfg *pCfg, TRANS_DIR td );
BOOL GB28A04F65ToFKTaskCfg( GB28_DATA_AFN04_F65 *pF65, TTkGBCfg *pCfg, TRANS_DIR td );
BOOL GB28A04F33ToCBCfg( GB28_DATA_AFN04_F33_ARRAY *pF33Arry, TRANS_DIR td );
BOOL GB28A04F21ToEkTM( GB28_DATA_AFN04_F21 *pF21, TEkTM *pCfg, TRANS_DIR td );
GB28_DATA_AFN04_F14_ARRAY* GetAfn04F14NextArray( GB28_DATA_AFN04_F14_ARRAY* pPrv );

GB28_DATA_AFN04_F31_ARRAY* GetAfn04F31NextArray( GB28_DATA_AFN04_F31_ARRAY* pPrv );
GB28_DATA_AFN04_F33_ARRAY* GetAfn04F33NextArray( GB28_DATA_AFN04_F33_ARRAY* pPrv );
BOOL mp_ZBNodeAddrF31(WORD wNo,GB28_DATA_AFN04_F31_ARRAY *pF31Arry,BYTE byNum,TRANS_DIR td);
extern BYTE WorkTimeCheck(void);
extern BYTE byPubNum;
#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_04_H_

