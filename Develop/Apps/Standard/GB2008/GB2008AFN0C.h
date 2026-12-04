#ifndef _GB_2008_AFN_0C_H_
#define _GB_2008_AFN_0C_H_
/********************************************************************
	created:	2007/06/30
	created:	30:6:2007   16:30
	filename: 	D:\网络表\研发库\Apps\DF6203\GB2008\GB2008AFN0C.h
	file path:	D:\网络表\研发库\Apps\DF6203\GB2008
	file base:	GB2008AFN0C
	file ext:	h
	author:		王福广
	
	purpose:	请求1 类数据（AFN=0CH）
*********************************************************************/
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


#if(!__arm)
#pragma pack(1)
#endif


//////////////////////////////////////////////////////////////////////////
//组1
//////////////////////////////////////////////////////////////////////////
//F1 终端版本信息 p0
typedef struct GB28_DATA_AFN0C_F1_UP
{
	char szDemo[4];		//厂商代号 ASCII 4
	char szDevNo[8];	//设备编号 ASCII 8
	char szSSoftVer[4];	//终端软件版本号 ASCII 4
	GB28_DATA_TYPE_20 dtSoftRelTime; //终端软件发布日期：日月年 数据格式20 3
	char szSCap[11];	//终端配置容量信息码 ASCII 11
}PACK GB28_DATA_AFN0C_F1_UP;
//////////////////////////////////////////////////////////////////////////
//F2 终端日历时钟 p0
typedef struct GB28_DATA_AFN0C_F2_UP
{
	GB28_DATA_TYPE_01 dtTime; //终端日历时钟 数据格式01 6
}PACK GB28_DATA_AFN0C_F2_UP;
//////////////////////////////////////////////////////////////////////////
//F3 终端参数状态 p0
typedef struct GB28_DATA_AFN0C_F3_UP
{
	BYTE byParamMap[31]; //参数映射表 BS248 31
}PACK GB28_DATA_AFN0C_F3_UP;
//////////////////////////////////////////////////////////////////////////
//F4 终端通信状态 p0
typedef struct GB28_DATA_AFN0C_F4_UP
{
	BYTE byComStat; //D3-D2允许/禁止通话 D1-D0 允许/禁止主动上报 1
}PACK GB28_DATA_AFN0C_F4_UP;

//////////////////////////////////////////////////////////////////////////
//F5 终端控制设置状态 p0
typedef struct GB28_DATA_AFN0C_F5_UP_ARRAY
{
	BYTE byProjNo;		//功控定值方案号 BIN 1
	BYTE byPerValdFlag;	//功控时段有效标志位 BS8 1
	BYTE byGKStat;		//功控状态 BS8 1
	BYTE byDKStat;		//电控状态 BS8 1
	BYTE byGKLCStat;	//功控轮次状态 BS8 1
	BYTE byDKLCStat;	//电控轮次状态 BS8 1
}PACK GB28_DATA_AFN0C_F5_UP_ARRAY;
typedef struct GB28_DATA_AFN0C_F5_UP
{
	BYTE byStat; //保电、剔除和催费告警投入状态 BS8 1
	BYTE byGroupFlag;	//总加组有效标志位 BS8 1
	BYTE _byArrayStartAddr; //
}PACK GB28_DATA_AFN0C_F5_UP;

//////////////////////////////////////////////////////////////////////////
//F6 终端当前控制状态 p0
typedef struct GB28_DATA_AFN0C_F6_UP_ARRAY
{
	GB28_DATA_TYPE_02 dtGKConstant;	//当前功控定值 数据格式02 2
	GB28_DATA_TYPE_04 dtWDwnModulus; //当前功率下浮控浮动系数 数据格式04 1
	BYTE byGKOutStat;			//功控跳闸输出状态 BS8 1
	BYTE byMonDKOutStat;		//月电控跳闸输出状态 BS8 1
	BYTE byBugDKOutStat;		//购电控跳闸输出状态 BS8 1
	BYTE byGKOverWarnStat;		//功控越限告警状态 BS8 1
	BYTE byDKOverWarnStat;		//电控越限告警状态 BS8 1
}PACK GB28_DATA_AFN0C_F6_UP_ARRAY;
typedef struct GB28_DATA_AFN0C_F6_UP
{
	BYTE byRemotOutStat; //遥控跳闸输出状态 BS8 1
	BYTE byCFWarnStat;	//当前催费告警状态 BS8 1
	BYTE byGroupFlag;	//总加组有效标志位 BS8 1
	BYTE _byArrayStartAddr; //
}PACK GB28_DATA_AFN0C_F6_UP;

//////////////////////////////////////////////////////////////////////////
//F7 终端事件计数器当前值 p0
typedef struct GB28_DATA_AFN0C_F7_UP
{
	BYTE byEC1; //重要事件计数器EC1 值 BIN 1
	BYTE byEC2;	//一般事件计数器EC2 值 BIN 1
}PACK GB28_DATA_AFN0C_F7_UP;

