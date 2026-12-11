// MyBarCtrl.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "Mylogdlg.h"
#include "afxdialogex.h"
#include "afxdialogex.h"
#include "MessageBoxDlg.h"
#include "../mydraw/Global_draw.h"

#include "..\Interface\VC\messagedef.h"

// CMyBarCtrl 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMyLogDlg, CDialogEx)

CMyLogDlg::CMyLogDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CMyLogDlg::IDD, pParent)
	, m_strMsg(_T(""))
{

	m_pParent = pParent;
	m_stInput = _T("");
}

CMyLogDlg::~CMyLogDlg()
{
}

void CMyLogDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
//	DDX_Control(pDX, IDC_LIST_MSG, m_message);
}


BEGIN_MESSAGE_MAP(CMyLogDlg, CDialogEx)
	ON_WM_CREATE()
	ON_WM_SIZE()

	ON_MESSAGE(WM_USER_RUNCOMMAND, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageCommand)
	ON_MESSAGE(WM_USER_INPUTDATA, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageInputCommand)
	ON_MESSAGE(WM_USER_PROMPT, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessagePromptCommand)
	ON_MESSAGE(WM_USER_LOG, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageLogCommand)
	ON_MESSAGE(WM_USER_MESSAGE_INFO, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageInfo)
	ON_WM_CHAR()
END_MESSAGE_MAP()


// CMyBarCtrl 메시지 처리기입니다.


BOOL CMyLogDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	int nKey = 0;

	switch (pMsg->message)
	{ 
		case WM_KEYDOWN:
			{
				nKey = (int)pMsg->wParam;

				switch (nKey)
				{
				case VK_ESCAPE:   // Esc키가 입력되면 처리 (구현되지 않으면 무시)
					return TRUE;
				case VK_RETURN:   // Enter키가 입력되면 처리 (구현되지 않으면 무시)
					return TRUE;
				}
			}
			break;
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}


int CMyLogDlg::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

 RECT rect;
 GetClientRect(&rect);
	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
//	m_message.Create(WS_VISIBLE, CRect(0,0,100,20), this, 1);
	m_message.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL,CRect(0,0,100,20), this, 1);
	m_Prompt.Create(_T("Command"), WS_VISIBLE, CRect(0,0,0,0), this, IDS_COMMAND_PROMPT);
	m_input.Create(WS_VISIBLE, CRect(0,30,100,50), this, 2);

	m_hPromptWnd = m_Prompt.GetSafeHwnd();
//	m_hlogWnd = m_log.GetSafeHwnd();
	m_hlogWnd = m_message.GetSafeHwnd();
	m_hinputWnd = m_input.GetSafeHwnd();
	return 0;
}



void CMyLogDlg::OnSize(UINT nType, int cx, int cy)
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
		m_Prompt.MoveWindow(0, nTop, size.cx, size.cy, TRUE);
		m_message.MoveWindow(0, 0, r.Width(), r.Height() - size.cy, TRUE);
		m_input.MoveWindow(size.cx, nTop, r.Width() - size.cx, size.cy, TRUE);
//		m_log.MoveWindow(0, 0, r.Width(), 10, TRUE);
}

void CMyLogDlg::SetMessageBoxDlg(HWND hwnd)
{
	m_hMessageBoxDlg = hwnd;
}

void CMyLogDlg::OnMessageInputCommand(WPARAM wParam, LPARAM lParam) 
{
	::SendMessage(m_hinputWnd,WM_USER_LOG,wParam,lParam);
}

void CMyLogDlg::OnMessagePromptCommand(WPARAM wParam, LPARAM lParam) 
{
	switch((int)wParam)
	{
		case MSG_CALL_RESOURCE:	SetPrompt((LPCTSTR)lParam);break;
		case MSG_CALL_DIRECT:	
			SetPrompt((int)lParam);
			break;
		case MSG_ESCAPE:
			m_message.AddLine(((CString*)lParam)->GetBuffer());
			break;
	}
}

void CMyLogDlg::OnMessageLogCommand(WPARAM wParam, LPARAM lParam) 
{
	::SendMessage(m_hlogWnd,WM_USER_LOG,wParam,lParam);
}

