#include "Flats.h"

#include "win.h"
#include "LcdDrv.h"


extern void DrawWinBorder(void);
extern void DrawRowOrColBar(void);
extern TEdit g_Edit;
extern TList g_List;

#if(MLCD_CURVE)
extern TCurve g_Curve;
#endif//#if(MLCD_CURVE)

static int Select2CtrlIndx(int nSel);
static int CtrlIndx2Select(int nIndx);
static BOOL CanSelected( const WIN_STRUCT *pWSSingle );
static int nOldSelect = -1;
static BYTE s_byOldPage = 0;
static BYTE bCanAutoClose = 0;
static void ShowPageHint(void);
static void ShowAlmint(void);

BOOL bUpdateEnable;
void UpdateScreen(void);
void CheckWinCfg(TRc *pRc);
#if(CYCLE_DISP)
BOOL gbCycle=FALSE;
#endif
extern WORD	NoKeyCount;
extern BOOL	EnablePopWin;
#if(LSM_7 == LCD_SHOW_MODE|| LCD_SHOW_MODE==LSM_STD)
extern WORD g_LCDMPNo;
extern BOOL gbAskBtn;
#endif
#if(MD_CSG2015)
extern WORD g_LCDMPNo;
#endif
BYTE BatteryVol = 0;	//电池容量

//全局刷新标题栏
FV_V fWinFreshTitle = NULLP;
TWin *pWinDeskTop = NULLP;
TWin *pOldWin;
int g_nCurStuTop=0,g_nCurStuLeft=0;
char g_szCurStatusMsg[30] = {'\0'};
DWORD g_dwLastKeyTm = 0;
typedef union U_CTRL_CFG
{
	TButtonCfg Bc;
	TEditCfg Ec;
	TListCfg Lc;
#if(MLCD_CURVE)
	TCurveCfg Cc;
#endif
}U_CTRL_CFG;
typedef union U_CTRL
{
	TButton Btn;
	TEdit	Edit;
	TList	List;
	TMenu Menu;
#if(MLCD_CURVE)
	TCurve Curve;
#endif
}U_CTRL;


TWin *WinOpen(void)
{
int i,j,k;
TDCCfg *p;

	for(i=0;i<MAX_WINNUM;i++)
	{
		if(!Win[i].bOpen)
			break;
	}

	if(i>=MAX_WINNUM)
		return NULLP;

	memset(&Win[i],0,sizeof(TWin));
	Win[i].bOpen=TRUE;

#if(CYCLE_DISP)
	if(gbCycle)//2011.10.19 sj
	{
		for(j=0;j<MAX_WINNUM;j++)
		{
			if(&Win[j] == pWinDeskTop)
			{
				k = j;
				continue;
			}
			if(j == i)
				continue;
			Win[j].bOpen = FALSE;
		}
		Win[i].hFather = &Win[k];
		gbCycle = FALSE;
	}
	else
#endif
	    Win[i].hFather = pAW;
	p=&Win[i].iCfg;
	p->Rc.Top = -1;
	p->Rc.Left = -1;
	p->Rc.Height= MLCD_HEIGHT;
	p->Rc.Width= MLCD_WIDTH;

	p->nTopLH =2;//上框高度
	p->nBottomLH =2;//底框高度
	p->byLeftLM = 0;//左框样式
	p->byRightLM = 0; //右框样式

	p->byPageMax = 1;
	p->byCurPage = 0;
	Win[i].ibTitle = TRUE;
	Win[i].ibStatus = TRUE;
	Win[i].iUnionHeight = CCHAR_H(GetFont()); //单元高度
	if(pAW)
		pAW->hSon = &Win[i];

	return &Win[i];
}
//在桌面窗口的内部建立窗口
TWin *WinOpenOnDesk(void)
{
TWin *pWin;
TDCCfg *p;
	if (pWinDeskTop == NULLP)
	{
		return NULLP;
	}
	pWin = WinOpen();
	if (pWin==NULLP)
	{
		return NULLP;
	}
	pWin->ibTitle = FALSE;
	pWin->ibStatus = TRUE;
	p = &pWin->iCfg;
	p->Rc.Top = pWinDeskTop->DeskUsrDC.Rc.Top-1;
	p->Rc.Left = -1;
	p->Rc.Height= MLCD_HEIGHT-p->Rc.Top-p->nBottomLH+1;
	p->Rc.Width= MLCD_WIDTH;
	p->nTopLH = 0;//上框高度
	p->nBottomLH = 0;//底框高度


	return pWin;
}

TWin *WinOpenEx( BYTE byID )
{
TWin *pWin = WinOpen();
	if (pWin!=NULLP)
	{
		pWin->WinID = byID;
	}
	return pWin;
}

BOOL WinIsOpen(BYTE byID)
{
int i;
	for(i=0;i<MAX_WINNUM;i++)
	{
		if( byID == Win[i].WinID && Win[i].bOpen)
		{//
			return TRUE;
		}
	}
	return FALSE;
}

void WinClose(void)
{
TDCCfg *p=&pAW->iCfg;
TWin *pFather;
BOOL bIsDCWin = pAW->IsDCWin;
	if(NULLP==pAW->hFather)
		return;//根窗口
#if(LSM_7 == LCD_SHOW_MODE || LCD_SHOW_MODE==LSM_STD)
	if(gbAskBtn != TRUE)
        g_LCDMPNo = 0;
	gbAskBtn = FALSE;
#endif
	if(p->fOnDestroy)
		p->fOnDestroy(pAW->iCfg.hObj);

	pAW->bOpen = FALSE;
	pFather=(TWin*)(pAW->hFather);
	pFather->hSon = NULLP;
	pAW = pFather;
	if ( !bIsDCWin )
	{
		RedrawAll();//如果不是DC窗口全部显示一次
	}
	else
	{
		SetWinDirty();
		if (pAW->iCfg.fOnActive)
			pAW->iCfg.fOnActive(pAW);
	}
}
TWin* GetActiveWin(void)
{
	return pAW;
}
void WinOnActive(HPARA hWin)
{
TWin *pWin=(TWin *)hWin;
TDCCfg *p;

	bUpdateEnable=FALSE;

	pAW=pWin;

	if(NULLP==pAW->iCfg.fOnActive)
	{
		pAW->iCfg.fOnActive= WinOnActive;
		ConvertDC();
		DefaultOnCreate(pAW->iCfg.hObj);
		if(pAW->iCfg.fOnCreate)
			pAW->iCfg.fOnCreate(pAW->iCfg.hObj);
	}

	DrawWinBorder();


	p=&pAW->iCfg;
	s_byOldPage = p->byCurPage;
	if(p->fOnInit)
		p->fOnInit(pAW->iCfg.hObj);

	WinOnPaint();

	if(NULLP==pAW->hSon)
	{
		bUpdateEnable=TRUE;
		UpdateScreen();
	}
}
//根据控件结构和当前选择控件，计算当前是第几页,返回开始刷新的下标
int GetShowStartInd(void)
{
TDCCfg *pc=&pAW->iCfg;
int i, nStartInd=0;
	if (GetMaxSelectEx(pc)==0)
	{//没有选择性控件
		return 0;
	}
	if ( pc->_nCurSelect==0 )
	{
		pc->byCurPage = 0;
		if( pc->byCurPage != s_byOldPage )
		{//翻页
			SetWinDirty();
			ClearWin();//换页清屏
			s_byOldPage = pc->byCurPage;
		}
		return 0;
	}
	if ( (pc->pWinStruct[0].ct&CT_MASK) == CT_MENU )
	{//菜单窗口，根据 LINES_OF_PAGE 判断分页
		pc->byCurPage = pc->_nCurSelect/MENUS_PER_PAGE(pc->_nMenuMax);
		if( pc->byCurPage != s_byOldPage )
		{//翻页
			SetWinDirty();
			ClearWin();//换页清屏
			s_byOldPage = pc->byCurPage;
		}
		return 0;
	}
	//根据当前选择控件，计算属于第几页
	pc->byCurPage = 0;
	for ( i=0; i<pc->byWinStructSize; ++i )
	{
		if ( (pc->pWinStruct[i].ct&CT_MASK) == CT_PAGE )
		{
			if ( Select2CtrlIndx(pc->_nCurSelect) < i )
			{//在此页之前
				if( s_byOldPage != pc->byCurPage )
				{
					SetWinDirty();
					ClearWin();//换页清屏
					s_byOldPage = pc->byCurPage;
				}
				return nStartInd;
			}
			pc->byCurPage++;
			nStartInd = i+1;
		}
	}
	//底部
	if (s_byOldPage != pc->byCurPage)
	{
		SetWinDirty();
		ClearWin();//换页清屏
		s_byOldPage = pc->byCurPage;
	}
	return nStartInd;
}
//返回当前页的第一个选择下标
int GetStartSelect(void)
{
	TDCCfg *pc=&pAW->iCfg;
	int i, nPage=0,nSelCnt=0;

	CHECKPTR(pc, 0);
	CHECKPTR(pc->pWinStruct, 0);
	if (pc->_nMenuMax!=0)
	{//菜单
		return pc->byCurPage*MENUS_PER_PAGE(pc->_nMenuMax);
	}
	else
	{//普通控件
		for ( i=0; i<pc->byWinStructSize; ++i )
		{
			if (CanSelected(&pc->pWinStruct[i]))
			{
				nSelCnt++;
			}
			if ( (pc->pWinStruct[i].ct&CT_MASK) == CT_PAGE )
			{
				++nPage;
			}
			if (nPage==pc->byCurPage)
			{
				return nSelCnt;
			}
		}
	}
	return 0;
}

