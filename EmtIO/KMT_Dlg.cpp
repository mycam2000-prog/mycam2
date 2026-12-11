// KMT_Dlg.cpp : implementation file.
//

#include "stdafx.h"
#include "KMT_Dlg.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "shlobj.h"
#include "dib.h"
#include "dibpal.h"
#include "../mydraw/global_draw.h"

// CKMT_Dlg dialog.

IMPLEMENT_DYNAMIC(CKMT_Dlg, CDialogEx)

CKMT_Dlg::CKMT_Dlg(double * pData,CWnd* pParent /*=NULL*/)
	: CDialogEx(CKMT_Dlg::IDD, pParent),m_pData(pData)
{
	m_type_0 = m_type_1 = m_type_3 = 1;
	m_1_0 = m_1_1 = m_1_2 = m_1_3 = 0.0;
	m_2_0 = m_2_1 = m_2_2 = 0.0;
	m_3_0 = m_3_1 = m_3_2 = m_3_3 = 0.0;
	m_sFolder_f = _T("");
	m_szFilename = _T("");
	m_nNoTab = 0;
}

CKMT_Dlg::~CKMT_Dlg()
{
}

void CKMT_Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_KMT_GROUP_0, m_Group_0);
	DDX_Control(pDX, IDC_KM_0, m_Radio_0);
	DDX_Control(pDX, IDC_KM_1, m_Radio_1);
	DDX_Control(pDX, IDC_KMT_GROUP_1, m_Group_1);
	DDX_Control(pDX, IDC_KM_2, m_Radio_2);
	DDX_Control(pDX, IDC_KM_3, m_Radio_3);
	DDX_Control(pDX, IDC_KM_4, m_Radio_4);
	DDX_Control(pDX, IDC_KM_5, m_Radio_5);

	DDX_Text(pDX, IDC_KMT_IN_0, m_1_0);
	DDX_Text(pDX, IDC_KMT_IN_1, m_1_1);
	DDX_Text(pDX, IDC_KMT_IN_2, m_1_2);
	DDX_Text(pDX, IDC_KMT_IN_3, m_1_3);
	DDX_Text(pDX, IDC_KMT_IN_32, m_1_4);
	DDX_Text(pDX, IDC_KMT_IN_13, m_t1_0);
	DDX_Text(pDX, IDC_KMT_IN_14, m_t1_1);
	DDX_Text(pDX, IDC_KMT_IN_31, m_t1_2);

	DDX_Text(pDX, IDC_KMT_IN_4, m_2_0);
	DDX_Text(pDX, IDC_KMT_IN_5, m_2_1);
	DDX_Text(pDX, IDC_KMT_IN_6, m_2_2);
	DDX_Text(pDX, IDC_KMT_IN_11, m_2_3);
	DDX_Text(pDX, IDC_KMT_IN_15, m_t2_0);
	DDX_Text(pDX, IDC_KMT_IN_16, m_t2_1);
	DDX_Text(pDX, IDC_KMT_IN_17, m_t2_2);
	DDX_Text(pDX, IDC_KMT_IN_18, m_t2_3);
	DDX_Text(pDX, IDC_KMT_IN_19, m_t2_4);


	DDX_Text(pDX, IDC_KMT_IN_7, m_3_0);
	DDX_Text(pDX, IDC_KMT_IN_8, m_3_1);
	DDX_Text(pDX, IDC_KMT_IN_9, m_3_2);
	DDX_Text(pDX, IDC_KMT_IN_10, m_3_3);
	DDX_Text(pDX, IDC_KMT_IN_20, m_3_10);
	DDX_Text(pDX, IDC_KMT_IN_21, m_3_11);
	DDX_Text(pDX, IDC_KMT_IN_22, m_3_12);
	DDX_Text(pDX, IDC_KMT_IN_23, m_3_13);


	DDX_Text(pDX, IDC_FOLDER_F, m_sFolder_f);
	DDX_Text(pDX, IDC_FOLDER_F2, m_sFolder_m);
	DDX_Text(pDX, IDC_FOLDER_F3, m_szFilename);
	DDX_Control(pDX, IDC_TAB_KMD, m_Tab);
}


BEGIN_MESSAGE_MAP(CKMT_Dlg, CDialogEx)
	ON_BN_CLICKED(IDC_KMT_GROUP_0, OnGroup_0)
	ON_BN_CLICKED(IDC_KMT_GROUP_1, OnGroup_1)
	ON_BN_CLICKED(IDOK, &CKMT_Dlg::OnBnClickedOk)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_FOLDER_F, &CKMT_Dlg::OnClickedBtnFolderF)
	ON_BN_CLICKED(IDC_BTN_FOLDER_F2, &CKMT_Dlg::OnClickedBtnFolderF2)
	ON_BN_CLICKED(IDC_LOAD_DATA_KMT, &CKMT_Dlg::OnClickedLoadDataKmt)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_KMD, &CKMT_Dlg::OnSelchangeTabKmd)

	ON_MESSAGE(WM_APP_KMT, OnSetMode)
END_MESSAGE_MAP()


// CKMT_Dlg message handlers.


