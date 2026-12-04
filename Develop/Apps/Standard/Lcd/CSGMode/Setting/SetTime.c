///////////////////////////////////////////////////////////////
//	文 件 名 : SetTime.c 
//	文件功能 : 终端时钟设置
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月4日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
void OnBtnTime(HPARA hPara);
static void OnCreate(HPARA hPara);
extern void OnBtnAsk(HPARA hPara);
static void OnDestroy(HPARA hPara);
static char szDate[11];
static char szTime[9];

const WIN_STRUCT g_wsTM[] = 
{
	{CT_STATIC,			1,	PS_WIN_CENT, 0,	 "终端时钟设置", NULL, NULL,	 NULL,	0},
	{CT_EDIT|CT_E_DATE,	4,	PS_WIN_CENT, 11, NULL,			 NULL, NULL,	 szDate,10},
	{CT_EDIT|CT_E_TIME,	8,	PS_WIN_CENT, 9,	 NULL,			 NULL, NULL,	 szTime,8},
	{CT_BTN,			12,	3,			 6,	 "确定",		 NULL, OnBtnAsk, NULL,	BTN_MOD_TIME},
	{CT_BTN_CANCEL,		12,	11,			 6,	 "取消",		 NULL, NULL,	 NULL,	0},
};

void SetLcdTime(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;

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

	memset(szDate,0,sizeof(szDate));
	memset(szTime,0,sizeof(szTime));
	GetTime(&time);
	DF_sprintf( szDate, "%04d-%02d-%02d", time.wYear, time.Mon, time.Day );
	DF_sprintf( szTime, "%02d:%02d:%02d", time.Hour,  time.Min, time.Sec );
}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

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
