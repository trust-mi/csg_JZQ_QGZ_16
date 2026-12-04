#include "Flats.h"
#if(MLCD_KEYBOARD)

#include "win.h"
#include "LcdDrv.h"

extern void MoveToLeft(TEdit *p);
extern void MoveToRight(TEdit *p);
extern void InsertChar(TEdit *p,char ch);
extern void DeleteChar(TEdit *p);


static void OnPaint(HPARA hPara,BOOL bActive);
static void OnKey(HPARA hObj,DWORD dwKey);
static void FixKeyBoardPos( TWin *pWin, TRc *pRcParent );

#if(LSM_7 == LCD_SHOW_MODE|| LCD_SHOW_MODE==LSM_STD)
extern BOOL gbAskBtn;
#endif
#define MC  16
#define MR  6
#define MAXKEY 96
//纯数字在Edit中处理，不再考虑纯数字状态 -王福广 2008-11-22
//功能键ID
#define FK_EDIT_FOCUS	MAXKEY

static int nSelect=FK_EDIT_FOCUS;
const char START_CHAR=' ';

void KeyBoard_OnActive( TEdit *pParent )
{
TWin *pWin;
TDCCfg *p;

	pWin=WinOpen();
	if(NULLP==pWin)
		return;

	p=&pWin->iCfg;

	FixKeyBoardPos( pWin, &pParent->Cfg.Rc );

	pWin->iCfg.nTopLH = 1;
	pWin->iCfg.nBottomLH  = 1;
	pWin->iCfg.byLeftLM = 0xc0;//0xE4;
	pWin->iCfg.byRightLM = 0xc0;//0x27;

	p->fOnActive	= NULL;
	p->fOnKey		= OnKey;
	p->fOnPaint		= OnPaint;
	p->fOnTimeOut	= NULLP;
	pWin->IsDCWin = TRUE;
	pWin->ibKeepBackGround = TRUE;
	nSelect = FK_EDIT_FOCUS;
	p->hObj = pParent;
	WinOnActive(pWin);
}

//根据父窗口确定键盘位置
void FixKeyBoardPos( TWin *pWin, TRc *pRcParent )
{
TDCCfg *p = &pWin->iCfg;
	p->Rc.Left = ECHAR_W(GetFont());//起始列
	p->Rc.Width = MLCD_WIDTH-CCHAR_W(GetFont());//宽度
	p->Rc.Height = 3*CCHAR_H(GetFont())+6;//高度
	SelectDC(MDC_DESK);
	if ( MLCD_HEIGHT-GetTop(0)-(pRcParent->Top+pRcParent->Height) >= (p->Rc.Height+10) ) 
	{//下方空间足够
		p->Rc.Top = GetTop(0)+pRcParent->Top+pRcParent->Height+1;//起始行
		pWin->ibStatus = TRUE;
		pWin->ibTitle = FALSE;
	}
	else
	{
		p->Rc.Top = GetTop(0)+pRcParent->Top - p->Rc.Height - 1;//起始行
		pWin->ibStatus = FALSE;
		pWin->ibTitle = TRUE;
	}
	SelectDC(MDC_USER);
}

void OnKey(HPARA hObj,DWORD dwKey)
{
TEdit *pEdit=(TEdit *)hObj;

	switch(dwKey)
	{
	case KEY_LEFT:
		if (nSelect == FK_EDIT_FOCUS) 
		{//当光标在Edit时，左右键用于左右移动Edit光标
			MoveToLeft(pEdit);
			RedrawAll();
			return;
		}
//		break;
	case KEY_RIGHT:
		if (nSelect == FK_EDIT_FOCUS) 
		{//当光标在Edit时，左右键用于左右移动Edit光标
			MoveToRight(pEdit);
			RedrawAll();
			return;
		}
		StandarSelectKey(dwKey,&nSelect,FK_EDIT_FOCUS,MC);
		break;
	case KEY_DOWN:
		if (nSelect == FK_EDIT_FOCUS )
		{
			nSelect = MC/2;
			pEdit->bFocus = FALSE;
			RedrawAll();
			return;
		}
		StandarSelectKey(dwKey,&nSelect,FK_EDIT_FOCUS,MC);
		break;
	case KEY_UP:
		if (nSelect == FK_EDIT_FOCUS )
		{
			nSelect = FK_EDIT_FOCUS-MC/2;
			pEdit->bFocus = FALSE;
			RedrawAll();
			return;
		}
		StandarSelectKey(dwKey,&nSelect,FK_EDIT_FOCUS,MC);
		break;
	case KEY_ENT:
		switch( nSelect )
		{
		case FK_EDIT_FOCUS://退出
#if(LSM_7 == LCD_SHOW_MODE|| LCD_SHOW_MODE==LSM_STD)
			gbAskBtn = TRUE;
#endif
			WinClose();
			WinOnKey( KEY_ENT );//自动关闭Edit的编辑状态
			return;
		default:
			InsertChar(pEdit, (char)(nSelect+START_CHAR));
			break;
		}
		RedrawAll();
		return;
	case KEY_ESC:
		if ( nSelect != FK_EDIT_FOCUS )
		{
			nSelect = FK_EDIT_FOCUS;
			pEdit->bFocus = TRUE;
			RedrawAll();
			return;
		}
		else
		{//光标在OK处，ESC删除一个字母
			DeleteChar(pEdit);
			RedrawAll();
			return;
		}
		break;
	default:
		return;
	}
	WinOnPaint();
}


void OnPaint(HPARA hObj,BOOL bActive)
{
int i,j;
char Buf[2];
TMenu Menu;
char ch=START_CHAR;

	Buf[1]=0;
	Menu.Top=0;
	memset( &Menu, 0, sizeof(Menu) );

	Menu.pszMenu=Buf;
	Menu.pszStatus =NULLP;
	//显示键盘
	for(i=0;i<MR;i++)
	{
		Menu.Left=0;
		for(j=0;j<MC;j++)
		{
			if (i*MC+j>=MAXKEY)
			{//无需显示的菜单
				i = MR;
				break;
			}
			else
			{
				Buf[0]=	ch++;
			}
			AddMenu(&Menu,nSelect==(Buf[0]-START_CHAR));
			Menu.Left+= ECHAR_W(GetFont());
		}
		Menu.Top+= CCHAR_H(GetFont());
	}
	if (nSelect==FK_EDIT_FOCUS)
#if(LCD_EN)	
	{
		SetTitle(0, PS_WIN_CENT,"\1fCONFIRM\1eDEL");
		SetStatus(0, PS_WIN_CENT,"\1fCONFIRM\1eDEL");
	}
	else
	{
		SetTitle(0, PS_WIN_CENT,"\1fINSETT\1eRETURN");
		SetStatus(0, PS_WIN_CENT,"\1fINSERT\1eRETURN");
	}
#else
	{
		SetTitle(0, PS_WIN_CENT,"\1f确认\1e删除");
		SetStatus(0, PS_WIN_CENT,"\1f确认\1e删除");
	}
	else
	{
		SetTitle(0, PS_WIN_CENT,"\1f插入\1e返回");
		SetStatus(0, PS_WIN_CENT,"\1f插入\1e返回");
	}
#endif
}

#endif
