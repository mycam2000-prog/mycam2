// ChangeLineTypeDlg.cpp : ���� �����Դϴ�.
//

#include "stdafx.h"
#include "ChangeLineTypeDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"


// CChangeLineTypeDlg ��ȭ �����Դϴ�.

IMPLEMENT_DYNAMIC(CChangeLineTypeDlg, CDialogEx)

CChangeLineTypeDlg::CChangeLineTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CChangeLineTypeDlg::IDD, pParent)
{
	m_nLType = 0;
}

CChangeLineTypeDlg::~CChangeLineTypeDlg()
{
}

void CChangeLineTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_LTYPE_0, m_nLType);
}


BEGIN_MESSAGE_MAP(CChangeLineTypeDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CChangeLineTypeDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CChangeLineTypeDlg �޽��� ó�����Դϴ�.


BOOL CChangeLineTypeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  ���⿡ �߰� �ʱ�ȭ �۾��� �߰��մϴ�.

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// ����: OCX �Ӽ� �������� FALSE�� ��ȯ�ؾ� �մϴ�.
}


void CChangeLineTypeDlg::OnBnClickedOk()
{
	// TODO: ���⿡ ��Ʈ�� �˸� ó���� �ڵ带 �߰��մϴ�.
	CDialogEx::OnOK();
}
