#if !defined(AFX_MYPRINTSET_H__F551E2AF_65F1_4DC4_A653_A9890F536F2F__INCLUDED_)
#define AFX_MYPRINTSET_H__F551E2AF_65F1_4DC4_A653_A9890F536F2F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyPrintSet.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMyPrintSet dialog
class CMyPrintSetDlg : public CDialogEx
{
// Construction
public:
	CMyPrintSetDlg(UINT * pColorNo,CPrintInfo * pInfo,LPDEVMODE * pdevmode,CWnd* pParent = NULL);   // standard constructor
public:
	UINT * m_pColorNo;
	CPrintInfo * m_pInfor;
	LPDEVMODE m_pdevmode;
	CComboBox m_NameList;
	int m_nIDCmp;
// Dialog Data
	//{{AFX_DATA(CMyPrintSet)
	enum { IDD = IDD_PRINTDLG };
	int m_nGroupInfo;
	BOOL	m_bCmt;
	int		m_iOrient;
	int		m_iEntity;
	BOOL	m_bCutLng;
	int		m_iColor;
	double	m_dPrtScale;
	BOOL	m_bPrtArrow;
	BOOL	m_bRapidDraw;
	BOOL	m_bRapirNumber;
	BOOL	m_bStart;
	int		m_iArea;
	CString	m_strlessRad;
	CString	m_strComInfo[4];
	BOOL	m_bDiaNo;
	BOOL m_bNextPage;
	BOOL m_InfoArr[11];
	BOOL m_bOutLine;
	//}}AFX_DATA

	int m_nDirection;
	CString m_strPrinterName;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMyPrintSet)
	protected:
//	CCompanyList * m_pList;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMyPrintSet)
	virtual BOOL OnInitDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	virtual void OnOK();
	virtual void OnCancel();
	//}}AFX_MSG
public:

	void DisplayPrinter();
	BOOL GetDefault(CString&);
	BOOL IsColorPrinter(LPTSTR);

	void SetPaperSize(double &dW,double &dH);
	CComboBox m_wndComboPrinters;
	afx_msg void OnSelchangePrintList();

	DECLARE_MESSAGE_MAP()
	afx_msg void OnSelchangePrtNameCmp();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYPRINTSET_H__F551E2AF_65F1_4DC4_A653_A9890F536F2F__INCLUDED_)
