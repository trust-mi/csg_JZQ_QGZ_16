#ifndef _GB_2008_AFN_0E_H_
#define _GB_2008_AFN_0E_H_
/********************************************************************
	created:	2007/09/04
	created:	4:9:2007   8:14
	filename: 	D:\SelfMade\GB2008Check\GB2008\GB2008AFN0E.h
	file path:	D:\SelfMade\GB2008Check\GB2008
	file base:	GB2008AFN0E
	file ext:	h
	author:		王福广
	
	purpose:	AFN0E 事件记录 3类数据

修改记录：
 2014.5.6 zhj 对安徽用户增加ERC51/ERC52的定义
 2014.7.16 wbw 生成ERC45
*********************************************************************/
#include "GB2008DataDef.h"
#if(MD_GB2008==YES)


#if(!__arm)
#pragma pack(1)
#endif
//下行
typedef struct GB28_DATA_AFN0E_F1_DWN
{
	BYTE byPm;		//请求事件记录起始指针Pm
	BYTE byPn;		//请求事件记录结束指针Pn
}PACK GB28_DATA_AFN0E_F1_DWN;

typedef GB28_DATA_AFN0E_F1_DWN GB28_DATA_AFN0E_F2_DWN;
//zdzh
typedef struct GB28_DATA_AFN0E_F3_DWN
{
	BYTE byERC;  //请求事件代码
	BYTE byCnt;  //最近发生的事件数量n   当n=0时,表示最近发生的所有事件
}PACK GB28_DATA_AFN0E_F3_DWN;

//////////////////////////////////////////////////////////////////////////
//上行
typedef struct GB28_DATA_AFN0E_ERC_BASE_UP
{
	BYTE byERC;						//ERC BIN 1
	BYTE byLe;						//长度Le BIN 1
	GB28_DATA_TYPE_15 dtOccurTime;	//发生时间 5
}PACK GB28_DATA_AFN0E_ERC_BASE_UP;

typedef struct GB28_DATA_AFN0E_ERC_BASE_UP_W		//.zdzh
{
	BYTE byERC;						//ERC BIN 1
	BYTE byLe;						//长度Le BIN 1
}PACK GB28_DATA_AFN0E_ERC_BASE_UP_W;

typedef struct GB28_DATA_AFN0E_ERC_BASE_UP2
{
	BYTE byERC;						//ERC BIN 1
	BYTE byLe;						//长度Le BIN 1
}PACK GB28_DATA_AFN0E_ERC_BASE_UP2;

//////////////////////////////////////////////////////////////////////////
//ERC0：错误记录
typedef struct GB28_DATA_AFN0E_ERC0_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byErrERCNo;		//错误编码 BIN 1
	BYTE byErrLe;		//错误长度 BIN 1
}PACK GB28_DATA_AFN0E_ERC0_UP;
//////////////////////////////////////////////////////////////////////////
//ERC1：数据初始化和版本变更记录
typedef struct GB28_DATA_AFN0E_ERC1_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byEventFlag;				//事件标志 BS8 1
	char szPrvVer[4];				//变更前软件版本号 ASCII 4
	char szNowVer[4];				//变更后软件版本号 ASCII 4
}PACK GB28_DATA_AFN0E_ERC1_UP;

//////////////////////////////////////////////////////////////////////////
//ERC2：参数丢失记录
typedef struct GB28_DATA_AFN0E_ERC2_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byEventFlag;				//事件标志 BS8 1
}PACK GB28_DATA_AFN0E_ERC2_UP;

//////////////////////////////////////////////////////////////////////////
//ERC3：参数变更记录
typedef struct GB28_DATA_AFN0E_ERC3_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byMAddr;					//启动站地址 BIN 1
	BYTE _byArrayStartAddr;
}PACK GB28_DATA_AFN0E_ERC3_UP;

//////////////////////////////////////////////////////////////////////////
//ERC4：状态量变位记录
typedef struct GB28_DATA_AFN0E_ERC4_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byStateChange;				//状态变位 BS8 1
	BYTE byNowState;				//变位后状态 BS8 1
}PACK GB28_DATA_AFN0E_ERC4_UP;

//////////////////////////////////////////////////////////////////////////
//ERC5：遥控跳闸记录
typedef struct GB28_DATA_AFN0E_ERC5_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byTZLC;					//跳闸轮次 BS8 1
	GB28_DATA_TYPE_02 dtGL;			//跳闸时功率（总加功率）数据格式02 2
	GB28_DATA_TYPE_02 dtGLAfter2;	//跳闸后2 分钟的功率（总加功率）
}PACK GB28_DATA_AFN0E_ERC5_UP;

