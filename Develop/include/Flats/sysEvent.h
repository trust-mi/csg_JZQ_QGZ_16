#ifndef _SYSEVENT_H_
#define _SYSEVENT_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
#define MAX_ERD1_BUF_SIZE			512
//国标规约告警
typedef struct _TGBEvent2{
	BYTE	byERC;
	BYTE	byLen;
	BYTE	Buf[98];
}TGBEvent2;

typedef struct _TGBEvent{
	DWORD	dwImagicB;
	//一般事件
	TGBEvent2 SlaveEvent[256];		
	BYTE	bySlaveRPtr;
	BYTE	bySlaveWPtr;
	//重要事件
	TGBEvent2 MainEvent[256];		
	BYTE	byMainRPtr;
	BYTE	byMainWPtr;

	DWORD	dwImagicE;
}TGBEvent;

//南网规约告警
typedef struct _TCsgArd1{
	BYTE	byReserve;			//保留状态	
}TCsgArd1;

typedef struct _TCsgArd2{
	DWORD	DD[4];				//总电度
	long	YC[18];				//18个遥测数据	
}TCsgArd2;

typedef struct _TCsgArd3{
	DWORD	DDbef[4];			//总电度
	long	YCbef[18];			//18个遥测数据	
	DWORD	DDaft[4];			//总电度
	long	YCaft[18];			//18个遥测数据	
}TCsgArd3;

typedef struct _TCsgArd4{
	DWORD	DD[4];				//总电度
	DWORD	dwLeftDD;
}TCsgArd4;

typedef struct _TCsgArd5{
	DWORD	DD[4];				//总电度
	WORD	PTbef;				//发生前PT	
	WORD	CTbef;				
	
	WORD	PTaft;				//发生后PT		
	WORD	CTaft;				
}TCsgArd5;

typedef struct _TCsgArd6{
	DWORD	DD[4];				//总电度
	DWORD	AConstbef;			//电表常数	
	DWORD	RConstbef;				
	
	DWORD	AConstaft;			//电表常数	
	DWORD	RConstaft;				
}TCsgArd6;

typedef struct _TCsgArd7{
	DWORD	DD[4];				//总电度
	TXL2	XL[4];				//需量
}TCsgArd7;

typedef struct _TCsgArd8{
	WORD	oldStatus[7];		//老的状态字
	WORD	newStatus[7];		//新的状态字
}TCsgArd8;

typedef struct _TCsgArd9{
	DWORD	dwOldYX;			//老的遥信状态
	DWORD	dwNewStatus;		//新的遥信状态
}TCsgArd9;

typedef struct _TCsgArd10{
	DWORD	dwMonFlow;			//月流量
}TCsgArd10;

typedef struct _TCsgArd11{
	DWORD	dwNum;
	DWORD	DDbef[6];				//电量
	DWORD	DDaft[6];				//电量
}TCsgArd11;

typedef struct _TCsgArd12{
	WORD	wStatus;			//电表运行状态字	
}TCsgArd12;

typedef struct _TCsgArd13{
	DWORD	dwMetTime;			//电表时间
	DWORD	dwSysTime;			//终端时间
}TCsgArd13;

typedef struct _TCsgArd14{
	DWORD	VXB[3];				//A~C电压总谐波含有量
	DWORD	IXB[3];				//A~C电流总谐波含有量
	DWORD	Vbias[3];			//A~C电压偏差最大值
	WORD	Freqbias;
	WORD	wUnbal_Vmax;		
	WORD	Flicker[2];			//长闪、短闪最大值

	WORD	wVdistortion;		//电压总畸变最大值
}TCsgArd14;

typedef struct _TCsgArd15{
	WORD	Num[3];				//次数
	DWORD	staTime[3];			//累积时间 
}TCsgArd15;

typedef TCsgArd15 TCsgArd16;

typedef TCsgArd15 TCsgArd17;

typedef struct _TCsgArd18{
	DWORD	dwNum;				//次数
}TCsgArd18;

typedef struct _TCsgArd19{
	DWORD	DD[4];				//总电度 
}TCsgArd19;

typedef struct _TCsgArd20{
	WORD	wMs;				//毫秒 
	BYTE	byFlickType;		//闪变类型 
	WORD	wSustainTime;		//持续时间
	DWORD	dwVolt;				//电压极值
}TCsgArd20;

typedef struct _TCsgArd21{
	WORD	wStartNo;			//起始序号
	BYTE	MPFlag[100];		//测量点标识
}TCsgArd21;

typedef struct _TSMeter{
	BYTE	Addr[6];			//电表地址
	BYTE	byPhase;			//相序
	BYTE	byProtocol;			//协议
}TSMeter;

typedef struct _TCsgArd22{		
	BYTE	byNum;				//未知电表块数
	TSMeter	SMeter[MAX_UNKNOWNMET];
}TCsgArd22;

typedef struct _TCsgArd23{
	DWORD	dwCur1;
	DWORD	dwCur2;
	WORD	wCurCmp;
	WORD	wSCmp;	
	BYTE	byType;				//当前相位
}TCsgArd23;

typedef struct _TSZone{
	WORD	wZoneMPNo;			//第N块跨台区测量点号
	BYTE	MaterAddr[6];		//电表地址
	BYTE	DcuAddr[6];			//电表所属集中器地址
	BYTE	byTime[6];			//发生时间
}TZone;

