// ChangeLayerDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "ChangeLayerDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "../MyDraw/DrawLinkArray.h"

// CChangeLayerDlg dialog.

IMPLEMENT_DYNAMIC(CChangeLayerDlg, CDialogEx)

CChangeLayerDlg::CChangeLayerDlg(CDrawLinkArray * pArr,CWnd* pParent /*=NULL*/)
	: CDialogEx(CChangeLayerDlg::IDD, pParent),m_pArr(pArr)
{

}

CChangeLayerDlg::~CChangeLayerDlg()
{
}

void CChangeLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COM_LAYER_CHANGE, m_Combo_layer);
}


BEGIN_MESSAGE_MAP(CChangeLayerDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CChangeLayerDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CChangeLayerDlg message handlers.


BOOL CChangeLayerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	CString str;
	CDrawLinkProperty * pGrp;
	pGrp = m_pArr->GetHead()->m_pNext;
	int size = m_Combo_layer.GetCount();
	int nRow = 1;
	while(pGrp)
	{
		//
		str.Format(_T("<%d>%s"),nRow++,pGrp->GetName());
		int nIndex = m_Combo_layer.AddString(str);
		ASSERT(nIndex >= 0);
//		m_Combo_layer.SetItemDataPtr(nIndex, (void*)pGrp);
		pGrp = pGrp->m_pNext;
	}
	m_Combo_layer.SetCurSel(m_pArr->GetLayer()-1);
	m_nLayer = m_Combo_layer.GetCurSel();

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CChangeLayerDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	m_nLayer = m_Combo_layer.GetCurSel();
	CDialogEx::OnOK();
}
