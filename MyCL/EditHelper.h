#pragma once
// EditHelper.h : header file
//
/////////////////////////////////////////////////////////////////////////////

#define		WM_APP_ED_EDIT_FINISHED			( WM_APP + 04101 )		

/////////////////////////////////////////////////////////////////////////////
// CEditHelper window

class CEditHelper : public CEdit
{
// Construction
public:
	CEditHelper();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEditHelper)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEditHelper();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEditHelper)
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
