///////////////////////////////////////////////////////////////
//	文 件 名 : Std_ViewNetStatus_160x160.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年9月16日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//  2014.9.15  zhj  增加GPRS信息查询界面
///////////////////////////////////////////////////////////////
#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD )

static void OnPaint(HPARA hPara,int nPage);
static void DispNet(WIN_STRUCT *pWS,DWORD dwNo);
extern WIN_STRUCT g_wsTxt[];
extern int GetNetInfo(DWORD *pdwIP,DWORD *pdwMask,BYTE *pHWAddr);
extern BOOL GetModuleImsi(char* IMSI);

void ViewNetStatus(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;

	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return;
	p=&pWin->iCfg;
	p->fOnPaint		= OnPaint;
	p->fOnTimeOut	= StdTimeOut;

	SetLineInfoEx(FONT16, 3, p);
	SetWinStruct( p, g_wsTxt, WS_TXT_SIZE, 1 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
	if (nPage==0)
	{
		DispNet(g_wsTxt,0);
	}
}

void DispNet(WIN_STRUCT *pWS,DWORD dwNo)
{
char szIP[20];
BYTE byCard, byInd=0;
char sIMSI[28];
TSysData *p=gpSysData;

	SetTxtStyle( 0, 1|PS_WIN_LEFT );

	GetModuleStatus(&byCard,szIP);
	if(Var.byLinkStat & BIT0)
	{
		if(Var.byLogStat & BIT0)
			strcpy(pWS[byInd++].szBuf,"状态:登录成功");
		else
			strcpy(pWS[byInd++].szBuf,"状态:已建立连接");
	}
	else
	{
		strcpy(pWS[byInd++].szBuf,"状态:网络准备...");
	}

#if(LCD_EN)
	DF_sprintf(pWS[byInd++].szBuf,"Signal:%d",Var.byModuleSignal);
#else
	DF_sprintf(pWS[byInd++].szBuf,"信号强度:%d",Var.byModuleSignal);
#endif
	szIP[19] = 0;
	DF_sprintf(pWS[byInd++].szBuf,"IP:%s",szIP);
	GetModuleImsi(sIMSI);
	sIMSI[27] = 0;
	DF_sprintf(pWS[byInd++].szBuf,"IMSI460%s",sIMSI);
 	DF_sprintf(pWS[byInd++].szBuf,"月通信流量:%08d",p->MData.Sta[8]);   
 	DF_sprintf(pWS[byInd++].szBuf,"月掉线次数:%08d",p->MData.Sta[10]);   
}
#endif
