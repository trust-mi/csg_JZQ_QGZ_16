///////////////////////////////////////////////////////////////
//	文 件 名 : MenuOutPhrERC.c 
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

const WIN_STRUCT g_wsMECOutPhr[]=
{
	{CT_FIXED_MENU, 3,0,0, "A相断相事件",			NULL, ViewEventRecord,	NULL, ERC_OUT_PHR_A},
	{CT_FIXED_MENU, 3,0,0, "B相断相事件",			NULL, ViewEventRecord,	NULL, ERC_OUT_PHR_B},
	{CT_FIXED_MENU, 3,0,0, "C相断相事件",			NULL, ViewEventRecord,	NULL, ERC_OUT_PHR_C},
};

void MenuOutPhrERC(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsMECOutPhr, ArraySize(g_wsMECOutPhr), 1 );
	WinOnActive(pWin);
}

#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)