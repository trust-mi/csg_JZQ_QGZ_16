#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern void SetLcdTime(HPARA hUser);
extern void SetPass(HPARA hUser);
void ModeView_Set(HPARA hUser);

const WIN_STRUCT g_wsParav_s[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "通信通道设置",	NULL,	ModeView_Set,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "电能表参数设置",	NULL,	ModeView_Set,		NULL, 1},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "集中器时间设置",	NULL,	SetLcdTime,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "界面密码设置",	NULL,	SetPass,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "集中器编号",    	NULL,	ModeView_Set,  NULL, 2},
};

void ParaView_Set(HPARA hUser)
{	
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	CHECKPTR0( pWin );

	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsParav_s, ArraySize(g_wsParav_s), 1 );
	WinOnActive(pWin);
}
#endif
