// MyBarView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "MyBarView.h"


// CMyBarView

IMPLEMENT_DYNAMIC(CMyBarView, CDockablePane)

CMyBarView::CMyBarView()
{

}

CMyBarView::~CMyBarView()
{
}


BEGIN_MESSAGE_MAP(CMyBarView, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CMyBarView 메시지 처리기입니다.




int CMyBarView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// 뷰를 만듭니다.
	if (!m_ctrlMyBar.Create(CMyLogDlg::IDD, this))
	{
		TRACE0("MyBar 뷰를 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}

	return 0;
}


void CMyBarView::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	AdjustLayout();
}


void CMyBarView::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
	{
		return;
	}

	CRect rectClient;
	GetClientRect(rectClient);

	m_ctrlMyBar.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + 1, rectClient.Width() - 2, rectClient.Height() - 2, SWP_NOACTIVATE | SWP_NOZORDER);
}

