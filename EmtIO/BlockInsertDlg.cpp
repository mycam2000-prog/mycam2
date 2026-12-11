// BlockInsertDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "BlockInsertDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "..\mydraw\drawlinkarray.h"
#include "Global.h"

// CBlockInsertDlg dialog.

IMPLEMENT_DYNAMIC(CBlockInsertDlg, CDialogEx)

CBlockInsertDlg::CBlockInsertDlg(CDrawLinkArray * pArr,CWnd* pParent /*=NULL*/)
	: CDialogEx(CBlockInsertDlg::IDD, pParent),m_pArr(pArr) 
{
	m_bBasePt = TRUE;
	m_bScale = m_bRotate = FALSE;
	m_dPosiX = 0.0;
	m_dPosiY = 0.0;
	m_dPosiZ = 0.0;
	m_dRotate = 0.0;
	m_dScaleX = 1.0;
	m_dScaleY = 1.0;
	m_dScaleZ = 1.0;
}

CBlockInsertDlg::~CBlockInsertDlg()
{
}

void CBlockInsertDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_INS_PSX, m_dPosiX);
	DDX_Text(pDX, IDC_INS_PSY, m_dPosiY);
	DDX_Text(pDX, IDC_INS_PSZ, m_dPosiZ);
	DDX_Control(pDX, IDC_CHK_BLK_ROTATE, m_CtrlRotate);
	DDX_Control(pDX, IDC_CHK_BLK_SCALE, m_CtrlScale);
	DDX_Control(pDX, IDC_CHK_BLK_BASEPT, m_CtrlBase);
	DDX_Text(pDX, IDC_INS_ROTATE, m_dRotate);
	DDX_Text(pDX, IDC_INS_SCLX, m_dScaleX);
	DDX_Text(pDX, IDC_INS_SCLY, m_dScaleY);
	DDX_Text(pDX, IDC_INS_SCLZ, m_dScaleZ);
	DDX_Control(pDX, IDC_CMB_LIST, m_ComboBlock);
	DDX_Check(pDX, IDC_BLK_EXPLODE, m_bExplode);
	DDX_Control(pDX, IDC_BLKIMG, m_DIBStaticCtrl);
}


BEGIN_MESSAGE_MAP(CBlockInsertDlg, CDialogEx)
	ON_BN_CLICKED(IDC_CHK_BLK_BASEPT, &CBlockInsertDlg::OnClickedChkBlkBasept)
	ON_BN_CLICKED(IDC_CHK_BLK_ROTATE, &CBlockInsertDlg::OnClickedChkBlkRotate)
	ON_BN_CLICKED(IDC_CHK_BLK_SCALE, &CBlockInsertDlg::OnClickedChkBlkScale)
	ON_CBN_SELCHANGE(IDC_CMB_LIST, &CBlockInsertDlg::OnSelchangeCmbList)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CBlockInsertDlg message handlers.


BOOL CBlockInsertDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	m_pBlock = NULL;

  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_INS_PSX);
	pWnd->EnableWindow(m_bBasePt^1);
	pWnd = GetDlgItem(IDC_INS_PSY);
	pWnd->EnableWindow(m_bBasePt^1);
	pWnd = GetDlgItem(IDC_INS_PSZ);
	pWnd->EnableWindow(m_bBasePt^1);
	pWnd = GetDlgItem(IDC_CHK_BLK_BASEPT);
	((CButton*)pWnd)->SetCheck(m_bBasePt);

	pWnd = GetDlgItem(IDC_INS_SCLX);
	pWnd->EnableWindow(m_bScale^1);
	pWnd = GetDlgItem(IDC_INS_SCLY);
	pWnd->EnableWindow(m_bScale^1);
	pWnd = GetDlgItem(IDC_INS_SCLZ);
	pWnd->EnableWindow(m_bScale^1);
	pWnd = GetDlgItem(IDC_CHK_BLK_SCALE);
	((CButton*)pWnd)->SetCheck(m_bScale);

	pWnd = GetDlgItem(IDC_INS_ROTATE);
	pWnd->EnableWindow(m_bRotate^1);
	pWnd = GetDlgItem(IDC_CHK_BLK_ROTATE);
	((CButton*)pWnd)->SetCheck(m_bRotate);

	CDrawLinkProperty * pGrp;
	pGrp = m_pArr->GetHeadBlock();
	int nRow = 1;
	while(pGrp)
	{
		//
//		CString str = pGrp->m_pLayer->Name[0];
		TCHAR ch =  pGrp->m_Blocks.Name[0];
		if(((ch >= 0x30) && (ch <= 0x39)) || ((ch >= 0x41) && (ch <= 0x5a)) ||
			((ch >= 0x61) && (ch <= 0x7a)) || ch == 0x5f || ch == 0x2d)
		{
			int nIndex = m_ComboBlock.AddString(pGrp->GetName());
			ASSERT(nIndex >= 0);
			m_ComboBlock.SetItemDataPtr(nIndex, (void*)pGrp);
		}
		pGrp = pGrp->m_pNext;
	}
	m_ComboBlock.SetCurSel(0);
//	m_DIBStaticCtrl.SubclassDlgItem(IDC_BLKIMG, this);
	UpdateData();
	OnSelchangeCmbList();

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CBlockInsertDlg::OnClickedChkBlkBasept()
{
	// TODO: Add your control notification handler code here.
	m_bBasePt ^=  1;
  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_INS_PSX);
	pWnd->EnableWindow(m_bBasePt^1);
	pWnd->UpdateData();
	pWnd = GetDlgItem(IDC_INS_PSY);
	pWnd->EnableWindow(m_bBasePt^1);
	pWnd->UpdateData();
	pWnd = GetDlgItem(IDC_INS_PSZ);
	pWnd->EnableWindow(m_bBasePt^1);
	pWnd->UpdateData();
}



void CBlockInsertDlg::OnClickedChkBlkRotate()
{
	// TODO: Add your control notification handler code here.
	m_bRotate ^=  1;
  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_INS_ROTATE);
	pWnd->EnableWindow(m_bRotate^1);
	pWnd = GetDlgItem(IDC_CHK_BLK_ROTATE);
	((CButton*)pWnd)->SetCheck(m_bRotate);
}


void CBlockInsertDlg::OnClickedChkBlkScale()
{
	// TODO: Add your control notification handler code here.
	m_bScale ^=  1;
  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_INS_SCLX);
	pWnd->EnableWindow(m_bScale^1);
	pWnd = GetDlgItem(IDC_INS_SCLY);
	pWnd->EnableWindow(m_bScale^1);
	pWnd = GetDlgItem(IDC_INS_SCLZ);
	pWnd->EnableWindow(m_bScale^1);
	pWnd = GetDlgItem(IDC_CHK_BLK_SCALE);
	((CButton*)pWnd)->SetCheck(m_bScale);
}


void CBlockInsertDlg::OnSelchangeCmbList()
{
	// TODO: Add your control notification handler code here.
	int cnt = m_ComboBlock.GetCount();
	if(cnt > 0)
		m_pBlock = (CDrawLinkProperty *)m_ComboBlock.GetItemDataPtr(m_ComboBlock.GetCurSel());
	m_DIBStaticCtrl.SetBlock(m_pBlock);
	m_DIBStaticCtrl.RedrawWindow();
}


void CBlockInsertDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: Add your message handler code here.
	m_pArr = NULL;
}
