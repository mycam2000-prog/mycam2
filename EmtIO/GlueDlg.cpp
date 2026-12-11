// GlueDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "GlueDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"


// CGlueDlg dialog.

IMPLEMENT_DYNAMIC(CGlueDlg, CDialogEx)

CGlueDlg::CGlueDlg(int feed,CString stlng,CWnd* pParent /*=NULL*/)
	: CDialogEx(CGlueDlg::IDD, pParent)
{

	m_feed = feed;
	m_length = _wtof(stlng);
	//  m_stOn = _T("");
	m_dAxisX = 0.0;
	m_dAxisY = 0.0;
	m_stGlueOn = _T("");
	m_stGlueOff = _T("");
}

CGlueDlg::~CGlueDlg()
{
}

void CGlueDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_GLUE_FEED, m_feed);
	DDV_MinMaxInt(pDX, m_feed, 1, 10000);
	DDX_Text(pDX, IDC_GLUE_LENGTH, m_length);
	DDV_MinMaxDouble(pDX, m_length, 0, 100);
	//  DDX_Text(pDX, IDC_AREA_X, m_stOn);
	DDX_Text(pDX, IDC_AREA_X, m_dAxisX);
	DDV_MinMaxDouble(pDX, m_dAxisX, 0, 1e5);
	DDX_Text(pDX, IDC_AREA_Y, m_dAxisY);
	DDV_MinMaxDouble(pDX, m_dAxisY, 0, 1e5);
	DDX_Text(pDX, IDC_GLUE_OFF, m_stGlueOn);
	DDX_Text(pDX, IDC_GLUE_ON, m_stGlueOff);
}


BEGIN_MESSAGE_MAP(CGlueDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CGlueDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CGlueDlg message handlers.


BOOL CGlueDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	CWinApp *pApp = AfxGetApp();
/*
	CString str;
	m_feed = pApp->GetProfileInt(_T("GLUE_SET"),_T("FEEDRATE"),2500);
	m_length = _wtof(str);
*/
	m_feed = pApp->GetProfileInt(_T("GLUE_SET"),_T("FEEDRATE"),2500);
	CString str;
	str = pApp->GetProfileString(_T("GLUE_SET"),_T("LENGTH"),_T("3."));
	m_length = _wtof(str);
	m_stGlueOn = pApp->GetProfileString(_T("GLUE_SET"),_T("ON"),_T("M50"));
	m_stGlueOff = pApp->GetProfileString(_T("GLUE_SET"),_T("OFF"),_T("M60"));
	str = pApp->GetProfileString(_T("GLUE_SET"),_T("AREA_X"),_T("500."));
	m_dAxisX = _wtof(str);
	str = pApp->GetProfileString(_T("GLUE_SET"),_T("AREA_Y"),_T("400."));
	m_dAxisY = _wtof(str);
	UpdateData(FALSE);

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}





void CGlueDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	UpdateData();
	CWinApp *pApp = AfxGetApp();
	CString str;
	pApp->WriteProfileInt(_T("GLUE_SET"),_T("FEEDRATE"),m_feed);
	str.Format(_T("%0.3f"),m_length);
	pApp->WriteProfileString(_T("GLUE_SET"),_T("LENGTH"),str);
	pApp->WriteProfileString(_T("GLUE_SET"),_T("ON"),m_stGlueOn);
	pApp->WriteProfileString(_T("GLUE_SET"),_T("OFF"),m_stGlueOff);
	str.Format(_T("%0.1f"),m_dAxisX);
	pApp->WriteProfileString(_T("GLUE_SET"),_T("AREA_X"),str);
	str.Format(_T("%0.1f"),m_dAxisY);
	pApp->WriteProfileString(_T("GLUE_SET"),_T("AREA_Y"),str);

	CDialogEx::OnOK();
}
