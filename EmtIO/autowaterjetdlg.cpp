// AutoCutDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AutoWaterjetDlg.h"

#include "..\Interface\VC\globalArr.h"
#include "../mydraw/GlobalSet_Draw.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAutoWaterjetDlg dialog


CAutoWaterjetDlg::CAutoWaterjetDlg(double * pdoubleArr,CWnd* pParent /*=NULL*/)
	: CDialog(CAutoWaterjetDlg::IDD, pParent),m_pIniArr(pdoubleArr)
{
	//{{AFX_DATA_INIT(CAutoWaterjetDlg)
	m_dMaxDist = 20.0;
	m_dMaxWidth = 5.0;
	m_iPath = 1;
	m_iCirCut = -1;
	m_bColOnly = FALSE;
	m_dMinRad = 0.0;
	m_dMaxRad = 0.0;
	m_iStPoint = 0;
	//}}AFX_DATA_INIT
}


void CAutoWaterjetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAutoWaterjetDlg)
	DDX_Radio(pDX, IDC_PATH_X, m_iPath);
	DDX_Radio(pDX, IDC_CIRCUT, m_iCirCut);
	DDX_Check(pDX, IDC_CHK_COL, m_bColOnly);
	DDX_Check(pDX, IDC_CHK_ISLAND, m_bIsland);
	
	DDX_Text(pDX, IDC_MINRAD, m_dMinRad);
	DDV_MinMaxDouble(pDX, m_dMinRad, 0., 9999.);
	DDX_Text(pDX, IDC_MAXRAD, m_dMaxRad);
	DDV_MinMaxDouble(pDX, m_dMaxRad, 0., 9999.);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_AUTOCUT_SAVE, m_bSave);
	DDX_Check(pDX, IDC_MIDDLE, m_bMiddle);
	DDX_Radio(pDX, IDC_PATH_LNGS2, m_iStPoint);
}


BEGIN_MESSAGE_MAP(CAutoWaterjetDlg, CDialog)
	//{{AFX_MSG_MAP(CAutoWaterjetDlg)
	ON_BN_CLICKED(IDC_CUTCND, OnCutcnd)
	ON_BN_CLICKED(IDC_CIRCUT, OnCircut)
	ON_BN_CLICKED(IDC_CIRADD, OnCiradd)
	ON_BN_CLICKED(IDC_CIRONLY, OnCironly)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAutoWaterjetDlg message handlers


void CAutoWaterjetDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
	if(m_bSave)
	{
		UINT bBit;
		bBit = (UINT)m_pIniArr[CHECK_ARROW];
		int ii = 3;
		int sft = ii << G_AUTO_WIRE_PATH;
		sft = ~sft;
		bBit &= sft;
		m_iPath <<= G_AUTO_WIRE_PATH;
		bBit += m_iPath;

		sft = ii << G_AUTO_WIRE_CND;
		sft = ~sft;
		bBit &= sft;
		sft = ii << G_AUTO_WIRE_CIRCLE;

		sft = ~sft;
		bBit &= sft;
		m_iCirCut <<= G_AUTO_WIRE_CIRCLE;
		bBit += m_iCirCut;

//		sft = ~sft;
//		bBit &= sft;
//		m_iStPoint <<= G_AUTO_WATER_STPOINT;
//		bBit |= m_iStPoint;

		m_pIniArr[CHECK_ARROW] = (double)bBit;

		m_pIniArr[LNG_AUTO_WIRE_DIST] = m_dMaxDist;
		m_pIniArr[LNG_AUTO_WIRE_WIDTH] = m_dMaxWidth;
		g_SaveIni_AutoCut_Param();
	}
	CDialog::OnOK();
}

BOOL CAutoWaterjetDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	UINT bBit;
	bBit = (UINT)m_pIniArr[CHECK_ARROW];
  m_iPath = bBit >>  G_AUTO_WIRE_PATH & 3;
	m_iCirCut = bBit >>  G_AUTO_WIRE_CIRCLE & 3;
//	m_iStPoint = bBit >>  G_AUTO_WATER_STPOINT & 1;
  m_dMaxDist = m_pIniArr[LNG_AUTO_WIRE_DIST];
  m_dMaxWidth = m_pIniArr[LNG_AUTO_WIRE_WIDTH];
	m_dMinRad = 0.;
	m_dMaxRad = 9999.;

//  1¹ø ÃþÀÇ ¿ä¼Ò °¹¼ö
/*
  CWnd* pWnd = GetDlgItem(IDC_PATH_OPTI);
	pWnd->EnableWindow(FALSE);
  pWnd = GetDlgItem(IDC_PATH_SQN);
	pWnd->EnableWindow(FALSE);
  pWnd = GetDlgItem(IDC_PATH_LNGL);
	pWnd->EnableWindow(FALSE);
  pWnd = GetDlgItem(IDC_PATH_LNGS);
	pWnd->EnableWindow(FALSE);
*/
	CWnd* pWnd;
	if(m_iCirCut == 0)
	{
		pWnd = GetDlgItem(IDC_MINRAD);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_MAXRAD);
		pWnd->EnableWindow(FALSE);
	}
//  pWnd = GetDlgItem(IDC_CHK_COL);
//	pWnd->EnableWindow(FALSE);

	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CAutoWaterjetDlg::OnCutcnd() 
{
	// TODO: Add your control notification handler code here
	
}

void CAutoWaterjetDlg::OnCironly() 
{
	// TODO: Add your control notification handler code here
	CWnd * pWnd = GetDlgItem(IDC_MINRAD);
	pWnd->EnableWindow(TRUE);
	pWnd = GetDlgItem(IDC_MAXRAD);
	pWnd->EnableWindow(TRUE);
}

void CAutoWaterjetDlg::OnCiradd() 
{
	// TODO: Add your control notification handler code here
	CWnd * pWnd = GetDlgItem(IDC_MINRAD);
	pWnd->EnableWindow(TRUE);
	pWnd = GetDlgItem(IDC_MAXRAD);
	pWnd->EnableWindow(TRUE);
//	UpdateData(FALSE);
}

void CAutoWaterjetDlg::OnCircut() 
{
	// TODO: Add your control notification handler code here
	CWnd * pWnd = GetDlgItem(IDC_MINRAD);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_MAXRAD);
	pWnd->EnableWindow(FALSE);
//	UpdateData(FALSE);
}

