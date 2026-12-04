#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern void ViewCommPara(HPARA hUser);
extern void ViewMessagePara(HPARA hUser);
extern void ViewIpPara(HPARA hUser);
extern void ViewNetPara(HPARA hUser);
const WIN_STRUCT g_wsSys[] =
{
	{CT_FIXED_MENU, 4,PS_WIN_CENT,0, "1  通讯方式  ",	NULL,	ViewCommPara,		NULL, 0},
	{CT_FIXED_MENU, 6,PS_WIN_CENT,0, "2  短信中心  ",	NULL,	ViewMessagePara,		NULL, 0},
	{CT_FIXED_MENU, 8,PS_WIN_CENT,0, "3  主站IP地址",	NULL,	ViewIpPara,		NULL, 0},
	{CT_FIXED_MENU, 10,PS_WIN_CENT,0, "4  以太网参数",	NULL,	ViewNetPara,		NULL, 0},
	{CT_STATIC,     1,PS_WIN_CENT,0, "通讯参数",	    NULL,	NULL,	    NULL, 0},
};

void OpenSysMenu(void)
{
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	
	CHECKPTR0(pWin);
	p=&pWin->iCfg;

	SetWinStruct( p, g_wsSys, ArraySize(g_wsSys), 1 );
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}

#endif
