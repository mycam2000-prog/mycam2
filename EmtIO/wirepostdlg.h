#ifndef __CWIREPOSTDLG__
#define __CWIREPOSTDLG__
// WirePostDlg.h : header file
//
#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CWirePostDlg dialog
class EMTIO_EXPORT CWirePostDlg : public CDialogEx
{
// Construction
public:
	CWirePostDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWirePostDlg)
	enum { IDD = IDD_WIRE_POST };
	BOOL	m_bIsSave;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWirePostDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWirePostDlg)
	virtual void OnOK();
//	afx_msg void OnSelchangeComboHeader();
	afx_msg void OnDestroy();
	//}}AFX_MSG
public:
	virtual BOOL OnInitDialog();
//	double GetMinAngle(){return m_dMoldHgt;}
//	double GetMaxAngle(){return m_dPgmHgt;}
//	BOOL IsInsertCompansationCode(){return (m_bChkCompansation == 1) ? TRUE : FALSE;}
	DECLARE_MESSAGE_MAP()
	BOOL m_bDBLoad;
};

/////////////////////////////////////////////////////////////////////////////
// CWireHeadDlg dialog

class EMTIO_EXPORT CWireHeadDlg : public CDialogEx
{
// Construction
public:
	CWireHeadDlg(CWnd* pParent, int nNo, CStringArray * pArr);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWireHeadDlg)
	enum { IDD = IDD_WIREHEADER };
	CString	m_sHead1;
	CString	m_sHead2;
	CString	m_sHead3;
	CString	m_sHead4;
	CString	m_sHead5;
	BOOL	m_bSave;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWireHeadDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWireHeadDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	int m_nNo;
	CStringArray * m_pArr;
	DECLARE_MESSAGE_MAP()
};
#endif __CWIREPOSTDLG__
