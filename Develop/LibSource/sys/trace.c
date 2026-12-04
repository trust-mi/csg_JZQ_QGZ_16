#include "Flats.h"

#include <stdarg.h>
#include <string.h>
extern void MSVCTrace(char *Msg);
extern int DF_sprintf2(char *buf, char *format, va_list *arg_pt);
WORD ReadLogInfo( DWORD dwRPtr, BYTE *szBuf);
static WORD ReadLogInfo2( DWORD dwRPtr, BYTE *pBuf);
extern DWORD gWPortStat;
#define MNUM_FILE		5
#define MSIZE_FILE		(1024*1024*2)   
#define dwFrameBuffSize (MSIZE_FILE/256)

typedef struct {	
	TTime	Time;						//错误发生时间
	char    szTaskName[9];
	char	szLogInfo[MLEN_TRACEINFO];	//错误信息
}TLogInfo;

#if(MOS_MSVC)
#pragma pack(1)
#endif
typedef struct {	//读指针	
	DWORD dwPtr;
	BYTE szTaskName[9];
	WORD wYear;
	BYTE Mon;
	BYTE Day;
	BYTE Hour;
	BYTE Min;
	BYTE Sec;
	WORD wMSec;
	BYTE cErrClass;						//错误级别
	char szLogInfo[MLEN_TRACEINFO];		//错误信息
}PACK TLogReportInfo;

#if(MOS_MSVC)
#pragma pack()
char LBuf[128];
#endif

typedef struct {
	DWORD dwWPtr;						/*写指针*/
	DWORD dwRPtr;						//存盘指针
	TLogInfo aLogInfo[MNUM_TRACEINFO];	/*信息*/
}TLogInfoWrap;

extern TSysNvRam *pSysNvReg;
static TLogInfoWrap *pLIW=NULLP;

#if((MNUM_TRACEINFO>50) || (MLEN_TRACEINFO>60))
#error "Trace大小超过0x1000";
#endif

void InitTrace(void)
{
	pLIW=(TLogInfoWrap *)&pSysNvReg->SysReg[MTRACE_BASE/sizeof(DWORD)];
}

void Trace(char *szLogInfo,...)
{//注册错误信息
TLogInfo *p;
DWORD    dwWPtr;
TTask    *pTK;
va_list  arg_pt;

	if(NULLP==pLIW)
		return;
	if(szLogInfo==NULLP)
		return;
	if(*szLogInfo==0)
		return;
	/*必需要有PV操作*/
	SM_P(MPV_LOGINFO);
	dwWPtr	= pLIW->dwWPtr;
	dwWPtr	%= MNUM_TRACEINFO;
	p		= &pLIW->aLogInfo[dwWPtr];
	pTK		= (TTask *)GethTask();
	if(NULLP == pTK)
	{
		strcpy(p->szTaskName,"Root" );
	}
	else
	{
		strncpy(p->szTaskName,pTK->szName,8);
		p->szTaskName[8]	= 0;
	}
	GetTime(&(p->Time));
	va_start(arg_pt, szLogInfo);
	DF_sprintf2(p->szLogInfo,szLogInfo,&arg_pt);
	va_end(arg_pt);
#if(MOS_MSVC)
	DF_sprintf(LBuf,"[%3d] %s %2d-%2d %2d:%02d:%02d %s\r\n",
			pLIW->dwWPtr,
			p->szTaskName, p->Time.Mon, p->Time.Day,
			p->Time.Hour ,p->Time.Min,p->Time.Sec,
			p->szLogInfo   
			);
	MSVCTrace(LBuf);
#endif
	pLIW->dwWPtr++;
	SM_V(MPV_LOGINFO);
}

