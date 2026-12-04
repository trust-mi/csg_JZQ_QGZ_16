#include "Flats.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "../../Router/RouterDrv.h"
extern BYTE JCAddr[6];
extern WORD g_LCDMPNo;
extern char* GetShowDesc( WORD wShow, BYTE byType );
extern BYTE GetShowByDrive(WORD wDrive, BYTE byType);
extern BOOL mt_ReadData(WORD wMPNo, WORD wDataType, WORD wStart, WORD wNum, DWORD* pdwData);
extern BOOL Is2007Rule(WORD wRule);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
extern BOOL TransparentBuf(BYTE *pTxBuf,BYTE byTxLen,DWORD dwTimeOut,BYTE **pRxBuf,BYTE *pRxLen);
static void OnPaint(HPARA hPara,int nPage);
static void OnKey(HPARA hPara,DWORD dwKey);
static BYTE s_DirectRead = 0;//直抄表，只在第一次进入界面时执行
extern TWin Win[MAX_WINNUM];
void TraceViewDirectData(void)
{//参数定值
TWin *pWin;
TDCCfg *p;
//	ClearWin();
//	WinClose();

//	memset(&ActiveMenu,0,sizeof(TMenu));
//	memset(Win,0,sizeof(Win));
	pWin = WinOpenOnDesk();

	CHECKPTR0(pWin);
	s_DirectRead = 1;
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
//	p->fOnKey = OnKey;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}
void OnPaint(HPARA hPara,int nPage)
{
	DWORD dwData=0;
	TMP *pMP;
	BYTE *pRec;
	BYTE byRxLen;
	BOOL bRc=FALSE;
	int nInd=0;
	BYTE byTxd[20]={0};
	T645Fm *pHead=(T645Fm *)byTxd;
	WORD wLen=sizeof(T645Fm);
	TCommCfg CommCfg;
	TTx JLTx;
	TRx *pJLRx = NULLP;
	BYTE buf[256];

	pMP = pGetMP(g_LCDMPNo);
	if(NULLP==pMP)
		return;
	SetTxtStyle(0,PS_WIN_LEFT);

	if (s_DirectRead)
	{
		if ( g_LCDMPNo == GetJCMPNo() )
		{
			WinClose();
			return;
		}
		s_DirectRead = 0;
		pHead->byS68  = pHead->byE68 = 0x68;
		pHead->dwAddr = pMP->Cfg.Met.dwAddr;
		pHead->wAddEx = pMP->Cfg.Met.wAddrEx;
		if(pMP->Cfg.Met.wDrvID == 10)
		{
			pHead->byCtrl = 0x01;
			pHead->byDLen  = 0x02;
			byTxd[wLen++] = LOBYTE(0x9010) + 0x33;
			byTxd[wLen++] = HIBYTE(0x9010) + 0x33;
		}
		else
		{
			pHead->byCtrl = 0x11;
			pHead->byDLen  = 0x04;
			byTxd[wLen++] = LLBYTE(0x00010000) + 0x33;
			byTxd[wLen++] = LHBYTE(0x00010000) + 0x33;
			byTxd[wLen++] = HLBYTE(0x00010000) + 0x33;
			byTxd[wLen++] = HHBYTE(0x00010000) + 0x33;
		}
		byTxd[wLen++] = CheckSum(byTxd,wLen);
		byTxd[wLen++] = 0x16;
		MsgBox(NULLP, "正在直抄,请等待...");
		//载波表直抄
		if(HLBYTE(pMP->dwPortID)==PORT_ZB)
		{
			if(TransparentBuf(byTxd,(BYTE)wLen,90*1000,&pRec,&byRxLen))
			{
				if(byRxLen < 13)
					MsgBox(NULLP, "返回帧长错误！");
				while(pRec[0]!=0x68 && byRxLen>0)
				{
					pRec ++;
					byRxLen --;
				}
				pHead = (T645Fm *)pRec;
				if(pHead->byS68 != 0x68 || pHead->byE68 != 0x68)
					MsgBox(NULLP, "返回帧头错误！");
				if(pHead->dwAddr != pMP->Cfg.Met.dwAddr || pHead->wAddEx != pMP->Cfg.Met.wAddrEx)
					MsgBox(NULLP, "返回帧地址不符！");
				if(pRec[pHead->byDLen+11] != 0x16)
					MsgBox(NULLP, "返回帧尾错误！");
				if(pHead->byCtrl != 0x81 && pHead->byCtrl != 0x91)
					MsgBox(NULLP, "返回帧控制域错误！");
				if(pMP->Cfg.Met.wDrvID == 10)
				{
					if(pHead->byCtrl==0x81 && pRec[10]==0x43 && pRec[11]==0xC3)
					{
							dwData = DWBcd2Bin(DWSub33(MDW(pRec[15],pRec[14],pRec[13],pRec[12])));
						bRc=TRUE;
					}
				}
				else
				{
					if(pHead->byCtrl==0x91 && pRec[10]==0x33 && pRec[11]==0x33 && pRec[12]==0x34 && pRec[13]==0x33)
					{
						dwData = DWBcd2Bin(DWSub33(MDW(pRec[17],pRec[16],pRec[15],pRec[14])));
						bRc=TRUE;
					}
				}
			}
		}
		else //485表直抄
		{
			if(pMP->Cfg.Met.wDrvID == 10)
			{
				CommCfg.dwComBaud	= 1200;
			}
			else
			{
				CommCfg.dwComBaud	= 2400;
			}
			CommCfg.byPhyNo = HLBYTE(pMP->dwPortID);
			CommCfg.byCharSize = 8;		//字符个数
			CommCfg.dwFlags = 0x60;		//停止位，校验位等信息
			CommCfg.dwMaxRxTimeOut = 1000*3;	//最大接收超时时间(ms)
			CommCfg.dwMaxCharTimeOut = 100*10;	//最大字节超时(ms)

			JLTx.dwRptr = 0;
			JLTx.dwWptr = wLen ;
 			JLTx.dwSize = wLen ;
 			JLTx.pBuf = byTxd;
			if ( jlWrite( &CommCfg, &JLTx) )
			{
				pJLRx = pGetJLRx();
				if ( pJLRx != NULLP && pJLRx->dwWptr>0)
				{
					memcpy( &buf, pJLRx->pBuf, (BYTE)(pJLRx->dwWptr) ); 
					pRec = &buf[0];
					if(pJLRx->dwWptr < 13)
						MsgBox(NULLP, "返回帧长错误！");
					while(pRec[0]!=0x68 && pJLRx->dwWptr>0)
					{
						pRec ++;
						pJLRx->dwWptr --;
					}
					pHead = (T645Fm *)pRec;
					if(pHead->byS68 != 0x68 || pHead->byE68 != 0x68)
						MsgBox(NULLP, "返回帧头错误！");
					if(pHead->dwAddr != pMP->Cfg.Met.dwAddr || pHead->wAddEx != pMP->Cfg.Met.wAddrEx)
						MsgBox(NULLP, "返回帧地址不符！");
					if(pRec[pHead->byDLen+11] != 0x16)
						MsgBox(NULLP, "返回帧尾错误！");
					if(pHead->byCtrl != 0x81 && pHead->byCtrl != 0x91)
						MsgBox(NULLP, "返回帧控制域错误！");
					if(pMP->Cfg.Met.wDrvID == 10)
					{
						if(pHead->byCtrl==0x81 && pRec[10]==0x43 && pRec[11]==0xC3)
						{
							dwData = WBcd2Bin(WSub33(MW(pRec[15],pRec[14])));
							bRc=TRUE;
						}
					}
					else
					{
						if(pHead->byCtrl==0x91 && pRec[10]==0x33 && pRec[11]==0x33 && pRec[12]==0x34 && pRec[13]==0x33)
						{
							dwData = DWBcd2Bin(DWSub33(MDW(pRec[17],pRec[16],pRec[15],pRec[14])));
							bRc=TRUE;
						}
					}
				}
			}
		}
		WinClose();
	}

	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波直抄表");
 	DF_sprintf( g_wsTxt[nInd++].szBuf,"测量点:%03d",g_LCDMPNo );
	DF_sprintf(g_wsTxt[nInd++].szBuf,"表地址:%04x%08x",pMP->Cfg.Met.wAddrEx,pMP->Cfg.Met.dwAddr);
	//DF_sprintf( g_wsTxt[nInd++].szBuf, "通讯规约:%s", GetShowDesc( GetShowByDrive(pMP->Cfg.Met.wDrvID,0),0 ) );
	//DF_sprintf( g_wsTxt[nInd++].szBuf, "所在端口:%s", GetShowDesc( GetShowByDrive(((WORD)(pMP->Cfg.Met.byPortNo&0x1F)),1),1 ) );
	//DF_sprintf( g_wsTxt[nInd++].szBuf, "用户类号:%s", GetShowDesc( GetShowByDrive(((WORD)(pMP->Cfg.Met.byUserType&0xF0)),2),2 ) );
   // DF_sprintf(g_wsTxt[nInd++].szBuf,"采集器:%04x%08x",MW(pMP->Cfg.Met.byCHLAddr[5],pMP->Cfg.Met.byCHLAddr[4]),
	//	MDW(pMP->Cfg.Met.byCHLAddr[3],pMP->Cfg.Met.byCHLAddr[2],pMP->Cfg.Met.byCHLAddr[1],pMP->Cfg.Met.byCHLAddr[0]) );
	if(bRc)
	{
		SetStatus( 0, PS_WIN_CENT, "直抄表成功" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "当前电量: %5d.%02d",dwData/100,dwData%100);
	}
	else
	{
		SetStatus(0,PS_WIN_CENT,"直抄表失败!");
		DF_sprintf( g_wsTxt[nInd++].szBuf, "当前电量: -----.--",dwData/100,dwData%100);
	}
}
void OnKey(HPARA hPara,DWORD dwKey)
{//屏蔽方向键
	if (dwKey==KEY_ESC||dwKey==KEY_ENT)
	{
		DefaultOnKey(hPara, dwKey, FALSE);
	}
}
#endif