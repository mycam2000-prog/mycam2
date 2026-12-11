#if !defined(AFX_CONDITIONDLG_H__844B9C75_9C9B_446F_9838_56285C945147__INCLUDED_)
#define AFX_CONDITIONDLG_H__844B9C75_9C9B_446F_9838_56285C945147__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ConditionDlg.h : header file
//
#include "..\mydraw\cl_group.h"
#include "colorbtn.h"
#include "resource.h"
#include "LangManager.h"
#define NO_MAX_COL 4  //button count
#define NO_MAX_STR 10  //button count

/////////////////////////////////////////////////////////////////////////////
// CConditionDlg dialog

class CConditionDlg : public CDialog
{
// Construction
public:
	CConditionDlg(CWnd* pParent,CCl_Group * pGrp,int mode);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CConditionDlg)
	enum { IDD = IDD_CONDITION_DLG };
	int		m_nMode;
/*	CString	m_s1;
	CString	m_s10;
	CString	m_s2;
	CString	m_s3;
	CString	m_s4;
	CString	m_s5;
	CString	m_s6;
	CString	m_s7;
	CString	m_s8;
	CString	m_s9;
*/
	//}}AFX_DATA
	CString m_str[10];
	int m_no,m_noCol;
	CCl_Group * m_pGrp;
	CColorButton m_ArrColor[NO_MAX_COL];
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CConditionDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CConditionDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnConEle();
	afx_msg void OnConOff();
	afx_msg void OnConTap();
	afx_msg void OnConFeed();
	afx_msg void OnConBreak();
	//}}AFX_MSG
	void OnChangeColor(UINT nID);
	DECLARE_MESSAGE_MAP()
public:
	double m_dZ5;
	double m_dZ2;
	double m_dZ1;
	double m_dHt;
	double m_dLand;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnClickedSamAng();
	afx_msg void OnDestroy();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONDITIONDLG_H__844B9C75_9C9B_446F_9838_56285C945147__INCLUDED_)