//////////////////////////////////////////////////////////////////////////
//ERC6：功控跳闸记录
typedef struct GB28_DATA_AFN0E_ERC6_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byPn;					//D7~D6：备用D5~D0： pn（总加组号） BIN 1
	BYTE byTZLC;	//跳闸轮次 BS8 1
	BYTE byGKLB;	//功控类别 BS8 1
	GB28_DATA_TYPE_02 dtGLBefore;	//跳闸前功率（总加功率）数据格式02 2
	GB28_DATA_TYPE_02 dtGLAfter;	//跳闸后2 分钟的功率（总加功率）数据格式02 2
	GB28_DATA_TYPE_02 dtGLDZ;	//跳闸时功率定值 数据格式02 2
}PACK GB28_DATA_AFN0E_ERC6_UP;

//////////////////////////////////////////////////////////////////////////
//ERC7：电控跳闸记录
typedef struct GB28_DATA_AFN0E_ERC7_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byPn;					//D7~D6：备用D5~D0： pn（总加组号） BIN 1
	BYTE byTZLC;	//跳闸轮次 BS8 1
	BYTE byDKLB;	//电控类别 BS8 1
	GB28_DATA_TYPE_03 dtDL;	//跳闸时电能量（总加电能量）数据格式03 4
	GB28_DATA_TYPE_03 dtDLDZ;	//跳闸时电能量定值 数据格式03 4
}PACK GB28_DATA_AFN0E_ERC7_UP;

//////////////////////////////////////////////////////////////////////////
//ERC8：电能表参数变更
typedef struct GB28_DATA_AFN0E_ERC8_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;		//D15~D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
    BYTE byChangeFlag;				//变更标志 BS8 1
}PACK GB28_DATA_AFN0E_ERC8_UP;

//////////////////////////////////////////////////////////////////////////
//ERC9：电流回路异常
typedef struct GB28_DATA_AFN0E_ERC9_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byExpFlag;	//异常标志 BS8 1
	GB28_DATA_TYPE_07 dtU[3];//发生时的Ua/Uab 数据格式07 2 ABC
	GB28_DATA_TYPE_25 dtI[3];//发生时的Ia 数据格式25 3 ABC
	GB28_DATA_TYPE_14 dtZXYGZ;//发生时电能表正向有功总电能示值 数据格式14 5
}PACK GB28_DATA_AFN0E_ERC9_UP;

//////////////////////////////////////////////////////////////////////////
//ERC10：电压回路异常
typedef GB28_DATA_AFN0E_ERC9_UP GB28_DATA_AFN0E_ERC10_UP;

//////////////////////////////////////////////////////////////////////////
//ERC11：相序异常
typedef struct GB28_DATA_AFN0E_ERC11_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	GB28_DATA_TYPE_05 dtU[3];//发生时的<Ua/Uab 数据格式05 2 ABC
	GB28_DATA_TYPE_05 dtI[3];//发生时的<Ia 数据格式05 2 ABC
	GB28_DATA_TYPE_14 dtZXYGZ;//发生时电能表正向有功总电能示值 数据格式14 5
}PACK GB28_DATA_AFN0E_ERC11_UP;

//////////////////////////////////////////////////////////////////////////
//ERC12：电能表时间超差
typedef struct GB28_DATA_AFN0E_ERC12_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
}PACK GB28_DATA_AFN0E_ERC12_UP;

//////////////////////////////////////////////////////////////////////////
//ERC13：电表故障信息
typedef struct GB28_DATA_AFN0E_ERC13_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byExpFlag;	//异常标志 BS8 1
}PACK GB28_DATA_AFN0E_ERC13_UP;

//////////////////////////////////////////////////////////////////////////
#if(FUNC_POWERDWNCHK)//zdzh
//////////////////////////////////////////////////////////////////////////
//ERC14：终端停/上电事件
typedef struct GB28_DATA_AFN0E_ERC14_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP_W base;
	BYTE byValidAttr;  //属性标识,D0:1,事件有效, D1:1 台区用户停电,D1:0 终端停电,D2~D7 备用
	GB28_DATA_TYPE_15 dtTDTime;
	GB28_DATA_TYPE_15 dtSDTime;	//上电时间：分时日月年 数据格式15 5
}PACK GB28_DATA_AFN0E_ERC14_UP;
#else

//ERC14：终端停/上电事件
typedef struct GB28_DATA_AFN0E_ERC14_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	GB28_DATA_TYPE_15 dtSDTime;	//上电时间：分时日月年 数据格式15 5
}PACK GB28_DATA_AFN0E_ERC14_UP;
#endif

