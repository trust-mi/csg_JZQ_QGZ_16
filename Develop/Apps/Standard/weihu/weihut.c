#include "Flats.h"
#include "weihu.h"
#include "whcode.h"

static void WeiHu_AutoTx(BOOL Flag);
extern DWORD ReadDir(TReadDir *pRD);
void ReadFile_T(BYTE Ver);

void WeiHu_AutoTx(BOOL Flag)
{
TGyCfg *pGyCfg=GetGyCfg();

	pGyCfg->wTxdLeftBytes = Flag?100:0;
}

void WeiHu_TxMonitor(void)
{
TWeiHu *p=(TWeiHu *)GethApp();
	
	if(p->FunCode != FILE_READ)
	{
		p->dwOffset = 0xFFFFFFFF;
		WeiHu_AutoTx(FALSE);
		return;
	}
	if((DWORD)(p->dwOffset - p->dwOldOffset) <MAX_DATA_LEN)
	{//最后一帧
		p->dwOffset = 0xFFFFFFFF;
		WeiHu_AutoTx(FALSE);
		return;
	}
	ReadFile_T(2);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : WH_TxH
//	函数功能 : 报文头处理
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月11日
//	返 回 值 : void* 数据域的指针
//	参数说明 : BYTE byCode, 帧类别
//				BYTE byVersion 该帧版本号
///////////////////////////////////////////////////////////////
void* WH_TxH(BYTE byCode,BYTE byVersion)
{
TTx		*pTx=(TTx *)GetTx();
TTxFm	*pTxFm=(TTxFm *)pTx->pBuf;

	pTx->dwWptr=0;
	pTx->dwRptr=0;
	pTxFm->wStartCode = W68K(0xEB90);
	pTxFm->Code = byCode | 0x80;
	pTxFm->Version=byVersion;
	//保留两个字节的帧长位置
	return &pTxFm[1];
}

void WH_TxT(DWORD dwWptr)
{
TWeiHu *pWeihu=(TWeiHu *)GethApp();
TTx	 *pTx=(TTx *)GetTx();
TTxFm *pTxFm=(TTxFm *)pTx->pBuf;
BYTE *pBuf=(BYTE *)pTx->pBuf;
WORD Len;
BYTE bySum;

	if(pWeihu->bWhGangBo)
	{//维护广播命令标志,是广播命令时，禁止应答
		return;
	}
	dwWptr+=sizeof(TTxFm);
	Len=(WORD)dwWptr+1;
    
	//写帧长度
	pTxFm->wLen = W68K(Len);

    //CRC校验
	bySum = CheckSum(pBuf,dwWptr);
	pBuf[dwWptr++]=bySum;
	pTx->dwWptr=dwWptr;
}

void TimeReq_T(void)
{
TTXTM *pT=(TTXTM *)WH_TxH(TIMEREQ,VERSION_01);
TTime  SysTime;

	GetTime(&SysTime);
	pT->wYear = W68K(SysTime.wYear);
	pT->Mon   = SysTime.Mon; 
	pT->Day   = SysTime.Day ;
	pT->Hour  = SysTime.Hour ;
	pT->Min   = SysTime.Min ;
	pT->Sec   = SysTime.Sec ;
	pT->wMSec = W68K(SysTime.wMSec);
    WH_TxT(sizeof(TTXTM));
}

void ReadFile_T(BYTE Ver)
{
TWeiHu *p=(TWeiHu *)GethApp();
TTXRF *pT = (TTXRF *)WH_TxH(FILE_READ,Ver);
TFileRead   FR;
TGetFileLen FL;
char szFullName[80];

	GetFileFullName(p->FileName,szFullName);
	FL.iszName   = szFullName;
	GetFileLen(&FL);
	FR.iszName   = szFullName;
	FR.idwOffset = p->dwOffset;
	FR.ipvBuf	 = pT->Buf;
	FR.idwBufLen = MAX_DATA_LEN;
	FileRead(&FR);
	memcpy(pT->Name,p->FileName,12);//写文件名
	pT->dwLen = DW68K(FL.odwLen);//写文件总长度
	//写偏移量
	pT->dwOffset = DW68K(p->dwOffset);
	p->dwOldOffset = p->dwOffset;
	p->dwOffset += FR.odwReadLen;
	if(Ver==2)
		WeiHu_AutoTx(TRUE);
	//写文件内容
	WH_TxT((WORD)(FR.odwReadLen + 20));
}

void DirFile_T(char *pFileName,WORD wDirOffset)
{
TTXDIR *p=(TTXDIR*)WH_TxH(FILE_DIR,VERSION_03);
TReadDir	RD;
	
	//写目录序号
	p->wOffset = W68K(wDirOffset);
	RD.iszName = pFileName;
	RD.ipvBuf = p->Buf; 
	RD.idwOffset = wDirOffset;
	RD.idwBufLen = MAX_DATA_LEN;
	RD.odwReadLen = 0;
	ReadDir(&RD);
	WH_TxT((WORD)(RD.odwReadLen+2));
}

void WriteFileHead_T(char *pFileName,DWORD dwOffset)
{
TTXWFH *p=(TTXWFH *)WH_TxH(FILE_WRITE_HEAD,VERSION_02);
//TGetFileLen FL;
//VERSION_01 ： 
//>=  VERSION_02 ： 支持高速下载模式
//>=  VERSION_03 ： 支持带地址的报文高速模式
	
	strcpy(p->Name,pFileName);
	//写文件总长度
	p->dwLen = DW68K(dwOffset);
	WH_TxT(sizeof(TTXWFH));
}

void WriteFileTail_T(char *pFileName,BYTE byErrflag)
{
TTXWFT *p=WH_TxH(FILE_WRITE_TAIL,VERSION_01);
	
	strcpy(p->Name,pFileName);
	p->ErrID = byErrflag;
	WH_TxT(sizeof(TTXWFT));
}

#if(USE_MIMA)
void ReadMima_T(char *UserName,char* UserPass)
{
BYTE		ErrorFlag;
TTXMIMA *pT=(TTXMIMA *)WH_TxH(READ_MIMA,VERSION_01);
TWeiHu *p=(TWeiHu *)GethApp();

	ErrorFlag = 0;
	memset(&p->Destination,0,sizeof(TUserInfo));

	pT->ErrID = ErrorFlag;
	strcpy(pT->Name,p->Destination.szName );
	strcpy(pT->Pwd,p->Destination.PassWord);
	pT->dwCtrl = DW68K(p->Destination.dwCtrl);
    WH_TxT(sizeof(TTXMIMA));
}
#endif
