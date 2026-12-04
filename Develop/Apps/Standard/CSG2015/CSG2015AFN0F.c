///////////////////////////////////////////////////////////////
//	文 件 名 :CSG2015AFN0F.c
//	文件功能 :
//	作    者 :jjy
//	创建时间 :2015.3.16
//	项目名称 :
//	操作系统 :Linux
//	备    注 :CSPG代表南方电网(China Southern Power Grid )，P代表规约。
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "CSG2015.h"
#if(MD_CSG2015 == YES)
const char szUpDateFileName[] = FILE_UPDATE".gz";
extern void StartRouterUpDate(void);
static WORD Crc_File(char *filename)//求文件的CRC码
{
TGetFileLen DGFL;
TFileRead	FR;
WORD	crc=0;
#define MBUFSIZE	4096
BYTE *pBuf=MemAlloc(MBUFSIZE,0);

	if(NULLP == filename)
		return 0;
	DGFL.iszName = filename;
	if(GetFileLen(&DGFL)!=TRUE)   //获得文件长度的结构
		return 0;
	FR.iszName		= filename;
	FR.idwBufLen	= MBUFSIZE;
	FR.odwReadLen	= MBUFSIZE;
	FR.idwOffset	= 0;
	FR.ipvBuf		= pBuf;	
	while(FR.odwReadLen == MBUFSIZE)
	{
		FileRead(&FR);
		crc	= Crc16(crc,pBuf,FR.odwReadLen);
		FR.idwOffset += MBUFSIZE;
	}
	return crc;
}

static BOOL RecFileProc(TCSG_E3010002 *pDIE3010002)
{
TFileWrite	FW;
WORD  wCrc16 =0;
DWORD dwSegNo;
BYTE *ptr;
char  FileTempName[32+2];
char szFullTempName[128];
char szFullName[128];
WORD wCRC=0,wCRCCal,wI,wSegNum,wSegLen;
TUpDataFileInfo *pUpDataFileInfo;
TCSG2015 *p=(TCSG2015*)GethApp();	
BOOL bRc=FALSE;
WORD wFileProperties;

	dwSegNo = pDIE3010002->wFileSegNum;
	ptr		= &pDIE3010002->byFileCon;
	memcpy(&wCRC,&ptr[pDIE3010002->wFileSegSize],2);
	wSegLen	= pDIE3010002->wFileSegSize;
	wCRCCal	= Crc16(0,&pDIE3010002->byFileCon,wSegLen);
	pUpDataFileInfo	= (TUpDataFileInfo*)gpSysData->CSGGyApp;
	FileTempName[0]	= '~';
	memcpy(&FileTempName[1],pUpDataFileInfo->FileInfo.szFileName,sizeof(FileTempName)-2);	
	FileTempName[sizeof(FileTempName)-1] = '\0';
	GetFileFullName(FileTempName,szFullTempName);
	if(pUpDataFileInfo->FileInfo.wFileSegSum == 0)
		return FALSE;
	if(pUpDataFileInfo->FileInfo.wFileSegSum != (dwSegNo+1))
		pUpDataFileInfo->wSegLen	= wSegLen;
	FW.iszName	= szFullTempName;	
	FW.idwOffset= dwSegNo*pUpDataFileInfo->wSegLen;	
	FW.idwBufLen= wSegLen;
	FW.ipvBuf	= (void*)&pDIE3010002->byFileCon;	
	if (0 == FileWrite(&FW))
	{
		if(dwSegNo < 2048)
			pUpDataFileInfo->RxOkFlag[dwSegNo/8]	|= (1<<(dwSegNo&0x07));
		wSegNum	= pUpDataFileInfo->FileInfo.wFileSegSum;
		for(wI=0;wI<wSegNum;wI++)
		{
			if((pUpDataFileInfo->RxOkFlag[wI/8] & (1<<(wI&0x07))) == 0)
				break;
		}		
		if(wI >= wSegNum)
		{
			wCRCCal	= Crc_File(szFullTempName);
#if(FALSE)
			if(pUpDataFileInfo->FileInfo.wCrc16 == wCRCCal)
#else
			if(TRUE)
#endif
			{			
				GetFileFullName(pUpDataFileInfo->FileInfo.szFileName,szFullName);
				FileDelete(szFullName);
				FileRename(szFullTempName,szFullName);
				wFileProperties = pUpDataFileInfo->FileInfo.wFileProperties;
				if ((wFileProperties==FILE_TERMINAL_UPDATE) || (wFileProperties==FILE_TERMINAL_NORMAL))
				{
					if(strstr(pUpDataFileInfo->FileInfo.szFileName,szUpDateFileName))
					{					
#if(!MOS_MSVC)	
						system("gzip -d /DF6203FS/UPDATE/"FILE_UPDATE".gz");	
						chmod("/DF6203FS/UPDATE/"FILE_UPDATE,S_IRWXU|S_IRWXG|S_IRWXO);
#endif					
					}
					if (p)
						p->bResetSystem |= BIT0;
				}
				else if (pUpDataFileInfo->FileInfo.wFileProperties == FILE_LOCAL_UPDATE)
					StartRouterUpDate();
			}
			else
			{//校验错误				
				FileDelete(szFullTempName);
				memset(pUpDataFileInfo->RxOkFlag,0,sizeof(pUpDataFileInfo->RxOkFlag));
			}
		}
		return TRUE;
	}
	return FALSE;
}

