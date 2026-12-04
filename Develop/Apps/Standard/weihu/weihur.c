///////////////////////////////////////////////////////////////
//	文 件 名 :weihur.c
//	文件功能 :维护规约接收处理
//	作    者 : 
//	创建时间 : 2010年10月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "weihu.h"
#include "whcode.h"
extern DWORD gdwNvNeed;  
extern DWORD gdwMemNeedHT;
#if(MTP_JC != MJC_NULL)
extern DWORD stdU[3],stdI[3],stdP[3],stdQ[3];
#endif
extern BYTE gbyLcdTrace;
extern BOOL bTraceShow;
TRamDBase RamDBase;
extern WORD ReadLogInfo( DWORD dwRPtr, BYTE* szBuf);
extern HPARA GetPort(DWORD dwPortID);
extern void InvertBuf(WORD wBufLen, BYTE *pBuf);
static void ResetSystem(void);
static void ViewSysInfo(void);
static void TimeSet(void);
static void WriteFile(BYTE byCode);
static void ReadFile(void);
static void DirFile(void);
static void DelFile(void);
static void WriteFileHead(void);
static void WriteFileTail(void);
static void WatchOn(void);
static void WatchOff(void);
static void	ReadWatchData(void);
static void Tx_UnKnow(void);
static void CFFormat(void);
static void TraceInfo(void);
#if(USE_MIMA)
static void ReadMima(void);
#endif
static void ReadSystem(void);  //读取系统信息
static BOOL CompareFile(char *FileName,TFileInfo *pFI);
static void RenameFile(void);
static void ModiFileTime(void);
static BOOL TTimeCompare(TTime *a,TTime *b);
#if(MTP_JC != MJC_NULL)
extern WORD gCalibrate;
static void ZhengDing(void);
#endif
extern void TimeReq_T(void);
extern void ReadFile_T(BYTE Ver);
extern void DirFile_T(char *pFileName,WORD wDirOffset);
extern void WriteFileHead_T(char *pFileName,DWORD dwOffset);
extern void WriteFileTail_T(char *pFileName,BYTE byErrflag);
extern void ReadMima_T(char *UserName,char* UserPass);
TZhengDing gZhengDing={0};
static void MeterNoRead(void);
static void MeterNoWrite(void);

static WORD Crc_File(char *filename)//求文件的CRC码
{
TGetFileLen DGFL;
TFileRead	FR;
WORD	crc=0;
#define MBUFSIZE 1024 
static BYTE FileCrcBuf[MBUFSIZE];

	if(NULLP == filename)
		return 0;
	DGFL.iszName = filename;
	if(GetFileLen(&DGFL)!=TRUE)   //获得文件长度的结构
		return 0;
	
	FR.iszName		= filename;
	FR.idwBufLen	= MBUFSIZE;
	FR.odwReadLen	= MBUFSIZE;
	FR.idwOffset	= 0;
	FR.ipvBuf		= FileCrcBuf;	
	while(FR.odwReadLen == MBUFSIZE)
	{
		FileRead(&FR);
		crc	= Crc16(crc,FileCrcBuf,FR.odwReadLen);
		FR.idwOffset += MBUFSIZE;
	}
	return crc;
}

DWORD WeiHu_SearchOneFrame(HPARA hBuf,DWORD dwLen)
{
BYTE *pBuf=(BYTE *)hBuf;
WORD NeedSumLen;
WORD FrameLen;
DWORD Rc;
BYTE SumRemote,SumLocal;
WORD SumOffset;
BYTE *p;
TSysCfg *pSysCfg=&gSysCfg;
TWeiHu *pWeihu=(TWeiHu *)GethApp();
TRxFm  *pRxdFm=(TRxFm *)pBuf;

    if (dwLen<MIN_RXDFM_SIZE)
		return FM_LESS;
	//寻找帧头，若不在位置0，则返回下次进来时所要抛弃的值
    Rc=SearchHead2(pBuf,dwLen,0,SOH1,1,SOH2);
    if(Rc)
		return FM_ERR|Rc;
    FrameLen=W68K(pRxdFm->wLen);
    if(FrameLen>MAX_RXDFM_SIZE)
		return FM_ERR|1;
	if (FrameLen < MIN_RXDFM_SIZE)
		return FM_ERR|1;
    if((DWORD)FrameLen > dwLen)
		return FM_LESS;
    NeedSumLen= FrameLen-1; //FrameLen包括校验码
    SumOffset = FrameLen-1;
    SumRemote = pBuf[SumOffset];//接收到的ＣＲＣ码
    SumLocal  = CheckSum(pBuf,NeedSumLen);
    if(SumLocal!=SumRemote)
		return  FM_ERR|1;
	pWeihu->bWhGangBo=FALSE;
	//判地址
	if(FrameLen>=17)
	{//可能是新报文
		p=pBuf + FrameLen - 11;
		if(p[0]==9 && p[1] == 0xBE && ((p[2] & 0xF0)==0xA0))
		{//是新格式报文，需要校验地址码
			pRxdFm->wLen = W68K((WORD)(W68K(pRxdFm->wLen)-10));
			switch(p[2] & 0x0F)
			{
			case 0: pWeihu->bWhGangBo = TRUE;	break;	//广播
			case 1://需要判地址
				if(pSysCfg->dwCityCode != MDW(0,0,p[4],p[5]))
				{//地址校验不正确
					return  FM_ERR|dwLen;
				}
				if(pSysCfg->dwFKAddr != MW(p[6],p[7]))
				{//地址校验不正确
					return  FM_ERR|dwLen;
				}
				break;
			case 2://不需要判地址
				break;
			}
		}
	}
	if(pRxdFm->Code & 0x80 )//自激的报文.
		return FM_ERR |dwLen;
#if(USE_MIMA)
	pWeihu->dwCount = 0;
#endif
    return FM_OK | dwLen; //返回本帧总长度
}

