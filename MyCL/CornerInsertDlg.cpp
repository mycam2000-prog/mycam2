// CornerInsertDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "CornerInsertDlg.h"
#include "afxdialogex.h"
#include "Global_wire.h"

// CCornerInsertDlg dialog.

IMPLEMENT_DYNAMIC(CCornerInsertDlg, CDialogEx)

CCornerInsertDlg::CCornerInsertDlg(int no,CWnd* pParent /*=NULL*/)
	: CDialogEx(CCornerInsertDlg::IDD, pParent),m_no(no)
{
	m_noType = 1;
	m_bSplit = FALSE;
}

CCornerInsertDlg::~CCornerInsertDlg()
{
}

void CCornerInsertDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GROUP, m_Group);
	DDX_Control(pDX, IDC_CONER_UNDER_CIR, m_Radio1);
	DDX_Control(pDX, IDC_CONER_ROUND, m_Radio2);
	DDX_Control(pDX, IDC_CONER_RECT, m_Radio3);
	DDX_Control(pDX, IDC_CONER_RECT_45, m_Radio4);
	DDX_Control(pDX, IDC_CONER_TRY, m_Radio5);
	DDX_Control(pDX, IDC_CONER_TXT, m_Radio6);
	DDX_Control(pDX, IDC_CONER_OFFSET, m_Radio7);
	DDX_Control(pDX, IDC_CONER_PERPENDI, m_Radio8);
	DDX_Control(pDX, IDC_CONER_STRIP, m_Radio9);
	DDX_Check(pDX, IDC_ALL_OFF, m_bSplit);

	DDX_Text(pDX, IDC_INS_0, m_strArr[0]);
	DDX_Text(pDX, IDC_INS_1, m_strArr[1]);
	DDX_Text(pDX, IDC_INS_2, m_strArr[2]);
	DDX_Text(pDX, IDC_INS_3, m_strArr[3]);
	DDX_Text(pDX, IDC_INS_4, m_strArr[4]);
	DDX_Text(pDX, IDC_INS_5, m_strArr[5]);
	DDX_Text(pDX, IDC_INS_6, m_strArr[6]);
	DDX_Text(pDX, IDC_INS_7, m_strArr[7]);
	DDX_Text(pDX, IDC_INS_8, m_strArr[8]);
	DDX_Text(pDX, IDC_INS_9, m_strArr[9]);
}


BEGIN_MESSAGE_MAP(CCornerInsertDlg, CDialogEx)
	ON_BN_CLICKED(IDC_GROUP, OnGroup)
	ON_BN_CLICKED(IDOK, &CCornerInsertDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_ALL_OFF, &CCornerInsertDlg::OnBnClickedAllOff)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CCornerInsertDlg message handlers.


