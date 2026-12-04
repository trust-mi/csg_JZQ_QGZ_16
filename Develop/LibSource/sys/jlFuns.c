///////////////////////////////////////////////////////////////
//	文 件 名 :jlFuns.c
//	文件功能 :级联监控
//	作    者 : bst
//	创建时间 : 2008年7月28日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"

static TJLInfo JLInfo;
static TRx jlRx;
TPort jlPort,jlMPort;
extern void	InitCSGJL(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : jlWrite
//	函数功能 : 向级联口发送数据
//	处理过程 : 
//	备    注 : 对不指定级联口参数的情形，按级联任务参数下发
//	作    者 : bst
//	时    间 : 2008年8月4日
//	返 回 值 : BOOL
//	参数说明 : TCommCfg *pComCfg,NULLP --直接发往级联任务
//				TTx *pTx,
///////////////////////////////////////////////////////////////
BOOL jlWrite(TCommCfg *pComCfg,TTx *pTx)
{
DWORD dwRxTimeOut=0,dwMaxRxTimeOut,dwMaxCharTimeOut;
TJLInfo *pJLInfo=&JLInfo;
DWORD dwOldWPtr=0;
TSysCfg *pSysCfg=&gSysCfg;
TDrvCfg  *pDC;
TDrvInfo *pDI;
TPort *pPort=(TPort*)GethPort();
TPort *p=gpPort;
TGy *pGy;
WORD wNo;
TCommCfg ComCfg;
BYTE byPhyNo,byOldJL=1;
#define BUFF_LEN	100	
char buff[BUFF_LEN];
int read_len;
DWORD dwTmp,dwTmp2;

	if(NULLP == pTx)
		return FALSE;
	if(NULLP == pTx->pBuf)
		return FALSE;
	if(NULLP != pComCfg)
	{
		if((pComCfg->byPhyNo == 0) || (pComCfg->byPhyNo >= MAX_DWONPORT_NUM))
			return FALSE;
	}
	if(pTx->dwRptr	== pTx->dwWptr)
		return TRUE;
	SM_P(MPV_JL);
	if(NULLP == pComCfg)
	{
		dwMaxRxTimeOut		= 20000;
		dwMaxCharTimeOut	= 1000;
	}
	else 
	{
		if(pComCfg->dwMaxRxTimeOut == 0)
			dwMaxRxTimeOut	= 2000;
		else
			dwMaxRxTimeOut	= pComCfg->dwMaxRxTimeOut;
		if(pComCfg->dwMaxCharTimeOut < 300)
			dwMaxCharTimeOut= 300;
		else
			dwMaxCharTimeOut= min(pComCfg->dwMaxCharTimeOut,2000);
	}	
	if(NULLP == pComCfg)
		byPhyNo	= MJL_PORT;
	else
		byPhyNo	= pComCfg->byPhyNo;
	pDI			= &SerDrvInfo[byPhyNo];
	for(wNo=0;wNo<Var.wPortNum;wNo++,p++)
	{
		if(!p->bOpenFlag)
			continue;
		if((HLBYTE(p->Cfg.dwID) == byPhyNo)	&& (p->byType == MPT_SERIAL))
		{//是
			if(p->hGy)
			{				
				pGy=(TGy*)p->hGy;
				pGy->byJLCanel	= 0;
				if(pGy->byJLFlag == 0)
				{
					byOldJL	= 0;
					pGy->byJLFlag	= 1;
				}				
			}
		}
	}
	pJLInfo->bySlavePhyNo	= byPhyNo;
	if(NULLP == pComCfg)
	{
		pPort	= &jlMPort;
		memset(pPort,0,sizeof(TPort));
		pPort->byPhyNo	= byPhyNo;
		pDI	= &SerDrvInfo[byPhyNo];
		pDC	= &SerDrvCfg[byPhyNo];
		pPort->pDrvInfo	= pDI;
		memset(pPort,0,sizeof(TPort));
		pPort->byPhyNo	= byPhyNo;
		pPort->pDrvInfo	= pDI;

		pPort->Cfg.Cfg.SerialCfg.byCharSize	= 8;//.pSysCfg->CharSize[MJL_PORT];
		pPort->Cfg.Cfg.SerialCfg.dwBaud		= 9600;//.pSysCfg->Baud[MJL_PORT];
		
		pPort->Cfg.Cfg.SerialCfg.dwFlags	|= 0xC0;
		pPort->Cfg.Cfg.SerialCfg.dwFlags	|= 0x20;
	
		if((pPort->Cfg.Cfg.SerialCfg.byCharSize != 6)&&(pPort->Cfg.Cfg.SerialCfg.byCharSize != 7))
			pPort->Cfg.Cfg.SerialCfg.byCharSize	= 8;
		if(pPort->Cfg.Cfg.SerialCfg.dwBaud == 0)
			pPort->Cfg.Cfg.SerialCfg.dwBaud		= 9600;
		//打开端口
		if(NULLP != pDC->ChipOpen)
		{
			pDC->ChipOpen(pPort);
			pDI->dwBaud		= pPort->Cfg.Cfg.SerialCfg.dwBaud;
			pDI->dwFlags	= pPort->Cfg.Cfg.SerialCfg.dwFlags;
			pDI->byCharSize = pPort->Cfg.Cfg.SerialCfg.byCharSize;
			pDI->dwFrameOkTime= gdwRunCount;
			pPort->fChipReset(pPort);
			MySleep(50);
		}
	}
	else
	{
		pDC	= &SerDrvCfg[byPhyNo];
		pDI	= &SerDrvInfo[byPhyNo];
		pPort	= &jlMPort;
		memset(pPort,0,sizeof(TPort));
		pPort->byPhyNo	= byPhyNo;
		pPort->pDrvInfo	= pDI;
		ComCfg.byCharSize	= pDI->byCharSize;	
		ComCfg.dwComBaud	= pDI->dwBaud;	
		ComCfg.dwFlags		= pDI->dwFlags;
		
		pPort->Cfg.Cfg.SerialCfg.byCharSize	= pComCfg->byCharSize;
		pPort->Cfg.Cfg.SerialCfg.dwBaud		= pComCfg->dwComBaud;
		pPort->Cfg.Cfg.SerialCfg.dwFlags	= pComCfg->dwFlags;
		
		pComCfg->byCharSize	= ComCfg.byCharSize;	
		pComCfg->dwComBaud	= ComCfg.dwComBaud;	
		pComCfg->dwFlags	= ComCfg.dwFlags;	
		
		if(pPort->Cfg.Cfg.SerialCfg.dwBaud == 0)
			pPort->Cfg.Cfg.SerialCfg.dwBaud		= 1200;
		if(pPort->Cfg.Cfg.SerialCfg.byCharSize == 0)
			pPort->Cfg.Cfg.SerialCfg.byCharSize	= 8;
		//打开端口
		if(NULLP != pDC->ChipOpen)
		{
			pDC->ChipOpen(pPort);
			pDI->dwBaud		= pPort->Cfg.Cfg.SerialCfg.dwBaud;
			pDI->dwFlags	= pPort->Cfg.Cfg.SerialCfg.dwFlags;
			pDI->byCharSize = pPort->Cfg.Cfg.SerialCfg.byCharSize;
			pDI->dwFrameOkTime= gdwRunCount;
			pPort->fChipReset(pPort);
			MySleep(50);
		}
	}
	dwTmp	= 0;
	dwTmp2	= 0;
	if(byOldJL == 0)
	{//上次级联已取消状态
		while(dwTmp2++ < 100)
		{
			MySleep(50);
			if(read(pDI->nfd,buff,BUFF_LEN) > 0)
				dwTmp	= 0;
			else
				dwTmp	+= 50;
			if(dwTmp >= 3800)
				break;
		} 
	}
	if(pDI->nfd >= 0)
		write(pDI->nfd,pTx->pBuf,pTx->dwWptr);

	//读出数据
	dwRxTimeOut = 0;
	jlRx.dwRptr = jlRx.dwWptr = 0;
	while(1)
	{
		MySleep(20);
		dwRxTimeOut	+= 20;
		dwOldWPtr	= jlRx.dwWptr;
		if(pDI->nfd >= 0)
		{
			while((read_len=read(pDI->nfd,buff,BUFF_LEN)) > 0 )
			{
				if((read_len+jlRx.dwWptr) > 1600)
					break;
				memcpy(&jlRx.pBuf[jlRx.dwWptr],buff,read_len);
				jlRx.dwWptr	+= read_len;
			}
		}
		if(jlRx.dwWptr == 0)
		{//一直没有数据接收
			if(dwRxTimeOut > dwMaxRxTimeOut)
				break;
		}
		else if(jlRx.dwWptr != dwOldWPtr)
		{
			dwOldWPtr	= jlRx.dwWptr;
			dwRxTimeOut	= 0;
		}
		else if(dwRxTimeOut > dwMaxCharTimeOut)//有数据接收
			break;
	}
	//关闭端口
	p	= gpPort;
	for(wNo=0;wNo<Var.wPortNum;wNo++,p++)
	{
		if(!p->bOpenFlag)
			continue;
		if(HLBYTE(p->Cfg.dwID) == byPhyNo)
		{//是
			if(p->hGy)
			{
				pGy				= (TGy*)p->hGy;
				//.pGy->byJLFlag	= 0;
				pGy->byJLCanel	= 1;
				pGy->dwOldJLTime= gdwRunCount;	
			}
		}
	}
	if(NULLP != pComCfg)
	{//恢复以前的端口参数		
		pDI->byCharSize	= pComCfg->byCharSize;
		pDI->dwBaud		= pComCfg->dwComBaud;
		pDI->dwFlags	= pComCfg->dwFlags;
		if(pDI->dwBaud == 0)
			pDI->dwBaud		= 1200;
		if(pDI->byCharSize == 0)
			pDI->byCharSize	= 8;
		pPort->fChipReset(pPort);
		MySleep(50);
	}
	SM_V(MPV_JL);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : *pGetJLRx
//	函数功能 : 获得级联的接收数据
//	处理过程 : 
//	备    注 : 
//	作    者 : bst
//	时    间 : 2008年8月4日
//	返 回 值 : TRx
//	参数说明 : void
///////////////////////////////////////////////////////////////
TRx *pGetJLRx(void)
{
	return &jlRx;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : jlInit
//	函数功能 : 级联任务初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : bst
//	时    间 : 2008年8月1日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void jlInit(void)
{//初始化级联接收缓冲区
	jlRx.dwRptr	= jlRx.dwWptr = 0;
	jlRx.pBuf	= MemAlloc(1600,MMID_JILIAN);
	jlRx.dwSize	= 1600;

	//清除级联信息
	memset(&JLInfo,0,sizeof(TJLInfo));
	memset(&jlPort,0,sizeof(TPort));
	memset(&jlMPort,0,sizeof(TPort));
#if(MD_CSG2015)	
	InitCSGJL();
#endif
}

