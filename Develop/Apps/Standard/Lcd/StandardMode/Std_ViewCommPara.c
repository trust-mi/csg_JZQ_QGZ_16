#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD)

static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] ; //因此结构共用，故修改时注意TXT结构大小

void ViewCommPara(HPARA hUser)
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

	DF_sprintf(g_wsTxt[nIndx++].szBuf,"    通讯方式");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"重发次数: %d次",pSys->byRetryNum);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"重拨间隔: %d秒",pSys->wSecs_ReDialInterval);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"重拨次数: %d次",pSys->byVRetryNum);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"心跳周期: %d分",pSys->byMin_Tick);
    switch(pSys->byVMode&0x03)
	{
		case 2:DF_sprintf(g_wsTxt[nIndx++].szBuf,"在线方式: %s", "被动激活");break;
		case 3:DF_sprintf(g_wsTxt[nIndx++].szBuf,"在线方式: %s", "时段在线");break;
		default:DF_sprintf(g_wsTxt[nIndx++].szBuf,"在线方式: %s", "永久在线");break;
	}
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"无通讯时间:%d分",pSys->byMins_NoComData);

}
#endif