//是否需要重画
BOOL NeedRedraw( int nInd )
{
TDCCfg *pc=&pAW->iCfg;
	if (pAW->IsDirty)
	{
		return TRUE;
	}
	if ( nInd == Select2CtrlIndx( pc->_nCurSelect )
		|| nInd == Select2CtrlIndx( nOldSelect ))
	{
		return TRUE;
	}
	return FALSE;	
}
//TRUE-只读 FALSE-可写
BOOL IsReadOnly( const WIN_STRUCT *pWSSingle )
{
	CHECKPTR(pWSSingle, TRUE);
	if ( (pWSSingle->ct&CT_RDONLY)&&pWSSingle->Ctrl!=NULLP )
	{
		if ((*(BYTE*)pWSSingle->Ctrl)==1) //1-只读，其他不只读
		{//只读
			return TRUE;
		}
	}
	return FALSE;
}
void DefaultOnPaint(HPARA hPara,int nPage)
{
U_CTRL_CFG ucc;
U_CTRL uc;
long i,nCurSelInd=0, nMenuHgt=0, nStartInd=0;
TDCCfg *pc=&pAW->iCfg;
long nRow, nCol, nMaxSel;
char szSpace[MLCD_WIDTH];
TPOINT pt;
	//页码规整
	if( pc->byCurPage >= (pc->byPageMax&~MASK_PAGE_SHOW) && pc->byCurPage!=0 )
	{
		pc->byCurPage = 0;
		bAutoRedraw = TRUE;
		return;
	}
	CHECKPTR0(pc->pWinStruct);
	nMaxSel = GetMaxSelectEx( pc );
	if (pc->_nCurSelect>0 && pc->_nCurSelect>=nMaxSel && nMaxSel!=0 )
	{//删除时情况
		ClearWin();
		pc->_nCurSelect = nMaxSel-1;
	}
	//弹出式菜单特殊处理
	if ( (pc->pWinStruct[0].ct&CT_MASK) == CT_POP_MENU )
	{
		nMenuHgt = GetMenuHeigh( pc->_nLineSpace&MASK_LINE_SPACE, nMaxSel );
		if( pc->Rc.Height != nMenuHgt )
		{
			pc->Rc.Height = nMenuHgt;	//高度
			UpdateDC( pc, TRUE );
			return;
		}
	}
	nStartInd = GetShowStartInd();
	nCurSelInd = Select2CtrlIndx(pc->_nCurSelect);

	for ( i=nStartInd; i<pc->byWinStructSize; ++i )
	{
		switch ( pc->pWinStruct[i].ct&CT_MASK )
		{
		case CT_ROW:
			if ( (pc->pWinStruct[i].Ctrl==NULLP)||(*(BYTE*)pc->pWinStruct[i].Ctrl) )
			{
				int nTmpRow = GetRowEx( pc->pWinStruct[i].Top, CCHAR_H(GetFont()), 0 );
				int nTmpCol = GetColEx( pc->pWinStruct[i].Left, pc->pWinStruct[i].nSize );
				if (PS_ROW_CENT==(pc->pWinStruct[i].Top&PS_STY_MASK))
				{
					nTmpRow += CCHAR_H(GetFont())/4;
				}
				else if (PS_ROW_BTM==(pc->pWinStruct[i].Top&PS_STY_MASK))
				{
					nTmpRow += CCHAR_H(GetFont())/2;
				}
				RowLine(nTmpRow, nTmpCol, ToPixelLen(pc->pWinStruct[i].nSize), pc->pWinStruct[i].Width, 0xFF);
			}
			break;
		case CT_COL:
			if ( (pc->pWinStruct[i].Ctrl==NULLP)||(*(BYTE*)pc->pWinStruct[i].Ctrl) )
			{
				ColLineEx( pc->pWinStruct[i].Top, pc->pWinStruct[i].Left, pc->pWinStruct[i].nSize, (BYTE)pc->pWinStruct[i].Width );
			}
			break;
/*
		case CT_COL_MOVE:
			if ( (pc->pWinStruct[i].Ctrl!=NULLP) )
			{
				if (i==nCurSelInd)
				{//当前焦点
					DX_PPLine( *(long*)pc->pWinStruct[i].Ctrl+HIWORD(pc->pWinStruct[i].nSize),
						HIWORD(pc->pWinStruct[i].nSize)+GetTop(0),
						*(long*)pc->pWinStruct[i].Ctrl+HIWORD(pc->pWinStruct[i].nSize),
						GetTop(0)+HIWORD(pc->pWinStruct[i].nSize)+LOWORD(pc->pWinStruct[i].nSize), 0 );
				}
				else
				{
					DX_PPLine( *(long*)pc->pWinStruct[i].Ctrl+HIWORD(pc->pWinStruct[i].nSize),
						HIWORD(pc->pWinStruct[i].nSize)+GetTop(0),
						*(long*)pc->pWinStruct[i].Ctrl+HIWORD(pc->pWinStruct[i].nSize),
						GetTop(0)+HIWORD(pc->pWinStruct[i].nSize)+LOWORD(pc->pWinStruct[i].nSize), 1 );
				}
			}
			break;
*/
		case CT_TXT:
			nRow = pc->pWinStruct[i].Top;
			nCol = pc->pWinStruct[i].Left;
			if (pc->_nRowStyle&PS_STY_MASK )
			{
				nRow &= PS_VAL_MASK;
				nRow |= pc->_nRowStyle;
			}
			if (pc->_nColStyle&PS_STY_MASK )
			{
				nCol &= PS_VAL_MASK;
				nCol |= pc->_nColStyle;
			}
			memset(szSpace, ' ', sizeof(szSpace) );
			szSpace[sizeof(szSpace)-1] = '\0';
			TxtOutEx( nRow, nCol, szSpace, pc->curFont );
			if ( pc->pWinStruct[i].Ctrl==NULLP ||0==(*(BYTE*)pc->pWinStruct[i].Ctrl))
			{//不带格式
				TxtOutEx( nRow, nCol, pc->pWinStruct[i].szBuf, pc->curFont );
			}
			else
			{//带格式
				if((*(BYTE*)pc->pWinStruct[i].Ctrl)&TC_FRAME )
				{//加外框
					pt.nX = GetColEx( nCol, GetStrPixelLen(pc->pWinStruct[i].szBuf) ) - 1;
					pt.nY = GetTop(0)+GetRowEx( nRow, CCHAR_H(GetFont()), 0 ) - 1;
					pt = DX_PPLine3(pt, 0, GetStrPixelLen(pc->pWinStruct[i].szBuf)+2, 0 );
					pt = DX_PPLine3(pt, 270, CCHAR_H(GetFont())+2, 0 );
					pt = DX_PPLine3(pt, 180, GetStrPixelLen(pc->pWinStruct[i].szBuf)+2, 0 );
					pt = DX_PPLine3(pt, 90, CCHAR_H(GetFont())+2, 0 );
					TxtOutEx( nRow, nCol, pc->pWinStruct[i].szBuf ,pc->curFont);
				}
				if ((*(BYTE*)pc->pWinStruct[i].Ctrl)&TC_XOR)
				{//反显
					nRow = GetRowEx( nRow, CCHAR_H(GetFont()), 0 );
					nCol = GetColEx( nCol, GetStrPixelLen(pc->pWinStruct[i].szBuf) );
					XorTxtOut( nRow, nCol, pc->pWinStruct[i].szBuf, 0 );
				}
				if ((*(BYTE*)pc->pWinStruct[i].Ctrl)&TC_UNDERLINE)
				{//下划线
					TxtOutEx( nRow, nCol, pc->pWinStruct[i].szBuf ,pc->curFont);
					pt.nX = 0;//GetColEx( nCol, GetStrPixelLen(pc->pWinStruct[i].szBuf) );
					pt.nY = GetTop(0)+GetRowEx( nRow+2, CCHAR_H(GetFont()), 0 )-1;
					DX_PPLine3(pt, 0, MLCD_WIDTH/*GetStrPixelLen(pc->pWinStruct[i].szBuf)*/, 0 );
				}
				(*(BYTE*)pc->pWinStruct[i].Ctrl) = 0;//清除格式
			}
			break;
		case CT_STATIC:
			if (pc->pWinStruct[i].szDesc && pc->pWinStruct[i].szDesc[0] != '\0')
			{
				TxtOutEx( pc->pWinStruct[i].Top, pc->pWinStruct[i].Left, pc->pWinStruct[i].szDesc, pc->curFont );
			}
			break;
		case CT_LISTCTRL:
			if (NeedRedraw(i))
			{
				List_StdCfg(&ucc.Lc);
				ucc.Lc.Rc.Top	= GetRowEx(pc->pWinStruct[i].Top, ucc.Lc.Rc.Height, 0);
				ucc.Lc.Rc.Left	= GetColEx(pc->pWinStruct[i].Left, ToPixelLen(pc->pWinStruct[i].Width));
				ucc.Lc.Rc.Width = ToPixelLen(pc->pWinStruct[i].Width);
				ucc.Lc.fOnSelect = pc->pWinStruct[i].fvh;
				List_OnCreate(&ucc.Lc, &uc.List);
				uc.List.pCtrl = pc->pWinStruct[i].Ctrl;
				uc.List.iCfg.curFont = GetFont(); //继承父窗口字体
				List_OnInit( &uc.List );
				List_OnPaint( &uc.List, i == nCurSelInd );
			}
			break;
		case CT_CURVE_CTRL:
#if(MLCD_CURVE)
			if (NeedRedraw(i))
			{
				Curve_StdCfg(&ucc.Cc);
				ucc.Cc.Rc.Top	= GetRowEx(pc->pWinStruct[i].Top, ucc.Ec.Rc.Height, 0);
				ucc.Cc.Rc.Left	= GetColEx(pc->pWinStruct[i].Left,ToPixelLen(pc->pWinStruct[i].Width));
				ucc.Cc.Rc.Width = ToPixelLen(pc->pWinStruct[i].Width);
				ucc.Cc.Rc.Height = (int)pc->pWinStruct[i].nSize;
				ucc.Cc.lXYArray = pc->pWinStruct[i].ct;
				ucc.Cc.UpdateStatus = (FV_V)pc->pWinStruct[i].szDesc;
				ucc.Cc.UpdateData = pc->pWinStruct[i].fvh;
				Curve_OnCreate( &ucc.Cc, &uc.Curve );
				uc.Curve.pCtrl = pc->pWinStruct[i].Ctrl;
				Curve_OnInit( &uc.Curve );
				Curve_OnPaint( &uc.Curve, i == nCurSelInd );
			}
#endif
			break;
		case CT_EDIT:
			if (NeedRedraw(i))
			{
				Edit_StdCfg(&ucc.Ec);
				ucc.Ec.bDigital = (pc->pWinStruct[i].ct&CT_E_DIT)?TRUE:FALSE;
				ucc.Ec.bHex		= (pc->pWinStruct[i].ct&CT_E_HEX)?TRUE:FALSE;
				ucc.Ec.bFixed	= (pc->pWinStruct[i].ct&CT_E_FIX)?TRUE:FALSE;
				if(pc->pWinStruct[i].ct&CT_E_FLT)
				{
					ucc.Ec.bySpFlag = SF_FLOAT;
				}
				if(pc->pWinStruct[i].ct&CT_E_IP)
				{
					ucc.Ec.bySpFlag = SF_IP;
				}
				if(pc->pWinStruct[i].ct&CT_E_DATE)
				{
					ucc.Ec.bySpFlag = SF_DATE;
				}
				if(pc->pWinStruct[i].ct&CT_E_TIME)
				{
					ucc.Ec.bySpFlag = SF_TIME;
				}
				if(pc->pWinStruct[i].ct&CT_E_SEGTIME)
				{
					ucc.Ec.bySpFlag = SF_SEGTIME;
				}
				if(ucc.Ec.bHex)
					ucc.Ec.bDigital = TRUE;
				ucc.Ec.bPassWord= (pc->pWinStruct[i].ct&CT_E_PWD)?TRUE:FALSE;
				ucc.Ec.Rc.Top	= GetRowEx(pc->pWinStruct[i].Top, ucc.Ec.Rc.Height, 0);
				ucc.Ec.Rc.Left	= GetColEx(pc->pWinStruct[i].Left,ToPixelLen(pc->pWinStruct[i].Width));
				ucc.Ec.Rc.Width = ToPixelLen(pc->pWinStruct[i].Width);
				ucc.Ec.pszMsg   = pc->pWinStruct[i].szDesc;
				ucc.Ec.BufSize = pc->pWinStruct[i].nSize;
				ucc.Ec.pszBuf = pc->pWinStruct[i].szBuf;
				Edit_OnCreate( &ucc.Ec, &uc.Edit );
				uc.Edit.iCfg.curFont = GetFont(); //继承父窗口字体
				Edit_OnInit( &uc.Edit );
				Edit_OnPaint( &uc.Edit, i == nCurSelInd );
//				Edit_OnActive( &uc.Edit );
			}
			break;
		case CT_BTN:
		case CT_BTN_OK:
		case CT_BTN_CANCEL:
			if (NeedRedraw(i))
			{
				Button_StdCfg(&ucc.Bc);
				ucc.Bc.Rc.Top = GetRowEx(pc->pWinStruct[i].Top, ucc.Bc.Rc.Height, 0);
				ucc.Bc.Rc.Left = GetColEx(pc->pWinStruct[i].Left,ToPixelLen(pc->pWinStruct[i].Width));
				ucc.Bc.Rc.Width =  ToPixelLen(pc->pWinStruct[i].Width);
				ucc.Bc.pszMsg = pc->pWinStruct[i].szDesc;
				Button_OnCreate(&ucc.Bc,&uc.Btn);
				if (pc->pWinStruct[i].ct&CT_B_NOFR)
				{//无边框
					uc.Btn.iCfg.byLeftLM = 0x00;
					uc.Btn.iCfg.byRightLM = 0x00;
					uc.Btn.iCfg.nTopLH = 0;
					uc.Btn.iCfg.nBottomLH = 0;
				}
				uc.Btn.iCfg.curFont = GetFont(); //继承父窗口字体
				Button_OnInit(&uc.Btn);
				Button_OnPaint(&uc.Btn, i == nCurSelInd);
			}
			break;
		case CT_FIXED_MENU://固定菜单，可进行分页处理
			if ( (pc->pWinStruct[i].Ctrl==NULLP||*(BYTE*)pc->pWinStruct[i].Ctrl)
				 && (pc->pWinStruct[i].szDesc!=NULLP&&pc->pWinStruct[i].szDesc[0]!='\0') )
			{//在描述不为空且控制空或控制可见，增加菜单
				if (i==nStartInd)
				{
					memset(&uc.Menu,0,sizeof(TMenu));
					uc.Menu.Top = pc->pWinStruct[i].Top;
				}
				else
				{
					uc.Menu.Top += 2;
				}
			   	uc.Menu.Left=pc->pWinStruct[i].Left;
				uc.Menu.pszMenu = pc->pWinStruct[i].szDesc;
				uc.Menu.pszStatus = pc->pWinStruct[i].szBuf;
				uc.Menu.fOnMenu = pc->pWinStruct[i].fvh;
				uc.Menu.hUser = (HPARA)pc->pWinStruct[i].nSize;
				AddMenuEx( &uc.Menu, i == nCurSelInd );
			}
			break;
		case CT_MENU://可定制菜单
			if ( (pc->pWinStruct[i].Ctrl==NULLP||*(BYTE*)pc->pWinStruct[i].Ctrl)
				 && (pc->pWinStruct[i].szDesc!=NULLP&&pc->pWinStruct[i].szDesc[0]!='\0') )
			{//在描述不为空且控制空或控制可见，增加菜单
				uc.Menu.Top=pc->pWinStruct[i].Top;
				uc.Menu.Left=pc->pWinStruct[i].Left;
				uc.Menu.pszMenu = pc->pWinStruct[i].szDesc;
				uc.Menu.pszStatus = pc->pWinStruct[i].szBuf;
				uc.Menu.fOnMenu = pc->pWinStruct[i].fvh;
				uc.Menu.hUser = (HPARA)pc->pWinStruct[i].nSize;
				AddMenuEx( &uc.Menu, (i+pc->byCurPage*MENUS_PER_PAGE(pc->_nMenuMax)) == pc->_nCurSelect );
			}
			else
			{
				memset(szSpace, ' ', sizeof(szSpace) );
				szSpace[min(pc->pWinStruct[i].Width, sizeof(szSpace)-1)] = '\0';
				TxtOutEx( pc->pWinStruct[i].Top, pc->pWinStruct[i].Left, szSpace, pc->curFont );
			}
			break;
		case CT_POP_MENU:
			if ( (pc->pWinStruct[i].Ctrl==NULLP||*(BYTE*)pc->pWinStruct[i].Ctrl)
				 && (pc->pWinStruct[i].szDesc!=NULLP&&pc->pWinStruct[i].szDesc[0]!='\0') )
			{//在描述不为空且控制空或控制可见，增加菜单
				if (i==0)
				{
					memset(&uc.Menu,0,sizeof(TMenu));
				}
				else
				{
					uc.Menu.Top += 2;
				}
				uc.Menu.Left= pc->pWinStruct[i].Left;
				uc.Menu.pszMenu = pc->pWinStruct[i].szDesc;
				uc.Menu.pszStatus = pc->pWinStruct[i].szBuf;
				uc.Menu.fOnMenu = pc->pWinStruct[i].fvh;
				uc.Menu.hUser = (HPARA)MDW(0,0, (BYTE)i, (BYTE)pc->pWinStruct[i].nSize );
				AddMenuEx( &uc.Menu, i == nCurSelInd );
			}
			break;
		case CT_PAGE:
			i = pc->byWinStructSize; //跳出外循环
			break;
		}
	}
	pAW->IsDirty = FALSE;
}

