// WireSetGridCtrl.cpp : implementation file
//

#include "stdafx.h"

#include "WireSetGridCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWireSetGridCtrl

CWireSetGridCtrl::CWireSetGridCtrl()
{
}

CWireSetGridCtrl::~CWireSetGridCtrl()
{
}


BEGIN_MESSAGE_MAP(CWireSetGridCtrl, CGridCtrl)
	//{{AFX_MSG_MAP(CWireSetGridCtrl)
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWireSetGridCtrl message handlers

void CWireSetGridCtrl::OnDestroy() 
{
	CGridCtrl::OnDestroy();
	
	// TODO: Add your message handler code here
	
}

void CWireSetGridCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CGridCtrl::OnLButtonDown(nFlags, point);
}

void CWireSetGridCtrl::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	CGridCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
}
