 ///////////////////////////////////////////////////////////////
//	文 件 名 :mp.h
//	文件功能 :测量点相关结构信息
//	作    者 : jjy
//	创建时间 : 2009年3月25日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#ifndef __MP_H__
#define __MP_H__
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define MAX_DD_NUM		70							//最多电度个数	
#ifndef MAX_DIFF_NUM
#define MAX_DIFF_NUM	8
#endif
#define MAX_XL_NUM		20							//最多需量个数	
#define MAX_MIN_DD		16
#define MAX_TIME_NUM	10							//最多考核表抄表时间个数(8个正反有无功、一个其他电能、一个组合有功)
#define MAX_VIPDD_NUM	40							//重点用户表最多电度个数	
	
#define MAX_VIPTIME_NUM	(MAX_VIPDD_NUM/5)			//最多VIP抄表时间个数 
#define MAX_VIPXL_NUM	10							//重点用户表最多需量个数
#define  MAX_SIGDD_NUM  10

#define MAX_SINGTIME_NUM  MAX_SIGDD_NUM/5			//最多普通用户抄表时间个数 

#define MAX_PREPAID_NUM (24+8 )						//预付费+事件记录
//告警状态字位定义
#define ALMNO_METTIME	0							//0	电表时间错误
#define ALMNO_SY		1							//(1~3)	失压
#define ALMNO_DX		4							//(4~6)断相
#define ALMNO_ERRPHASE	8							//(8~9)		电压逆相序、电流逆相序	
#define ALMNO_METSTOP	10							//10		电表停走
#define ALMNO_IUNBAL	11							//11		电流不平衡
						
#define ALMNO_RPCLACK	12							//12--无功欠补偿
#define ALMNO_RPCOVER	13							//13--无功过补偿
	
#define ALMNO_GV		14							//(14~16)	过压
#define ALMNO_GL		17							//(17~19)	过流	
#define ALMNO_ERRPOLAR	20							//(20~22)	电流反极性
#define ALMNO_POVER		23							//23		负荷过载
#define ALMNO_IOERR		24							//24		零序电流偏大
#define ALMNO_ILOSE		26							//26		失流	
#define ALMNO_VUNBAL	29							//29		电压不平衡
#define ALMNO_METFLAY	30							//30		电能表飞走
#define ALMNO_METERR	31							//31		电能表超差
						
//告警状态扩展字位定义（不需要累计时间）
#define ALMNOEX_METREDUCE	0						//0~1	电表示度下降
#define ALMNOEX_METFLAY	2							//电表飞走反向
#define ALMNOEX_METDIFF	3							//3~4		差动 有功1 无功2
#define ALMNOEX2_XB		0							//0总 1~18 2~19	次谐波
#define ALMNOEX_METLOWV 5							//电能表电池欠压 

#define MAX_MIN_DD2		32
#define MAX_CLL_NUM		100

typedef struct _TXL2{//需量
	DWORD dwTime;
	DWORD dwValue;
}TXL2;

typedef struct _TMM2{//极值
    DWORD dwVal; 
	DWORD dwTime;	
}TMM2;
	
typedef struct _TMPCIXL2{
	DWORD CI[MAX_DD_NUM];							//0正有、5反有、10正无、15反无、20, 25, 30, 35 一~四象限  
	                                    			//40 A相正有、41 B相正有、42 C相正有 43 A相反有、44 B相反有、45 C相反有
	                                    			//46 A相正无、47 B相正无、48 C相正无 49 A相反无、50 B相反无、51 C相反无
	                                    			//52 铜损、53 铁损 55_59 组合有功，60~64-正向视在电能 65~69-反向向视在电能
	DWORD dwCIFreshTM[MAX_TIME_NUM];				//最后一次刷新的时间(相对于20001/1/的秒数)  40为界 40/5+(i-40)
	DWORD FlagCIValid[(MAX_DD_NUM+31)/32];							//电量有效标识
	DWORD FlagCIValidEx[2];							//电量有效标识(用于识别电量是电表冻结还是终端冻结)
	TXL2  XL[MAX_XL_NUM];							//正有、反有、正无、反无	
	DWORD dwXLFreshTM[MAX_XL_NUM/5];				//最后一次需量刷新的时间(相对于20001/1/的秒数) MAX_XL_NUM/5
	DWORD dwFlagXLValid;							//需量有效标识
}TMPCIXL2;

typedef struct _TMPYC2{//公变计量点遥测数据
	DWORD dwFreshTM;								//最后一次刷新的时间(相对于20001/1/的秒数)
	DWORD dwFlagValid;								//遥测数据有效标识
	long  YC[34];									//0~2A~C电压、3~5A~C电流、6~9总及A~C有、10~13无功率、14~17总及A~C功率因素、18零序电流、19~21A~C电压相位角、22~24A~C电流相位角、25~28视在功率、29-电网频率,30~33, 15分钟平均功率
	DWORD FlagXBValid[8];							//谐波数据有效标识	
	WORD  XB[12*18+6];								//A~C总谐波电压含有率、A~C总谐波电流含有率、A~C2次谐波电压、A~C2次谐波电流、A~C2次谐波电压含有率、A~C2次谐波电流含有率~19次
#if(MD_GB2008)
	long  TmpPBuf[4][15];							//15分钟平均功率计算用缓冲区
#elif(MD_CSG2015)
	//南网扩充
	DWORD AIEx[18];									//0~1,A相失压次数、时间,...,6~7A相失流次数、时间,...,12~13A相潮流反向次数、时间...16~17C相潮流反向次数、时间
	DWORD AIExValidFlag[3];	
#endif
}TMPYC2;

