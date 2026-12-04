///////////////////////////////////////////////////////////////
//	文 件 名 : GB2008DataDef.h
//	文件功能 :
//	作    者 : 
//	创建时间 : 2009年3月25日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录 :  
// 2014.5.6 zhj 增加ERC51/ERC52的宏定义（安徽扩展）
///////////////////////////////////////////////////////////////
#ifndef _GB_2008_DATA_TYPE_DEF_H_
#define _GB_2008_DATA_TYPE_DEF_H_
#include "_def.h"
#include "Flats.h"

#if(MD_GB2008==YES)
#include <stdlib.h>

/********************************************************************
	created:	2007/06/27
	created:	27:6:2007   22:47
	filename: 	D:\网络表\研发库\Apps\DF6203\GB2008\GB2008DataDef.h
	file path:	D:\网络表\研发库\Apps\DF6203\GB2008
	file base:	GB2008DataDef
	file ext:	h
	author:		王福广
	
	purpose:	GB2008 数据格式定义
*********************************************************************/
//#define FK_2005			0	//负控2005规约
//#define DLT698_41_200X	1	//DLT698.41规约
#define DLT698_BPG		3	//报批稿DLT698规约
#if(GB_RULE==GB_FK376_1)
# define CUR_RULE DLT698_BPG
#endif

#define MAX_MET_LEN	38
#define MAX_TX_NUM_F10	((GB28_BUF_SIZE)/MAX_MET_LEN)

#define STANDARD		0
#define CHONG_QING_EX	1		//重庆扩展
#define JIANG_SU_EX		2		//江苏扩展
#define BEI_JING_EX		3		//北京扩展

#if(MUSER == MAR_CHONG_QING)
	#define GB2008_DEFINE_EX	CHONG_QING_EX	
#endif
#if(MUSER == MAR_JIANG_SU)
	#define GB2008_DEFINE_EX	JIANG_SU_EX	
#endif
#if(MUSER == MAR_BEI_JING)
	#define GB2008_DEFINE_EX	BEI_JING_EX	
    #define MAX_F172_NUM 50
#endif

//.#define WEIHU_GPRS_DEBUG	0;//把维护口当GRPS口(只能在调试时使用)
#ifndef GB2008_DEFINE_EX
#	define GB2008_DEFINE_EX	STANDARD
#endif
#define XTT_UP 0	//根据最近主动上报时间为参考时间
#define XTT_ALL 1	//根据最近通信报文时间为参考时间
#define XIN_TIAO_TYPE XTT_ALL
#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif
#endif	
		
#if(MOS_MSVC)
#pragma pack(1)
#endif

