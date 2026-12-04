#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern void ViewAlamInfo(HPARA hPara);
extern ViewYx(HPARA hPara);
extern void LcdSysInfo(HPARA hUser);
extern void ModeView_Set(HPARA hUser);

const WIN_STRUCT g_wsData[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "1.系统信息",	NULL,	LcdSysInfo,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "2.遥信信息",	NULL,	ViewYx,		NULL, 0},
//.	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "3.事件信息",	NULL,	ViewAlamInfo,		NULL, 1},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "4.位置信息",	NULL,	ModeView_Set,		NULL, 3},
};

void TerminalData(HPARA hUser)
{	
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	CHECKPTR0( pWin );

	p=&pWin->iCfg;

	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsData, ArraySize(g_wsData), 1 );
	WinOnActive(pWin);
}
#endif
