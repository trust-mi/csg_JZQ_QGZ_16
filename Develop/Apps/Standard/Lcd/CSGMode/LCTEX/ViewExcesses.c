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
void ViewHarmonic(void)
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

	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 16|MASK_PAGE_SHOW);

	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnPaint(HPARA hPara,int nPage)
{
int nInd = 0;
TTime time={0};
TSysCfg *pSys=&gSysCfg;
	
	SetLineInfo(FONT16,4);

}
#endif
