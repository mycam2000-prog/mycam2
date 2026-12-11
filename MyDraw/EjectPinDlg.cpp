// EjectPinDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"

#include "global_draw.h"

#include "EjectPinDlg.h"
#include "afxdialogex.h"

#include "dib.h"
#include "dibpal.h"

// CEjectPinDlg 대화 상자입니다.
IMPLEMENT_DYNAMIC(CEjectPinDlg, CDialogEx)

CEjectPinDlg::CEjectPinDlg(CWireData * pInfor,CWnd* pParent /*=NULL*/)
	: CDialogEx(CEjectPinDlg::IDD, pParent), m_pInfo(pInfor)
{
}

CEjectPinDlg::~CEjectPinDlg()
{
}

void CEjectPinDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EJECT_BUTTOM, m_dButtom);
	DDX_Text(pDX, IDC_EJECT_LEFT, m_dLeft);
	DDX_Text(pDX, IDC_EJECT_RIGHT, m_dRight);
	DDX_Text(pDX, IDC_EJECT_DIST_ST, m_dDist_st);
	DDX_Text(pDX, IDC_EJECT_ANGLE, m_dAngle);
	DDX_Text(pDX, IDC_EJECT_ANGLE_HT, m_dAngle_ht);
	DDX_Radio(pDX, IDC_EJT_1, m_nMode);
	DDX_Text(pDX, IDC_EJECT_DIST_LAND, m_dDist_land);
	DDX_Check(pDX, IDC_APP_LAND_RVS, m_bAppRvs);
	DDX_Text(pDX, IDC_EJECT_APP, m_dApp);
}


BEGIN_MESSAGE_MAP(CEjectPinDlg, CDialogEx)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDOK, &CEjectPinDlg::OnBnClickedOk)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_EJT_1, IDC_EJT_3, OnClickedEjt1)
	ON_EN_KILLFOCUS(IDC_EJECT_APP, &CEjectPinDlg::OnKillfocusEjectApp)
	ON_EN_KILLFOCUS(IDC_EJECT_LEFT, &CEjectPinDlg::OnKillfocusEjectLeft)
END_MESSAGE_MAP()


// CEjectPinDlg 메시지 처리기입니다.


void CEjectPinDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CDIB dib;
	CDIBPal pal;
	CString sFile[3];
	sFile[0] = _T("eject-1.bmp");
	sFile[1] = _T("eject-2.bmp");
	sFile[2] = _T("eject-3.bmp");
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);

	CFile file;
	if(file.Open(strPath+"bmp\\"+sFile[m_nMode], CFile::modeRead))
	{
		file.Close();
		CFile file(strPath+"bmp\\"+sFile[m_nMode], CFile::modeRead);
		dib.Load(&file);
		pal.Create(&dib);
		dc.SelectPalette(&pal, FALSE);
		dc.RealizePalette();
	  dib.Draw(&dc, 70, 50);
	}
	else
		AfxMessageBox(_T("File not found") + strPath+"bmp\\"+sFile[m_nMode]);

}


BOOL CEjectPinDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	if(m_pInfo)
	{
		m_dApp = m_pInfo->GetEjectAngle_0();
		m_dLeft = m_pInfo->GetEjectAngle_1();
		m_dButtom = m_pInfo->GetEjectAngle_2();
		m_dRight = m_pInfo->GetEjectAngle_3();
		m_dDist_st = m_pInfo->GetEjectLength_st();
		m_dDist_land = m_pInfo->GetEjectLength_Land();
		m_dAngle_ht = m_pInfo->GetEjectAngle_ht();
		m_dAngle = m_pInfo->GetEjectAngle_Second();
		m_nMode = m_pInfo->GetEjectMode();
		m_bAppRvs = m_pInfo->GetEjectPin_LandApp();
	}
	else
	{
		m_dApp = g_pWireSetInfor->GetEjectAngle_0();
		m_dLeft = g_pWireSetInfor->GetEjectAngle_1();
		m_dButtom = g_pWireSetInfor->GetEjectAngle_2();
		m_dRight = g_pWireSetInfor->GetEjectAngle_3();
		m_dDist_st = g_pWireSetInfor->GetEjectLength_st();
		m_dDist_land = g_pWireSetInfor->GetEjectLength_Land();
		m_dAngle_ht = g_pWireSetInfor->GetEjectAngle_ht();
		m_dAngle = g_pWireSetInfor->GetEjectAngle_Second();
		m_nMode = g_pWireSetInfor->GetEjectMode();
		m_bAppRvs = g_pWireSetInfor->GetEjectPin_LandApp();
	}
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
void CEjectPinDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	if(m_pInfo)
	{
		m_pInfo->SetEjectAngle_0(m_dApp);
		m_pInfo->SetEjectAngle_1(m_dLeft);
		m_pInfo->SetEjectAngle_2(m_dButtom);
		m_pInfo->SetEjectAngle_3(m_dRight);
		m_pInfo->SetEjectLength_st(m_dDist_st);
		m_pInfo->SetEjectLength_Land(m_dDist_land);
		m_pInfo->SetEjectAngle_ht(m_dAngle_ht);
		m_pInfo->SetEjectAngle_Second(m_dAngle);
		m_pInfo->SetEjectMode(m_nMode);
		m_pInfo->SetEjectPin_LandApp(m_bAppRvs);
	}
	else
	{
		g_pWireSetInfor->SetEjectAngle_0(m_dApp);
		g_pWireSetInfor->SetEjectAngle_1(m_dLeft);
		g_pWireSetInfor->SetEjectAngle_2(m_dButtom);
		g_pWireSetInfor->SetEjectAngle_3(m_dRight);
		g_pWireSetInfor->SetEjectLength_st(m_dDist_st);
		g_pWireSetInfor->SetEjectLength_Land(m_dDist_land);
		g_pWireSetInfor->SetEjectAngle_ht(m_dAngle_ht);
		g_pWireSetInfor->SetEjectAngle_Second(m_dAngle);
		g_pWireSetInfor->SetEjectMode(m_nMode);
		g_pWireSetInfor->SetEjectPin_LandApp(m_bAppRvs);
	}
	CDialogEx::OnOK();
}


void CEjectPinDlg::OnClickedEjt1(UINT ID)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	OnPaint();
	Invalidate();
}

void CEjectPinDlg::OnKillfocusEjectApp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
  m_dButtom = -m_dApp;
	UpdateData(FALSE);
}
//

void CEjectPinDlg::OnKillfocusEjectLeft()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	m_dRight = -m_dLeft;
	UpdateData(FALSE);
}

