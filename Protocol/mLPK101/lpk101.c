#include "user.h"
//外部函数
#if(MD_LPK101 == YES)
#include "Flats.h"
#include "lpk101.h"
extern BOOL GetMPNoArrByFPType(WORD *pMPNoArr,DWORD *pCount);//dbf.c
extern WORD GetMPNoByAddr(DWORD dwAddr,WORD wAddrEx);//InitMPs.c
extern BOOL DataReverse(BYTE * pSrcData,DWORD dwSize);//CSG2015Func.c
extern BOOL CSGAlmIsCheck(BYTE byAlmNo);
extern void csgWriteAlm(WORD wMPNo,TCsgAlm *pAlm);


static BOOL Init( void );
static void RxMonitor( void );
static void TxMonitor( void );
static DWORD SearchOneFrame( HPARA hBuf, DWORD dwLen );

const BYTE addrCall_Cmd[] = {0x68,0x03,0x03,0x68,0x09,0xFF, 0xFF,0x07,0x16};						//地址招测指令
const BYTE addrSet_Cmd[]  = {0x68,0x06,0x06,0x68,0x0A,0x00,0x00,0x00,0x00,0x00,0x00,0x16 };			//地址设置指令
const BYTE RLR_Cmd[]      = {0x10,0x49,0x00,0x00,0x49,0x16};										//复位链路指令

static BOOL AddrSetNeeded;																			//用于设置与判别是否要设置地址
static BYTE _FIndStatus = 0;
static void DQClr(TLPK101 *p);
static BOOL TimePermitTx(TLPK101 *p);
static BOOL IsParaProcessing(TLPK101 *p);
static BOOL CMDcopy(TTx *pTx,const BYTE cmd[],int size);
static BOOL FIndicatorAddrSet(TLPK101 *p,TTx *pTx);
static void FIndicatorParaSet(TLPK101 *p,TTx *pTx);
static void FIndicatorParaCall(TLPK101 *p,TTx *pTx);
static void SummaryCallTx(TLPK101 *p,TTx *pTx);
static void SummaryCallRx(TLPK101 *p,void *pRx);
static BOOL FIndicatorParaRx(BYTE byFlag,TLPK101 *p,TRx *pRx);
static void FIndicatorExceptionJudge(TLPK101 *p,WORD wCmpMPNo);
static WORD GetwMPNoByInAddr(TLPK101 *p,BYTE byI);

void TK_LPK101(void )
{
	StdTaskEntry(Init, sizeof(TLPK101));
}

BOOL Init(void)
{
TGyCfg *pGyCfg = GetGyCfg();

	pGyCfg->wGyMode			= MGYM_SYS_MASTER;
	pGyCfg->wMinDevNum		= 0;
	pGyCfg->wRxdBufSize		= MAX_RXLPK101FM_SIZE;
	pGyCfg->wTxdBufSize		= MAX_TXLPK101FM_SIZE;
	pGyCfg->wTxdIdleTime	= 1000;	
	pGyCfg->wCommIdleTime	= 2000;	
	pGyCfg->wRxDelayMax		= 3500;
	
	AddrSetNeeded = FALSE;
	if(GY_Init() !=TRUE)
		return FALSE;
	//在这里注册规约的各种回调函数
	Register(MGYF_SEARCHONFRAME,(HPARA)SearchOneFrame);
	Register(MGYF_RXMONITOR,(HPARA)RxMonitor);
	Register(MGYF_TXMONITOR,(HPARA)TxMonitor);
	return TRUE;
}
DWORD SearchOneFrame( HPARA hBuf, DWORD dwLen )
{
TLPK101 *p = (TLPK101* )GethApp();
BYTE *pBuf=(BYTE*)hBuf;
DWORD dwFrameSize = 0;;
	
	switch(p->ModuleSta)
	{
	case MODULE_ADDR_CALL:
		{
			dwFrameSize = dwLen;
			if((pBuf[0] != 0x55)
				&&(pBuf[1]!= 0xBB))
			{
				p->ModuleSta = RLINK_RESET;
				return FM_ERR|dwLen;
			}
		}
		break;
	case MODULE_ADDR_SET:
	case FINDICATOR_ADDR_CALL:
	case FINDICATOR_ADDR_SET:
	case RLINK_QUERY:
	case RLINK_RESET:
	case FINDICATOR_PARA_CALL:
	case FINDICATOR_PARA_SET:
		{
			dwFrameSize = dwLen;
		}
		break;
	case SUM_CALL:
		{//总召的数据一般会在3帧以上,所以就第一帧判
			if (STA_START == p->SumCallSta)
			{
				if((pBuf[0] != 0x68)
					&&(pBuf[3]!=0x68))
				{//头不对丢弃全部
					return FM_ERR|dwLen;
				}
				if(pBuf[pBuf[1]+4] != CheckSum(&pBuf[4],pBuf[1]))
				{//校验和不对丢弃此帧
					return FM_ERR|(pBuf[1]+6);
				}
				//当前帧长	
			}
			dwFrameSize = dwLen;
		}
		break;
	case REMOTE_CTRL:
		break;
		default:
			break;
	}
	return FM_OK|dwFrameSize;
}

