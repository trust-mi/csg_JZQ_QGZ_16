///////////////////////////////////////////////////////////////
//	文 件 名 : SetLCD.c .c 
//	文件功能 : 调节液晶对比度&亮度 
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月3日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
static void OnBtnSet(HPARA hPara);

const WIN_STRUCT g_wsLSM[]=
{
	{CT_STATIC, 2|PS_ROW_CENT,PS_WIN_CENT,0, "液晶调节", NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 5|PS_ROW_CENT,PS_WIN_CENT,0, "对比度", NULLP, NULLP, NULLP, 0},
 	{CT_BTN,5, 2,3,		"-",	NULLP, OnBtnSet, NULLP,		BACKLIGHT_MINUS},
	{CT_BTN,5,15,3,		"+",	NULLP, OnBtnSet, NULLP,		BACKLIGHT_PLUS},

	{CT_STATIC, 8|PS_ROW_CENT,PS_WIN_CENT,0, "背光亮度", NULLP, NULLP, NULLP, 0},
	{CT_BTN,8, 2,3,		"-",	NULLP, OnBtnSet, NULLP,		CONTRAST_PLUS},
	{CT_BTN,8,15,3,		"+",	NULLP, OnBtnSet, NULLP,		CONTRAST_MINUS},

};

void LcdSet(HPARA hPara)
{
TWin *pWin;
TDCCfg *p;

	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	SetWinStruct(p, g_wsLSM, ArraySize(g_wsLSM), 2);
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}

void OnBtnSet(HPARA hPara)
{
	ContrastBright((BYTE)(DWORD)hPara);
}
#endif//#if(MD_CSG2015)