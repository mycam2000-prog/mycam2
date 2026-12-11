// LogEdit.cpp : implementation file
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "LogEdit.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLogEdit

CLogEdit::CLogEdit()
{
}

CLogEdit::~CLogEdit()
{
}


BEGIN_MESSAGE_MAP(CLogEdit, CEdit)
	//{{AFX_MSG_MAP(CLogEdit)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_USER_LOG, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageLogCommand)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLogEdit message handlers

void CLogEdit::AddLine(int no)
{
	CString str;
	str.LoadString(no);
	AddLine(str);
}

void CLogEdit::AddLine(LPCTSTR lpszLine)
{
/*
CString str = lpszLine;
	AddString(str);
	int n = GetCount();
	if(n > 30)
		DeleteString(0);
	SetTopIndex(n - 3);
	GetText(0, str);
//	Invalidate();
*/
	/*
	CString str = lpszLine;
	if (str.GetLength() <= 0)
	{
		ReplaceSel(_T("\r\n"));
		return;
	}
	CString temp;
	int cnt;
	cnt = str.Find(_T("\n"));
	while(cnt > 0)
	{
		temp = str.Left(cnt-1);
		ReplaceSel(temp);
		ReplaceSel(_T("\r\n"));
		str.Delete(0,cnt+1);
		cnt = str.Find(_T("\n"));
	}
	if (str.GetLength() > 0)
	{
		ReplaceSel(str);
		ReplaceSel(_T("\r\n"));
	}
*/
	

	int nLen = GetWindowTextLength();
	SetSel(nLen, nLen);
	if (nLen > 0)
		ReplaceSel(_T("\r\n"));
	ReplaceSel(lpszLine);

	// scroll the text into view
	nLen = GetWindowTextLength();
	CPoint point = PosFromChar(nLen);
	CRect rect;
	GetClientRect(&rect);

	// scroll the bottom into view
	bool bScrolled = false;
	while (point.y > rect.bottom)
	{
		LineScroll(1);
		point = PosFromChar(nLen);
		bScrolled = true;
	}

	/*
	if (bScrolled)
	{
		this->EnableScrollBar(SB_VERT);
//		ShowScrollBar(SB_VERT, TRUE);
//		Invalidate();
	}
	else
	{
//		ShowScrollBar(SB_VERT, FALSE);
	}
	*/
}

BOOL CLogEdit::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style |= WS_CHILD | WS_BORDER | WS_VSCROLL | ES_AUTOVSCROLL | ES_MULTILINE | ES_READONLY;
	return CEdit::PreCreateWindow(cs);
}

void CLogEdit::OnMessageLogCommand(WPARAM wParam, LPARAM lParam) 
{
	LPCTSTR strMsg = (LPCTSTR)lParam;
	AddLine(strMsg);
}
