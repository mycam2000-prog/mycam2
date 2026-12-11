// WirepostParamPage.cpp : implementation file
//

#include "stdafx.h"
#include "WirepostParamPage.h"
#include "LangManager.h"
#include "afxdialogex.h"

#include "WirePostListSetup.h"
#include "../MyDraw/Global_draw.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWirepostParamPage dialog


CWirePostParamPage::CWirePostParamPage(CWnd* pParent /*=NULL*/)
	: CDialogEx(CWirePostParamPage::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWirepostParamPage)
	m_bParamOrigin = FALSE;
	m_iParamEleNo = 0;
	m_iParamOffNo = 0;
	m_iParamSqcNo = 0;
	m_iParamPgmNo = 0;
	m_bParamPoint = FALSE;
	m_iParamPointNo = 0;
	m_iMachType = -1;
	m_bParamSamePosi = FALSE;
	m_bRapidSqcOutput = FALSE;
	m_bHomeReturn = FALSE;
	m_bToolagre = FALSE;
	m_dMaxRad = 0.0;
	m_bPunchCutoff = FALSE;
	m_bWriteCircleInfo = FALSE;
	m_bSplitNumber = FALSE;
	//}}AFX_DATA_INIT
	m_sRapid_code = _T("");
	m_sRapid_code_rct = _T("");
}


void CWirePostParamPage::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWirepostParamPage)
	DDX_Check(pDX, IDC_POST_ORIGIN, m_bParamOrigin);
	DDX_Text(pDX, IDC_POST_PAM_ELENO, m_iParamEleNo);
	DDX_Text(pDX, IDC_POST_PAM_OFFNO, m_iParamOffNo);
	DDX_Text(pDX, IDC_POST_PAM_SQCNO, m_iParamSqcNo);
	DDX_Text(pDX, IDC_POST_PAM_PGMNO, m_iParamPgmNo);
	DDX_Check(pDX, IDC_POST_PERIOD, m_bParamPoint);
	DDX_Text(pDX, IDC_POST_PAM_POINTNO, m_iParamPointNo);
	DDX_Radio(pDX, IDC_POST_PARAM_MACHTYPE, m_iMachType);
	DDX_Check(pDX, IDC_POST_SAME_POSITION, m_bParamSamePosi);
	DDX_Check(pDX, IDC_CHK_RPD_SQC, m_bRapidSqcOutput);
	DDX_Check(pDX, IDC_CHK_HOMERETURN, m_bHomeReturn);
	DDX_Check(pDX, IDC_RAD_TOO_LARGE, m_bToolagre);
	DDX_Text(pDX, IDC_EDT_TOOLARGE, m_dMaxRad);
	DDX_Check(pDX, IDC_CHK_PUNCH_CUTOFF, m_bPunchCutoff);
	DDX_Check(pDX, IDC_CHK_INFO_CIRCLE, m_bWriteCircleInfo);
	DDX_Check(pDX, IDC_CHK_SPLIT_FILE, m_bSplitNumber);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CHK_CUR_LAYER, m_bWriteCurLayer);
	DDX_Check(pDX, IDC_POST_4AXIS_SPLIT, m_b4AxisSplit);
	DDX_Check(pDX, IDC_REMOVE_BLANK, m_bRemoveBlank);
	DDX_Text(pDX, IDC_POST_RAPDI_CODE, m_sRapid_code);
	DDX_Text(pDX, IDC_POST_RAPDI_CODE2, m_sRapid_code_rct);
}


BEGIN_MESSAGE_MAP(CWirePostParamPage, CDialog)
	//{{AFX_MSG_MAP(CWirepostParamPage)
	ON_COMMAND_RANGE(IDC_LOAD_POST_0,IDC_LOAD_POST_4, OnLoadPostName)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWirepostParamPage message handlers

BOOL CWirePostParamPage::OnInitDialog() 
{
	CDialog::OnInitDialog();
	ApplyDialogLabels(this);
	// TODO: Add extra initialization here
	for(UINT i=0; i < 5; i++)
	{
		SetDlgItemText(i+IDC_NAME_POST_0,m_pList->List_Mach[i]);
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWirePostParamPage::UpDate(BOOL bSave)
{
	UpdateData(bSave);
}

void CWirePostParamPage::OnLoadPostName(UINT nID)
{
	UINT id = nID - IDC_LOAD_POST_0;
	CString strFile = m_pList->List_Mach[id];
	CString str =_T("Post files(*.pst)|*.pst||");
	CString ext = _T(".pst");
	CFileDialog dlg(TRUE,ext,strFile,OFN_OVERWRITEPROMPT ,str, NULL);
	if (dlg.DoModal() == IDOK)
	{
		CWinApp *pApp = AfxGetApp();
		_tcscpy(m_pList->List_Mach[id],dlg.GetPathName());
		SetDlgItemText(id+IDC_NAME_POST_0,dlg.GetPathName());
		g_SetName_Post(id,dlg.GetPathName().GetBuffer());
		UpdateData(FALSE);
		::SendMessage(m_hwndParent,WM_RESET_POST,0,(LPARAM)dlg.GetPathName().GetBuffer());
	}
}

