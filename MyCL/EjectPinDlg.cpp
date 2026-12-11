// EjectPinDlg.cpp : implementation file.
//

#include "stdafx.h"

#include "../mydraw/global_draw.h"

#include "EjectPinDlg.h"
#include "afxdialogex.h"

#include "dib.h"
#include "dibpal.h"

// CEjectPinDlg dialog.
IMPLEMENT_DYNAMIC(CEjectPinDlg, CDialogEx)

CEjectPinDlg::CEjectPinDlg(CWireData * pInfor,CWireSetInfor * pInforOrg,CWnd* pParent /*=NULL*/)
	: CDialogEx(CEjectPinDlg::IDD, pParent), m_pInfo(pInfor),m_pInfoOrg(pInforOrg)
{
	m_bMouse = m_bApply = TRUE;
	m_dLandCle = 0.0;
}

CEjectPinDlg::~CEjectPinDlg()
{
}

void CEjectPinDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EJECT_BUTTOM, m_dButtom);
	DDX_Text(pDX, IDC_EJECT_LEFT, m_dLeft);
	DDX_Text(pDX, IDC_EJECT_DIST_ST, m_dDist_st);
	DDX_Text(pDX, IDC_EJECT_ANGLE, m_dAngle);
	DDX_Text(pDX, IDC_EJECT_ANGLE_HT, m_dAngle_ht);
	DDX_Radio(pDX, IDC_EJT_1, m_nMode);
	DDX_Text(pDX, IDC_EJECT_DIST_LAND, m_dDist_land);
	DDX_Text(pDX, IDC_EJECT_APP, m_dApp);
	DDX_Check(pDX, IDC_EJT_APPLY, m_bApply);
	DDX_Check(pDX, IDC_LAND_CLICK, m_bMouse);
	DDX_Text(pDX, IDC_EJECT_LAND_CLE, m_dLandCle);
}


BEGIN_MESSAGE_MAP(CEjectPinDlg, CDialogEx)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDOK, &CEjectPinDlg::OnBnClickedOk)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_EJT_1, IDC_EJT_3, OnClickedEjt1)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CEjectPinDlg message handlers.


void CEjectPinDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here.
	// Do not call CDialogEx::OnPaint() for painting messages.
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

BOOL CEjectPinDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE )
		{
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return TRUE;
		}
/*		else if((pMsg->wParam >= 0x31) || (pMsg->wParam <= 0x39))
		{
			int no = pMsg->wParam-0x31;
			m_nComboCutNo.SetCurSel(no);
			OnSelchangeComboCutno();
			return TRUE;
		}
*/
	}
	return CDialog::PreTranslateMessage(pMsg);
}


