#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern void AddMeterPara(HPARA);
extern void MeterSelectMp(HPARA);

extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static void OnDestroy(HPARA hPara);
const WIN_STRUCT g_wsMMPM[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "增加表计",	NULL,	AddMeterPara,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "修改表计",	NULL,	MeterSelectMp,	NULL, 2},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "删除表计",	NULL,	MeterSelectMp,	NULL, 3},
//	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "立即抄表",	NULL,	MeterSelectMp,	NULL, 4},
};


void MaintainMeterPara(HPARA hPara)
{
	TWin *pWin;
	TDCCfg *p;

	TSysCfg *pSysCfg=&gSysCfg;
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( MaintainMeterPara );
		return;
	}
 
	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
   	SetCanAutoClose(FALSE);
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	SetWinStruct(p, g_wsMMPM, ArraySize(g_wsMMPM), 1);
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
#endif