BOOL CKMT_Dlg::OnInitDialog()
{
	m_Radio_0.LoadIcon(IDB_KMT,1,CSize(60,88));
	m_Radio_1.LoadIcon(IDB_KMT,2,CSize(60,88));
	m_Radio_2.LoadIcon(IDB_KMT1,1,CSize(70,100));
	m_Radio_3.LoadIcon(IDB_KMT1,2,CSize(70,100));
	m_Radio_4.LoadIcon(IDB_KMT1,3,CSize(70,100));
	m_Radio_5.LoadIcon(IDB_KMT1,4,CSize(70,100));
	// TODO:  Add extra initialization here.
	CDialogEx::OnInitDialog();

	CRect rc, drc;
	m_Tab.GetClientRect(rc);

	m_GeneralDlg.Create(CKMDGeneralDlg::IDD, &m_Tab);
	m_GeneralDlg.GetClientRect(drc);
	m_GeneralDlg.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

	m_SpecialDlg_1.Create(CKMDSpecial_1::IDD, &m_Tab);
	m_SpecialDlg_1.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

	m_SpecialDlg_2.Create(CKMDSpecial_2::IDD, &m_Tab);
	m_SpecialDlg_2.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

	TCITEM item;
	item.mask = TCIF_TEXT;
	item.pszText = _T("�Ϲ�");
	m_Tab.InsertItem(0, &item);
	item.pszText = _T("Ư��(1)");
	m_Tab.InsertItem(1, &item);
	item.pszText = _T("Ư��(2)");
	m_Tab.InsertItem(2, &item);

	m_GeneralDlg.ShowWindow(SW_SHOW);

	CWinApp *pApp = AfxGetApp();
	m_type_0 = pApp->GetProfileInt(_T("KMT"), _T("MODE_0"),1);
	m_type_1 = pApp->GetProfileInt(_T("KMT"), _T("MODE_1"),1);
	m_Group_0.SetRadio(m_type_0);
	m_Group_1.SetRadio(m_type_1);
	OnGroup_0();
	OnGroup_1();
	CString str;
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_1_0"),_T("19"));
	m_1_0 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_1_1"),_T("73"));
	m_1_1 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_1_2"),_T("19"));
	m_1_2 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_1_3"),_T("73"));
	m_1_3 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_1_4"),_T("78"));
	m_1_4 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T1_0"),_T("19"));
	m_t1_0 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T1_1"),_T("73"));
	m_t1_1 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T1_2"),_T("74"));
	m_t1_2 = _wtof(str);

	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_2_0"),_T("19"));
	m_2_0 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_2_1"),_T("15"));
	m_2_1 = _wtof(str);															 
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_2_2"),_T("10"));
	m_2_2 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_2_3"),_T("0"));
	m_2_3 = _wtof(str);

	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T2_0"),_T("19"));
	m_t2_0 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T2_1"),_T("15"));
	m_t2_1 = _wtof(str);															 
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T2_2"),_T("10"));
	m_t2_2 = _wtof(str);

	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T2_3"),_T("19"));
	m_t2_3 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_T2_4"),_T("15"));
	m_t2_4 = _wtof(str);															 

	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_0"),_T("2"));
	m_3_0 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_1"),_T("0.7"));
	m_3_1 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_2"),_T("100"));
	m_3_2 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_3"),_T("10"));
	m_3_3 = _wtof(str);

	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_10"),_T("2"));
	m_3_10 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_11"),_T("0.7"));
	m_3_11 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_12"),_T("100"));
	m_3_12 = _wtof(str);
	str = pApp->GetProfileString(_T("KMT"), _T("TYPE_3_13"),_T("10"));
	m_3_13 = _wtof(str);

	m_szFilename = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
	m_sFolder_f = pApp->GetProfileString(_T("KMT"), _T("FOLDER_F"),_T("c:\\"));
	m_sFolder_m = pApp->GetProfileString(_T("KMT"), _T("FOLDER_M"),_T("c:\\"));
	m_szFilename = IncreaseFileName(m_szFilename);
	UpdateData(FALSE);

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}
void CKMT_Dlg::OnGroup_0() 
{
//m_sGroup1.Format("Hit Radio: %i",m_Group1.GetRadio());
	m_type_0 = 	m_Group_0.GetRadio();
	if(m_type_0 == 1)
	{
		GetDlgItem(IDC_KMT_IN_0)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_1)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_2)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_3)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_32)->EnableWindow(FALSE);

		GetDlgItem(IDC_KMT_IN_13)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_14)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_31)->EnableWindow(TRUE);

		GetDlgItem(IDC_KMT_IN_7)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_8)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_9)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_10)->EnableWindow(TRUE);

		GetDlgItem(IDC_KMT_IN_20)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_21)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_22)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_23)->EnableWindow(FALSE);
	}
	else
	{
		GetDlgItem(IDC_KMT_IN_0)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_1)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_2)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_3)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_32)->EnableWindow(TRUE);

		GetDlgItem(IDC_KMT_IN_13)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_14)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_31)->EnableWindow(FALSE);

		GetDlgItem(IDC_KMT_IN_7)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_8)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_9)->EnableWindow(FALSE);
		GetDlgItem(IDC_KMT_IN_10)->EnableWindow(FALSE);

		GetDlgItem(IDC_KMT_IN_20)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_21)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_22)->EnableWindow(TRUE);
		GetDlgItem(IDC_KMT_IN_23)->EnableWindow(TRUE);
	}
}

void CKMT_Dlg::OnGroup_1() 
{
//m_sGroup1.Format("Hit Radio: %i",m_Group1.GetRadio());IDC_STATIC_0
	m_type_1 = 	m_Group_1.GetRadio();
	switch(m_type_1)
	{
		case 1:
		{
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
		}break;
		case 2:
		{
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
		}break;
		case 3:
		{
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(FALSE);
		}break;
		case 4:
		{
			GetDlgItem(IDC_KMT_IN_4)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_5)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_6)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_11)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_17)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_18)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_19)->EnableWindow(FALSE);
			GetDlgItem(IDC_KMT_IN_15)->EnableWindow(TRUE);
			GetDlgItem(IDC_KMT_IN_16)->EnableWindow(TRUE);
		}break;
	}
}
BOOL CKMT_Dlg::PreTranslateMessage(MSG* pMsg) 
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


