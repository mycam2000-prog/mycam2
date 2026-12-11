
// ChildFrm.cpp : CChildFrame 클래스의 구현
//

#include "stdafx.h"
#include "MyCAM2.h"

#include "ChildFrm.h"
#include "mainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

UINT AFX_WM_MY_ACTIVATE_VIEW = ::RegisterWindowMessage(_T("AFX_WM_MY_ACTIVATE_VIEW"));
UINT AFX_WM_GET_COMBO_LAYER = ::RegisterWindowMessage(_T("AFX_WM_GET_COMBO_LAYER"));
// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWndEx)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWndEx)
	ON_WM_MDIACTIVATE()
	ON_WM_CLOSE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

// CChildFrame 생성/소멸

CChildFrame::CChildFrame()
{
	// TODO: 여기에 멤버 초기화 코드를 추가합니다.
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	pFrm->m_listChild.AddTail((void*)this);

}

CChildFrame::~CChildFrame()
{
	int size;
	CMainFrame* pFrm = (CMainFrame*)AfxGetMainWnd();
	size = pFrm->m_listChild.GetSize();
	if(size == 0)
		return;
	POSITION pos = pFrm->m_listChild.Find((void*)this);
	pFrm->m_listChild.RemoveAt(pos);
}


BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서 Window 클래스 또는 스타일을 수정합니다.
	if( !CMDIChildWndEx::PreCreateWindow(cs) )
		return FALSE;

	return TRUE;
}

// CChildFrame 진단

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWndEx::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWndEx::Dump(dc);
}
#endif //_DEBUG

// CChildFrame 메시지 처리기

void CChildFrame::OnMDIActivate(BOOL bActivate, CWnd* pActivateWnd, CWnd* pDeactivateWnd)
{
	CMDIChildWndEx::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (bActivate)
	{
		// 부모 프레임(CMainFrame)으로 이벤트 전달
		if (GetParentFrame() != NULL)
		{
			GetParentFrame()->PostMessage(AFX_WM_MY_ACTIVATE_VIEW, (WPARAM)0, (LPARAM)pActivateWnd);
//			GetParentFrame()->PostMessage(AFX_WM_MY_ACTIVATE_VIEW, (WPARAM)0, (LPARAM)this);
		}
	}
}


BOOL CChildFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
//	m_pView = DYNAMIC_DOWNCAST(CMyCAM2View, m_wndSplitter.GetPane(0, 0));
	return CMDIChildWndEx::OnCreateClient(lpcs, pContext);
}


void CChildFrame::ActivateFrame(int nCmdShow)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	nCmdShow = SW_SHOWMAXIMIZED;

	CMDIChildWndEx::ActivateFrame(nCmdShow);
}


void CChildFrame::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CMDIChildWndEx::OnClose();
}


void CChildFrame::OnDestroy()
{
	CMDIChildWndEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}