//////////////////////////////////////////////////////////////////////////
//ERC15：谐波越限告警 电压含有率
typedef struct GB28_DATA_AFN0E_ERC15_DY_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byExpFlag;	//异常标志 BS8 1
	BYTE byXBYXFlag[3]; //谐波越限标志 BS24 3
	GB28_DATA_TYPE_05 dtDYHYL[XB_NUM];//越限时总,2-19畸变电压含有率（%）/电流有效值  数据格式05/06 2
}PACK GB28_DATA_AFN0E_ERC15_DY_UP;

//////////////////////////////////////////////////////////////////////////
//ERC15：谐波越限告警 电流有效值
typedef struct GB28_DATA_AFN0E_ERC15_DL_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byExpFlag;	//异常标志 BS8 1
	BYTE byXBYXFlag[3]; //谐波越限标志 BS24 3
	GB28_DATA_TYPE_06 dtDLValue[XB_NUM];//越限时总, 2-19畸变电压含有率（%）/电流有效值  数据格式05/06 2
}PACK GB28_DATA_AFN0E_ERC15_DL_UP;

//////////////////////////////////////////////////////////////////////////
//ERC16
typedef struct GB28_DATA_AFN0E_ERC16_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byPn;		//D7：起/止标志 D6=0 D5~D0：pn（测量点号） BIN 1
	BYTE byYXFlag;	//越限标志 BS8 1
	GB28_DATA_TYPE_02 dtZLMNLData;//越限时直流模拟量数据 数据格式02 2
}PACK GB28_DATA_AFN0E_ERC16_UP;

//////////////////////////////////////////////////////////////////////////
//ERC17：电压/电流不平衡度越限记录
typedef struct GB28_DATA_AFN0E_ERC17_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byExpFlag;	//异常标志 BS8 1
	GB28_DATA_TYPE_05 dtDYBPHD;	//发生时的电压不平衡度（%）数据格式05 2
	GB28_DATA_TYPE_05 dtDLBPHD;	//发生时的电流不平衡度（%）数据格式05 2
	GB28_DATA_TYPE_07 dtU[3];	//发生时的Ua/Uab 数据格式07 2 ABC
	GB28_DATA_TYPE_25 dtI[3];	//发生时的Ia 数据格式25 3 ABC
}PACK GB28_DATA_AFN0E_ERC17_UP;

#if(MAX_CAP_NUM)
//////////////////////////////////////////////////////////////////////////
//ERC18：电容器投切自锁记录
typedef struct GB28_DATA_AFN0E_ERC18_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byExpFlag;		//异常标志 BS8 1
 WORD wGroupFlag;		//电容器组标志 BS16 2
	GB28_DATA_TYPE_05 dtGLYS;	//越限发生时功率因数 数据格式05 2
	GB28_DATA_TYPE_23 dtGLGL;	//越限发生时无功功率 数据格式23 2
	GB28_DATA_TYPE_07 dtDY;		//越限发生时电压 数据格式07 2
}PACK GB28_DATA_AFN0E_ERC18_UP;
#endif//#if(MAX_CAP_NUM)

//////////////////////////////////////////////////////////////////////////
//ERC19：购电参数设置记录 
typedef struct GB28_DATA_AFN0E_ERC19_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byPn;			//D7~D6备用, D5~D0 总加组号
 DWORD dwGDNo;	//购电单号 BIN 4
	BYTE byFreshFlag;	//追加/刷新标志（55H：追加，AAH：刷新） BIN 1
	GB28_DATA_TYPE_03 dtGDValue;//购电量值 数据格式03 4
	GB28_DATA_TYPE_03 dtWarnLmt;//报警门限 数据格式03 4
	GB28_DATA_TYPE_03 dtCutLmt;	//跳闸门限 数据格式03 4
	GB28_DATA_TYPE_03 dtRemainDLBefore;//本次购电前剩余电能量（费） 数据格式03 4
	GB28_DATA_TYPE_03 dtRemainDLAfter;//本次购电后剩余电能量（费） 数据格式03 4
}PACK GB28_DATA_AFN0E_ERC19_UP;

//////////////////////////////////////////////////////////////////////////
//ERC20 密码错误记录
typedef struct GB28_DATA_AFN0E_ERC20_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE szWrongPWD[GB28_PWD_NUM];	//错误密码 BIN 
	BYTE byMSA;		//启动站地址MSA BIN 1
}PACK GB28_DATA_AFN0E_ERC20_UP;