typedef struct _TMPAIDaySta{//公变计量点日冻结数据
	TMM2  MM[35];									//0-2最大电压、3-5最小电压、6-9最大电流、10-13最大功率、14-17最大需量、18~21最小有功功率
													//22~25最大无功功率、26~29最小无功功率、30~31最大最小功率因素、32~34电流谷值
	TMM2  MM_BP[6];									//0~1电流/电压不平衡度最大 2-3最大最小负载率  4~5电流、电压不平衡度95%概率值
	//0~3-断相次数、4~7断相累计时间(分)、8~11--最近一次断相起始时间(相对于2000年秒数),12~15--最近一次断相结束时间(相对于2000年秒数)
	//16-18失压累计时间、19-22失压累计电量	
	//23-25失流累计时间、26-29失压累计电量	
	//30+(0-3功率为零时间、4-5电压电流不平衡越限累计时间、6-7视在功率越上限上上限累计时间)
	//30+(8-10功率因素区段运行时间、11-25((电压越上上限*3、下下限*3、上限*3、下限*3、累计运行时间*3)))
	//30+(26-31(3*(电流越上上限、上限累计时间))、32零序电流越上限累计时间)
	//30+(33~38 A~C电压超上限次数,A~C越下限次数)
	//30+(39~41 平均电压,42~44计算平均电压的次数
	//30+(45-48失压总ABC次数49总累计时间50-53失流总ABC次数54失流总时间)
	DWORD  Other[85];
	DWORD  dwFlagOther[3];
	//支持国标规约谐波数据
	TMM2  XBMM[6*19];								//0~2谐波电流最大值,3~5电压含有率最大值（总、2次...）
	DWORD XBOther[6*19];							//0~2谐波电压含有率越限累计时间(总、2次... 单位:分钟);3*19~3*19+2谐波电流越限累计时间(总、2次... 单位:分钟)
}TMPAIDaySta;

typedef struct _TMPAIMonSta{//公变计量点月冻结数据
	TMM2  MM[35];									//0-2最大电压、3-5最小电压、6-9最大电流、10-13最大功率、14-17最大需量、18~21最小有功功率
													//22~25最大无功功率、26~29最小无功功率、30~31最大最小功率因素、32~34电流谷值
	TMM2  MM_BP[6];									//0~1电流/电压不平衡度最大 2-3最大最小负载率 4~5电流、电压不平衡度95%概率值 6~7电流/电压不平衡度最小
													//8~10 零序、正序、负序最大值、	11~13 零序、正序、负序最小值
	//0~3-断相次数、4~7断相累计时间(分)、8~11--最近一次断相起始时间(相对于2000年秒数),12~15--最近一次断相结束时间(相对于2000年秒数)
	//16-18失压累计时间、19-22失压累计电量	
	//23-25失流累计时间、26-29失压累计电量	
	//30+(0-3功率为零时间、4-5电压电流不平衡越限累计时间、6-7视在功率越上限上上限累计时间)
	//30+(8-10功率因素区段运行时间、11-25((电压越上上限*3、下下限*3、上限*3、下限*3、累计运行时间*3)))
	//30+(26-31(3*(电流越上上限、上限累计时间))、32零序电流越上限累计时间)
	//30+(33~38 A~C电压超上限次数,A~C越下限次数)
	//30+(39~41 平均电压,42~44计算平均电压的次数
	//30+(45-48失压总ABC次数49总累计时间50-53失流总ABC次数54失流总时间)
	DWORD Other[85];
	TMM2  XBMM[6*19];								//0~2谐波电流最大值,3~5电压含有率最大值（总、2次...）
	DWORD  dwFlagOther[3];
}TMPAIMonSta;

typedef struct{//公变计量点越限标识
//越限标志BIT0--总有功为0，BIT1~BIT3-A~C相有功功率为0
//BIT4~BIT6 电压越上限,BIT7~BIT9 电压越下限 BIT10~BIT12 ABC停电 BIT30-当前通信状态BIT31-上次通信状态
	DWORD	dwYXFlag;							
//标志位
	//BIT0--时钟超差,BIT1~BIT3--A~C失压 BIT4~BIT7--断相
	//BIT8~9电压逆相序、电流逆相序
	//BIT10--电表停走、BIT11--电流不平衡
	//BIT12--无功欠补偿、BIT13--无功过补偿
	//BIT14~BIT16过电压
	//BIT17~BIT19过电流
	//BIT20~BIT22反极性
	//BIT23~负荷过载、BIT24零序电流偏大、BIT25差动告警
	//BIT26~BIT28失流
	//BIT29--电压不平衡
	DWORD	dwAlmFlag;
	//BIT0 功率超额定 BIT1 超用户容量
	DWORD   dwAlmFlagEx;
	//BIT1~BIT3--A~C失压中间标志 BIT4~BIT7--断相中间标识
	//BIT8~9电压逆相序、电流逆相序中间标志
	//BIT10--电表停走中间标识、BIT11--电流不平衡中间标识
	//BIT12--无功欠补偿、BIT13--无功过补偿中间标识
	//BIT14~BIT16过电压
	//BIT17~BIT19过电流
	//BIT20~BIT22反极性
	//BIT23~负荷过载、BIT24零序电流偏大、BIT25差动告警
	//BIT26~BIT28失流
	//BIT29--电压不平衡
	//BIT30--电表飞走
	//BIT31--电表超差
	DWORD   dwAlmFlag2;	
	DWORD	AlmPara[32];
#define		PW_INDEX			0				//功率超定值
#define		OVERUSER_INDEX		1				//超用户容量
#define		XBOVERVTAG(x)		(1<<(2+x))
#define		XBOVERITAG(x)		(1<<(5+x))
#define		XBVOVELOD_INDEX(x)  (2+x)			//电压畸变
#define		XBIOVELOD_INDEX(x)  (5+x)			//电流畸变
	DWORD   AlmParaEx[16];	
	DWORD	dwAlmFlagEx2[6];  //0~2 abc电压，3~5 abc电流
}TMPStatus;

