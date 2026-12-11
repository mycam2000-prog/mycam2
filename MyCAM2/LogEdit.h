#if !defined(AFX_LOGEDIT_H__58BD76F7_9DAE_11D3_B304_00001CD3E917__INCLUDED_)
#define AFX_LOGEDIT_H__58BD76F7_9DAE_11D3_B304_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LogEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLogEdit window
#include "..\EmtIO\Createdraw.h"

class CLogEdit : public CEdit
{
// Construction
public:
	CLogEdit();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLogEdit)
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	void AddLine(LPCTSTR lpszLine);
	void AddLine(int no);
	virtual ~CLogEdit();

	// Generated message map functions
public:
	afx_msg void OnMessageLogCommand(WPARAM wParam, LPARAM lParam);
protected:
	//{{AFX_MSG(CLogEdit)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOGEDIT_H__58BD76F7_9DAE_11D3_B304_00001CD3E917__INCLUDED_)