void CMyLogDlg::PrintErrorMessage(int no) 
{
/*	switch(no)
	{
		case FLG_NONE:m_log.AddLine(IDS_MESSAGE_NOTFOUND);break;
		case FLG_SAME:m_log.AddLine(IDS_MESSAGE_ANOTHER);break;
		case FLG_NOTFOUND_INT:m_log.AddLine(IDS_MESSAGE_ERROR_1);break;
		case FLG_SYNTAX_ERR:m_log.AddLine(IDS_MESSAGE_ERROR_2);break;
		case FLG_SYNTAX_ERR_NO:m_log.AddLine(IDS_MESSAGE_ERROR_3);break;
		case FLG_UNKNOW_TEXT:m_log.AddLine(IDS_MESSAGE_ERROR_5);break;
		case FLG_LENGTH_SHOT:m_log.AddLine(IDS_MESSAGE_ERROR_6);break;
		case FLG_NOTFOUND_TAN:m_log.AddLine(IDS_MESSAGE_ERROR_7);break;
	}
*/
	MessageBeep((WORD)-1);
}

void CMyLogDlg::OnMessageInfo(WPARAM wParam, LPARAM lParam) 
{
	if(g_isShow_MessageBox() == FALSE)
	 	::SendMessage(m_hMessageBoxDlg,WM_USER_MESSAGE_INFO,wParam,lParam);
	LPCTSTR str;
	str = (LPCTSTR)lParam;
	switch((int)wParam)
	{
		case MSG_COMMAND:
			SetPrompt(str);break;
		case MSG_INFO:
		{
//			m_message.AddLine(_T("\r\n"),FALSE);
			m_message.AddLine(str);
		}break;
		case MSG_ERROR:
		{
			m_message.AddLine(str);
			MessageBeep((WORD)-1);
//				Beep(151*pow((double)1.06,12), 1000);
		}break;
		case MSG_DONE:
		{
			CString strPrompt;
			m_Prompt.GetWindowText(strPrompt);
			m_message.AddLine(strPrompt+_T(" : ") + str);
//				LogWrite(_T(""),strPrompt+_T(" : ") + str);
//				MessageBeep(MB_ICONEXCLAMATION);
		}break;
		case MSG_NONE:
		{
//				CString strPrompt;
//				m_Prompt.GetWindowText(strPrompt);
			m_message.AddLine(str);
		}break;
		case MSG_SPACE:
			{
			UINT ch = 32;
			::PostMessage(m_hinputWnd, WM_USER_INPUTDATA, (WPARAM)&ch,lParam);
			}break;
		default:
		{
//				CString strPrompt;
//				m_Prompt.GetWindowText(strPrompt);
			m_message.AddLine(str);
			
		}break;
	}
}

//ENT_PATTERN_JANG_LIFT
void CMyLogDlg::OnMessageCommand(WPARAM wParam, LPARAM lParam) 
{
	int no = (int)lParam;
/*	switch((int)wParam)
	{
	case MSG_ERROR_NO:
		{
			m_log.AddLine(no);
			MessageBeep((WORD)-1);
		}break;
	  case MSG_ERROR:
			PrintErrorMessage(no);break;
		case MSG_INPUT:
		{
			if(no == FLG_NEXT)
				SetPrompt(IDS_MESSAGE_NEXTPRO);//FLG_CMD
		}break;
		case MSG_COMMAND:
		{
		Beep(131*pow(1.06,12), 1000);
//	Beep(500,500);
			LPCTSTR strMsg = (LPCTSTR)lParam;
			SetPrompt(no);
		}break;
		case MSG_COMMAND_STR:
		{
			TCHAR * strMsg = (TCHAR*)lParam;
			SetPrompt(strMsg);
		}break;
		case MSG_COMMAND_DEFAULT:
		{
			CCreateDraw * pCdraw = reinterpret_cast <CCreateDraw*>(lParam);
			ASSERT(::AfxIsValidAddress(pCdraw,sizeof(CCreateDraw),FALSE));
			no = pCdraw->GetSequenceNo();
			no = pCdraw->GetMessage(no);
			SetPromptDefault(no,pCdraw->GetDefaultStr());
		}break;
	}
*/
}

void CMyLogDlg::SetPromptDefault(int no,CString str)
{
	CString strpmt;
	strpmt.LoadStringW(no);
	int cnt = str.Find('.');
	if(cnt > 0)
	{
		while(str.ReverseFind('0') > cnt)
		{
			str.Delete(str.GetLength()-1);
		}
	}
	SetPrompt(strpmt,str);
}
void CMyLogDlg::SetPrompt(int no)
{
	CString str;
	str.LoadStringW(no);
	SetPrompt(str);
}

void CMyLogDlg::SetPrompt(LPCTSTR lpszPrompt,LPCTSTR lpszDefault)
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



BOOL CMyLogDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
//	m_log.AddLine(_T("Copyright(c) 2012 Worldtek"));
	m_message.AddString	(_T("Copyright(c) 2015 Worldtek"));
	m_input.SetNotifyWindow(GetSafeHwnd());
	m_input.SetLogWindow(&m_message);
	m_input.StartCommandMode();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CMyLogDlg::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnChar(nChar, nRepCnt, nFlags);
}
