// WireChangeBreak.cpp : implementation file.
//

#include "stdafx.h"
#include "WireChangeBreak.h"
#include "afxdialogex.h"


// CWireChangeBreak dialog.

IMPLEMENT_DYNAMIC(CWireChangeBreak, CDialogEx)

CWireChangeBreak::CWireChangeBreak(CWnd* pParent /*=NULL*/)
	: CDialogEx(CWireChangeBreak::IDD, pParent)
{
	m_bAll = TRUE;
	m_nType = 0;
}

CWireChangeBreak::~CWireChangeBreak()
{
}

void CWireChangeBreak::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_CHG_0, m_nType);
	DDX_Check(pDX, IDC_CHG_3, m_bAll);
}


BEGIN_MESSAGE_MAP(CWireChangeBreak, CDialogEx)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CWireChangeBreak message handlers.


BOOL CWireChangeBreak::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}

void CWireChangeBreak::OnDestroy()
{
	CDialogEx::OnDestroy();

	CLangManager::DestroyInstance();
}