WORD ReadLogInfo( DWORD dwRPtr, BYTE* szBuf)
{
WORD wLen;
DWORD dwWPtr;
	/*必需要有PV操作*/
	SM_P(MPV_LOGINFO);
	wLen=ReadLogInfo2(dwRPtr,szBuf);
	if(NULLP != pLIW)
		dwWPtr=pLIW->dwWPtr;
	else
		dwWPtr=0;
	SM_V(MPV_LOGINFO);
	if(wLen)
		return wLen;	
	szBuf[0]=HHBYTE(dwWPtr);
	szBuf[1]=HLBYTE(dwWPtr);
	szBuf[2]=LHBYTE(dwWPtr);
	szBuf[3]=LLBYTE(dwWPtr);
	return 4;
}

WORD ReadLogInfo2( DWORD dwReadPtr, BYTE *pBuf)
{
int i;
TLogInfo *pLogInfo;
TLogReportInfo *pLRI=(TLogReportInfo *)pBuf;
DWORD dwWPtr;
DWORD dwRPtr;

	if(NULLP==pLIW)
		return 0;

	if(pLIW->dwRPtr>pLIW->dwWPtr)
		pLIW->dwRPtr=0;
	if(pLIW->dwWPtr>pLIW->dwRPtr+MNUM_TRACEINFO)
		pLIW->dwRPtr=pLIW->dwWPtr-MNUM_TRACEINFO;
	if(dwReadPtr<pLIW->dwRPtr )
		dwReadPtr=pLIW->dwRPtr;
	dwWPtr	= pLIW->dwWPtr;
	if(dwReadPtr>=dwWPtr )
	{
		return 0;
	}
	dwRPtr	= dwReadPtr;
	dwRPtr	%= MNUM_TRACEINFO;
	pLogInfo= &(pLIW->aLogInfo[dwRPtr]);
	if(pLogInfo->szLogInfo[0] == 0)
	{
		return 0;
	}
	//name
	pLRI->dwPtr = DW68K(dwReadPtr);
	for(i=0;i<8;i++)
	{
		pLRI->szTaskName[i]=pLogInfo->szTaskName[i]; 
	}
	pLRI->szTaskName[8] = 0;
	//class
	pLRI->wYear		= W68K(pLogInfo->Time.wYear); 
	pLRI->Mon		= pLogInfo->Time.Mon; 
	pLRI->Day		= pLogInfo->Time.Day;
	pLRI->Hour		= pLogInfo->Time.Hour;

	pLRI->Min		= pLogInfo->Time.Min;
	pLRI->Sec		= pLogInfo->Time.Sec;
	pLRI->wMSec		= W68K(pLogInfo->Time.wMSec); 
	pLRI->cErrClass = 4;//pLogInfo->cErrClass;
	strcpy(pLRI->szLogInfo,pLogInfo->szLogInfo);	
	return sizeof(TLogReportInfo)-(MLEN_TRACEINFO-strlen(pLogInfo->szLogInfo))+1;
}

char Hex2Char(BYTE Hex)
{
	if(Hex<10)
		return Hex+'0';
	return 'A'+Hex-10;
}

