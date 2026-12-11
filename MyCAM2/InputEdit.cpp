// InputEdit.cpp : implementation file
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "LogListBox.h"

#include "InputEdit.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInputEdit

CInputEdit::CInputEdit()
{
	m_hwndNotify = NULL;
	m_pLog = NULL;
	m_nCurrentLine = 0;
//	m_commandPrompt.LoadString(IDS_COMMAND_PROMPT);
//	m_prompt.Create(_T("Command"), WS_VISIBLE, CRect(0,0,0,0), this, IDS_COMMAND_PROMPT);
}

CInputEdit::~CInputEdit()
{
}


BEGIN_MESSAGE_MAP(CInputEdit, CEdit)
	//{{AFX_MSG_MAP(CInputEdit)
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_WM_KILLFOCUS()
	ON_WM_SETFOCUS()
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER_INPUTDATA, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageInputCommand)
//	ON_MESSAGE(WM_KEYDOWN, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageKeyDown)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CInputEdit message handlers
BOOL CInputEdit::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
    {
        OnChar(VK_RETURN, 0, 0);
        return TRUE;
    }
    return CEdit::PreTranslateMessage(pMsg);
}
void CInputEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
//	TRACE("CInputEdit::OnChar()\n");
	// TODO: Add your message handler code here and/or call default
 	switch(nChar)
	{
		case VK_ESCAPE:
		{
			StartCommandMode();
			m_line.Empty();
			::SendMessage(m_hwndView, WM_USER_RUNCOMMAND, nChar, (LPARAM)(LPCTSTR)m_line);
			return;
		}break;
		case VK_TAB:
		{
			::SendMessage(m_hwndView, WM_USER_RUNCOMMAND, nChar, (LPARAM)nChar);
		}break;
		case VK_SPACE:
		case VK_RETURN:
		{
 			GetWindowText(m_line);
			m_line.Trim();

			CString prompt(m_commandPrompt);
			prompt.Trim();
//			if(m_line.GetLength() == prompt.GetLength())
//			{
//				StartCommandMode();
//				return;
//			}

			if(GetMode() == commandMode)
			{
				if (m_hwndNotify && ::IsWindow(m_hwndNotify))
				{
					::SendMessage(m_hwndView, WM_USER_RUNCOMMAND, nChar, (LPARAM)(LPCTSTR)m_line);
				}
//				m_history.Add(m_line);
//				m_nCurrentLine = m_history.GetSize();
			}
			else if(GetMode() == queryMode)
			{
				if (m_hwndNotify && ::IsWindow(m_hwndNotify))
				{
					TRACE("query string = %s\n", m_line.Right(m_line.GetLength() - m_queryPrompt.GetLength()));
					::PostMessage(m_hwndNotify, WM_USER_INPUTDATA, 0,
						(LPARAM)(LPCTSTR)m_line.Right(m_line.GetLength() - m_queryPrompt.GetLength()));
				}
			}
			ASSERT_VALID(m_pLog);
//			m_pLog->AddLine(m_line);
				StartCommandMode();
			return;
		}
/*		default:
		{
			if (m_hwndNotify && ::IsWindow(m_hwndNotify))
			{
				TRACE("query string = %s\n", m_line.Right(m_line.GetLength() - m_queryPrompt.GetLength()));
				::PostMessage(m_hwndNotify, WM_USER_INPUTDATA, 0,
					(LPARAM)(LPCTSTR)m_line.Right(m_line.GetLength() - m_queryPrompt.GetLength()));
			}
		}break;
*/
	}
	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

void CInputEdit::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
#if 0
	if (nChar == VK_UP)
	{
/*		if (m_history.GetSize())
		{
			ASSERT(m_nCurrentLine <= m_history.GetSize());
			m_nCurrentLine = max(0, m_nCurrentLine-1);
			SetSel(0, -1);
			ReplaceSel(m_history[m_nCurrentLine]);
		}
*/
//			return;
	}
	else if (nChar == VK_DOWN)
	{
/*		if (m_history.GetSize())
		{
			ASSERT(m_nCurrentLine >= 0);
			m_nCurrentLine = min(m_nCurrentLine+1, m_history.GetSize()-1);
			SetSel(0, -1);
			ReplaceSel(m_history[m_nCurrentLine]);
		} 
*/
//			return;
	}
	else if(nChar == VK_TAB)
	{
		return;
	}

