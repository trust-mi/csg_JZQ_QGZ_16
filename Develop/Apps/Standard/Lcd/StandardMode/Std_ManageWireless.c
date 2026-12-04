#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern void SubNodeInfo(HPARA hUser);
extern BOOL ReBuildNet(void);void LcdRouterInfo(HPARA hPara);
static void NetBuildInfo(HPARA hPara);
static void OnPaint(HPARA hPara,int nPage);
static void ReNetwork(HPARA hPara);

extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE]; 

const WIN_STRUCT g_wsManWL[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "主节点信息查询"	,	NULL,	LcdRouterInfo,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "从节点信息查询"	,	NULL,	SubNodeInfo,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "组网状态查询"	,		NULL,	NetBuildInfo,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "启动重新组网"	,		NULL,	ReNetwork,		NULL, 0},
};

void ManageWireLess(HPARA hPara)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
    p->pszStatus = "小无线维护";
	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsManWL, ArraySize(g_wsManWL), 1 );
	WinOnActive(pWin);
}

void NetBuildInfo(HPARA hPara)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
CHECKPTR0( pWin );

	p=&pWin->iCfg;
    p->pszStatus = "组网信息";
	p->fOnPaint = OnPaint;
	p->fOnTimeOut	= StdTimeOut;
	SetLineInfoEx(FONT16, 1, p );
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
BYTE byIndex=0;
TRouterInfo *p=GetRouterInfo();
TTime Time;
DWORD dwTime;

 	SetTxtStyle( 0, PS_WIN_LEFT|0 );
	SetLineInfo(FONT16,1);
	CHECKPTR0(p);

	if(p->byRunStatuse==1)
	{
		DF_sprintf(g_wsTxt[byIndex++].szBuf,"节点总数:%d",p->wIDNum);
		DF_sprintf(g_wsTxt[byIndex++].szBuf,"组网状态:完成!") ;
		DF_sprintf(g_wsTxt[byIndex++].szBuf,"入网节点:%d",p->wNetnum);
		DF_sprintf(g_wsTxt[byIndex++].szBuf,"离网节点:%d",p->wDeNetnum);
		Sec2Time(p->dwNetBuildSTime,&Time);
		if(p->dwNetBuildSTime == 0)
		{
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"起始时间:未开始");
		}
		else
		{
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"起始时间:%02d-%02d %02d:%02d",Time.Mon,Time.Day,Time.Hour,Time.Min);
		}
		memset(&Time,0,sizeof(TTime));
		Sec2Time(p->dwNetBuildETime,&Time);
		DF_sprintf(g_wsTxt[byIndex++].szBuf,"结束时间:%02d-%02d %02d:%02d",Time.Mon,Time.Day,Time.Hour,Time.Min);
		dwTime = (p->dwNetBuildETime - p->dwNetBuildSTime) / 60;
		DF_sprintf(g_wsTxt[byIndex++].szBuf,"组网耗时:%d min",dwTime);
	}
	else
	{
		DF_sprintf(g_wsTxt[byIndex++].szBuf,"节点总数:%d",p->wIDNum);
		if(p->dwNetBuildSTime == 0)
		{
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"组网状态:未开始") ;
		}
		else
		{
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"组网状态:组网中...") ;
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"已入网数:%d",p->wNetnum);
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"未入网数:%d",p->wDeNetnum);
			Sec2Time(p->dwNetBuildSTime,&Time);
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"起始时间:%02d-%02d %02d:%02d",Time.Mon,Time.Day,Time.Hour,Time.Min);
			dwTime = (indw(MREG_Y2KSECS) - p->dwNetBuildSTime) / 60;
			DF_sprintf(g_wsTxt[byIndex++].szBuf,"已 耗 时:%d min",dwTime);
		}
	}
}

void ReNetwork(HPARA hPara)
{
	if(ReBuildNet())
	{
		MsgBox(NULL,"启动组网...");
	}
	else
	{
		MsgBox(NULL,"启动组网失败！");
	}
	MySleep(3000);
	WinClose();
}

#endif
