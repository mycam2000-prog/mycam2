// 4axisDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// C4axisDlg dialog
#include "resource.h"
#include "LangManager.h"

class C4axisDlg : public CDialog
{
// Construction
public:
	C4axisDlg(double dAbove,double dBelow,double dMatrial,double dTol,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(C4axisDlg)
	enum { IDD = IDD_4AXISDLG };
	double	m_dAbove;
	double	m_dBelow;
	double	m_dCompens;
	double	m_dThick;
	double	m_dTol;
	BOOL	m_bCom;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(C4axisDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(C4axisDlg)
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bSamePt;
	afx_msg void OnDestroy();
};
