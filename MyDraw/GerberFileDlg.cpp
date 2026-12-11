// GerberFileDlg.cpp : implementation file
//

#include "stdafx.h"
#include "GerberFileDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGerberFileDlg

IMPLEMENT_DYNAMIC(CGerberFileDlg, CFileDialog)

CGerberFileDlg::CGerberFileDlg(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
	m_ofn.Flags |= (OFN_EXPLORER |OFN_HIDEREADONLY| OFN_ENABLETEMPLATE);
	m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_FILEOPENGERBER);

	m_bMetric = FALSE;
	m_nDecimalNo3 = FALSE;
	m_dCircleTol = 0.1;
	m_bNoVector = FALSE;
}


BEGIN_MESSAGE_MAP(CGerberFileDlg, CFileDialog)
	//{{AFX_MSG_MAP(CGerberFileDlg)
	ON_BN_CLICKED(IDC_METRIC, OnMetric)
	ON_BN_CLICKED(IDC_DECIMAL, OnDecimal)
	ON_BN_CLICKED(IDC_NOVECTOR, OnNovector)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


void CGerberFileDlg::OnMetric() 
{
	// TODO: Add your control notification handler code here
	m_bMetric = !m_bMetric;
}

void CGerberFileDlg::OnDecimal() 
{
	// TODO: Add your control notification handler code here
	m_nDecimalNo3 = !m_nDecimalNo3;
}

BOOL CGerberFileDlg::OnInitDialog() 
{
	CFileDialog::OnInitDialog();
	get_my_module_handle();
	// TODO: Add extra initialization here
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CGerberFileDlg::OnNovector() 
{
	// TODO: Add your control notification handler code here
	m_bNoVector = !m_nDecimalNo3;
}
