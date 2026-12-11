// PunchIns.cpp : implementation file.
//

#include "stdafx.h"
#include "PunchInsDlg.h"
#include "afxdialogex.h"

#include "global_wire.h"
#include "../mydraw/global_draw.h"

// CPunchIns dialog.

IMPLEMENT_DYNAMIC(CPunchInsDlg, CDialogEx)

CPunchInsDlg::CPunchInsDlg(CWireData * pInfor,CWnd* pParent /*=NULL*/)
	: CDialogEx(CPunchInsDlg::IDD, pParent),m_pInfor(pInfor)
{

	m_dJoinLng = 0.0;
	m_dOffLng = 0.0;
	m_dPauselng = 0.0;
	m_nSqcNo = 1;
	m_sApp2nd = _T("");
	m_sApp3rd = _T("");
	m_sUserSqr = _T("");
	m_dlng_remain = m_dlng_bridge = 0.0;
	m_lngNormal = 0.0;
	m_bLeave = FALSE;
	m_bRetract = 2;
	m_dlng_remain = m_dlng_remainNor = 0.;
//	m_bSameApp = TRUE;
//	m_bStartPoint = TRUE;
	m_bSameApp = AfxGetApp()->GetProfileInt(_T("INITIAL"), _T("BRIDGE_APP_SAME"),1);
	m_bStartPoint = AfxGetApp()->GetProfileInt(_T("INITIAL"), _T("BRIDGE_ST_POINT"),1);
//	m_dlng_remainNor = _ttof(str);
}

CPunchInsDlg::~CPunchInsDlg()
{
}

void CPunchInsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_JOIN_LNG, m_dJoinLng);
	DDX_Text(pDX, IDC_OFFSET_LNG, m_dOffLng);
	DDX_Text(pDX, IDC_PAUSE, m_dPauselng);
	DDX_Radio(pDX, IDC_RAD_SQCALL, m_nSqcNo);
	DDX_Text(pDX, IDC_EDT_APP_ELE2, m_sApp2nd);
	DDX_Text(pDX, IDC_EDT_APP_ELE3, m_sApp3rd);
	DDX_Text(pDX, IDC_LNG_APP_ELE2, m_App2Lng);
	DDX_Text(pDX, IDC_LNG_APP_ELE3, m_App3Lng);
	DDX_Radio(pDX, IDC_STOP_RETRACT, m_bRetract);
	DDX_Text(pDX, IDC_REMAIN, m_dlng_bridge);
	DDX_Text(pDX, IDC_TOL, m_dlng_remain);
	DDX_Text(pDX, IDC_TOL_NORMAL, m_dlng_remainNor);
	DDX_Text(pDX, IDC_REMAIN_NOR, m_slngNormal);
	DDX_Check(pDX, IDC_PUNINS_ONE, m_bLeave);
	DDX_Check(pDX, IDC_APPLY, m_bApply);
	DDX_Check(pDX, IDC_APP_2ND, m_b2ndCnd);
	DDX_Check(pDX, IDC_APPROACH_TYPE, m_bSameApp);
	DDX_Check(pDX, IDC_APPROACH_TYPE2, m_bStartPoint);
	DDX_Check(pDX, IDC_CLICK, m_bClickMouse);
}


BEGIN_MESSAGE_MAP(CPunchInsDlg, CDialogEx)
	ON_BN_CLICKED(IDC_APPLY, &CPunchInsDlg::OnClickedApply)
	ON_COMMAND(IDC_RAD_SQCONE, &CPunchInsDlg::OnRadSqcone)
	ON_BN_CLICKED(IDC_RAD_SQCALL, &CPunchInsDlg::OnClickedRadSqcall)
	ON_COMMAND(IDC_RAD_SQCONE2, &CPunchInsDlg::OnRadSqcone2)
	ON_BN_CLICKED(IDC_APP_2ND, &CPunchInsDlg::OnClickedApp2nd)
	ON_BN_CLICKED(IDOK, &CPunchInsDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_CLICK, &CPunchInsDlg::OnClickedClick)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CPunchIns message handlers.


BOOL CPunchInsDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	double lng;
	// TODO:  Add extra initialization here.
	m_dJoinLng = m_pInfor->GetLengthPunchJoinDist();
	m_dJoinLng = ROUNDING(m_dJoinLng,3);
	m_bApply = m_pInfor->IsPunchApplyOffset();
	m_dOffLng = m_pInfor->GetLengthPunchOffsetDist();
	m_dOffLng = ROUNDING(m_dOffLng,3);
	m_b2ndCnd= m_pInfor->IsApp2nd();
	m_bRetract = m_pInfor->GetCodeBefor_Rct();
	m_dlng_bridge = m_pInfor->GetRctExtLength(0);
	m_dlng_remain = m_pInfor->GetLengthBridge();
	m_slngNormal = m_pInfor->GetStrRctractNormal(0);
	int no = m_pInfor->GetCutNoGrid();
	m_dlng_remainNor = m_pInfor->GetRctNorLength(no-1);
