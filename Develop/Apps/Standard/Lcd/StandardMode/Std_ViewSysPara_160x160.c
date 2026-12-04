#include "Flats.h"

#if(LCD_SHOW_MODE==LSM_STD)

extern WORD GetAreaCode(void);
extern WORD GetFKAddr(void);

static void OnPaint(HPARA hPara,int nPage);
char szTxt[WS_TXT_SIZE][31];
BYTE byLineShow=0;
const WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] = //因此结构共用，故修改时注意TXT结构大小
{
	{CT_TXT, 0|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[0], 31},
	{CT_TXT, 2|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[1], 31},
	{CT_TXT, 4|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[2], 31},
	{CT_TXT, 6|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[3], 31},
	{CT_TXT, 8|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[4], 31},
	{CT_TXT, 10|PS_ROW_CENT,PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[5], 31},
	{CT_TXT, 12|PS_ROW_CENT,PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[6], 31},
	{CT_COL, 2,5,1,NULL,&byLineShow,NULL,NULL,6*16},
	{CT_COL, 2,12,1,NULL,&byLineShow,NULL,NULL,6*16},
	{CT_ROW, 2,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 4,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 6,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 8,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 10,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 12,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH}
};

void ViewSysPara(HPARA hUser)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint		= OnPaint;

	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 2|MASK_PAGE_SHOW );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
TSysCfg *pSys=&gSysCfg;
int nIndx = 0;
	SetTxtStyle( 0, PS_WIN_LEFT|1 );
	if(nPage == 0)
	{
#if(LCD_EN)
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Area Code:%04x",pSys->dwCityCode);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Address:%04d",pSys->dwFKAddr);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Channel:%s","GPRS");
		DF_sprintf( g_wsTxt[nIndx++].szBuf,"MIP:%03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwIP),HLBYTE(pSys->dwIP),
			LHBYTE(pSys->dwIP),LLBYTE(pSys->dwIP) );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Port:%04d",pSys->wPortNo);
		DF_sprintf(g_wsTxt[nIndx++].szBuf, "APN:%s", pSys->APN);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Tick:%dMin",pSys->byMin_Tick);
#else
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"行政区码: %04x",pSys->dwCityCode);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"终端地址: %5d%",pSys->dwFKAddr);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  16进制: %04XH",pSys->dwFKAddr);
//		DF_sprintf(g_wsTxt[nIndx++].szBuf,"通道类型: %s","GPRS");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"主IP及端口: %5d",pSys->wPortNo);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwIP),HLBYTE(pSys->dwIP),
			LHBYTE(pSys->dwIP),LLBYTE(pSys->dwIP) );
		DF_sprintf(g_wsTxt[nIndx++].szBuf, "APN:%s", pSys->APN);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"心跳:%d分钟",pSys->byMin_Tick);
#endif
	}
	else if(nPage == 1)
	{
#if(LCD_EN)
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"User:%s",pSys->LogUser);
		DF_sprintf(g_wsTxt[nIndx++].szBuf," PSW:%s",pSys->LogPswd);
		DF_sprintf( g_wsTxt[nIndx++].szBuf,"BIP:%03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwIP_Bak),HLBYTE(pSys->dwIP_Bak),
			LHBYTE(pSys->dwIP_Bak),LLBYTE(pSys->dwIP_Bak) );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Port:%04d",pSys->wPortNo_Bak);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Ethernet:");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwNetLIP),HLBYTE(pSys->dwNetLIP),
			LHBYTE(pSys->dwNetLIP),LLBYTE(pSys->dwNetLIP) );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"Port:%04d",pSys->wLocalPort);
#else
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"用户:%s",pSys->LogUser);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"密码:%s",pSys->LogPswd);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"备IP及端口:%5d",pSys->wPortNo_Bak);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d", 
			HHBYTE(pSys->dwIP_Bak),HLBYTE(pSys->dwIP_Bak),
			LHBYTE(pSys->dwIP_Bak),LLBYTE(pSys->dwIP_Bak) );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"本地以太网:" );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %03d.%03d.%03d.%03d",
			HHBYTE(pSys->dwNetLIP),HLBYTE(pSys->dwNetLIP),
			LHBYTE(pSys->dwNetLIP),LLBYTE(pSys->dwNetLIP) );
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"本地端口:%5d",pSys->wLocalPort);
#endif
	}
}
#endif
