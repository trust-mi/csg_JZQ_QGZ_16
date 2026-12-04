///////////////////////////////////////////////////////////////
//	文 件 名 : MenuCTInfo.c 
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
#if(MJC_TYPE==MJC_TYPE_RN8302)
#include "../../LCDcfg.h"
extern void SetCTMenu(HPARA hUser);
extern void CTAdjustStar(HPARA hPara);
extern void ViewCTStatus(HPARA hPara);

const WIN_STRUCT g_wsCTInfo[]=
{
	{CT_FIXED_MENU, 3,0,0, "CT状态查询",			NULL, ViewCTStatus,	NULL, 0},
	{CT_FIXED_MENU, 3,0,0, "CT检测设置",			NULL, SetCTMenu,	NULL, 0},
	{CT_FIXED_MENU, 3,0,0, "CT状态校准",			NULL, CTAdjustStar,	NULL, 0},
};

void MenuCTInfo(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsCTInfo, ArraySize(g_wsCTInfo), 1 );
	WinOnActive(pWin);
}

#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)