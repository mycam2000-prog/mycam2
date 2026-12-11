// DimSet.cpp : implementation file.
//

#include "stdafx.h"
#include "DimSet.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "../mydraw/GlobalSet_Draw.h"

// CDimSet dialog.

IMPLEMENT_DYNAMIC(CDimSetDlg, CDialogEx)

CDimSetDlg::CDimSetDlg(CDrawLinkProperty * pArray,CWnd* pParent /*=NULL*/)
	: CDialogEx(CDimSetDlg::IDD, pParent),m_pArray(pArray)
{

	m_dHgt = 0.0;
	m_dScale = 0.0;
}

CDimSetDlg::~CDimSetDlg()
{
}

void CDimSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_DIM_HEIGHT, m_dHgt);
	DDX_Text(pDX, IDC_DIM_SCALE, m_dScale);
}


BEGIN_MESSAGE_MAP(CDimSetDlg, CDialogEx)
END_MESSAGE_MAP()


// CDimSet message handlers.


BOOL CDimSetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	m_dHgt = g_GetHeightDim();
	m_dScale = m_pArray->GetDimScaleSize();
	UpdateData(FALSE);

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}