typedef struct _TMPData1{//公变计量点数据
	//须定时存到EEPROM中(无电池时)
	TMPAIDaySta	AIDaySta;
	TMPAIMonSta	AIMonSta;
	TMPStatus	MPStatus;
	//实时数据(重新上电时需检查是否存贮)
	TMPCIXL2 RCIXL;									//实时电量
	TMPCIXL2 DCIXL[2];								//日电量
	TMPCIXL2 MonCIXL;								//结算日电量
	//电表其他数据
	//0最近一次编程时间、1最近一次编程次数、2最近一次需量清零时间、3最近一次需量清零次数
	//4电表状态字、5电网状态字、6电表时间(相对于2000年的秒数)
	//7电池工作时间、8周休日状态字、9剩余电量、10~16新645规约电表状态字
	//17-电表清零时间(相对于2000年的秒数)，18-电表清零次数 19-电表事件清零时间(相对于2000年的秒数)，20-电表事件清零次数
	//21-电表最近校时时间(相对于2000年的秒数)，22-电表校时次数，23-电表校时前时间,24-时段表编程总次数，25-最近一次时段表编程时间
	//26~28 ABC过压总次数
	DWORD	MetData[32];	
	BYTE	ValidMetData[4];
	DWORD   OldSlDD[4];
	DWORD	OldSyDD[4];
	WORD	PaCount;								//日瞬时功率采集次数
	DWORD	dwPA[3];								//0-功率和 1-抄读次数 2-存储时间
	BYTE	abyCSGFlag[3];							//失压、失流、潮流反向
	//0~3-断相次数、4~7断相累计时间(分)、8~11--最近一次断相起始时间(相对于2000年秒数),12~15--最近一次断相结束时间(相对于2000年秒数)
	//16-18失压累计时间、19-22失压累计电量	
	//23-25失流累计时间、26-29失压累计电量	
	//30+(0-3功率为零时间、4-5电压电流不平衡越限累计时间、6-7视在功率越上限上上限累计时间)
	//30+(8-10功率因素区段运行时间、11-25((电压越上上限*3、下下限*3、上限*3、下限*3、累计运行时间*3)))
	//30+(26-31(3*(电流越上上限、上限累计时间))、32零序电流越上限累计时间)
	//30+(33~38 A~C电压超上限次数,A~C越下限次数)
	//30+(39~41 平均电压,42~44计算平均电压的次数
	//45-48失压总ABC次数49总累计时间50-53失流总ABC次数54失流总时间
	DWORD  Other[85];
	DWORD  dwFlagOther[3];
	BYTE   byXLclean;//自动清零为1,结算日清零为0；
}TMPData1;

typedef struct _TMetPara{
	//从表中获得的参数0自动抄表日、1~2当前电表常数、3~10时段参数、11~12起始电度,13自动抄表日2 14自动抄表日3 15~16电能表互感器变更
	DWORD	MPPara[17];	
	DWORD	dwValidFlag;
}TMetPara;

typedef struct _TMPData2{
	//在NvRAM中保存但丢失后不需恢复
	TMPYC2	AI;										//测量点实时遥测数据
	DWORD  dwLastOKTime;	
	DWORD  dwParaFlag;								//参数表识
	DWORD	dwOldMetErrDD;							//表记异常前电度
	DWORD	dwOldMetErrTime;						//表记异常前时间

	//停走判断
	BYTE	byInitStop;
	DWORD	dwFreshDDCount;							//电度刷新计数
	DWORD   dwStopCalDD;							//停走累计电量	
	DWORD	dwStopLastRunCount;
	DWORD	dwStopLastRunCount2;					//国网判断
	DWORD	dwStopCalTime;
	
	//国标电能量超差判断
	BYTE	byMetErrStep;				
	DWORD	dwOldDDFreshTime;						//电度刷新时间
	DWORD	dwYCFreshTime;							//功率刷新时间
	DWORD	dwYCSaveTime;							//功率存贮时间
	DWORD	dwMetErrWPtr;							//电能量超差写指针
	DWORD	dwLastCalDD;							//上次计算剩余电度(w.ms)
	DWORD   DD_Min2[MAX_MIN_DD];					//有功分钟累计电度0-正向
	DWORD	DDCal_Min2[MAX_MIN_DD];					//根据功率计算有功分钟累计电度0-正向
	//北京扩展	
	DWORD SyEx[2];									//0~1最近一次失压起始时间、最近一次失压结束时间
	DWORD DxEx[8];									//断相信息	
	DWORD DLCnt[4];									//0-总断流次数,1-A相断流次数,2-B相断流次数,3-C相断流次数
	DWORD MetInfo[6];								//0-电流互感器倍率 1-电压互感器倍率 3-失压总次数2-掉电总次数 4-全失压总次数 5-总累计时间

//0-尾盖打开次数,1-最近一次尾盖打开时间(相对于2000/1/1的秒数),2-尾盖打开结束时间
//3-开表盖次数,4-最近一次开表盖时间(相对于2000/1/1的秒数),5-开表盖结束时间
//6-磁场干扰次数,7-最近一次干扰时间(相对于2000/1/1的秒数),8-最近一次结束干扰时间
	DWORD WgEx[9]; 
	WORD  wWgExFlag;								
	WORD wRxNum;
}TMPData2;

