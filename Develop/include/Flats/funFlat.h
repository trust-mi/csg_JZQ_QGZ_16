#ifndef _FUNFLAT_H_
#define _FUNFLAT_H_
#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#if(MOS_MSVC)
#pragma pack(1)
#endif

typedef struct TRomInfo
{
 WORD  wRsv; //原信息
 WORD  wSysType;
 DWORD dwTime;
 DWORD dwSize;
 DWORD dwChk1;
 DWORD dwChk2;
}PACK TRomInfo;

#if(MOS_MSVC)
#pragma pack()
#endif

typedef struct
{
char   *ipszFileName; //参数文件名
FB_HHH ifDataRead; //数据处理函数
HPARA  ihPara; //上层结构指针
}TParaRead;

typedef struct
{
char   *ipszFileName; //参数文件名
FB_HHH ifDataWrite; //数据处理函数
HPARA  ihPara; //上层结构指针
FB_HH  ifGetInfo;//获得参数属性
}TParaWrite;

HPARA AR_Open(char *szFileName);
void AR_Close(HPARA hAR);
BOOL AR_Read(HPARA hAR,void *pvBuf,DWORD dwLen);

void AR_Skip(HPARA hAR,DWORD dwLen);

//读BYTE
BYTE AR_RB(HPARA hAR);
void AR_WB(HPARA hAR,BYTE byData);

//读WORD
WORD AR_RW(HPARA hAR);
void AR_WW(HPARA hAR, WORD wData);

//读DWORD
DWORD AR_RDW(HPARA hAR);
void AR_WDW(HPARA hAR, DWORD dwData);

BOOL ParaRead(TParaRead *pPR);
BOOL ParaWrite(TParaWrite *pPW);

DWORD AR_GetOffset(HPARA hAR);


//写一段数据
BOOL AR_Write(HPARA hAR,void *pvBuf,DWORD dwLen);
//写BYTE
void AR_WB(HPARA hAR, BYTE byData);
//写WORD
void AR_WW(HPARA hAR, WORD wData);
//写DWORD
void AR_WDW(HPARA hAR, DWORD dwData);


void SetRstCnt(DWORD dwCnt);
DWORD GetRstCnt(void);
void IncRstCnt(void);



//初始化监视信息
void InitWatch(void);

//监视指定端口下指定规约的报文
void SetWatch(DWORD dwPortID,DWORD dwAddr,WORD wExAddr,BYTE byFlag);

//wDriverID=0xffff为监视该端口下的所有报文
BOOL IsInWatching(HPARA hPort);

//将收到的数据送入监视缓冲区
void WriteRxWatch(BYTE *pBuf,DWORD dwLen,char *pStr);

//将待发送的数据送入监视缓冲区
void WriteTxWatch(BYTE *pBuf,DWORD dwLen,char *pStr);

void WriteString(char *string);

//从监视缓冲区取出数据
DWORD ReadWatch(BYTE *pBuf,DWORD dwLen);

//解除监视
void CancelWatch(void);

BOOL UpdateRom(void);

//检查指针
#define CHECKPTR( ptr, Ret )	\
	if( ptr == NULLP )			\
	{							\
		return Ret;				\
	}
#define CHECKPTR0( ptr )		\
	if( ptr == NULLP )			\
	{							\
		return;					\
	}
//检查大小
#define COMPARECHK( MIN, MAX )	\
	if( MIN > MAX )				\
	{							\
		MIN = MAX;				\
	}
#define COMPARECHK0( a, b )		\
	if( a == 0 )				\
	{							\
		a = b;					\
	}
#define DEFAULT_VALUE(a,b)		COMPARECHK0( a, b )	
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
