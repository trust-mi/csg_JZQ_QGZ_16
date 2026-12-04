///////////////////////////////////////////////////////////////
//	文 件 名 : ViewReadingStat.c 
//	文件功能 : 抄表统计数据
//	作    者 : 张顺
//	创建时间 : 2017年6月22日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "../Apps/Standard/Router_CSG/RouterDriver_CSG.h"
#if(LCD_SHOW_MODE==LSM_CSG_CON)
static  void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
static BYTE byDataType;
extern WORD GetMPNum(BYTE byType);
extern WORD GetMPNumByPort(BYTE byPortNo);

void LcdChaoBiaoInfo(HPARA hPara)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p = &pWin->iCfg;
	byDataType = (BYTE)	hPara;
	p->fOnPaint  = OnPaint;
	p->fOnTimeOut	= StdTimeOut;
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 2 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
TRouter_CSG *pRouterApp = NULL;
BYTE byIndex;
TTime Time;
	
	pRouterApp = GetRouterApp_CSG();
	CHECKPTR0(pRouterApp);
	SetLineInfo(FONT16,4);
	SetTxtStyle(0,1|PS_WIN_LEFT);
	byIndex = 0;	
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "  抄表统计数据");
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "载波表总数量:%u", pRouterApp->wIDNum);
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "载波表成功数量:%u", pRouterApp->wCollectOkNum);
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "重点表成功数量:%u", pRouterApp->wVIPOkNum);
	Sec2Time(pRouterApp->dwStarTime,&Time);
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "%04u-%02u-%02u %02u:%02u:%02u",
		Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	Sec2Time(pRouterApp->dwEndTime,&Time);
	DF_sprintf(g_wsTxt[byIndex++].szBuf, "%04u-%02u-%02u %02u:%02u:%02u",
		Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);	
}
#endif