typedef struct _TPrepaid{
	DWORD	dwPrepaid[MAX_PREPAID_NUM];				//0 状态、(上1次)跳闸 合闸发生时刻 上1次总购电数、(当前)剩余金额、上1次累计购电金额、(当前)透支金额
													//8 开盖次数 9最近一次开盖时间 10 时段编程次数 11最近一次时段编程时间 12 电池工作时间 13编程总次数
													//14最近一次编程发生时刻 15电表清零总次数 16最近一次清零发生时刻 17需量清零总次数 18最近一次清零发生时刻 
													//19事件清零总次数 20最近一次清零发生时刻 21 校时总次数 22 最近一次校时前时刻 23最近一次校时后时间
													//24最近一次开盖结束时间 25开端钮盒次数 26最近一次开端钮盒时间 27最近一次开端钮盒结束时间
													//28电表掉电次数 29最近一次掉电时间 30最近一次掉电结束时间

	DWORD	dwPrepaidFreshTime[8];					//0跳闸数据刷新时间、1剩余金额数据刷新时间、2最近一次开盖时间刷新时间 
													//3组合有功抄表时间(作废不用) 4最近一次时段编程时间刷新 5浪费不用 7 北京F27终端抄表时间
	DWORD	dwPrepaidValidFlag;	    					
}TPrepaid;

typedef struct  {
	DWORD	dwCIFreshTime[MAX_VIPTIME_NUM];			//0-当前正向有功电量刷新时间，1-反向有功，2-正向无功，3-正向无功，4~7 I-IV象限无功，8-剩余电量
	DWORD	dwValidFlag[2];							//数据有效标识
	DWORD	CI[MAX_VIPDD_NUM];						//0-当前正向有功电量，5-反向有功，10-正向无功，15-反向无功，20~39 I-IV象限无功

	DWORD	dwXLFreshTime[2];						//0-当前正向有功需量刷新时间，1-反向有功
	DWORD	dwXLValidFlag;							//数据有效标识
	TXL2	XL[MAX_VIPXL_NUM];						//0-当前正向有功需量，5-反向有功
}TVipMPCIXL2;

typedef struct{//重点用户表遥测数据
	DWORD dwFreshTM;								//最后一次刷新的时间(相对于20001/1/的秒数)
	DWORD dwFlagValid;								//遥测数据有效标识
	long  YC[29];									//0~2 A~C电压、3~5 A~C电流、6~9总及A~C有功率、10~13无功率、14~17总及A~C功率因素
													//18-0序电流,19~22视在功率 23~28 电流零序 正序 负序  电压零序 正序 负序
	DWORD dwFlagCIValid;							//电量有效标识
	DWORD CI[CI_NUM];								//0-当前正向有功电量总，1-反向有功总，2-正向无功总，3-反向无功总 4~7 I-IV象限无功总
}TVipMPYC2;

typedef struct _TMPVipMetData1{//重点用户表数据
	DWORD	dwMetTime;								
	WORD	awMetStatus[8];							//0、97电表状态字 1~7-07电表状态字 9~15变位)
	DWORD	OtherEx[5];								//最近一次编程时间 /2终端下发抄读电表时钟任务的终端时间 3终端接收到电表时钟的终端时间 4电表返回的电表时间
	WORD	wValidFlag;								//数据有效标识
	TVipMPCIXL2	RVipMPCIXL;							//当前电量 需量
	TVipMPCIXL2	DVipMPCIXL[2];						//上日冻结电量 需量
	TVipMPCIXL2	MonVipMPCIXL;						//表计月冻结
	TVipMPYC2 VipAI;								//遥测量
	//0~3-断相次数、4~7断相累计时间(分)、8~11--最近一次断相起始时间(相对于2000年秒数),12~15--最近一次断相结束时间(相对于2000年秒数) 29 北京F27终端抄表时间
	DWORD Other[30];
}TMPVipMetData1;

typedef struct _TMPVIPHData2{//重点用户表曲线
	DWORD dwFreshTM;								//最后一次刷新的时间(相对于20001/1/的秒数)
	DWORD dwFlagValid;								//遥测数据有效标识
	long  YC[23];									//0~2 A~C电压、3~5 A~C电流、6~9总及A~C有功率、10~13无功率、14~17总及A~C功率因素
													//18-0序电流,19~22视在功率 
	DWORD dwFlagCIValid;							//电量有效标识
	DWORD CI[8];									//0-当前正向有功电量总，1-反向有功总，2-正向无功总，3-反向无功总 4~7 I-IV象限无功总
}TMPVIPHData2;

