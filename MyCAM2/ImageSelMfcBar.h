#if !defined(AFX_IMAGESELBAR_H__9CC79BD6_8ABD_11D3_B2F4_00001CD3E917__INCLUDED_)
#define AFX_IMAGESELBAR_H__9CC79BD6_8ABD_11D3_B2F4_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ImageSelBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CImageSelBar

class CImageSelBar : public CMFCToolBar
{
// Construction
public:
	CImageSelBar();
	BOOL Create(CFrameWnd* pParentFrame, UINT nID, UINT nToolBarID);
	virtual ~CImageSelBar();

// Attributes
public:
	void SetColumns(UINT nColumns);
	UINT GetColumns() { return m_nColumns; };
	void Hide();

protected:
	UINT m_nColumns;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CImageSelBar)
	//}}AFX_VIRTUAL

// Implementation
public:
	CWnd* m_wndTarget;

	// Generated message map functions
protected:
	//{{AFX_MSG(CImageSelBar)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_IMAGESELBAR_H__9CC79BD6_8ABD_11D3_B2F4_00001CD3E917__INCLUDED_)