//////////////////////////////////////////////////////////////////////////
//ERC21：终端故障记录
typedef struct GB28_DATA_AFN0E_ERC21_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byErrorCode;				//终端故障编码 BIN 1
}PACK GB28_DATA_AFN0E_ERC21_UP;

//////////////////////////////////////////////////////////////////////////
//ERC22：有功总电能量差动越限事件记录

typedef struct GB28_DATA_AFN0E_ERC22_UP_ARRAY1
{
	GB28_DATA_TYPE_14 dtDBYGZShow; //越限时对比总加组第n 测量点有功总电能示值 数据格式14 5
}PACK GB28_DATA_AFN0E_ERC22_UP_ARRAY1;
typedef struct GB28_DATA_AFN0E_ERC22_UP_ARRAY2
{
	BYTE byCZMPCnt;	//参照总加组测量点数量m
	BYTE _byDBArrayStartAddr; //对比总加组测量点数组首地址
}PACK GB28_DATA_AFN0E_ERC22_UP_ARRAY2;

typedef struct GB28_DATA_AFN0E_ERC22_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byZDGroupNo;	//D7：起/止标志 D6=0 D5~D0：电能量差动组号 BIN 1
	GB28_DATA_TYPE_03 dtDBDNLTotal;//越限时对比总加组有功总电能量 数据格式03 4
	GB28_DATA_TYPE_03 dtCZDNLTotal;//越限时参照总加组有功总电能量 数据格式03 4
	BYTE byDDValue;//越限时差动越限相对偏差值 BIN 1
	GB28_DATA_TYPE_03 dtJDValue;//越限时差动越限绝对偏差值 数据格式03 4
	BYTE byDBMPCnt;	//对比总加组测量点数量n BIN 1
	BYTE _byDBArrayStartAddr; //对比总加组测量点数组首地址
}PACK GB28_DATA_AFN0E_ERC22_UP;
//获取 “参照总加组测量点数量”的地址，pErc22 中的byDBMPCnt必须先赋值
GB28_DATA_AFN0E_ERC22_UP_ARRAY2* GetERC22Array2( GB28_DATA_AFN0E_ERC22_UP *pErc22 );

//////////////////////////////////////////////////////////////////////////
//ERC23 备用
typedef struct GB28_DATA_AFN0E_ERC23_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byGrpNo;				//D7~D6：备用	D5~D0： pn（总加组号）	BIN
	BYTE byEnterLC;				//投入轮次	BS8 1
	BYTE byDKType;				//电控类别	BS8 1
	GB28_DATA_TYPE_03 dtDNL;	//告警时电能量 数据格式03 4
	GB28_DATA_TYPE_03 dtDNLCon; //告警时电能量定值 数据格式03 4
}PACK GB28_DATA_AFN0E_ERC23_UP;

//////////////////////////////////////////////////////////////////////////
//ERC24：电压越限记录
typedef struct GB28_DATA_AFN0E_ERC24_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byYXFlag;	//越限标志 BS8 1
	GB28_DATA_TYPE_07 dtU[3];	//发生时的Ua/Uab数据格式07 2 ABC
}PACK GB28_DATA_AFN0E_ERC24_UP;

//////////////////////////////////////////////////////////////////////////
//电流越限记录ERC25
typedef struct GB28_DATA_AFN0E_ERC25_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byYXFlag;				//越限标志
	GB28_DATA_TYPE_25 dtI[3];			//发生时的Iu ABC
}PACK GB28_DATA_AFN0E_ERC25_UP;

//////////////////////////////////////////////////////////////////////////
//ERC26：视在功率越限记录
typedef struct GB28_DATA_AFN0E_ERC26_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byYXFlag;	//越限标志 BS8 1
	GB28_DATA_TYPE_23 dtSZGL;	//发生时的视在功率 数据格式23 2
	GB28_DATA_TYPE_23 dtSZGLLmt;	//发生时的视在功率限值 数据格式23 2
}PACK GB28_DATA_AFN0E_ERC26_UP;

//////////////////////////////////////////////////////////////////////////
//ERC27：电能表示度下降记录
typedef struct GB28_DATA_AFN0E_ERC27_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	GB28_DATA_TYPE_14 dtYGZBefore;		//下降前电能表正向有功总电能示值 数据格式14 5
	GB28_DATA_TYPE_14 dtYGZAfter;		//下降后电能表正向有功总电能示值 数据格式14 5
}PACK GB28_DATA_AFN0E_ERC27_UP;

