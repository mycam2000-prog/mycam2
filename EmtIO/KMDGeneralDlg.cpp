// KMDGeneralDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "KMDGeneralDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "../mydraw/global_draw.h"
#include "KMT_Dlg.h"

// CKMDGeneralDlg dialog.

IMPLEMENT_DYNAMIC(CKMDGeneralDlg, CDialogEx)

CKMDGeneralDlg::CKMDGeneralDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CKMDGeneralDlg::IDD, pParent)
{

}

CKMDGeneralDlg::~CKMDGeneralDlg()
{
}

void CKMDGeneralDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_KMT_GROUP_2, m_Group_0);
	DDX_Control(pDX, IDC_KM_6, m_Radio_1);
	DDX_Control(pDX, IDC_KM_7, m_Radio_2);
	DDX_Control(pDX, IDC_KM_8, m_Radio_3);
	DDX_Control(pDX, IDC_KM_9, m_Radio_4);
	DDX_Control(pDX, IDC_KM_10, m_Radio_5);

	DDX_Text(pDX, IDC_KMT_IN_20, m_t3_0);
	DDX_Text(pDX, IDC_KMT_IN_21, m_t3_1);
//	DDX_Text(pDX, IDC_KMT_IN_0, m_t3_13);
//	DDX_Text(pDX, IDC_KMT_IN_1, m_t3_14);

	DDX_Text(pDX, IDC_KMT_IN_11, m_t3_2);
	DDX_Text(pDX, IDC_KMT_IN_12, m_t3_3);

	DDX_Text(pDX, IDC_KMT_IN_22, m_t3_4);
	DDX_Text(pDX, IDC_KMT_IN_23, m_t3_5);
	DDX_Text(pDX, IDC_KMT_IN_24, m_t3_6);
	DDX_Text(pDX, IDC_KMT_IN_29, m_t3_11);

	DDX_Text(pDX, IDC_KMT_IN_30, m_t3_12);
	DDX_Text(pDX, IDC_KMT_IN_25, m_t3_7);
	DDX_Text(pDX, IDC_KMT_IN_26, m_t3_8);
	DDX_Text(pDX, IDC_KMT_IN_27, m_t3_9);
	DDX_Text(pDX, IDC_KMT_IN_28, m_t3_10);
}


BEGIN_MESSAGE_MAP(CKMDGeneralDlg, CDialogEx)
	ON_BN_CLICKED(IDC_KMT_GROUP_2, OnGroup_2)
END_MESSAGE_MAP()


// CKMDGeneralDlg message handlers.


BOOL CKMDGeneralDlg::OnInitDialog()
{
	m_Radio_1.LoadIcon(IDB_KMT2,1,CSize(70,100));
	m_Radio_2.LoadIcon(IDB_KMT2,2,CSize(70,100));
	m_Radio_3.LoadIcon(IDB_KMT2,3,CSize(70,100));
	m_Radio_4.LoadIcon(IDB_KMT2,4,CSize(70,100));
	m_Radio_5.LoadIcon(IDB_KMT2,5,CSize(70,100));

	CDialogEx::OnInitDialog();
	// TODO:  Add extra initialization here.
	Update(FALSE);
	OnGroup_2();

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}

BOOL CKMDGeneralDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN)
		{
			pMsg->wParam = VK_TAB;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}
void CKMDGeneralDlg::Update(BOOL bSave)
{
	CWinApp *pApp = AfxGetApp();
	CString str;
	if(bSave == TRUE)
	{
		UpdateData(TRUE);
		pApp->WriteProfileInt(_T("KMT"), _T("MODE_2"),m_type);
		g_DoubleToStr(3,m_t3_0,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_0"),str);
		g_DoubleToStr(3,m_t3_1,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_1"),str);
//		g_DoubleToStr(3,m_t3_13,&str);
//		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_13"),str);
//		g_DoubleToStr(3,m_t3_14,&str);
//		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_14"),str);

		g_DoubleToStr(3,m_t3_2,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_2"),str);
		g_DoubleToStr(3,m_t3_3,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_3"),str);

		g_DoubleToStr(3,m_t3_4,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_4"),str);
		g_DoubleToStr(3,m_t3_5,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_5"),str);
		g_DoubleToStr(3,m_t3_6,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_6"),str);
		g_DoubleToStr(3,m_t3_11,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_11"),str);

		g_DoubleToStr(3,m_t3_7,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_7"),str);
		g_DoubleToStr(3,m_t3_8,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_8"),str);
		g_DoubleToStr(3,m_t3_9,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_9"),str);
		g_DoubleToStr(3,m_t3_10,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_10"),str);
		g_DoubleToStr(3,m_t3_12,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_12"),str);
	}
	else
	{
		m_type = pApp->GetProfileInt(_T("KMT"), _T("MODE_2"),1);
		m_Group_0.SetRadio(m_type);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_0"),_T("2"));
		m_t3_0 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_1"),_T("2"));
		m_t3_1 = _wtof(str);
//		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_13"),_T("0"));
//		m_t3_13 = _wtof(str);
//		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_14"),_T("0"));
//		m_t3_14 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_2"),_T("2"));
		m_t3_2 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_3"),_T("0.7"));
		m_t3_3 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_4"),_T("2"));
		m_t3_4 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_5"),_T("2"));
		m_t3_5 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_6"),_T("2"));
		m_t3_6 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_11"),_T("2"));
		m_t3_11 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_7"),_T("2"));
		m_t3_7 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_8"),_T("2"));
		m_t3_8 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_9"),_T("2"));
		m_t3_9 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_10"),_T("2"));
		m_t3_10 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_12"),_T("2"));
		m_t3_12 = _wtof(str);


		UpdateData(FALSE);
	}
}

void CKMDGeneralDlg::OnGroup_2() 
{
//m_sGroup1.Format("Hit Radio: %i",m_Group1.GetRadio());
	m_type = 	m_Group_0.GetRadio();
	UpdateData(FALSE);
	switch(m_type)
	{
		case 1:
		{
			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_0)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_30)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_29)->EnableWindow(FALSE);
		}break;
		case 2:
		{
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(TRUE);
//			GetDlgItem(IDC_KMT_IN_0)->EnableWindow(TRUE);
//			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(TRUE);


			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_30)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_29)->EnableWindow(FALSE);
		}break;
		case 3:
		{
			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_0)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_30)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_29)->EnableWindow(FALSE);
		}break;
		case 4:
		{
			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_0)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_29)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_30)->EnableWindow(FALSE);
		}break;
		case 5:
		{
			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_0)->EnableWindow(FALSE);
//			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_30)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_29)->EnableWindow(FALSE);
		}break;
	}
	GetParent()->GetParent()->SendMessage( WM_APP_KMT, (WPARAM)m_type, (LPARAM)MODE_NORMAL );
}

