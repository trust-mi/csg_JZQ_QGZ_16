#ifndef __SDLT2007__
#define __SDLT2007__

//返回值
#define SDLT645_NO_BACK				0		//不返回信息
#define SDLT645_PRG_OK				1		//编程正常
#define SDLT645_OK					2		//正常应答

#define SDLT645_ERR_PRG_KEY			0x10000080		//编程按键没有按下
#define SDLT645_ERR_OVER_RATIO		0x10000040		//费率数超
#define SDLT645_ERR_OVER_SEG		0x10000020		//日时段数超
#define SDLT645_ERR_OVER_AREA		0x10000010		//年时区数超
#define SDLT645_ERR_EEPROM			0x10000008		//通讯速率更改错误
#define SDLT645_ERR_PASSWORD		0x10000004		//密码错
#define SDLT645_ERR_ID				0x10000002		//数据标识错
#define SDLT645_ERR_DATA			0x10000001		//非法数据


typedef struct{
	BYTE Sync1;
	BYTE MeterNo[6];
	BYTE Sync2;
	BYTE Control;
	BYTE Len;
}PACK TSDLT645Head;

typedef struct{
	BYTE Sync1;
	BYTE MeterNo[6];
	BYTE Sync2;
	BYTE Control;
	BYTE Len;
	BYTE IDLL;
	BYTE IDLH;
	BYTE IDHL;
	BYTE IDHH;
}PACK TSDLT645ExtHead;

#define MAX_RXDFM_SIZE	200
#define MAX_TXDFM_SIZE	200
#define MIN_RXDFM_SIZE	sizeof(TSDLT645Head)
#define SDLT645_SYNC	0x68
#define MAX_RECE_DATA	128

typedef struct{
	//接收的表号
	BYTE MeterNo[6];
	//控制字
	BYTE Control;
	//数据长度
	BYTE Len;
	//待发送的数据长度
	BYTE byTxLen;		

	//功能码，若为0，则没有ID号返回
	BYTE ID0;
	BYTE ID1;
	BYTE ID2;
	BYTE ID3;
	//密码级别
	BYTE PwdLevel;
	
	BYTE Temp;
	
	//数据
	BYTE Buf[256];
}TSDLT645;

static BOOL Init(void);
static DWORD SearchOneFrame(HPARA hBuf,DWORD dwLen);
static void RxMonitor(void);


static void ReviseTime0X08(BYTE * pData);//广播校时电表不应答;
static DWORD ChangePassword0X0F(BYTE *RData);
static DWORD ReadPrecisionCorrect0x11(BYTE * pData);
static DWORD ClearEnergy0X16(BYTE * pData);
static DWORD WriteMeter(BYTE * pData);
static DWORD WriteExtE3( BYTE * pData );
static BYTE GetSysVersion(BYTE * pBuf);
static DWORD DealPhaseEnergy(TSDLT645 * p);
static DWORD ReadExtE6(void);
static DWORD ReadExtE3(void);
static DWORD ReadExtE0(void);
static DWORD DealC8(DWORD Type, BYTE * pData);
static DWORD ReadMeter(BYTE * pData);
static BYTE JudgePassword(BYTE * pData);
static void TxData(BYTE Control, BYTE Len);
static void ReadMetID(BYTE byNo,BYTE *pBuf);
static BOOL meterNoIsOK(BYTE *pBuf);
extern BOOL ReadSyEvent( BYTE byPhase, DWORD dwFlag, DWORD *rpdwVal );
extern BOOL ReadSlEvent( BYTE byPhase, DWORD dwFlag, DWORD *rpdwVal );
#endif
