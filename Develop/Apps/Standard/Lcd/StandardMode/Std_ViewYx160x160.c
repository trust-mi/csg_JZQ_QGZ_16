#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
//extern BYTE ReadYX(void);
extern TSysData *gpSysData;
static void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
extern DWORD sys_GetStatusInfo(DWORD dwNo) ;
void ViewYx(void)
{
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnTimeOut = StdTimeOut;
	SetWinStruct(p, g_wsTxt, ArraySize(g_wsTxt),1);
	WinOnActive(pWin);
}


void OnPaint(HPARA hPara,int nPage)
{
TSysCfg *pSys=&gSysCfg;
long nInd=0;
BYTE byST=0,byCD=0;

	SetTxtStyle(0,PS_WIN_CENT);
	SetLineInfo(FONT16,1);
#if(!MOS_MSVC)
    byST = 0xFF^(BYTE)sys_GetStatusInfo(3);
    byCD = sys_GetStatusInfo(4);
#endif
 	DF_sprintf(g_wsTxt[nInd++].szBuf,"遥信状态");
	nInd++;
 	DF_sprintf(g_wsTxt[nInd++].szBuf,"序号:01 02 03 04 门");
	DF_sprintf(g_wsTxt[nInd++].szBuf,"状态:%s %s %s %s %s",
		(byST&(1<<0))?"合":"分",
		(byST&(1<<1))?"合":"分",	
		(byST&(1<<2))?"合":"分",
		(byST&(1<<3))?"合":"分",	
		(byST&(1<<7))?"合":"分");	

	DF_sprintf(g_wsTxt[nInd++].szBuf,"变位:%s %s %s %s %s",
		(byCD&(1<<0))?"\1h":"\1g",
		(byCD&(1<<1))?"\1h":"\1g",
		(byCD&(1<<2))?"\1h":"\1g",
		(byCD&(1<<3))?"\1h":"\1g",
		(byCD&(1<<7))?"\1h":"\1g");	
	DF_sprintf(g_wsTxt[nInd++].szBuf,"属性:动 动 动 动 动");
	DF_sprintf(g_wsTxt[nInd++].szBuf,"     %s %s %s %s %s",
		(pSys->byFlag_YXType&(1<<0))?"合":"断",
		(pSys->byFlag_YXType&(1<<1))?"合":"断",
		(pSys->byFlag_YXType&(1<<2))?"合":"断",
		(pSys->byFlag_YXType&(1<<3))?"合":"断",
		(pSys->byFlag_YXType&(1<<7))?"合":"断");//动合是常开
}

#endif