void WinOnPaint(void)
{
TDCCfg *p=&pAW->iCfg;

	do{
		bAutoRedraw=FALSE;
		if(p->fOnPaint)
			p->fOnPaint(p->hObj,p->byCurPage);

		DefaultOnPaint(p->hObj,p->byCurPage);
		if(bAutoRedraw)
			ClearWin();
	}while(bAutoRedraw);


#if(MLCD_BAR)
	DrawRowOrColBar();
#endif
#if(PAGE_SHOW_MODE == SM_FK_ALM)
	ShowAlmint();
#else
	ShowPageHint();
#endif

	UpdateWin(&pAD->Rc); //显示窗口
}
//能否选择
BOOL CanSelected( const WIN_STRUCT *pWSSingle )
{
	CHECKPTR(pWSSingle, FALSE);
	if ( 0==(pWSSingle->ct&(CT_CAN_SEL|CT_OPI_SEL)) )
	{//不可选控件
		return FALSE;
	}
	if( IsReadOnly(pWSSingle) )
	{//只读
		return FALSE;
	}
	if ( pWSSingle->ct&CT_CAN_SEL )
	{
		return TRUE;
	}
	else if ( pWSSingle->ct&CT_OPI_SEL )
	{
		if ( (pWSSingle->Ctrl==NULLP)||(*(BYTE*)pWSSingle->Ctrl) )
		{
			return TRUE;
		}
	}
	return FALSE;
}
//获取可选择控件的下标
static int Select2CtrlIndx(int nSel)
{
int i,nIndx=0;
TDCCfg *pc = &pAW->iCfg;

	CHECKPTR(pc->pWinStruct, 0);
	for ( i=0; i<pc->byWinStructSize; ++i )
	{
		if ( CanSelected(&pc->pWinStruct[i]) )
		{
			nIndx++;
		}
		if (nSel==nIndx-1)
		{
			return i;
		}
	}
	return 0;
}
static int CtrlIndx2Select(int nIndx)
{
int i,nSel=-1;
TDCCfg *pc = &pAW->iCfg;

	CHECKPTR(pc->pWinStruct, 0);
	for ( i=0; i<pc->byWinStructSize; ++i )
	{
		if ( CanSelected(&pc->pWinStruct[i]) )
		{
			nSel++;
		}
		if (i==nIndx)
		{
			return nSel;
		}
	}
	return 0;
}
//可定制菜单中的菜单最大数量
void SetMenuMax( int nCnt,int nNumPerPage)
{
TDCCfg *pc = &pAW->iCfg;
	pc->_nMenuMax = nCnt;
	pc->_nMenuMax |= (nNumPerPage<<16);
	if (nCnt>nNumPerPage) 
	{
		SetPageMax( (nCnt+nNumPerPage-1)/nNumPerPage|MASK_PAGE_SHOW ); 
	}
	else
	{
		SetPageMax( 1 );
	}
}

