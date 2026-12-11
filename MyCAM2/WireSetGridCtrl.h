#if !defined(AFX_WIRESETGRIDCTRL_H__71EAF021_D05B_11D3_B9DC_DDBF4FD9BA77__INCLUDED_)
#define AFX_WIRESETGRIDCTRL_H__71EAF021_D05B_11D3_B9DC_DDBF4FD9BA77__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WireSetGridCtrl.h : header file
//
#include "../GridCtrl_src/GridCtrl.h"

/////////////////////////////////////////////////////////////////////////////
// CWireSetGridCtrl window

class CWireSetGridCtrl : public CGridCtrl
{
// Construction
public:
	CWireSetGridCtrl();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWireSetGridCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CWireSetGridCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CWireSetGridCtrl)
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIRESETGRIDCTRL_H__71EAF021_D05B_11D3_B9DC_DDBF4FD9BA77__INCLUDED_)