static DWORD dwIdx=0,dwUpIdx=0;;
BOOL bSaveErrFrameEn = FALSE;//允许保存异常通讯帧
char szDownFN[]=DATA_PATH"/INFO/DOWNFRAME.TXT";
char szUpFN[]=DATA_PATH"/INFO/UPFRAME.TXT";
static char upFBuf[dwFrameBuffSize];
static char FBuf[dwFrameBuffSize];
void FrameTrace(BYTE byMode, BYTE *pBuf,DWORD dwLen)
{
TFileAppend FA;
TGetFileLen FL;
DWORD i,dwcnt;
BYTE bTmp;
TPort *pPort=(TPort*)GethPort();
TFileInfo FI;

	if(!bSaveErrFrameEn)
		return;
	
	CHECKPTR0(pBuf);
	CHECKPTR0(pPort);

	if(PORT_ZB != HLBYTE(pPort->Cfg.dwID))
		return ;
	FI.FileLen = 0;
	FileGetInfo(szDownFN,&FI);
	if(FI.FileLen <= 0)
	{
		if(CreateFixed(szDownFN,1,FALSE)!=0)
			return;
	}
	FL.iszName =szDownFN;
	GetFileLen(&FL);
	FA.iszName = szDownFN;
	FA.ipvBuf = FBuf;
	dwcnt = gdwRunCount%10000;
	if(dwIdx>(dwFrameBuffSize-50) || (gWPortStat&BIT7))
	{
		FA.idwBufLen = dwIdx;
		FileAppend(&FA,MSIZE_FILE);
		dwIdx = 0;
	}
	FBuf[dwIdx++]= '\r';
	FBuf[dwIdx++]= '\n';
	FBuf[dwIdx++]= '[';
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Mon/10));
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Mon%10));
	FBuf[dwIdx++]= '-';
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Day/10));
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Day%10));
	FBuf[dwIdx++]= ' ';
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Hour/10));
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Hour%10));
	FBuf[dwIdx++]= ':';
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Min/10));
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Min%10));
	FBuf[dwIdx++]= ':';
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Sec/10));
	FBuf[dwIdx++]=Hex2Char((BYTE)(gSysTime.Sec%10));
	FBuf[dwIdx++]= '.';
	FBuf[dwIdx++]= Hex2Char((BYTE)(dwcnt/1000));
	FBuf[dwIdx++]= Hex2Char(((BYTE)((dwcnt%1000)/100)));
	FBuf[dwIdx++]= Hex2Char((BYTE)(((dwcnt%1000)%100)/10));
	FBuf[dwIdx++]= ']';
	if(byMode)
	{
		FBuf[dwIdx++]= 'T';
		FBuf[dwIdx++]= 'x';
		FBuf[dwIdx++]= ':';
	}
	else
	{
		FBuf[dwIdx++]= 'R';
		FBuf[dwIdx++]= 'x';
		FBuf[dwIdx++]= ':';
	}
	FBuf[dwIdx++]= ' ';
	for(i=0;i<dwLen;i++)
	{
		bTmp=pBuf[i];
		FBuf[dwIdx++]= Hex2Char((BYTE)(bTmp>>4));
		FBuf[dwIdx++]= Hex2Char((BYTE)(bTmp&0x0F));
		FBuf[dwIdx++]=' ';
		if(dwIdx>dwFrameBuffSize-30)
		{
			FA.idwBufLen = dwIdx;
			FileAppend(&FA,MSIZE_FILE);
			dwIdx=0;
		}
	}

	if(dwIdx>dwFrameBuffSize-30)
	{
		FA.idwBufLen = dwIdx;
		FileAppend(&FA,MSIZE_FILE);
		dwIdx = 0;
	}
}

