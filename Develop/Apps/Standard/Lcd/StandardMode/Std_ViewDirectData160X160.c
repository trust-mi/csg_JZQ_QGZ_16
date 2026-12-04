///////////////////////////////////////////////////////////////
//	文 件 名 : Std_ViewDirectData160X160.c
//	文件功能 : 点抄
//	作    者 : 
//	创建时间 : 2010年10月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 :
//	2014.6.5 zhj 修改OnPaint函数中对透明转发返回报文控制域的判断，以兼容新版645有后续数据的情况
//	2014.7.12 zhj 485直抄改为取参数中的波特率，为0时再根据规约取默认波特率，以支持1200波特率的07表直抄
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "../../Router/RouterDrv.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern BYTE JCAddr[6];
extern WORD g_LCDMPNo;
extern char* GetShowDesc( WORD wShow, BYTE byType );
extern BYTE GetShowByDrive(WORD wDrive, BYTE byType);
extern BOOL mt_ReadData(WORD wMPNo, WORD wDataType, WORD wStart, WORD wNum, DWORD* pdwData);
extern BOOL Is2007Rule(WORD wRule);
extern DWORD DWSub33(DWORD dwData);
extern BOOL TransparentSend(BYTE* Txd,BYTE byTxLen,BYTE** pRec,BYTE* pbyRxLen);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
extern BOOL gbAskBtn;
static void OnPaint(HPARA hPara,int nPage);
static void OnKey(HPARA hPara,DWORD dwKey);
static BYTE s_DirectRead = 0;//直抄表，只在第一次进入界面时执行

void ViewDirectData(void)
{//参数定值
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;

	CHECKPTR0(pWin);
	s_DirectRead = 1;
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnKey = OnKey;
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
	TRouterInfo *pRInfo=GetRouterInfo();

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
		if(pMP->Cfg.Met.wDrvID == 28)
		{
			pHead->byCtrl = 0x11;
			pHead->byDLen  = 0x04;
			byTxd[wLen++] = LLBYTE(0x00010000) + 0x33;
			byTxd[wLen++] = LHBYTE(0x00010000) + 0x33;
			byTxd[wLen++] = HLBYTE(0x00010000) + 0x33;
			byTxd[wLen++] = HHBYTE(0x00010000) + 0x33;		
		}
		else
		{
			pHead->byCtrl = 0x01;
			pHead->byDLen  = 0x02;
			byTxd[wLen++] = LOBYTE(0x9010) + 0x33;
			byTxd[wLen++] = HIBYTE(0x9010) + 0x33;
		}
		byTxd[wLen++] = CheckSum(byTxd,wLen);
		byTxd[wLen++] = 0x16;
		MsgBox(NULLP, "正在直抄,请等待...");
		//载波表直抄
		if(HLBYTE(pMP->dwPortID)==PORT_ZB)
		{
			if(pRInfo->byChipType==MCHIP_NULL)
			{
				WinClose();
				MsgBox(NULLP, "请检查模块！");
				return;
			}
			if(TransparentSend(byTxd,(BYTE)wLen,&pRec,&byRxLen))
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
				if((pHead->byCtrl != 0x81) && ((pHead->byCtrl&0x91) != 0x91)) //zhj 2014.6.5
					MsgBox(NULLP, "返回帧控制域错误！");
				if(pMP->Cfg.Met.wDrvID == 28)
				{
					if((pHead->byCtrl&0x91)==0x91 && pRec[10]==0x33 && pRec[11]==0x33 && pRec[12]==0x34 && pRec[13]==0x33) //zhj 2014.6.5
					{
						dwData = DWBcd2Bin(DWSub33(MDW(pRec[17],pRec[16],pRec[15],pRec[14])));
						bRc=TRUE;
					}				
				}
				else
				{
					if(pHead->byCtrl==0x81 && pRec[10]==0x43 && pRec[11]==0xC3)
					{
						dwData = DWBcd2Bin(DWSub33(MDW(pRec[15],pRec[14],pRec[13],pRec[12])));
						bRc=TRUE;
					}					
				}
			}
		}
		else //485表直抄
		{
/*
			if(pMP->Cfg.Met.wDrvID == 28)
			{
				CommCfg.dwComBaud	= 2400;
			}
			else
			{
				CommCfg.dwComBaud	= 1200;
			}
*/
			if(pMP->Cfg.Met.dwBaud == 0)	//zhj 2014.7.12
			{
				if(pMP->Cfg.Met.wDrvID == 28)
				{
					CommCfg.dwComBaud	= 2400;
				}
				else
				{
					CommCfg.dwComBaud	= 1200;
				}
			}
			else
			{
				CommCfg.dwComBaud = pMP->Cfg.Met.dwBaud;
			}
#if(MUSER == MAR_HE_NAN)
			if((gSysCfgEx.dwBitConsole&BIT0) && (HLBYTE(pMP->dwPortID)==2))
			{
				CommCfg.dwComBaud = 2400;
			}
#endif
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
					if(pMP->Cfg.Met.wDrvID == 28)
					{						
						if(pHead->byCtrl==0x91 && pRec[10]==0x33 && pRec[11]==0x33 && pRec[12]==0x34 && pRec[13]==0x33)
						{
							dwData = DWBcd2Bin(DWSub33(MDW(pRec[17],pRec[16],pRec[15],pRec[14])));
							bRc=TRUE;
						}
					}
					else
					{
						if(pHead->byCtrl==0x81 && pRec[10]==0x43 && pRec[11]==0xC3)
						{
							dwData = DWBcd2Bin(DWSub33(MDW(pRec[15],pRec[14],pRec[13],pRec[12])));
							bRc=TRUE;
						}						
					}
				}
			}
		}
        gbAskBtn = TRUE;
		WinClose();
	}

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
 	DF_sprintf( g_wsTxt[nInd++].szBuf,"测量点:%03d",g_LCDMPNo );
	DF_sprintf(g_wsTxt[nInd++].szBuf,"表地址:%04x%08x",pMP->Cfg.Met.wAddrEx,pMP->Cfg.Met.dwAddr);
	DF_sprintf( g_wsTxt[nInd++].szBuf, "通讯规约:%s", GetShowDesc( GetShowByDrive(pMP->Cfg.Met.wDrvID,0),0 ) );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "所在端口:%s", GetShowDesc( GetShowByDrive(((WORD)(pMP->Cfg.Met.byPortNo&0x1F)),1),1 ) );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "用户类号:%s", GetShowDesc( GetShowByDrive(((WORD)(pMP->Cfg.Met.byUserType&0xF0)),2),2 ) );
    DF_sprintf(g_wsTxt[nInd++].szBuf,"采集器:%04x%08x",MW(pMP->Cfg.Met.byCHLAddr[5],pMP->Cfg.Met.byCHLAddr[4]),
		MDW(pMP->Cfg.Met.byCHLAddr[3],pMP->Cfg.Met.byCHLAddr[2],pMP->Cfg.Met.byCHLAddr[1],pMP->Cfg.Met.byCHLAddr[0]) );
}
void OnKey(HPARA hPara,DWORD dwKey)
{//屏蔽方向键
	if (dwKey==KEY_ESC||dwKey==KEY_ENT)
	{
		DefaultOnKey(hPara, dwKey, FALSE);
	}
}
#endif