void RxMonitor(void)
{
TLPK101 *p = (TLPK101* )GethApp();
TRx *pRx = GetRx();
BYTE *pHead;

	switch(p->ModuleSta)
	{
	case MODULE_ADDR_CALL:
		{
		DWORD dwSAddrSelf;
			//本来使用原地址
			memcpy(&p->wModuleAddr,&pRx->pBuf[2],2);
			sys_SysParaRead(BIT6, &dwSAddrSelf );
			//终端地址不为0
			if(dwSAddrSelf!=0)
			{//使用终端地址后2位作为基站地址
				memcpy(&p->wModuleAddr,&dwSAddrSelf,2);
			}
			memcpy(&p->wModuleRTime,&pRx->pBuf[4],2);
			if (p->wModuleRTime < 0x28)
			{//复位时间小于40秒
				
				p->wModuleRTime = 0x28;
				return;
			}
			p->ModuleSta = MODULE_ADDR_SET;
		}
		break;
	case MODULE_ADDR_SET:
		p->ModuleSta = FINDICATOR_ADDR_SET;
		break;
	case FINDICATOR_ADDR_SET:
		{
			p->ModuleSta = FINDICATOR_PARA_CALL;
		}
		break;
	case FINDICATOR_PARA_CALL:
		{	
			if(FIndicatorParaRx(1,p,pRx))
			{
				p->byProcIndex++;
				if(p->byProcIndex>=p->dwFICnt)
				{
					if(p->byParaUnSetFlag)
						p->ModuleSta = FINDICATOR_PARA_SET;
					else
						p->ModuleSta = SUM_CALL;
					p->byProcIndex = 0;
				}
			}
		}
		break;
	case FINDICATOR_PARA_SET:
		{
			if(FIndicatorParaRx(0,p,pRx))
			{
				
				if(0 == p->byParaUnSetFlag)
				{
					p->ModuleSta = SUM_CALL;
					p->byProcIndex = 0;

				}
			}
		}
		break;
	case RLINK_QUERY:
		break;
	case RLINK_RESET:
		{
			p->ModuleSta = MODULE_ADDR_CALL;
		}
		break;
	case SUM_CALL:
		{
			memcpy(&p->byPRx[p->RxWPtr],pRx->pBuf,pRx->dwWptr);
			p->RxWPtr += pRx->dwWptr;
			do
			{		
				pHead = &p->byPRx[p->RxRPtr];
				if(pHead[0]!= 0x68)
				{
					p->SumCallSta = STA_START;
					p->ModuleSta = SUM_CALL;
					DQClr(p);
					return;
				}
				if ((pHead[pHead[1]+4] != CheckSum(&pHead[4],pHead[1]))
					&&(p->byPRx[p->RxWPtr-1]	!=	0x16))
				{//校验和不等且帧没接收完全
					return;
				}
				SummaryCallRx(p,&p->byPRx[p->RxRPtr]);
				p->RxRPtr += pHead[1]+6;		//移动到下一帧头
			}while(p->RxRPtr != p->RxWPtr);	
		}
		break;
	case REMOTE_CTRL:
		break;
	default:
		break;
	}
}