typedef struct _TMPVIPHDMData2{//重点用户表日、月冻结
	DWORD dwFreshTM;								//最后一次刷新的时间(相对于20001/1/的秒数)
	DWORD adwFlagCIValid[2];						//电量有效标识
	DWORD CI[MAX_VIPDD_NUM];						//0-当前正向有功电量总，1-反向有功总，2-正向无功总，3-反向无功总 4~7 I-IV象限无功总
	TXL2  XL[MAX_VIPXL_NUM];	
	DWORD dwXLValidFlag;							//需量有效标识
}TMPVIPHDMData2;

#if(MAX_ZBMULTIMETER_NUM)
typedef struct{//重点用户曲线
	DWORD		dwSaveTime;							//存盘时间
	WORD		MPList[MAX_ZBMULTIMETER_NUM];
	TMPVIPHData2	MPHVipData2[MAX_ZBMULTIMETER_NUM];
}TMPVIPHData; 

typedef struct{//重点用户日月冻结数据
	DWORD		dwSaveTime;							//存盘时间
	WORD		MPList[MAX_ZBMULTIMETER_NUM];
	TMPVIPHDMData2	MPHVipData2[MAX_ZBMULTIMETER_NUM];
}TMPVIPHDMData; 
                
typedef struct{
	DWORD		dwSaveTime;							//存盘时间
	WORD		MPList[MAX_ZBMULTIMETER_NUM];
	TVipMPYC2	MPHVipData2[MAX_ZBMULTIMETER_NUM];
}TMPVIPHYCData; 
#endif

typedef struct{//低压单相、居民用户表
	DWORD	CI[MAX_SIGDD_NUM];						//0-正有功表码，5-反有功表码
	DWORD	dwFreshTime[MAX_SINGTIME_NUM];			//数据刷新时间
	DWORD	dwValidFlag;							//数据有效标识	
	DWORD	dwPrepaid[MAX_PREPAID_NUM];				//0 状态、(上1次)跳闸 合闸发生时刻 上1次总购电数、(当前)剩余金额、上1次累计购电金额、(当前)透支金额
													//8 开盖次数 9最近一次开盖时间 10 时段编程次数 11最近一次时段编程时间 12 电池工作时间 13编程总次数
													//14最近一次编程发生时刻 15电表清零总次数 16最近一次清零发生时刻 17需量清零总次数 18最近一次清零发生时刻 
													//19事件清零总次数 20最近一次清零发生时刻 21 校时总次数 22 最近一次校时前时刻 23最近一次校时后时间
													//24最近一次开盖结束时间 25开端钮盒次数 26最近一次开端钮盒时间 27最近一次开端钮盒结束时间
													//28电表掉电次数 29最近一次掉电发生时间 30最近一次掉电结束时间 31掉电总累计时间

	DWORD	dwPrepaidFreshTime[8];					//0跳闸数据刷新时间、1剩余金额数据刷新时间、2最近一次开盖时间刷新时间 
													//3组合有功抄表时间(作废不用) 4最近一次时段编程时间刷新 5浪费不用 7 北京F27终端抄表时间
	DWORD	dwPrepaidValidFlag;	    					
}TSingMPCI2;

typedef struct{//低压单相、居民用户表遥测数据
	DWORD dwFreshTM;								//最后一次刷新的时间(相对于20001/1/的秒数)
	DWORD dwFlagValid;								//遥测数据有效标识 16 组合标志
	long  YC[3];									//0电压、1电流、2总有功功率 
}TSingMPYC2;


typedef struct{//低压单相、居民用户表
	DWORD	dwMetTime;
	DWORD	dwdiffTime[3];							//0终端下发抄读电表时钟的终端时间 1终端接收到电表时钟的终端时间 2电表返回的电表时间
	WORD	awMetStatus[8];							//97电表状态字 07电表状态字(1-7)
	WORD	wValidFlag;								//数据有效标识
	TSingMPYC2  RSingMPAI;							//当前遥测数据
	TSingMPCI2	RSingMPCI;							//当前电能数据
	TSingMPCI2	DSingMPCI[2];						//上2次日冻结数据
	TSingMPCI2	MSingMPCI;							//上一结算日数据
}TMPSingData1;

typedef struct{
	DWORD		dwSaveTime;							//存盘时间
	TSingMPCI2	MPSingHData2[MAX_MP_NUM];
	WORD		aMetStatus[MAX_MP_NUM][7];			//电表状态字
	BYTE		abyValidFlag[MAX_MP_NUM];
}TSingMPHData;

//曲线数据(公变计量点)
typedef struct {
	DWORD dwSaveTime;								//存盘时间
	DWORD dwCIFreshTM;								//最后一次刷新的时间(相对于20001/1/的秒数)
	DWORD FlagCIValid[2];							//电量有效标识
	DWORD CI[CI_NUM];		
	DWORD dwAIFreshTM;								//最后一次刷新的时间(相对于20001/1/的秒数)
	DWORD dwFlagAIValid;							//遥测数据有效标识
	long YC1[YC1_NUM];								//0~2A~C电压、3~5A~C电流、6~9总及A~C功率因素、10零序电流、11~13A~C电压相位角、14~16A~C电流相位角,17频率
	long  YC[YC2_NUM];								//0~3总及A~C有、4~7无功率、8~11视在功率、12~15 15分钟平均功率
}TMPHData2;

