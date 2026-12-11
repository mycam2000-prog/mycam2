// IniProDuct.cpp : implementation file.
//

#include "stdafx.h"
#include "IniProDuct.h"
#include "afxdialogex.h"
#include "LangApply.h"


// CIniProDuct dialog.

IMPLEMENT_DYNAMIC(CIniProduct, CDialogEx)

CIniProduct::CIniProduct(CWnd* pParent /*=NULL*/)
	: CDialogEx(CIniProduct::IDD, pParent)
{

	m_TaperHt = 0.0;
	m_ProductHt = 50.0;
	m_WireDia = 0.0;
}

CIniProduct::~CIniProduct()
{
}

void CIniProduct::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_INI_TAPER_HEIGHT, m_TaperHt);
	DDX_Text(pDX, IDC_INI_THICK, m_ProductHt);
	DDX_Text(pDX, IDC_INI_WIRE_DIA, m_WireDia);
}


BEGIN_MESSAGE_MAP(CIniProduct, CDialogEx)
END_MESSAGE_MAP()


// CIniProDuct message handlers.

BOOL CIniProduct::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
}