void TxMonitor(void)
{
TLPK101 *p = (TLPK101* )GethApp();
TTx *pTx = (TTx *)GetTx();
TSysCfg *pSys = (TSysCfg*)&gSysCfg;

	if (AddrSetNeeded)
	{
		AddrSetNeeded = !AddrSetNeeded;
		p->ModuleSta = _FIndStatus;
	}
	_FIndStatus = p->ModuleSta;
#if(MD_LPK101 == YES)
	if (CSGAlmIsCheck(0x50))
	{
		FIndicatorExceptionJudge(p,pSys->wCmpMPNo);
	}
#endif
	if(!IsParaProcessing(p))
		return;
	if(!TimePermitTx(p))
	{
		return;
	}
	switch(p->ModuleSta)
	{
	case MODULE_ADDR_CALL:
		{
			CMDcopy(pTx,addrCall_Cmd,sizeof(addrCall_Cmd));
		}
		break;
	case MODULE_ADDR_SET:
		{
			if(CMDcopy(pTx,addrSet_Cmd,sizeof(addrSet_Cmd)))
			{
				pTx->pBuf[6] = LOBYTE(p->wModuleRTime);
				pTx->pBuf[7] = HIBYTE(p->wModuleRTime);
				pTx->pBuf[8] = LOBYTE(p->wModuleAddr);
				pTx->pBuf[9] = HIBYTE(p->wModuleAddr);
				pTx->pBuf[0xa] = CheckSum(&pTx->pBuf[4],6);
			}
		}
		break;
	case FINDICATOR_ADDR_SET:
		{
			FIndicatorAddrSet(p,pTx);
		}
		break;
	case FINDICATOR_PARA_CALL:
		{
			FIndicatorParaCall(p,pTx);
			DQClr(p);
			p->dwLastParaSendTime  = gdwRunCount;
		}
		break;
	case FINDICATOR_PARA_SET:
		{
			FIndicatorParaSet(p,pTx);
			DQClr(p);
			p->dwLastParaSendTime = gdwRunCount;
		}
		break;
	case RLINK_QUERY:
		break;
	case RLINK_RESET:
		{
			if (CMDcopy(pTx,RLR_Cmd,sizeof(RLR_Cmd)))
			{
				pTx->pBuf[2] = LOBYTE(p->wModuleAddr);
				pTx->pBuf[3] = HIBYTE(p->wModuleAddr);
				pTx->pBuf[4] += pTx->pBuf[2];
				pTx->pBuf[4] += pTx->pBuf[3];
			}
		}
		break;
	case SUM_CALL:
		{
			SummaryCallTx(p,pTx);
			DQClr(p);
		}
		break;
	case REMOTE_CTRL:
		break;
	default:
		break;
	}
}
WORD GetwMPNoByInAddr(TLPK101 *p,BYTE byI)
{
WORD wMPNo;
DWORD dwC = p->findicator_addr[byI];
	
	DataReverse((BYTE*)&dwC,4)	;
	dwC = DWBin2Bcd(dwC);
	wMPNo = GetMPNoByAddr(dwC,0);
	return wMPNo;
}
BOOL CMDcopy(TTx *pTx,const BYTE cmd[],int size)
{
	if (pTx->dwWptr == pTx->dwRptr)
	{
		memcpy(pTx->pBuf,cmd,size);
		pTx->dwWptr += size;
		return TRUE;
	}
	return FALSE;
}
BOOL TimePermitTx(TLPK101 *p)
{//ZO
	if(((DWORD)(gdwRunCount - p->dwLastAskTime) < MIN_GAP_PERMIT_CALL)
		&&(p->ModuleSta > FINDICATOR_PARA_SET))
	{
		return FALSE;
	}
	if ((DWORD)(gdwRunCount - p->dwLastAskTime) > 2*MIN_GAP_PERMIT_CALL)
	{//	两倍时间没有访问;
		p->SumCallSta = STA_START;
	}
	return TRUE;
}
BOOL IsParaProcessing(TLPK101 *p)
{//处理参数文件中

	if(0 == p->dwLastParaSendTime) 
	{
		return TRUE;
	}
	if((((DWORD)(gdwRunCount - p->dwLastParaSendTime) < MIN_GAP_PERMIT_PARA_PROC))
		&&(p->ModuleSta >= FINDICATOR_PARA_CALL)
		&&(p->ModuleSta <= FINDICATOR_PARA_SET))
	{
		return FALSE;
	}
	return TRUE;
}
BOOL FIndicatorAddrSet(TLPK101 *p,TTx *pTx)
{
BYTE byI, byJ;
WORD pArrMPNo[8];
DWORD dwCount = 0;
DWORD dwDefault = 0xffffffff;
TMP *pMP;
TLPK101_Frame *pFrame;
BYTE *pAddrCur;

	if(GetMPNoArrByFPType(pArrMPNo,&dwCount))
	{
		memset(p->findicator_addr,0,sizeof(DWORD)*8);
		for (byI = 0; byI < (BYTE)dwCount; byI++)
		{
			pMP = pGetMP(pArrMPNo[byI]);
			p->findicator_addr[pMP->Cfg.Met.byUserType - __FP_A] = DWBcd2Bin(pMP->Cfg.Met.dwAddr);
			DataReverse((BYTE*)&p->findicator_addr[pMP->Cfg.Met.byUserType - __FP_A],4);//设置的时候是个反的;
		}
		p->dwFICnt = dwCount;
		if (pTx->dwWptr == pTx->dwRptr)
		{
			pFrame = (TLPK101_Frame*)pTx->pBuf;
			pFrame->byEnd68 = 0x68;
			pFrame->byLen1 = 0x83;
			pFrame->byLen2 = 0x83;
			pFrame->byEnd68 = 0x68;
			pFrame->byType0 = 0x0C;
			pFrame->wModuleAddr1 = p->wModuleAddr;
			pAddrCur = &pFrame->byType1;
			for (byI = 0,byJ = 0; byI <(BYTE)dwCount; byJ++)
			{
				if (0 != p->findicator_addr[byJ])
				{
					memcpy(pAddrCur,&p->findicator_addr[byI],4);
					pAddrCur+=4;
					byI++;
				}	
			}
			for(byI = 0 ;byI < (BYTE)(32 - dwCount); byI++)
			{
				memcpy(pAddrCur,&dwDefault,4);
				pAddrCur+=4;
			}
			pAddrCur[0] = CheckSum(&pFrame->byType0,pFrame->byLen1);
			pAddrCur[1] = 0x16;
			pTx->dwWptr += (pFrame->byLen1+6);
			return TRUE;
		}
	}

	return FALSE;
}
void FIndicatorParaCall(TLPK101 *p,TTx *pTx)
{
TLPK101_Frame *pFrame;
BYTE *	pByte;

	if(pTx->dwWptr == pTx->dwRptr)
	{
		pFrame =  (TLPK101_Frame*)pTx->pBuf;
		pFrame->byEnd68 = 0x68;
		pFrame->byLen1 = 0x0E;
		pFrame->byLen2 = 0x0E;
		pFrame->byEnd68 = 0x68;
		pFrame->byType0 = 0x53;
		pFrame->wModuleAddr1 = p->wModuleAddr;
		pFrame->byType1 = 0x7A;
		pFrame->byType2 = 0x01;
		pFrame->byType3 = 0x0D;
		pFrame->wModuleAddr2 = p->wModuleAddr;
		pFrame->byType4 = 0xEA;
		pFrame->byType5 = 0x0C;
		pFrame->pData = p->byProcIndex+0x03;
		pByte = &pFrame->pData;
		pByte[1] = 0x00;
		pByte[2] = 0x00;
		pByte[3] = 0x02;
		pByte[4] = CheckSum(&pFrame->byType0,0x0E);
		pByte[5] = 0x16;
		pTx->dwWptr += (pFrame->byLen1+6) ;
	}	
}
static void GetUnSettingIndex(TLPK101 *p)
{
BYTE byI;
	
	for (byI = 0; byI < 8; byI++)
	{
		if(p->byParaUnSetFlag & (1<<byI))
		{
			p->byProcIndex = byI;
			return;
		}
	}
}
void FIndicatorParaSet(TLPK101 *p,TTx *pTx)
{
TLPK101_Frame *pFrame;
BYTE *	pByte;
TSysCfg *pSys = (TSysCfg*)&gSysCfg;

	 GetUnSettingIndex(p);
	if(pTx->dwWptr == pTx->dwRptr)
	{
		pFrame =  (TLPK101_Frame*)pTx->pBuf;
		pFrame->byEnd68 = 0x68;
		pFrame->byLen1 = 0x26;
		pFrame->byLen2 = 0x26;
		pFrame->byEnd68 = 0x68;
		pFrame->byType0 = 0x53;
		pFrame->wModuleAddr1 = p->wModuleAddr;
		pFrame->byType1 = 0x7d;
		pFrame->byType2 = 0x01;
		pFrame->byType3 = 0x0D;
		pFrame->wModuleAddr2 = p->wModuleAddr;
		pFrame->byType4 = 0xEA;
		pFrame->byType5 = 0x0C;
		pFrame->pData = p->byProcIndex+0x03;
		pByte = &pFrame->pData;
		pByte[1] = 0x00;
		pByte[2] = 0x00;
		pByte[3] = 0x18;
		p->theTFPPara[p->byProcIndex].dwAddr = SwapDWord(pSys->dwLPKRFAddr);
		memcpy(&pByte[4],&p->theTFPPara[p->byProcIndex],0x18);
		pByte[0x18+4] = CheckSum(&pFrame->byType0,0x26);
		pByte[0x18+5] = 0x16;
		pTx->dwWptr += (pFrame->byLen1+6) ;
	}
}
BOOL FIndicatorParaRx(BYTE byFlag,TLPK101 *p,TRx *pRx)
{
TLPK101_Frame  *pFrame;
BYTE *pByte;
TSysCfg *pSys = (TSysCfg*)&gSysCfg;
	
	memcpy(&p->byPRx[p->RxWPtr],pRx->pBuf,pRx->dwWptr);
	p->RxWPtr += pRx->dwWptr;
	if((CheckSum(&p->byPRx[4],p->byPRx[1]) == p->byPRx[p->RxWPtr-2])
	&&(p->byPRx[p->RxWPtr -1] == 0x16))
	{
		if(byFlag)
		{
			pFrame = (TLPK101_Frame *)p->byPRx;
			pByte = &pFrame->pData;
			memcpy(&p->theTFPPara[p->byProcIndex],&pByte[4],pByte[3]);
			if(p->theTFPPara[p->byProcIndex].dwAddr != SwapDWord(pSys->dwLPKRFAddr))
			{//节点地址不相等
				p->byParaUnSetFlag |= (1 << p->byProcIndex);
			}
		}
		else
			p->byParaUnSetFlag &= (BYTE)(~(1<<p->byProcIndex));
		return TRUE;
	}
	return FALSE;
}
void SummaryCallTx(TLPK101 *p,TTx *pTx)
{
TLPK101_Frame *pFrame;
BYTE *	pByte;

	if(pTx->dwWptr == pTx->dwRptr)
	{
		pFrame =  (TLPK101_Frame*)pTx->pBuf;
		pFrame->byEnd68 = 0x68;
		pFrame->byLen1 = 0x0B;
		pFrame->byLen2 = 0x0B;
		pFrame->byEnd68 = 0x68;
		pFrame->byType0 = 0x53;
		pFrame->wModuleAddr1 = p->wModuleAddr;
		pFrame->byType1 = 0x64;
		pFrame->byType2 = 0x01;
		pFrame->byType3 = 0x06;
		pFrame->wModuleAddr2 = p->wModuleAddr;
		pFrame->byType4 = 0x00;
		pFrame->byType5 = 0x00;
		pFrame->pData = 0x14;
		pByte = &pFrame->pData;
		pByte[1] = CheckSum(&pFrame->byType0,0x0B);
		pByte[2] = 0x16;
		pTx->dwWptr += (pFrame->byLen1+6) ;
	}
}
/*68 36 36 68 
88
0B 00 
09 96 14 
0B 00
01 07 
01 00 //充电电压		
0F 00 //电池电压	 
00 00 //环境温度	 
00 00 //环境湿度
01 00 //A项负荷电流						4
00 00 //B项负荷电流
00 00 //C
00 00 //E
7C 02 //A项电压							8
00 00 //B
00 00 //C
00 00 //A尖锋电流/接地动作电流增量
00 00 //B
00 00 //C
00 00 //E
01 00 //LA负荷电流裸数
00 00 //LB
00 00 //LC
00 00 //LE
00 00 //TA A相温度
00 00 //TB
00 00 //TC
9 16
*/
void SummaryCallRx(TLPK101 *p,void *pRx)
{
TLPK101_Frame  *pFrame = (TLPK101_Frame *)pRx;
BYTE *pByte = &pFrame->pData;
BYTE byI;

	if(pFrame->byType3 == STA_END)
		p->SumCallSta = STA_END;
	else
		p->SumCallSta = pFrame->byType1;
	p->dwLastAskTime = gdwRunCount;
	switch(p->SumCallSta)
	{
	case STA_ENSURE:	
		p->SumCallSta = STA_YC;
		break;
	case STA_YC:
		{
			if(pFrame->byType4 == 0x01
				&& pFrame->byType5 == 0x07)
			{
				for (byI = 0; byI < p->dwFICnt;)
				{
					if(p->findicator_addr[byI])
					{
					DWORD dwC;
					WORD wMPNo;

						wMPNo = GetwMPNoByInAddr(p,byI);
						dwC = 0;
						memcpy(&dwC,&pByte[8+(byI%3)*2],2);						//电流
						dwC *= 1000;									
						mpWriteAI(wMPNo,byI%3+3,(long)dwC);
						byI++;
					}
				}	
			}
		}	
		break;
	case STA_YX:
		p->SumCallSta = STA_YX;
		break;
	case STA_END:
		p->SumCallSta = STA_START;
		break;
	default:
		break;
	}
}
BYTE GetFIndStatus(void)
{
	return _FIndStatus;
}
void SetFIndStatus(BYTE byStatus)
{
	AddrSetNeeded = TRUE;
	_FIndStatus = byStatus;
}
void FINDICATORAddrSet(void)
{
	AddrSetNeeded = TRUE;
	_FIndStatus = FINDICATOR_ADDR_SET;
}
void FRFAddrSet(DWORD dwAddr)
{
TSysCfg *p = (TSysCfg*)&gSysCfg;
}
void DQClr(TLPK101 *p)
{
	memset(p->byPRx,0,MAX_UNCBUF_SIZE);
	p->RxRPtr = 0;
	p->RxWPtr = 0;
}
void FIndAlm(WORD wMPNo,BYTE byStatus,DWORD dwCur1,DWORD dwCur2,BYTE byType)
{
TCsgAlm alm;
TSysCfg *p = (TSysCfg*)&gSysCfg;
	
	alm.byAlmNo		= 0x50;
	alm.wMPNo		= wMPNo;
	alm.byType		= 23;
	alm.byStatus	= byStatus;
	alm.dwTime		= indw(MREG_Y2KSECS);
	alm.Ard.Ard23.dwCur1 = dwCur1;
	alm.Ard.Ard23.dwCur2 = dwCur2;
	alm.Ard.Ard23.byType = byType;
	if(dwCur2 != 0)
		alm.Ard.Ard23.wCurCmp	= (WORD)((dwCur1*1000)/dwCur2);
	else
		alm.Ard.Ard23.wCurCmp	= 0xffff;
	alm.Ard.Ard23.wSCmp	=	p->wFValue;
	csgWriteAlm(wMPNo,&alm);
}
//获取对应测量点电流
static BOOL GetJCCur(TLPK101 *p,WORD wCmpMPNo,long *arrCur1,long *arrCur2)
{
BYTE byI;
	
	for (byI = 0; byI < 3; byI++)
	{
	WORD	wMPNo;
		
		if (!mpReadAI(wCmpMPNo,3+byI,&arrCur2[byI]))
		{
			return FALSE;
		}
		if(arrCur2[byI] < 0)
		{
			arrCur2[byI] = 0 - arrCur2[byI];
		}

		wMPNo = GetwMPNoByInAddr(p,byI);
		if(0xffff == wMPNo)
		{
			return FALSE;
		}
		if(!mpReadAI(wMPNo,3+byI,&arrCur1[byI]))
		{
			return FALSE;
		}
		if (arrCur1[byI] <= 1000)
		{
			return FALSE;
		}
	}	
	return TRUE;
}
static void AlmProc(TLPK101 *p,WORD wMPNo,long *arrCur1,long *arrCur2,BYTE byI,BYTE byType)
{
TSysCfg *pSys = (TSysCfg *)&gSysCfg;
BYTE byCnt = (pSys->byFTCnt == 0)?MAX_FERR_CNT:pSys->byFTCnt;

	p->byFErrCnt[byI]++;	
	if (p->byFErrCnt[byI] >= byCnt)
	{
			FIndAlm(wMPNo,1,arrCur1[byI],arrCur2[byI],byType);
			p->byFErrCnt[byI] = 0;
			p->byFErrFlag |= (1<<byI);
	}
}
static void AlmRecov(TLPK101 *p,WORD wMPNo,long *arrCur1,long *arrCur2,BYTE byI,BYTE byType)
{
TSysCfg *pSys = (TSysCfg *)&gSysCfg;
BYTE byCnt = (pSys->byFTCnt == 0)?MAX_FERR_CNT:pSys->byFTCnt;

	p->byFErrCnt[byI]++;	
	if (p->byFErrCnt[byI] >= byCnt)
	{
		FIndAlm(wMPNo,0,arrCur1[byI],arrCur2[byI],byI);
		p->byFErrCnt[byI] = 0;
		p->byFErrFlag &= (BYTE)(~(1<<byI));
	}
}
void FIndicatorExceptionJudge(TLPK101 *p,WORD wCmpMPNo)
{
TSysCfg *pCfg = (TSysCfg *)&gSysCfg;
long arrCur2[3]  = {0},arrCur1[3] = {0};
BYTE byI;
DWORD dwMins = indw(MREG_Y2KSECS)/60;
DWORD dwCmpMins = 15;

	switch(pCfg->byFCpTType)
	{
	case 0:					break;
	case 1: dwCmpMins = 30; break;
	case 2: dwCmpMins = 45;	break;
	case 3: dwCmpMins = 60; break;
	default:				break;
	}
	if(((dwMins%dwCmpMins) == 0)
		&&(p->dwLastCmpMins != dwMins))
	{//对比时间到
		p->dwLastCmpMins = dwMins;
		if(!GetJCCur(p,wCmpMPNo,arrCur1,arrCur2))
		{
			return;
		}
		for (byI = 0; byI < p->dwFICnt; byI++)
		{
		WORD	wMPNo;
		TMP		*pMP0,*pMP1;
		DWORD	dwRatio;
		BYTE	byCurPhase = 0;

			wMPNo = GetwMPNoByInAddr(p,byI);
			pMP0 = pGetMP(wCmpMPNo);
			pMP1 = pGetMP(wMPNo);
			if(pMP0->wCT == 0)
			{
				return;
			}
			//情况1：
			byCurPhase = pMP1->Cfg.Met.byUserType - __FP_A;
			if(arrCur2[byI] == 0)
			{//交流采样电流为0
				AlmProc(p,wMPNo,&arrCur1[byCurPhase],arrCur2,byI,pMP1->Cfg.Met.byUserType);
				return;
			}
			//情况2：
			dwRatio = (arrCur1[byCurPhase]*1000)/(arrCur2[byI]*pMP0->wCT) ;
			Trace("dwRatio %ld",dwRatio);
			if ((dwRatio	> pCfg->wFValue)
				&& !((p->byFErrFlag)&(1 << byI)))
			{
				AlmProc(p,wMPNo,&arrCur1[byCurPhase],arrCur2,byI,pMP1->Cfg.Met.byUserType);
			}
			else if (p->byFErrFlag & (1 << byI))
			{
				AlmRecov(p,wMPNo,&arrCur1[byCurPhase],arrCur2,byI,pMP1->Cfg.Met.byUserType);
			}
		}
	}
}

void GetFIParaSet(TFPPara *pFPPara)
{
TSysCfg *p = (TSysCfg*)&gSysCfg;

	CHECKPTR0(pFPPara);
	pFPPara->wSDCur = p->wSDCur;
	pFPPara->wSDDelay = p->wSDDelay;
	pFPPara->wOverCur = p->wOverCur;
	pFPPara->wOverDelay = p->wOverDelay;
	pFPPara->wJDPhaseratio = p->wJDPhaseratio;
	pFPPara->wJDPhaseDelay = p->wJDPhaseDelay;
	pFPPara->wJDZDCur = p->wJDZDCur;
	pFPPara->wRFMoTime = p->wRFMoTime;
	pFPPara->wCBackTime = p->wCBackTime;
	pFPPara->dwAddr = p->dwLPKRFAddr;
}
#endif
