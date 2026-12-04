///////////////////////////////////////////////////////////////
//	文 件 名 :stream.c
//	文件功能 :
//	作    者 : 吴成谱
//	创建时间 : 2006年4月14日
//	项目名称 ：工程
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
static BYTE QuickXor(void *pBuf,DWORD dwLen);
static BOOL AR2ConRead(HPARA hAR);
static BOOL MakeCheck(char *szFileName);
static BOOL ParaRead2(HPARA hPR,TParaRead *pPR);
static BOOL ParaWrite2(HPARA hPR,TParaWrite *pPW);

typedef struct
{
BYTE *pBuf;
DWORD dwBufWptr;
DWORD dwLen;
DWORD dwRptr;
BYTE byFormat;
char FileName[80];
}TAR;

typedef struct
{
char* FileName;
BYTE *pBuf;
DWORD dwLen;
DWORD dwWptr;
}TAW;

#define		STREAM_BUF_SIZE			0x8000//8192  //应当为2的n次幂

void AR_Close(HPARA hAR)
{
TAR *pAR;

	if(INVALID(hAR))
		return;
	pAR=(TAR*)hAR;
	MemFree(pAR->pBuf);
	pAR->pBuf=NULLP;
	MemFree(pAR);
	pAR=NULLP;
}

HPARA AR_Open2(char *szFileName)
{
TFileRead DR;
TAR *pAR;
TFileCheck FC;
TFileInfo FI;
BYTE byCrc=0;
DWORD dwLen=0;
TFileHead *pFH;

	if(!FileGetInfo(szFileName,&FI))
	{
		return NULLP;
	}
	if(FI.FileLen <=sizeof(TFileHead)) //若文件长度比文件头还短，错误，返回。
		return NULLP;
	pAR=(TAR*)MemAlloc(sizeof(TAR),MMID_AR);
	if(NULLP==pAR)
		return NULLP;

	pAR->pBuf = (BYTE*)MemAlloc(STREAM_BUF_SIZE/*FI.FileLen*/,MMID_ARBUF);
	if(NULLP==pAR->pBuf)
	{
		MemFree(pAR);
		pAR=NULLP;
		return NULLP;
	}
	DR.idwBufLen  = STREAM_BUF_SIZE;
	//.DR.idwBufLen = FI.FileLen;
	DR.idwOffset = 0;
	DR.ipvBuf = pAR->pBuf ;
	DR.iszName = szFileName;
	FileRead(&DR);    //读出指定文件的内容

	pAR->dwBufWptr	= DR.odwReadLen;
	FC.idwFLen = DR.odwReadLen;
	FC.ipvFBuf = pAR->pBuf;
	pFH=(TFileHead*)FC.ipvFBuf;
	if(FC.idwFLen<sizeof(TFileHead))
	{
		AR_Close(pAR);
		return NULLP;
	}
	pAR->byFormat	= pFH->byFormat;
	//检查数据格式
	switch(pAR->byFormat)
	{
	case MFF_68K:		
	case MFF_X86:break;		
	default:
		pAR->byFormat	= MFF_X86;
		break;
	}
	byCrc		^= QuickXor(FC.ipvFBuf,FC.idwFLen);
	DR.idwOffset+= STREAM_BUF_SIZE;
	dwLen		+= DR.odwReadLen;
	while(DR.odwReadLen==STREAM_BUF_SIZE)
	{
		if(dwLen == FI.FileLen)
			break;
		if(FileRead(&DR) != 0)
		{
			AR_Close(pAR);
			return NULLP;
		}
		FC.idwFLen	= DR.odwReadLen;
		FC.ipvFBuf	= pAR->pBuf;

		byCrc		^= QuickXor(FC.ipvFBuf,FC.idwFLen);
		DR.idwOffset += STREAM_BUF_SIZE;
		dwLen += DR.odwReadLen;		
	}

	//检查校验码
	if(byCrc != 0)
	{
		AR_Close(pAR);
		return NULLP;
	}
	if(dwLen != FI.FileLen)
	{//比较读出的文件长度
		AR_Close(pAR);
		return NULLP;
	}
	pAR->dwLen = dwLen; 
	pAR->dwRptr=0;
//.	pAR->FileName = szFileName;
	memcpy(pAR->FileName,szFileName,79);	
	pAR->FileName[79]	= 0;
	DR.idwBufLen  = STREAM_BUF_SIZE;
	//.DR.idwBufLen = FI.FileLen;
	DR.idwOffset = 0;
	DR.ipvBuf = pAR->pBuf ;
	DR.iszName = szFileName;
	FileRead(&DR);    //读出指定文件的内容
	pAR->dwBufWptr	= DR.odwReadLen;

	return pAR;
}