/*	else if(nChar > 127)
	{
		OnChar(nChar, nRepCnt, nFlags) ;
		return;
	}
*/
#endif
 	CEdit::OnKeyDown(nChar, nRepCnt, nFlags);
}

/*
// 한글모드로 전환하는 함수
void CInputEdit::SetHanMode(HWND hWnd)
{
HIMC hIMC = ImmGetContext(hWnd);
DWORD dwConv, dwSent;
DWORD dwTemp;

ImmGetConversionStatus(hIMC,&dwConv,&dwSent);
dwTemp = dwConv & ~IME_CMODE_LANGUAGE;
dwTemp |= IME_CMODE_NATIVE;
dwConv = dwTemp;
ImmSetConversionStatus(hIMC,dwConv,dwSent);
ImmReleaseContext(hWnd,hIMC);
}

// 영문모드로 전환하는 함수
void CInputEdit::SetEngMode(HWND hWnd)
{
HIMC hIMC = ImmGetContext(hWnd);
DWORD dwConv, dwSent;
DWORD dwTemp;

ImmGetConversionStatus(hIMC,&dwConv,&dwSent);
dwTemp = dwConv & ~IME_CMODE_LANGUAGE;
dwTemp |= IME_CMODE_ALPHANUMERIC;
dwConv = dwTemp;
ImmSetConversionStatus(hIMC,dwConv,dwSent);
ImmReleaseContext(hWnd,hIMC);
}
*/
void CInputEdit::StartCommandMode()
{
	// must set m_hwndNotify and m_pLog
	ASSERT(m_hwndNotify);
	ASSERT_VALID(m_pLog);

	SetSel(0, -1);
	ReplaceSel(m_commandPrompt);
	SetMode(commandMode);
}

void CInputEdit::StartQueryMode(LPCTSTR lpszPrompt)
{
	// must set m_hwndNotify and m_pLog
	ASSERT(m_hwndNotify);
	ASSERT_VALID(m_pLog);

	m_queryPrompt = lpszPrompt;

	SetSel(0, -1);
	ReplaceSel(lpszPrompt);
	SetMode(queryMode);
}

void CInputEdit::StartQueryMode(int no)
{
	CString str;
	str.LoadString(no);
	StartQueryMode(str);
}

void CInputEdit::OnSize(UINT nType, int cx, int cy)
{
	CEdit::OnSize(nType, cx, cy);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


int CInputEdit::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CEdit::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
//	m_prompt.Create(_T("Command"), WS_VISIBLE, CRect(0,0,0,0), this, IDS_COMMAND_PROMPT);

	return 0;
}


void CInputEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CInputEdit::OnSetFocus(CWnd* pOldWnd)
{
	CEdit::OnSetFocus(pOldWnd);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	//::SetFocus(pOldWnd->GetSafeHwnd());
}
void CInputEdit::OnMessageInputCommand(WPARAM wParam, LPARAM lParam) 
{
	UINT * nChar = (UINT*)wParam;
//	CEdit::OnChar(*nChar, 1, 57);
//	AddLine(strMsg);
}

/*
void CInputEdit::OnMessageKeyDown(WPARAM wParam, LPARAM lParam) 
{
	UINT * nChar = (UINT*)wParam;
//	CEdit::OnChar(*nChar, 1, 57);
//	AddLine(strMsg);
}
*/

LRESULT CInputEdit::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(message)
	{
	case WM_IME_STARTCOMPOSITION:
		m_bIsComposition = TRUE;
		break;
	case WM_IME_ENDCOMPOSITION:
		m_bIsComposition = FALSE;
		// TODO : Post a specified user message to its parent
//		::PostMessage(m_hwndView, WM_KEYDOWN, wParam, lParam);
		break;
	case WM_IME_COMPOSITION:
		break;
	}

	return CEdit::DefWindowProc(message, wParam, lParam);
}
