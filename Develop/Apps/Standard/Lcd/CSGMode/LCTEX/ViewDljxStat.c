///////////////////////////////////////////////////////////////
//	文 件 名 : ViewHarmonic.c 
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
void ViewDLJXstat(void)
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
BYTE byI;
const char *ABC[] = {"A","B","C"};
long nAI;

	SetPageMax(1);
	SetLineInfo(FONT16,4);
	DF_sprintf( g_wsTxt[nInd++].szBuf, "" );	
	DF_sprintf( g_wsTxt[nInd++].szBuf, "电流极性状态" );
	for(byI=0;byI<3;byI++)
	{
		if(mpReadAI(g_LCDMPNo,3+byI,&nAI))
		{
			if(nAI<0)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s相: 负数",ABC[byI]);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s相: 正数",ABC[byI]);
		}
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, "%s相: ----",ABC[byI]);
	}

}
#endif
