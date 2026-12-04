#include "Flats.h"
#include "LcdDrv.h"

#if(MLCD_MSGBOX)

#include "win.h"

static char *gpszMsg;
static void OnKey(HPARA hObj,DWORD dwKey);
static void OnPaint(HPARA hObj,BOOL bActive);
#if(LSM_7 == LCD_SHOW_MODE || LCD_SHOW_MODE==LSM_STD)
extern BOOL gbAskBtn;
#endif
void MsgBox(char *pszTille,char *pszMsg)
{
TWin *pWin;
TDCCfg *p; 
DWORD Len1;
DWORD Len;

	pWin=WinOpen();
	if(NULLP==pWin)
		return;
	
	gpszMsg=pszMsg;

	p=&pWin->iCfg;
	
	p->Rc.Height = 3*CCHAR_H(GetFont());//高度
	Len1 = GetStrPixelLen(pszTille);
	Len = GetStrPixelLen(pszMsg);

	Len = max((DWORD)(5*CCHAR_W(GetFont())),max(Len, Len1) );
	p->Rc.Width = min(MLCD_WIDTH, Len + 2*CCHAR_W(GetFont()));
	p->nTopLH =1;//上框高度
	p->nBottomLH =1;//底框高度
	if (p->Rc.Width==MLCD_WIDTH)
	{
		p->byLeftLM = 0X80;//左框样式
		p->byRightLM = 0x80; //右框样式
	}
	else
	{
		p->byLeftLM = 0XF6;//左框样式
		p->byRightLM = 0xDE; //右框样式
	}
	
	p->fOnKey		= OnKey;
	p->fOnPaint		= OnPaint;
	pWin->ibStatus = FALSE;
	pWin->ibTitle = FALSE;
	
	pWin->ibKeepBackGround = TRUE;
	WinOnActive(pWin);
}

void OnKey(HPARA hObj,DWORD dwKey)
{
	switch(dwKey)
	{
	case KEY_ESC:
	case KEY_ENT:
#if(LSM_7 == LCD_SHOW_MODE|| LCD_SHOW_MODE==LSM_STD)
		gbAskBtn = TRUE;
#endif
		WinClose();
		return;
	}
}

void OnPaint(HPARA hObj,BOOL bActive)
{
	TxtOutEx(PS_WIN_CENT, PS_WIN_CENT, gpszMsg, GetFont());
}

#endif
