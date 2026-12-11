// JoaGameBase.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "JoaGameBase.h"
#include "afxdialogex.h"


// CJoaGameBase 대화 상자입니다.

IMPLEMENT_DYNAMIC(CJoaGameBase, CDialogEx)

CJoaGameBase::CJoaGameBase(CWnd* pParent /*=NULL*/)
	: CDialogEx(CJoaGameBase::IDD, pParent)
{
}

CJoaGameBase::~CJoaGameBase()
{
}

void CJoaGameBase::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CJoaGameBase, CDialogEx)
END_MESSAGE_MAP()


// CJoaGameBase 메시지 처리기입니다.


BOOL CJoaGameBase::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
/*
	CString sttemp;
	sttemp.LoadString(IDS_MESSAGE_271);
	m_TabGame->InsertItem(1,sttemp);
	sttemp.LoadString(IDS_MESSAGE_272);
	m_TabGame->InsertItem(2,sttemp);
*/
	CRect rect;
	m_TabGame.GetClientRect(&rect);

	m_Dlg_Game.SetList(m_pList);
	m_Dlg_Game.Create(IDD_GOA_GAME,&m_TabGame);
	m_Dlg_Game.SetWindowPos(NULL,2,20,rect.Width()-2,rect.Height()-20,SWP_SHOWWINDOW|SWP_NOZORDER);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
