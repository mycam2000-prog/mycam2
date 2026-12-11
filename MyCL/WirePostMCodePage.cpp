// WirePostMCodePage.cpp : implementation file
//

#include "stdafx.h"
#include "WirePostMCodePage.h"
#include "LangManager.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWirePostMCodePage dialog


CWirePostMCodePage::CWirePostMCodePage(CWnd* pParent /*=NULL*/)
	: CDialogEx(CWirePostMCodePage::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWirePostMCodePage)
	m_strPause_1 = _T("");
	m_strPause_2 = _T("");
	m_strPause_3 = _T("");
	m_strAutoCut = _T("");
	m_strPunchCut = _T("");
	m_strManualCut = _T("");
	m_strManualThread = _T("");
	m_strAutoThread = _T("");
	m_strAuto1st = _T("");
	m_strAutoCut_2 = _T("");
	m_strAutoThread_2 = _T("");
	m_str4AxisApply = _T("");
	m_str4AxisRemove = _T("");
	m_strWaterJetApply = _T("");
	m_strWaterJetRemove = _T("");
	m_strAgieSShead = _T("");
	m_strAgieSSTail = _T("");
	m_strAgieSwap = _T("");
	m_strMCodeDefHead = _T("");
	m_strMCodeDefMid = _T("");
	m_strMCodeDefTail = _T("");
	m_strBlockHead = _T("");
	m_strBlockTail = _T("");
	m_sNameDrill = _T("");
	m_sNameNC = _T("");
	m_sAngleHead = _T("");
	m_sAngleTail = _T("");
	m_sInitCode = _T("");
	m_sInitCode2nd = _T("");
	m_iAngPosi = -1;
	//}}AFX_DATA_INIT
}


void CWirePostMCodePage::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWirePostMCodePage)
	DDX_Text(pDX, IDC_MCODE_1, m_strPause_1);
	DDX_Text(pDX, IDC_MCODE_2, m_strPause_2);
	DDX_Text(pDX, IDC_MCODE_3, m_strPause_3);
	DDX_Text(pDX, IDC_MCODE_4, m_strAutoCut);
	DDX_Text(pDX, IDC_MCODE_6, m_strPunchCut);
	DDX_Text(pDX, IDC_MANUAL_CUT, m_strManualCut);
	DDX_Text(pDX, IDC_MANUAL_THREAD, m_strManualThread);
	DDX_Text(pDX, IDC_MCODE_5, m_strAutoThread);
	DDX_Text(pDX, IDC_MCODE_7, m_strAuto1st);
	DDX_Text(pDX, IDC_MCODE_8, m_strAutoCut_2);
	DDX_Text(pDX, IDC_MCODE_9, m_strAutoThread_2);
	DDX_Text(pDX, IDC_MCODE_10, m_str4AxisApply);
	DDX_Text(pDX, IDC_MCODE_11, m_str4AxisRemove);
	DDX_Text(pDX, IDC_MCODE_12, m_strWaterJetApply);
	DDX_Text(pDX, IDC_MCODE_13, m_strWaterJetRemove);
	DDX_Text(pDX, IDC_MCODE_14, m_strAgieSShead);
	DDX_Text(pDX, IDC_MCODE_15, m_strAgieSSTail);
	DDX_Text(pDX, IDC_MCODE_16, m_strAgieSwap);
	DDX_Text(pDX, IDC_MCODE_HEAD_1, m_strMCodeDefHead);
	DDX_Text(pDX, IDC_MCODE_HEAD_2, m_strMCodeDefMid);
	DDX_Text(pDX, IDC_MCODE_HEAD_3, m_strMCodeDefTail);
	DDX_Text(pDX, IDC_MCODE_17, m_strBlockHead);
	DDX_Text(pDX, IDC_MCODE_18, m_strBlockTail);
	DDX_Text(pDX, IDC_POST_DRL_EXT, m_sNameDrill);
	DDX_Text(pDX, IDC_POST_NC_EXT, m_sNameNC);
	DDX_Text(pDX, IDC_ANGCODE_HEAD, m_sAngleHead);
	DDX_Text(pDX, IDC_ANGCODE_TAIL, m_sAngleTail);
	DDX_Text(pDX, IDC_CUT_CODE, m_sInitCode);
	DDX_Text(pDX, IDC_CUT_CODE2ND, m_sInitCode2nd);
	DDX_CBIndex(pDX, IDC_COM_ANGMODE, m_iAngPosi);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWirePostMCodePage, CDialog)
	//{{AFX_MSG_MAP(CWirePostMCodePage)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWirePostMCodePage message handlers

void CWirePostMCodePage::UpDate(BOOL bSave)
{
	UpdateData(bSave);
}


BOOL CWirePostMCodePage::OnInitDialog()
{
	CDialog::OnInitDialog();
	ApplyDialogLabels(this);
	return TRUE;
}