void MoveNextAfn0Fup( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
WORD *pwBuf;
WORD wLen;

	switch (dwDI)
	{
	case 0xE3010001:
	case 0xE3010002:
		pShBase->_pCursor  = (void*)((DWORD)pShBase->_pCursor+1);			//1字节确认否认回复
		break;
	case 0xE3010003: //如果不包含数据体这儿还要去掉
		pShBase->_pCursor  = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_E3010003));
		pwBuf	= (WORD*)pShBase->_pCursor;
		wLen	= pwBuf[0]*2+2;
		pShBase->_pCursor  = (void*)((DWORD)pShBase->_pCursor+wLen);		
		break;
	default:
		break;
	}
}

void MoveNextAfn0Fdwn( TCSG_DATA_SHELL_BASE *pShBase, DWORD dwDI )
{
	switch(dwDI)
	{
	case 0xE3010001: //文件传输启动
		pShBase->_pCursor  = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_E3010001));
		break;
	case 0xE3010002: //传输文件内容
		//加上变长文件部分
		pShBase->_pCursor  = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_E3010002)+GetAttachSize()+1);				
		break;
	case 0xE3010003: //查询文件信息		
		pShBase->_pCursor  = (void*)((DWORD)pShBase->_pCursor+sizeof(TCSG_E3010003));																
		break;
	default:
		break;
	}
}