BOOL CEjectPinDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	if(m_pInfo)
	{
		m_dApp = m_pInfo->GetEjectAngle_0();
		m_dLeft = m_pInfo->GetEjectAppClearance();
		m_dButtom = m_pInfo->GetEjectSideClearance();
		m_dLandCle = m_pInfo->GetEjectLandClearance();
		m_dDist_st = m_pInfo->GetEject_lng_Pause();
		m_dDist_land = m_pInfo->GetEjectLength_Land();
		m_dAngle_ht = m_pInfo->GetTaperHt();//m_pInfo->GetEjectAngle_ht();
		m_dAngle = m_pInfo->GetTaperEndHt(); //GetEjectAngle_Second();
		m_nMode = m_pInfo->IsEjectPin_CutMode()-1;
//		m_bAppRvs = m_pInfo->GetEjectPin_LandApp();
	}
	else if(m_pInfoOrg)
	{
		m_dApp = m_pInfoOrg->GetEjectAngle_0();
		m_dLeft = m_pInfoOrg->GetEjectAppClearance();
		m_dButtom = m_pInfoOrg->GetEjectSideClearance();
		m_dLandCle = m_pInfoOrg->GetEjectLandClearance();
		m_dDist_st = m_pInfoOrg->GetEject_lng_Pause();
		m_dDist_land = m_pInfoOrg->GetEjectLength_Land();
		m_dAngle_ht = m_pInfoOrg->GetTaperHt();
		m_dAngle = m_pInfoOrg->GetTaperEndHt();
		m_nMode = m_pInfoOrg->IsEjectPin_CutMode()-1;
	}
	else 
	{
		m_dApp = g_GetWireSetInfor()->GetEjectAngle_0();
		m_dLeft = g_GetWireSetInfor()->GetEjectAppClearance();
		m_dButtom = g_GetWireSetInfor()->GetEjectSideClearance();
		m_dLandCle = g_GetWireSetInfor()->GetEjectLandClearance();
		m_dDist_st = g_GetWireSetInfor()->GetEject_lng_Pause();
		m_dDist_land = g_GetWireSetInfor()->GetEjectLength_Land();
		m_dAngle_ht = g_GetWireSetInfor()->GetTaperHt();
		m_dAngle = g_GetWireSetInfor()->GetTaperEndHt();
		m_nMode = g_GetWireSetInfor()->IsEjectPin_CutMode()-1;
//		m_bAppRvs = g_GetWireSetInfor()->GetEjectPin_LandApp();
	}
	if((m_nMode+1) == NO_EJECT_A)
	{
		GetDlgItem(IDC_EJECT_BUTTOM)->EnableWindow(FALSE);
		GetDlgItem(IDC_EJECT_LEFT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EJECT_DIST_ST)->EnableWindow(FALSE);
		GetDlgItem(IDC_EJECT_DIST_LAND)->EnableWindow(FALSE);
		GetDlgItem(IDC_EJECT_LAND_CLE)->EnableWindow(FALSE);
//		GetDlgItem(IDC_EJECT_BUTTOM)->EnableWindow(FALSE);
//		GetDlgItem(IDC_EJECT_BUTTOM)->EnableWindow(FALSE);
	}
	CString str;
	CWinApp *pApp = AfxGetApp();
	str = pApp->GetProfileString(_T("INITIAL"), _T("EJECT_0"),_T("0"));
	UpdateData(FALSE);

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}
void CEjectPinDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	UpdateData();
	if(m_pInfo)
	{
		m_pInfo->SetEjectAngle_0(m_dApp);
		m_pInfo->SetEjectAppClearance(m_dLeft);
		m_pInfo->SetEjectSideClearance(m_dButtom);
		m_pInfo->SetEjectLandClearance(m_dLandCle);
		m_pInfo->SetEject_lng_Pause(m_dDist_st);
		m_pInfo->SetEjectLength_Land(m_dDist_land);
		m_pInfo->SetTaperHt(m_dAngle_ht);
		m_pInfo->SetTaperEndHt(m_dAngle);
		m_pInfo->SetEjectMode(m_nMode);
//		m_pInfo->SetEjectPin_LandApp(m_bAppRvs);
	}
	else if(m_pInfoOrg)
	{
		m_pInfoOrg->SetEjectAngle_0(m_dApp);
		m_pInfoOrg->SetEjectAppClearance(m_dLeft);
		m_pInfoOrg->SetEjectSideClearance(m_dButtom);
		m_pInfoOrg->SetEjectLandClearance(m_dLandCle);
//		g_GetWireSetInfor()->SetEjectAngle_3(m_dRight);
		m_pInfoOrg->SetEject_lng_Pause(m_dDist_st);
		m_pInfoOrg->SetEjectLength_Land(m_dDist_land);
		m_pInfoOrg->SetTaperHt(m_dAngle_ht);
		m_pInfoOrg->SetTaperEndHt(m_dAngle);
		m_pInfoOrg->SetEjectMode(m_nMode);
	}
	else
	{
		g_GetWireSetInfor()->SetEjectAngle_0(m_dApp);
		g_GetWireSetInfor()->SetEjectAppClearance(m_dLeft);
		g_GetWireSetInfor()->SetEjectSideClearance(m_dButtom);
		g_GetWireSetInfor()->SetEjectLandClearance(m_dLandCle);
//		g_GetWireSetInfor()->SetEjectAngle_3(m_dRight);
		g_GetWireSetInfor()->SetEject_lng_Pause(m_dDist_st);
		g_GetWireSetInfor()->SetEjectLength_Land(m_dDist_land);
		g_GetWireSetInfor()->SetTaperHt(m_dAngle_ht);
		g_GetWireSetInfor()->SetTaperEndHt(m_dAngle);
		g_GetWireSetInfor()->SetEjectMode(m_nMode);
//		g_GetWireSetInfor()->SetEjectPin_LandApp(m_bAppRvs);
	}
	CDialogEx::OnOK();
}


void CEjectPinDlg::OnClickedEjt1(UINT ID)
{
	// TODO: Add your control notification handler code here.
	UpdateData();
	OnPaint();
	Invalidate();
}

void CEjectPinDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	CLangManager::DestroyInstance();
}
