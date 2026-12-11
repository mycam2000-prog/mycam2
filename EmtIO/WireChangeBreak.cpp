// WireChangeBreak.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "WireChangeBreak.h"
#include "afxdialogex.h"


// CWireChangeBreak 대화 상자입니다.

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
END_MESSAGE_MAP()


// CWireChangeBreak 메시지 처리기입니다.


BOOL CWireChangeBreak::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
