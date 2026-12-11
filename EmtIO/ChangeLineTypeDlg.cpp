// ChangeLineTypeDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "ChangeLineTypeDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"


// CChangeLineTypeDlg dialog.

IMPLEMENT_DYNAMIC(CChangeLineTypeDlg, CDialogEx)

CChangeLineTypeDlg::CChangeLineTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CChangeLineTypeDlg::IDD, pParent)
{
	m_nLType = 0;
	m_nLWidth = 0;
}

CChangeLineTypeDlg::~CChangeLineTypeDlg()
{
}

void CChangeLineTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_LTYPE_0, m_nLType);
	DDX_Radio(pDX, IDC_LWIDTH_0, m_nLWidth);
}


BEGIN_MESSAGE_MAP(CChangeLineTypeDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CChangeLineTypeDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CChangeLineTypeDlg message handlers.


BOOL CChangeLineTypeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CChangeLineTypeDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	CDialogEx::OnOK();
}
