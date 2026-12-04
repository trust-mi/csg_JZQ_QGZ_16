#include "Flats.h"
#include <string.h>
#if(LCD_SHOW_MODE==LSM_STD)
BYTE g_byType;
static void OnBttnOk(HPARA hUser);
extern void OnBtnPass(HPARA hObj);
extern void OnBtnAddr(HPARA hObj);
extern void OnBtnTime(HPARA hObj);
extern void OnBtnPosition(HPARA hPara);
static char szBuf[30];
const WIN_STRUCT g_wsBtn[] = 
{
	{CT_STATIC,        1,PS_WIN_CENT,6,  szBuf,	                     NULL, NULL, NULL,         0},

	{CT_BTN_CANCEL,	   8,PS_WIN_CENT|PS_FORWAD|4,6, "取消",              NULL, NULL, NULL,     0},
	{CT_BTN,	       8,PS_WIN_CENT|4,6, "确定",                        NULL, OnBttnOk, NULL,         0},
};

void OnBtnAsk(HPARA hPara)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
char *pBuf=NULL;
  
	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	g_byType = (BYTE)(DWORD)hPara;
//	pWin->ibStatus = FALSE;
	memset(szBuf,0,sizeof(szBuf));
	if(g_byType == 0)
	    pBuf = "确定修改地址?";
	else if(g_byType == 1)
		pBuf = "确定修改密码?";
	else if(g_byType == 2)
		pBuf = "确定修改时间?";
	else if(g_byType == 3)
		pBuf = "确定修改位置?";

	memcpy(szBuf,pBuf,sizeof(szBuf));
	SetLineInfoEx(FONT16,4, p);
	SetWinStruct( p, g_wsBtn, ArraySize(g_wsBtn), 1 );
	WinOnActive(pWin);
}
void OnBttnOk(HPARA hObj)
{
	if(g_byType == 0)
        OnBtnAddr(hObj);	
	else if(g_byType == 1)
		OnBtnPass(hObj);
	else if(g_byType == 2)
		OnBtnTime(hObj);
	else if(g_byType == 3)
		OnBtnPosition(hObj);
	WinClose();
}
#endif