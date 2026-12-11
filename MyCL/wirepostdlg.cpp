// WirePostDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WirePostDlg.h"
#include "LangManager.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWirePostDlg dialog


CWirePostDlg::CWirePostDlg(CWnd* pParent /*=NULL*/) : CDialogEx(CWirePostDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWirePostDlg)
	m_bIsSave = FALSE;
	//}}AFX_DATA_INIT
}


void CWirePostDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWirePostDlg)
	DDX_Check(pDX, IDC_POSTSAVE, m_bIsSave);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_LOAD_DB, m_bDBLoad);
}


BEGIN_MESSAGE_MAP(CWirePostDlg, CDialog)
	//{{AFX_MSG_MAP(CWirePostDlg)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWirePostDlg message handlers

BOOL CWirePostDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CWirePostDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	ApplyDialogLabels(this);
	
	// TODO: Add extra initialization here
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CWirePostDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	// TODO: Add your message handler code here
}

void CWirePostDlg::OnOK() 
{
	// TODO: Add extra validation here

	CDialog::OnOK();
}


/////////////////////////////////////////////////////////////////////////////
// CWireHeadDlg dialog


CWireHeadDlg::CWireHeadDlg(CWnd* pParent /*=NULL*/, int nNo, CStringArray * pArr)
	: CDialogEx(CWireHeadDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWireHeadDlg)
	m_sHead1 = _T("");
	m_sHead2 = _T("");
	m_sHead3 = _T("");
	m_sHead4 = _T("");
	m_sHead5 = _T("");
	m_bSave = FALSE;
	//}}AFX_DATA_INIT
	m_nNo = nNo;
	m_pArr = pArr;
}


void CWireHeadDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWireHeadDlg)
	DDX_Text(pDX, IDC_PH_EDIT1, m_sHead1);
	DDX_Text(pDX, IDC_PH_EDIT2, m_sHead2);
	DDX_Text(pDX, IDC_PH_EDIT3, m_sHead3);
	DDX_Text(pDX, IDC_PH_EDIT4, m_sHead4);
	DDX_Text(pDX, IDC_PH_EDIT5, m_sHead5);
	DDX_Check(pDX, IDC_CHK_SAVE, m_bSave);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWireHeadDlg, CDialog)
	//{{AFX_MSG_MAP(CWireHeadDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWireHeadDlg message handlers


BOOL CWireHeadDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	ApplyDialogLabels(this);

	if(m_nNo == 0)
	{
		m_sHead1.Empty();
		m_sHead2.Empty();
		m_sHead3.Empty();
		m_sHead4.Empty();
		m_sHead5.Empty();
	}
	else
	{
		m_sHead1 = m_pArr->GetAt(m_nNo * 5 - 5);
		m_sHead2 = m_pArr->GetAt(m_nNo * 5 - 4);
		m_sHead3 = m_pArr->GetAt(m_nNo * 5 - 3);
		m_sHead4 = m_pArr->GetAt(m_nNo * 5 - 2);
		m_sHead5 = m_pArr->GetAt(m_nNo * 5 - 1);
	}
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWireHeadDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->message == WM_KEYDOWN && pMsg->wParam == 13)
	{
	    if(GetDlgItem(IDOK)->m_hWnd!=pMsg->hwnd)
			{
				pMsg->wParam = 9;
			}
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

