// LockCheck.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "LockCheckdlg.h"
#include "afxdialogex.h"


// CLockCheck 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLockCheckDlg, CDialogEx)

CLockCheckDlg::CLockCheckDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CLockCheckDlg::IDD, pParent)
{

	m_sPassword = _T("");
	m_bok = FALSE;
}

CLockCheckDlg::~CLockCheckDlg()
{
}

void CLockCheckDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_ED_LOCK, m_sPassword);
}


BEGIN_MESSAGE_MAP(CLockCheckDlg, CDialogEx)
	ON_WM_SETFOCUS()
END_MESSAGE_MAP()


// CLockCheck 메시지 처리기입니다.

void CLockCheckDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	UpdateData(TRUE);
	CTime t = CTime::GetCurrentTime();
	int nYear  = t.GetYear();
	int nMonth = t.GetMonth();
	int nDay   = t.GetDay();
	int sn = nMonth * 3 + nDay;
	// 문자열로

	CString strDate;
	strDate.Format(_T("sda%d.4$"),sn);

	if(m_sPassword == strDate)
		m_bok = TRUE;
	CDialogEx::OnOK();
}


BOOL CLockCheckDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	GetDlgItem(IDC_ED_LOCK)->SetFocus();
	return FALSE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
/*
	OnInitDialog() 안에서 SetFocus()를 호출하면, 
 MFC가 OnInitDialog()가 끝난 뒤 자동으로 
 첫 번째 컨트롤(탭 순서상)에 포커스를 
 다시 줘버리는 경우가 있습니다. 
 이럴 땐 OnInitDialog()에서 return FALSE;로 바꿔주면 
 MFC의 기본 포커스 설정을 막을 수 있습니다.
*/