int GetMaxSelectEx(TDCCfg *pc)
{
	CHECKPTR(pc, 0);
	CHECKPTR(pc->pWinStruct, 0);
	if ( (pc->pWinStruct[0].ct&CT_MASK)==CT_MENU )
	{
		return pc->_nMenuMax&0xFFFF;
	}
	return GetMaxSelect(pc->pWinStruct, pc->byWinStructSize);
}
//获取当前结构可选择控件的个数,可定制菜单除外
int GetMaxSelect( const WIN_STRUCT *pWS, int nSize )
{
int i,nIndx = 0;
	CHECKPTR(pWS, 0);
	for ( i=0; i<nSize; ++i )
	{
		if (CanSelected(&pWS[i]) )
		{
			nIndx++;
		}
	}
	return nIndx;
}

int GetCurSelInd( int CtrlsPerPage )
{
	TDCCfg *pc = &pAW->iCfg;
	int nCurSel = pc->_nCurSelect - pc->byCurPage*CtrlsPerPage;
	return Select2CtrlIndx(nCurSel);
}

//
extern BOOL bLocalWriteEnable;//仿真使用
BOOL 		gbHintMenu;
void DefaultOnKey(HPARA hPara,DWORD dwKey, BOOL bRedraw )
{
U_CTRL_CFG ucc;
TDCCfg *pc = &pAW->iCfg;
int nCurInd=0, nMaxSel;
	CHECKPTR0(pc->pWinStruct);
	nMaxSel = GetMaxSelectEx( pc );
	if ((pc->pWinStruct[0].ct&CT_MASK)==CT_MENU)
	{//清除所有菜单可见性
		for( nCurInd=0; nCurInd<MENUS_PER_PAGE(pc->_nMenuMax); ++nCurInd )
		{
			if (pc->pWinStruct[nCurInd].Ctrl==NULLP)
				continue;
			*(BYTE*)pc->pWinStruct[nCurInd].Ctrl = 0;
		}
	}
	switch(dwKey)
	{
	case KEY_UP:
		if (nMaxSel==0)
		{//没有选择控件，直接翻页
			s_byOldPage = pc->byCurPage;
			if (pc->byCurPage==0)
			{
				pc->byCurPage = pc->byPageMax?(pc->byPageMax&~MASK_PAGE_SHOW)-1:0;
			}
			else
			{
				pc->byCurPage = (--pc->byCurPage)%(pc->byPageMax&~MASK_PAGE_SHOW);
			}
			if (pc->byCurPage != s_byOldPage)
			{//翻页清屏
				bRedraw = TRUE;
				s_byOldPage = pc->byCurPage;
			}
			break;
		}
		nOldSelect = pc->_nCurSelect;
//		if ( (pc->pWinStruct[nCurInd].ct&CT_MASK)!=CT_COL_MOVE )
		{//当前为移动线，向上为放大
			StandarSelectKey( dwKey,&pc->_nCurSelect,nMaxSel,(pc->_nLineSpace&MASK_LINE_STEP)>>16 );
		}
		break;
	case KEY_DOWN:
		if (nMaxSel==0)
		{//没有选择控件，直接翻页
			s_byOldPage = pc->byCurPage;
			pc->byCurPage = (++pc->byCurPage)%(pc->byPageMax&~MASK_PAGE_SHOW);
			if (pc->byCurPage != s_byOldPage)
			{//翻页清屏
				bRedraw = TRUE;
				s_byOldPage = pc->byCurPage;
			}
			break;
		}
		nOldSelect = pc->_nCurSelect;
//		if ( (pc->pWinStruct[nCurInd].ct&CT_MASK)!=CT_COL_MOVE )
		{//当前为移动线，向下为缩小
			StandarSelectKey( dwKey,&pc->_nCurSelect,nMaxSel,(pc->_nLineSpace&MASK_LINE_STEP)>>16 );
		}
		break;
	case KEY_LEFT://翻上页
//		if ( (pc->pWinStruct[0].ct&CT_MASK)==CT_MENU || nMaxSel==0 )
		{//可定制菜单或没有选择控件，直接翻页
			s_byOldPage = pc->byCurPage;
			if (pc->byCurPage==0)
			{
				pc->byCurPage = pc->byPageMax?(pc->byPageMax&~MASK_PAGE_SHOW)-1:0;
			}
			else
			{
				pc->byCurPage = (--pc->byCurPage)%(pc->byPageMax&~MASK_PAGE_SHOW);
			}
			if (pc->byCurPage != s_byOldPage)
			{//翻页清屏
				bRedraw = TRUE;
				pc->_nCurSelect = GetStartSelect();
//				s_byOldPage = pc->byCurPage;
			}
			break;
		}
/*
		nOldSelect = pc->_nCurSelect;
		nCurInd = Select2CtrlIndx(pc->_nCurSelect);
		if ( (pc->pWinStruct[nCurInd].ct&CT_MASK)==CT_COL_MOVE )
		{//左右移动
			if( pc->pWinStruct[nCurInd].Ctrl )
			{
				DX_PPLine( *(long*)pc->pWinStruct[nCurInd].Ctrl+HIWORD(pc->pWinStruct[nCurInd].nSize),
					HIWORD(pc->pWinStruct[nCurInd].nSize)+GetTop(0),
					*(long*)pc->pWinStruct[nCurInd].Ctrl+HIWORD(pc->pWinStruct[nCurInd].nSize),
					GetTop(0)+HIWORD(pc->pWinStruct[nCurInd].nSize)+LOWORD(pc->pWinStruct[nCurInd].nSize), 1 );
				*(long*)pc->pWinStruct[nCurInd].Ctrl -= LLBYTE(*(long*)pc->pWinStruct[nCurInd].Width);
				if (*(long*)pc->pWinStruct[nCurInd].Ctrl<0
					||((*(long*)pc->pWinStruct[nCurInd].Ctrl)&VALUE_MASK3)>pc->pWinStruct[nCurInd].Width-pc->pWinStruct[nCurInd].Left )
				{//出界
					*(long*)pc->pWinStruct[nCurInd].Ctrl &= ~VALUE_MASK3;
					*(long*)pc->pWinStruct[nCurInd].Ctrl |= pc->pWinStruct[nCurInd].Width-pc->pWinStruct[nCurInd].Left;
				}
			}
		}
		else
		{
			StandarSelectKey( dwKey,&pc->_nCurSelect,nMaxSel,(pc->_nLineSpace&MASK_LINE_STEP)>>16 );
		}
*/
		break;
	case KEY_RIGHT://翻下页
//		if ( (pc->pWinStruct[0].ct&CT_MASK)==CT_MENU || nMaxSel==0 )
		{//可定制菜单或没有选择控件，直接翻页
			s_byOldPage = pc->byCurPage;
			pc->byCurPage = (++pc->byCurPage)%(pc->byPageMax&~MASK_PAGE_SHOW);
			if (pc->byCurPage != s_byOldPage)
			{//翻页清屏
				bRedraw = TRUE;
				pc->_nCurSelect = GetStartSelect();
//				s_byOldPage = pc->byCurPage;
			}
			break;
		}
/*
		nOldSelect = pc->_nCurSelect;
		nCurInd = Select2CtrlIndx(pc->_nCurSelect);
		if ( (pc->pWinStruct[nCurInd].ct&CT_MASK)==CT_COL_MOVE )
		{//左右移动
			if( pc->pWinStruct[nCurInd].Ctrl )
			{
				DX_PPLine( *(long*)pc->pWinStruct[nCurInd].Ctrl+HIWORD(pc->pWinStruct[nCurInd].nSize),
					HIWORD(pc->pWinStruct[nCurInd].nSize)+GetTop(0),
					*(long*)pc->pWinStruct[nCurInd].Ctrl+HIWORD(pc->pWinStruct[nCurInd].nSize),
					GetTop(0)+HIWORD(pc->pWinStruct[nCurInd].nSize)+LOWORD(pc->pWinStruct[nCurInd].nSize), 1 );
				*(long*)pc->pWinStruct[nCurInd].Ctrl += LLBYTE(*(long*)pc->pWinStruct[nCurInd].Width);
				if (*(long*)pc->pWinStruct[nCurInd].Ctrl<0
					||(*(long*)pc->pWinStruct[nCurInd].Ctrl&VALUE_MASK3)>pc->pWinStruct[nCurInd].Width-pc->pWinStruct[nCurInd].Left )
				{//出界
					*(long*)pc->pWinStruct[nCurInd].Ctrl &= ~VALUE_MASK3;
				}
			}
		}
		else
		{
			StandarSelectKey( dwKey,&pc->_nCurSelect,nMaxSel,(pc->_nLineSpace&MASK_LINE_STEP)>>16 );
		}
*/
		break;
	case KEY_ENT:
		if (nMaxSel==0)
		{//没有可选控件，直接退出
			WinClose();
			return;
		}
		nCurInd = Select2CtrlIndx(pc->_nCurSelect);
		switch( pc->pWinStruct[nCurInd].ct&CT_MASK )
		{
		case CT_LISTCTRL: 
			List_StdCfg(&ucc.Lc);
			ucc.Lc.Rc.Top	= GetRowEx(pc->pWinStruct[nCurInd].Top, ucc.Lc.Rc.Height, 0);
			ucc.Lc.Rc.Left	= GetColEx(pc->pWinStruct[nCurInd].Left, ToPixelLen(pc->pWinStruct[nCurInd].Width));
			ucc.Lc.Rc.Width = ToPixelLen(pc->pWinStruct[nCurInd].Width);
			ucc.Lc.fOnSelect = pc->pWinStruct[nCurInd].fvh;
			List_OnCreate( &ucc.Lc, &g_List );
			g_List.pCtrl = pc->pWinStruct[nCurInd].Ctrl;
			List_OnInit( &g_List );
			List_OnActive( &g_List );
			break;
		case CT_CURVE_CTRL:
#if(MLCD_CURVE)
			if (pc->pWinStruct[nCurInd].fvh!=NULLP)
			{
				pc->pWinStruct[nCurInd].fvh( NULLP );
			}
			Curve_StdCfg(&ucc.Cc);
			ucc.Cc.Rc.Top	= GetRowEx(pc->pWinStruct[nCurInd].Top, ucc.Ec.Rc.Height, 0);
			ucc.Cc.Rc.Left	= GetColEx(pc->pWinStruct[nCurInd].Left,ToPixelLen(pc->pWinStruct[nCurInd].Width));
			ucc.Cc.Rc.Width = ToPixelLen(pc->pWinStruct[nCurInd].Width);
			ucc.Cc.Rc.Height = (int)pc->pWinStruct[nCurInd].nSize;
			ucc.Cc.lXYArray = pc->pWinStruct[nCurInd].ct;
			ucc.Cc.UpdateStatus = (FV_V)pc->pWinStruct[nCurInd].szDesc;
			ucc.Cc.UpdateData = pc->pWinStruct[nCurInd].fvh;
			Curve_OnCreate(&ucc.Cc, &g_Curve);
			g_Curve.pCtrl = pc->pWinStruct[nCurInd].Ctrl;
			Curve_OnInit( &g_Curve );
			Curve_OnActive( &g_Curve );
#endif
			break;
		case CT_EDIT:
			Edit_StdCfg(&ucc.Ec);
			ucc.Ec.bDigital = (pc->pWinStruct[nCurInd].ct&CT_E_DIT)?TRUE:FALSE;
			ucc.Ec.bHex		= (pc->pWinStruct[nCurInd].ct&CT_E_HEX)?TRUE:FALSE;
			ucc.Ec.bFixed	= (pc->pWinStruct[nCurInd].ct&CT_E_FIX)?TRUE:FALSE;
			if(pc->pWinStruct[nCurInd].ct&CT_E_FLT)
			{
				ucc.Ec.bySpFlag = SF_FLOAT;
			}
			if(pc->pWinStruct[nCurInd].ct&CT_E_IP)
			{
				ucc.Ec.bySpFlag = SF_IP;
			}
			if(pc->pWinStruct[nCurInd].ct&CT_E_DATE)
			{
				ucc.Ec.bySpFlag = SF_DATE;
			}
			if(pc->pWinStruct[nCurInd].ct&CT_E_TIME)
			{
				ucc.Ec.bySpFlag = SF_TIME;
			}
			if(pc->pWinStruct[nCurInd].ct&CT_E_SEGTIME)
			{
				ucc.Ec.bySpFlag = SF_SEGTIME;
			}
			if(ucc.Ec.bHex)
				ucc.Ec.bDigital = TRUE;
			ucc.Ec.bPassWord= pc->pWinStruct[nCurInd].ct&CT_E_PWD;
			ucc.Ec.Rc.Top	= GetRowEx(pc->pWinStruct[nCurInd].Top, ucc.Ec.Rc.Height, 0);
			ucc.Ec.Rc.Left	= GetColEx(pc->pWinStruct[nCurInd].Left,ToPixelLen(pc->pWinStruct[nCurInd].Width));
			ucc.Ec.Rc.Width = ToPixelLen(pc->pWinStruct[nCurInd].Width);
			ucc.Ec.BufSize = pc->pWinStruct[nCurInd].nSize;
			ucc.Ec.pszBuf = pc->pWinStruct[nCurInd].szBuf;
			Edit_OnCreate(&ucc.Ec, &g_Edit);
			Edit_OnActive( &g_Edit );
			break;
		case CT_BTN:
			if (pc->pWinStruct[nCurInd].fvh!=NULLP)
			{
				pc->pWinStruct[nCurInd].fvh( (HPARA)pc->pWinStruct[nCurInd].nSize );
			}
			break;
		case CT_BTN_OK:
		case CT_BTN_CANCEL:
			if (pc->pWinStruct[nCurInd].fvh!=NULLP)
			{
				pc->pWinStruct[nCurInd].fvh( (HPARA)pc->pWinStruct[nCurInd].nSize );
			}
			WinClose();
			return;
		case CT_MENU:
		case CT_POP_MENU:
		case CT_FIXED_MENU:
			MenuOnActive();
			return;
		default:
			WinClose();
			return;
		}
		break;
	case KEY_ESC:
/*
		nCurInd = Select2CtrlIndx(pc->_nCurSelect);
		if( (pc->pWinStruct[nCurInd].ct&CT_MASK) == CT_COL_MOVE )
		{//移动线
			nOldSelect = pc->_nCurSelect;
			StandarSelectKey( KEY_DOWN,&pc->_nCurSelect,nMaxSel,(pc->_nLineSpace&MASK_LINE_STEP)>>16 );
		}
		else
*/
		{
			WinClose();
		}
		return;
#if(MOS_MSVC)		
	case KEY_ADD://仿真使用
		bLocalWriteEnable	= TRUE;
		gbHintMenu = TRUE;
		break;
	case KEY_DEC:
		bLocalWriteEnable	= FALSE;
		gbHintMenu = FALSE;
		break;
#endif
	default:
		return;
	}
	if (nOldSelect>=nMaxSel)
	{
		bRedraw = TRUE;
	}
	GetShowStartInd();
	if ( bRedraw )
	{
		ClearWin();
		SetWinDirty();
	}
	WinOnPaint();
}
void DefaultOnCreate(HPARA hPara)
{
TDCCfg *pc = &pAW->iCfg;
int i;
	pc->_nCurSelect = 0;
	nOldSelect = 0;
	s_byOldPage = pc->byCurPage;
	if (pc->pWinStruct==NULLP)
	{
		return;
	}
	SetWinDirty();
	for ( i=0; i<pc->byWinStructSize; ++i )
	{
		if ( pc->pWinStruct[i].ct&CT_DEFAULT )
		{//缺省选择
			pc->_nCurSelect = CtrlIndx2Select(i);
		}
	}
}