//////////////////////////////////////////////////////////////////////////
//ERC28：电能量超差记录
typedef struct GB28_DATA_AFN0E_ERC28_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	GB28_DATA_TYPE_14 dtDYYGZ;//电能量超差发生时对应正向有功总电能示值 数据格式14 5
	GB28_DATA_TYPE_14 dtYGZ;//电能量超差发生时正向有功总电能示值 数据格式14 5
	GB28_DATA_TYPE_22 dtCCFZ;		//电能量超差阈值 GB28_DATA_TYPE_22 1
}PACK GB28_DATA_AFN0E_ERC28_UP;

//////////////////////////////////////////////////////////////////////////
//ERC29：电能表飞走记录
typedef struct GB28_DATA_AFN0E_ERC29_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	GB28_DATA_TYPE_14 dtPrvYGZ;//电能表飞走发生前正向有功总电能示值 数据格式14 5
	GB28_DATA_TYPE_14 dtNowYGZ;//电能表飞走发生后正向有功总电能示值 数据格式14 5
//	BYTE byFZFZ;		//电能表飞走阈值 BIN 1, 应该是 数据格式22
	GB28_DATA_TYPE_22 dtFZFZ;	//电能表飞走阈值 GB28_DATA_TYPE_22 1
}PACK GB28_DATA_AFN0E_ERC29_UP;

//////////////////////////////////////////////////////////////////////////
//ERC30：电能表停走记录
typedef struct GB28_DATA_AFN0E_ERC30_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	GB28_DATA_TYPE_14 dtYGZ;//电能表停走发生时正向有功总电能示值 数据格式14 5
	BYTE byTZFZ;		//电能表停走阈值 BIN 1
}PACK GB28_DATA_AFN0E_ERC30_UP;


//////////////////////////////////////////////////////////////////////////
//ERC31：485抄表失败事件记录
typedef struct GB28_DATA_AFN0E_ERC31_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志	D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	GB28_DATA_TYPE_15 dtCBTime;	//最近一次抄表成功时间：分时日月年	数据格式15	5
	GB28_DATA_TYPE_14 dtAP;		//最近一次抄表成功正向有功总电能示值	数据格式14	5
	GB28_DATA_TYPE_11 dtRP;		//最近一次抄表成功正向无功总电能示值	数据格式11	4
}PACK GB28_DATA_AFN0E_ERC31_UP;

//////////////////////////////////////////////////////////////////////////
//ERC32：终端与主站通信流量超门限事件记录 
typedef struct GB28_DATA_AFN0E_ERC32_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 DWORD dwCurFlow;		//当月已发生流量（字节数）	BIN	4
 DWORD dwMonFlowLmt;	//月通信流量门限	BIN	4	
}PACK GB28_DATA_AFN0E_ERC32_UP;
//////////////////////////////////////////////////////////////////////////
//ERC33：电能表运行状态字变位事件记录
typedef struct GB28_DATA_AFN0E_ERC33_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;				//D15 ~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
 WORD wStatCFlag[7];	//电表运行状态字变位标志1~7	BS16	2
 WORD wStat[7];			//电表运行状态字1~7	BS16	2
}PACK GB28_DATA_AFN0E_ERC33_UP;


//ERC34:CT异常事件记录
typedef struct GB28_DATA_AFN0E_ERC34_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//D15：起/止标志 置"1"：发生，置"0"：恢复 D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
	BYTE byFlag;	//异常标志	BS8	1
					//--D7~D6：编码表示异常类型，取值范围1~3，依次表示一次侧短路、二次侧短路、二次侧开路。
					//--D5~D3：备用。
					//--D0~D2：依次对位表示A、B、C三相，置"1"对应相有事件，置"0"无事件，可同时有效
}PACK GB28_DATA_AFN0E_ERC34_UP;

//ERC35：发现未知电表事件记录
typedef struct GB28_DATA_AFN0E_ERC35_UP_ARRAY
{
	GB28_DATA_TYPE_12 dtMeterAddr;	//第n块未知电表通信地址	见附录A.12	6
	BYTE bySign;	//第1块未知电表所在相别及发现者接收到的信号品质	BS8	1
					// 	D7~D5按位依次表示电表实际相位C相、B相、A相：置"1"有效，置"0"无效。
					// 	D4备用。
					// 	D3~D0编码表示接收到的载波信号品质，数值范围1~15。
	BYTE byProt;	//第1块未知电表通信协议	BS8	1
					// 	D7~D2备用。
					// 	D1~D0编码表示电表通信协议，数值范围0~3，0表示DL/T645-1997，1表示DL/T645-2007，2~3备用。
}PACK GB28_DATA_AFN0E_ERC35_UP_ARRAY;

