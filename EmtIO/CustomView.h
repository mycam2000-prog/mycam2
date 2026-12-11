#if !defined(AFX_CUSTOMVIEW_H__23CA1456_1BD8_4E2C_A1E0_5E03329AC39E__INCLUDED_)
#define AFX_CUSTOMVIEW_H__23CA1456_1BD8_4E2C_A1E0_5E03329AC39E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CustomView.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCustomView view

class CCustomView : public CView
{
protected:
	CCustomView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CCustomView)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCustomView)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	virtual void DoDataExchange(CDataExchange* pDX);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CCustomView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CCustomView)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CUSTOMVIEW_H__23CA1456_1BD8_4E2C_A1E0_5E03329AC39E__INCLUDED_)
