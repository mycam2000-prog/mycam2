// JoaBase.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "JoaBase.h"
#include "afxdialogex.h"

#include "../NewCellTypes/GridCellCheck.h"
#include "JoaMemberDlg.h"
#include "joagamedlg.h"
#include "JoaList.h"

// CJoaBase 대화 상자입니다.

IMPLEMENT_DYNAMIC(CJoaBase, CDialogEx)

CJoaBase::CJoaBase(CWnd* pParent /*=NULL*/)
	: CDialogEx(CJoaBase::IDD, pParent)
{
	m_pwndShow = NULL;

}

CJoaBase::~CJoaBase()
{
}

void CJoaBase::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_JOA, m_Tab);
}


BEGIN_MESSAGE_MAP(CJoaBase, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_JOA, &CJoaBase::OnSelchangeTabJoa)
	ON_BN_CLICKED(IDOK, &CJoaBase::OnBnClickedOk)
END_MESSAGE_MAP()


// CJoaBase 메시지 처리기입니다.


BOOL CJoaBase::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
  CString sttemp;
	sttemp.LoadString(IDS_MESSAGE_271);
	m_Tab.InsertItem(1,sttemp);
	sttemp.LoadString(IDS_MESSAGE_272);
	m_Tab.InsertItem(2,sttemp);

	CRect rect;
	m_Tab.GetClientRect(&rect);

	m_Dlg_Member.SetList(&m_List);
	m_Dlg_Member.Create(IDD_JOA_MEMBER,&m_Tab);
	m_Dlg_Member.SetWindowPos(NULL,2,20,rect.Width()-2,rect.Height()-20,SWP_SHOWWINDOW|SWP_NOZORDER);
	m_pwndShow = &m_Dlg_Member;

	m_Dlg_GameBase.SetList(&m_List);
	m_Dlg_GameBase.Create(IDD_GOA_GAME,&m_Tab);
	m_Dlg_GameBase.SetWindowPos(NULL,2,20,rect.Width()-2,rect.Height()-20,SWP_NOZORDER);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CJoaBase::OnSelchangeTabJoa(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
	if(m_pwndShow != NULL)
	{
		m_pwndShow->ShowWindow(SW_HIDE);
		m_pwndShow = NULL;
	}
	int nIndex = m_Tab.GetCurSel();
	switch(nIndex)
	{
		case 1:
			m_Dlg_GameBase.ShowWindow(SW_SHOW);
			m_pwndShow = &m_Dlg_GameBase;
			break;
		case 0:
			m_Dlg_Member.ShowWindow(SW_SHOW);
			m_pwndShow = &m_Dlg_Member;
			break;
	}
}


void CJoaBase::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_List.WriteData();
	CDialogEx::OnOK();
}
