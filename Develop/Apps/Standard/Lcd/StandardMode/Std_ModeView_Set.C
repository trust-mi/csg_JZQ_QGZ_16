///////////////////////////////////////////////////////////////
//	文 件 名 : Std_ModeView_Set.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.5.28 zhj 湖北用户终端地址读设和显示用16进制
//	2014.6.12 zhj 对河南用户设置逻辑地址时进行阻止（不允许按键更改逻辑地址）
//	2014.6.18 zhj 对湖北用户终端地址以两种进制设置（孝感要求10进制、恩施和宜昌要求16进制）
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

static BYTE g_bySelMode;
static void OnBtnView(HPARA hObj);
static void OnBtnSet(HPARA hObj);
#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
static void OnModSel(HPARA hObj);
extern void CheckPass( FV_H fvh );
extern BYTE gbyPassOK;
#endif
static void ViewTerminalNo(void);
static void OnPaint(HPARA hPara,int nPage);
extern void MeterSelectMp(HPARA hPara);
extern void MaintainMeterPara(HPARA);
extern void OpenSysMenu(void);
extern void SetUpPara(HPARA hPara);
extern void TerminalNo(HPARA hUser);
extern void ViewPositionInfo(void);
extern void SetPositionInfo(HPARA hUser);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] ; //因此结构共用，故修改时注意TXT结构大小
const WIN_STRUCT g_wsModev_s[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "1 查询模式",	NULL,	OnBtnView,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "2 设置模式",	NULL,	OnBtnSet,		NULL, 0},
};

#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
const WIN_STRUCT g_wsMod[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "1 10进制模式",	NULL,	TerminalNo,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "2 16进制模式",	NULL,	TerminalNo,		NULL, 1},
};
#endif

void ModeView_Set(HPARA hUser)
{	
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	CHECKPTR0( pWin );
    g_bySelMode = (BYTE)(DWORD)hUser;//0 通讯 1 电表
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsModev_s, ArraySize(g_wsModev_s), 1 );
	WinOnActive(pWin);
}

void OnBtnView(HPARA hObj)
{
    if(g_bySelMode == 0)
	{
       OpenSysMenu();
	}
	else if(g_bySelMode ==1)
	{
        MeterSelectMp((HPARA)1);
	}
	else if(g_bySelMode ==2)
	{
        ViewTerminalNo();
	}
	else if(g_bySelMode == 3)
	{
        ViewPositionInfo();
	}
}

void OnBtnSet(HPARA hObj)
{
    if(g_bySelMode == 0)
	{
      SetUpPara(hObj);
	}
	else if(g_bySelMode ==1)
	{
        MaintainMeterPara(hObj);
	}
	else if(g_bySelMode ==2)
	{
//#if(MUSER == MAR_HE_NAN)	//zhj 2014.7.21 改为允许超级用户改终端编号
//		MsgBox("提示", " 操作受限!"); //zhj 2014.6.12 河南不允许现场更改逻辑地址
#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
		OnModSel(hObj);
#else
        TerminalNo(hObj);
#endif
	}
	else if(g_bySelMode == 3)
	{
        SetPositionInfo(hObj);
	}
}

#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
void OnModSel(HPARA hObj)
{
TWin *pWin = WinOpenOnDesk();
TSysCfg *pSysCfg=&gSysCfg;
TDCCfg *p;

	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( OnModSel );
		return;
	}
	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsMod, ArraySize(g_wsMod), 1 );
	WinOnActive(pWin);
}
#endif

void ViewTerminalNo(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint		= OnPaint;

	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}
void OnPaint(HPARA hPara,int nPage)
{
TSysCfg *pSys=&gSysCfg;
int nIndx = 0;

	SetTxtStyle( 0, PS_WIN_LEFT|1 );
//	DF_sprintf(g_wsTxt[nIndx++].szBuf,"      ");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"     终端编号");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"      ");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"行政区划：%04X",pSys->dwCityCode);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"      ");
#if((MUSER == MAR_JIANG_SU) || (MUSER == MAR_SHAN_DONG) || (MUSER == MAR_ZHE_JIANG)) //zhj 2015.1.5
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"终端地址：%04x",pSys->dwFKAddr);
#elif(MUSER == MAR_HU_BEI)  //zhj 2014.6.18
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"终端地址：%05d",pSys->dwFKAddr);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"      ");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"   (HEX)：%04xH",pSys->dwFKAddr);
#else
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"终端地址：%05d",pSys->dwFKAddr);
#endif
}

#endif
