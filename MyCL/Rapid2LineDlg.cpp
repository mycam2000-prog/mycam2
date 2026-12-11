// Rapid2LineDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "Rapid2LineDlg.h"
#include "LangManager.h"
#include "afxdialogex.h"


// CRapid2LineDlg dialog.

IMPLEMENT_DYNAMIC(CRapid2LineDlg, CDialogEx)

CRapid2LineDlg::CRapid2LineDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CRapid2LineDlg::IDD, pParent)
{

	m_sz1stCode = _T("");
	m_szCode2nd = _T("");
	m_szCode3rd = _T("");
	m_szLng2nd = _T("");
	m_szLng3rd = _T("");
	m_nAxis = 0;
}

CRapid2LineDlg::~CRapid2LineDlg()
{
}

void CRapid2LineDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_R2L_1ST, m_sz1stCode);
	DDX_Text(pDX, IDC_R2L_1ST2, m_szCode2nd);
	DDX_Text(pDX, IDC_R2L_1ST3, m_szCode3rd);
	DDX_Text(pDX, IDC_R2L_1ST4, m_szLng2nd);
	DDX_Text(pDX, IDC_R2L_1ST5, m_szLng3rd);
	DDX_Radio(pDX, IDC_R2LDIR_0, m_nAxis);
}


BEGIN_MESSAGE_MAP(CRapid2LineDlg, CDialogEx)
END_MESSAGE_MAP()


// CRapid2LineDlg message handlers.

BOOL CRapid2LineDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	ApplyDialogLabels(this);
	return TRUE;
}