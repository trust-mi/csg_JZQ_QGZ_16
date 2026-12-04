#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern BOOL ReqDeNetID(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum);
extern BOOL ReqIDInfo(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum);
extern BOOL ReqInNetID(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum);
extern WORD StaIDNum(void);
extern BOOL IsZbMP(WORD wMPNo);
extern TMP *pGetMPEx(DWORD dwAddr, WORD wAddrEx);
static void DownIDInfo(HPARA hPara);
static void InNetIDInfo(HPARA hPara);
static void DeNetIDInfo(HPARA hPara);
static void GatherTime(HPARA hPara);
static void OnPaint(HPARA hPara,int nPage);
static void OnPaint2(HPARA hPara,int nPage);
static void OnPaint3(HPARA hPara,int nPage);
static void OnPaint4(HPARA hPara,int nPage);

extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE]; 

const WIN_STRUCT g_wsManSubNode[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "下载电表信息"	,	NULL,	DownIDInfo,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "在网电表信息"	,	NULL,	InNetIDInfo,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "组网故障信息"	,	NULL,	DeNetIDInfo,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "最后抄表时间"	,	NULL,	GatherTime,		NULL, 0},
};

void SubNodeInfo(void)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
    p->pszStatus = "从节点信息";
	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsManSubNode, ArraySize(g_wsManSubNode), 1 );
	WinOnActive(pWin);
}

/////////////////////////////////////////////
void DownIDInfo(HPARA hPara)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TRouterInfo *pRInfo=GetRouterInfo();
BYTE byPage=(pRInfo->wIDNum+5)/6;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
    p->pszStatus = "下载电表信息";
	p->fOnPaint = OnPaint;
	SetLineInfoEx(FONT16, 1, p );
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), (BYTE)(byPage==0?1:byPage) );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
BYTE byIndex=0;
TRouterInfo *p=GetRouterInfo();
BYTE addr[6][6],byNum,i;
DWORD dwAddr;
WORD wAddrEx;
TMP *pMP;

 	SetTxtStyle( 0, PS_WIN_CENT|0 );
	SetLineInfo(FONT16,1);
	CHECKPTR0(p);
	
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "下载电表信息(%d)", p->wIDNum);
	if(p->wIDNum == 0)
		return;
	if(ReqIDInfo((WORD)(nPage*6), 6, &addr[0][0], &byNum))
	{
		for(i=0; i<byNum; i++)
		{
			dwAddr  = MDW(addr[i][2],addr[i][3],addr[i][4],addr[i][5]);
			wAddrEx = MW(addr[i][0],addr[i][1]);
			if(pMP=pGetMPEx(dwAddr,wAddrEx))
			{
				 if(strlen(pMP->Cfg.Met.tMeterWork.szSubVer))
					DF_sprintf(g_wsTxt[byIndex++].szBuf, "%03d %02x%02x%02x%02x%02x%02x 0%02s",nPage*6+i+1,addr[i][0],addr[i][1],addr[i][2],addr[i][3],addr[i][4],addr[i][5],pMP->Cfg.Met.tMeterWork.szSubVer);
				else
					DF_sprintf(g_wsTxt[byIndex++].szBuf, "%03d %02x%02x%02x%02x%02x%02x 000",nPage*6+i+1,addr[i][0],addr[i][1],addr[i][2],addr[i][3],addr[i][4],addr[i][5]);
			}
			else
				DF_sprintf(g_wsTxt[byIndex++].szBuf, "%03d %02x%02x%02x%02x%02x%02x 000",nPage*6+i+1,addr[i][0],addr[i][1],addr[i][2],addr[i][3],addr[i][4],addr[i][5]);
		}
	}
	else
	{
		DF_sprintf(g_wsTxt[byIndex++].szBuf, "获取失败！");
	}
}
/////////////////////////////////////////////

/////////////////////////////////////////////
void InNetIDInfo(HPARA hPara)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TRouterInfo *pRInfo=GetRouterInfo();
BYTE byPage=(pRInfo->wNetnum+5)/6;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
    p->pszStatus = "在网电表信息";
	p->fOnPaint = OnPaint2;
	SetLineInfoEx(FONT16, 1, p );
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), (BYTE)(byPage==0?1:byPage) );
	WinOnActive(pWin);
}