typedef struct GB28_DATA_AFN0E_ERC35_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	BYTE byPortNo;	//D7~D6：备用	D5~D0： 终端通信端口号（1~31）	BIN	1
	BYTE byNum;		//发现块数n	BIN	1
	BYTE _byArryStartAddr;
}PACK GB28_DATA_AFN0E_ERC35_UP;
#if(MUSER ==MAR_JIANG_SU)
typedef struct GB28_DATA_AFN0E_ERC36_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	GB28_DATA_TYPE_14 dtZY;
	GB28_DATA_TYPE_14 dtFY;
	GB28_DATA_TYPE_11 dtWG1;
	GB28_DATA_TYPE_11 dtWG2;
	GB28_DATA_TYPE_11 dtWG3;
	GB28_DATA_TYPE_11 dtWG4;
	GB28_DATA_TYPE_07 Va;
	GB28_DATA_TYPE_07 Vb;
	GB28_DATA_TYPE_07 Vc;
    GB28_DATA_TYPE_25 Ia;
    GB28_DATA_TYPE_25 Ib;
    GB28_DATA_TYPE_25 Ic;
	GB28_DATA_TYPE_09 P0;
	GB28_DATA_TYPE_09 Pa;
	GB28_DATA_TYPE_09 Pb;
	GB28_DATA_TYPE_09 Pc;
	GB28_DATA_TYPE_09 Q0;
	GB28_DATA_TYPE_09 Qa;
	GB28_DATA_TYPE_09 Qb;
	GB28_DATA_TYPE_09 Qc;
    GB28_DATA_TYPE_05 PE0;
    GB28_DATA_TYPE_05 PEa;
    GB28_DATA_TYPE_05 PEb;
    GB28_DATA_TYPE_05 PEc;
 WORD wStat[7];
    BYTE byZTL;
}PACK GB28_DATA_AFN0E_ERC36_UP;
#endif

typedef struct GB28_DATA_AFN0E_ERC37_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//	D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
    GB28_DATA_TYPE_10 dtNum;
	GB28_DATA_TYPE_01 dtStime;
	GB28_DATA_TYPE_01 dtEtime;
	GB28_DATA_TYPE_11 dtFAP;//开盖前
	GB28_DATA_TYPE_11 dtFAR;
	GB28_DATA_TYPE_11 dtFR1;
	GB28_DATA_TYPE_11 dtFR2;
	GB28_DATA_TYPE_11 dtFR3;
	GB28_DATA_TYPE_11 dtFR4;
	GB28_DATA_TYPE_11 dtEAP;//开盖后
	GB28_DATA_TYPE_11 dtEAR;
	GB28_DATA_TYPE_11 dtER1;
	GB28_DATA_TYPE_11 dtER2;
	GB28_DATA_TYPE_11 dtER3;
	GB28_DATA_TYPE_11 dtER4;
}PACK GB28_DATA_AFN0E_ERC37_UP;

typedef struct GB28_DATA_AFN0E_ERC38_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
 WORD wPn;	//	D14~ D12：备用	D11~D0：pn（测量点号1~2048）	BIN	2
    GB28_DATA_TYPE_10 dtNum;
	GB28_DATA_TYPE_01 dtStime;
	GB28_DATA_TYPE_01 dtEtime;
	GB28_DATA_TYPE_11 dtFAP;//开盖前
	GB28_DATA_TYPE_11 dtFAR;
	GB28_DATA_TYPE_11 dtFR1;
	GB28_DATA_TYPE_11 dtFR2;
	GB28_DATA_TYPE_11 dtFR3;
	GB28_DATA_TYPE_11 dtFR4;
	GB28_DATA_TYPE_11 dtEAP;//开盖后
	GB28_DATA_TYPE_11 dtEAR;
	GB28_DATA_TYPE_11 dtER1;
	GB28_DATA_TYPE_11 dtER2;
	GB28_DATA_TYPE_11 dtER3;
	GB28_DATA_TYPE_11 dtER4;
}PACK GB28_DATA_AFN0E_ERC38_UP;

typedef struct GB28_DATA_AFN0E_ERC39_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
     WORD  wMPNo;
	GB28_DATA_TYPE_15 dtCBTime;
	GB28_DATA_TYPE_14 dtAP;
	GB28_DATA_TYPE_11 dtRP;
}PACK GB28_DATA_AFN0E_ERC39_UP;