BOOL CCornerInsertDlg::OnInitDialog()
{
	m_Radio1.LoadIcon(IDB_CORNER_CTRL,1,CSize(32,28));
	m_Radio2.LoadIcon(IDB_CORNER_CTRL,2,CSize(32,28));
	m_Radio3.LoadIcon(IDB_CORNER_CTRL,3,CSize(32,28));
	m_Radio4.LoadIcon(IDB_CORNER_CTRL,4,CSize(32,28));
	m_Radio5.LoadIcon(IDB_CORNER_CTRL,5,CSize(32,28));
	m_Radio6.LoadIcon(IDB_CORNER_CTRL,6,CSize(32,28));
	m_Radio7.LoadIcon(IDB_CORNER_CTRL,7,CSize(32,28));
	m_Radio8.LoadIcon(IDB_CORNER_CTRL,8,CSize(32,28));
	m_Radio9.LoadIcon(IDB_CORNER_CTRL,9,CSize(32,28));

	CDialogEx::OnInitDialog();
	// TODO:  Add extra initialization here.

	m_Tooltips.Create(this);
	m_Tooltips.Activate(TRUE);

	CString str;
	TCHAR szTemp[256];		// Raise limit of 255 char if needed.

	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_88,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_UNDER_CIR),str);

	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_89,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_RECT),str);
	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_90,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_RECT_45),str);
	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_91,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_TRY),str);
	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_92,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_TXT),str);
	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_93,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_ROUND),str);

	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_94,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_OFFSET),str);

	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_95,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_PERPENDI),str);

	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_96,szTemp,255);
	str = szTemp;
	m_Tooltips.AddTool(GetDlgItem(IDC_CONER_STRIP),str);

	unsigned int no_edit_id = IDC_INS_0;
	for(int i=0;i< 10;i++)
	{
		if(i >= m_no)
			GetDlgItem(no_edit_id+i)->EnableWindow(FALSE);
	}

	CWinApp *pApp = AfxGetApp();
	m_noType = pApp->GetProfileInt(_T("DEFAULT_VALUE"),_T("CL_INSERT_MODE"),1);
	m_bSplit = pApp->GetProfileInt(_T("DEFAULT_VALUE"),_T("CL_INSERT_SPLIT"),0);
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_1"),_T("-0.3/0.1"));
	m_strArr[0] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_2"),_T("-0.3/0.1"));
	m_strArr[1] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_3"),_T("-0.3/0.1"));
	m_strArr[2] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_4"),_T("-0.3/0.1"));
	m_strArr[3] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_5"),_T("-0.3/0.1"));
	m_strArr[4] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_6"),_T("-0.3/0.1"));
	m_strArr[5] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_7"),_T("-0.3/0.1"));
	m_strArr[6] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_8"),_T("-0.3/0.1"));
	m_strArr[7] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_9"),_T("-0.3/0.1"));
	m_strArr[8] = str;
	str = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_10"),_T("-0.3/0.1"));
	m_strArr[9] = str;

	::LoadString(g_hInstanceWire,(IDS_MESSAGE_CL_88-1+m_noType),szTemp,255);
	str = szTemp;
	GetDlgItem(IDC_MSG)->SetWindowText(str);

	UpdateData(FALSE);

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


BOOL CCornerInsertDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class.
	if( pMsg->message == WM_KEYDOWN )
	{
//		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE )
		if(pMsg->wParam == VK_RETURN)
		{
			if(GetDlgItem(IDOK)->m_hWnd!=pMsg->hwnd)
			{
				pMsg->wParam = VK_TAB;
			}
		}
	}

	if (m_hWnd)
	{
		m_Tooltips.RelayEvent(pMsg);
//		return CDialog::PreTranslateMessage(pMsg);
	}
//	return FALSE;
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CCornerInsertDlg::OnGroup() 
{
//m_sGroup1.Format("Hit Radio: %i",m_Group1.GetRadio());
	CString str;
	TCHAR szTemp[256];		// Raise limit of 255 char if needed.
	m_noType = 	m_Group.GetRadio();
	::LoadString(g_hInstanceWire,IDS_MESSAGE_CL_88-1+m_noType,szTemp,255);
	str = szTemp;
	
	GetDlgItem(IDC_MSG)->SetWindowText(str);
//	TRACE("CCornerInsertDlg::OnGroup() no = %d\n",m_noType);
}



void CCornerInsertDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	CDialogEx::OnOK();
	UpdateData(TRUE);

	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileInt(_T("DEFAULT_VALUE"),_T("CL_INSERT_MODE"),m_noType);
	pApp->WriteProfileInt(_T("DEFAULT_VALUE"),_T("CL_INSERT_SPLIT"),m_bSplit);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_1"),m_strArr[0]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_2"),m_strArr[1]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_3"),m_strArr[2]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_4"),m_strArr[3]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_5"),m_strArr[4]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_6"),m_strArr[5]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_7"),m_strArr[6]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_8"),m_strArr[7]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_9"),m_strArr[8]);
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CL_INSERT_10"),m_strArr[9]);

}


void CCornerInsertDlg::OnBnClickedAllOff()
{
	// TODO: Add your control notification handler code here.
}


void CCornerInsertDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: ?�기??메시지 처리�?코드�?추�??�니??
	CLangManager::DestroyInstance();
}