//	CString str;
//	str = AfxGetApp()->GetProfileString(_T("INITIAL"), _T("BRIDGE_ADD_NOR"),_T("0.5"));
//	m_dlng_remainNor = _ttof(str);
	m_dPauselng = m_pInfor->GetPauseLength();
	m_sApp2nd = m_pInfor->GetElec2ndCondition();
	m_sApp3rd = m_pInfor->GetElec3rdCondition();
	BOOL rt;
	lng = m_pInfor->GetLength2ndCondition(2,rt);
	m_App2Lng.Format(_T("%0.2f"),lng);
	g_RemoveTail_Zero_Str(m_App2Lng);
	if(rt == TRUE)
		m_App2Lng = m_App2Lng + _T("T");

	lng = m_pInfor->GetLength2ndCondition(3,rt);
	m_App3Lng.Format(_T("%0.2f"),lng);
	g_RemoveTail_Zero_Str(m_App3Lng);
	if(rt == TRUE)
		m_App3Lng = m_App3Lng + _T("T");

	GetDlgItem(IDC_OFFSET_LNG)->EnableWindow(m_bApply);
	GetDlgItem(IDC_JOIN_LNG)->EnableWindow(m_bApply);
	m_nSqcNo = m_pInfor->GetSequenceMode();

	GetDlgItem(IDC_EDT_APP_ELE2)->EnableWindow(m_b2ndCnd);
	GetDlgItem(IDC_EDT_APP_ELE3)->EnableWindow(m_b2ndCnd);
	GetDlgItem(IDC_LNG_APP_ELE2)->EnableWindow(m_b2ndCnd);
	GetDlgItem(IDC_LNG_APP_ELE3)->EnableWindow(m_b2ndCnd);
	GetDlgItem(IDC_REMAIN)->EnableWindow(m_bClickMouse^1);
//	pWnd = GetDlgItem(IDC_APP_2ND);
//	((CButton*)pWnd)->SetCheck(m_b2ndCnd);

	UpdateData(FALSE);

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CPunchInsDlg::OnClickedApply()
{
	// TODO: Add your control notification handler code here.
	m_bApply ^= 1;
	UpdateData(TRUE);
	GetDlgItem(IDC_OFFSET_LNG)->EnableWindow(m_bApply);
	GetDlgItem(IDC_JOIN_LNG)->EnableWindow(m_bApply);
	UpdateData(FALSE);
}


void CPunchInsDlg::OnRadSqcone()
{
	// TODO: Add your command handler code here.
	m_nSqcNo = 1;
}


void CPunchInsDlg::OnClickedRadSqcall()
{
	// TODO: Add your control notification handler code here.
	m_nSqcNo = 0;
}


void CPunchInsDlg::OnRadSqcone2()
{
	// TODO: Add your command handler code here.
	m_nSqcNo = 2;
}


void CPunchInsDlg::OnClickedApp2nd()
{
	// TODO: Add your control notification handler code here.
	m_b2ndCnd ^= 1;
	UpdateData(TRUE);
	GetDlgItem(IDC_EDT_APP_ELE2)->EnableWindow(m_b2ndCnd);
	GetDlgItem(IDC_EDT_APP_ELE3)->EnableWindow(m_b2ndCnd);
	GetDlgItem(IDC_LNG_APP_ELE2)->EnableWindow(m_b2ndCnd);
	GetDlgItem(IDC_LNG_APP_ELE3)->EnableWindow(m_b2ndCnd);
	UpdateData(FALSE);
}

void CPunchInsDlg::OnClickedClick()
{
	// TODO: Add your control notification handler code here.
	m_bClickMouse ^= 1;
	UpdateData(TRUE);
	GetDlgItem(IDC_REMAIN)->EnableWindow(m_bClickMouse^1);
}

void CPunchInsDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	UpdateData(TRUE);
	AfxGetApp()->WriteProfileInt(_T("INITIAL"), _T("BRIDGE_APP_SAME"),m_bSameApp);
	AfxGetApp()->WriteProfileInt(_T("INITIAL"), _T("BRIDGE_ST_POINT"),m_bStartPoint);
	g_StrSlash2double(m_slngNormal,m_lngNormal,m_RadHole);
/*	CString str;
	str.Format(_T("%0.3f"),m_dlng_remainNor);
	g_RemoveTail_Zero_Str(str);
	AfxGetApp()->WriteProfileString(_T("INITIAL"), _T("BRIDGE_ADD_NOR"),str);
*/
	CDialogEx::OnOK();
}

void CPunchInsDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	CLangManager::DestroyInstance();
}
