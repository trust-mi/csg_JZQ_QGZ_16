///////////////////////////////////////////////////////////////
//	文 件 名 : ViewDYXXstat.c 
//	文件功能 : 谐波查看界面
//	作    者 : 孙宏伟
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_LCT)
extern WORD g_LCDMPNo;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
static void OnPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);

extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
///////////////////////////////////////////////////////////////
void ViewDYXXstat(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);

	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
	p->fOnPaint  = OnPaint;
	p->hObj = (HPARA)g_LCDMPNo;
	p->fOnDestroy = OnDestroy;
	p->fOnKey = OnCycleKey;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1);
	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnPaint(HPARA hPara,int nPage)
{
int nInd = 0;
const char *ABC[] = {"A","B","C"};

	SetPageMax(1);
	SetLineInfo(FONT16,4);
	DF_sprintf( g_wsTxt[nInd++].szBuf, "" );	
	DF_sprintf( g_wsTxt[nInd++].szBuf, "电压相序状态" );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "" );	
	if(mpReadALMStat(g_LCDMPNo,8))
		DF_sprintf( g_wsTxt[nInd++].szBuf, "电压相序: 异常");
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, "电压相序: 正常");
}
#endif
