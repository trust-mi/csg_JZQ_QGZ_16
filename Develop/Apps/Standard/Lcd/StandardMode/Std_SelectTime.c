#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

DWORD g_dwLcdMins=0; //液晶选择的当前时间,分钟

static void OnCreate(HPARA);
static void OnBtnOk(HPARA);
extern void SelectMp(HPARA);
extern void MeterSelectMp(HPARA hPara);
static char szBuf[30];
static char szDate[11];
static BYTE g_SelectType=0;

const WIN_STRUCT g_wsST[] = 
{
	{CT_STATIC,			1|PS_ROW_CENT,PS_WIN_CENT,0,	szBuf,NULL,	NULL,	NULL, 0},
	{CT_STATIC,			3|PS_ROW_CENT,1,0,	"请选择查询日期",NULL,	NULL,	NULL, 0},
	{CT_EDIT|CT_E_DATE,	5,PS_WIN_CENT,11,	NULL,	NULL,	NULL,	szDate,	10},
	{CT_BTN,			8,PS_WIN_CENT|PS_FORWAD|4,6,"确定",	NULL,	OnBtnOk,	NULL,	0},
	{CT_BTN_CANCEL,		8,PS_WIN_CENT|4,6,			"取消",	NULL,	NULL,		NULL,	0},
};

void SelectTime(HPARA hUser)
{
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	g_SelectType = (BYTE)(DWORD)hUser;
	CHECKPTR0(pWin);
	p	= &pWin->iCfg;

	p->fOnCreate = OnCreate;
	if (g_SelectType==0)
	{
		DF_sprintf(szBuf ,"日数据查询");
	}
	else if (g_SelectType==1)
	{
		DF_sprintf(szBuf ,"月数据查询");
	}
	SetLineInfoEx(FONT16,8, p);
	SetWinStruct( p, g_wsST, ArraySize(g_wsST), 1 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hObj)
{
	TTime time;
	DWORD dwMins=0;
	if (g_dwLcdMins==0)
	{
		GetTime(&time);
		if(g_SelectType == 0)
		{
			dwMins = Time2Min(&time);
			dwMins -= 1440;
			Min2Time(dwMins,&time);
		}
		else
		{
			time.Mon --;
			if(time.Mon == 0)
			{
				time.Mon = 12;
				time.wYear --;
			}
		}
	}
	else
	{
		Min2Time(g_dwLcdMins, &time);
	}
	if(g_SelectType == 0)
	    DF_sprintf( szDate, "%04d-%02d-%02d", time.wYear, time.Mon, time.Day );
	else
	    DF_sprintf( szDate, "%04d-%02d   ", time.wYear, time.Mon );
}
void OnBtnOk(HPARA hObj)
{
	TTime time = {0};
	time.wYear = a2i(szDate, 4);
	time.Mon = a2i(&szDate[5], 2);

	if (g_SelectType==0)
	{//
		time.Day = a2i(&szDate[8], 2);
		if(!TimeIsValid(&time))
		{
			MsgBox(NULL,"输入日期无效!");
			MySleep(500);
			WinClose();
		    return;
		}
		g_dwLcdMins = Time2Min(&time);
     	MeterSelectMp((HPARA)5);
	}
	else if (g_SelectType==1)
	{//月数据
		time.Day = 1;
		if(!TimeIsValid(&time))
		{
			MsgBox(NULL,"输入日期无效!");
			MySleep(500);
			WinClose();
		    return;
		}
		g_dwLcdMins = Time2Min(&time);
	    MeterSelectMp((HPARA)6);
	}
}
#endif//#if(LCD_SHOW_MODE==LSM_5)
