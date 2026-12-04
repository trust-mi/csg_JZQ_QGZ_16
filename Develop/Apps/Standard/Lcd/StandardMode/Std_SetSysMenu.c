#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern void SetCommPara(HPARA hUser);
extern void SetMessagePara(HPARA hUser);
extern void SetIpPara(HPARA hUser);
extern void SetNetPara(HPARA hUser);
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static void OnDestroy(HPARA hPara);
const WIN_STRUCT g_wsSetSys[] =
{
	{CT_FIXED_MENU, 4,PS_WIN_CENT,0, "1  通讯方式  ",	NULL,	SetCommPara,		NULL, 0},
	{CT_FIXED_MENU, 6,PS_WIN_CENT,0, "2  短信中心  ",	NULL,	SetMessagePara,		NULL, 0},
	{CT_FIXED_MENU, 8,PS_WIN_CENT,0, "3  主站IP地址",	NULL,	SetIpPara,		NULL, 0},
	{CT_FIXED_MENU, 10,PS_WIN_CENT,0, "4  以太网参数",	NULL,	SetNetPara,		NULL, 0},
	{CT_STATIC,     1,PS_WIN_CENT,0, "通讯参数",	    NULL,	NULL,	    NULL, 0},
};

void SetUpPara(HPARA hPara)
{
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	TSysCfg *pSysCfg=&gSysCfg;
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( SetUpPara );
		return;
	}	
	CHECKPTR0(pWin);
	SetCanAutoClose(FALSE);
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	SetWinStruct( p, g_wsSetSys, ArraySize(g_wsSetSys), 1 );
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
#endif
