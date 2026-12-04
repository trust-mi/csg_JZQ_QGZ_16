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
#if(MAX_YK_NUM)
#include "../../LCDcfg.h"
extern void ViewControl(HPARA hUser);

const WIN_STRUCT g_wsControl[]=
{
	{CT_FIXED_MENU, 3,0,0, "功  控",			NULL, ViewControl,	NULL, CONTROL_PK},
	{CT_FIXED_MENU, 3,0,0, "购电控",			NULL, ViewControl,	NULL, CONTROL_BEK},
	{CT_FIXED_MENU, 3,0,0, "月电控",			NULL, ViewControl,	NULL, CONTROL_MEK},
};

void MenuControl(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsControl, ArraySize(g_wsControl), 1 );
	WinOnActive(pWin);
}
#endif
#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)