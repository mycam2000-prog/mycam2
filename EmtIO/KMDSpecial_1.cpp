// KMDSpecial_1.cpp : implementation file.
//

#include "stdafx.h"
#include "KMDSpecial_1.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "KMT_Dlg.h"
#include "../mydraw/global_draw.h"

// CKMDSpecial_1 dialog.

IMPLEMENT_DYNAMIC(CKMDSpecial_1, CDialogEx)

CKMDSpecial_1::CKMDSpecial_1(CWnd* pParent /*=NULL*/)
	: CDialogEx(CKMDSpecial_1::IDD, pParent)
{

}

CKMDSpecial_1::~CKMDSpecial_1()
{
}

void CKMDSpecial_1::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_KMT_GROUP_2, m_Group_0);
	DDX_Control(pDX, IDC_KM_6, m_Radio_1);
	DDX_Control(pDX, IDC_KM_7, m_Radio_2);
	DDX_Control(pDX, IDC_KM_8, m_Radio_3);
	DDX_Control(pDX, IDC_KM_9, m_Radio_4);
	DDX_Control(pDX, IDC_KM_10, m_Radio_5);
	DDX_Control(pDX, IDC_KM_11, m_Radio_6);
//	DDX_Control(pDX, IDC_KM_12, m_Radio_7);

	DDX_Text(pDX, IDC_KMT_IN_1, m_t3_20);
	DDX_Text(pDX, IDC_KMT_IN_2, m_t3_21);
	DDX_Text(pDX, IDC_KMT_IN_3, m_t3_22);
	DDX_Text(pDX, IDC_KMT_IN_4, m_t3_23);
	DDX_Text(pDX, IDC_KMT_IN_5, m_t3_24);

	DDX_Text(pDX, IDC_KMT_IN_6, m_t3_30);
	DDX_Text(pDX, IDC_KMT_IN_7, m_t3_31);
	DDX_Text(pDX, IDC_KMT_IN_8, m_t3_32);

	DDX_Text(pDX, IDC_KMT_IN_10, m_t3_50);
	DDX_Text(pDX, IDC_KMT_IN_11, m_t3_51);
	DDX_Text(pDX, IDC_KMT_IN_12, m_t3_52);
	DDX_Text(pDX, IDC_KMT_IN_13, m_t3_53);
	DDX_Text(pDX, IDC_KMT_IN_14, m_t3_54);

	DDX_Text(pDX, IDC_KMT_IN_15, m_t3_40);
	DDX_Text(pDX, IDC_KMT_IN_16, m_t3_41);
	DDX_Text(pDX, IDC_KMT_IN_17, m_t3_42);
	DDX_Text(pDX, IDC_KMT_IN_18, m_t3_43);
//	DDX_Text(pDX, IDC_KMT_IN_19, m_t3_44);
	DDX_Text(pDX, IDC_KMT_IN_19, m_str);

	DDX_Text(pDX, IDC_KMT_IN_20, m_t3_0);
	DDX_Text(pDX, IDC_KMT_IN_21, m_t3_1);
	DDX_Text(pDX, IDC_KMT_IN_22, m_t3_2);
	DDX_Text(pDX, IDC_KMT_IN_23, m_t3_3);

	DDX_Text(pDX, IDC_KMT_IN_24, m_t3_10);
	DDX_Text(pDX, IDC_KMT_IN_25, m_t3_11);
	DDX_Text(pDX, IDC_KMT_IN_26, m_t3_12);
	DDX_Text(pDX, IDC_KMT_IN_27, m_t3_13);
	DDX_Text(pDX, IDC_KMT_IN_28, m_t3_14);

}


BEGIN_MESSAGE_MAP(CKMDSpecial_1, CDialogEx)
	ON_BN_CLICKED(IDC_KMT_GROUP_2, OnGroup_2)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CKMDSpecial_1 message handlers.
BOOL CKMDSpecial_1::PreTranslateMessage(MSG* pMsg) 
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



BOOL CKMDSpecial_1::OnInitDialog()
{
	m_Radio_1.LoadIcon(IDB_KMT3,1,CSize(70,100));
	m_Radio_2.LoadIcon(IDB_KMT3,2,CSize(70,100));
	m_Radio_3.LoadIcon(IDB_KMT3,3,CSize(70,100));
	m_Radio_4.LoadIcon(IDB_KMT3,4,CSize(70,100));
	m_Radio_5.LoadIcon(IDB_KMT3,5,CSize(70,100));
	m_Radio_6.LoadIcon(IDB_KMT3,6,CSize(70,100));
//	m_Radio_7.LoadIcon(IDB_KMT3,7,CSize(70,100));
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	Update(FALSE);
	OnGroup_2();

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}

