///////////////////////////////////////////////////////////////
//	文 件 名 : DateSelect.c
//	文件功能 : 日期选择界面
//	作    者 : 孙宏伟
//	创建时间 : 2015年03月30日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "LCDcfg.h"
DWORD g_dwLcdMins=0; //液晶选择的当前时间,分钟
static void OnCreate(HPARA);
static void OnBtnOk(HPARA);
extern void SelectMp(HPARA);
extern void MeterSelectMp(HPARA hPara);
extern void ViewPowerCut(HPARA hPara);
static char szBuf[30];
static char szDate[11];
static BYTE g_SelectType=0;

const WIN_STRUCT g_wsST[] = 
{
	{CT_STATIC,			1|PS_ROW_CENT,	PS_WIN_CENT,			0,	szBuf,				NULL,	NULL,	NULL,	0 },
	{CT_STATIC,			3|PS_ROW_CENT,	1,						0,	"  请选择查询日期",	NULL,	NULL,	NULL,	0 },
	{CT_EDIT|CT_E_DATE,	5,				PS_WIN_CENT,			11,	NULL,				NULL,	NULL,	szDate,	10},
	{CT_BTN,			8,				PS_WIN_CENT|PS_FORWAD|4,6,	"确定",				NULL,	OnBtnOk,NULL,	0 },
	{CT_BTN_CANCEL,		8,				PS_WIN_CENT|4,			6,	"取消",				NULL,	NULL,	NULL,	0 },
};

void SelectTime(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	g_SelectType = (BYTE)(DWORD)hUser;
	CHECKPTR0(pWin);
	p	= &pWin->iCfg;

	p->fOnCreate = OnCreate;
	if (g_SelectType==TIMETYPE_DAY
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
		|| g_SelectType ==POWER_CUT_DAY
#endif
		)
	{
		DF_sprintf(szBuf ,"日数据查询");
	}
	else if (g_SelectType==TIMETYPE_MON
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
		|| g_SelectType == POWER_CUT_MON
#endif
		)
	{
		DF_sprintf(szBuf ,"月数据查询");
	}
	else if (g_SelectType == TIMETYPE_HIS)
	{
		DF_sprintf(szBuf,"历史数据查询");
	}
	SetLineInfoEx(FONT16,8, p);
	SetWinStruct( p, g_wsST, ArraySize(g_wsST), 1 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hObj)
{
TTime time;
DWORD dwMins=0;

	GetTime(&time);
	if((g_SelectType == 0)||(g_SelectType == 2)
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
		|| g_SelectType == POWER_CUT_DAY
#endif		
		)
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
		time.Day = 1;
	}
	if((g_SelectType == TIMETYPE_DAY)
		|| (g_SelectType == TIMETYPE_HIS)
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
		|| g_SelectType == POWER_CUT_DAY
#endif
		)
	{
	    DF_sprintf( szDate, "%04d-%02d-%02d", time.wYear, time.Mon, time.Day );
	}
	else
	{
	    DF_sprintf( szDate, "%04d-%02d   ", time.wYear, time.Mon );
	}
}

void OnBtnOk(HPARA hObj)
{
	TTime time = {0},Time1;
	time.wYear = a2i(szDate, 4);
	time.Mon = a2i(&szDate[5], 2);

	GetTime(&Time1);
	if (g_SelectType==TIMETYPE_MON
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
		|| g_SelectType == POWER_CUT_MON
#endif
		)
	{//月数据
		time.Day = 1;
		if(!TimeIsValid(&time))
		{
			MsgBox(NULL,"输入日期无效!");
			MySleep(500);
			WinClose();
			return;
		}
		else if(((Time1.wYear==time.wYear)&&(Time1.Mon <= time.Mon))
			||(Time1.wYear < time.wYear))
		{
			MsgBox(NULL,"输入日期冻结未到!");
			MySleep(500);
			WinClose();
			return;
		}
#if(HIS_ST_SAVETIME == YES)
		if(time.Mon == 12)
		{
			time.Mon = 1;
			time.wYear ++;
		}
		else
			time.Mon ++;
#endif
		g_dwLcdMins = Time2Min(&time);
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
		if(g_SelectType == POWER_CUT_MON)
			ViewPowerCut((HPARA)POWER_CUT_MON);
		else
#endif
		MeterSelectMp((HPARA)MS_MP_MONTH);
	}
	else
	{
		time.Day = a2i(&szDate[8], 2);
		if(!TimeIsValid(&time))
		{
			MsgBox(NULL,"输入日期无效!");
			MySleep(500);
			WinClose();
			return;
		}
		else if(((Time1.wYear==time.wYear)&&(Time1.Mon == time.Mon)&&(Time1.Day <=time.Day))
			||((Time1.wYear==time.wYear)&&(Time1.Mon < time.Mon))||(Time1.wYear < time.wYear))
		{
			MsgBox(NULL,"输入日期冻结未到!");
			MySleep(500);
			WinClose();
			return;
		}
		g_dwLcdMins = Time2Min(&time);
#if(HIS_ST_SAVETIME == YES)
		g_dwLcdMins +=1440;
#endif
		if (g_SelectType==TIMETYPE_DAY)
		{//日数据
			MeterSelectMp((HPARA)MS_MP_DAY);
		}
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
		else if(g_SelectType == POWER_CUT_DAY)
		{//停电日数据
			ViewPowerCut((HPARA)POWER_CUT_DAY);
		}
#endif
		else
		{//历史数据
			MeterSelectMp((HPARA)MS_MP_HIS);
		}
	}
}
#endif