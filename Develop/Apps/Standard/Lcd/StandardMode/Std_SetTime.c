#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static void OnCreate(HPARA hPara);
void OnBtnTime(HPARA hPara);
extern void OnBtnAsk(HPARA hPara);
static void OnDestroy(HPARA hPara);
static char szDate[11];
static char szTime[9];
const WIN_STRUCT g_wsTM[] = 
{
	{CT_STATIC,			1,	PS_WIN_CENT,	0,	"终端时钟设置",	NULL,	NULL,		NULL,	0},
	{CT_EDIT|CT_E_DATE,	4,	PS_WIN_CENT,	11,	NULL,			NULL,	NULL,		szDate, 10},
	{CT_EDIT|CT_E_TIME,	8,	PS_WIN_CENT,	9,	NULL,			NULL,	NULL,		szTime,	8},
	{CT_BTN,			12,	3,	6,	"确定",			NULL,	OnBtnAsk,	NULL,	2},
	{CT_BTN_CANCEL,		12,	11,	6,	"取消",			NULL,	NULL,		NULL,	0},
};

void SetLcdTime(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;


	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( SetLcdTime );
		return;
	}
	
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return ;
   	SetCanAutoClose(FALSE);
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	p->fOnDestroy = OnDestroy;
	pWin->ibKeepBackGround = TRUE;
	SetWinStruct( p, g_wsTM, ArraySize(g_wsTM), 1 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TTime time;

	GetTime(&time);
	DF_sprintf( szDate, "%04d-%02d-%02d", time.wYear, time.Mon, time.Day );
	DF_sprintf( szTime, "%02d:%02d:%02d", time.Hour,  time.Min, time.Sec );
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
/*
void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("确认", "确认修改时间?",OnBtnOk,  NULL, NULL, NULL);
}
*/

void OnBtnTime(HPARA hPara)
{
TTime time= {0};

	time.wYear = a2i(szDate, 4);
	time.Mon   = a2i(&szDate[5], 2);
	time.Day   = a2i(&szDate[8], 2);
	time.Hour  = a2i(szTime, 2);
 	time.Min   = a2i(&szTime[3], 2); 
	time.Sec   = a2i(&szTime[6], 2);
	SetTime(&time);
	WinClose();
}
#endif

