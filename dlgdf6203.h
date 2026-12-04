#if !defined(AFX_DLGDF6203_H__85F40A8E_5523_401B_840D_20F875F2DE9B__INCLUDED_)
#define AFX_DLGDF6203_H__85F40A8E_5523_401B_840D_20F875F2DE9B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DLGDF6203.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDLGDF6203 dialog

class CDLGDF6203 : public CDialog
{
// Construction
public:
	CDLGDF6203(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDLGDF6203)
	enum { IDD = IDD_DF6203 };
	CEdit	m_LCD;
	int		m_nRdoGprs;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDLGDF6203)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:

	// Generated message map functions
	//{{AFX_MSG(CDLGDF6203)
	afx_msg void OnAdd();
	afx_msg void OnDec();
	afx_msg void OnDown();
	afx_msg void OnEnt();
	afx_msg void OnEsc();
	afx_msg void OnFunc();
	afx_msg void OnLeft();
	afx_msg void OnRight();
	afx_msg void OnSelc();
	afx_msg void OnUp();
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	virtual BOOL OnInitDialog();
	afx_msg void OnRdoGprs();
	afx_msg void OnRdoNet();
	//}}AFX_MSG
private:
	DWORD DrawCnt;
	afx_msg void OnTimer(UINT nIDEvent);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGDF6203_H__85F40A8E_5523_401B_840D_20F875F2DE9B__INCLUDED_)
