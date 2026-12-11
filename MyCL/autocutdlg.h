// AutoCutDlg.h : header file
//
#define MODE_AUTO_FILE 0
#define MODE_AUTO_COLOR 1
#define MODE_AUTO_DRILL 2

#include "resource.h"
#include "LangManager.h"

/////////////////////////////////////////////////////////////////////////////
// CAutoCutDlg dialog

class CAutoCutDlg : public CDialog
{
// Construction
public:
	CAutoCutDlg(double * pdoubleArr,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAutoCutDlg)
	enum { IDD = IDD_AUTOCUT };
	double	m_dMaxDist;
	double	m_dMaxWidth;
	int		m_iPath;
	int		m_iCirCut;
	int		m_iCutCnd;
	BOOL	m_bColOnly;
	double	m_dMinRad;
	double	m_dMaxRad;
	//}}AFX_DATA

	double * m_pIniArr;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAutoCutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAutoCutDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnCutcnd();
	afx_msg void OnCircut();
	afx_msg void OnCiradd();
	afx_msg void OnCironly();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bSave;
	afx_msg void OnDestroy();
};
