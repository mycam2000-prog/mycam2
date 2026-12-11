// ImageSelBar.cpp : implementation file
//

#include "stdafx.h"
#include "ImageSelBar.h"

#include "resource.h"

#define ID_IMAGESELBASE  32900

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CImageSelBar

CImageSelBar::CImageSelBar()
{
	m_nColumns = 4;
	m_cxLeftBorder = 3;
	m_cyTopBorder = 3;
	m_cxRightBorder = 3;
	m_cyBottomBorder = 3;
}

BOOL CImageSelBar::Create(CFrameWnd* pParentFrame, UINT nID, UINT nToolBarID)
{
	ASSERT_VALID(pParentFrame);

	DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
//	DWORD dwStyle = WS_CHILD | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
	if (!CreateEx(pParentFrame, TBSTYLE_FLAT, dwStyle, CRect(1,1,1,1), nToolBarID) ||
		!LoadBitmap(nID))
	{
		TRACE0("Failed to create sub toolbar\n");
		return FALSE;
	}
	SetWindowText(_T("Select"));
	EnableDocking(CBRS_ALIGN_ANY);
	SetColumns(1);
	return TRUE;
}

CImageSelBar::~CImageSelBar()
{
}

BEGIN_MESSAGE_MAP(CImageSelBar, CToolBar)
	//{{AFX_MSG_MAP(CImageSelBar)
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CImageSelBar message handlers

void CImageSelBar::OnLButtonDown(UINT nFlags, CPoint point) 
{
	TRACE("CImageSelBar::OnLButtonDown(nFlags=%u, point=(%d,%d)\n",
		nFlags, point.x, point.y);
	int iButton = GetToolBarCtrl().HitTest(&point);
	TRACE("\tiButton = %d\n", iButton);
	if (iButton >= 0)
	{
		Hide();
		::PostMessage(m_wndTarget->GetSafeHwnd(), WM_COMMAND, ID_IMAGESELBASE + iButton, 0);
		return;
	}

	CToolBar::OnLButtonDown(nFlags, point);
}

void CImageSelBar::Hide()
{
	CFrameWnd* pFrame = GetDockingFrame();
	if (pFrame == NULL)
		return;
	////ASSERT_KINDOF(CMiniDockFrameWnd, pFrame);
	CMiniDockFrameWnd* pMini = (CMiniDockFrameWnd*)pFrame;
	pMini->ShowControlBar(this, FALSE, FALSE);
}

void CImageSelBar::SetColumns(UINT nColumns)
{
	m_nColumns = nColumns;
	int nCount = GetToolBarCtrl().GetButtonCount();
	
	for (int i = 0; i < nCount; i++)
	{
		UINT nStyle = GetButtonStyle(i);
		BOOL bWrap = (((i + 1) % nColumns) == 0);
		if (bWrap)
			nStyle |= TBBS_WRAPPED;
		else
			nStyle &= ~TBBS_WRAPPED;
		SetButtonStyle(i, nStyle);
	}
	
	Invalidate();
	GetParentFrame()->RecalcLayout();
}
