// MessageBoxDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "MessageBoxDlg.h"
#include "afxdialogex.h"

#include "..\Interface\VC\messagedef.h"

// CMessageBoxDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMessageBoxDlg, CDialogEx)

CMessageBoxDlg::CMessageBoxDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CMessageBoxDlg::IDD, pParent)
{

}

CMessageBoxDlg::~CMessageBoxDlg()
{
}

void CMessageBoxDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MESSAGE_LIST, m_message);
}


BEGIN_MESSAGE_MAP(CMessageBoxDlg, CDialogEx)
	ON_WM_CLOSE()
	ON_WM_CREATE()
	ON_WM_SIZE()

	ON_MESSAGE(WM_USER_MESSAGE_INFO, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageInfo)
END_MESSAGE_MAP()


// CMessageBoxDlg 메시지 처리기입니다.


void CMessageBoxDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	ShowWindow(SW_HIDE);
	//DestroyWindow();
	//CDialogEx::OnClose();
}


void CMessageBoxDlg::PostNcDestroy()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
// (( CMainFrame* )AfxGetMainWnd())->m_pDlg = NULL;
 delete this;
 
	CDialogEx::PostNcDestroy();
}


int CMessageBoxDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
 RECT rect;
 GetClientRect(&rect);

	m_message.Create(WS_CHILD |WS_BORDER | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL,CRect(0,0,100,20), this, 1);
	m_Prompt.Create(_T("Command"), WS_VISIBLE, CRect(0,0,0,0), this, IDS_COMMAND_PROMPT);
	m_input.Create(WS_VISIBLE, CRect(0,30,100,50), this, 2);

	m_hPromptWnd = m_Prompt.GetSafeHwnd();
//	m_hlogWnd = m_log.GetSafeHwnd();
	m_hlogWnd = m_message.GetSafeHwnd();
	m_hinputWnd = m_input.GetSafeHwnd();

	return 0;
}


void CMessageBoxDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
		CString strPrompt;
		m_Prompt.GetWindowText(strPrompt);
		CClientDC dc(&m_Prompt);
		CSize size = dc.GetTextExtent(strPrompt);
		size.cx += 5;
		CRect r;
		GetClientRect(&r);
		int hh = r.Height();

		int nTop = r.bottom - size.cy;
		m_Prompt.MoveWindow(0, nTop, size.cx, size.cy+3, TRUE);
		m_message.MoveWindow(0, 0, r.Width(), r.Height() - size.cy, TRUE);
		m_input.MoveWindow(size.cx, nTop, r.Width() - size.cx, size.cy, TRUE);
}


BOOL CMessageBoxDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	COLORREF clr[][2] = 
	{
		{RGB(53, 0, 27), RGB(236, 255, 236)},
		{RGB(66, 0, 33), RGB(233, 255, 233)},
		{RGB(85, 0, 43), RGB(204, 255, 204)},
		{RGB(106, 0, 53), RGB(191, 255, 191)},
		{RGB(119, 0, 60), RGB(9, 255, 9)},
		{RGB(136, 0, 68), RGB(0, 236, 0)},
		{RGB(155, 0, 78), RGB(0, 225, 0)},
		{RGB(168, 0, 84), RGB(0, 204, 0)},
		{RGB(170, 0, 85), RGB(0, 185, 0)},
		{RGB(187, 0, 94), RGB(0, 170, 0)},
		{RGB(206, 0, 103), RGB(0, 151, 0)},
		{RGB(211, 0, 111), RGB(0, 136, 0)},
		{RGB(236, 0, 118), RGB(0, 117, 0)},
		{RGB(255, 108, 182), RGB(0, 98, 0)},
		{RGB(255, 121, 188), RGB(0, 89, 0)},
		{RGB(255, 138, 197), RGB(0, 70, 0)},
		{RGB(255, 157, 206), RGB(0, 53, 0)},
		{RGB(255, 170, 212), RGB(0, 36, 0)},
		{RGB(255, 193, 224), RGB(0, 21, 0)}
	};
/*
	CString strText(_T(""));
	for(int i=0; i<sizeof(clr)/sizeof(clr[0]); i++)
	{
		if(i%2)
			strText = _T("Hello, World!");
		else
			strText = _T("Choi Hello, World!\r\nKyung Hello, World!");	

		m_message.AppendString((LPCSTR)strText.GetBuffer(), clr[i][0], clr[i][1]);
	}
*/

	m_message.AddString	(_T("Copyright 2015 Worldtek"));
	m_input.SetNotifyWindow(GetSafeHwnd());
	m_input.SetLogWindow(&m_message);
	m_input.StartCommandMode();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CMessageBoxDlg::SetPrompt(LPCTSTR lpszPrompt,LPCTSTR lpszDefault)
{
	CString strPrompt;
	if (lpszPrompt == NULL)
	{
		m_Prompt.GetWindowText(strPrompt);
	}
	else
	{
		strPrompt = lpszPrompt;
	}
	if(lpszDefault != NULL)
	{
		strPrompt = strPrompt + '<' + lpszDefault + '>';
	}
	CClientDC dc(&m_Prompt);
	CSize size = dc.GetTextExtent(strPrompt);
	
	CRect r;
	GetClientRect(&r);
	int hh = r.Height();

	const int nTop = r.bottom - size.cy;
//	m_log.MoveWindow(0, 0, r.Width(), r.Height() - size.cy, FALSE);
	m_message.MoveWindow(0, 0, r.Width(), r.Height() - size.cy, FALSE);
	m_Prompt.MoveWindow(0, nTop, size.cx+5, size.cy, FALSE);
	m_input.MoveWindow(size.cx+5, nTop, r.Width() - size.cx, size.cy, FALSE);

	m_Prompt.SetWindowText(strPrompt);
//	m_input.SetWindowText(_T(""));
}


void CMessageBoxDlg::OnMessageInfo(WPARAM wParam, LPARAM lParam) 
{
		LPCTSTR str;
		str = (LPCTSTR)lParam;
		switch((int)wParam)
		{
			case MSG_COMMAND:
				SetPrompt(str,FALSE);break;
			case MSG_INFO:
			{
//				SendMessage(WM_SHOWWINDOW, 0, 0);
//					m_pFrame->SetActiveWindow();			
//					GetActiveWindow();
					ShowWindow( SW_SHOWNORMAL );
				m_message.AddLine(str,FALSE);
			}break;
			case MSG_ERROR:
			{
				m_message.AddLine(str,FALSE);break;
//				MessageBeep((WORD)-1);
//				Beep(151*pow(1.06,12), 1000);
			}break;
			case MSG_LOG:
			{
				CString strPrompt;
				m_Prompt.GetWindowText(strPrompt);
				m_message.AddLine(strPrompt+_T(" : ") + str,FALSE);
			}break;
			case MSG_DONE:
			{
				CString strPrompt;
				m_Prompt.GetWindowText(strPrompt);
				m_message.AddLine(strPrompt+_T(" : ") + str,FALSE);
			}break;
			default:
				m_message.AddLine(str,FALSE);break;
		}
}

