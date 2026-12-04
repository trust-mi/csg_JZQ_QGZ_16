// VerManage.h : main header file for the VerManage application
//

#if !defined(AFX__H__84BB6D70_057F_415D_B31E_B85D2F070405__INCLUDED_)
#define AFX__H__84BB6D70_057F_415D_B31E_B85D2F070405__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CDF6200App:
// See VerManage.cpp for the implementation of this class
//

class CDF6200App : public CWinApp
{
public:
	CDF6200App();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDF6200App)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CDF6200App)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX__H__84BB6D70_057F_415D_B31E_B85D2F070405__INCLUDED_)
