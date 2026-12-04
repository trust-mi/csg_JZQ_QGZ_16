 #ifndef __METER_EVENT
#define __METER_EVENT

//A相电压缺相
#define V_A_LOST				0
//B相电压缺相
#define V_B_LOST				1
//C相电压缺相
#define V_C_LOST				2
//A相失流
#define I_A_LOST				3
//B相失流
#define I_B_LOST				4
//C相失流
#define I_C_LOST				5

typedef struct _TSySlEvent2{
	DWORD dwTime;					//相对于2000年的秒数
	DWORD SyDD[4];					//电度
	BYTE byFlag;					//发生(0x18)/结束(0x81)标志
	BYTE byPhase;					//失压/失流相位BI0，BI1，BIT2代表A,B,C相 0 - 正常 1-异常
	BYTE Valid[2];					//有效标识
}TSySlEvent2;

//0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正  5--开电表上盖记录   6--开电表尾盖记录
#define MAX_PRG_KIND			6
#define MAX_SAVE_PRG_TIME		11//6

typedef struct{
	DWORD dwTime;		//相对于2000年的秒数
	DWORD SyDD[4];		//电度
	BYTE byFlag;		//发生(0x18)/结束(0x81)标志
	BYTE byPhase;		//失压相位BI0，BI1，BIT2代表A,B,C相 0 - 正常 1-失压
	BYTE Valid[2];		//有效标识
}TSyEvent2;

typedef struct{
	DWORD dwTime;		//相对于2000年的秒数
	DWORD SlDD[4];		//电度
	BYTE byFlag;		//发生(0x18)/结束(0x81)标志
	BYTE byPhase;		//失流相位BI0，BI1，BIT2代表A,B,C相 0 - 正常 1-失压
	BYTE Valid[2];		//有效标识
}TSlEvent2;

//是否选择记录失压、失流
typedef struct{
	//事件存储区
	TSyEvent2	SyEvent[10];
	TSlEvent2	SlEvent[10];
}TSySlEvent;

//编程信息
typedef struct{
	//编程次数
	WORD PrgCount;

	//编程时间，次数（0为最新），类型：年：月：日：时：分，BCD，（5、4、3、2、1、0）
	BYTE LastPrgTime[MAX_SAVE_PRG_TIME][6];//DWORD
}TPrgMsg;

typedef struct{
	//其它事件记录

	//电池工作时间，单位：分
	DWORD BatteryTime;
}TOtherEvent;

typedef struct{
	//失压次数（总、A、B、C）
	DWORD SyNum[4];
	//总开始、A开始、B开始、C开始，总结束、A结束、B结束、C结束
	DWORD SyTime[2][4];	//相对于2000年的秒数

	//失流次数（总、A、B、C）
	DWORD SlNum[4];
	//总开始、A开始、B开始、C开始，总结束、A结束、B结束、C结束
	DWORD SlTime[2][4];	//相对于2000年的秒数
	
	DWORD SySlLJTime[8];	//0-3 总、abc失压累计时间  4-7总、abc失流累计时间（秒）
//	DWORD SlLJTime[4];	// （秒）

}TStdSySl;

//事件存储
typedef struct{
	DWORD	dwCrc;
	//编程信息记录 0--编程记录 1--清需量 2--广播校时 3--清电能 4--精度修正 
	TPrgMsg PrgMsg[MAX_PRG_KIND];
	//其他事件记录
	TOtherEvent OtherEvent;
	//失压失流记录,两个结构必须放在一起，这样清失压只用一次
	TStdSySl StdSySl;
	TSySlEvent SySlEvent;
}TMeterEvent;
//事件空间大小
#define EVENT_SIZE						( sizeof(TMeterEvent) )

void eepromEventWrite(DWORD dwAddr,void *pBuf,DWORD dwSize);
void JudgeSySl(void);

#endif