void CKMT_Dlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	UpdateData(TRUE);
	CWinApp *pApp = AfxGetApp();
	CString str;

	pApp->WriteProfileInt(_T("KMT"), _T("MODE_0"),m_type_0);
	pApp->WriteProfileInt(_T("KMT"), _T("MODE_1"),m_type_1);
	pApp->WriteProfileInt(_T("KMT"), _T("MODE_2"),m_type_2);

	g_DoubleToStr(3,m_1_0,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_1_0"),str);
	g_DoubleToStr(3,m_1_1,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_1_1"),str);
	g_DoubleToStr(3,m_1_2,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_1_2"),str);
	g_DoubleToStr(3,m_1_3,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_1_3"),str);
	g_DoubleToStr(3,m_1_4,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_1_4"),str);
	g_DoubleToStr(3,m_t1_0,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T1_0"),str);
	g_DoubleToStr(3,m_t1_1,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T1_1"),str);
	g_DoubleToStr(3,m_t1_2,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T1_2"),str);

	g_DoubleToStr(3,m_2_0,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_2_0"),str);
	g_DoubleToStr(3,m_2_1,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_2_1"),str);
	g_DoubleToStr(3,m_2_2,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_2_2"),str);
	g_DoubleToStr(3,m_2_3,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_2_3"),str);

	g_DoubleToStr(3,m_t2_0,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T2_0"),str);
	g_DoubleToStr(3,m_t2_1,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T2_1"),str);
	g_DoubleToStr(3,m_t2_2,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T2_2"),str);
	g_DoubleToStr(3,m_t2_3,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T2_3"),str);
	g_DoubleToStr(3,m_t2_4,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_T2_4"),str);

	g_DoubleToStr(3,m_3_0,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_0"),str);
	g_DoubleToStr(3,m_3_1,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_1"),str);
	g_DoubleToStr(3,m_3_2,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_2"),str);
	g_DoubleToStr(3,m_3_3,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_3"),str);

	g_DoubleToStr(3,m_3_10,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_10"),str);
	g_DoubleToStr(3,m_3_11,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_11"),str);
	g_DoubleToStr(3,m_3_12,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_12"),str);
	g_DoubleToStr(3,m_3_13,&str);
	pApp->WriteProfileString(_T("KMT"), _T("TYPE_3_13"),str);

	pApp->WriteProfileString(_T("KMT"), _T("FOLDER_F"),m_sFolder_f);
	pApp->WriteProfileString(_T("KMT"), _T("FOLDER_M"),m_sFolder_m);

	pApp->WriteProfileString(_T("DIRECTORY"), _T("NCFILENAME"), m_szFilename);
	int no = _ttoi(m_szFilename);
	pApp->WriteProfileInt(_T("POST"),_T("PGM_NO"),no);

	m_GeneralDlg.Update();
	m_SpecialDlg_1.Update();
	m_SpecialDlg_2.Update();
	m_pData[ARR_0] = m_type_0;

	switch(m_type_0)
	{
		case 1:
		{
			m_pData[ARR_0_A] = m_t1_0;
			m_pData[ARR_0_B] = m_t1_1;

			m_pData[ARR_0_SHARE_A] = m_pData[ARR_0_B] - m_3_0;
			m_pData[ARR_0_SHARE_B] = m_3_1;
			m_pData[ARR_0_SHARE_C] = m_3_2;
			m_pData[ARR_0_SHARE_D] = m_3_3;

			m_pData[ARR_0_ORG] = m_t1_2;
			m_Org = m_t1_2;
		}break;
		case 2:
		{
			m_pData[ARR_0_A] = m_1_0;
			m_pData[ARR_0_B] = m_1_1;
			m_pData[ARR_0_C] = m_1_2;
			m_pData[ARR_0_D] = m_1_3;

			m_pData[ARR_0_SHARE_A] = m_pData[ARR_0_B] - m_3_10;
			m_pData[ARR_0_SHARE_B] = m_3_11;
			m_pData[ARR_0_SHARE_C] = m_3_12;
			m_pData[ARR_0_SHARE_D] = m_3_13;

			m_pData[ARR_0_ORG] = m_t1_2;
			m_Org = m_1_4;
		}break;
	}
	m_pData[ARR_1] = m_type_1;
	switch(m_type_1)
	{
		case 2:
		{ // height
			m_pData[ARR_1_HT] = m_t2_2;
			m_pData[ARR_1_ANG] = m_t2_3;
			m_pData[ARR_1_WD] = m_t2_4;
		}break;
		case 3:
		{ // height
			m_pData[ARR_1_HT] = m_2_0;
			m_pData[ARR_1_ANG] = m_2_1;
			m_pData[ARR_1_WD] = m_2_2;
			m_pData[ARR_1_FIL] = m_2_3;
		}break;
		case 4:
		{
			m_pData[ARR_1_HT] = m_t2_0;
			m_pData[ARR_1_ANG] = m_t2_1;
		}break;
	}
	OnSetMode((WPARAM)m_nNoTab,(LPARAM)m_nNoTab);
	CDialogEx::OnOK();
}

void CKMT_Dlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here.
	// Do not call CDialogEx::OnPaint() for painting messages.
	CDIB dib;
	CDIBPal pal;

	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);

	CFile file;
	if(file.Open(strPath+"bmp\\kmt_share.bmp", CFile::modeRead))
	{
		file.Close();
		CFile file(strPath+"bmp\\kmt_share.bmp", CFile::modeRead);
		dib.Load(&file);
		pal.Create(&dib);
		dc.SelectPalette(&pal, FALSE);
		dc.RealizePalette();
	  dib.Draw(&dc, 700, 170);
	}
	else
		AfxMessageBox(_T("File not found") + strPath+"bmp\\kmt_share.bmp");
}

bool CKMT_Dlg::GetFolder(CString & folderpath, const wchar_t* szCaption , HWND hOwner)
{
	bool retVal = false;

	// The BROWSEINFO struct tells the shell 
	// how it should display the dialog.
	BROWSEINFO bi;
	memset(&bi, 0, sizeof(bi));

	bi.ulFlags   = BIF_USENEWUI;
	bi.hwndOwner = hOwner;
	bi.lpszTitle = szCaption;

	// must call this if using BIF_USENEWUI
	::OleInitialize(NULL);

	// Show the dialog and get the itemIDList for the selected folder.
	LPITEMIDLIST pIDL = ::SHBrowseForFolder(&bi);

	if(pIDL != NULL)
	{
		// Create a buffer to store the path, then get the path.
		wchar_t buffer[_MAX_PATH] = {'\0'};
		if(::SHGetPathFromIDList(pIDL, buffer) != 0)
		{
			// Set the string value.
			folderpath = buffer;
			retVal = true;
		}		

		// free the item id list
		CoTaskMemFree(pIDL);
	}

	::OleUninitialize();

	return retVal;
}


void CKMT_Dlg::OnClickedBtnFolderF()
{
	// TODO: Add your control notification handler code here.
	if(GetFolder(m_sFolder_f, _T("Select a folder.")) == true) 
	{
		UpdateData(FALSE);
	}
}


void CKMT_Dlg::OnClickedBtnFolderF2()
{
	// TODO: Add your control notification handler code here.
	if(GetFolder(m_sFolder_m, _T("Select a folder.")) == true) 
	{
		UpdateData(FALSE);
	}
}


CString CKMT_Dlg::IncreaseFileName(CString strFile)
{
	CString str;
	int count;
	count = strFile.ReverseFind('.');
	if(count >= 0)
		strFile = strFile.Left(count);
	count = strFile.GetLength();
	if(count == 0)
	{
		str = '1';
		return str;
	}
	int i;
	for(i=count-1; i >= 0; i--)
	{ 
		wchar_t temp = strFile.GetAt(i); 
		
		// check the input key is between 0 and 9. 
		if(temp >= '0' && temp <= '9') continue; 
        else break; 
	}

	CString sz1,sz2;
	sz1 = strFile.Left(i+1);
	sz2 = strFile.Mid(i+1);
	if(sz2.IsEmpty())
	{
		str = sz1 + '1';
	}
	else
	{
		int no;
		no = _ttoi(sz2);
		no++;
		if(no > 10000)
			no = 0;
		str.Format(_T("%s%d"),sz1,no);
	}
	return str;
}


void CKMT_Dlg::OnSelchangeTabKmd(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: Add your control notification handler code here.
	m_nNoTab = m_Tab.GetCurSel();
	*pResult = 0;
	switch(m_nNoTab)
	{
	case 0:
			m_SpecialDlg_1.ShowWindow(SW_HIDE);
			m_SpecialDlg_2.ShowWindow(SW_HIDE);
			m_GeneralDlg.ShowWindow(SW_SHOW);
		break;
	case 1:
			m_GeneralDlg.ShowWindow(SW_HIDE);
			m_SpecialDlg_2.ShowWindow(SW_HIDE);
			m_SpecialDlg_1.ShowWindow(SW_SHOW);
		break;
	case 2:
			m_GeneralDlg.ShowWindow(SW_HIDE);
			m_SpecialDlg_1.ShowWindow(SW_HIDE);
			m_SpecialDlg_2.ShowWindow(SW_SHOW);
		break;
	}
}

LRESULT CKMT_Dlg::OnSetMode(WPARAM wParam, LPARAM lParam)
{
	if(m_type_0 == 1)
	{
		m_pData[ARR_2_HEIGHT] = m_pData[ARR_0_S+1] - m_3_0;
		m_pData[ARR_2_GUIDE_RAD] = m_3_1;
		m_pData[ARR_2_TAP_LNG] = m_3_2;
		m_pData[ARR_2_TAP_ANG] = m_3_3;
	}
	else
	{
		m_pData[ARR_2_HEIGHT] = m_pData[ARR_0_S+1] - m_3_10;
		m_pData[ARR_2_GUIDE_RAD] = m_3_11;
		m_pData[ARR_2_TAP_LNG] = m_3_12;
		m_pData[ARR_2_TAP_ANG] = m_3_13;
	}
	int mode = (int)lParam;
	switch(mode)
	{
		case 0:
			m_type_3 = m_GeneralDlg.m_type;
			SavePress(mode);
			break;
		case 1:
			m_type_3 = m_SpecialDlg_1.m_type;
			SavePressSpecial(mode);
			break;
		case 2:
			m_type_3 = m_SpecialDlg_2.m_type;
			SavePressSpecial2(mode);
			break;
	}
	return FALSE;
}

void CKMT_Dlg::SavePressSpecial2(int nTab)
{
	m_pData[ARR_2] = m_type_3;
	switch(m_type_3)
	{
		case 1:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_2.m_t3_0;
			m_pData[ARR_2_1+1] = m_SpecialDlg_2.m_t3_1;
			m_pData[ARR_2_1+2] = m_SpecialDlg_2.m_t3_2;
		}break;
		case 2:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_2.m_t3_11;
			m_pData[ARR_2_1+1] = m_SpecialDlg_2.m_t3_12;
			m_pData[ARR_2_1+2] = m_SpecialDlg_2.m_t3_13;
		}break;
		case 7:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_2.m_t3_70;
			m_pData[ARR_2_1+1] = m_SpecialDlg_2.m_t3_71;
			m_pData[ARR_2_1+2] = m_SpecialDlg_2.m_t3_72;
			m_pData[ARR_2_1+3] = m_SpecialDlg_2.m_t3_73;
			m_pData[ARR_2_1+4] = m_SpecialDlg_2.m_t3_74;
			m_pData[ARR_2_1+5] = m_SpecialDlg_2.m_t3_75;
			m_pData[ARR_2_1+6] = m_SpecialDlg_2.m_t3_76;
			m_pData[ARR_2_1+7] = m_SpecialDlg_2.m_t3_77;
			m_pData[ARR_2_1+8] = m_SpecialDlg_2.m_t3_78;
		}break;
	}
}
void CKMT_Dlg::SavePressSpecial(int nTab)
{
	m_pData[ARR_2] = m_type_3;
	switch(m_type_3)
	{
		case 1:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_1.m_t3_0;
			m_pData[ARR_2_1+1] = m_SpecialDlg_1.m_t3_1;
			m_pData[ARR_2_1+2] = m_SpecialDlg_1.m_t3_2;
			m_pData[ARR_2_1+3] = m_SpecialDlg_1.m_t3_3;
		}break;
		case 2:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_1.m_t3_11;
			m_pData[ARR_2_1+1] = m_SpecialDlg_1.m_t3_12;
			m_pData[ARR_2_1+2] = m_SpecialDlg_1.m_t3_10;
			m_pData[ARR_2_1+3] = m_SpecialDlg_1.m_t3_13;
			m_pData[ARR_2_1+4] = m_SpecialDlg_1.m_t3_14;
		}break;
		case 3:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_1.m_t3_20;
			m_pData[ARR_2_1+1] = m_SpecialDlg_1.m_t3_21;
			m_pData[ARR_2_1+2] = m_SpecialDlg_1.m_t3_22;
			m_pData[ARR_2_1+3] = m_SpecialDlg_1.m_t3_23;
			m_pData[ARR_2_1+4] = m_SpecialDlg_1.m_t3_24;
		}break;
		case 4:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_1.m_t3_30;
			m_pData[ARR_2_1+1] = m_SpecialDlg_1.m_t3_31;
			m_pData[ARR_2_1+2] = m_SpecialDlg_1.m_t3_32;
		}break;
		case 5:
		{
			m_pData[ARR_2_1] = m_SpecialDlg_1.m_t3_50;
			m_pData[ARR_2_1+1] = m_SpecialDlg_1.m_t3_51;
			m_pData[ARR_2_1+2] = m_SpecialDlg_1.m_t3_52;
			m_pData[ARR_2_1+3] = m_SpecialDlg_1.m_t3_53;
			m_pData[ARR_2_1+4] = m_SpecialDlg_1.m_t3_54;
		}break;
		case 6:
		{
			CString str,sang,srad;
			str = m_SpecialDlg_1.m_str;
			AfxExtractSubString( sang , str, 0, '/' );
			AfxExtractSubString( srad , str, 1, '/' );
			m_pData[ARR_2_1] = m_SpecialDlg_1.m_t3_40;
			m_pData[ARR_2_1+1] = m_SpecialDlg_1.m_t3_41;
			m_pData[ARR_2_1+2] = m_SpecialDlg_1.m_t3_42;
			m_pData[ARR_2_1+3] = m_SpecialDlg_1.m_t3_43;
			m_pData[ARR_2_1+4] = _wtof(sang);
			m_pData[ARR_2_1+5] = _wtof(srad);
		}break;
	}
}

void CKMT_Dlg::SavePress(int nTab)
{
	m_pData[ARR_2] = m_type_3;
	switch(m_type_3)
	{
		case 1:
		{
			m_pData[ARR_2_1] = m_GeneralDlg.m_t3_0;
		}break;
		case 2:
		{
			m_pData[ARR_2_1] = m_GeneralDlg.m_t3_1;
		}break;
		case 3:
		{
			m_pData[ARR_2_1] = m_GeneralDlg.m_t3_2;
			m_pData[ARR_2_1+1] = m_GeneralDlg.m_t3_3;
		}break;
		case 4:
		{
			m_pData[ARR_2_1] = m_GeneralDlg.m_t3_4;
			m_pData[ARR_2_1+1] = m_GeneralDlg.m_t3_5;
			m_pData[ARR_2_1+2] = m_GeneralDlg.m_t3_6;
			m_pData[ARR_2_1+3] = m_GeneralDlg.m_t3_11;
		}break;
		case 5:
		{
			m_pData[ARR_2_1] = m_GeneralDlg.m_t3_7;
			m_pData[ARR_2_1+1] = m_GeneralDlg.m_t3_8;
			m_pData[ARR_2_1+2] = m_GeneralDlg.m_t3_9;
			m_pData[ARR_2_1+3] = m_GeneralDlg.m_t3_10;
			m_pData[ARR_2_1+4] = m_GeneralDlg.m_t3_12;
		}break;
	}
}

CString CKMT_Dlg::RemoveSlash(CString strOrg)
{
	CString str;
	int cnt = strOrg.Find('/');
	if(cnt > 0)
	{
		str = strOrg.Left(cnt);
	}
	else
		str = strOrg;
	return str;
}

void CKMT_Dlg::OnClickedLoadDataKmt()
{
	CString str =_T("KMDigi files(*.htms)|*.htms||");
	CString ext = _T(".htms");
	CString strfile;
	CFileDialog dlg(TRUE, ext, strfile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
	if(dlg.DoModal() == IDOK)
	{
	  FILE * infile;
		if((infile = _tfopen( dlg.GetPathName() , _T("rt") )) == NULL )
		{
			CString sTemp;
			sTemp.Format(_T("%s not opend)"),dlg.GetPathName());
			AfxMessageBox(sTemp);
			return ;
		}
		int cnt = 0;
		char linbuf[1024];
		CString str;
		CStringArray strArray;
		strArray.SetSize(50);
		do
		{
			fgets(linbuf,1024,infile);
			str = linbuf;
			strArray[cnt++] = str;
		}while (!feof(infile));
		fclose(infile);
		str = strArray[POSI_PRESS];
		m_type_0 = _ttoi(str);
		m_Group_0.SetRadio(m_type_0);
		if(m_type_0 == 1)
		{
				str = strArray[POSI_PRESS+1];
				m_t1_0 = _ttof(str);
				str = strArray[POSI_PRESS+2];
				m_t1_1 = _ttof(str);
				str = strArray[POSI_PRESS+3];
				m_t1_2 = _ttof(str);

				str = strArray[POSI_SHARE+1];
				m_3_0 = _ttof(str);
				str = strArray[POSI_SHARE+2];
				m_3_1 = _ttof(str);
				str = strArray[POSI_SHARE+3];
				m_3_2 = _ttof(str);
				str = strArray[POSI_SHARE+4];
				m_3_3 = _ttof(str);

				m_Org = m_t1_2;
				m_pData[ARR_0_A] = m_t1_0;
				m_pData[ARR_0_B] = m_t1_1;
				m_pData[ARR_0_ORG] = m_t1_2;

				m_pData[ARR_0_SHARE_A] = m_pData[ARR_0_B] - m_3_0;
				m_pData[ARR_0_SHARE_B] = m_3_1;
				m_pData[ARR_0_SHARE_C] = m_3_2;
				m_pData[ARR_0_SHARE_D] = m_3_3;

		}
		else
		{
				str = strArray[POSI_PRESS+1];
				m_1_0 = _ttof(str);
				str = strArray[POSI_PRESS+2];
				m_1_1 = _ttof(str);
				str = strArray[POSI_PRESS+3];
				m_1_2 = _ttof(str);
				str = strArray[POSI_PRESS+4];
				m_1_3 = _ttof(str);
				str = strArray[POSI_PRESS+5];
				m_1_4 = _ttof(str);

				str = strArray[POSI_SHARE+1];
				m_3_10 = _ttof(str);
				str = strArray[POSI_SHARE+2];
				m_3_11 = _ttof(str);
				str = strArray[POSI_SHARE+3];
				m_3_12 = _ttof(str);
				str = strArray[POSI_SHARE+4];
				m_3_13 = _ttof(str);

				m_pData[ARR_0_A] = m_1_0;
				m_pData[ARR_0_B] = m_1_1;
				m_pData[ARR_0_C] = m_1_2;
				m_pData[ARR_0_D] = m_1_3;
				m_pData[ARR_0_ORG] = m_1_4;

				m_pData[ARR_0_SHARE_A] = m_pData[ARR_0_B] - m_3_10;
				m_pData[ARR_0_SHARE_B] = m_3_11;
				m_pData[ARR_0_SHARE_C] = m_3_12;
				m_pData[ARR_0_SHARE_D] = m_3_13;
				m_Org = m_1_4;
		}

		str = strArray[POSI_TERMINAL];
//		str = RemoveSlash(str);
		m_type_1 = _ttoi(str);
		m_Group_1.SetRadio(m_type_1);
		switch(m_type_1)
		{
		case 2:
		{ // height
			str = strArray[POSI_TERMINAL+1];
			m_t2_2 = _ttof(str);
			str = strArray[POSI_TERMINAL+2];
			m_t2_3 = _ttof(str);
			str = strArray[POSI_TERMINAL+3];
			m_t2_4 = _ttof(str);
			m_pData[ARR_1_HT] = m_t2_2;
			m_pData[ARR_1_ANG] = m_t2_3;
			m_pData[ARR_1_WD] = m_t2_4;
		}break;
		case 3:
		{ // height
			str = strArray[POSI_TERMINAL+1];
			m_2_0 = _ttof(str);
			str = strArray[POSI_TERMINAL+2];
			m_2_1 = _ttof(str);
			str = strArray[POSI_TERMINAL+3];
			m_2_2 = _ttof(str);
			str = strArray[POSI_TERMINAL+4];
			m_2_3 = _ttof(str);
			m_pData[ARR_1_HT] = m_2_0;
			m_pData[ARR_1_ANG] = m_2_1;
			m_pData[ARR_1_WD] = m_2_2;
			m_pData[ARR_1_FIL] = m_2_3;
		}break;
		case 4:
		{
			str = strArray[POSI_TERMINAL+1];
			m_t2_0 = _ttof(str);
			str = strArray[POSI_TERMINAL+2];
			m_t2_1 = _ttof(str);
			m_pData[ARR_1_HT] = m_t2_0;
			m_pData[ARR_1_ANG] = m_t2_1;
		}break;
		}
		OnGroup_0();
		OnGroup_1();

		str = strArray[POSI_FORM+1];
		m_nNoTab = _ttoi(str);
		m_nNoTab--;

		str = strArray[POSI_FORM+2];
		m_type_2 = _ttoi(str);
		switch(m_nNoTab)
		{
			case 0:  
			{
				m_GeneralDlg.m_Group_0.SetRadio(m_type_2);
				switch(	m_type_2)
				{
						case 1:
						{
							str = strArray[POSI_FORM+3];
							m_GeneralDlg.m_t3_0 = _ttof(str); 
						}break;
						case 2:
						{
							str = strArray[POSI_FORM+3];
							m_GeneralDlg.m_t3_1 = _ttof(str);
						}break;
						case 3:
						{
							str = strArray[POSI_FORM+3];
							m_GeneralDlg.m_t3_2 = _ttof(str);
							str = strArray[POSI_FORM+4];
							m_GeneralDlg.m_t3_3 = _ttof(str);
						}break;
						case 4:
						{
							m_GeneralDlg.m_t3_11 = _ttof(str);
						}break;
						case 5:
						{
							m_GeneralDlg.m_t3_12 = _ttof(str);
						}break;
				}
				SavePress(0);
				m_GeneralDlg.UpdateData(FALSE);
				m_GeneralDlg.OnGroup_2();
			}break;
			case 1:  
			{
				m_SpecialDlg_1.m_Group_0.SetRadio(m_type_2);
				switch(	m_type_2)
				{
					case 1:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_1.m_t3_2 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_1.m_t3_0 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_1.m_t3_1 = _ttof(str);
						str = strArray[POSI_FORM+6];
						m_SpecialDlg_1.m_t3_3 = _ttof(str);
					}break;
					case 2:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_1.m_t3_10 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_1.m_t3_11 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_1.m_t3_12 = _ttof(str);
						str = strArray[POSI_FORM+6];
						m_SpecialDlg_1.m_t3_13 = _ttof(str);
						str = strArray[POSI_FORM+7];
						m_SpecialDlg_1.m_t3_14 = _ttof(str);
					}break;
					case 3:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_1.m_t3_24 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_1.m_t3_20 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_1.m_t3_21 = _ttof(str);
						str = strArray[POSI_FORM+6];
						m_SpecialDlg_1.m_t3_22 = _ttof(str);
						str = strArray[POSI_FORM+7];
						m_SpecialDlg_1.m_t3_23= _ttof(str);
					}break;
					case 4:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_1.m_t3_30 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_1.m_t3_31 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_1.m_t3_32 = _ttof(str);
						str = strArray[POSI_FORM+6];
						m_SpecialDlg_1.m_t3_22 = _ttof(str);
					}break;
					case 5:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_1.m_t3_50 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_1.m_t3_51 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_1.m_t3_52 = _ttof(str);
						str = strArray[POSI_FORM+6];
						m_SpecialDlg_1.m_t3_53 = _ttof(str);
						str = strArray[POSI_FORM+7];
						m_SpecialDlg_1.m_t3_54= _ttof(str);
					}break;
					case 6:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_1.m_t3_40 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_1.m_t3_41 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_1.m_t3_42 = _ttof(str);
						str = strArray[POSI_FORM+6];
						m_SpecialDlg_1.m_t3_43 = _ttof(str);
						str =  strArray[POSI_FORM+7];
						m_SpecialDlg_1.m_str = str;
					}break;
				}
				SavePressSpecial(0);
				m_SpecialDlg_1.UpdateData(FALSE);
				m_SpecialDlg_1.OnGroup_2();
			}break;
			case 2:  // tab
			{
				m_SpecialDlg_2.m_Group_2.SetRadio(m_type_2);
				switch(	m_type_2)
				{
					case 1:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_2.m_t3_0 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_2.m_t3_1 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_2.m_t3_2 = _ttof(str);
					}break;
					case 2:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_2.m_t3_11 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_2.m_t3_12= _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_2.m_t3_13 = _ttof(str);
					}break;
					case 7:
					{
						str = strArray[POSI_FORM+3];
						m_SpecialDlg_2.m_t3_70 = _ttof(str);
						str = strArray[POSI_FORM+4];
						m_SpecialDlg_2.m_t3_71 = _ttof(str);
						str = strArray[POSI_FORM+5];
						m_SpecialDlg_2.m_t3_72 = _ttof(str);
						str = strArray[POSI_FORM+6];
						m_SpecialDlg_2.m_t3_73 = _ttof(str);
						str = strArray[POSI_FORM+7];
						m_SpecialDlg_2.m_t3_74 = _ttof(str);
						str = strArray[POSI_FORM+8];
						m_SpecialDlg_2.m_t3_75 = _ttof(str);
						str = strArray[POSI_FORM+9];
						m_SpecialDlg_2.m_t3_76 = _ttof(str);
						str = strArray[POSI_FORM+10];
						m_SpecialDlg_2.m_t3_77 = _ttof(str);
						str = strArray[POSI_FORM+11];
						m_SpecialDlg_2.m_t3_78 = _ttof(str);
					}break;
				}
				SavePressSpecial2(0);
				m_SpecialDlg_2.UpdateData(FALSE);
				m_SpecialDlg_2.OnGroup_2();
			}break;
		}
		m_Tab.SetCurFocus(m_nNoTab);
		m_Tab.RedrawWindow();
	}
	UpdateData(FALSE);
}

/*
	switch(m_type_0)
	{
		case 1:
		{
			m_pData[ARR_0_A] = m_t1_0;
			m_pData[ARR_0_B] = m_t1_1;

			m_pData[ARR_0_SHARE_A] = m_pData[ARR_0_B] - m_3_0;
			m_pData[ARR_0_SHARE_B] = m_3_1;
			m_pData[ARR_0_SHARE_C] = m_3_2;
			m_pData[ARR_0_SHARE_D] = m_3_3;

			m_pData[ARR_0_ORG] = m_t1_2;
			m_Org = m_t1_2;
		}break;
		case 2:
		{
			m_pData[ARR_0_A] = m_1_0;
			m_pData[ARR_0_B] = m_1_1;
			m_pData[ARR_0_C] = m_1_2;
			m_pData[ARR_0_D] = m_1_3;

			m_pData[ARR_0_SHARE_A] = m_pData[ARR_0_B] - m_3_10;
			m_pData[ARR_0_SHARE_B] = m_3_11;
			m_pData[ARR_0_SHARE_C] = m_3_12;
			m_pData[ARR_0_SHARE_D] = m_3_13;

			m_pData[ARR_0_ORG] = m_t1_2;
			m_Org = m_1_4;
		}break;
	}
	m_pData[ARR_1] = m_type_1;
	switch(m_type_1)
	{
		case 2:
		{ // terminal
			m_pData[ARR_1_HT] = m_t2_2;
			m_pData[ARR_1_ANG] = m_t2_3;
			m_pData[ARR_1_WD] = m_t2_4;
		}break;
		case 3:
		{ // terminal
			m_pData[ARR_1_HT] = m_2_0;
			m_pData[ARR_1_ANG] = m_2_1;
			m_pData[ARR_1_WD] = m_2_2;
			m_pData[ARR_1_FIL] = m_2_3;
		}break;
		case 4:
		{
			m_pData[ARR_1_HT] = m_t2_0;
			m_pData[ARR_1_ANG] = m_t2_1;
		}break;
	}
	OnSetMode((WPARAM)m_nNoTab,(LPARAM)m_nNoTab);
*/
#if 0
void CKMT_Dlg::OnClickedLoadDataKmt()
{
	// TODO: Add your control notification handler code here.
	CString str =_T("KMDigi files(*.htms)|*.htms||");
	CString ext = _T(".htms");
	CString strfile;
	CFileDialog dlg(TRUE, ext, strfile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
	if(dlg.DoModal() == IDOK)
	{
	  FILE * infile;
		if((infile = _tfopen( dlg.GetPathName() , _T("rt") )) == NULL )
		{
			CString sTemp;
			sTemp.Format(_T("%s not opend)"),dlg.GetPathName());
			AfxMessageBox(sTemp);
			return ;
		}
		CString str;
		int mode = 0;
		int cnt = 0;
		char linbuf[1024];
		do
		{
			fgets(linbuf,1024,infile);
			str = linbuf;
			switch(mode)
			{
				case 0:
				{
					switch(cnt)
					{
					  case 0:
						{
							m_type_0 = _ttoi(str);
							m_Group_0.SetRadio(m_type_0);
						}break;
					  case 1:
						{
							if(m_type_0 == 1)
								m_t1_0 = _ttof(str);
							else
								m_1_0 = _ttof(str);
						}break;
					  case 2:
						{
							if(m_type_0 == 1)
								m_t1_1 = _ttof(str);
							else
								m_1_1 = _ttof(str);
						}break;
					  case 3:
						{
							if(m_type_0 == 1)
								m_t1_2 = _ttof(str);
							else
								m_1_2 = _ttof(str);
						}break;
					  case 4:
						{
							if(m_type_0 == 2)
								m_1_3 = _ttof(str);
						}break;
					  case 5:
						{
							if(m_type_0 == 2)
								m_1_4 = _ttof(str);
							mode = 1;
							cnt = -1;
						}break;
					}
				}break;
				case 1:
				{
					switch(cnt)
					{
					  case 0:
						{
							m_type_1 = _ttoi(str);
							m_Group_1.SetRadio(m_type_1);
						}break;
					  case 1:
						{
							if(m_type_1 == 2)
								m_t2_2 = _ttof(str);
							else if(m_type_1 == 3)
								m_2_0 = _ttof(str);
							else if(m_type_1 == 4)
								m_t2_0 = _ttof(str);
						}break;
					  case 2:
						{
							if(m_type_1 == 2)
								m_t2_3 = _ttof(str);
							else if(m_type_1 == 3)
								m_2_1 = _ttof(str);
							else if(m_type_1 == 4)
								m_t2_1 = _ttof(str);
						}break;
					  case 3:
						{
							if(m_type_1 == 2)
								m_t2_4 = _ttof(str);
							else if(m_type_1 == 3)
								m_2_2 = _ttof(str);
							else if(m_type_1 == 4)
								m_t2_2 = _ttof(str);
							cnt = -1;
							mode = 2;
						}break;
					}
				}break;
				case 2:
				{
					switch(cnt)
					{
					  case 0:
						{
							m_type_2 = _ttoi(str);
						}break;
						case 6:m_3_0 = _ttof(str);break;
						case 7:m_3_1 = _ttof(str);break;
						case 8:m_3_2 = _ttof(str);break;
						case 9:m_3_3 = _ttof(str);break;
						case 1:
						{
							if(m_type_2 == 1)
								m_GeneralDlg.m_t3_0 = _ttof(str);
							else if(m_type_2 == 2)
								m_GeneralDlg.m_t3_1 = _ttof(str);
							else if(m_type_2 == 3)
								m_GeneralDlg.m_t3_2 = _ttof(str);
							else if(m_type_2 == 4)
								m_GeneralDlg.m_t3_11 = _ttof(str);
							else if(m_type_2 == 5)
								m_GeneralDlg.m_t3_12 = _ttof(str);
						}break;
						case 2:
						{
							if(m_type_2 == 3)
								m_GeneralDlg.m_t3_3 = _ttof(str);
							else if(m_type_2 == 4)
								m_GeneralDlg.m_t3_4 = _ttof(str);
							else if(m_type_2 == 5)
								m_GeneralDlg.m_t3_7 = _ttof(str);
						}break;
						case 3:
						{
							if(m_type_2 == 4)
								m_GeneralDlg.m_t3_5 = _ttof(str);
							else if(m_type_2 == 5)
								m_GeneralDlg.m_t3_8 = _ttof(str);
						}break;
						case 4:
						{
							if(m_type_2 == 4)
								m_GeneralDlg.m_t3_6 = _ttof(str);
							else if(m_type_2 == 5)
								m_GeneralDlg.m_t3_9 = _ttof(str);
						}break;
						case 5:
						{
							if(m_type_2 == 5)
								m_GeneralDlg.m_t3_10 = _ttof(str);
						}break;
					}
				}break;
			}
			cnt++;
		}while (!feof(infile));
		fclose(infile);
		OnGroup_0();
		OnGroup_1();
	}
	UpdateData(FALSE);
}
#endif