//////////////////////////////////////////////////////////////////////////
//F8 终端事件标志状态 p0
typedef struct GB28_DATA_AFN0C_F8_UP
{
	BYTE szEventStat[8]; //事件状态标志 BS64 8
}PACK GB28_DATA_AFN0C_F8_UP;
//////////////////////////////////////////////////////////////////////////
//组2
//////////////////////////////////////////////////////////////////////////
//F9 终端状态量及变位标志 p0
typedef struct GB28_DATA_AFN0C_F9_UP
{
	BYTE byST;	//ST，置“0”：“分”状态；置“1”：“合”
	BYTE byCD;	//CD，置“0”：自前次遥信传送后无状态变化；置“1”：自前次遥信传送后至少有一次状态变化。
}PACK GB28_DATA_AFN0C_F9_UP;
//////////////////////////////////////////////////////////////////////////
//F10 ~F16 备用
//////////////////////////////////////////////////////////////////////////
//F10查询终端当日通信流量
/*
#if( GB2008_DEFINE_EX == BEI_JING_EX )
typedef struct GB28_DATA_AFN0C_F10_UP
{
 DWORD dwDayFlow; //当日（0点开始）流量
}PACK GB28_DATA_AFN0C_F10_UP;
#elif(  CUR_RULE == DLT698_41_200X || GB2008_DEFINE_EX == HUA_BEI_EX || CUR_RULE == DLT698_BPG )*/
typedef struct GB28_DATA_AFN0C_F10_UP
{
 DWORD dwDayFlow; //当日（0点开始）流量
 DWORD dwMonFlow; //当月（月初0点开始）流量
}PACK GB28_DATA_AFN0C_F10_UP;
/*#endif*/
//////////////////////////////////////////////////////////////////////////
//F11 
/*#if( CUR_RULE == DLT698_BPG )*/
//F11：终端集中抄表状态信息
typedef struct GB28_DATA_AFN0C_F11_UP_ARRAY
{
	BYTE byPhyNo;				//终端通信端口号	BIN	1
 WORD wMeterNum;		//要抄电表总数	BIN	2	
	BYTE byMeterStat;			//当前抄表工作状态标志	BS8	1	
 WORD wMeterSucNum;		//抄表成功块数	BIN	2	
	BYTE byMeterSucMainNum;		//抄重点表成功块数	BIN	1	
	GB28_DATA_TYPE_01 dtCBStart;//抄表开始时间	见附录A.1	6	
	GB28_DATA_TYPE_01 dtCBEnd;	//抄表结束时间	见附录A.1	6	
}PACK GB28_DATA_AFN0C_F11_UP_ARRAY;
typedef struct GB28_DATA_AFN0C_F11_UP
{
	BYTE byNum;					//本项数据块个数n	BIN	1	
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0C_F11_UP;
#if(MUSER == MAR_JIANG_SU)
typedef struct GB28_DATA_AFN0C_F12_UP//zs修改2012.7.15
{
	GB28_DATA_TYPE_05   dtSingaldB;//信号强度
}PACK GB28_DATA_AFN0C_F12_UP;
#endif
typedef struct GB28_DATA_AFN0C_F13_UP_ARRAY
{
	BYTE byAddr[6];		//电能表地址
	BYTE byRule;        //通信协议
	BYTE byCLLAddr[6];	//采集器地址
}PACK GB28_DATA_AFN0C_F13_UP_ARRAY;

typedef struct GB28_DATA_AFN0C_F13_UP
{
	 WORD wTotalNum;//搜到结果总数量		   
	 WORD wNum;    //本次数量N	
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0C_F13_UP;
typedef struct GB28_DATA_AFN0C_F14_UP//zs修改2012.7.15
{
	 WORD wGroupNum;
	BYTE byFileFlag[128];
}PACK GB28_DATA_AFN0C_F14_UP;

/*#endif*/
#if(GB2008_DEFINE_EX==CHONG_QING_EX)
//F15：终端搜索失败表统计信息
typedef struct GB28_DATA_AFN0C_F15_UP_ARRAY
{
	GB28_DATA_TYPE_12  metAddress;   //抄读失败电表1表地址	
}PACK GB28_DATA_AFN0C_F15_UP_ARRAY;
typedef struct GB28_DATA_AFN0C_F15_UP
{
	GB28_DATA_TYPE_01 dtSeachStart;		//抄表开始时间	见附录A.1	6	
	GB28_DATA_TYPE_01 dtSeachEnd;		//抄表结束时间	见附录A.1	6	
	 WORD wMeterNum;			//当注册电表总数	BIN	2	
	 WORD wMeterFailNum;		//抄读失败电表总数N	BIN	2		
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0C_F15_UP;
//F16：终端搜索新增表统计信息
typedef struct GB28_DATA_AFN0C_F16_UP_ARRAY
{
	GB28_DATA_TYPE_12  metAddress;   //新增电表1表地址	
}PACK GB28_DATA_AFN0C_F16_UP_ARRAY;
typedef struct GB28_DATA_AFN0C_F16_UP
{
	GB28_DATA_TYPE_01 dtSeachStart;		   //抄表开始时间	见附录A.1	6	
	GB28_DATA_TYPE_01 dtSeachEnd;		//抄表结束时间	见附录A.1	6	
	 WORD wMeterNum;			//注册电表总数	BIN	2	
	 WORD wMeterAddNum;		//新增电表总数N	BIN	2		
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0C_F16_UP;
#endif
//////////////////////////////////////////////////////////////////////////
//组3
//////////////////////////////////////////////////////////////////////////
//F17 当前总加有功功率 总加组号
typedef struct GB28_DATA_AFN0C_F17_UP
{
	GB28_DATA_TYPE_02 dtGrpW;	//当前总加有功功率 数据格式02 kW 2
}PACK GB28_DATA_AFN0C_F17_UP; 
//////////////////////////////////////////////////////////////////////////
//F18 当前总加无功功率 总加组号
typedef struct GB28_DATA_AFN0C_F18_UP
{
	GB28_DATA_TYPE_02 dtGrpVar;	//当前总加无功功率 数据格式02 kvar 2
}PACK GB28_DATA_AFN0C_F18_UP; 
//////////////////////////////////////////////////////////////////////////
//F19 当日总加有功电能量（总、费率1~M） 总加组号
typedef struct GB28_DATA_AFN0C_F19_UP
{
	BYTE byFLCnt;	//费率数M BIN 个 1
	BYTE _byArrayStartAddr; //数组开始地址
}PACK GB28_DATA_AFN0C_F19_UP; 
//////////////////////////////////////////////////////////////////////////
//F20 当日总加无功电能量（总、费率1~M） 总加组号
typedef struct GB28_DATA_AFN0C_F20_UP
{
	BYTE byFLCnt;	//费率数M BIN 个 1
	BYTE _byArrayStartAddr; //数组开始地址
}PACK GB28_DATA_AFN0C_F20_UP; 
//////////////////////////////////////////////////////////////////////////
//F21 当月总加有功电能量（总、费率1~M） 总加组号
typedef GB28_DATA_AFN0C_F19_UP GB28_DATA_AFN0C_F21_UP;
//////////////////////////////////////////////////////////////////////////
//F22 当月总加无功电能量（总、费率1~M） 总加组号
typedef GB28_DATA_AFN0C_F20_UP GB28_DATA_AFN0C_F22_UP;
//////////////////////////////////////////////////////////////////////////
//F23 终端当前剩余电量（费） 总加组号
typedef struct GB28_DATA_AFN0C_F23_UP
{
	GB28_DATA_TYPE_03 dtRemainDL;	//当前剩余电量（费）数据格式03 kWh（厘） 4
}PACK GB28_DATA_AFN0C_F23_UP; 
//////////////////////////////////////////////////////////////////////////
//F24 当前功率下浮控控后总加有功功率冻结值 总加组号
typedef struct GB28_DATA_AFN0C_F24_UP
{
	GB28_DATA_TYPE_02 dtGrpWValue;	//控后总加有功功率冻结值 数据格式02 kW 2
}PACK GB28_DATA_AFN0C_F24_UP; 

//////////////////////////////////////////////////////////////////////////
//组4
//////////////////////////////////////////////////////////////////////////
//F25
//////////////////////////////////////////////////////////////////////////
//当前三相及总有/无功功率、功率因数，三相电压、电流、零序电流 测量点号
typedef struct GB28_DATA_AFN0C_F25_UP
{
	GB28_DATA_TYPE_15 dtCBTime;		//终端抄表时间 数据格式15 分时日月年 5
	GB28_DATA_TYPE_09 dtW[4];		//当前总有功功率 数据格式09 kW 3 ABC
	GB28_DATA_TYPE_09 dtVar[4];		//当前总无功功率 数据格式09 kvar 3 ABC
	GB28_DATA_TYPE_05 dtFact[4];	//当前总功率因数 数据格式05 % 2 ABC
	GB28_DATA_TYPE_07 dtV[3];		//当前ABC相电压 数据格式07 V 2
	GB28_DATA_TYPE_25 dtA[4];		//当前ABC0 相电流 数据格式25 A 3
	GB28_DATA_TYPE_09 dtVW[4];		//当前总ABC视在功率	数据格式09	kVA	3
}PACK GB28_DATA_AFN0C_F25_UP; 
//////////////////////////////////////////////////////////////////////////
//F26 A、B、C 三相断相统计数据及最近一次断相记录 测量点号
typedef struct GB28_DATA_AFN0C_F26_UP
{
	GB28_DATA_TYPE_15 dtCBTime;		//终端抄表时间 数据格式15 分时日月年 5

	GB28_DATA_TYPE_10 dtDXCnt[4];	//总断相次数 数据格式10 次 3 ABC
	GB28_DATA_TYPE_10 dtDXTm[4];	//断相时间累计值 数据格式10 min 3 ABC
	GB28_DATA_TYPE_17 dtDXStartTm[4];	//最近一次断相起始时刻 数据格式17 分时日月 4 ABC
	GB28_DATA_TYPE_17 dtDXEndTm[4];		//最近一次断相结束时刻 数据格式17 分时日月 4 ABC
}PACK GB28_DATA_AFN0C_F26_UP;
//////////////////////////////////////////////////////////////////////////
/*
#if( (CUR_RULE==DLT698_41_200X||CUR_RULE==DLT698_BPG) \
	 && (GB2008_DEFINE_EX != GUI_ZHOU_EX) )*/
//F27：电能表日历时钟、编程次数及其最近一次操作时间
typedef struct GB28_DATA_AFN0C_F27_UP
{
	GB28_DATA_TYPE_15 dtCBTime;		//终端抄表时间 数据格式15 分时日月年 5
	GB28_DATA_TYPE_01 dtMeterTm;	//电能表日历时钟	数据格式01	秒分时日月年	6
	GB28_DATA_TYPE_27 dtBatTm;		//电池工作时间	数据格式27	分钟	4
	GB28_DATA_TYPE_10 dtPromCnt;	//编程总次数	数据格式10	次	3
	GB28_DATA_TYPE_01 dtPromTm;		//最近一次编程发生时刻	数据格式01	秒分时日月年	6
	GB28_DATA_TYPE_10 dtMZeroCnt;	//电表清零总次数	数据格式10	次	3
	GB28_DATA_TYPE_01 dtMZerTm;		//最近一次清零发生时刻	数据格式01	秒分时日月年	6
	GB28_DATA_TYPE_10 dtXLCnt;		//需量清零总次数	数据格式10	次	3
	GB28_DATA_TYPE_01 dtXLTm;		//最近一次清零发生时刻	数据格式01	秒分时日月年	6
	GB28_DATA_TYPE_10 dtEZeroCnt;	//事件清零总次数	数据格式10	次	3
	GB28_DATA_TYPE_01 dtEZeroTm;	//最近一次清零发生时刻	数据格式01	秒分时日月年	6
	GB28_DATA_TYPE_10 dtCorTmCnt;	//校时总次数	数据格式10	次	3
	GB28_DATA_TYPE_01 dtCorTmTm;	//最近一次校时发生时刻	数据格式01	秒分时日月年	6
}PACK GB28_DATA_AFN0C_F27_UP;
//////////////////////////////////////////////////////////////////////////
//F28：电表运行状态字及其变位标志
typedef struct GB28_DATA_AFN0C_F28_UP
{
	GB28_DATA_TYPE_15 dtCBTime;		//终端抄表时间 数据格式15 分时日月年 5
 WORD wStatCFlag[7];		//电表运行状态字变位标志1~7	BS16		2
 WORD wStat[7];				//电表运行状态字1~7	BS16		2
}PACK GB28_DATA_AFN0C_F28_UP;
//////////////////////////////////////////////////////////////////////////
//F29：当前铜损、铁损有功总电能示值
typedef struct GB28_DATA_AFN0C_F29_UP
{
	GB28_DATA_TYPE_15 dtCBTime;			//终端抄表时间 数据格式15 分时日月年 5
	GB28_DATA_TYPE_14 dtYG[2];		//当前铜损铁损有功总电能示值	数据格式14	kWh	5
}PACK GB28_DATA_AFN0C_F29_UP;
//////////////////////////////////////////////////////////////////////////
//F30：上一结算日铜损、铁损有功总电能示值
typedef GB28_DATA_AFN0C_F29_UP GB28_DATA_AFN0C_F30_UP;

//////////////////////////////////////////////////////////////////////////
//F31：当前A、B、C三相正/反向有功电能示值、组合无功1/2电能示值
typedef struct GB28_DATA_AFN0C_F31_UP_ARRAY
{
	GB28_DATA_TYPE_14 dtZYG;	//当前A相正向有功电能示值	数据格式14	kWh	5
	GB28_DATA_TYPE_14 dtFYG;	//当前A相反向有功电能示值	数据格式14	kWh	5
	GB28_DATA_TYPE_11 dtWG1;	//当前A相组合无功1电能示值	数据格式11	kvarh	4
	GB28_DATA_TYPE_11 dtWG2;	//当前A相组合无功2电能示值	数据格式11	kvarh	4
}PACK GB28_DATA_AFN0C_F31_UP_ARRAY;
typedef struct GB28_DATA_AFN0C_F31_UP
{
	GB28_DATA_TYPE_15 dtCBTime;				//终端抄表时间 数据格式15 分时日月年 5
	GB28_DATA_AFN0C_F31_UP_ARRAY arValue[3];//当前ABC相电能示值
}PACK GB28_DATA_AFN0C_F31_UP;

//////////////////////////////////////////////////////////////////////////
//F32：上一结算日A、B、C三相正/反向有功电能示值、组合无功1/2电能示值
typedef struct GB28_DATA_AFN0C_F32_UP
{
	GB28_DATA_TYPE_15 dtCBTime;				//终端抄表时间 数据格式15 分时日月年 5
	GB28_DATA_AFN0C_F31_UP_ARRAY arValue[3];//上一结算日ABC相电能示值
}PACK GB28_DATA_AFN0C_F32_UP;

//////////////////////////////////////////////////////////////////////////
//F28~F32 备用
//////////////////////////////////////////////////////////////////////////
//组5
//////////////////////////////////////////////////////////////////////////
//F33 当前正向有/无功电能示值、一/四象限无功电能示值（总、费率1~M）测量点号
typedef struct GB28_DATA_AFN0C_F33_UP
{
	GB28_DATA_TYPE_15 dtCBTime;		//终端抄表时间 数据格式15 分时日月年 5
	BYTE byFLCnt;	//费率数M BIN 个 1 FL_NUM
	BYTE _byArrayStartAddr;	//数组开始地址
}PACK GB28_DATA_AFN0C_F33_UP;
//////////////////////////////////////////////////////////////////////////
//F34 当前反向有/无功电能示值、二/三象限无功电能示值（总、费率1~M）测量点号
typedef GB28_DATA_AFN0C_F33_UP GB28_DATA_AFN0C_F34_UP;
//////////////////////////////////////////////////////////////////////////
//F35 当月正向有/无功最大需量及发生时间（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F33_UP GB28_DATA_AFN0C_F35_UP;
//////////////////////////////////////////////////////////////////////////
//F36 当月反向有/无功最大需量及发生时间（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F33_UP GB28_DATA_AFN0C_F36_UP;
//////////////////////////////////////////////////////////////////////////
//F37 上月正向有/无功电能示值、一/四象限无功电能示值（总、费率1~M）测量点号
typedef GB28_DATA_AFN0C_F33_UP GB28_DATA_AFN0C_F37_UP;
//////////////////////////////////////////////////////////////////////////
//F38 上月反向有/无功电能示值、二/三象限无功电能示值（总、费率1~M）测量点号
typedef GB28_DATA_AFN0C_F33_UP GB28_DATA_AFN0C_F38_UP;
//////////////////////////////////////////////////////////////////////////
//F39 上月正向有/无功最大需量及发生时间（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F33_UP GB28_DATA_AFN0C_F39_UP;
//////////////////////////////////////////////////////////////////////////
//F40 上月反向有/无功最大需量及发生时间（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F33_UP GB28_DATA_AFN0C_F40_UP;
//////////////////////////////////////////////////////////////////////////
//组6
//////////////////////////////////////////////////////////////////////////
//F41 当日正向有功电能量（总、费率1~M） 测量点号
typedef struct GB28_DATA_AFN0C_F41_UP
{
	BYTE byFLCnt;	//费率数M BIN 个 1
	BYTE _byArrayStartAddr; //数组开始地址
}PACK GB28_DATA_AFN0C_F41_UP;
//////////////////////////////////////////////////////////////////////////
//F42 当日正向无功电能量（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F41_UP GB28_DATA_AFN0C_F42_UP;
//////////////////////////////////////////////////////////////////////////
//F43 当日反向有功电能量（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F41_UP GB28_DATA_AFN0C_F43_UP;
//////////////////////////////////////////////////////////////////////////
//F44 当日反向无功电能量（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F41_UP GB28_DATA_AFN0C_F44_UP;
//////////////////////////////////////////////////////////////////////////
//F45 当月正向有功电能量（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F41_UP GB28_DATA_AFN0C_F45_UP;
//////////////////////////////////////////////////////////////////////////
//F46 当月正向无功电能量（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F41_UP GB28_DATA_AFN0C_F46_UP;
//////////////////////////////////////////////////////////////////////////
//F47 当月反向有功电能量（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F41_UP GB28_DATA_AFN0C_F47_UP;
//////////////////////////////////////////////////////////////////////////
//F48 当月反向无功电能量（总、费率1~M） 测量点号
typedef GB28_DATA_AFN0C_F41_UP GB28_DATA_AFN0C_F48_UP;
//////////////////////////////////////////////////////////////////////////
//组7
//////////////////////////////////////////////////////////////////////////
//F49 当前电压、电流相位角 测量点号
typedef struct GB28_DATA_AFN0C_F49_UP
{
	GB28_DATA_TYPE_05 dtAngle[6];	//Uab/Ua 相位角 数据格式05 度 2 Ub Ucb/Uc Ia Ib Ic
}PACK GB28_DATA_AFN0C_F49_UP;

typedef struct GB28_DATA_AFN0C_F50_UP
{
	GB28_DATA_TYPE_15 dtCBTime;		//终端抄表时间
	GB28_DATA_TYPE_14 dtYGTotal;	//有功总电能示值
	GB28_DATA_TYPE_14 dtYG[3];		//当前U、V、W相有功电能示值
//	GB28_DATA_TYPE_14 dtYGV;		//当前V相有功电能示值
//	GB28_DATA_TYPE_14 dtYGW;		//当前W相有功电能示值
}PACK GB28_DATA_AFN0C_F50_UP;
//////////////////////////////////////////////////////////////////////////
//F51~ F56 备用
//////////////////////////////////////////////////////////////////////////
//F53查询终端当月通信流量
//////////////////////////////////////////////////////////////////////////
//组8
//////////////////////////////////////////////////////////////////////////
//F57 当前A、B、C 三相电压、电流2~N 次谐波有效值 测量点号
typedef struct GB28_DATA_AFN0C_F57_UP
{
	BYTE dtXBCnt;	//谐波次数N（N≤19） BIN 次 1
	BYTE _byArrayStartAddr; //数组开始地址
}PACK GB28_DATA_AFN0C_F57_UP;

//////////////////////////////////////////////////////////////////////////
//F58 当前A、B、C 三相电压、电流2~N 次谐波含有率 测量点号
typedef GB28_DATA_AFN0C_F57_UP GB28_DATA_AFN0C_F58_UP;

//////////////////////////////////////////////////////////////////////////
//F59~ F64 备用
//////////////////////////////////////////////////////////////////////////
//组9
#if(MAX_CAP_NUM)
//////////////////////////////////////////////////////////////////////////
//F65 当前电容器投切状态 测量点号
typedef struct GB28_DATA_AFN0C_F65_UP
{
	BYTE byRunType; //运行方式 BS8 1
 WORD wTQStatus; //电容器的投切状态 BS16 2
}PACK GB28_DATA_AFN0C_F65_UP;
//////////////////////////////////////////////////////////////////////////
//F66 当前电容器累计补偿投入时间和次数 测量点号
typedef struct GB28_DATA_AFN0C_F66_UP
{
 DWORD dwTmSum[9];	//当前第1~9 组电容器累计投入时间 BIN 秒 4
 DWORD dwCntSum[9];//当前第1 组电容器累计投入次数 BIN 次 4
}PACK GB28_DATA_AFN0C_F66_UP;
//////////////////////////////////////////////////////////////////////////
//F67 当日、当月电容器累计补偿的无功电能量 测量点号
typedef struct GB28_DATA_AFN0C_F67_UP
{
	GB28_DATA_TYPE_13 dtvarh[2];	//当前日、月补偿的无功电能量 数据格式13 kvarh 4
}PACK GB28_DATA_AFN0C_F67_UP;
//////////////////////////////////////////////////////////////////////////
//F68~F72 备用
#endif//#if(MAX_CAP_NUM)

//////////////////////////////////////////////////////////////////////////
//组10
//////////////////////////////////////////////////////////////////////////
//F73 直流模拟量实时数据 直流模拟量点号
typedef struct GB28_DATA_AFN0C_F73_UP
{
	GB28_DATA_TYPE_02 dtCurSimValue;	//直流模拟量当前数据 数据格式02 2
}PACK GB28_DATA_AFN0C_F73_UP;
//////////////////////////////////////////////////////////////////////////
//F74~F80 备用
//////////////////////////////////////////////////////////////////////////
//组11
//////////////////////////////////////////////////////////////////////////
//F81 小时冻结总加有功功率 总加组号
typedef struct GB28_DATA_AFN0C_F81_UP
{
	GB28_Td_h tdHour;	//数据时标Td BIN 1
	BYTE _byArrayStartAddr;	//数组开始地址
}PACK GB28_DATA_AFN0C_F81_UP;

//////////////////////////////////////////////////////////////////////////
//F82 小时冻结总加无功功率 总加组号
typedef GB28_DATA_AFN0C_F81_UP GB28_DATA_AFN0C_F82_UP;
//////////////////////////////////////////////////////////////////////////
//F83 小时冻结总加有功总电能量 总加组号
typedef struct GB28_DATA_AFN0C_F83_UP
{
	GB28_Td_h tdHour;	//数据时标Td BIN 1
	BYTE _byArrayStartAddr;	//数组开始地址
}PACK GB28_DATA_AFN0C_F83_UP;
//////////////////////////////////////////////////////////////////////////
//F84 小时冻结总加无功总电能量 总加组号
typedef GB28_DATA_AFN0C_F83_UP GB28_DATA_AFN0C_F84_UP;
//////////////////////////////////////////////////////////////////////////
//F85~ F88 备用
//////////////////////////////////////////////////////////////////////////
//组12
//////////////////////////////////////////////////////////////////////////
//F89 小时冻结有功功率 测量点号
typedef struct GB28_DATA_AFN0C_F89_UP
{
	GB28_Td_h tdHour;	//数据时标Td BIN 1
	BYTE _byArrayStartAddr;	//数组开始地址
}PACK GB28_DATA_AFN0C_F89_UP;
//////////////////////////////////////////////////////////////////////////
//F90 小时冻结A 相有功功率 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F90_UP;
//////////////////////////////////////////////////////////////////////////
//F91 小时冻结B 相有功功率 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F91_UP;
//////////////////////////////////////////////////////////////////////////
//F92 小时冻结C 相有功功率 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F92_UP;
//////////////////////////////////////////////////////////////////////////
//F93 小时冻结无功功率 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F93_UP;
//////////////////////////////////////////////////////////////////////////
//F94 小时冻结A 相无功功率 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F94_UP;
//////////////////////////////////////////////////////////////////////////
//F95 小时冻结B 相无功功率 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F95_UP;
//////////////////////////////////////////////////////////////////////////
//F96 小时冻结C 相无功功率 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F96_UP;
//////////////////////////////////////////////////////////////////////////
//组13
//////////////////////////////////////////////////////////////////////////
//F97 小时冻结A 相电压 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F97_UP;
//////////////////////////////////////////////////////////////////////////
//F98 小时冻结B 相电压 测量点号
typedef GB28_DATA_AFN0C_F97_UP GB28_DATA_AFN0C_F98_UP;
//////////////////////////////////////////////////////////////////////////
//F99 小时冻结C 相电压 测量点号
typedef GB28_DATA_AFN0C_F97_UP GB28_DATA_AFN0C_F99_UP;
//////////////////////////////////////////////////////////////////////////
//F100 小时冻结A 相电流 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F100_UP;
//////////////////////////////////////////////////////////////////////////
//F101 小时冻结B 相电流 测量点号
typedef GB28_DATA_AFN0C_F100_UP GB28_DATA_AFN0C_F101_UP;
//////////////////////////////////////////////////////////////////////////
//F102 小时冻结C 相电流 测量点号
typedef GB28_DATA_AFN0C_F100_UP GB28_DATA_AFN0C_F102_UP;
//////////////////////////////////////////////////////////////////////////
//F103 小时冻结零序电流 测量点号
typedef GB28_DATA_AFN0C_F100_UP GB28_DATA_AFN0C_F103_UP;
//////////////////////////////////////////////////////////////////////////
//F104 备用 测量点号
//////////////////////////////////////////////////////////////////////////
//组14
//////////////////////////////////////////////////////////////////////////
//F105 小时冻结正向有功总电能量 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F105_UP;
//////////////////////////////////////////////////////////////////////////
//F106 小时冻结正向无功总电能量 测量点号
typedef GB28_DATA_AFN0C_F105_UP GB28_DATA_AFN0C_F106_UP;
//////////////////////////////////////////////////////////////////////////
//F107 小时冻结反向有功总电能量 测量点号
typedef GB28_DATA_AFN0C_F105_UP GB28_DATA_AFN0C_F107_UP;
//////////////////////////////////////////////////////////////////////////
//F108 小时冻结反向无功总电能量 测量点号
typedef GB28_DATA_AFN0C_F105_UP GB28_DATA_AFN0C_F108_UP;
//////////////////////////////////////////////////////////////////////////
//F109 小时冻结正向有功总电能示值 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F109_UP;
//////////////////////////////////////////////////////////////////////////
//F110 小时冻结正向无功总电能示值 测量点号
typedef GB28_DATA_AFN0C_F109_UP GB28_DATA_AFN0C_F110_UP;
//////////////////////////////////////////////////////////////////////////
//F111 小时冻结反向有功总电能示值 测量点号
typedef GB28_DATA_AFN0C_F109_UP GB28_DATA_AFN0C_F111_UP;
//////////////////////////////////////////////////////////////////////////
//F112 小时冻结反向无功总电能示值 测量点号
typedef GB28_DATA_AFN0C_F109_UP GB28_DATA_AFN0C_F112_UP;
//////////////////////////////////////////////////////////////////////////
//组15
//////////////////////////////////////////////////////////////////////////
//F113 小时冻结总功率因数 测量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F113_UP;
//////////////////////////////////////////////////////////////////////////
//F114 小时冻结A 相功率因数 测量点号
typedef GB28_DATA_AFN0C_F113_UP GB28_DATA_AFN0C_F114_UP;
//////////////////////////////////////////////////////////////////////////
//F115 小时冻结B 相功率因数 测量点号
typedef GB28_DATA_AFN0C_F113_UP GB28_DATA_AFN0C_F115_UP;
//////////////////////////////////////////////////////////////////////////
//F116 小时冻结C 相功率因数 测量点号
typedef GB28_DATA_AFN0C_F113_UP GB28_DATA_AFN0C_F116_UP;
//////////////////////////////////////////////////////////////////////////
//F117-F120 备用
//////////////////////////////////////////////////////////////////////////
//组16
//////////////////////////////////////////////////////////////////////////
//F121 小时冻结直流模拟量 直流模拟量点号
typedef GB28_DATA_AFN0C_F89_UP GB28_DATA_AFN0C_F121_UP;
//////////////////////////////////////////////////////////////////////////
//F122-F248 备用
//////////////////////////////////////////////////////////////////////////
//F129	当前正向有功电能示值（总、费率1~M）	测量点号
typedef struct GB28_DATA_AFN0C_F129_UP 
{
	GB28_DATA_TYPE_15 dtCBTime;		//抄表时间
	BYTE byFLCnt;					//费率个数
	BYTE _byArrayStartAddr;			//数组开始地址
}PACK GB28_DATA_AFN0C_F129_UP;
//////////////////////////////////////////////////////////////////////////
//F130	当前正向无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F130_UP;
//////////////////////////////////////////////////////////////////////////
//F131	当前反向有功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F131_UP;
//////////////////////////////////////////////////////////////////////////
//F132	当前反向无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F132_UP;
//////////////////////////////////////////////////////////////////////////
//F133	当前一象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F133_UP;
//////////////////////////////////////////////////////////////////////////
//F134	当前二象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F134_UP;
//////////////////////////////////////////////////////////////////////////
//F135	当前三象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F135_UP;
//////////////////////////////////////////////////////////////////////////
//F136	当前四象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F136_UP;
//////////////////////////////////////////////////////////////////////////
//组18		
//////////////////////////////////////////////////////////////////////////
//F137	上月（上一结算日）正向有功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F137_UP;
//////////////////////////////////////////////////////////////////////////
//F138	上月（上一结算日）正向无功（组合无功1）电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F138_UP;
//////////////////////////////////////////////////////////////////////////
//F139	上月（上一结算日）反向有功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F139_UP;
//////////////////////////////////////////////////////////////////////////
//F140	上月（上一结算日）反向无功（组合无功1）电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F140_UP;
//////////////////////////////////////////////////////////////////////////
//F141	上月（上一结算日）一象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F141_UP;
//////////////////////////////////////////////////////////////////////////
//F142	上月（上一结算日）二象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F142_UP;
//////////////////////////////////////////////////////////////////////////
//F143	上月（上一结算日）三象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F143_UP;
//////////////////////////////////////////////////////////////////////////
//F144	上月（上一结算日）四象限无功电能示值（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F144_UP;
//////////////////////////////////////////////////////////////////////////
//F145	当月正向有功最大需量及发生时间（总、费率1~M）	测量点号
typedef struct GB28_DATA_AFN0C_F145_UP_ARRAY
{
	GB28_DATA_TYPE_23 dtXL;		//最大需量
	GB28_DATA_TYPE_17 dtXLTm;	//最大需量发生时间
}PACK GB28_DATA_AFN0C_F145_UP_ARRAY;

typedef struct GB28_DATA_AFN0C_F145_UP 
{
	GB28_DATA_TYPE_15 dtCBTime;		//抄表时间
	BYTE byFLCnt;					//费率个数
	BYTE _byArrayStartAddr;			//数组开始地址
}PACK GB28_DATA_AFN0C_F145_UP;
//////////////////////////////////////////////////////////////////////////
//F146	当月正向无功最大需量及发生时间（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F145_UP GB28_DATA_AFN0C_F146_UP;
//////////////////////////////////////////////////////////////////////////
//F147	当月反向有功最大需量及发生时间（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F145_UP GB28_DATA_AFN0C_F147_UP;
//////////////////////////////////////////////////////////////////////////
//F148	当月反向无功最大需量及发生时间（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F145_UP GB28_DATA_AFN0C_F148_UP;
//////////////////////////////////////////////////////////////////////////
//F149	上月（上一结算日）正向有功最大需量及发生时间（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F145_UP GB28_DATA_AFN0C_F149_UP;
//////////////////////////////////////////////////////////////////////////
//F150	上月（上一结算日）正向无功最大需量及发生时间（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F145_UP GB28_DATA_AFN0C_F150_UP;
//////////////////////////////////////////////////////////////////////////
//F151	上月（上一结算日）反向有功最大需量及发生时间（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F145_UP GB28_DATA_AFN0C_F151_UP;
//////////////////////////////////////////////////////////////////////////
//F152	上月（上一结算日）反向无功最大需量及发生时间（总、费率1~M）	测量点号
typedef GB28_DATA_AFN0C_F145_UP GB28_DATA_AFN0C_F152_UP;
//#endif//#if( GB2008_DEFINE_EX == GUI_ZHOU_EX )

//F161：电能表远程控制通断电状态及记录
typedef struct GB28_DATA_AFN0C_F161_UP
{
	GB28_DATA_TYPE_15 dtCBTime;		//抄表时间
	BYTE byMetStat;					//电能表通断电状态 0:断电, 11H:通电
	GB28_DATA_TYPE_01 dt11Time;		//最近一次电能表远程控制通电时间
	GB28_DATA_TYPE_01 dt00Time;		//最近一次电能表远程控制断电时间
}PACK GB28_DATA_AFN0C_F161_UP;

//F162 电能表日历时钟
typedef struct GB28_DATA_AFN0C_F162_UP
{
	GB28_DATA_TYPE_01 dtCBTime;		//抄表时间
	GB28_DATA_TYPE_01 dtMeterTime;  //电能表日历时钟 数据格式01 秒分时日月年  6
}PACK GB28_DATA_AFN0C_F162_UP;

//F165：电能表开关操作次数及时间
typedef struct GB28_DATA_AFN0C_F165_UP
{
	GB28_DATA_TYPE_15 dtCBTime;			//抄表时间
	GB28_DATA_TYPE_10 dtProgNum;		//电能表编程次数       3
	GB28_DATA_TYPE_01 dtProgLastTm;		//最近一次编程时间     6
	GB28_DATA_TYPE_10 dtBoardOpenNum;	//电能表尾盖打开次数   3
	GB28_DATA_TYPE_01 dtBoardLastTm;	//最近一次尾盖打开时间 6
#if(MUSER==MAR_SHAN_XI)
	GB28_DATA_TYPE_10 dtBoardOpenNum2;	//电能表表盖打开次数   3
	GB28_DATA_TYPE_01 dtBoardLastTm2;	//最近一次表盖打开时间 6
#endif
}PACK GB28_DATA_AFN0C_F165_UP;
//F166：电能表参数修改次数及时间
typedef struct GB28_DATA_AFN0C_F166_UP
{
	GB28_DATA_TYPE_15 dtCBTime;			//抄表时间
	GB28_DATA_TYPE_10 dtTmChangeNum;	//校时总次数	见附录A.10	次	3
	GB28_DATA_TYPE_01 dtBefortTm;       //校时前时间  6
	GB28_DATA_TYPE_01 dtEndLastTm;	    //校时后时间  6
	GB28_DATA_TYPE_10 dtPerdChangeNum;	//时段表编程总次数	见附录A.10	次	3
	GB28_DATA_TYPE_01 dtPerdLastTm;	//最近一次时段表编程时间	见附录A.1	秒分时日月年	6
}PACK GB28_DATA_AFN0C_F166_UP;
//F167：电能表购、用电信息
typedef struct GB28_DATA_AFN0C_F167_UP
{
	GB28_DATA_TYPE_15 dtCBTime;			//抄表时间
	GB28_DATA_TYPE_08 dtBugNum;			//购电次数
	GB28_DATA_TYPE_14 dtRemainMoney;	//剩余金额
	GB28_DATA_TYPE_14 dtLJMoney;		//累计购电金额
	GB28_DATA_TYPE_11 dtRemainkWh;		//剩余电量
	GB28_DATA_TYPE_11 dtOverkWh;		//透支电量
	GB28_DATA_TYPE_11 dtLJkWh;			//累计购电量
	GB28_DATA_TYPE_11 dtOverLmtkWh;		//赊欠门限电量
	GB28_DATA_TYPE_11 dtWarnkWh;		//报警电量
	GB28_DATA_TYPE_11 dtExceptkWh;		//故障电量
}PACK GB28_DATA_AFN0C_F167_UP;
//F168：电能表结算信息


typedef struct GB28_DATA_AFN0C_F168_UP 
{
	GB28_DATA_TYPE_15 dtCBTime;		//抄表时间
	BYTE byFLCnt;					//费率个数
	BYTE _byArrayStartAddr;			//数组开始地址1
}PACK GB28_DATA_AFN0C_F168_UP;

typedef struct GB28_DATA_AFN0C_F169_ARRAY2
{
    GB28_DATA_TYPE_12   relayAddress;        //第n 级中继地址
}PACK GB28_DATA_AFN0C_F169_ARRAY2;
typedef struct GB28_DATA_AFN0C_F169_ARRAY
{
	BYTE byRoutNo;				//中继路由个数
	BYTE _byArryStartAddr2;			
}PACK GB28_DATA_AFN0C_F169_ARRAY;
typedef struct GB28_DATA_AFN0C_F169_UP
{
	BYTE byPortNo;                   //所属终端通信端口号 BIN 1
	BYTE byRoutNum;                  //中继路由级数 BIN 1
	BYTE _byArrayStartAddr;          //数组开始地址
}PACK GB28_DATA_AFN0C_F169_UP;

typedef struct GB28_DATA_AFN0C_F170_UP{
	BYTE byPortNo;                   //所属终端通信端口号 BIN 1
	BYTE byRoutNum;                  //中继路由级数 BIN 1
	BYTE byXW;                       //载波抄读通信相位 BS8 1 D6～D4 表示抄表相位C、B、A 相。D2～D0 表示电表实际相位
	BYTE bySignal;                   //载波信号品质 BS8 1 D7～D4 编码表示电表发送 D3～D0 编码表示电表接收载波信号品质
	BYTE byCBFlag;                   //最近一次抄表成功/失败标志 BIN 1 最近一次抄表成功/失败标志：1/0 表示成功/失败
	GB28_DATA_TYPE_01 byCBSuceTime;      //最近一次抄表成功时间 见附录A.1 6
	GB28_DATA_TYPE_01 byCBFailTime; 	 //最近一次抄表失败时间 见附录A.1 6
	BYTE byFailSumNum;                   //最近连续失败累计次数 BIN 1
}PACK GB28_DATA_AFN0C_F170_UP;
//当前组合有功
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F177_UP;
//上一结算日组合有功电能示值
typedef GB28_DATA_AFN0C_F129_UP GB28_DATA_AFN0C_F178_UP;
typedef struct GB28_DATA_AFN0C_F171_UP
{
	WORD wIDNum;
	WORD wMaxIDNum;
}PACK GB28_DATA_AFN0C_F171_UP;

typedef struct GB28_DATA_AFN0C_F172_UP_ARRAY
{
    GB28_DATA_TYPE_12 Addr;
	WORD wInfo; 
}PACK GB28_DATA_AFN0C_F172_UP_ARRAY;

typedef struct GB28_DATA_AFN0C_F172_UP
{
	WORD wIDNum;
     BYTE byNum;
	 BYTE _byAddr;
}PACK GB28_DATA_AFN0C_F172_UP;
typedef struct GB28_DATA_AFN0C_F176_UP_ARRAY
{
    GB28_DATA_TYPE_12 Addr;
}PACK GB28_DATA_AFN0C_F176_UP_ARRAY;

typedef struct GB28_DATA_AFN0C_F176_UP
{
    BYTE byPortNo;
	BYTE byNum;
	BYTE byRoutNo;//级数
	BYTE _byAddr;
}PACK GB28_DATA_AFN0C_F176_UP;
//F179	当日电压数据统计
typedef struct GB28_DATA_V_STAT_ARRAY1
{
 WORD wVUp2LmtTm;	//电压越上上限日累计时间 BIN min 2
 WORD wVLow2LmtTm;	//电压越下下限日累计时间 BIN min 2
 WORD wVUpLmtTm;		//电压越上限日累计时间 BIN min 2
 WORD wVLowLmtTm;	//电压越下限日累计时间 BIN min 2
 WORD wVHGTm;		//电压合格日累计时间 BIN min 2
}PACK GB28_DATA_V_STAT_ARRAY1;
typedef struct GB28_DATA_V_STAT_ARRAY2
{
	GB28_DATA_TYPE_07 dtMaxV;	//电压最大值 数据格式07 V 2
	GB28_DATA_TYPE_18 dtMaxVTm;//电压最大值发生时间 数据格式18 分时日 3
	GB28_DATA_TYPE_07 dtMinV;	//电压最小值 数据格式07 V 2
	GB28_DATA_TYPE_18 dtMinVTm;//电压最小值发生时间 数据格式18 分时日 3
}PACK GB28_DATA_V_STAT_ARRAY2;
typedef struct GB28_DATA_V_STAT_ARRAY3
{
	GB28_DATA_TYPE_25 dtVUpRate;	//电压上限率 数据格式25 V 3
	GB28_DATA_TYPE_25 dtVDwnRate;   //电压下限率 数据格式25
	GB28_DATA_TYPE_25 dtVHGRate;	//电压合格率 数据格式25
}PACK GB28_DATA_V_STAT_ARRAY3;

typedef struct GB28_DATA_V_STAT
{
	GB28_DATA_V_STAT_ARRAY1 arry1[3]; //ABC
	GB28_DATA_V_STAT_ARRAY2 arry2[3];	//ABC
	GB28_DATA_TYPE_07 dtAveV[3];	//ABC 相平均电压 数据格式07 V 2
	GB28_DATA_V_STAT_ARRAY3 arry3[3]; //ABC  
}PACK GB28_DATA_V_STAT;

typedef struct GB28_DATA_AFN0C_F179_UP
{
	GB28_DATA_V_STAT dvNowDay;
}PACK GB28_DATA_AFN0C_F179_UP;
typedef struct GB28_DATA_AFN0C_F180_UP
{
	GB28_DATA_V_STAT dvNowMon;
}PACK GB28_DATA_AFN0C_F180_UP;
#if(GB2008_DEFINE_EX == BEI_JING_EX)//载波（无线）从节点数量
/*
typedef struct GB28_DATA_AFN0C_F177_UP
{
	GB28_DATA_TYPE_12 Address;//模块地址
	char RouDemo[2];//厂商代码
	char RouChip[2];//芯片代码
	GB28_DATA_TYPE_20 VerTime;//版本时间
	BYTE Ver1;//软件版本
	BYTE Ver2;
}PACK GB28_DATA_AFN0C_F177_UP;
*/
typedef struct GB28_DATA_AFN0C_F208_UP
{
    BYTE byReason;
	BYTE byFlag;
    GB28_DATA_TYPE_15 dtStartTM;
	BYTE byCycle;
 WORD wNum;
 WORD wSucNum;
 WORD wFlag;
    GB28_DATA_TYPE_15 dtEndTM;
	BYTE byTotalCycle;
	WORD wBak;
}PACK GB28_DATA_AFN0C_F208_UP;
#endif
#if(MUSER == MAR_JIANG_SU)//zs修改2012.7.15
typedef struct GB28_DATA_AFN0C_F186_UP
{
	char RouDemo[2];//厂商代码
	char RouChip[2];//芯片代码
	GB28_DATA_TYPE_20 VerTime;//版本时间
	BYTE Ver1;//软件版本
	BYTE Ver2;
}PACK GB28_DATA_AFN0C_F186_UP;
#endif
//F199：合川扩展读无线组网信息
typedef struct GB28_DATA_AFN0C_F199_UP_ARRAY
{
	GB28_DATA_TYPE_12  metAddress;   //组网失败电表1表地址	
}PACK GB28_DATA_AFN0C_F199_UP_ARRAY;
typedef struct GB28_DATA_AFN0C_F199_UP
{
	BYTE byFinish;		//抄表完成标志	
	 WORD wMeterNum;	//下载电表总数	
	 WORD wSuccessNum;	//组网成功电表总数		
	 WORD wFailedNum;	//组网失败电表总数		
	BYTE byNum;	//本帧传输的组网失败电表个数		
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0C_F199_UP;
//zdzh
typedef struct GB28_DATA_AFN0C_F245_UP_ARRAY
{
	BYTE byERC; //终端当前第x类事件代码  ERC
	BYTE byCnt; //   第x类事件数量
}PACK GB28_DATA_AFN0C_F245_UP_ARRAY;
//////////////////////////////////////////////////////////////////
//F245  终端事件分类数据
typedef struct GB28_DATA_AFN0C_F245_UP
{
	BYTE byERCTypeCnt;   //终端当前事件类型总数
	BYTE byArryStartAddr;
}PACK GB28_DATA_AFN0C_F245_UP;
typedef struct GB28_DATA_AFN0C_F246_UP
{
	GB28_DATA_TYPE_10 dtCnt; //掉电总次数
	BYTE byArrayAddress;
}PACK GB28_DATA_AFN0C_F246_UP;
typedef struct GB28_DATA_AFN0C_F247_UP
{
	BYTE byBattState;  //电池状态 D0：置"1"电池未失效，置"0"电池失效  D7~1 备用
}PACK GB28_DATA_AFN0C_F247_UP;
//F801 
typedef struct GB28_DATA_AFN0C_F801_UP{
	GB28_DATA_TYPE_15 dtCBTime;
	BYTE byNum;
	BYTE _byArrayStartAddr;	//数组开始地址
}PACK GB28_DATA_AFN0C_F801_UP;

//#endif //#if( CUR_RULE == DLT698_41_200X||CUR_RULE==DLT698_BPG )
/*
#if(GB2008_DEFINE_EX==HB_SHAN_XI_6203_EX)
typedef struct GB28_DATA_AFN0C_F193_DWN
{
	BYTE byInfoNo;		//D7~D4 查询信息类别 D3-D0 中文信息接收序号 BIN 1
}PACK GB28_DATA_AFN0C_F193_DWN;
typedef struct GB28_DATA_AFN0C_F193_UP
{
	GB28_DATA_TYPE_01 dtRevTime;	//信息接收时间 6
	BYTE byInfoNo;		//D7~D4 查询信息类别 D3-D0 中文信息接收序号 BIN 1
	BYTE byInfoLen;		//信息长度 BIN 1
	BYTE _byInfoStartAddr;	//信息
}PACK GB28_DATA_AFN0C_F193_UP;
#endif//#if(GB2008_DEFINE_EX==HB_SHAN_XI_6203_EX)*/
#if(MUSER==MAR_ZHE_JIANG)
typedef struct GB28_DATA_AFN0C_F250_UP_ARRAY
{
	GB28_DATA_TYPE_15 dtDSRecTime;		//终端记录时间 数据格式15 分时日月年 5
	WORD	wDSErrBefore;				//电能表对时前误差
	WORD	wDSErrAfter;				//电能表对时后误差
	BYTE	byDSTimeResult;			//电能表对时后的结果  0:失败;1:成功;2:未进行对时
}PACK GB28_DATA_AFN0C_F250_UP_ARRAY;

typedef struct GB28_DATA_AFN0C_F249_UP
{
	GB28_DATA_TYPE_15 dtDSRecTime;		//终端记录时间 数据格式15 分时日月年 5
	WORD	wDSErrBefore;				//电能表对时前误差
	WORD	wDSErrAfter;				//电能表对时后误差
	BYTE	byDSTimeResult;			//电能表对时后的结果  0:失败;1:成功;2:未进行对时
}PACK GB28_DATA_AFN0C_F249_UP;
typedef struct GB28_DATA_AFN0C_F250_UP
{
	BYTE dtDSCnt;				//电能表对时次数总次数
	BYTE byDSTJArrayAddress;
}PACK GB28_DATA_AFN0C_F250_UP;
#endif

#if(!__arm)
#pragma pack()
#endif


//移动当前指针
void MoveNextAfn0Cup( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
void MoveNextAfn0Cdwn( GB28_DATA_SHELL_BASE *pShBase, Fn_TYPE ft );
DWORD GetAfn0CupSize(  GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft, BYTE byMax ,WORD wNum);
BOOL Afn0CpnIsValid( Fn_TYPE ft, WORD pn );

//处理AFN0C请求
void DealAfn0C( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn, BYTE byTaskNo );

#endif //#if(MD_GB2008==YES)
#endif //#ifndef _GB_2008_AFN_0C_H_
