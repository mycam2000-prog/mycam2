// WireChangeBreak.cpp : ���� �����Դϴ�.
//

#include "stdafx.h"
#include "WireChangeBreak.h"
#include "afxdialogex.h"


// CWireChangeBreak ��ȭ �����Դϴ�.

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


// CWireChangeBreak �޽��� ó�����Դϴ�.


BOOL CWireChangeBreak::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  ���⿡ �߰� �ʱ�ȭ �۾��� �߰��մϴ�.

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// ����: OCX �Ӽ� �������� FALSE�� ��ȯ�ؾ� �մϴ�.
}

void CWireChangeBreak::OnDestroy()
{
	CDialogEx::OnDestroy();

	CLangManager::DestroyInstance();
}