void WinOnKey(DWORD dwKey)
{
TDCCfg *p=&pAW->iCfg;

//	if(dwKey==KEY_SELECT)
//	{
//		if(pAW->dwVKey)
//		{//已定义虚拟键
//			dwKey = pAW->dwVKey;
//		}
//	}
	g_dwLastKeyTm = gdwRunCount;
	if(p->fOnKey)
		p->fOnKey(pAW->iCfg.hObj,dwKey);
	else
		DefaultOnKey(pAW->iCfg.hObj,dwKey, FALSE);
}

void WinOnTimeOut(void)
{
TDCCfg *p=&pAW->iCfg;

	//刷新液晶显示
	if(pRI->byUpDateCtrl & UPDATE_LCD)
	{
		pRI->byUpDateCtrl &= ~UPDATE_LCD;
		RedrawAll();//全部显示一次
	}

	if(p->fOnTimeOut)
		p->fOnTimeOut(pAW->iCfg.hObj);

	if (fWinFreshTitle)
	{
		fWinFreshTitle();
	}
}
//获取未按键的时间，单位：毫秒
DWORD GetKeyIdleTm(void)
{
	if (g_dwLastKeyTm==0)
	{
		g_dwLastKeyTm = gdwRunCount;
	}
	return gdwRunCount-g_dwLastKeyTm;
}
//获取当前窗口能否自动关闭
BOOL GetCanAutoClose(void)
{
	return bCanAutoClose;
}
void SetCanAutoClose(BOOL bCanClose)
{
	bCanAutoClose = bCanClose;
}
//关闭除桌面窗口外的所有窗口
void CloseAllWin(void)
{
	while (pAW!=&Win[0])
	{
		WinClose();
	}
}