typedef struct _TCsgArd99       {
	BYTE	byNum;				//跨台区电表块数
	TZone	Zone[MAX_OVERPLATNUM];
}TCsgArd99;

//告警数据
typedef union _UCsgAlm{
	TCsgArd1	Ard1;
	TCsgArd2	Ard2;
	TCsgArd3	Ard3;
	TCsgArd4	Ard4;
	TCsgArd5	Ard5;
	TCsgArd6	Ard6;
	TCsgArd7	Ard7;
	TCsgArd8	Ard8;
	TCsgArd9	Ard9;
	TCsgArd10	Ard10;
	TCsgArd11	Ard11;
	TCsgArd12	Ard12;
	TCsgArd13	Ard13;
	TCsgArd14	Ard14;
	TCsgArd15	Ard15;
	TCsgArd16	Ard16;
	TCsgArd17	Ard17;
	TCsgArd18	Ard18;
	TCsgArd19	Ard19;
	TCsgArd20	Ard20;
	TCsgArd21	Ard21;
	TCsgArd22	Ard22;
	TCsgArd23	Ard23;
	TCsgArd99	Ard99;
}UCsgAlm2;

typedef struct _TCsgAlm{
	BYTE		byType;
	BYTE		byStatus;			//告警状态	
	WORD		wMPNo;			
	DWORD		dwTime;				//告警发生时间(相对于2000年的秒数)
	BYTE		byAlmNo;			//告警号
	UCsgAlm2	Ard;
}TCsgAlm;

typedef struct _LastProgInfo{
	BYTE byIndex;					//编程DI下标
	BYTE byLastIndex;				//上次发送的编程DI
	BYTE byJuge;					//判断次数用于不回时控制重发
	BYTE byCurSize;					//当前BUF大小
	BYTE byDICount;					//编程标志个数
	WORD wMPNo;						//当前测量点号
	DWORD dwTime;					//发生时间
	DWORD DISets[10];				//各个DI
	BYTE buf[MAX_ERD1_BUF_SIZE];	//用于盛放DI及其内容
}TLastProgInfo;

//南网事件接口
typedef struct _TCsgERD1{
	BYTE		byComType;			//信道类型
	BYTE		byDINum;
	BYTE		byBufLen;
	DWORD		dwTime;
	DWORD		dwDI[10];			//用于显示
	BYTE		Buf[MAX_ERD1_BUF_SIZE];
}TCsgERD1;

typedef struct _TCsgERD2{
	DWORD		dwTime;
}TCsgERD2;

typedef struct _TCsgERD3{
	DWORD		dwSTime;
	DWORD		dwETime;
	DWORD		DD[4];
}TCsgERD3;

typedef struct _TCsgERD4{
	DWORD		dwStopTime;
	DWORD		dwUpTime;
}TCsgERD4;

typedef struct _TCsgERD5{
	DWORD		dwSTime;
	DWORD		dwETime;
	DWORD		YC[8];
}TCsgERD5;

typedef struct _TCsgERD6{
	DWORD		dwTime;				//控制时间
	BYTE		byCtrlType;			//控制类型
	DWORD		DD[2];
}TCsgERD6;

typedef struct _TCsgERD7{
	DWORD		dwTime;
	BYTE		szPswd[6];			//密码
	BYTE		byMAddr;			//启动站地址
}TCsgERD7;

typedef struct _TCsgERD8{
	DWORD		dwTime;
	BYTE		byDINum;
	DWORD		DI[32];	
}TCsgERD8;

typedef struct _TCsgERD9{
	DWORD		dwTime;
	DWORD		DD[2];
}TCsgERD9;

typedef union _UCsgEvent2{
	TCsgERD1	ERD1;
	TCsgERD2	ERD2;
	TCsgERD3	ERD3;
	TCsgERD4	ERD4;
	TCsgERD5	ERD5;
	TCsgERD6	ERD6;
	TCsgERD7	ERD7;
	TCsgERD8	ERD8;
	TCsgERD9	ERD9;	
}UCsgEvent2;

typedef struct _TCsgEvent{
	WORD		wMPNo;	
	BYTE		byType;
	DWORD		dwTime;
	UCsgEvent2	ERD;
}TCsgEvent;

void InitAlm(void);
void almSave(void);
//国标规约接口
BOOL eventIsNeedRec(BYTE byEventNo);
WORD GetEventNum(BYTE byType);
BYTE GetEventEC(BYTE byType);
BOOL ReadEvent(BYTE byType, TGBEvent2 *pEvent, BYTE *byRPtr);
BOOL ReadHisEvent(BYTE byType,BYTE byRPtr,TGBEvent2 *pEvent);
void ReadLastEventInfo(BYTE byType,BYTE byNo,BYTE *pbyERC,TTime *pTime);
void ReadLastEvent(BYTE *pbyERC,TTime *pTime);
void ReadEventRecInfo(BYTE *pBuf);
void WriteEvent(WORD wEventNo,DWORD dwFlag,DWORD *pData,BYTE byDataCnt);
#if FUNC_POWERDWNCHK//zdzh
BOOL ReadGivenEvent(BYTE byERCNo,BYTE byIndex,TGBEvent2 *pEvent);
void ReadEventCount(DWORD *dwErcFlag,BYTE *pData);
BOOL ReadSpecialEveCnt(BYTE byERCNo,BYTE *byCnt);
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
