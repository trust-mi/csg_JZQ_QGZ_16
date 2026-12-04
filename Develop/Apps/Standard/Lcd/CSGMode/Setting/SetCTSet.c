///////////////////////////////////////////////////////////////
//	文 件 名 : MenuCTSet.c 
//	文件功能 : CT设置
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月4日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_LCT)
static char CycleSec[4];
static char CT_A[9],CT_B[9],CT_C[9];
extern DWORD Ascii2Hex(char *str, int nLen);
extern BOOL sys_CSGCTParaRead(WORD wFlag,DWORD *pPara);
extern BOOL sys_CSGCTParaWrite(WORD wFlag,DWORD *pPara);
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
static void OnDataFormat(HPARA hObj);
static void OnCommFlag(HPARA hObj);
static TListCtrl lsDataFormat={0,4},lsCommFlag={0,2};
#if(MJC_TYPE==MJC_TYPE_RN8302)
static void OnBtnOk1(HPARA hObj);
static void OnPaint1(HPARA hPara,BOOL bActive);
extern BYTE gbyCTAjustOK ;
static char szDesc[2][40];
#endif

const WIN_STRUCT g_wsCT[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "CT检测间隔(S):", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	0,14,5, NULLP,	NULLP, NULLP, CycleSec, 3},
	
	{CT_STATIC, 3|PS_ROW_CENT,0,0, "A相判据:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	3,8,11, NULLP,	NULLP, NULLP, CT_A, 8},
	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "B相判据:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	6,8,11, NULLP,	NULLP, NULLP, CT_B, 8},

	{CT_STATIC, 9|PS_ROW_CENT,0,0, "C相判据:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	9,8,11, NULLP,	NULLP, NULLP, CT_C, 8},

	{CT_BTN_OK,	12,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	12,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetCTMenu(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;
	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	p->fOnDestroy = OnDestroy;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsCT, ArraySize(g_wsCT), 3 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
DWORD dwPara[3]={0};

	DF_sprintf(CycleSec,"001");

	sys_CSGCTParaRead(0x07,dwPara);
	DF_sprintf(CT_A,"%08d",dwPara[0]);
	DF_sprintf(CT_B,"%08d",dwPara[1]);
	DF_sprintf(CT_C,"%08d",dwPara[2]);	
}

void OnBtnOk(HPARA hObj)
{
DWORD dwPara[16]={0};

	dwPara[0] = a2i(CT_A,strlen(CT_A));
	dwPara[1] = a2i(CT_B,strlen(CT_B));
	dwPara[2] = a2i(CT_C,strlen(CT_C));
	sys_CSGCTParaWrite(0x07,dwPara);
}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

/************************************************/
/*					CT校准						*/
/************************************************/
#if(MJC_TYPE==MJC_TYPE_RN8302)
const WIN_STRUCT g_wsCTM[] = 
{
	{CT_STATIC, 3,PS_WIN_CENT,0, szDesc[0], NULLP, NULLP, NULLP, 0},
	{CT_STATIC, 5,PS_WIN_CENT,0, szDesc[1], NULLP, NULLP, NULLP, 0},
	{CT_BTN_OK,	9,3,6, "确定", NULLP, OnBtnOk1, NULLP, 0},
	{CT_BTN_CANCEL|CT_DEFAULT,	9,11,6, "取消",NULLP, NULLP, NULLP, 0},
};
void CTAdjustStar(HPARA hPara)
{
	TWin *pWin;
	TDCCfg *p;
	
	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return;
	
	p=&pWin->iCfg;
	p->pszStatus = "CT整定";
	p->fOnPaint		= OnPaint1;
	SetWinStruct( p, g_wsCTM, ArraySize(g_wsCTM), 1 );
	WinOnActive(pWin);
	
}
void OnPaint1(HPARA hPara,BOOL bActive)
{
	
	memset( szDesc, 0, sizeof(szDesc) );
	
	DF_sprintf(szDesc[0],"CT将被校验");
}
void OnBtnOk1(HPARA hObj)
{
	gbyCTAjustOK = 1;	
}

#endif

#endif//#if(LCD_SHOW_MODE==LSM_CSG)