BOOL WinMoveLeft(int Step)
{
int Old=pAD->VRc.Left;
	if(pAD->VRc.Left>=Step)
		pAD->VRc.Left-=Step;
	else
		pAD->VRc.Left=0;

	if(Old!=pAD->VRc.Left)
	{
		WinOnPaint();
		return TRUE;
	}
	return FALSE;
}

BOOL WinMoveRight(int Step)
{
int Old=pAD->VRc.Left;
int Width=pAD->Rc.Width;
int MaxLeft;
	if(pAW->iCfg.bBarEnable)
	{
	if(pAD->Rc.Height < pAD->VRc.Height)
		Width -= 2;
	}

	MaxLeft = pAD->VRc.Width - Width;

	pAD->VRc.Left+=Step;

	if(pAD->VRc.Left > MaxLeft)
		pAD->VRc.Left = MaxLeft;

	if(Old>=pAD->VRc.Left)
	{
		pAD->VRc.Left=Old;
		return FALSE;
	}

	WinOnPaint();
	return TRUE;
}

BOOL WinMoveUp(int Step)
{
int Old=pAD->VRc.Top;

	if(pAD->VRc.Top==0 && pAD->VRc.Height> pAD->Rc.Height )
	{
		pAD->VRc.Top=pAD->VRc.Height - (pAD->Rc.Height/ pAW->iUnionHeight)* pAW->iUnionHeight;
	}
	else
	{
		Step*=pAW->iUnionHeight;
		if(pAD->VRc.Top>=Step)
			pAD->VRc.Top-=Step;
		else
			pAD->VRc.Top=0;

	}

	if(Old==pAD->VRc.Top)
	{
		return FALSE;
	}
	ClearWin();
	WinOnPaint();
	return TRUE;
}

BOOL WinMoveDown(int Step)
{
int Old=pAD->VRc.Top;
int Height=pAD->Rc.Height;
int MaxTop;

	Step*=pAW->iUnionHeight;

	if(pAW->iCfg.bBarEnable)
	{
	if(pAD->Rc.Width < pAD->VRc.Width)
		Height -= BAR_HEIGHT;
	}
	MaxTop = pAD->VRc.Height - Height;

	pAD->VRc.Top+=Step;
	if(pAD->VRc.Top + CCHAR_H(GetFont())/2 > MaxTop)
		pAD->VRc.Top = MaxTop;

	if(Old>=pAD->VRc.Top)
	{
		pAD->VRc.Top=0;
//.		pAD->VRc.Top=Old;
//.		return FALSE;
	}

	ClearWin();
	WinOnPaint();
	return TRUE;
}

//向上翻页
BOOL WinPageUp(void)
{
int n;
if(pAD->Rc.Width<pAD->VRc.Width)
	n=pAD->Rc.Height-16;
else
	n=pAD->Rc.Height;//-16;

	n/=pAW->iUnionHeight;

	return WinMoveUp(n);
}

//向下翻页
BOOL WinPageDown(void)
{
int n;
if(pAD->Rc.Width<pAD->VRc.Width)
	n=pAD->Rc.Height-BAR_HEIGHT;
else
	n=pAD->Rc.Height;//-16;

	n/=pAW->iUnionHeight;

	return WinMoveDown(n);
}

//向右翻页
BOOL WinPageRight(void)
{
int n;
if(pAD->Rc.Height<pAD->VRc.Height)
	n=pAD->Rc.Width-4;
else
	n=pAD->Rc.Width-2;

	return WinMoveRight(n);
}
//向左翻页
BOOL WinPageLeft(void)
{
int n;
if(pAD->Rc.Height<pAD->VRc.Height)
	n=pAD->Rc.Width-4;
else
	n=pAD->Rc.Width-2;
	return WinMoveLeft(n);
}

//清屏
void ClearWin(void)
{
TDCCfg *p=&pAW->iCfg;
int i;

	DX_ClearRc(&pAD->Rc);

	if(pAD->VRc.Top==0 )
		pAD->VRc.Height = 0;
	if(pAD->VRc.Left==0 )
		pAD->VRc.Width = 0;
	
	if (p->pWinStruct!=NULLP)
	{//清动态文本
		for(i=0; i<p->byWinStructSize; ++i)
		{
			if ( (p->pWinStruct[i].ct&CT_MASK)==CT_TXT && p->pWinStruct[i].szBuf!=NULLP )
			{
				p->pWinStruct[i].szBuf[0] = '\0';
			}
		}
	}
}
void SetTitleEx(int Row,int Col,char *Message, TWin *pWin)
{
char szTime[10];
char szBat[10];
TTime Time;
DWORD dwAI;

	if( pAW != pWinDeskTop && pAW->ibTitle )
		return;
	CHECKPTR0(pWin);
	if (!pWin->ibTitle)
		return;

	ChangeWin(pWin);
	SelectDC(MDC_TITLE);
	SetFont(FONT16);
	DX_ClearRc(&pAD->BRc);
	TxtOut(Row+1,Col,Message, FONT16);

	GetTime(&Time);
#if(MUSER != MAR_STANDARD)
	if( (!IsACSupply()) && (Time.Sec%2==0) )
	{
		DF_sprintf(szTime,"失电!");
	}
	else
#endif
	{
#if(MD_CSG2015)
		if (Time.Sec%2 == 0)
		{
			DF_sprintf(szTime,"%02d %02d",Time.Hour,Time.Min);	
		}
		else
		{
			DF_sprintf(szTime,"%02d:%02d",Time.Hour,Time.Min);
		}
#elif(MD_GB2008)
#if(LCD_SHOW_MODE==LSM_STD)
		DF_sprintf(szTime,"%02d:%02d",Time.Hour,Time.Min);
#else
		DF_sprintf(szTime,"%02d:%02d:%02d",Time.Hour,Time.Min, Time.Sec);
#endif
#endif
	}
//电池显示 ： 获得电池电量状况
// 字符串 ：  1v     1w     1x    1y    1z
//电池状态：  空格   1格    2格   3格   4格
	if(!sys_ReadAI(1,&dwAI))
		dwAI	= BAT_V_LOW-1;
	if (!IsACSupply())//失电，显示电池状态
	{
		if( dwAI < BAT_V_LOW )
			strcpy(szBat,"\1v");
		else if ( dwAI < BAT_V_1 ) 
			strcpy(szBat,"\1w");
		else if ( dwAI < BAT_V_2 ) 
			strcpy(szBat,"\1x");
		else if ( dwAI < BAT_V_3 ) 
			strcpy(szBat,"\1y");
		else
			strcpy(szBat,"\1z");			
	}
	else//电源供电，电池满则显示满格，否则充电状态
	{
		if (dwAI>=BAT_V_3)
		{
			strcpy(szBat,"\1z");
		}
		else
		{
			if( BatteryVol < 4 )
				BatteryVol ++;
			else
			{
				if( dwAI < BAT_V_LOW )
					BatteryVol = 0;
				else if ( dwAI < BAT_V_1 ) 
					BatteryVol = 1;
				else if ( dwAI < BAT_V_2 ) 
					BatteryVol = 2;
				else if ( dwAI < BAT_V_3 ) 
					BatteryVol = 3;
			}
			switch( BatteryVol )
			{
			case 0:	strcpy(szBat,"\1v");	break;
			case 1:	strcpy(szBat,"\1w");	break;
			case 2:	strcpy(szBat,"\1x");	break;
			case 3:	strcpy(szBat,"\1y");	break;
			default:strcpy(szBat,"\1z");	break;
			}
		}
	}

	strcat(szBat,szTime);
	Col = GetColEx(PS_WIN_RIGT,GetStrPixelLen(szBat));
	
	TxtOut(Row+1,Col,szBat, FONT16);

	if(pAW->ipszTitle)
		DX_XorRc(&pAD->Rc,0);
	UpdateWin(&pAD->Rc);
	ResetWin();
	SelectDC(MDC_USER);
}