HPARA AR_Open(char *szFileName)
{//备份检测
char SrcName[80]=DATA_PATH"/PARA/";
char BakName[80]=DATA_PATH"/PARABAK/";
HPARA hSAR;
HPARA hBAR;
	
	strcat(SrcName,szFileName);
	strcat(BakName,szFileName);
	hSAR=AR_Open2(SrcName);
	hBAR=AR_Open2(BakName);
	if(!hSAR && !hBAR)
		return NULLP;
	AR_Close(hSAR);
	AR_Close(hBAR);
	if(hSAR && !hBAR)
	{//源对，备份错
		FileCopy(SrcName,BakName);
		Trace("备份文件%s错误",szFileName);
	}	
	else if(hBAR && !hSAR)
	{//源错，备份对
		FileCopy(BakName,SrcName);
		//打开备份文件
		strcpy(SrcName,BakName);
		Trace("源文件%s错误",szFileName);
	}
	else if(!CompFile(SrcName,BakName))
	{//重新备份
		FileCopy(SrcName,BakName);
	}	
	return AR_Open2(SrcName);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AR_Skip
//	函数功能 : 跳过当前信息体
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月27日
//	返 回 值 : void
//	参数说明 : HPARA hAR,
//				DWORD dwLen
///////////////////////////////////////////////////////////////
void AR_Skip(HPARA hAR,DWORD dwLen)
{
TAR *pAR;
DWORD dwTmp;

	if(INVALID(hAR))
		return;
	
	pAR=(TAR*)hAR;
	dwTmp	= pAR->dwBufWptr-pAR->dwRptr; 
	if(dwTmp <= dwLen)
	{
		AR2ConRead(hAR);
	}
	pAR->dwRptr	+= dwLen; 
}

//读一块
BOOL AR_Read(HPARA hAR,void *pvBuf,DWORD dwLen)
{
TAR *pAR;
BYTE *dp,*sp;
DWORD i;
DWORD dwTmp=0,dwTmp2=dwLen;

	if(INVALID(hAR))
		return FALSE;
	
	pAR=(TAR*)hAR;
	if((DWORD)(pAR->dwRptr + dwLen) > pAR->dwLen )
		return FALSE;
	if(pAR->dwBufWptr > pAR->dwRptr)
		dwTmp	= pAR->dwBufWptr - pAR->dwRptr;
	if(dwTmp < dwLen)
		dwTmp2	= dwTmp;
	dp=(BYTE*)pvBuf;
	sp=pAR->pBuf;
	sp+=(pAR->dwRptr&(STREAM_BUF_SIZE-1));
	for(i=0;i<dwTmp2;i++)
		dp[i]=sp[i];
	pAR->dwRptr += dwTmp2;
	if(dwTmp2 < dwLen)
	{//读到边界了
		AR2ConRead(hAR);
		sp=pAR->pBuf;
		sp+=(pAR->dwRptr&(STREAM_BUF_SIZE-1));
		for(i=0;i<(dwLen-dwTmp2);i++)
			dp[dwTmp2+i]=sp[i];
		pAR->dwRptr += (dwLen-dwTmp2);
	}		
	return TRUE;
}

DWORD AR_GetOffset(HPARA hAR)
{
TAR *pAR=(TAR*)hAR;

	return pAR->dwRptr;
}

//读BYTE
BYTE AR_RB(HPARA hAR)
{
BYTE byRc=0;

	AR_Read(hAR,&byRc,sizeof(BYTE));
	return byRc;
}

//读WORD
WORD AR_RW(HPARA hAR)
{
WORD wRc=0;
TAR *pAR=(TAR*)hAR;

	AR_Read(hAR,&wRc,sizeof(WORD));
	switch(pAR->byFormat)
	{
	case MFF_68K:
#if(MDATATYPE ==  MFF_X86)
		wRc = W68K(wRc);
#endif
		break;
	case MFF_X86:
#if(MDATATYPE ==  MFF_68K)
		wRc = WX86(wRc);
#endif
		break;
	}
	return wRc;
}

//读DWORD
DWORD AR_RDW(HPARA hAR)
{
DWORD dwRc=0;
TAR *pAR=(TAR*)hAR;

	AR_Read(hAR,&dwRc,sizeof(DWORD));
	switch(pAR->byFormat)
	{
	case MFF_68K:
#if(MDATATYPE ==  MFF_X86)
		dwRc = DW68K(dwRc);
#endif
		break;
	case MFF_X86:
#if(MDATATYPE ==  MFF_68K)
		dwRc = DWX86(dwRc);
#endif
		break;
	}
	return dwRc;
}

BOOL AR2ConRead(HPARA hAR)
{
TAR *pAR;
TFileRead DR;

	pAR			= (TAR*)hAR;
	DR.idwBufLen= STREAM_BUF_SIZE;
	DR.idwOffset= pAR->dwBufWptr;
	DR.ipvBuf	= pAR->pBuf;
	DR.iszName	= pAR->FileName;

	if(FileRead(&DR) != 0 )    //读出指定文件的内容
		return FALSE;
	pAR->dwBufWptr	+= DR.odwReadLen;
	return TRUE;
}

BYTE QuickXor(void *pBuf,DWORD dwLen)
{
BYTE byCrc=0;
BYTE  *p=(BYTE*)pBuf;

	while(dwLen--)
		byCrc^=p[dwLen];

	return byCrc;
}

BOOL ParaRead(TParaRead *pPR)
{
HPARA hAR = AR_Open(pPR->ipszFileName);
BOOL bRc;

	if(NULLP==hAR)
	{
		return FALSE;
	}
	bRc=ParaRead2(hAR,pPR);
	AR_Close(hAR);
	
	if(bRc==FALSE)
	{
		Trace("%s 参数错误",pPR->ipszFileName);
	}
	return bRc;
}

BOOL ParaRead2(HPARA hAR,TParaRead *pPR)
{
TFileHead FH;
TDataHead DH;
BOOL bRc=TRUE,bRead=TRUE;	
DWORD dwNextPtr;
TAR *pAR=(TAR *)hAR;

	//读出文件头，放入FH。
	AR_Read(hAR,&FH,sizeof(TFileHead));
	while(1)
	{
		DH.byType=0xFF;
		if(AR_Read(hAR,&DH,sizeof(TDataHead))!=TRUE) //读出数据头放入DH
			return bRc;

		//检查数据格式
		switch(pAR->byFormat)
		{
		case MFF_68K:
#if(MDATATYPE == MFF_68K )
			DH.wNum = W68K(DH.wNum);
			DH.wLen = W68K(DH.wLen);
#endif
			break;
		case MFF_X86:
#if(MDATATYPE ==  MFF_X86)
			DH.wNum = WX86(DH.wNum);
			DH.wLen = WX86(DH.wLen);
#endif
			break;
		}
		if(DH.byVersion <1)
			return FALSE;
		if(DH.byType == 0xFF)
			return bRc;//文件结束
		dwNextPtr = pAR->dwRptr + DH.wNum * DH.wLen;
		bRc = pPR->ifDataRead(hAR,pPR->ihPara,&DH);
		if((pAR->dwRptr != dwNextPtr)&&bRead)
		{
			bRead	= FALSE;
			Trace("读参数[%s]错误!",pAR->FileName);
		}	
		pAR->dwRptr = dwNextPtr;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AR_Write
//	函数功能 : 写一块数据
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2005年3月22日
//	返 回 值 : BOOL
//	参数说明 : HPARA hAR,
//				void *pvBuf,
//				DWORD dwLen
///////////////////////////////////////////////////////////////
BOOL AR_Write(HPARA hAR,void *pvBuf,DWORD dwLen)
{
TFileWrite FW;
TGetFileLen FL;
TAW *pAW2;
BYTE *dp,*sp;
DWORD i;

	if(INVALID(hAR))
		return FALSE;
	pAW2=(TAW*)hAR;
	if((DWORD)(pAW2->dwWptr + dwLen) > pAW2->dwLen )//够一个缓冲区写文件
	{
		FL.iszName      = pAW2->FileName;
		GetFileLen(&FL);
		FW.iszName		= pAW2->FileName;
		FW.ipvBuf		= pAW2->pBuf;
		FW.idwBufLen	= pAW2->dwWptr;
		FW.idwOffset	= FL.odwLen;
		if(FileWrite(&FW)!=0)
		{
			Trace("提示2: 写文件%s失败,Offset=%d,WriteLen=%d",pAW2->FileName,FL.odwLen,pAW2->dwWptr);
			return FALSE;
		}
		pAW2->dwWptr = 0;
	}
	
	dp=(BYTE*)pvBuf;
	sp=pAW2->pBuf;
	sp+=pAW2->dwWptr;
	for(i=0; i<dwLen; i++)
		sp[i] = dp[i];

	pAW2->dwWptr += dwLen;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AR_WB
//	函数功能 : 写BYTE
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2005年3月22日
//	返 回 值 : void
//	参数说明 : HPARA hAR,
//				 BYTE byData
///////////////////////////////////////////////////////////////
void AR_WB(HPARA hAR, BYTE byData)
{
	AR_Write(hAR,&byData,sizeof(BYTE));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AR_WW
//	函数功能 : 写WORD
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2005年3月22日
//	返 回 值 : void
//	参数说明 : HPARA hAR,
//				 WORD wData
///////////////////////////////////////////////////////////////
void AR_WW(HPARA hAR, WORD wData)
{
	AR_Write(hAR,&wData,sizeof(WORD));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AR_WDW
//	函数功能 : 写DWORD
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2005年3月22日
//	返 回 值 : void
//	参数说明 : HPARA hAR,
//				 DWORD dwData
///////////////////////////////////////////////////////////////
void AR_WDW(HPARA hAR, DWORD dwData)
{
	AR_Write(hAR,&dwData,sizeof(DWORD));
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ParaWrite
//	函数功能 : 写一个指定的文件
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2005年3月22日
//	返 回 值 : BOOL
//	参数说明 : TParaWrite *pPW
///////////////////////////////////////////////////////////////
BOOL ParaWrite(TParaWrite *pPW)
{
char FileName[80]=DATA_PATH;
TFileWrite FW;
TGetFileLen FL;
BOOL bRc;
TAW *pAW2;

	strcat(FileName,pPW->ipszFileName);		
	SM_P(MPV_WRITE_FILE);
	pAW2=(TAW*)MemAlloc(sizeof(TAW),MMID_AR);
	if(NULLP==pAW2)
	{
		SM_V(MPV_WRITE_FILE);
		return NULLP;
	}
	pAW2->pBuf = (BYTE*)MemAlloc(1024,MMID_ARBUF);
	if(NULLP==pAW2->pBuf)
	{
		MemFree(pAW2);
		pAW2=NULLP;
		SM_V(MPV_WRITE_FILE);
		return NULLP;
	}
	pAW2->FileName	= FileName;
	pAW2->dwLen		= 1024; 
	pAW2->dwWptr	= 0;

	FileDelete(FileName);

	bRc=ParaWrite2(pAW2,pPW);
	//写文件尾
	FL.iszName      = FileName;
	GetFileLen(&FL);
	FW.iszName		= FileName;
	FW.ipvBuf		= pAW2->pBuf;
	FW.idwBufLen	= pAW2->dwWptr;
	FW.idwOffset	= FL.odwLen;
	if(FileWrite(&FW)!=0)
	{
		Trace("提示1: 写参数文件%s错误 Offset=%d,Length=%d!!!",pPW->ipszFileName,FL.odwLen,pAW2->dwWptr);
		MemFree(pAW2->pBuf);
		pAW2->pBuf=NULLP;
		MemFree(pAW2);
		pAW2=NULLP;
		SM_V(MPV_WRITE_FILE);
		return FALSE;
	}
	//写校验及文件长度
	MakeCheck(FileName);
	MemFree(pAW2->pBuf);
	pAW2->pBuf	= NULLP;
	MemFree(pAW2);
	pAW2		= NULLP;
	SM_V(MPV_WRITE_FILE);
	if(bRc==FALSE)
	{
		Trace("%s 参数错误",pPW->ipszFileName);
	}
	else
	{
		Trace("修改参数文件%s",pPW->ipszFileName);
	}	
	return bRc;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ParaWrite2
//	函数功能 : 写参数文件内容
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2005年3月22日
//	返 回 值 : BOOL
//	参数说明 : HPARA hAW,
//				TParaWrite *pPW
///////////////////////////////////////////////////////////////
BOOL ParaWrite2(HPARA hAW,TParaWrite *pPW)
{//写入文件头
TFileHead FH;
TDataHead DH;
BOOL bRc=TRUE;	
BYTE byNo;

	FH.byFormat   = MDATATYPE;
	FH.byCheckSum = 0;
	FH.dwFileLen  = 0;
	AR_Write(hAW,&FH,sizeof(TFileHead));
	for(byNo=1;byNo<=25;byNo++)
	{
		DH.byType = byNo;
		bRc=pPW->ifGetInfo(&DH,pPW->ihPara);

		if(DH.wNum == 0 )
			continue;
	
		AR_WB(hAW,DH.byType);
		AR_WB(hAW,DH.byVersion);
		AR_WW(hAW,DH.wNum);

		if(pPW->ifDataWrite(hAW,pPW->ihPara,&DH)!=TRUE)	
		{
			bRc=FALSE;
			break;
		}
	}
	memset(&DH,0xFF,sizeof(TDataHead));//加文件尾
	AR_Write(hAW,&DH,sizeof(TDataHead));
	return TRUE; //WCP2004-4-6
}

BOOL MakeCheck(char *szFileName)
{
TFileWrite FW;
TGetFileLen FL;
TFileHead FH;
TFileRead	FR;
BYTE byChk;
BYTE FileCrcBuf[256];

	FL.iszName	= szFileName;
	if(GetFileLen(&FL)!=TRUE)   //获得文件长度的结构
		return FALSE;
	FR.iszName	= szFileName;
	FR.idwBufLen = 256;
	FR.odwReadLen= 256;
	FR.idwOffset = 0;
	FR.ipvBuf	= FileCrcBuf;
	byChk		= MDATATYPE;
	while(FR.odwReadLen == 256)
	{
		FileRead(&FR);
		if(FR.idwOffset == 0)
			byChk	^= QuickXor(&FileCrcBuf[sizeof(TFileHead)],FR.odwReadLen-sizeof(TFileHead));
		else
			byChk	^= QuickXor(FileCrcBuf,FR.odwReadLen);
		FR.idwOffset+= 256;
	}
	//写校验及文件长度
	FL.iszName      = szFileName;
	GetFileLen(&FL);
	FH.byFormat		= MDATATYPE;
	FH.dwFileLen	= FL.odwLen;
	FH.byCheckSum	= byChk^QuickXor((void*)&FH.dwFileLen,4);
	
	FW.iszName		= szFileName;
	FW.ipvBuf		= &FH;
	FW.idwBufLen	= sizeof(TFileHead);
	FW.idwOffset	= 0;
	if(FileWrite(&FW)!=0)
	{
		Trace("写文件%s校验失败!!!",szFileName);
		return FALSE;
	}
	return TRUE;
}
