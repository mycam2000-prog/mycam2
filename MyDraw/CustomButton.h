#if !defined(AFX_CUSTOMBUTTON_H__64595484_9C9A_4CA5_88FD_3797DC1A00F3__INCLUDED_)
#define AFX_CUSTOMBUTTON_H__64595484_9C9A_4CA5_88FD_3797DC1A00F3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CustomButton.h : header file
//

#include "CustButton.h"

/////////////////////////////////////////////////////////////////////////////
// CCustomButton window

class CCustomButton : public CWnd
{
// Construction
public:
	CCustomButton();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCustomButton)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CCustomButton();

	// Generated message map functions
protected:
	HMODULE m_hModule;
	//{{AFX_MSG(CCustomButton)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CUSTOMBUTTON_H__64595484_9C9A_4CA5_88FD_3797DC1A00F3__INCLUDED_)