//显示窗口菜单
void SetTitle(int Row,int Col,char *Message)
{
	if( !pAW->ibTitle )
		return;

	SelectDC(MDC_TITLE);


	DX_ClearRc(&pAD->BRc);
	Col = GetColEx(Col,GetStrPixelLen(Message));
	TxtOut(Row+1,Col,Message, FONT16);

	if(pAW->ipszTitle)
		DX_XorRc(&pAD->Rc,0);

	UpdateWin(&pAD->Rc);

	SelectDC(MDC_USER);
}
//获取当前状态栏显示信息
char* GetStatus(int *rnTop,int *rnLeft)
{
	*rnTop = g_nCurStuTop;
	*rnLeft = g_nCurStuLeft;
	return g_szCurStatusMsg;
}
//显示状态条
void SetStatus(int Row,int Col,char *Message)
{
TDCCfg *p=&pAW->iCfg;
int nTmpRow;
int nTmpCol;
int nPageStep;
int nMsgStep;
FONT_TYPE prvFont;
	if(!pAW->ibStatus )
	{
		return;
	}
	SelectDC(MDC_STATUS);
	prvFont = SetFont(FONT16);
	DX_ClearRc(&pAD->Rc);
	nPageStep = GetStrPixelLen("9/9");
	nMsgStep = GetStrPixelLen(Message);
	nTmpRow = GetRowEx( Row, CCHAR_H(GetFont()), 0 );
	nTmpCol = GetColEx( Col, nMsgStep );
#if(PAGE_SHOW_MODE!=SM_PAGE_NONE)
	if (p->byPageMax&MASK_PAGE_SHOW)
	{//考虑加上页码全局位置
#if(PAGE_SHOW_MODE==SM_PAGE_HINT)
		if ((p->byPageMax&~MASK_PAGE_SHOW)<10 )
		{//一位页码
			if (nMsgStep+nPageStep>MLCD_WIDTH)
			{
				p->byPageMax &= ~MASK_PAGE_SHOW;
			}
			else if(nTmpCol<=nPageStep)
			{
				nTmpCol = GetColEx( Col, GetStrPixelLen(Message)+nPageStep );
			}
		}
		else if ((p->byPageMax&~MASK_PAGE_SHOW)<100 )
		{//两位页码
			nPageStep = GetStrPixelLen("99/99");
			if (nMsgStep+nPageStep>MLCD_WIDTH)
			{
				p->byPageMax &= ~MASK_PAGE_SHOW;
			}
			else if (nTmpCol<=nPageStep)
			{
				Col &= ~PS_STY_MASK;
				nTmpCol = GetColEx( Col|PS_WIN_RIGT, GetStrPixelLen(Message)+nPageStep )-1;
				nTmpCol = max(0,nTmpCol);
			}
		}
		else
		{//三位页码
			nPageStep = GetStrPixelLen("999/999");
			if (nMsgStep+nPageStep>MLCD_WIDTH)
			{
				p->byPageMax &= ~MASK_PAGE_SHOW;
			}
			else if (nTmpCol<=nPageStep)
			{
				Col &= ~PS_STY_MASK;
				nTmpCol = GetColEx( Col|PS_WIN_RIGT, GetStrPixelLen(Message)+nPageStep )-1;
				nTmpCol = max(0,nTmpCol);
			}
		}
#else
		if (nMsgStep+GetStrPixelLen("页")>MLCD_WIDTH)
		{
			p->byPageMax &= ~MASK_PAGE_SHOW;
		}
		else
		{
			nTmpCol = GetColEx( Col, GetStrPixelLen(Message)+GetStrPixelLen("页") );//默认占一个字位置
		}
#endif
	}
#endif//#if(PAGE_SHOW_MODE!=SM_PAGE_NONE)

	TxtOut( nTmpRow, nTmpCol, Message, GetFont() );
	SetFont(prvFont);
	UpdateWin(&pAD->Rc);
	SelectDC(MDC_USER);

#if(PAGE_SHOW_MODE == SM_FK_ALM)
	ShowAlmint();
#else
	ShowPageHint();
#endif
	if(!(Row&PS_CYC_SHOW))
	{//不是循环提示信息，保存当前显示信息
		g_nCurStuTop = Row;
		g_nCurStuLeft = Col;
		memcpy( g_szCurStatusMsg, Message, sizeof(g_szCurStatusMsg) );
		g_szCurStatusMsg[sizeof(g_szCurStatusMsg)-1] = '\0';
	}
}

void ShowAlmint(void)
{
TDCCfg *p=&pAW->iCfg;
char szHint[10];
BYTE byFlag = GetSySlStatus()&0x3f;
char *pSY[] = {"\5k","\5l","\5m","\5q","\5n","\5p","\5o","\5j"};
char *pSL[] = {"\5s","\5t","\5u","\5y","\5v","\5x","\5w","\5r"};

	if(!pAW->ibStatus )
	{
		return;
	}
	strcpy( szHint, pSY[byFlag&0x07]);//电压
	strcat( szHint, pSL[(byFlag>>3)&0x05]);//电流

	SelectDC(MDC_STATUS);
	TxtOutEx( 0, PS_WIN_RIGT, szHint, FONT16 );
	UpdateWin(&pAD->Rc);
	SelectDC(MDC_USER);
}

void ShowPageHint(void)
{
TDCCfg *p=&pAW->iCfg;
char szHint[10];
#if(PAGE_SHOW_MODE==SM_PAGE_NONE)
	return;
#endif//#if(PAGE_SHOW_MODE!=SM_PAGE_NONE)

	if(!pAW->ibStatus )
	{
		return;
	}
#if(MUSER != MAR_BEI_JING)
	if (!(p->byPageMax&MASK_PAGE_SHOW))
	{
		return;
	}
#endif
#if(PAGE_SHOW_MODE==SM_PAGE_HINT)
	if ((p->byPageMax&~MASK_PAGE_SHOW)<10)
	{
		DF_sprintf(szHint, "%d/%d", p->byCurPage+1, (p->byPageMax&~MASK_PAGE_SHOW) );
	}
	else
	{
		DF_sprintf(szHint, "%2d/%2d", p->byCurPage+1, (p->byPageMax&~MASK_PAGE_SHOW) );
	}
#elif(PAGE_SHOW_MODE==SM_ARROW_HINT)
#if(MUSER == MAR_BEI_JING)
	if((p->byPageMax&~MASK_PAGE_SHOW)>1)
	{
		if (p->byCurPage==0)
		{//第一页
			strcat( szHint, "\1b" );
		}
		else if (p->byCurPage+1==(p->byPageMax&~MASK_PAGE_SHOW))
		{//最后一页
			strcat( szHint, "\1a" );
		}
		else
		{//中间页
			strcat( szHint, "\2b" );
		}
	}
#else
	if (p->byCurPage==0)
	{//第一页
		strcpy( szHint, "\1b" );
	}
	else if (p->byCurPage+1==(p->byPageMax&~MASK_PAGE_SHOW))
	{//最后一页
		strcpy( szHint, "\1a" );
	}
	else
	{//中间页
		strcpy( szHint, "\2b" );
	}
#endif
#endif
	SelectDC(MDC_STATUS);
	TxtOutEx( 0, PS_WIN_RIGT, szHint, FONT16 );
	UpdateWin(&pAD->Rc);
	SelectDC(MDC_USER);
}
void DrawWinBorder(void)
{
TDCCfg *p=&pAW->iCfg;
int Bottom;

	if(pAW->ibKeepBackGround)
	{//保留背景图模式
		SelectDC(MDC_WIN);
		DX_ClearRc(&pAD->BRc);
		DC_Border(p,FALSE);
	}
	else
	{
		SelectDC(MDC_WIN);
		ClearWin();
//		ClearScreen(); //清屏
		DC_Border(p,FALSE);
	}

	SelectDC(MDC_USER);

	if(pAW->ibTitle)
	{
		DX_RowLine(pAD->BRc.Top-2, pAD->BRc.Left, pAD->BRc.Width,1,0xFF);
		if(pAW->ipszTitle)
			SetTitle(0,0,pAW->ipszTitle);
		if (fWinFreshTitle)
		{
			fWinFreshTitle();
		}
	}

	if(pAW->ibStatus)
	{
		Bottom=pAD->BRc.Top + pAD->BRc.Height ;
		DX_RowLine(Bottom ,pAD->BRc.Left,pAD->BRc.Width,1,0xFF);
		if(p->pszStatus)
			SetStatus(0,PS_WIN_CENT,p->pszStatus);
	}
	SelectDC(MDC_USER);
}
//区域包含比较
//返回值 0-相等 1-rc1包含rc2 2-rc2包含rc1 3-没有包含关系
int RcCmp( TRc *rc1, TRc *rc2 )
{
	if (memcmp(rc1,rc2,sizeof(TRc))==0)
	{//相等
		return 0;
	}
	if (   rc1->Top <= rc2->Top
		&& rc1->Left<=rc2->Left
		&& rc1->Width>=rc2->Width
		&& rc1->Height>=rc2->Height )
	{//rc1包含rc2
		return 1;
	}
	else if ( rc1->Top >= rc2->Top
		&& rc1->Left>=rc2->Left
		&& rc1->Width<=rc2->Width
		&& rc1->Height<=rc2->Height )
	{
		return 2;
	}
	return 3;
}
void RedrawAll(void)
{
int i;
TWin *pSon;
TWin *pStartWin = pAW;
TRc rcWindow = {0,0, MLCD_HEIGHT, MLCD_WIDTH};
	//从当前窗口前溯，找到窗口大于桌面的窗口为开始刷新窗口
	if (pWinDeskTop)
	{
		rcWindow = pWinDeskTop->DeskUsrDC.BRc;
	}
	while ( pStartWin!=NULLP)
	{
		if( RcCmp( &pStartWin->iCfg.Rc, &rcWindow )<=1 )
		{
			break;
		}
		pStartWin = (TWin*)pStartWin->hFather;
		if (pStartWin==NULLP)
		{
			pStartWin = &Win[0];
			break;
		}
	}
	pAW=pStartWin;
	while(pAW!=NULLP)
	{
		SetWinDirty();
		pSon=(TWin*)pAW->hSon;
		if(NULLP==pSon)
		{
			pAW->iCfg.fOnActive(pAW);
			break;
		}
		if(pSon->ibKeepBackGround)//需要保留背景图
			pAW->iCfg.fOnActive(pAW);
		if ( pAW->hSon == NULLP)
			break;
		pAW=(TWin*)pAW->hSon;
	}
	for(i=0;i<MAX_WINNUM;i++)
	{//保证pop窗口在最上层
		if(Win[i].bOpen&&Win[i].WinID==WIN_ID_POP
			&&Win[i].iCfg.fOnActive)
		{
			Win[i].iCfg.fOnActive(&Win[i]);
			break;
		}
	}

}
void SetWinDirty(void)
{
	pAW->IsDirty = TRUE;
}
void UpdateScreen(void)
{
TRc Rc;
	Rc.Top = Rc.Left =0;
	Rc.Height = MLCD_HEIGHT;
	Rc.Width = MLCD_WIDTH;
	DX_UpdateWin(&Rc);
}

