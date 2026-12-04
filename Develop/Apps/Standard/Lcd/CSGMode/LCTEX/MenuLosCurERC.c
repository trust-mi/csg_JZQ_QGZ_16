///////////////////////////////////////////////////////////////
//	文 件 名 : MenuLosCurERC.c 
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
extern void ViewEventRecord(HPARA hPara);

const WIN_STRUCT g_wsMECLosCur[]=
{
	{CT_FIXED_MENU, 3,0,0, "A相失流事件",			NULL, ViewEventRecord,	NULL, ERC_LOS_CUR_A},
	{CT_FIXED_MENU, 3,0,0, "B相失流事件",			NULL, ViewEventRecord,	NULL, ERC_LOS_CUR_B},
	{CT_FIXED_MENU, 3,0,0, "C相失流事件",			NULL, ViewEventRecord,	NULL, ERC_LOS_CUR_C},
};

void MenuLosCurERC(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsMECLosCur, ArraySize(g_wsMECLosCur), 1 );
	WinOnActive(pWin);
}

#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)