void WeiHu_RxMonitor(void)
{
TWeiHu *p=(TWeiHu *)GethApp();
TRxFm		*pRxdFm=(TRxFm *)GetRxFm();
BYTE		byCode=pRxdFm->Code;

	if(byCode!=CF_FORMAT)
	{
		p->dwFormatCnt=0;
	}
	else
	{
		p->dwFormatCnt++;
	}
	p->FunCode = byCode;
	switch(byCode)
	{
	case SYS_RESET:		ResetSystem();  break;//系统复位	
	case SYS_INFO :		ViewSysInfo();  break;//查看系统运行信息
	case TIMEREQ:		TimeReq_T();	break;//察看实时时钟(ok)
	case TIMESET:		TimeSet();		break;//对钟(ok)
	case FILE_WRITE :  //不带地址信息的文件下装	
	case FILE_WRITE2:  //带地址信息的文件下装
		WriteFile(byCode);	
		break;//文件下装
	case FILE_READ:		ReadFile();			break;//文件上装
	case FILE_DIR :		DirFile();			break;//目录列表
	case FILE_DEL :		DelFile();			break;//删除文件
	case FILE_WRITE_HEAD: WriteFileHead();	break; //文件下装
	case FILE_WRITE_TAIL: WriteFileTail();	break;//文件下装
	case CF_FORMAT		: CFFormat();			break;
#if(MFUN_GYWATCH)
	case ON_WATCH		: WatchOn();		return;//打开报文监视
	case OFF_WATCH		: WatchOff();		return;//关闭报文监视
	case GET_WATCHDATA	: ReadWatchData();	return;//读监视数据
#endif
		
#if(USE_MIMA)
	case READ_MIMA		: ReadMima();		break;
#endif
	case READ_SYSTEM    : ReadSystem();     break;  //系统信息
	case RENFILE		: RenameFile();		break;
	case FILETIME		: ModiFileTime();   break;
#if(MTP_JC != MJC_NULL)
	case ZHENGDING		: ZhengDing();		break;
#endif		
	case METERNO_R		: MeterNoRead();	break;
	case METERNO_W		: MeterNoWrite();	break;	
	case TRACEINFO      : TraceInfo();		break; //..终端信息
	default				: Tx_UnKnow();		break;
	}	
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WH_RxH
//	函数功能 : 获取接收报文的有效数据域
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月11日
//	返 回 值 : void*  接收报文的有效数据域
//	参数说明 : void
///////////////////////////////////////////////////////////////
void* WH_RxH(void)
{
TRxFm	*pRxdFm=(TRxFm *)GetRxFm();

	return (void*)&pRxdFm[1];
}

void ResetSystem(void)
{
BYTE *p=(BYTE*)WH_RxH();

	if(p[0])
	{//安全模式
		outdw(MREG_RST_CNT,1000);
		Trace("复位后进入安全模式");
	}
	if(p[1])
	{
		outdw(MREG_RST_CNT,0);//清异常复位记数
		Trace("清除实时数据库");
	}
	SystemReset("复位命令");
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ViewSysInfo
//	函数功能 : 相看运行信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月11日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void ViewSysInfo()
{
TPDW* pR=(TPDW*)WH_RxH();
DWORD dwReadPtr=DW68K(pR->aV[0]);
BYTE* pT=(BYTE*)WH_TxH(SYS_INFO,VERSION_01);
WORD wLen = ReadLogInfo(dwReadPtr,pT);	

	WH_TxT(wLen);
}

void TimeSet(void)
{
TRXTM *pR=(TRXTM *)WH_RxH();
BYTE *pT=WH_TxH(TIMESET,VERSION_01);
TTime SysTime;
TPort *pPort=(TPort *)GethPort();
BYTE byInt = 0;
static DWORD dwOldSetTime=0;
DWORD dwNowSec=indw(MREG_Y2KSECS);

	SysTime.wYear = W68K(pR->wYear);
	SysTime.Mon =pR->Mon;
	SysTime.Day = pR->Day;
	SysTime.Hour =pR->Hour;
	SysTime.Min =pR->Min;
	SysTime.Sec =pR->Sec;
	SysTime.wMSec = W68K(pR->wMSec);
	if(pPort->byPhyNo == PORT_INFRARED) //zhj 2014.6.7 红外口对时间隔必须大于60秒
	{
		if((dwNowSec > dwOldSetTime) && ((dwNowSec-dwOldSetTime) < 60))
			return;
	}
	if(SetTime(&SysTime))
	{
		*pT=TRUE;
		gbyLcdTrace = BIT3;
		bTraceShow = TRUE;
		if(pPort->byPhyNo == PORT_INFRARED) //zhj 2014.6.7 记录红外口上1次对时时间
			dwOldSetTime = indw(MREG_Y2KSECS);
	}
	else
		*pT=FALSE;
	if(pPort->byPhyNo == PORT_232WEIHU) //140714 wbw 维护口不闪屏
	{
		bTraceShow = FALSE;
		gbyLcdTrace = 0;
	}
	else if(bTraceShow)
	{
		bTraceShow = FALSE;
		while(byInt<30)   //140714 wbw 闪屏时间长一点保证能看清
		{
			if(BackLightIsOn())
				CloseBackLight();
			else
				OpenBackLight();
			MySleep(500);
			byInt++;
		}
	}
	OpenBackLight();
	if(pPort->byPhyNo == PORT_INFRARED) 
		return;
	WH_TxT(1);
}

void WriteFile(BYTE byCode)
{
TTXWF    *pT=(TTXWF*)WH_TxH(FILE_WRITE,VERSION_02);
TRXWF    *pR=(TRXWF*)WH_RxH();
TRxFm	*pRxdFm=(TRxFm *)GetRxFm();
char	FileName[13];
char	FileTempName[13];
TFileWrite	pW;
DWORD	WriteErr;
TGetFileLen FL;
char szFullTempName[80];
	
	memcpy(FileName,	pR->Name,12);
	memcpy(FileTempName,pR->Name,12);
	FileName[12] = 	FileTempName[12] = 0;
	//未作错误处理。
	FileTempName[0] = '~';
	GetFileFullName(FileTempName,szFullTempName);
	pW.iszName = szFullTempName;
	//读文件偏移量
	pW.idwOffset=DW68K(pR->dwOffset);
	//计算本次写文件的长度
	pW.idwBufLen=W68K(pRxdFm->wLen);
	if(byCode==FILE_WRITE2)
	{//带地址信息的报文
		pW.idwBufLen -= 10; //去除10个字节的扩展信息
	}
	if(pW.idwBufLen < 23)//规约头尾7、文件名12、偏移量4
	{
		pW.idwBufLen = 0;
	}
	else
	{
		pW.idwBufLen = pW.idwBufLen-23;
	}
	pW.ipvBuf = pR->Buf;
	//写文件
	WriteErr = FileWrite(&pW);
	FL.iszName = pW.iszName;
	GetFileLen(&FL);
	strcpy(pT->Name,FileName);
	pT->dwLen = DW68K(FL.odwLen);
	pT->wErrID = W68K((WORD)WriteErr);

	//发送返回报文
	//写文件名
	//写已接收的长度
	WH_TxT(sizeof(TTXWF));
}

void ReadFile(void)
{
TWeiHu *p=(TWeiHu *)GethApp();
TRXRF  *pR=(TRXRF*)WH_RxH();
DWORD dwOffset=DW68K(pR->dwOffset);
TRxFm	*pRxdFm=(TRxFm *)GetRxFm();
BYTE Ver=pRxdFm->Version; 
TGyCfg *pGyCfg;

	memcpy(p->FileName,pR->Name,12);
	p->FileName[12]=0;
	if(Ver==2)
	{
		if(p->dwOffset - dwOffset < 1024)
			return;
	}
	p->dwOffset = dwOffset;
	pGyCfg=GetGyCfg();	
	if(!pGyCfg->wTxdLeftBytes)
	{//没在自动发送
		ReadFile_T(Ver);
	}
}

void DirFile(void)
{
char DirName[80];
WORD wDirOffset,wLen,FrameLen,i;
TRxFm *pRxdFm=(TRxFm *)GetRxFm();
BYTE *pData=(BYTE*)&pRxdFm[1];

	//读目录序号
	wDirOffset = MW(pData[0],pData[1]);
	pData += 2;
	FrameLen=W68K(pRxdFm->wLen);
	wLen = FrameLen-9;
	if(wLen>=30)
		return;
	for(i=0;i<wLen;i++)
	{
		DirName[i] = pData[i]; 
	}
	DirName[i] = 0;
	DirFile_T(DirName,wDirOffset);
}

void DelFile(void)
{
BYTE *pRc=(BYTE *)WH_TxH(FILE_DEL,VERSION_01);
char DirName[80]=DATA_PATH;
WORD wLen,FrameLen,i,j;
BYTE ErrorFlag;
TRxFm *pRxdFm=(TRxFm *)GetRxFm();
BYTE *pData=(BYTE*)&pRxdFm[1];
	
	FrameLen=W68K(pRxdFm->wLen);
	wLen = FrameLen-7;
	if(wLen>=50)
		return;
	j	= strlen(DirName);
	for(i=0;i<wLen;i++)
	{
		if(pData[i] == '\\')
			pData[i]	= '/';
		DirName[i+j] = pData[i]; 
	}
	DirName[i+j] = 0;
	ErrorFlag = (BYTE)FileDelete(DirName);
	*pRc = ErrorFlag;
	WH_TxT(1);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RenameFile
//	函数功能 : 文件重命名
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2005年2月1日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void RenameFile(void)
{
BYTE *pRc=(BYTE *)WH_TxH(RENFILE,VERSION_01);
char	OldName[30];
char    NewName[30];
WORD	wLen,FrameLen,i,j;
BYTE	ErrorFlag;
TRxFm		*pRxdFm=(TRxFm *)GetRxFm();
BYTE		*pData=(BYTE*)&pRxdFm[1];
	
	FrameLen=W68K(pRxdFm->wLen);
	wLen = FrameLen-7;
	if(wLen>=60)
		return;
	
	for(i=0;i<wLen;i++)
	{
		OldName[i] = pData[i];
		if(pData[i]==0)
			break;
	}
	OldName[i++] = 0;

	j = 0;
	for(;i<wLen;i++)
		NewName[j++] = pData[i];
	NewName[j] = 0;

	ErrorFlag = (BYTE)FileRename(OldName,NewName);
	
	*pRc = ErrorFlag;
	WH_TxT(1);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ModiFileTime
//	函数功能 : 修改文件的时间
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2005年2月1日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ModiFileTime(void)
{
BYTE *pRc=(BYTE *)WH_TxH(FILETIME,VERSION_01);
char	FileName[30];
WORD	wLen,FrameLen,i;
TTime	pTime;
TRxFm		*pRxdFm=(TRxFm *)GetRxFm();
BYTE		*pData=(BYTE*)&pRxdFm[1];
	
	FrameLen=W68K(pRxdFm->wLen);
	wLen = FrameLen-7;
	if(wLen>=60)
		return;
	
	for(i=0;i<wLen;i++)
	{
		FileName[i] = pData[i];
		if(pData[i]==0)
			break;
	}
	FileName[i++] = 0;
	pTime.wYear = ((pData[i]<<8) + pData[i+1]);
	i+=2;
	pTime.Mon = pData[i++];
	pTime.Day = pData[i++];
	pTime.Hour = pData[i++];
	pTime.Min = pData[i++];
	pTime.Sec = pData[i++];
//	ErrorFlag = (BYTE)FileSetTime(FileName,&pTime);
	*pRc = 0;//.ErrorFlag;
	WH_TxT(1);
}

void WriteFileHead(void)
{
TRXWFH *pR=(TRXWFH *)WH_RxH();
char  FileName[13];
char  FileTempName[13];
DWORD		dwOffset;
TFileInfo	MyFile,RecFile;
TFileWrite	FileW;
BOOL		FileChange,FileCreateFlag;
char szFullName[80];
char szFullTempName[80];

	//读12字节的文件名
	memcpy(FileName,pR->Name,12);
	memcpy(FileTempName,pR->Name,12);

	FileName[12] = FileTempName[12] = 0;

	FileTempName[0] = '~';
	GetFileFullName(FileName,szFullName);
	GetFileFullName(FileTempName,szFullTempName);
	
	RecFile.FileLen = DW68K(pR->dwLen);
	RecFile.Time.wYear = W68K(pR->wYear);
	RecFile.Time.Mon = pR->Mon;
	RecFile.Time.Day = pR->Day;
	RecFile.Time.Hour = pR->Hour;
	RecFile.Time.Min = pR->Min;
	RecFile.Time.Sec = pR->Sec;
	RecFile.Time.wMSec = 0;
	
	if(CompareFile(szFullName,&RecFile))
	{//需要接收的文件 与 实际文件相同
		WriteFileHead_T(szFullName,RecFile.FileLen);
		return;
	}
	
	FileCreateFlag = TRUE;  //若无该文件，则需要创建
	if(FileGetInfo(szFullTempName,&MyFile))
	{//该文件存在
		FileChange = FALSE;
		FileCreateFlag = FALSE;
		if(MyFile.FileLen > RecFile.FileLen)
		{//临时文件长度 > 实际要传的文件长度
			FileChange = TRUE;
		}
		MyFile.Time.wMSec = 0;
		dwOffset = MyFile.FileLen;
		if(FileChange)
		{
			FileDelete(szFullTempName);  //删除该临时文件
			FileCreateFlag = TRUE;
		}
	}
	if(FileCreateFlag)
	{//创建一个文件
		FileW.iszName = szFullTempName;
		FileW.ipvBuf = &FileW;
		FileW.idwBufLen = 0;
		FileW.idwOffset = 0;
		FileWrite(&FileW);
		dwOffset = 0;
	}
	WriteFileHead_T(FileName,dwOffset);
}

// byErrflag = 0	正确
// byErrflag = 1	长度不相等
// byErrflag = 2	创建时间不等
// byErrflag = 3	校验不正确
// byErrflag = 4	打不开文件
void WriteFileTail(void)
{
TRXWFT *pR=(TRXWFT *)WH_RxH();
//int fb;
BYTE		byErrflag;
char		FileName[13];
char		FileTempName[13];
WORD		wRecCRC;
TFileInfo	MyFile,RecFile;
char szFullName[80];
char szFullTempName[80];	
//char Cmd[80];

	//读12字节的文件名
	memcpy(FileName,pR->Name,12);
	memcpy(FileTempName,pR->Name,12);

	FileName[12] = FileTempName[12] = 0;
	FileTempName[0] = '~';

	GetFileFullName(FileName,szFullName);
	GetFileFullName(FileTempName,szFullTempName);
	RecFile.FileLen = DW68K(pR->dwLen);
	RecFile.Time.wYear = W68K(pR->wYear);
	RecFile.Time.Mon = pR->Mon;
	RecFile.Time.Day = pR->Day;
	RecFile.Time.Hour = pR->Hour;
	RecFile.Time.Min = pR->Min;
	RecFile.Time.Sec = pR->Sec;
	RecFile.Time.wMSec = 0;

	wRecCRC = W68K(pR->wCRC);

	if(CompareFile(szFullName,&RecFile))
	{//需要接收的文件 与 实际文件相同
		if(Crc_File(szFullName) == wRecCRC)
		{
			WriteFileTail_T(FileName,0);
			return;
		}
	}
	byErrflag = 4;
	if(FileGetInfo(szFullTempName,&MyFile))
	{//该文件存在
		byErrflag = 0;
		MyFile.Time.wMSec = 0;
		if(MyFile.FileLen != RecFile.FileLen)
		{//临时文件长度 != 实际要传的文件长度
			byErrflag = 1;
		}
	//	else if(!TTimeCompare(&RecFile.Time,&MyFile.Time))
	//	{
	//		byErrflag = 2;
	//	}
		else if(Crc_File(szFullTempName) != wRecCRC)
		{
			byErrflag = 3;
		}
		
		if(byErrflag)
		{//有错误
			FileDelete(szFullTempName);  //删除该临时文件
		}
		else
		{//校验正确，把临时文件转为正式文件
			FileDelete(szFullName);
			FileRename(szFullTempName,szFullName);
			if(strcmp(FileName,FILE_UPDATE".gz") == 0)
			{
 			#if(!MOS_MSVC)	
				FileDelete("/DF6203FS/UPDATE/"FILE_UPDATE);
 				system("gzip -d /DF6203FS/UPDATE/"FILE_UPDATE".gz");				
				chmod("/DF6203FS/UPDATE/"FILE_UPDATE,S_IRWXU|S_IRWXG|S_IRWXO);
			#endif
			}
		}
	}
	else
		FileDelete(szFullName);
	WriteFileTail_T(FileName,byErrflag);
}

BOOL TTimeCompare(TTime *a,TTime *b)
{
	if(a->Sec != b->Sec)
		return FALSE;
	if(a->Min != b->Min)
		return FALSE;
	if(a->Hour != b->Hour)
		return FALSE;
	
	if(a->wMSec != b->wMSec)
		return FALSE;

	if(a->Day != b->Day)
		return FALSE;
	if(a->Mon != b->Mon)
		return FALSE;
	if(a->wYear != b->wYear)
		return FALSE;
	return TRUE;
}


BOOL CompareFile(char *FileName,TFileInfo *pFI)
{//文件比较
	TFileInfo	ThisFile;
	
	if(FileGetInfo(FileName,&ThisFile))
	{//该文件存在
		if(ThisFile.FileLen != pFI->FileLen)
		{//文件长度 不相等
			return FALSE;
		}
		ThisFile.Time.wMSec = 0;
		if(!TTimeCompare(&ThisFile.Time,&pFI->Time))
		{
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;	//文件不存在
}

#if(MFUN_GYWATCH)
void WatchOn(void)
{
TRXWATCH *pR=(TRXWATCH *)WH_RxH();
DWORD dwPortID;
DWORD dwDevAddr;
WORD wExDevAddr;
BYTE byFlag;
	
	//取出端口ID号
	dwPortID = DW68K(pR->dwPortID);
	
	//取出端口ID号
	dwDevAddr = DW68K(pR->dwDevAddr);
	wExDevAddr = W68K(pR->wExDevAddr);
	
	//取出监视标志
	byFlag = pR->Ctrl;
	
	SetWatch(dwPortID,dwDevAddr,wExDevAddr,byFlag);
	
    WH_TxH(ON_WATCH,VERSION_01);
	WH_TxT(0);
}

void WatchOff(void)
{
	WH_TxH(OFF_WATCH,VERSION_01);	
	CancelWatch();
	WH_TxT(0);
}

void ReadWatchData(void)
{
BYTE *pBuf=(BYTE*)WH_TxH(GET_WATCHDATA,VERSION_01);
WORD wWptr= (WORD)ReadWatch(pBuf,512);

	WH_TxT(wWptr);
}
#endif

void CFFormat(void)
{
TWeiHu *p=(TWeiHu *)GethApp();
TPort *pPort=(TPort *)GethPort();
TRxFm	*pRxdFm=(TRxFm *)GetRxFm();
BYTE *pBuf=(BYTE*)&pRxdFm[1];
BYTE ErrFlag;
BYTE *pRc=WH_TxH(CF_FORMAT,VERSION_01);

	if(pPort == gpPort)
	{//只许主维护口格式化
		ErrFlag = (BYTE)Format(pBuf[0]);
#if(MUSER == MAR_JIANG_SU)
		InitPara(4);
#else
		InitPara(3);
#endif
	}
	else
	{
		if(p->dwFormatCnt<5)	//非主维护口，需连续5次复位命令才可确认
			ErrFlag=1;
		else
			ErrFlag = (BYTE)Format(pBuf[0]);
	}
	*pRc = ErrFlag;
	WH_TxT(1);
}

#if(USE_MIMA)
void ReadMima(void)
{
TRxFm		*pRxdFm=(TRxFm *)GetRxFm();
BYTE		*pData=(BYTE*)&pRxdFm[1];
char		UserName[12];
char		UserPass[9];
WORD		FrameLen,wLen,i;
	
	FrameLen=W68K(pRxdFm->wLen);
	wLen = FrameLen-7;
	for(i=0;i<11;i++)
	{
		UserName[i] = pData[i]; 
	}
	UserName[i] = 0;
	
	for(i=0;i<8;i++)
	{
		UserPass[i] = pData[11+i]; 
	}
	UserPass[i] = 0;

	ReadMima_T(UserName, UserPass);
	Trace("用户 %s 登陆",UserName);
}
#endif

///////////////////////////////////////////////////////////////
//	函 数 名 : ReadSystem
//	函数功能 : 读取系统信息的接收处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2004年2月10日
//	返 回 值 : void
//	参数说明 : 
///////////////////////////////////////////////////////////////
void ReadSystem(void)
{
TTXSI *p=(TTXSI *)WH_TxH(READ_SYSTEM,VERSION_03);
DWORD dwAppTime;
WORD wDate,wTime;
TCFInfo CFI;
TTime Time;

	p->AppMode	= 2;
	Time.wYear	= WBcd2Bin(MW(Var.AppInfo[0],Var.AppInfo[1]));
	Time.Mon	= Bcd2Bin(Var.AppInfo[2]);
	Time.Day	= Bcd2Bin(Var.AppInfo[3]);
	Time.Hour	= Bcd2Bin(Var.AppInfo[4]);
	Time.Min	= Bcd2Bin(Var.AppInfo[5]);
	Time.Sec	= 0;
	Time.wMSec	= 0;
	wDate		= (Time.wYear%100+20)<<9;
	wDate		+= (Time.Mon)<<5;
	wDate		+= Time.Day;	
		
	wTime		= Time.Hour<<11;
	wTime		+= Time.Min<<5;
	
	dwAppTime	= MDW2(wDate,wTime);
	p->dwAppTime = DW68K(dwAppTime);

#if(MT_MODULE==MT_DF6203_FK)
	p->MachineID = '3';
#elif(MT_MODULE==MT_DF6204)
	p->MachineID = '4';
#elif(MT_MODULE==MT_DF6203_JZQ)
	p->MachineID = '5';
#else
	p->MachineID = 'A';
#endif
	p->MSMode =1;
	
	memset(&CFI,0,sizeof(TCFInfo));
	GetCFInfo(&CFI);
	p->FatType = CFI.FatType;
	p->dwCFBad  = DW68K(CFI.dwBadBytes);

	p->dwCFFree = DW68K(CFI.dwFreeBytes);
	p->dwCFUsed = DW68K(CFI.dwUsedBytes); 
	
	//zhj 2014.6.5
	p->dwAppVer = DW68K(MVER_SOFTWARE);
	p->HWType	= (BYTE)MT_HARDTYPE;

	p->dwNvUsed = DW68K(gdwNvNeed);
	p->dwRamUsed= DW68K(gdwMemNeedHT); //暂不显示
	
	p->Chk		= 0;//.(BYTE)(indw(MREG_CHKRESULT));

	p->OEMID	= MOEM;
	memset(p->CPUID,0,9);
	p->AreaID	= MUSER;
	p->byBiosVer = 10;
	p->byHzType = CCHAR_W(0);
	memset(p->bySysInfo,0,16);
	//终端配置扩展
	switch(MTP_JC)
	{
	default: break;
	case MJC_33:	p->bySysInfo[0] |= 0x10;	break;
	case MJC_34_220:
	case MJC_34_57:	p->bySysInfo[0] |= 0x20;	break;
	}
	switch(LCD_DRV)
	{
	default: break;
	case LCD_DRV_160X160_1698:	p->bySysInfo[0] |= 0x02;break;
	case LCD_DRV_160X160_7529:	p->bySysInfo[0] |= 0x03;break;
	}
	switch(MTP_JC)
	{
	default: break;
	case MJC_33:	p->bySysInfo[0] |= 0x10;	break;
	case MJC_34_57:
	case MJC_34_220:p->bySysInfo[0] |= 0x20;	break;
	}	
	p->bySysInfo[1] <<= 4;
	p->bySysInfo[1] |= MAX_CAP_NUM;
	p->bySysInfo[2] |= MAX_PULSE_INPUT;
	p->bySysInfo[2] <<= 4;
	p->bySysInfo[2] |= MAX_YX_INPUT;
	p->bySysInfo[3] |= YX_DOOR;
	switch(MT_MODULE)
	{
	default:
	case MT_DF6203_FK:break;
	case MT_DF6204:
		p->bySysInfo[4] |= 0x10;
		break;	
	}
#if(SCI_FLAG == 0x60)
	p->bySysInfo[6] |= BIT7;
#endif
	p->bySysInfo[6] |= (RS232_BAUD/1200);
	
	p->bySysInfo[7] = FLASH_SAVE_DAYS;

	p->bySysInfo[8] |= (MP_STARTNO << 6);
	p->bySysInfo[8] |= MAX_MP_NUM;

	p->bySysInfo[9] = PULSE_CONST/100;
	
#if(MD_GB2008)
	p->bySysInfo[10] = 0x30;
#elif(MD_CSG2015)
	p->bySysInfo[10] = 0x50;
#else
	p->bySysInfo[10] = 0x00;
#endif
	switch(SCIBAUD)
	{
	default:
	case 9600:p->bySysInfo[11] |= BIT0;break;
	case 1200:p->bySysInfo[11] |= BIT1;break;
	case 19200:p->bySysInfo[11] |= BIT2;break;
	}
	WH_TxT(sizeof(TTXSI));
}

void Tx_UnKnow(void)
{
	WH_TxH(WH_UNKNOW,VERSION_01);
	WH_TxT(0);
}

#if(MTP_JC != MJC_NULL)
///////////////////////////////////////////////////////////////
//	函 数 名 : ZhengDing
//	函数功能 : 交流采样整定
//	处理过程 : 
//	备    注 : 
//	作    者 : bst
//	时    间 : 2008年11月13日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
static BYTE gbyLcdJiaoCha = 0;
static BYTE gbySampleTrace = 0;
void ZhengDing(void)
{
TRXZD *pR=(TRXZD *)WH_RxH();
TTXZD *pT=(TTXZD *)WH_TxH(ZHENGDING,VERSION_01);
BYTE byInd=0;	
BOOL gbyChongFubz=0;
TPort *pPort=(TPort *)GethPort();

	pT->dwDevID = pR->dwDevID;
	gbyLcdTrace = 0;         //..不用弹出界面，就别置位了，否则会弹出其他界面  zsm 160107
	switch(pR->byMode)
	{
	case 1://增益整定    2.5A 0度
		if(gbySampleTrace == BIT2)
		{
			gZhengDing.byMode =1;
			gZhengDing.byStatus =0;
			pT->byMode	= pR->byMode;
			gCalibrate	= 0x11;
			gbySampleTrace = BIT0;
			stdU[0]	= NEW_CAL_VOL*1000;
			stdU[1]	= NEW_CAL_VOL*1000;
			stdU[2]	= NEW_CAL_VOL*1000;
			stdI[0]	= NEW_CAL_I;
			stdI[1]	= NEW_CAL_I;
			stdI[2]	= NEW_CAL_I;
			stdP[0]	= (NEW_CAL_VOL*NEW_CAL_I);
			stdP[1]	= stdP[0];
			stdP[2]	= stdP[0];
			stdQ[0]	= 0;
			stdQ[1]	= 0;
			stdQ[2]	= 0;
		}
		else
		{
			gbyChongFubz =1;
		}
		break;
	case 2://角度整定	2.5A 0度     1A 0度//条件:上次为增益整定，这次电流大于2A
		if(((gbySampleTrace == BIT0)&&(RamDBase.RemoteData.I[0][0] > ANGLE_CUR_L)&&(gbyLcdJiaoCha==0))
			||((gbySampleTrace == BIT1)&&(RamDBase.RemoteData.I[0][0] < ANGLE_CUR_L)&&(gbyLcdJiaoCha==0)))	
		{
			gZhengDing.byMode	= 2;
			gZhengDing.byStatus = 0;
			pT->byMode			= pR->byMode;
			gCalibrate		    = 0x12;
			gbySampleTrace		    = BIT1;
			stdU[0]	= NEW_CAL_VOL*1000;
			stdU[1]	= NEW_CAL_VOL*1000;
			stdU[2]	= NEW_CAL_VOL*1000;
			if(gbyLcdJiaoCha == 0)
			{//采用标准yuan整定
				stdI[0]	= NEW_CAL_I;
				stdI[1]	= NEW_CAL_I;
				stdI[2]	= NEW_CAL_I;
			}
			else
			{
				stdI[0]	= CAL_I_L;
				stdI[1]	= CAL_I_L;
				stdI[2]	= CAL_I_L;
			}
			stdP[0]	= (NEW_CAL_VOL*stdI[0])>>1;
			stdP[1]	= stdP[0];
			stdP[2]	= stdP[0];
			stdQ[0]	= (NEW_CAL_VOL*stdI[0]*866)/1000;
			stdQ[1]	= stdQ[0];
			stdQ[2]	= stdQ[0];
			gbyLcdJiaoCha++;
		}
		else
		{
			gbyChongFubz =1;
		}
		break;
	case 11: //带电压、电流、功率整定（标准表）
		if(gZhengDing.byStep == 0x5A)
		{
			gZhengDing.byStep	= 1;
			gZhengDing.byMode	= 11;
			gZhengDing.byStatus = 0;
			pT->byMode	= pR->byMode;
			gCalibrate	= 0x11;
			gbyLcdTrace = BIT0;
			stdU[0]		= pR->dwUa;
			stdU[1]		= pR->dwUb;
			stdU[2]		= pR->dwUc;
			stdI[0]		= pR->dwIa;
			stdI[1]		= pR->dwIb;
			stdI[2]		= pR->dwIc;
			stdP[0]		= pR->dwPa;
			stdP[1]		= pR->dwPb;
			stdP[2]		= pR->dwPc;
			stdQ[0]		= pR->dwQa;
			stdQ[1]		= pR->dwQb;
			stdQ[2]		= pR->dwQc;
		}
		else
		{
			gbyChongFubz =1;
		}
		break;
	case 12://大电流角度整定（标准表）
		if(gZhengDing.byStep == 1)	
		{
			gZhengDing.byStep	= 2;
			gZhengDing.byMode	= 12;
			gZhengDing.byStatus = 0;
			pT->byMode			= pR->byMode;
			gCalibrate		    = 0x12;
			gbyLcdTrace		    = BIT1;
			stdU[0]		= pR->dwUa;
			stdU[1]		= pR->dwUb;
			stdU[2]		= pR->dwUc;
			stdI[0]		= pR->dwIa;
			stdI[1]		= pR->dwIb;
			stdI[2]		= pR->dwIc;
			stdP[0]		= pR->dwPa;
			stdP[1]		= pR->dwPb;
			stdP[2]		= pR->dwPc;
			stdQ[0]		= pR->dwQa;
			stdQ[1]		= pR->dwQb;
			stdQ[2]		= pR->dwQc;
			gbyLcdJiaoCha++;
		}
		else
		{
			gbyChongFubz = 1;
		}
		break;
	case 22://小电流角度整定（标准表）
		if(gZhengDing.byStep == 2)	
		{
			gZhengDing.byStep	= 3;
			gZhengDing.byMode	= 22;
			gZhengDing.byStatus = 0;
			pT->byMode	= pR->byMode;
			gCalibrate	= 0x22;
			gbyLcdTrace	= BIT1;
			stdU[0]		= pR->dwUa;
			stdU[1]		= pR->dwUb;
			stdU[2]		= pR->dwUc;
			stdI[0]		= pR->dwIa;
			stdI[1]		= pR->dwIb;
			stdI[2]		= pR->dwIc;
			stdP[0]		= pR->dwPa;
			stdP[1]		= pR->dwPb;
			stdP[2]		= pR->dwPc;
			stdQ[0]		= pR->dwQa;
			stdQ[1]		= pR->dwQb;
			stdQ[2]		= pR->dwQc;
			gbyLcdJiaoCha++;
		}
		break;
	case 3://增益整定(15mA)				清参  //2012.3.14
		gZhengDing.byMode	= 3;
		gZhengDing.byStep	= 0x5A;
		gZhengDing.byStatus = 0;
		pT->byMode		= pR->byMode;
		gCalibrate		= 0x21;
		gbySampleTrace		= BIT2;
		gbyChongFubz	= 0;
		break;
	case 4://角度整定(150mA)			CT整定 南网 160106
		gZhengDing.byMode = 4;
		gZhengDing.byStatus = 0;
		pT->byMode		= pR->byMode;
		gCalibrate		= 0x22;		
		gbyLcdJiaoCha	= 0 ;
		gbyChongFubz	= 0;
		break;
	case 0://查询
		if(gCalibrate == 0)
			pT->byMode = gZhengDing.byMode | 0x80;//..gZhengDing.byStatus;
		else
			pT->byMode = 0;
		gbyChongFubz	= 1;
		break;
	}    
	if(pPort->byPhyNo == PORT_232WEIHU) //140714 wbw维护不需要闪屏
	{
		if(gbyChongFubz==0)
			bTraceShow=FALSE;
	}
	else if(gbyChongFubz==0)
	{	
		bTraceShow=FALSE;
		while ((gCalibrate>0)||(byInd<60) )
		{
			if(BackLightIsOn())
			{
				CloseBackLight();
			}
			else
			{
				OpenBackLight();
			}
			MySleep(500);
			byInd++;
		}
	}
	else
		gbyChongFubz=0;
	OpenBackLight();
	WH_TxT(sizeof(TTXZD)); //140714 wbw不分端口都应答
}
#endif

void MeterNoRead(void)
{
BYTE *pT=(BYTE*)WH_TxH(METERNO_R,VERSION_01);
TMeterPara *pPara=&MeterPara;
	
	memcpy(pT,pPara->FSubPara11.DeviceNo,6); //zhj 2014.6.19
	InvertBuf(6,pT);
	WH_TxT(6);
}

void MeterNoWrite(void)
{
BYTE *pR=(BYTE *)WH_RxH();
BYTE *pT=WH_TxH(METERNO_W,VERSION_01);
BYTE byLen = 0;
DWORD	dwAddr[3]={0};
BOOL bOk = TRUE;
TMeterPara *pPara=&MeterPara;
WORD wOffset;

	memcpy(&pPara->FSubPara11.DeviceNo[0],pR,6); //zhj 2014.6.19
	InvertBuf(6,&pPara->FSubPara11.DeviceNo[0]);
	wOffset		= (WORD)((DWORD)pPara->FSubPara11.DeviceNo-(DWORD)&pPara->WeekStatus);
	WritePara2(wOffset,pPara->FSubPara11.DeviceNo,18);
	pT[0] = 0;
	WH_TxT(1);
	FreshPara(FLAG_SYS);
	paraSaveDaemon(FALSE);
}
void TraceInfo(void)
{
	BYTE *pR=(BYTE *)WH_RxH();
	BYTE *pT=WH_TxH(TRACEINFO,VERSION_01);
	TPortCfg PC;
	TSerialCfg *pSC=&PC.Cfg.SerialCfg;
	TSysCfg *pCfg=&gSysCfg;
/*	int i=0;*/
	UMPCfg Cfg;
// 	DWORD dwAddr;
// 	WORD wAddrEx;
// 	TMP *pMP;
// 	WORD wYear;
// BYTE byInd;
    if (pR[0]==3) //遥信信息
	{
		gbyLcdTrace=BIT3;	
	}
	else if (pR[0]==4) //载波抄表
	{
		gbyLcdTrace=BIT4;	
	}
	else if (pR[0]==10) //关背光
	{
		CloseBackLight();
		return;
	}
	else if (pR[0]==11) //开背光
	{
		OpenBackLight();
		return;
	}
	else
	{
		gbyLcdTrace=0;
	}
	OpenBackLight();
	bTraceShow=FALSE;


}