void UpdateWin(TRc *pRc)
{
	if(!bUpdateEnable)
		return;

	DX_UpdateWin(pRc);
}

void CheckWinCfg(TRc *pCRc)
{
	if(pCRc->Height >MLCD_HEIGHT)
		pCRc->Height= MLCD_HEIGHT;

	if(pCRc->Width>MLCD_WIDTH)
		pCRc->Width= MLCD_WIDTH;

	if(pCRc->Top>0)
	{
	//自动调整Top
		if(pCRc->Top + pCRc->Height >MLCD_HEIGHT)
		{
			pCRc->Top =MLCD_HEIGHT - pCRc->Height;
			if(pCRc->Top <0)
				pCRc->Top =0;
		}

	//自动调整Height
		if(pCRc->Top + pCRc->Height >MLCD_HEIGHT)
		{
			pCRc->Height= MLCD_HEIGHT-pCRc->Top;
		}
	}
	else
	{
		pCRc->Top = (MLCD_HEIGHT-pCRc->Height)/2;
	}

	if(pCRc->Left>0)
	{
	//自动调整Left
		if(pCRc->Left + pCRc->Width >MLCD_WIDTH)
		{
			pCRc->Left =MLCD_WIDTH - pCRc->Width;
			if(pCRc->Left <0)
				pCRc->Left =0;
		}

	//自动调整Width
		if(pCRc->Left + pCRc->Width >MLCD_WIDTH)
		{
			pCRc->Width = MLCD_WIDTH - pCRc->Left;
		}
	}
	else
	{
		pCRc->Left =(MLCD_WIDTH - pCRc->Width)/2;
	}
}
void ConvertDC(void)
{
int Top;
int Height;
BYTE byBord;

TDCCfg *pc=&pAW->iCfg;
TRc *pCRc=&pc->Rc;

TRc *pWB=&pAW->WinDC.BRc;
TRc *pWR=&pAW->WinDC.Rc;

TRc *pTB=&pAW->TiTleDC.BRc;
TRc *pTR=&pAW->TiTleDC.Rc;

TRc *pUB=&pAW->UserDC.BRc;
TRc *pUR=&pAW->UserDC.Rc;

TRc *pSB=&pAW->StatusDC.BRc;
TRc *pSR=&pAW->StatusDC.Rc;

TRc *pDB=&pAW->DeskUsrDC.BRc;
TRc *pDR=&pAW->DeskUsrDC.Rc;

	CheckWinCfg(pCRc);

//自动隐藏状态栏
	if(pCRc->Height<48)
	{
		pAW->ibTitle = FALSE;
		pAW->ibStatus = FALSE;
		pc->bBarEnable = FALSE;
	}
	else
	if(pCRc->Height<32)
	{
		pAW->ibStatus = FALSE;
		pc->bBarEnable = FALSE;
	}

	//计算窗口区
	pWR->Top    = pWB->Top    = pCRc->Top;
	pWR->Left   = pWB->Left   = pCRc->Left;
	pWR->Height = pWB->Height = pCRc->Height;
	pWR->Width  = pWB->Width  = pCRc->Width;

	byBord = GetBitNum(GetBitMask(pc->byLeftLM,TRUE ),TRUE);
	if(byBord)
	{
		pWR->Left += byBord;
		pWR->Width -= byBord;
	}
	byBord = GetBitNum(GetBitMask(pc->byRightLM,TRUE),TRUE);
	if(byBord)
	{
		pWR->Width -= byBord;
	}

	if(pc->nTopLH)
	{
		pWR->Top    += pc->nTopLH;
		pWR->Height -= pc->nTopLH;
	}

	pWR->Height -= pc->nBottomLH;


//计算TiTle
	if(pAW->ibTitle)
	{
		pTR->Left   = pTB->Left   = pWR->Left;
		pTR->Width  = pTB->Width  = pWR->Width ;

		pTB->Top	  = pWR->Top;
		pTR->Top    = pTB->Top +1;

		pTB->Height = MH_TITLE;
		pTR->Height = pTB->Height -2;
	}

//计算User
	if(pAW->ibTitle)
	{
		Top=pWR->Top + MH_TITLE + 2;
		Height = pWR->Height - MH_TITLE - 2;
	}
	else
	{
		Top=pWR->Top;
		Height = pWR->Height;
	}

	if(pAW->ibStatus)
		Height -= (MH_STATUS+1);

	pUB->Left	= pUR->Left	  = pWR->Left ;
	pUR->Width  = pUB->Width  = pWR->Width ;

	pUB->Top	= Top;		pUR->Top	= Top;//+1;
	pUB->Height = Height;	pUR->Height = Height-1;//-2;

//计算status
	if(pAW->ibStatus)
	{
		pSR->Left   = pSB->Left   = pWR->Left;
		pSR->Width  = pSB->Width  = pWR->Width ;

		pSB->Top	= pWR->Top + pWR->Height - MH_STATUS;
		pSR->Top    = pSB->Top+1;
		pSB->Height = MH_STATUS;	pSR->Height = pSB->Height -1;
	}
	memcpy( pDB, pUB, sizeof(TRc) );
	memcpy( pDR, pUR, sizeof(TRc) );
}

void ShowTitleAlm(HPARA hNULL,BYTE byLeft,char *buf)
{
	if(!pAW->ibTitle )
		return;

	SelectDC(MDC_TITLE);
	TxtOut(1,byLeft,buf, GetFont());	
	UpdateWin(&pAD->Rc);
	SelectDC(MDC_USER);
}

TWin *DC_WinCreate(TDCCfg *pc)
{
TWin *pWin;
TRc DxRc;

	if(ToDxRc(&pc->Rc,&DxRc)!=TRUE)
		return NULLP;

	pWin=WinOpen();
	if(NULLP==pWin)
		return NULLP;

	//继承父窗口
	memcpy(pWin,pAW,sizeof(TWin));
	pWin->hFather = pAW;
	pWin->hSon=NULLP;

	pWin->ibKeepBackGround = TRUE;//FALSE;
	//派生
	memcpy(&pWin->iCfg,pc,sizeof(TDCCfg) );

	//转换为物理坐标
	memcpy(&pWin->iCfg.Rc,&DxRc,sizeof(TRc));

	//重算UserDC

	CreateDC(pc);
	memcpy(&pWin->UserDC,pAD,sizeof(TDC));
	DeleteDC();
	
	pWin->IsDCWin = TRUE;
	return pWin;
}

void DC_WinOnActive(HPARA hWin)
{
TWin *pWin=(TWin *)hWin;
TDCCfg *pc=&pWin->iCfg;
	pAW=pWin;

	if (NULLP==pAW->iCfg.fOnActive)
	{
		pAW->iCfg.fOnActive = DC_WinOnActive;
		DefaultOnCreate(pAW->iCfg.hObj);
		if (pAW->iCfg.fOnCreate)
			pAW->iCfg.fOnCreate(pAW->iCfg.hObj);
	}

	if(pc->fOnInit)
		pc->fOnInit(pc->hObj);

	SelectDC(MDC_USER);
	DC_Border(pc,FALSE);

	WinOnPaint();

	if(pAW->iCfg.pszStatus)
	{
		SetStatus(0,PS_WIN_CENT,pAW->iCfg.pszStatus);
	}
	if(NULLP==pAW->hSon)
	{
		bUpdateEnable=TRUE;
		UpdateScreen();
	}
}

void StdTimeOut(HPARA hPara)
{
	WinOnPaint();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetScreenInfo
//	函数功能 : 设置页面信息
//	处理过程 :
//	备    注 :
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : int UnionHeight, 单元信息的高度
///////////////////////////////////////////////////////////////
void SetScreenInfo(int UnionNum)
{
	pAD->VRc.Height = pAW->iUnionHeight * UnionNum;
//	pAD->VRc.Top = pAW->iUnionHeight * StartUnion;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetStartUnion
//	函数功能 : 获取当前页面第一个信息体的序号
//	处理过程 :
//	备    注 :
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : DWORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
DWORD GetStartUnion(void)
{
	if(pAW->iUnionHeight==0)
		return 0;
	if(((pAD->VRc.Top % pAW->iUnionHeight)+4) > pAW->iUnionHeight)
		return pAD->VRc.Top / pAW->iUnionHeight + 1;
	else
		return pAD->VRc.Top / pAW->iUnionHeight;
}