//公变曲线数据
typedef struct{
	DWORD		dwSaveTime;							//存盘时间
	WORD		MPList[MAX_MULTIMETER_NUM];
	TMPHData2	MPHData2[MAX_MULTIMETER_NUM];
}TMPHData;

//公变日数据
typedef struct {//公变计量点日冻结数据
	TMPAIDaySta	AIDaySta;
	TMPCIXL2 DCIXL;
}TMPHDayData2;

typedef struct{
	DWORD		dwSaveTime;							//存盘时间
	WORD		MPList[MAX_MULTIMETER_NUM];
	TMPHDayData2	MPHDayData2[MAX_MULTIMETER_NUM];
}TMPHDayData;

//自动抄表日数据
typedef struct {//公变计量点
	TMPCIXL2 DCIXL;
}TMPHAutoDayData2;

typedef struct{
	DWORD	dwSaveTime;								//存盘时间
	WORD	MPList[MAX_MULTIMETER_NUM];
	TMPHAutoDayData2	MPHAutoDayData2[MAX_MULTIMETER_NUM];
}TMPHAutoDayData;

//月数据
typedef struct {//公变计量点
	TMPAIMonSta	AIMonSta;
	TMPCIXL2 MCIXL;
}TMPHMonData2;

typedef struct  {
	DWORD		dwSaveTime;
	WORD		MPList[MAX_MULTIMETER_NUM];
	TMPHMonData2	MPHMonData2[MAX_MULTIMETER_NUM];
}TMPHMonData;

typedef struct{//所有计量点共有越限标识
//越限标志BIT30-当前通信状态BIT31-上次通信状态
	DWORD	dwYXFlag;
	//BIT0--时钟超差,BIT1~BIT3--A~C失压 BIT4~BIT7--断相
	//BIT8~9电压逆相序、电流逆相序
	//BIT10--电表停走、BIT11--电流不平衡
	//BIT12--无功欠补偿、BIT13--无功过补偿
	//BIT14~BIT16过电压
	//BIT17~BIT19过电流
	//BIT20~BIT22反极性
	//BIT23~负荷过载、BIT24零序电流偏大、BIT25差动告警
	//BIT26~BIT28失流
	//BIT29--电压不平衡
	
	DWORD	dwAlmFlag;	
	BYTE	byAlmFlagEx;		
	DWORD	AlmPara[32];
#if(MUSER == MAR_AN_HUI)
	DWORD    byAHReportFlag[MAX_BUCAI_DAYS+1];		//已上报标志：BIT0~7代表任务1~8  0：未上报 1：已上报
#endif
}TMPStatusEx;

typedef struct _SYSLDXJL{
	DWORD dwSyStartTime[3];
	DWORD dwSyEndTime[3];
	DWORD dwSLStartTime[3];
	DWORD dwSLEndTime[3];
	DWORD dwDxStartTime[3];
	DWORD dwDxEndTime[3];
	DWORD dwEventCIAdd[3][3][4];//时间发生时，电量值：（失压、失流、断相）（A、B、C）（正有、反有、正无、反无）	
}TSySlDxTimeRecord;
typedef struct{
	//在NvRAM中保存但丢失后不需恢复
	BYTE  OldTxNum;								
	BYTE  TxNum;									//上次发送计数
	DWORD dwLastOKTime;
	TSySlDxTimeRecord timeRcord;
}TMPDataEx2;

#if(MUSER == MAR_AN_HUI)
typedef struct
{
	BYTE	byFlag;									//采集标志：BIT0-最近1次开箱记录 BIT1-开箱总次数 BIT2-最近10次开箱记录
	DWORD	dwNum;									//开箱总次数
	DWORD	dwSTime;								//最近1次开箱起始时间
	DWORD	dwETime;								//最近1次开箱结束时间
}TCLLData;
#endif

#if(MUSER==MAR_ZHE_JIANG)
#define	MP_REC_TOTAL	8							//电能表对时次数 F250

typedef struct _TMPTimeRec{
	DWORD	dwRecTime;								//记录生成时间
	WORD	wErrBefore;								//电能表对时前误差
	WORD	wErrAfter;								//电能表对时后误差
	BYTE	byTimeResult;							//电能表对时后的结果  0:失败;1:成功;2:未进行对时
}TMPTimeRec;
		
//浙江电表对时				
typedef	struct _TMPTimeTotal {		
	BYTE	bySetTimeCount;							//电能表对时次数
	TMPTimeRec	mpRecTotal[MP_REC_TOTAL];			//记录次数，规范要求<=31次
}TMPTimeTotal;
		
typedef struct _TMPTimeSum {				
	//记录对时记录的文件结构体		
	DWORD	dwImagicB;
	TMPTimeTotal	mpTimeTotal[MAX_MP_NUM+1]; 		//还要算上终端本身的
	DWORD			dwImagicE;
}TMPTimeSum;
#endif//..#if(MUSER==MAR_ZHE_JIANG)		

//南网电表飞走
#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
typedef struct _TCSGDDErr{
	DWORD	dwIncDD1;								//通过功率计算	
	DWORD	OldDD[2];
	DWORD	adwIncDD[2];							//通过正、反向电度相减
	BYTE	byFlag;									
}TCSGDDErr;		
#endif

