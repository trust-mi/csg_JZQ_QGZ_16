#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD)

static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] ; //因此结构共用，故修改时注意TXT结构大小

void ViewIpPara(HPARA hUser)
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

	DF_sprintf(g_wsTxt[nIndx++].szBuf,"  　主站IP地址");
	nIndx++;
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"主用IP及端口:%5d",pSys->wPortNo);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d",
		HHBYTE(pSys->dwIP),HLBYTE(pSys->dwIP),
		LHBYTE(pSys->dwIP),LLBYTE(pSys->dwIP) );

	DF_sprintf(g_wsTxt[nIndx++].szBuf,"备用IP及端口:%5d",pSys->wPortNo_Bak);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d", 
		HHBYTE(pSys->dwIP_Bak),HLBYTE(pSys->dwIP_Bak),
		LHBYTE(pSys->dwIP_Bak),LLBYTE(pSys->dwIP_Bak) );		

	DF_sprintf(g_wsTxt[nIndx++].szBuf, "APN:%s", pSys->APN);
}
#endif
