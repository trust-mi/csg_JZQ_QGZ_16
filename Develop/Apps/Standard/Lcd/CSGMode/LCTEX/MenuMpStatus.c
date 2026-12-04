///////////////////////////////////////////////////////////////
//	文 件 名 : MenuMpStatus.c 
//	文件功能 : 事件记录菜单文件
//	作    者 : 张东
//	创建时间 : 2015年7月11日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#include "../../LCDcfg.h"
extern void MeterSelectMp(HPARA);
extern void ViewModule(HPARA hUser);

const WIN_STRUCT g_wsMpStatus[]=
{
	{CT_FIXED_MENU, 3,0,0, "终端状态",			NULL, ViewModule,		NULL, LCD_VS_STST},
	{CT_FIXED_MENU, 3,0,0, "电压断相",			NULL, MeterSelectMp,	NULL, MS_MP_DYDX},
	{CT_FIXED_MENU, 3,0,0, "电流极性",			NULL, MeterSelectMp,	NULL, MS_MP_DLJX},
	{CT_FIXED_MENU, 3,0,0, "电压相序",			NULL, MeterSelectMp,	NULL, MS_MP_DYXX},
};

void MenuMpStatus(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsMpStatus, ArraySize(g_wsMpStatus), 1 );
	WinOnActive(pWin);
}

#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)