typedef struct _TMPSData{ //测量点所有数据集合
	DWORD  dwImagicB;
	DWORD  dwPubMPLastSTM;							//最后一次曲线存盘的时间(相对于20001/1/的秒数)
	DWORD  dwPubMPLastDSTM;
	DWORD  dwPubMPLastMSTM;

	DWORD  dwVipMPLastSTM;							//最后一次曲线存盘的时间(相对于20001/1/的秒数)
	DWORD  dwVipMPLastDSTM;
	DWORD  dwVipMPLastMSTM;

	DWORD  dwSingMPLastDSTM;
	DWORD  dwSingMPLastMSTM;

	DWORD	dwMpLoadDataSTM;						//负荷记录存盘时间

	DWORD	dwLastTimeErrUp;
	BYTE	abyTimeErr[(MAX_MP_NUM+7)/8];
	BYTE	abyBatErr[(MAX_MP_NUM+7)/8];			//时钟电池异常
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
	BYTE	abyFlyErr[(MAX_MULTIMETER_NUM+7)/8];	//电能表飞走
#endif	
	BYTE	abCIDrop[(MAX_MULTIMETER_NUM+7)/8];								//示度下降
	BYTE	abySegBG[(MAX_MP_NUM+7)/8];				//时段参数变更
	BYTE	abyDDAlm[(MAX_MP_NUM+7)/8];				//剩余电费不足
	BYTE	abStopCnt[MAX_MP_NUM+1];			//电能表停走累加次数
	BYTE	abyStop[(MAX_MP_NUM+7)/8];				//电能表停走标识
	DWORD	adwCalDD[MAX_MP_NUM];					//累加电度
	DWORD	adwLastTime[MAX_MP_NUM];				//上次运算时间
	BYTE    abyWDDCount[MAX_MP_NUM];				//两次电度相等的更新次数
	BYTE    abyFDDCount[MAX_MP_NUM];				//两次反向电度的更新次数

	TMetPara MetPara[MAX_MP_NUM];					//电表参数
	TMPData1 mpData1[MAX_MULTIMETER_NUM];			//掉电时须将数据存到文件中、上电时需读出

#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
	TCSGDDErr CSGDDErr[MAX_MULTIMETER_NUM];
#endif
#if(MAX_ZBMULTIMETER_NUM)
	TMPVipMetData1 mpVipMetData1[MAX_ZBMULTIMETER_NUM];
#endif
	TMPSingData1 mpSingData1[MAX_MP_NUM];
	TMPStatusEx	mpStatusEx[MAX_MP_NUM];
	
	TMPData2 mpData2[MAX_MULTIMETER_NUM];			//将数据分配在NvRam中，上电不恢复
	TMPDataEx2	mpDataEx2[MAX_MP_NUM];

	//测量点控制
#if(MD_CSG2015)
	BYTE	CsgCtrlMins[MAX_MP_NUM];				//测量点控制有效时间
	BYTE	CsgCtrlType[MAX_MP_NUM];				//控制类型(BIT3~BIT0- 控制类型/(BIT7 为该控制有效，BIT6已下发控制命令  BIT5-已采集到状态字))
	DWORD	CtrlPass[MAX_MP_NUM];
	DWORD	OpCode[MAX_MP_NUM];
	BYTE	CallMeterSucc[3][100];						//抄表成功
	BYTE	CallMeterErr[3][100];					//前面为判断的天数,后为测量点标识
	DWORD	dwLastDays;	
#if(MD_CSG2015 && (MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204))
	DWORD	dwDiffDDInc[MAX_DIFF_NUM+1];
	DWORD	dwDiffOldDD[MAX_DIFF_NUM+1];
	DWORD	dwDifferTime[MAX_DIFF_NUM+1];				//计量差异累计时间
	BYTE	byDiffAlmFlag;							//计量差异标识
	BYTE	byDiffAlmCnt;							//计量差异统计次数
#endif
#endif
	DWORD	dwLastFreshTime;
//调试中	
	BYTE	abyBCAcess[(MAX_MP_NUM+7)/8];			//每轮补采路过标识（同一块表如果上轮路过标识已清，又收到接收请求时，则认为本轮已抄收结束）
	//补采标志:BIT0-最近1日,BIT61-最近62日... 0-不需要补采,1－需要补采
	DWORD	adwBCTime[MAX_DWONPORT_NUM];			//补采时间	(每日0点回归到最近一次日冻结时间)
	DWORD	adwLastBCTime[MAX_DWONPORT_NUM];		//最后一次补采时间	
	BYTE	abyBuCaiFlag[MAX_MP_NUM][(MAX_BUCAI_DAYS+7)/8];
	BYTE	abyRound[MAX_MP_NUM];					//当前抄读轮次
	BYTE	abySaveAcess[(MAX_MP_NUM+7)/8];			//本轮抄读有数据更新标识
	BYTE	byResetDayFrzCJ;						//重新补采标识

	BYTE	byTimeErrMPNum;							//时间错误测量点个数
	WORD	awTimeErr[MAX_SETTIME_ZBMETER_OF_DAY];		//对时前误差
	WORD	awMPTimeErr[MAX_SETTIME_ZBMETER_OF_DAY];	//需要对时的测量点
	
	BYTE	MPChange[128];							//测量点变更标识 zhj 2014.10.17	
	BYTE	byLastDay;								//上次抄表时间中具体的天数（用于统计抄表失败次数）
	BYTE	abyHour[20+MAX_MULTIMETER_NUM];			//曲线数据补采	

#if(MUSER == MAR_AN_HUI)
	TCLLData CLLData[MAX_CLL_NUM];					//采集器数据

#endif
	DWORD	dwImagicE;	
}TMPSData;

