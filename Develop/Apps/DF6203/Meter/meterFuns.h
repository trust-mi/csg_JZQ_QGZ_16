#ifndef __METERFUNS_H__
#define __METERFUNS_H__

#define	P_ACTIVE	1		//正向有功
#define	N_ACTIVE	2		//反向有功
#define	P_RACTIVE	3		//正向无功
#define	N_RACTIVE	4		//反向无功
#define	RACTIVE1	5		//1象限无功
#define	RACTIVE2	6		//2象限无功
#define	RACTIVE3	7		//3象限无功
#define	RACTIVE4	8		//4象限无功
#define APPARENT	9		//视在电能

//向FRAM中一次最大写入字节数
#define MAX_WRITE_FRAM_SIZE		80

//结构
typedef struct{
	//实际地址
	DWORD Addr;
	//大小
	DWORD Size;
	//影子1
	BYTE Buf[MAX_WRITE_FRAM_SIZE];
	//校验
	DWORD CheckSum;
}TFRamShadow;

typedef struct{
	//正向有功、反向有功、正向无功、反向无功、四象限无功
	DWORD Data[8];
	DWORD CheckSum;
}TDDDBase;

//最大需量、最大需量发生时间存储结构
typedef struct{
	DWORD Data[16];
	DWORD CheckSum;
}TXLDBase;

typedef struct{
	DWORD	dwImagicB;
	TFRamShadow	FRamShadow;
	WORD	MonthBase[2];
	TDDDBase RemainDBase[MAX_ENERGY_PHASE];			//余数
	TDDDBase EnergyAccu[MAX_ENERGY_PHASE][MAX_RATIO+1];	//总电能
	TDDDBase HisEnergyAccu[MAX_MONTH][MAX_ENERGY_PHASE][MAX_RATIO+1];//历史月电能

	TXLDBase XL[MAX_RATIO+1];						//当前需量
	TXLDBase HisXL[MAX_MONTH][MAX_RATIO+1];			//历史月需量

	TMeterEvent	MeterEvent;
	DWORD	dwMeterEventStatus;
	WORD	EventCount[32];
	DWORD	dwImagicE;
}TMeterData;

void energyDaemon2(void);
void demandDaemon2(void);
void demandInit(void);
void EnergySwapMon(DWORD MonPoint);
void MaxDemandSwapMon(DWORD MonPoint);
BOOL ClearDBase(DWORD Addr, DWORD Size);
BOOL ClearAllDBase(DWORD BeginAddr, DWORD DBaseSize, BYTE PhaseNum);
DWORD GetRatioNow(void);
void CheckTimeTable(void);
DWORD GetSwapMonFlag(DWORD Addr);
BOOL SetSwapFlag(DWORD Addr, DWORD Flag);
BOOL safeEEPRomWrite(WORD wAddr, WORD wLen, void * pBuf);
BOOL safeEEPRomRead(WORD wAddr, WORD wLen, void * pBuf);
BOOL CheckData(BYTE *pBuf,WORD wLen);
void MakeCrcCheck(BYTE *pBuf,WORD wLen,BYTE *pOutBuf);

BYTE ReadMetPara(BYTE byNo);
DWORD Abs(long Value);
BOOL ClearEnergy(void);
void WritePara2(WORD wOffset,void *pBuf,WORD wLen);
BOOL DbReadEnergyBCD(WORD Type, WORD Ratio, WORD Mon, BYTE * Energy);
BOOL DbReadDemandBCD(WORD Type, WORD Ratio, WORD Mon, BYTE * Demand);
BOOL DbReadTDemandBCD(WORD Type, WORD Ratio, WORD Mon, BYTE * TDemand);
void meterParaSave(void);
void SaveMeterData(void);
void FreshJCData(WORD wMPNo);
#endif
