#ifndef _USERFUN_H_
#define _USERFUN_H_

#ifdef __cplusplus
	#if __cplusplus
	extern "C" {
	#endif
#endif

//Bcd转换为Bin
BYTE  Bcd2Bin(BYTE byIn);
WORD  WBcd2Bin(WORD wIn);
DWORD DWBcd2Bin(DWORD dwIn);

//Bin转换为Bcd
BYTE  Bin2Bcd(BYTE byIn);
WORD  WBin2Bcd(WORD wIn);
DWORD DWBin2Bcd(DWORD dwIn);
int a2i(char *p,int MaxLen);
int DF_sprintf(char *buf, char *format, ...);

char  *strcpy(char *s1, const char *s2);
char  *strcat(char *s1, const char *s2);
size_t strlen(const char *s);
int    strcmp(const char *s1, const char *s2);
char * strstr(const char *, const char *);
void MySleep(DWORD dwMSecond);

/*系统自带常用函数，在此引用*/
void  *memcpy(void *s1, const void *s2, size_t n);
void  *memset(void *s, int c, size_t n);
int	memcmp(const void *, const void *, size_t);

//内存相关
///////////////////////////////////////////////////////////////
//	函 数 名 : *MemAlloc
//	函数功能 : 普通内存分配
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : DWORD dwMemSize, 内存块大小
//				DWORD dwRamID ，内存块ID，用于错误时查错
///////////////////////////////////////////////////////////////
void *MemAlloc(DWORD dwMemSize,DWORD dwRamID);

///////////////////////////////////////////////////////////////
//	函 数 名 : *NvAlloc
//	函数功能 : 不掉电内存分配
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : DWORD dwMemSize, 内存块大小
//				DWORD dwRamID ，内存块ID，用于错误时查错
///////////////////////////////////////////////////////////////
void *NvAlloc (DWORD dwMemSize,DWORD dwRamID);

///////////////////////////////////////////////////////////////
//	函 数 名 : MemFree
//	函数功能 : 内存释放
//	处理过程 : 
//	备    注 : 无论MemAlloc与NvAlloc分配的内存都用该函数释放
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : void *ppMem
///////////////////////////////////////////////////////////////
void MemFree(void *ppMem);

///////////////////////////////////////////////////////////////
//	函 数 名 : MemChecker
//	函数功能 : 内存冲突检测函数
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD 0：内存无冲突
//	参数说明 : void
///////////////////////////////////////////////////////////////
DWORD MemChecker(void);
BOOL MemDBG(char *,int);

//#define DBG() MemDBG((char*)__FILE__,(int)__LINE__)

///////////////////////////////////////////////////////////////
//	函 数 名 : SearchHead1
//	函数功能 : 查找符合条件的报文头函数1
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD 应扔掉的字节个数
//	参数说明 : HPARA hBuf,报文缓冲区指针
//				 DWORD dwLen,当前报文长度
//				DWORD dwOffset1, 偏移量1
//				BYTE Key1  关键字节1
///////////////////////////////////////////////////////////////
DWORD SearchHead1(HPARA hBuf, DWORD dwLen,DWORD dwOffset1,BYTE Key1);
///////////////////////////////////////////////////////////////
//	函 数 名 : SearchHead1
//	函数功能 : 查找符合条件的报文头函数1
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : DWORD 应扔掉的字节个数
//	参数说明 : HPARA hBuf,报文缓冲区指针
//				 DWORD dwLen,当前报文长度
//				DWORD dwOffset1, 偏移量1
//				BYTE Key1  关键字节1
//				DWORD dwOffset2, 偏移量2
//				BYTE Key2  关键字节2
///////////////////////////////////////////////////////////////
DWORD SearchHead2(HPARA hBuf, DWORD dwLen,DWORD dwOffset1,BYTE Key1,DWORD dwOffset2,BYTE Key2);

//在pBuf的DotNo处设置标记点
void SetDot  (BYTE *pBuf,  DWORD DotNo,DWORD dwMax);
//在pBuf的DotNo处清除标记点
void ClearDot(BYTE *pBuf,DWORD DotNo,DWORD dwMax);
//获取pBuf的DotNo处标记点
BYTE GetDot  (BYTE *pBuf, DWORD DotNo,DWORD dwMax);
//常用格式转换
BYTE Bcd2Dec(BYTE byBcd); //BCD码转10进制码
BYTE Dec2Bcd(BYTE byDec);//10进制码转BCD码

//常用校验码算法
BYTE  CheckSum(HPARA pvBuf,DWORD dwLen); //累加和计算
BYTE BCC(BYTE *pBuf,DWORD dwLen);//BCC校验码算法
BYTE Crc8(BYTE crc, void *pvBuf,DWORD dwCnt);//Crc8校验码算法
WORD Crc16(WORD crc,void *pvBuf,DWORD dwCnt);//Crc16校验码算法
WORD ModBusCRC16(BYTE * pBuf,BYTE byLen);


///////////////////////////////////////////////////////////////
//	函 数 名 : GethApp
//	函数功能 : 获取当前应用程序的句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : HPARA 规约句柄
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GethApp(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : SethApp
//	函数功能 : 存当前应用句柄
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : HPARA hApp 当前应用名柄
///////////////////////////////////////////////////////////////
void SethApp(HPARA hApp);

///////////////////////////////////////////////////////////////
//	函 数 名 : SystemReset
//	函数功能 : 系统复位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : char *Msg，复位原因
///////////////////////////////////////////////////////////////
void SystemReset(char *Msg);

void InitTrace(void);
///////////////////////////////////////////////////////////////
//	函 数 名 : Trace
//	函数功能 : 输出调试信息
//	处理过程 : 
//	备    注 : 用于各种查错
//	作    者 : 吴成谱
//	时    间 : 2005年4月8日
//	返 回 值 : void
//	参数说明 : char *szLogInfo,
//				...
///////////////////////////////////////////////////////////////
void Trace(char *szLogInfo,...);//普通记录信息
void FrameTrace(BYTE byMode, BYTE *pBuf,DWORD dwLen);//记录当前报文的记录信息
void FrameUpTrace(BYTE byMode, BYTE *pBuf,DWORD dwLen);
void FrameTraceErr(char *szLogInfo,...);//记录当前报文的记录信息

int GetNetInfo(DWORD *pdwIP,DWORD *pdwMask,BYTE *pHWAddr);
int SetIfAddr(DWORD dwIP, DWORD dwMask,DWORD dwGateway,BYTE byChangeBit);
#if(MOS_MSVC)
	#define vrTrace  Trace
#else
	#define vrTrace 
#endif

#ifdef __cplusplus
	#if __cplusplus
	}
	#endif
#endif
#endif