void CKMDSpecial_1::Update(BOOL bSave)
{
	CWinApp *pApp = AfxGetApp();
	CString str;
	if(bSave == TRUE)
	{
		UpdateData(TRUE);
		pApp->WriteProfileInt(_T("KMT"), _T("MODE_SPC_2"),m_type);
		g_DoubleToStr(3,m_t3_0,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_0"),str);
		g_DoubleToStr(3,m_t3_1,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_1"),str);
		g_DoubleToStr(3,m_t3_2,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_2"),str);
		g_DoubleToStr(3,m_t3_3,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_3"),str);

		g_DoubleToStr(3,m_t3_10,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_10"),str);
		g_DoubleToStr(3,m_t3_11,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_11"),str);
		g_DoubleToStr(3,m_t3_12,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_12"),str);
		g_DoubleToStr(3,m_t3_13,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_13"),str);
		g_DoubleToStr(3,m_t3_14,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_14"),str);

		g_DoubleToStr(3,m_t3_20,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_20"),str);
		g_DoubleToStr(3,m_t3_21,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_21"),str);
		g_DoubleToStr(3,m_t3_22,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_22"),str);
		g_DoubleToStr(3,m_t3_23,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_23"),str);
		g_DoubleToStr(3,m_t3_24,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_24"),str);

		g_DoubleToStr(3,m_t3_30,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_30"),str);
		g_DoubleToStr(3,m_t3_31,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_31"),str);
		g_DoubleToStr(3,m_t3_32,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_32"),str);

		g_DoubleToStr(3,m_t3_40,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_40"),str);
		g_DoubleToStr(3,m_t3_41,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_41"),str);
		g_DoubleToStr(3,m_t3_42,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_42"),str);
		g_DoubleToStr(3,m_t3_43,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_43"),str);
		g_DoubleToStr(3,m_t3_44,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_44"),m_str);

		g_DoubleToStr(3,m_t3_50,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_50"),str);
		g_DoubleToStr(3,m_t3_51,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_51"),str);
		g_DoubleToStr(3,m_t3_52,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_52"),str);
		g_DoubleToStr(3,m_t3_53,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_53"),str);
		g_DoubleToStr(3,m_t3_54,&str);
		pApp->WriteProfileString(_T("KMT"), _T("TYPE_T3_SPC_54"),str);
	}
	else
	{
		m_type = pApp->GetProfileInt(_T("KMT"), _T("MODE_SPC_2"),1);
		m_Group_0.SetRadio(m_type);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_0"),_T("2"));
		m_t3_0 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_1"),_T("2"));
		m_t3_1 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_2"),_T("70"));
		m_t3_2 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_3"),_T("9"));
		m_t3_3 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_10"),_T("5"));
		m_t3_10 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_11"),_T("2"));
		m_t3_11 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_12"),_T("0.8"));
		m_t3_12 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_13"),_T("10"));
		m_t3_13 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_14"),_T("30"));
		m_t3_14 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_20"),_T("2"));
		m_t3_20 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_21"),_T("0.8"));
		m_t3_21 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_22"),_T("30"));
		m_t3_22 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_23"),_T("1"));
		m_t3_23 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_24"),_T("5"));
		m_t3_24 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_30"),_T("2"));
		m_t3_30 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_31"),_T("0.8"));
		m_t3_31 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_32"),_T("70"));
		m_t3_32 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_40"),_T("2"));
		m_t3_40 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_41"),_T("0.6"));
		m_t3_41 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_42"),_T("1"));
		m_t3_42 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_43"),_T("45"));
		m_t3_43 = _wtof(str);
		m_str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_44"),_T("40"));
//		m_t3_44 = _wtof(str);

		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_50"),_T("2.5"));
		m_t3_50 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_51"),_T("0.7"));
		m_t3_51 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_52"),_T("2.7"));
		m_t3_52 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_53"),_T("30"));
		m_t3_53 = _wtof(str);
		str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T3_SPC_54"),_T("30"));
		m_t3_54 = _wtof(str);
		UpdateData(FALSE);
	}
}

void CKMDSpecial_1::OnGroup_2() 
{
//m_sGroup1.Format("Hit Radio: %i",m_Group1.GetRadio());
	m_type = 	m_Group_0.GetRadio();
	UpdateData(TRUE);
	switch(m_type)
	{
		case 1:
		{
			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(TRUE);

			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_7)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_8)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_10)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_13)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_14)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
		}break;
		case 2:
		{
			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(TRUE);

			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_7)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_8)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_10)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_13)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_14)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
		}break;
		case 3:
		{
			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_2)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_3)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(TRUE);

			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_7)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_8)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_10)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_13)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_14)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
		}break;
		case 4:
		{
			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_7)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_8)->EnableWindow(TRUE);

			GetDlgItem(IDC_KMT_IN_10)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_13)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_14)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
		}break;
		case 5:
		{
			GetDlgItem(IDC_KMT_IN_10)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_13)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_14)->EnableWindow(TRUE);

			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_7)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_8)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
		}break;
		case 6:
		{
			GetDlgItem(IDC_KMT_IN_10)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_12)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_13)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_14)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_24)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_25)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_26)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_27)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_28)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_2)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_3)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_7)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_8)->EnableWindow(FALSE);

			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(TRUE);
		}break;
	}
	GetParent()->GetParent()->SendMessage( WM_APP_KMT, (WPARAM)m_type, (LPARAM)MODE_SPECIAL_1 );
}



void CKMDSpecial_1::OnClose()
{
	// TODO: Add your message handler code here and/or call the base class.
CDialogEx::OnClose();
}

