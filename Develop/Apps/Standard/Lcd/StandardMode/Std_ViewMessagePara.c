#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD)

static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] ; //因此结构共用，故修改时注意TXT结构大小

void ViewMessagePara(HPARA hUser)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint		= OnPaint;

	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
TSysCfg *pSys=&gSysCfg;
int nIndx = 0;

	SetTxtStyle( 0, PS_WIN_LEFT|1 );
    SetPageMax(2);
	if(nPage == 0)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"    短信中心");
		
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"主站号码:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"%s",pSys->Phone);
		nIndx++;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"短信中心:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"%s",pSys->SMS);
	}
	else if(nPage == 1)
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"    短信中心");
		
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"用户名:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"%s",pSys->LogUser);
        nIndx++;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"密码:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"%s",pSys->LogPswd);
	}
}
#endif