typedef struct GB28_DATA_AFN0E_ERC40_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
     WORD  wMPNo;
    BYTE  byDevType;//设备类型
    GB28_DATA_TYPE_12 dtAddr;//设备地址
	BYTE  byMagType;//磁场异常类型
}PACK GB28_DATA_AFN0E_ERC40_UP;

typedef struct GB28_DATA_AFN0E_ERC41_UP
{
	BYTE byERCNo;       //ERC    BIN  1
	BYTE byERCLen;      //长度Le BIN  1
	 WORD wPn;  //D15~12:备用  D11~0:pn（测量点号0~2048）  BIN  2 p0:主站对终端的对时,p1~2048:非本终端发起的对电表的对时
	GB28_DATA_TYPE_01  dtBeforeTime;  //对时前时间  数据格式01  6
	GB28_DATA_TYPE_01  dtAfterTime;   //对时后时间  数据格式01  6
}PACK GB28_DATA_AFN0E_ERC41_UP;
//////////////////////////////////////////////////////////////////////////

#if(MUSER == MAR_AN_HUI)
typedef struct GB28_DATA_AFN0E_ERC52_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP2 base;
	GB28_DATA_TYPE_12 dtCllAddr;	//采集器通信地址
	BYTE byNum;						//次数 BIN  1
	GB28_DATA_TYPE_15 dtStime;
	GB28_DATA_TYPE_15 dtEtime;
	GB28_DATA_TYPE_15 dtOStime;
	GB28_DATA_TYPE_15 dtOEtime;
}PACK GB28_DATA_AFN0E_ERC52_UP;
typedef struct GB28_DATA_AFN0E_ERC51_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP2 base;
	GB28_DATA_TYPE_12 dtMeterAddr;	//电表通信地址	见附录A.12	6    GB28_DATA_TYPE_10 dtNum;
    //GB28_DATA_TYPE_10 dtNum;
	BYTE aNum[3];		//掉电总次数  BIN  3
	GB28_DATA_TYPE_15 dtStime;
	GB28_DATA_TYPE_15 dtEtime;
}PACK GB28_DATA_AFN0E_ERC51_UP;
#endif
typedef struct GB28_DATA_AFN0E_ERC45_UP
{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
}PACK GB28_DATA_AFN0E_ERC45_UP;

#if(MUSER==MAR_ZHE_JIANG)
//ERC51:对时事件记录
typedef struct GB28_DATA_AFN0E_ERC51_UP{
	GB28_DATA_AFN0E_ERC_BASE_UP base;
	WORD wPn;  //D15~12:备用  D11~0:pn（测量点号0~2048）  BIN  2 p0:主站对终端的对时,p1~2048:非本终端发起的对电表的对时
	WORD dtBeforeTimeErr;  //对时前时间误差值 2
	WORD dtAfterTimeErr;   //对时后时间误差值 2
	BYTE byDSResult;					//对时结果  0：失败;1：成功
}PACK GB28_DATA_AFN0E_ERC51_UP;
#endif//..#if(MUSER==MAR_ZHE_JIANG)
//上行
typedef struct GB28_DATA_AFN0E_F1_UP
{
	BYTE byEC1; //当前重要事件计数器EC1 BIN 1
	BYTE byEC2; //当前一般事件计数器EC2 BIN 1
	BYTE byPm;	//本帧报文传送的事件记录起始指针Pm BIN 1
	BYTE byPn;	//本帧报文传送的事件记录结束指针Pn BIN 1
	BYTE _byArrayStartAddr; //事件记录首地址
}PACK GB28_DATA_AFN0E_F1_UP;

typedef GB28_DATA_AFN0E_F1_UP GB28_DATA_AFN0E_F2_UP;
typedef struct GB28_DATA_AFN0E_F3_UP//zdzh
{
	BYTE byERCNum; //本帧报文传送的事件数量
	BYTE byArrayStarAddr; //事件记录地址
}PACK GB28_DATA_AFN0E_F3_UP;

#if(!__arm)
#pragma pack()
#endif

