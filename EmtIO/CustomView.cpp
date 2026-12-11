// CustomView.cpp : implementation file
//

#include "stdafx.h"
//#include "	\ add additional includes here"
#include "CustomView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCustomView

IMPLEMENT_DYNCREATE(CCustomView, CView)

CCustomView::CCustomView()
{
}

CCustomView::~CCustomView()
{
}


BEGIN_MESSAGE_MAP(CCustomView, CView)
	//{{AFX_MSG_MAP(CCustomView)
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCustomView drawing

void CCustomView::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: add draw code here
}

/////////////////////////////////////////////////////////////////////////////
// CCustomView diagnostics

#ifdef _DEBUG
void CCustomView::AssertValid() const
{
	CView::AssertValid();
}

void CCustomView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCustomView message handlers

void CCustomView::DoDataExchange(CDataExchange* pDX) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CView::DoDataExchange(pDX);
}

BOOL CCustomView::OnEraseBkgnd(CDC* pDC) 
{
	// TODO: Add your message handler code here and/or call default
	CRect rect;
	GetClientRect(rect);
	pDC->PatBlt(0, 0, rect.right, rect.bottom, BLACKNESS);
	TRACE0("CCustomView::OnEraseBkgnd!\n");
	return TRUE;
//	return CView::OnEraseBkgnd(pDC);
}