//数据格式01
typedef struct GB28_DATA_TYPE_01
{
	BYTE bySec;		//秒 BCD 码十位 BCD 码个位
	BYTE byMin;		//分 BCD 码十位 BCD 码个位
	BYTE byHour;	//时 BCD 码十位 BCD 码个位
	BYTE byDay;		//日 BCD 码十位 BCD 码个位
	BYTE byWdandMon;//星期-月|7-5:星期 BCD 码个位 |4:月BCD 码十位 |3-0:月 BCD 码个位
	BYTE byYear;	//年 BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_01;

//数据格式02
typedef struct GB28_DATA_TYPE_02
{
	BYTE by1;	//BCD 码十位 BCD 码个位
	BYTE by2;	// G3 G2 G1 S BCD 码百位 S=0，表示数据为正值，S=1，表示数据为负值
}PACK GB28_DATA_TYPE_02;
//G3 G2 G1  N 含义(10的N次方)
//0  0  0	4
//0  0  1	3
//0  1  0	2
//0  1  1	1
//1  0  0	0
//1  0  1	-1
//1  1  0	-2
//1  1  1	-3

//数据格式03
typedef struct GB28_DATA_TYPE_03
{
	BYTE by1;	//BCD 码十位 BCD 码个位
	BYTE by2;	//BCD 码千位 BCD 码百位
	BYTE by3;	//BCD 码十万位 BCD 码万位
	BYTE by4;	//D7:0 D6:G D5:0 D4:S BCD 码百万位 G=0，表示单位为kWh、厘；G=1，表示单位为MWh、元
}PACK GB28_DATA_TYPE_03;

//数据格式04
typedef struct GB28_DATA_TYPE_04
{
	BYTE by1;	// 7:S0  6-4: BCD 码十位 3-0: BCD 码个位  S0=0，表示上浮；S0=1，表示下浮
}PACK GB28_DATA_TYPE_04;

//数据格式05
typedef struct GB28_DATA_TYPE_05
{
	BYTE by1;	//BCD 码个位 BCD 码十分位
	BYTE by2;	//D7:S 6-4: BCD 码百位 BCD 码十位
}PACK GB28_DATA_TYPE_05;

//数据格式06
typedef struct GB28_DATA_TYPE_06
{
	BYTE by1;	//BCD 十分位 BCD 百分位
	BYTE by2;	//D7:S 6-4: BCD 十位 BCD 个位
}PACK GB28_DATA_TYPE_06;

//数据格式07
typedef struct GB28_DATA_TYPE_07
{
	BYTE by1;	//BCD 个位 BCD 十分位
	BYTE by2;	//BCD 百位 BCD 十位
}PACK GB28_DATA_TYPE_07;

//数据格式08
typedef struct GB28_DATA_TYPE_08
{
	BYTE by1;	//BCD 码十位 BCD 码个位
	BYTE by2;	//BCD 码千位 BCD 码百位
}PACK GB28_DATA_TYPE_08;

//数据格式09
typedef struct GB28_DATA_TYPE_09
{
	BYTE by1;	//BCD 码千分位 BCD 码万分位
	BYTE by2;	//BCD 码十分位 BCD 码百分位
	BYTE by3;	//7:S 6-4:BCD 码十位 3-0: BCD 码个位
}PACK GB28_DATA_TYPE_09;

//数据格式10
typedef struct GB28_DATA_TYPE_10
{
	BYTE by1;	//BCD 码十位 BCD 码个位
	BYTE by2;	//BCD 码千位 BCD 码百位
	BYTE by3;	//BCD 码十万位 BCD 码万位
}PACK GB28_DATA_TYPE_10;

//数据格式11
typedef struct GB28_DATA_TYPE_11
{
	BYTE by1;	//BCD 码十分位 BCD 码百分位
	BYTE by2;	//BCD 码十位 BCD 码个位
	BYTE by3;	//BCD 码千位 BCD 码百位
	BYTE by4;	//BCD 码十万位 BCD 码万位
}PACK GB28_DATA_TYPE_11;

//数据格式12
typedef struct GB28_DATA_TYPE_12
{
	BYTE by1;	//BCD 码十位 BCD 码个位
	BYTE by2;	//BCD 码千位 BCD 码百位
	BYTE by3;	//BCD 码十万位 BCD 码万位
	BYTE by4;	//BCD 码千万位 BCD 码百万位
	BYTE by5;	//BCD 码十亿位 BCD 码亿位
	BYTE by6;	//BCD 码千亿位 BCD 码百亿位
}PACK GB28_DATA_TYPE_12;

//数据格式13
typedef struct GB28_DATA_TYPE_13
{
	BYTE by1;	//BCD 码千分位 BCD 码万分位
	BYTE by2;	//BCD 码十分位 BCD 码百分位
	BYTE by3;	//BCD 码十位 BCD 码个位
	BYTE by4;	//BCD 码千位 BCD 码百位
}PACK GB28_DATA_TYPE_13;

//数据格式14
typedef struct GB28_DATA_TYPE_14
{
	BYTE by1;	//BCD 码千分位 BCD 码万分位
	BYTE by2;	//BCD 码十分位 BCD 码百分位
	BYTE by3;	//BCD 码十位 BCD 码个位
	BYTE by4;	//BCD 码千位 BCD 码百位
	BYTE by5;	//BCD 码十万位 BCD 码万位
}PACK GB28_DATA_TYPE_14;

//数据格式15
typedef struct GB28_DATA_TYPE_15
{
	BYTE byMin;		// BCD 码十位 BCD 码个位	
	BYTE byHour;	// BCD 码十位 BCD 码个位
	BYTE byDay;		// BCD 码十位 BCD 码个位
	BYTE byMon;		// BCD 码十位 BCD 码个位
	BYTE byYear;	// BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_15;

//数据格式16
typedef struct GB28_DATA_TYPE_16
{
	BYTE bySec;		// BCD 码十位 BCD 码个位
	BYTE byMin;		// BCD 码十位 BCD 码个位
	BYTE byHour;	// BCD 码十位 BCD 码个位
	BYTE byDay;		// BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_16;

//数据格式17
typedef struct GB28_DATA_TYPE_17
{
	BYTE byMin;		//分 BCD 码十位 BCD 码个位
	BYTE byHour;	//时 BCD 码十位 BCD 码个位
	BYTE byDay;		//日 BCD 码十位 BCD 码个位
	BYTE byMon;		//月 BCD 码十位 BCD 码个位		
}PACK GB28_DATA_TYPE_17;

//数据格式18
typedef struct GB28_DATA_TYPE_18
{
	BYTE byMin;		//分 BCD 码十位 BCD 码个位
	BYTE byHour;	//时 BCD 码十位 BCD 码个位
	BYTE byDay;		//日 BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_18;

//数据格式19
typedef struct GB28_DATA_TYPE_19
{
	BYTE byMin;		//分 BCD 码十位 BCD 码个位
	BYTE byHour;	//时 BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_19;

//数据格式20
typedef struct GB28_DATA_TYPE_20
{
	BYTE byDay;		//日 BCD 码十位 BCD 码个位
	BYTE byMon;		//月 BCD 码十位 BCD 码个位
	BYTE byYear;	//年 BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_20;

//数据格式21
typedef struct GB28_DATA_TYPE_21
{
	BYTE byMon;		//月 BCD 码十位 BCD 码个位
	BYTE byYear;	//年 BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_21;

//数据格式22
typedef struct GB28_DATA_TYPE_22
{
	BYTE by1;	//BCD 码个位 BCD 码十分位
}PACK GB28_DATA_TYPE_22;

//数据格式23
typedef struct GB28_DATA_TYPE_23
{
	BYTE by1;	//BCD 码千分位 BCD 码万分位
	BYTE by2;	//BCD 码十分位 BCD 码百分位
	BYTE by3;	//BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_23;

//数据格式24
typedef struct GB28_DATA_TYPE_24
{
	BYTE byHour;	//BCD 码十位 BCD 码个位
	BYTE byDay;		//BCD 码十位 BCD 码个位
}PACK GB28_DATA_TYPE_24;
//	数据格式25
typedef struct GB28_DATA_TYPE_25
{
	BYTE by1;	//BCD码百分位 BCD码千分位
	BYTE by2;	//BCD码个位	BCD码十分位
	BYTE by3;	//D7-S BCD码百位	BCD码十位
}PACK GB28_DATA_TYPE_25;
//	数据格式26
typedef struct GB28_DATA_TYPE_26
{
	BYTE by1;	//BCD百分位	BCD千分位
	BYTE by2;	//BCD个位	BCD十分位
}PACK GB28_DATA_TYPE_26;

//	数据格式27
typedef struct GB28_DATA_TYPE_27
{
	BYTE by1;	//BCD码十位	BCD码个位
	BYTE by2;	//BCD码千位	BCD码百位
	BYTE by3;	//BCD码十万位	BCD码万位
	BYTE by4;	//BCD码千万位	BCD码百万位
}PACK GB28_DATA_TYPE_27;

typedef struct GB28_DATA_TYPE_28
{
	BYTE by1;	//秒BCD码十分位	BCD码百分位
	BYTE by2;	//秒BCD码十位  	BCD码个位
	BYTE by3;	//分BCD码十位  	BCD码个位
	BYTE by4;	//度BCD码十位  	BCD码个位
	BYTE by5;   //度D7 F D6-D4保留 BCD码百位
}PACK GB28_DATA_TYPE_28;
//////////////////////////////////////////////////////////////////////////
//数据时标Td
//曲线类冻结
typedef struct GB28_Td_c
{
	GB28_DATA_TYPE_15 dtTime;	//起始时间ts：分时日月年 数据格式15 5
	BYTE byDensity;				//数据密度m BIN 1
	BYTE byPointNum;			//数据点数n BIN 1
}PACK GB28_Td_c;
//日冻结
typedef struct GB28_Td_d
{
	GB28_DATA_TYPE_20 dtTime;		//日月年 数据格式20 3
}PACK GB28_Td_d;
//月冻结
typedef struct GB28_Td_m
{
	GB28_DATA_TYPE_21 dtTime;		//月年 数据格式21 2
}PACK GB28_Td_m;
//小时冻结
typedef struct GB28_Td_h
{
	BYTE byTm;					//7 6:冻结密度m，5 4：h(十位) 3-0:h(个位)
	BYTE byDen;					//冻结密度m
}PACK GB28_Td_h;

//////////////////////////////////////////////////////////////////////////
//AFN定义
typedef enum AFN_TYPE
{
	AT_AFN_00 = 0x0,	//确认	
	AT_AFN_01,			//复位	
	AT_AFN_02,			//链路接口检测
	AT_AFN_03,			//中继站命令
	AT_AFN_04,			//设置参数
	AT_AFN_05,			//控制设置	
	AT_AFN_06,			//身份认证及密钥协商	07H
	AT_AFN_08 = 0X08,	//请求被级联终端主动上报
	AT_AFN_09,			//请求终端配置
	AT_AFN_0A = 0x0A,	//查询参数
	AT_AFN_0B,			//备用
	AT_AFN_0C,			//请求1 类数据（实时数据）
	AT_AFN_0D,			//请求2 类数据（历史数据）
	AT_AFN_0E,			//请求3 类数据（事件数据）
	AT_AFN_0F,			//文件传输
	AT_AFN_10,			//数据转发 11H~FFH 备用
	AT_AFN_12 = 0x12,	//级联数据询问
	ATE_UNIT_ID, ATE_EC, ATE_PW, ATE_Tp, ATE_TAIL//方便程序编程增加，但不是真正的AFN TYPE
} AFN_TYPE;
//////////////////////////////////////////////////////////////////////////
//Fn类型
typedef enum Fn_TYPE
{
	FT_NUL = 0, FT_F1, FT_F2, FT_F3, FT_F4, FT_F5,FT_F6,FT_F7,FT_F8, FT_F9, FT_F10,
	FT_F11, FT_F12, FT_F13, FT_F14, FT_F15, FT_F16, FT_F17, FT_F18, FT_F19, FT_F20, 
	FT_F21, FT_F22, FT_F23, FT_F24, FT_F25, FT_F26, FT_F27, FT_F28, FT_F29, FT_F30,
	FT_F31, FT_F32, FT_F33, FT_F34, FT_F35, FT_F36, FT_F37, FT_F38, FT_F39, FT_F40, 
	FT_F41, FT_F42, FT_F43, FT_F44, FT_F45, FT_F46, FT_F47, FT_F48, FT_F49, FT_F50,
	FT_F51, FT_F52, FT_F53, FT_F54, FT_F55, FT_F56, FT_F57, FT_F58, FT_F59, FT_F60,
	FT_F61, FT_F62, FT_F63, FT_F64, FT_F65, FT_F66, FT_F67, FT_F68, FT_F69, FT_F70,
	FT_F71, FT_F72, FT_F73, FT_F74, FT_F75, FT_F76, FT_F77, FT_F78, FT_F79, FT_F80,
	FT_F81, FT_F82, FT_F83, FT_F84, FT_F85, FT_F86, FT_F87, FT_F88, FT_F89, FT_F90,
	FT_F91, FT_F92, FT_F93, FT_F94, FT_F95, FT_F96, FT_F97, FT_F98, FT_F99, FT_F100,
	FT_F101, FT_F102, FT_F103, FT_F104, FT_F105, FT_F106, FT_F107, FT_F108, FT_F109, FT_F110,
	FT_F111, FT_F112, FT_F113, FT_F114, FT_F115, FT_F116, FT_F117, FT_F118, FT_F119, FT_F120,
	FT_F121, FT_F122, FT_F123, FT_F124, FT_F125, FT_F126, FT_F127, FT_F128, FT_F129, FT_F130,
	FT_F131, FT_F132, FT_F133, FT_F134, FT_F135, FT_F136, FT_F137, FT_F138, FT_F139, FT_F140,
	FT_F141, FT_F142, FT_F143, FT_F144, FT_F145, FT_F146, FT_F147, FT_F148, FT_F149, FT_F150,
	FT_F151, FT_F152, FT_F153, FT_F154, FT_F155, FT_F156, FT_F157, FT_F158, FT_F159, FT_F160,
	FT_F161, FT_F162, FT_F163, FT_F164, FT_F165, FT_F166, FT_F167, FT_F168, FT_F169, FT_F170,
	FT_F171, FT_F172, FT_F173, FT_F174, FT_F175, FT_F176, FT_F177, FT_F178, FT_F179, FT_F180,
	FT_F181, FT_F182, FT_F183, FT_F184, FT_F185, FT_F186, FT_F187, FT_F188, FT_F189, FT_F190,
	FT_F191, FT_F192, FT_F193, FT_F194, FT_F195, FT_F196, FT_F197, FT_F198, FT_F199, FT_F200,
	FT_F201, FT_F202, FT_F203, FT_F204, FT_F205, FT_F206, FT_F207, FT_F208, FT_F209, FT_F210,
	FT_F211, FT_F212, FT_F213, FT_F214, FT_F215, FT_F216, FT_F217, FT_F218, FT_F219, FT_F220,
	FT_F221, FT_F222, FT_F223, FT_F224, FT_F225, FT_F226, FT_F227, FT_F228, FT_F229, FT_F230,
	FT_F231, FT_F232, FT_F233, FT_F234, FT_F235, FT_F236, FT_F237, FT_F238, FT_F239, FT_F240,
	FT_F241, FT_F242, FT_F243, FT_F244, FT_F245, FT_F246, FT_F247, FT_F248,FT_F249, FT_F250,
	FT_F296=296,FT_F297=297,FT_F298=298,FT_F299=299,FT_F801=801, FT_MAX, FT_END //不包含MAX，FT_END为列表使用
}Fn_TYPE;

//////////////////////////////////////////////////////////////////////////
//事件代码
typedef enum EVENT_TYPE
{
	ERC0=0,
	ERC1,
	ERC2,
	ERC3,
	ERC4,
	ERC5,
	ERC6,
	ERC7,
	ERC8,
	ERC9,
	ERC10,
	ERC11,
	ERC12,
	ERC13,
	ERC14,
	ERC15,
	ERC16,
	ERC17,
	ERC18,
	ERC19,
	ERC20,
	ERC21,
	ERC22,
	ERC23,
	ERC24,
	ERC25,
	ERC26,
	ERC27,
	ERC28,
	ERC29,
	ERC30,
	ERC31,
	ERC32,
	ERC33,
	ERC34,
	ERC35,
	ERC36,
	ERC37,
	ERC38,
	ERC39,
	ERC40,
	ERC41,
	ERC42,
	ERC43,
	ERC44,
	ERC45,
	ERC46,
	ERC47,
	ERC48,
	ERC49,
	ERC50,
	ERC51,
	ERC52
}EVENT_TYPE;
#define ERC_VALUE(val)	((val)&0x7F)		//ERC事件类型
#define ERC_GETFLAG(val)	((val)&0x80)		//保留位，自己作特殊用途, 获取当前标志位状态
#define ERC_SETFLAG(val, bFlag)	( (bFlag)?((val) |= 0x80):( (val) &= ~0x80) )	//设保留位状态
//////////////////////////////////////////////////////////////////////////
//出错否认代码ERR
typedef enum ERR_DENY_CODE
{
	EDC_OK = 0,			//无错误（正确）
	EDC_DATA_ERROR,		//1 数据出错
//	EDC_PWD_ERROR,		//2 密码错 2005 取消
//	EDC_DATA_INVALID,	//3 无有效数据
//	EDC_VER_CHANGE,		//4 终端版本变更
//						//5-255 备用
	EDC_MAX=256			//最大
}ERR_DENY_CODE;
//////////////////////////////////////////////////////////////////////////
								
#define GB28_START_FLAG	0x68		//起始字符

#define CRF_2005		0x01	//规约类型标示2005
#define CRF_DLT698		0x01	//规约类型标示698
#define CRF_DLT698_BP	0x02	//规约类型标示698报批稿
#define CRF_MASK		0x03	//规约类型标示掩码
#if(CUR_RULE==DLT698_BPG)
#	define CUR_RULE_FLAG	CRF_DLT698_BP
#else
#	define CUR_RULE_FLAG	CRF_2005
#endif
//帧头
typedef struct GB28_HEAD 
{
	BYTE byStart_1;				//启动字符0X68
	WORD wFmLen_1;		//帧长
	WORD wFmLen_2;		//帧长
	BYTE byStart_2;				//启动字符0X68
}PACK GB28_HEAD;

#define CTRL_DIR 0x80			//传输方向位 0-下行;1-上行
#define DIR_BIT 7			
#define PRM 0x40				//启动标志位 0-来自从动站;1-来自主动站
#define PRM_BIT 6
#define FCB 0x20				//帧计数位
#define FCB_BIT 5
#define ACD 0x20				//要求访问位
#define ACD_BIT 5
#define FCV 0x10				//帧计数有效位
#define FCV_BIT 4
#define CTRLCODE 0x0F			//功能码

#define PWV 0x10				//上行消息认证码有效位PWV
#define PWV_BIT 4
//功能码
//PRM = 1 时
								//0 — 备用
#define CC_PRM1_RESET		1	//1 发送∕确认 复位命令
								//2~3 — 备用
#define CC_PRM1_NO_ANSWER	4	//4 发送∕无回答 用户数据
								//5~8 — 备用
#define CC_PRM1_LINK		9	//9 请求∕响应帧 链路测试
#define CC_PRM1_CLASS1		10	//10 请求∕响应帧 请求1 级数据以及请求确认
#define CC_PRM1_CLASS2		11	//11 请求∕响应帧 请求2 级数据以及请求数据
								//12~15 — 备用
//PRM = 0 时
#define CC_PRM0_AFFIRM		0	//0 确认 认可
								//1~7 — 备用
#define CC_PRM0_USR_DATA	8	//8 响应帧 用户数据
#define CC_PRM0_NO_DATA		9	//9 响应帧 否认：无所召唤的数据
								//10 — 备用
#define CC_PRM0_LINK		11	//11 响应帧 链路状态
								//12~15 — 备用	

//控制域
typedef struct GB28_CTRL
{
	BYTE byCtrl;				//功能码C
}PACK GB28_CTRL;

#define GROUPFLAG 0x01			//组标志位
#define MSA 0xFE				//主站地址位
#define MSA_BIT 1
//地址域
typedef struct GB28_ADDR
{
	WORD wAreaCode;		//行政区域码A1
	WORD wSAddr;		//分站地址(终端地址)A2	
	BYTE byMAddr; //主站地址和组地址标志A3 D0:组地址标志，0-A2单地址；1-A2组地址. D1~D7:(0~127)主站地址MSA
}PACK GB28_ADDR;

#define TpV 0x80				//帧时间标签有效位
#define TpV_BIT 7
#define FIR	0x40				//首帧标志
#define FIR_BIT 6
#define FIN 0x20				//末帧标志
#define FIN_BIT 5
#define CON 0x10				//请求确认标志位
#define CON_BIT 4
#define PSEQ 0x0F				//启动帧序号
#define RSEQ 0x0F				//响应帧序号
//用户数据区头
typedef struct GB28_DATA_HEAD
{
	BYTE byAFN;					//应用层功能码
	BYTE bySEQ;					//帧序列域	
}PACK GB28_DATA_HEAD;

//数据单元标识
typedef struct GB28_DATA_UNIT_ID
{
	BYTE byDA1;					//信息点元DA1
	BYTE byDA2;					//信息点元DA2
	BYTE byDT1;					//信息类元DT1
	BYTE byDT2;					//信息类元DT2
}PACK GB28_DATA_UNIT_ID;

//数据单元

#define GB28_NO_DATA 0xEE				//无数据

#define GB28_PWD_NUM 16  //密码位数16位

//下行附加信息域 密码
typedef struct GB28_DATA_PW
{
	BYTE szPW[GB28_PWD_NUM];
}PACK GB28_DATA_PW;

//上行附加信息域 事件计数器
typedef struct GB28_DATA_EC
{
	BYTE byEC1;			//事件计数EC1
	BYTE byEC2;			//事件计数EC2
}PACK GB28_DATA_EC;

//时间标签Tp
typedef struct GB28_DATA_Tp
{
	BYTE byPFC;						//启动帧帧序号计数器PFC
	GB28_DATA_TYPE_16 dtSendTime;	//启动帧发送时标
	BYTE byAllowDelayTime;			//允许发送传输延时时间
}PACK GB28_DATA_Tp;

#define GB28_END_FLAG	0x16		//结束字符
//帧尾
typedef struct GB28_TAIL
{
	BYTE byCS;						//校验和
	BYTE byEnd;						//结束符
}PACK GB28_TAIL;

//不带帧尾的帧定义
typedef struct GB28_EXCEPT_TAIL
{
	GB28_HEAD Head;					//帧头
	GB28_CTRL Ctrl;					//控制域
	GB28_ADDR Addr;					//地址域
	GB28_DATA_HEAD dataHead;		//应用层功能码AFN 和帧序列域SEQ
	GB28_DATA_UNIT_ID dataUnitID;	//第一个数据结构标识 
	BYTE _byDataStartAddr;			//应用层数据开始地址
}PACK GB28_EXCEPT_TAIL;

#if(MOS_MSVC)
#pragma pack()
#endif

typedef enum FRAME_RESULT
{ 
	FR_ERR, 
	FR_NOT_START_FLAG, 
	FR_LEN_NOT_EQUAL, 
	FR_NOT_END_FLAG,
	FR_LESS, 
	FR_OK 
} FRAME_RESULT;

#define MAX_TXDFM_SIZE   2048	//最大发送帧长
#define MAX_RXDFM_SIZE   2048	//最大接收帧长
#define MIN_RXFM_SIZE    9		//最小接收帧长


#define GB28_BUF_SIZE (MAX_TXDFM_SIZE/2)	//发送缓冲区大小，需小于等于 MAX_TXDFM_SIZE
#define GB28_BUF_LACK_LMT (15)	//发送缓冲区不足门限，当剩余空间小于此值时以为空间不足，需另组帧，
								//此值不得小于 10(EC+Tp+2)
#define GB28_BUF_NUM (30)		//发送帧的缓冲区个数，2个，多了无用
//////////////////////////////////////////////////////////////////////////
//发送缓冲区
typedef struct TGB28Tx
{
	WORD	wLen;	//缓冲区有效数据长度
	BYTE	Buf[GB28_BUF_SIZE*2];
}TGB28Tx;
typedef struct TGBTxCtrl
{
	BYTE byWIndex;		//写缓冲区下标，递增，在用于数组时取模 GB28_BUF_NUM, 可实现循环缓冲
	BYTE byRIndex;		//读缓冲区下标，同 byWIndex
	TGB28Tx GBTx[GB28_BUF_NUM+1]; //多1个，但程序不使用。防止溢出导致程序死机，但如果非法长度达到2*MAX_TXDFM_SIZE还会导致程序死机
	BYTE byPFC;			//启动帧帧序号计数器PFC
}TGB28TxCtrl;

//////////////////////////////////////////////////////////////////////////
//AFN 帧基类
typedef struct GB28_FULL_FRAME_AFN_BASE
{
	GB28_EXCEPT_TAIL *pFrame;
	GB28_TAIL *pTail;
	TGB28TxCtrl *pTxCtrl;	//缓冲控制，内部处理多帧问题
}GB28_FULL_FRAME_AFN_BASE;

//数据壳基类
typedef struct GB28_DATA_SHELL_BASE
{
	GB28_FULL_FRAME_AFN_BASE *_pFullFrame; //与此shell关联的frame指针
	void* _pDataFirst;	//数据头，对于多帧读指向第一个数据单元标识后的第一个数据单元，对于写，指向第一个数据单元标识
	void* _pDataEnd;	//数据尾，指向AUX（如果有AUX)或Tp(如果有只有Tp）或Tail
	void* _pCursor;		//当前指针
}GB28_DATA_SHELL_BASE;


#define FL_NUM 4	//费率个数
#define XB_NUM 19	//谐波个数
#	define HOUR_FRZ_MAX_NUM 60  //小时冻结点最大个数
#define JL_MAX_NUM	 4	//级联终端的最大个数

typedef enum TRANS_DIR{ TD12, TD21 } TRANS_DIR; //转换方向: TD12:1形参->2形参; TD21:2->1
//TD12: 扩大倍率,为配合单位转换和使用函数方便, TD21:为缩小相应倍率
typedef enum MULTIPLE{ M_1=1, M_10=10, M_60=60, M_100=100, M_1K=1000, M_10K=10000 } MULTIPLE; 
typedef enum TD_TYPE{TT_NONE, TT_UNKNW, TT_H, TT_D, TT_M, TT_C }TD_TYPE;

#define INVALID_LEN 0xFFFF //表示需要特殊计算
typedef struct FN_LEN
{
	Fn_TYPE Fn;
	WORD wLen;
}FN_LEN;
typedef struct FN_DTD_LEN
{
	Fn_TYPE Fn;
	BYTE DTD;
	WORD wLen;
}FN_DTD_LEN;

#define TASK_1_LAST_SIZE	10
//1类任务最近上报缓存
typedef struct TASK_1_LAST
{
	BYTE byTaskNo;
	TGB28Tx txData;
}TASK_1_LAST;

#ifdef __cplusplus
	#if __cplusplus
	}
	#endif	
#endif


#endif //#if(MD_GB2008==YES)
#endif //_GB_2008_DATA_TYPE_DEF_H_