void FrameUpTrace(BYTE byMode, BYTE *pBuf,DWORD dwLen)
{
TFileAppend FA;
TGetFileLen FL;
DWORD i,dwcnt;
BYTE bTmp;
TPort *pPort=(TPort*)GethPort();
TFileInfo FI;

	if(!bSaveErrFrameEn)
		return;
	
	CHECKPTR0(pBuf);
	CHECKPTR0(pPort);
	FI.FileLen = 0;
	FileGetInfo(szUpFN,&FI);
	if(FI.FileLen <= 0)
	{
		if(CreateFixed(szUpFN,1,FALSE)!=0)
			return;
	}
	FL.iszName =szUpFN;
	GetFileLen(&FL);
	SM_P(MPV_AD);
	FA.iszName = szUpFN;
	FA.ipvBuf = upFBuf;
	dwcnt = gdwRunCount%10000;
	if(dwUpIdx>dwFrameBuffSize-50 || ((gWPortStat&BIT7)==BIT7 ) )
	{
		FA.idwBufLen = dwUpIdx;
		FileAppend(&FA,MSIZE_FILE);
		dwUpIdx = 0;
	}
	upFBuf[dwUpIdx++]= '\r';
	upFBuf[dwUpIdx++]= '\n';
	if(pPort==NULL)
		 upFBuf[dwUpIdx++] = 'A';
	else if(MRF_PORT == HLBYTE(pPort->Cfg.dwID))
		upFBuf[dwUpIdx++] = 'C';
	else if((MRF_PORT+1) == HLBYTE(pPort->Cfg.dwID))
		upFBuf[dwUpIdx++] = 'S';
	else
	    upFBuf[dwUpIdx++] = 'A';
	upFBuf[dwUpIdx++]= '[';
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Mon/10));
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Mon%10));
	upFBuf[dwUpIdx++]= '-';
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Day/10));
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Day%10));
	upFBuf[dwUpIdx++]= ' ';
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Hour/10));
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Hour%10));
	upFBuf[dwUpIdx++]= ':';
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Min/10));
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Min%10));
	upFBuf[dwUpIdx++]= ':';
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Sec/10));
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(gSysTime.Sec%10));
	upFBuf[dwUpIdx++]= '.';
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(dwcnt/1000));
	upFBuf[dwUpIdx++]= Hex2Char(((BYTE)((dwcnt%1000)/100)));
	upFBuf[dwUpIdx++]= Hex2Char((BYTE)(((dwcnt%1000)%100)/10));
	upFBuf[dwUpIdx++]= ']';
	if(byMode)
	{
		upFBuf[dwUpIdx++]= 'T';
		upFBuf[dwUpIdx++]= 'x';
		upFBuf[dwUpIdx++]= ':';
	}
	else
	{
		upFBuf[dwUpIdx++]= 'R';
		upFBuf[dwUpIdx++]= 'x';
		upFBuf[dwUpIdx++]= ':';
	}
	upFBuf[dwUpIdx++]= ' ';
	if(pPort == NULLP)
	{
		for(i=0;i<dwLen;i++)
		{
			bTmp=pBuf[i];
			upFBuf[dwUpIdx++]= pBuf[i];			
			if(dwUpIdx>dwFrameBuffSize-30)
			{
				FA.idwBufLen = dwUpIdx;
				FileAppend(&FA,MSIZE_FILE);
				dwUpIdx=0;
			}
		}
	}
	else
	{
		for(i=0;i<dwLen;i++)
		{
			bTmp=pBuf[i];
			upFBuf[dwUpIdx++]= Hex2Char((BYTE)(bTmp>>4));
			upFBuf[dwUpIdx++]= Hex2Char((BYTE)(bTmp&0x0F));
			upFBuf[dwUpIdx++]=' ';
			if(dwUpIdx>dwFrameBuffSize-30)
			{
				FA.idwBufLen = dwUpIdx;
				FileAppend(&FA,MSIZE_FILE);
				dwUpIdx=0;
			}
		}
	}
	if(dwUpIdx>dwFrameBuffSize-30)
	{
		FA.idwBufLen = dwUpIdx;
		FileAppend(&FA,MSIZE_FILE);
		dwUpIdx = 0;
	}
	SM_V(MPV_AD);
}

void WIFI_Trace(BYTE *pBuf,WORD wLength,const char *pT)
{
#if(MOS_MSVC)
WORD wLen;
BOOL bTr = FALSE;
BYTE  DebBuf[2048];

	memset(DebBuf,0,2046);
	memcpy(DebBuf,pT,strlen(pT));
	for(wLen = 0; wLen < wLength; wLen++)
	{
		DF_sprintf(&DebBuf[wLen+strlen(pT)+!!bTr],"%02c%s",pBuf[wLen],((wLen+1)%20==0)?"\n":" ");
		if(strlen(DebBuf) > 500)
		{
			break;
		}
	}
	MSVCTrace(DebBuf);
	MSVCTrace("\r\n\r\n");
#endif
}
