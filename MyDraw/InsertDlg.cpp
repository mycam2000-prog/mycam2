// InsertDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "InsertDlg.h"
#include "afxdialogex.h"


// CInsertDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CInsertDlg, CDialogEx)

CInsertDlg::CInsertDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CInsertDlg::IDD, pParent)
{

}

CInsertDlg::~CInsertDlg()
{
}

void CInsertDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CInsertDlg, CDialogEx)
END_MESSAGE_MAP()


// CInsertDlg 메시지 처리기입니다.


BOOL CInsertDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
