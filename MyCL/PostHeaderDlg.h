#if !defined(AFX_POSTHEADERDLG_H__8C318D96_03EA_48E9_9C9C_A42AE72D68A1__INCLUDED_)
#define AFX_POSTHEADERDLG_H__8C318D96_03EA_48E9_9C9C_A42AE72D68A1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PostHeaderDlg.h : header file
//
#include "resource.h"
#include "LangManager.h"

/////////////////////////////////////////////////////////////////////////////
// CPostHeaderDlg dialog

class CPostHeaderDlg : public CDialogEx
{
// Construction
public:
	CPostHeaderDlg(int nNo, CStringArray * pArr, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPostHeaderDlg)
	enum { IDD = IDD_WIREHEADER };
	BOOL	m_bSave;
	CString	m_sHead1;
	CString	m_sHead2;
	CString	m_sHead3;
	CString	m_sHead4;
	CString	m_sHead5;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPostHeaderDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPostHeaderDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	afx_msg void OnDestroy();
	int m_nNo;
	CStringArray * m_pArr;
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POSTHEADERDLG_H__8C318D96_03EA_48E9_9C9C_A42AE72D68A1__INCLUDED_)
