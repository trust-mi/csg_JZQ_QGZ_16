#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD)

static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] ; //因此结构共用，故修改时注意TXT结构大小

void ViewPositionInfo(void)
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
BYTE byLong[5],byLat[5];

	SetTxtStyle( 0, PS_WIN_LEFT|1 );
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"   地理位置信息");
	nIndx++;
	sys_CfgReadF91(byLong,byLat);
	//经度
	if(byLong[4]&BIT7)
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"西经:");
	else
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"东经:");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %03d度%02d分%02d.%02d秒",
		(byLong[4]&0x0F)*100 + (byLong[3]>>4)*10 + (byLong[3]&0x0F),
		(byLong[2]>>4)*10 + (byLong[2]&0x0F),
		(byLong[1]>>4)*10 + (byLong[1]&0x0F),
		(byLong[0]>>4)*10 + (byLong[0]&0x0F));
	//纬度
	if(byLat[4]&BIT7)
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"南纬:");
	else
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"北纬:");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %03d度%02d分%02d.%02d秒",
		(byLat[4]&0x0F)*100 + (byLat[3]>>4)*10 + (byLat[3]&0x0F),
		(byLat[2]>>4)*10 + (byLat[2]&0x0F),
		(byLat[1]>>4)*10 + (byLat[1]&0x0F),
		(byLat[0]>>4)*10 + (byLat[0]&0x0F));
}
#endif