void DealAfn0F(TCSG_FULL_FRAME_AFN_BASE	*pAfnBaseDwn)
{
TCSG_DATA_SHELL_BASE shBaseDwn;
TCSG_DATA_SHELL_BASE shBaseUp;
TCSG_FULL_FRAME_AFN_BASE afnBaseUp;
TCSG2015	*p = (TCSG2015*)GethApp();
TCSG_POINT   afn0FPoint;
TCSG_DATA_UNIT_ID tmpDUId;	
TUpDataFileInfo *pUpDataFileInfo;
char  FileTempName[32+2];
char szFullTempName[128];
WORD wI,wEndSegNo,wNum=0;
WORD *pwBuf;
BOOL bRc;	

	CHECKPTR0( pAfnBaseDwn );
	CHECKPTR0( p );
	if(!SmockReadAFNdwn( pAfnBaseDwn, &shBaseDwn, AT_AFN_0F ))
	{
		return;	
	}	
	if ( WR_OK == SmockWriteAFNup( p->AckInfo.pTxCtrl, &afnBaseUp, &shBaseUp, AT_AFN_0F, pAfnBaseDwn ) )
	{//组上行帧
		tmpDUId = *(TCSG_DATA_UNIT_ID*)Data(&shBaseDwn);
		if(!MoveNext(&shBaseDwn,ATE_UNIT_ID,0))
		{
			goto  ERROR_PROC;
		}
		switch (tmpDUId.dwDI)
		{
		case 0xE3010001: //文件传输启动			
			afn0FPoint.pDIE3010001 = (TCSG_E3010001 *)Data(&shBaseDwn);
			//文件名先翻转一下
			//DataReverse(afn0FPoint.pDIE3010001->szFileName,strlen((char*)afn0FPoint.pDIE3010001->szFileName));
			pUpDataFileInfo	= (TUpDataFileInfo*)gpSysData->CSGGyApp;
			memset(pUpDataFileInfo,0,sizeof(TUpDataFileInfo));
			pUpDataFileInfo->FileInfo.wFileProperties	= afn0FPoint.pDIE3010001->wFileProperties;
			pUpDataFileInfo->FileInfo.wFileSegSum		= afn0FPoint.pDIE3010001->wFileSegSum;
			pUpDataFileInfo->FileInfo.dwFileSize		= afn0FPoint.pDIE3010001->dwFileSize;			
			pUpDataFileInfo->FileInfo.wCrc16			= afn0FPoint.pDIE3010001->wCrc16;
			memcpy(pUpDataFileInfo->FileInfo.szFileName,afn0FPoint.pDIE3010001->szFileName,sizeof(FileTempName)-2);

			FileTempName[0]	= '~';	
			memcpy(&FileTempName[1],pUpDataFileInfo->FileInfo.szFileName,sizeof(FileTempName)-2);
			FileTempName[sizeof(FileTempName)-1] = '\0';
			
			if(pUpDataFileInfo->FileInfo.dwFileSize <= MAX_UPDATE_FILELEN)
			{						
				GetFileFullName(FileTempName,szFullTempName);				
				if(CreateFixed(szFullTempName,pUpDataFileInfo->FileInfo.dwFileSize,TRUE) == 0)
					bRc		= TRUE;
				else
					bRc		= FALSE;
			}
			else
				bRc = FALSE;
			AddUnitID( pAfnBaseDwn, &shBaseUp,tmpDUId.dwDI,0,1);
			MoveNext(&shBaseUp,ATE_UNIT_ID,0);
			if(bRc)
				*(BYTE*)Data(&shBaseUp)	= EDC_OK;				//确认				
			else
				*(BYTE*)Data(&shBaseUp) = EDC_VERIFY_FAILURE;	//否认				
			MoveNext(&shBaseUp,AT_AFN_0F,0xE3010001);
			break;
		case 0xE3010002://传输文件内容
			AddUnitID( pAfnBaseDwn, &shBaseUp,tmpDUId.dwDI,0,1);
			MoveNext(&shBaseUp,ATE_UNIT_ID,0);
			afn0FPoint.pDIE3010002 = (TCSG_E3010002 *)Data(&shBaseDwn);	
			if(RecFileProc(afn0FPoint.pDIE3010002))
			{
				*(BYTE*)Data(&shBaseUp) = EDC_OK;				//确认
			}
			else
			{
				*(BYTE*)Data(&shBaseUp) = EDC_VERIFY_FAILURE;	//校验失败
			}
			MoveNext(&shBaseUp,AT_AFN_0F,0xE3010002);
			break;
		case 0xE3010003://查询文件信息 
			bRc	= FALSE;
			AddUnitID(pAfnBaseDwn,&shBaseUp,tmpDUId.dwDI,0,sizeof(TCSG_E3010003));
			MoveNext(&shBaseUp,ATE_UNIT_ID,0);
			afn0FPoint.pDIE3010003 = (TCSG_E3010003*)Data(&shBaseDwn);
			memcpy(Data(&shBaseUp),afn0FPoint.pDIE3010003,sizeof(TCSG_E3010003));
			wEndSegNo	= afn0FPoint.pDIE3010003->wFileEndSegNo;
			if(wEndSegNo > 2048)
				wEndSegNo	= 2048;
			pUpDataFileInfo	= (TUpDataFileInfo*)gpSysData->CSGGyApp;
			if((0 != memcmp(afn0FPoint.pDIE3010003->FD1.szFileName,pUpDataFileInfo->FileInfo.szFileName,strlen(afn0FPoint.pDIE3010003->FD1.szFileName))) 
				||(afn0FPoint.pDIE3010003->FD1.wFileSegSum != pUpDataFileInfo->FileInfo.wFileSegSum)
				||(afn0FPoint.pDIE3010003->FD1.dwFileSize != pUpDataFileInfo->FileInfo.dwFileSize)
				||(afn0FPoint.pDIE3010003->FD1.wCrc16 != pUpDataFileInfo->FileInfo.wCrc16))
			{//初始化信息异常
				memset(pUpDataFileInfo->RxOkFlag,0,sizeof(pUpDataFileInfo->RxOkFlag));
			}
			pwBuf	= (WORD*)((DWORD)Data(&shBaseUp)+sizeof(TCSG_E3010003));			
			for(wI=afn0FPoint.pDIE3010003->wFileStartSegNo;wI<wEndSegNo;wI++)
			{
				if((pUpDataFileInfo->RxOkFlag[wI/8] & (1<<(wI&0x07))) == 0)
				{			
					pwBuf[wNum+1]	= wI;
					wNum++;
					if(wNum >= CSG_BUF_SIZE/2)
						break;
				}
			}
			pwBuf[0]	= wNum;
			MoveNext(&shBaseUp,AT_AFN_0F,0xE3010003);
			break;
		default:
			break;
		}
		//加尾即可
		AddTail( pAfnBaseDwn, &shBaseUp );
		return;
ERROR_PROC:
		AllDeny(&shBaseUp);
	}
}
#endif
