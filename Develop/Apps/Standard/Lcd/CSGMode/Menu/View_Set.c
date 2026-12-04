///////////////////////////////////////////////////////////////
//	文 件 名 : Std_ModeView_Set_CSG.C 
//	文件功能 : 查看相关参数界面
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月2日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
static BYTE g_bySelMode,g_byViewType;
extern void ViewModule(HPARA hUser);
static void OnBtnView(HPARA hObj);
static void OnBtnSet(HPARA hObj);
static void OnPaint(HPARA hPara,int nPage);
extern void MeterSelectMp(HPARA hPara);
extern void SetLcdTime(HPARA hUser);
extern void MaintainMeterPara(HPARA);
extern void OpenSysMenu(void);
extern void SetUpPara(HPARA hPara);
extern void TerminalNo(HPARA hUser);
//////.....extern void SetJLPara(HPARA hUser);
extern void SetTestChanel(HPARA hUser);
extern BYTE byRS485InMeter;

extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] ; //因此结构共用，故修改时注意TXT结构大小

const WIN_STRUCT g_wsModev_s[]=
{
	{CT_FIXED_MENU, 3,PS_WIN_CENT,0, "1 查询模式",	NULL,	OnBtnView,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "2 设置模式",	NULL,	OnBtnSet,		NULL, 0},
};

void ModeView_Set(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0( pWin );
    g_bySelMode = (BYTE)(DWORD)hUser;
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsModev_s, ArraySize(g_wsModev_s), 1 );
	WinOnActive(pWin);
}

//////////////////////////////////////////////////////////////////////
// 查询模式															//
//////////////////////////////////////////////////////////////////////
void OnBtnView(HPARA hObj)
{
	if (g_bySelMode == LCD_VS_MP)
	{//查看电表参数
		MeterSelectMp((HPARA)MS_MP_PARA);
	}
	else
	{//调用参数查看模块
		ViewModule((HPARA)g_bySelMode);
	}
}

//////////////////////////////////////////////////////////////////////
// 设置模式															//
//////////////////////////////////////////////////////////////////////
void OnBtnSet(HPARA hObj)
{
    if (g_bySelMode == LCD_VS_MP)
	{//设置电能表参数
		MaintainMeterPara(hObj);
	}
	else if(g_bySelMode == LCD_VS_TIME)
	{//设置终端时间
		SetLcdTime(hObj);
	}
	else if(g_bySelMode == LCD_VS_NO)
	{//设置终端地址
		TerminalNo(hObj);
	}
	else if(g_bySelMode == LCD_VS_TC)
	{//设置测试通道
        SetTestChanel(hObj); 
	}
	else if (g_bySelMode == LCD_VS_JL)//
	{//设置级联参数
/////.....		SetJLPara(hObj);
	}
}
#endif//if(MD_CSG2015)