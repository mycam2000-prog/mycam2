// MyBarCtrl.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "MyBarCtrl.h"
#include "afxdialogex.h"


// CMyBarCtrl 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMyBarCtrl, CDialogEx)

CMyBarCtrl::CMyBarCtrl(CWnd* pParent /*=NULL*/)
	: CDialogEx(CMyBarCtrl::IDD, pParent)
	, m_strMsg(_T(""))
{

	m_pParent = pParent;
	m_stInput = _T("");
}

CMyBarCtrl::~CMyBarCtrl()
{
}

void CMyBarCtrl::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMyBarCtrl, CDialogEx)
	ON_WM_CREATE()
	ON_WM_SIZE()

	ON_MESSAGE(WM_USER_INPUTDATA, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageCommand)
END_MESSAGE_MAP()


// CMyBarCtrl 메시지 처리기입니다.


BOOL CMyBarCtrl::PreTranslateMessage(MSG* pMsg)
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


int CMyBarCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

 RECT rect;
 GetClientRect(&rect);
	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_log.Create(WS_VISIBLE, CRect(0,0,100,20), this, 1);
	m_Prompt.Create(_T("Command"), WS_VISIBLE, CRect(0,0,0,0), this, IDS_COMMAND_PROMPT);
	m_input.Create(WS_VISIBLE, CRect(0,30,100,50), this, 2);

	return 0;
}



void CMyBarCtrl::OnSize(UINT nType, int cx, int cy)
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
		m_log.MoveWindow(0, 0, r.Width(), r.Height() - size.cy, TRUE);
		m_input.MoveWindow(size.cx, nTop, r.Width() - size.cx, size.cy, TRUE);
}


void CMyBarCtrl::OnMessageCommand(WPARAM wParam, LPARAM lParam) 
{
	int no = LOWORD(lParam);
	int wno = HIWORD(lParam);
	no = LOWORD(wParam);
	wno = HIWORD(wParam);
TRACE0("CMyBarCtrl::OnMessageCommand x=%d,Y=%d\n",LOWORD(lParam),HIWORD(wParam));
}