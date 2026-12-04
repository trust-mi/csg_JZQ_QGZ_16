///////////////////////////////////////////////////////////////
//	文 件 名 : ViewMPDirData.c
//	文件功能 : 查看计量点立即抄表数据
//	作    者 : 张顺
//	创建时间 : 2018年8月13日
//	项目名称 ：
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "../Apps/Standard/Router_CSG/RouterTask_CSG.h"
#if(MD_CSG2015)
static BOOL bDirectRead = FALSE;
extern WORD g_LCDMPNo;
static void OnPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
extern DWORD DWSub33(DWORD dwData);
extern BYTE Make645CtrlFrame(WORD wMPNo,BYTE byCtrl,BYTE *pBuf,DWORD dwDI);
BOOL TransparentDI(WORD wMPNo,DWORD dwDI,BYTE **pRxBuf,BYTE *pRxLen);
///////////////////////////////////////////////////////////////
void MeterDirectData(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p = &(pWin->iCfg);
	bDirectRead = TRUE;
	p->fOnPaint  = OnPaint;
	p->hObj = (HPARA)g_LCDMPNo;
	p->fOnDestroy = OnDestroy;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1);
	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnPaint(HPARA hPara,int nPage)
{
int nInd;
DWORD dwValue;
DWORD dwDI;
WORD wMPNo;
BYTE *pRec;
BYTE byRxLen;
BYTE Data[64];
BYTE byLen;
T645Fm *pHead = NULL;
TMP *pMP = NULL;
TCommCfg comConfig;
TTx JLTx;
TRx *pJLRx = NULL;

	nInd = 0;
	DF_sprintf( g_wsTxt[nInd++].szBuf, "  立即抄表  " );
	if (bDirectRead)
	{
		wMPNo = g_LCDMPNo;
		byLineShow = 0;
		SetPageMax(1);
		pMP = pGetMP(g_LCDMPNo);
		if(NULLP == pMP)
		{
			nInd += 2;
			DF_sprintf( g_wsTxt[nInd++].szBuf, "计量点无效" );
		}
		else
		{			
			if(pMP->Cfg.Met.wDrvID == 10)
				dwDI = 0x9010;
			else
				dwDI = 0x00010000;
			MsgBox(NULL,"正在抄表，请等待...");
			
			byRxLen = 0;			
			if (pMP->Cfg.Met.byPortNo == PORT_ZB)
			{
				bDirectRead = FALSE;

				if (FALSE == TransparentDI(wMPNo,dwDI,&pRec,&byRxLen))
				{
					WinClose();
					DF_sprintf( g_wsTxt[nInd++].szBuf, "总电能:------.--");
				}
			}
			else
			{
				bDirectRead = FALSE;

				memset(Data,0,sizeof(Data));
				byLen = Make645CtrlFrame(g_LCDMPNo,0x11,Data,dwDI);
				JLTx.dwRptr = 0;
				JLTx.dwWptr = byLen;
				JLTx.dwSize = byLen;
				JLTx.pBuf	= Data;
				
				memset(&comConfig,0,sizeof(TCommCfg));
				comConfig.byCharSize	= 8;					//8位数据位
				comConfig.byPhyNo		= pMP->Cfg.Met.byPortNo;//端口
				if (pMP->Cfg.Met.wDrvID == 10)					//波特率
					comConfig.dwComBaud	= 1200;
				else
					comConfig.dwComBaud	= 2400;
				
				comConfig.dwMaxRxTimeOut= 3000;					//超时时间
				comConfig.dwFlags = 0x60;						//偶校验 1位停止位
				
				if(jlWrite(&comConfig,&JLTx))
				{
					pJLRx	= pGetJLRx();
					byRxLen	= (BYTE)pJLRx->dwWptr;
					pRec	= pJLRx->pBuf;	
				}
				else
				{
					WinClose();
					DF_sprintf( g_wsTxt[nInd++].szBuf, "总电能:------.--");
				}
			}

			if (byRxLen)
			{
				WinClose();

				if(byRxLen < 13)
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s","返回帧长错误");
				
				while(pRec[0] != 0x68)
				{
					pRec ++;
					byRxLen --;
				}
				
				pHead = (T645Fm *)pRec;
				if((pHead->byS68!=0x68) || (pHead->byE68!=0x68))
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s","返回帧头错误");
				if((pHead->dwAddr!=pMP->Cfg.Met.dwAddr) || (pHead->wAddEx!=pMP->Cfg.Met.wAddrEx))
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s","返回帧地址不符");
				if(pRec[pHead->byDLen+11] != 0x16)
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s","返回帧尾错误");
				if((pHead->byCtrl!=0x81) && (pHead->byCtrl!=0x91))
					DF_sprintf( g_wsTxt[nInd++].szBuf, "%s","返回帧控制码错误");
				
				nInd ++;
				
				if(pMP->Cfg.Met.wDrvID == 10)
				{
					if((pRec[10]==0x43) && (pRec[11]==0xC3))
					{
						dwValue = DWBcd2Bin(DWSub33(MDW(pRec[15],pRec[14],pRec[13],pRec[12])));
						DF_sprintf( g_wsTxt[nInd++].szBuf, "总电能:%u.%02u",dwValue/100,dwValue%100);
					}
					else
						DF_sprintf( g_wsTxt[nInd++].szBuf, "%s","返回帧数据标识错误");
				}
				else
				{
					if((pRec[10]==0x33) && (pRec[11]==0x33) && (pRec[12]==0x34) && (pRec[13]==0x33))
					{
						dwValue = DWBcd2Bin(DWSub33(MDW(pRec[17],pRec[16],pRec[15],pRec[14])));
						DF_sprintf( g_wsTxt[nInd++].szBuf, "总电能:%u.%02u",dwValue/100,dwValue%100);
					}
					else
						DF_sprintf( g_wsTxt[nInd++].szBuf, "%s","返回帧数据标识错误");
				}
			}
		}
	}
}
#endif
