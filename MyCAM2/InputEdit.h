#if !defined(AFX_INPUTEDIT_H__58BD76F6_9DAE_11D3_B304_00001CD3E917__INCLUDED_)
#define AFX_INPUTEDIT_H__58BD76F6_9DAE_11D3_B304_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// InputEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInputEdit window

class CLogListBox;

class CInputEdit : public CEdit
{
public:
protected:
	enum Mode { commandMode, queryMode };
	Mode m_mode;
	void SetMode(Mode mode) { m_mode = mode; }


	CString m_line;
//	CStringArray m_history;
	CString m_commandPrompt;
	CString m_queryPrompt;
	CStatic m_prompt;
	BOOL m_bIsComposition; // TODO : Declare in header

	int m_nCurrentLine;
	HWND m_hwndNotify;
	HWND m_hwndView;
	CLogListBox* m_pLog;

	//=======================
// Construction
public:
	CInputEdit();
  virtual BOOL PreTranslateMessage(MSG* pMsg);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInputEdit)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CInputEdit();

	Mode GetMode() const { return m_mode; }
	void SetNotifyWindow(HWND hwnd) { m_hwndNotify = hwnd; }
	void SetViewWindow(HWND hwnd) { m_hwndView = hwnd; }
	void SetLogWindow(CLogListBox* pLog) { m_pLog = pLog; }
	void StartCommandMode();
	void StartQueryMode(LPCTSTR lpszPrompt);
	void StartQueryMode(int no);
//	void SetHanMode(HWND hWnd);
//	void SetEngMode(HWND hWnd);
	// Generated message map functions
protected:
	//{{AFX_MSG(CInputEdit)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnMessageKeyDown(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMessageInputCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INPUTEDIT_H__58BD76F6_9DAE_11D3_B304_00001CD3E917__INCLUDED_)