typedef struct tsgERD3_info{
	DWORD dwTStart;
	DWORD dwDDInc[4];				//电度增量
}TCSGERD3Info;

extern TMPSData *gMPSData;

void mpDataInit(void);
void mpInitData(WORD wMPNo,BYTE byType);
void mpDataNvRam2File(void);

void mpFreshDataDaemon(void);
void mpInitBCDays(WORD wMPNo,BYTE byDays);
BOOL IsAutoFrzTime(DWORD dwTimeMins);

void mpCSGWriteCtrlEvent(WORD wMPNo,BYTE byType);
void mpCSGWriteERD3(BYTE byType,WORD wMPNo,DWORD *pData);
void mpCSGWriteERD9CaliTime(WORD wMPNo,DWORD dwTime);
void mpCSGWriteERD2(BYTE byType,WORD wMPNo,DWORD dwData);
void mpCSGWriteERD1(void * pInfo);

void mpCSGWriteAlmARD1(WORD wMPNo,BYTE byAlmNo,BYTE byStatus);
void mpCSGWriteAlmARD2(WORD wMPNo,BYTE byAlmNo,DWORD dwTime,BYTE byStatus);

void mpCSGWriteAlmARD2EX(WORD wMPNo,BYTE byAlmNo,DWORD *pdwData,BYTE byStatus);

void mpCSGWriteAlmARD3(WORD wMPNo,BYTE byAlmNo,DWORD dwDDNo,DWORD dwNewDD);
void mpCSGWriteAlmARD3Ex(WORD wMPNo,BYTE byAlmNo,BYTE byStatus);
void mpCSGWriteAlmARD5(WORD wMPNo,BYTE byAlmNo,WORD *pwData);
void mpCSGWriteAlmARD6(WORD wMPNo,BYTE byAlmNo,DWORD *pdwData);
void mpCSGWriteAlmARD7(WORD wMPNo,BYTE byAlmNo);
void mpCSGWriteAlmARD10(WORD wMPNo,BYTE byAlmNo,DWORD dwData);
void mpCSGWriteAlmARD11(WORD wMPNo,BYTE byAlmNo,BYTE byStatus,BYTE byFlag,DWORD dwNum,DWORD *pData);
void mpCSGWriteAlmARD12(WORD wMPNo,BYTE byAlmNo);
void mpCSGWriteAlmARD21(WORD wMPNo,BYTE byAlmNo,const BYTE MPFlag[],BYTE bySize,BYTE byStatus);
void mpCSGTimeErrDaemon(WORD wMPNo,DWORD dwTime);
void mpCSGBatErrDaemon(WORD wMPNo,DWORD dwData);
void mpCSGPayAlmDaemon(WORD wMPNo,DWORD dwCI);

typedef struct  
{
	long	YC[5];														//0-A相电压、1-A相电流、2-总有功功率 3-总功率因数 4-当前有功需量
	BYTE	byYCFlag;													//BIT0-A相电压 BIT1-A相电流 BIT2-总有功功率 BIT3-总功率因数
	DWORD	CI[2];														//0-正向有功总电能，反向有功总电能	
	BYTE	byCIFlag;													//BIT0-正向有功总电能 BIT1-反向有功总电能
}TSingMpLoadDataUnit;

typedef struct  
{
	WORD wAddrEx;														//表计地址
	DWORD dwAddr;														//表计地址
	TSingMpLoadDataUnit SingMpLoadDataUnit[4];
}TSingMpLoadData;

typedef struct
{
	long  YC[20];														//0~2 A~C电压、3~5 A~C电流、6~9有功功率、10~13无功功率，14~17功率因数，18~19当前有功、无功需量
	DWORD dwYCFlag;														//遥测数据有效标识
	DWORD CI[8];														//0-正向有功总，1-反向有功总，2-正向无功总，3-反向无功总,4-7四象限无功总
	DWORD dwCIFlag;														//电量数据有效标识
}TMultMpLoadDataUnit;

typedef struct  
{
	WORD wAddrEx;														//表计地址
	DWORD dwAddr;														//表计地址
	TMultMpLoadDataUnit MultMpLoadDataUnit[4];
}TMultMpLoadData;

typedef struct  
{
	DWORD			dwImagicB;
	TSingMpLoadData SingMpLoadData[MAX_MP_NUM];
	TMultMpLoadData MultMpLoadData[MAX_ZBMULTIMETER_NUM];
	DWORD			dwImagicE;
}TMpLoadData;

typedef struct  
{
	DWORD dwFrzTime;													//冻结时标
	TSingMpLoadDataUnit SingMpLoadDataUnit[MAX_MP_NUM][4];
	WORD wMpList[MAX_ZBMULTIMETER_NUM];
	TMultMpLoadDataUnit MultMpLoadDataUnit[MAX_ZBMULTIMETER_NUM][4];
}THDMpLoadData;

TMpLoadData *pGetMpLoadData(void);
void SaveMpLoadData(void);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