void OnPaint2(HPARA hPara,int nPage)
{
BYTE byIndex=0;
TRouterInfo *p=GetRouterInfo();
BYTE addr[6][6],byNum,i,byRelay;
DWORD dwAddr;
WORD wAddrEx;
TMP *pMP;

 	SetTxtStyle( 0, PS_WIN_CENT|0 );
	SetLineInfo(FONT16,1);
	CHECKPTR0(p);
	
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "在网电表信息(%d)", p->wNetnum);
	if(p->wNetnum == 0)
		return;
	if(ReqInNetID((WORD)(nPage*6), 6, &addr[0][0], &byNum))
	{
		for(i=0; i<byNum; i++)
		{
			dwAddr  = MDW(addr[i][2],addr[i][3],addr[i][4],addr[i][5]);
			wAddrEx = MW(addr[i][0],addr[i][1]);
			if(pMP=pGetMPEx(dwAddr,wAddrEx))
				byRelay = pMP->Cfg.Met.tMeterWork.byRelayDeep;
			DF_sprintf(g_wsTxt[byIndex++].szBuf, "%03d %02x%02x%02x%02x%02x%02x %02d",nPage*6+i+1,addr[i][0],addr[i][1],addr[i][2],addr[i][3],addr[i][4],addr[i][5],byRelay);
		}
	}
	else
	{
		DF_sprintf(g_wsTxt[byIndex++].szBuf, "获取失败！");
	}
}
/////////////////////////////////////////////

/////////////////////////////////////////////
void DeNetIDInfo(HPARA hPara)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TRouterInfo *pRInfo=GetRouterInfo();
BYTE byPage=(pRInfo->wDeNetnum+5)/6;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
    p->pszStatus = "组网故障信息";
	p->fOnPaint = OnPaint3;
	SetLineInfoEx(FONT16, 1, p );
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), (BYTE)(byPage==0?1:byPage) );
	WinOnActive(pWin);
}

void OnPaint3(HPARA hPara,int nPage)
{
BYTE byIndex=0;
TRouterInfo *p=GetRouterInfo();
BYTE addr[6][6],byNum,i;

 	SetTxtStyle( 0, PS_WIN_CENT|0 );
	SetLineInfo(FONT16,1);
	CHECKPTR0(p);
	
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "组网故障信息(%d)", p->wDeNetnum);
	if(p->wDeNetnum == 0)
		return;
	if(ReqDeNetID((WORD)(nPage*6), 6, &addr[0][0], &byNum))
	{
		for(i=0; i<byNum; i++)
		{
			DF_sprintf(g_wsTxt[byIndex++].szBuf, "%03d %02x%02x%02x%02x%02x%02x",nPage*6+i+1,addr[i][0],addr[i][1],addr[i][2],addr[i][3],addr[i][4],addr[i][5]);
		}
	}
	else
	{
		DF_sprintf(g_wsTxt[byIndex++].szBuf, "获取失败！");
	}
}
/////////////////////////////////////////////

/////////////////////////////////////////////
void GatherTime(HPARA hPara)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TRouterInfo *pRInfo=GetRouterInfo();
BYTE byPage;

	if(Var.bySysInit & BIT0) //系统初始化完成
		byPage=(StaIDNum()+5)/6;
	CHECKPTR0( pWin );
	p=&pWin->iCfg;
    p->pszStatus = "最后抄表时间";
	p->fOnPaint = OnPaint4;
	SetLineInfoEx(FONT16, 1, p );
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), (BYTE)(byPage==0?1:byPage) );
	WinOnActive(pWin);
}

void OnPaint4(HPARA hPara,int nPage)
{
BYTE byIndex=0,i;
TRouterInfo *p=GetRouterInfo();
WORD wNo,wCnt=0,wIDNum;
TTime Time;
TMP *pMP;

 	if(Var.bySysInit & BIT0) //系统初始化完成
		wIDNum=StaIDNum();
	SetTxtStyle( 0, PS_WIN_CENT|0 );
	SetLineInfo(FONT16,1);
	CHECKPTR0(p);
	
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "最后抄表时间(%d)", wIDNum);
	if(wIDNum == 0)
		return;

	for(wNo=MP_STARTNO; wNo<MAX_MP_NUM; wNo++)
	{
		if(!IsZbMP(wNo))
			continue;
		pMP = pGetMP(wNo);
		wCnt ++;
		for(i=0; i<6; i++)
		{
			if(wCnt>nPage*6 && wCnt<=nPage*6+6)
			{
				Sec2Time(pMP->Cfg.Met.tMeterWork.dwSuccTime,&Time);
				if(pMP->Cfg.Met.tMeterWork.dwSuccTime == 0)
				{
					DF_sprintf(g_wsTxt[byIndex++].szBuf, "%03d xxxx-xx-xx xx:xx",wCnt);
				}
				else
				{
					DF_sprintf(g_wsTxt[byIndex++].szBuf, "%03d %04d-%02d-%02d %02d:%02d",wCnt,Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min);
				}
				break;
			}
		}
	}
}
/////////////////////////////////////////////

#endif
