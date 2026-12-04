#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)


extern void RealDataMenu(HPARA);
extern void ParaView_Set(HPARA);
extern void Run_Maintain(HPARA hUser);

const WIN_STRUCT g_wsOMM[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "测量点数据显示",	NULL,	RealDataMenu,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "参数设置与查看",	NULL,	ParaView_Set,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "终端管理与维护",	NULL,	Run_Maintain,		NULL, 0},
};

void OpenMainMenu(void)
{	
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	CHECKPTR0( pWin );

	p=&pWin->iCfg;

	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsOMM, ArraySize(g_wsOMM), 1 );
	WinOnActive(pWin);
}
#endif
