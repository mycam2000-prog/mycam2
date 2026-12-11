#if !defined(AFX_LOGEDIT_H__58BD76F7_9DAE_11D3_B304_00001CD3E917__INCLUDED_)
#define AFX_LOGEDIT_H__58BD76F7_9DAE_11D3_B304_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LogEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLogListBox window

typedef struct _LISTBOX_COLOR_
{
	CString strText;
	COLORREF fgColor;
	COLORREF bgColor;
	_LISTBOX_COLOR_()
	{
		strText.Empty();
		fgColor = RGB(0, 0, 0);
		bgColor = RGB(255, 255, 255);
	}
}LISTBOX_COLOR, *PLISTBOX_COLOR;


#include "..\Interface\VC\messagedef.h"

class CLogListBox : public CListBox
{
// Construction
public:
	CLogListBox();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLogListBox)
	protected:
//	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	void AddLog(LPCTSTR lpszLine);
	void AddLine(LPCTSTR lpszLine,BOOL rt = TRUE);
	void AddLine(int no);
	void AppendString(LPCSTR lpszText, COLORREF fgColor, COLORREF bgColor);
	virtual ~CLogListBox();

	// Generated message map functions
public:
	afx_msg void OnMessageLogCommand(WPARAM wParam, LPARAM lParam);
protected:
	//{{AFX_MSG(CLogListBox)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg void OnDestroy();
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOGEDIT_H__58BD76F7_9DAE_11D3_B304_00001CD3E917__INCLUDED_)
