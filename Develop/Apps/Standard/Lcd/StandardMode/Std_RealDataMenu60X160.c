#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern void MeterSelectMp(HPARA);
extern void SelectTime(HPARA hUser);

const WIN_STRUCT g_wsRDM[]=
{
	{CT_FIXED_MENU, 4,PS_WIN_CENT,0, "1 实时数据",	NULL,	MeterSelectMp,		NULL, 0},
	{CT_FIXED_MENU, 6,PS_WIN_CENT,0, "2 日 数 据",	NULL,	SelectTime,	        NULL, 0},
	{CT_FIXED_MENU, 8,PS_WIN_CENT,0, "3 月 数 据",    NULL,	SelectTime,			NULL, 1},
	{CT_STATIC, 1,PS_WIN_CENT,0, "测量点数据",    NULL,	NULL,			NULL, 1},
};
const WIN_STRUCT g_wsRDM2[]=
{
	{CT_FIXED_MENU, 4,PS_WIN_CENT,0, "1 日 数 据",	NULL,	SelectTime,	        NULL, 0},
	{CT_FIXED_MENU, 6,PS_WIN_CENT,0, "2 月 数 据",    NULL,	SelectTime,			NULL, 1},
	{CT_STATIC, 1,PS_WIN_CENT,0, "测量点数据",    NULL,	NULL,			NULL, 1},
};

void RealDataMenu(void)
{
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	CHECKPTR0( pWin );

	p=&pWin->iCfg;

	SetLineInfoEx(FONT16, 6, p );
	//实时数据抄读方式 zhj 2015.3.4
	if(gSysCfg.byRouter&BIT0) //点抄
		SetWinStruct( p, g_wsRDM2, ArraySize(g_wsRDM2), 1 );
	else
		SetWinStruct( p, g_wsRDM, ArraySize(g_wsRDM), 1 );
	WinOnActive(pWin);
}

#endif