typedef union
{
	GB28_DATA_AFN0E_ERC_BASE_UP *pERCBase; //每个事件的第一位必须是GB28_DATA_AFN0E_ERC_BASE_UP类型
	GB28_DATA_AFN0E_ERC0_UP *pERC0Up;
	GB28_DATA_AFN0E_ERC1_UP *pERC1Up;
	GB28_DATA_AFN0E_ERC2_UP *pERC2Up;
	GB28_DATA_AFN0E_ERC3_UP *pERC3Up;
	GB28_DATA_AFN0E_ERC4_UP *pERC4Up;
	GB28_DATA_AFN0E_ERC5_UP *pERC5Up;
	GB28_DATA_AFN0E_ERC6_UP *pERC6Up;
	GB28_DATA_AFN0E_ERC7_UP *pERC7Up;
	GB28_DATA_AFN0E_ERC8_UP *pERC8Up;
	GB28_DATA_AFN0E_ERC9_UP *pERC9Up;
	GB28_DATA_AFN0E_ERC10_UP *pERC10Up;
	GB28_DATA_AFN0E_ERC11_UP *pERC11Up;
	GB28_DATA_AFN0E_ERC12_UP *pERC12Up;
	GB28_DATA_AFN0E_ERC13_UP *pERC13Up;
	GB28_DATA_AFN0E_ERC14_UP *pERC14Up;
	GB28_DATA_AFN0E_ERC15_DY_UP *pERC15DYUp;
	GB28_DATA_AFN0E_ERC15_DL_UP *pERC15DLUp;
	GB28_DATA_AFN0E_ERC16_UP *pERC16Up;
	GB28_DATA_AFN0E_ERC17_UP *pERC17Up;
#if(MAX_CAP_NUM)
	GB28_DATA_AFN0E_ERC18_UP *pERC18Up;
#endif//#if(MAX_CAP_NUM)
	GB28_DATA_AFN0E_ERC19_UP *pERC19Up;
	GB28_DATA_AFN0E_ERC20_UP *pERC20Up;
	GB28_DATA_AFN0E_ERC21_UP *pERC21Up;
	GB28_DATA_AFN0E_ERC22_UP *pERC22Up;
	GB28_DATA_AFN0E_ERC23_UP *pERC23Up;
	GB28_DATA_AFN0E_ERC24_UP *pERC24Up;
	GB28_DATA_AFN0E_ERC25_UP *pERC25Up;
	GB28_DATA_AFN0E_ERC26_UP *pERC26Up;
	GB28_DATA_AFN0E_ERC27_UP *pERC27Up;
	GB28_DATA_AFN0E_ERC28_UP *pERC28Up;
	GB28_DATA_AFN0E_ERC29_UP *pERC29Up;
	GB28_DATA_AFN0E_ERC30_UP *pERC30Up;
	GB28_DATA_AFN0E_ERC34_UP *pERC34Up;
	GB28_DATA_AFN0E_ERC35_UP *pERC35Up;
	GB28_DATA_AFN0E_ERC45_UP *pERC45Up;//zdzh

	GB28_DATA_AFN0E_ERC31_UP *pERC31Up;
	GB28_DATA_AFN0E_ERC32_UP *pERC32Up;
	GB28_DATA_AFN0E_ERC33_UP *pERC33Up;
#if(MUSER == MAR_JIANG_SU)
	GB28_DATA_AFN0E_ERC36_UP *pERC36Up;
#endif
	GB28_DATA_AFN0E_ERC37_UP *pERC37Up;
	GB28_DATA_AFN0E_ERC38_UP *pERC38Up;
	GB28_DATA_AFN0E_ERC39_UP *pERC39Up;
	GB28_DATA_AFN0E_ERC40_UP *pERC40Up;
	GB28_DATA_AFN0E_ERC41_UP *pERC41Up;
#if(MUSER == MAR_AN_HUI)
	GB28_DATA_AFN0E_ERC52_UP *pERC52Up;
	GB28_DATA_AFN0E_ERC51_UP *pERC51Up;
#endif
#if (MUSER==MAR_ZHE_JIANG)
	GB28_DATA_AFN0E_ERC51_UP *pERC51Up;
#endif
}PACK DATA_TYPE_ERC_UNION;

//afn0E下行报文移动当前指针
void MoveNextAfn0Edwn( GB28_DATA_SHELL_BASE *pShBaseDwn, Fn_TYPE ft );
//afn0E上行报文移动当前指针
void MoveNextAfn0Eup( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft );
//处理AFN0E请求
void DealAfn0E( GB28_FULL_FRAME_AFN_BASE *pAfnBaseDwn );

//增加ERC
BOOL AddERC( GB28_DATA_SHELL_BASE *pShBaseUp, EVENT_TYPE et );
void MoveNextERC( GB28_DATA_SHELL_BASE *pShBaseUp, EVENT_TYPE et );
DWORD GetERCSize(  GB28_DATA_SHELL_BASE *pShBaseUp, EVENT_TYPE et, BYTE byMax );
DWORD GetAfn0EFnSize( GB28_DATA_SHELL_BASE *pShBaseUp, Fn_TYPE ft );

#endif//#if(MD_GB2008==YES)
#endif //_GB_2008_AFN_0E_H_

