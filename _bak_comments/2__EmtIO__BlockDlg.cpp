// BlockDlg.cpp : ���� �����Դϴ�.
//

#include "stdafx.h"
#include "BlockDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"


// CBlockDlg ��ȭ �����Դϴ�.

IMPLEMENT_DYNAMIC(CBlockDlg, CDialogEx)

CBlockDlg::CBlockDlg(CDrawLinkArray * pArr,CWnd* pParent /*=NULL*/)
	: CDialogEx(CBlockDlg::IDD, pParent),m_pArr(pArr)
{

	m_x = m_y = m_z = 0.0;
}

CBlockDlg::~CBlockDlg()
{
}

void CBlockDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_BLK_PSX, m_x);
	DDX_Text(pDX, IDC_BLK_PSY, m_y);
	DDX_Text(pDX, IDC_BLK_PSZ, m_z);
	DDX_Radio(pDX, IDC_OBJECT_0, m_radio);
//	DDX_Control(pDX, IDC_CMB_LIST, m_ComboBlock);
//	DDX_Control(pDX, IDC_BLKIMG, m_DIBStaticCtrl);
}


BEGIN_MESSAGE_MAP(CBlockDlg, CDialogEx)
END_MESSAGE_MAP()


// CBlockDlg �޽��� ó�����Դϴ�.


BOOL CBlockDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  ���⿡ �߰� �ʱ�ȭ �۾��� �߰��մϴ�.

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// ����: OCX �Ӽ� �������� FALSE�� ��ȯ�ؾ� �մϴ�.
}
