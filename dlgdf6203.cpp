// DLGDF6203.cpp : implementation file
//

#include "stdafx.h"
#include "VerManage.h"
#include "DLGDF6203.h"
#include "include/user.h"
#include "Develop/include/Flats.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#pragma comment(lib,"./Libs/DelpBaseLib") 

/////////////////////////////////////////////////////////////////////////////
// CDLGDF6203 dialog

extern "C" WORD gwModuleType;
extern CDC *pLcdDC;//记录LCD所处的CWnd
extern RECT LcdRect; //记录LCD所处的位置

extern "C" 
{
	void LcdBsp_Init(void);
	void VC_Entry(void);
	void Lcd_RedrawAll(void);
}

BOOL VLinux_Init(void);
void VLinux_Exit(void);
void Window_OnKey(DWORD dwKey);
void FreeTasksRC(void);

CDLGDF6203::CDLGDF6203(CWnd* pParent /*=NULL*/)
	: CDialog(CDLGDF6203::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDLGDF6203)
	m_nRdoGprs = 0;
	//}}AFX_DATA_INIT
	DrawCnt = 0;
}

void CDLGDF6203::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDLGDF6203)
	DDX_Control(pDX, IDC_LCD, m_LCD);
	DDX_Radio(pDX, IDC_RDO_GPRS, m_nRdoGprs);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDLGDF6203, CDialog)
	//{{AFX_MSG_MAP(CDLGDF6203)
	ON_BN_CLICKED(IDC_ADD, OnAdd)
	ON_BN_CLICKED(IDC_DEC, OnDec)
	ON_BN_CLICKED(IDC_DOWN, OnDown)
	ON_BN_CLICKED(IDC_ENT, OnEnt)
	ON_BN_CLICKED(IDC_ESC, OnEsc)
	ON_BN_CLICKED(IDC_FUNC, OnFunc)
	ON_BN_CLICKED(IDC_LEFT, OnLeft)
	ON_BN_CLICKED(IDC_RIGHT, OnRight)
	ON_BN_CLICKED(IDC_SELC, OnSelc)
	ON_BN_CLICKED(IDC_UP, OnUp)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_RDO_GPRS, OnRdoGprs)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_RDO_NET, OnRdoNet)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDLGDF6203 message handlers

void CDLGDF6203::OnAdd() 
{
	Window_OnKey(KEY_ADD);		
}

void CDLGDF6203::OnDec() 
{
	Window_OnKey(KEY_DEC);		
}

void CDLGDF6203::OnDown() 
{
	Window_OnKey(KEY_DOWN);		
}

void CDLGDF6203::OnEnt() 
{
	Window_OnKey(KEY_ENT);	
}

void CDLGDF6203::OnEsc() 
{
	Window_OnKey(KEY_ESC);		
}

void CDLGDF6203::OnFunc() 
{
//	Window_OnKey(KEY_FUNCTION);		
}

void CDLGDF6203::OnLeft() 
{
	Window_OnKey(KEY_LEFT);		
}

void CDLGDF6203::OnRight() 
{
	Window_OnKey(KEY_RIGHT);		
}

void CDLGDF6203::OnSelc() 
{
//.	Window_OnKey(KEY_SELECT);		
}

void CDLGDF6203::OnUp() 
{
	Window_OnKey(KEY_UP);		
}
//GPRS模式
void CDLGDF6203::OnRdoGprs() 
{
//	gwModuleType =(MT_GPRS<<8) | MODULE_MC52;
}
//网络模式，为方便调试采用客户端模式
void CDLGDF6203::OnRdoNet() 
{
//	gwModuleType = MT_NET<<8;
}

void CDLGDF6203::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	DrawCnt=1;
	// Do not call CDialog::OnPaint() for painting messages
}

void CDLGDF6203::OnDestroy() 
{
	CDialog::OnDestroy();
	// TODO: Add your message handler code here
	FreeTasksRC();
	VLinux_Exit();
}

BOOL CDLGDF6203::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
#if(!MOS_MSVC)
	MessageBox("请使用MOS_MSVC编译","无法仿真");
	return FALSE;
#endif

	pLcdDC=m_LCD.GetDC(); 
	m_LCD.GetClientRect(&LcdRect);
	LcdBsp_Init();

	SetTimer(0, 10, NULLP );
	if( !VLinux_Init() )
	{
		MessageBox( "VLinux_Init 初始化失败!" );
		return TRUE;
	}
	VC_Entry();
	Lcd_RedrawAll();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
void CDLGDF6203::OnTimer(UINT nIDEvent) 
{
	CDialog::OnTimer(nIDEvent);
	if(DrawCnt)
	{
		DrawCnt--;
		Lcd_RedrawAll();
	}
}
BOOL CDLGDF6203::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->message== WM_KEYDOWN )
	{
		switch(pMsg->wParam)
		{
		case VK_INSERT://
			Window_OnKey(KEY_LEFT);		
			break;
		case VK_HOME:
			Window_OnKey(KEY_UP);		
			break;
		case VK_PRIOR:
			Window_OnKey(KEY_RIGHT);		
			break;
		case VK_NEXT:
			Window_OnKey(KEY_ENT);		
			break;
		case VK_DELETE:
			Window_OnKey(KEY_ESC);		
			break;
		case VK_END:
			Window_OnKey(KEY_DOWN);		
			break;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

