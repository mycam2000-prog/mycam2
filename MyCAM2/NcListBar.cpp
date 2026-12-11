// NcListBar.cpp : right-docked NC program list pane.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "NcListBar.h"
#include "MainFrm.h"
#include "MyCAM2Doc.h"
#include "MyCAM2View.h"
#include "../mydraw/Cl_Ele.h"
#include "../Interface/VC/messagedef.h"

/////////////////////////////////////////////////////////////////////////////
// CNcColorListBox

BEGIN_MESSAGE_MAP(CNcColorListBox, CListBox)
	ON_WM_DRAWITEM_REFLECT()
	ON_WM_MEASUREITEM_REFLECT()
END_MESSAGE_MAP()


void CNcColorListBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if (lpDrawItemStruct->itemID == (UINT)-1)
		return;

	CDC dc;
	dc.Attach(lpDrawItemStruct->hDC);

	CString str;
	GetText(lpDrawItemStruct->itemID, str);

	COLORREF crOldText = dc.GetTextColor();
	COLORREF crOldBk = dc.GetBkColor();
	int nOldBkMode = dc.GetBkMode();

	// fill the row background (selection highlight vs white)
	BOOL bSel = (lpDrawItemStruct->itemState & ODS_SELECTED) != 0;
	COLORREF bg  = bSel ? ::GetSysColor(COLOR_HIGHLIGHT) : RGB(255, 255, 255);
	COLORREF def = bSel ? ::GetSysColor(COLOR_HIGHLIGHTTEXT) : ::GetSysColor(COLOR_WINDOWTEXT);
	dc.FillSolidRect(&lpDrawItemStruct->rcItem, bg);
	dc.SetBkMode(TRANSPARENT);

	// vertically center the text in the item
	TEXTMETRIC tm;
	dc.GetTextMetrics(&tm);
	int x = lpDrawItemStruct->rcItem.left + 3;
	int y = lpDrawItemStruct->rcItem.top +
		(lpDrawItemStruct->rcItem.bottom - lpDrawItemStruct->rcItem.top - tm.tmHeight) / 2;

	// walk the block; color ONLY the "G02"/"G03" tokens, draw the rest in def color
	int len = str.GetLength();
	int i = 0, start = 0;
	while (i < len)
	{
		COLORREF tokCol = 0;
		BOOL bTok = FALSE;
		if (i + 3 <= len)
		{
			CString sub = str.Mid(i, 3);
			if (sub == _T("G02")) { bTok = TRUE; tokCol = RGB(128, 0, 0); }
			else if (sub == _T("G03")) { bTok = TRUE; tokCol = RGB(0, 150, 0); }
			else if ((sub == _T("M21")) || (sub == _T("M50"))) { bTok = TRUE; tokCol = RGB(255, 0, 0); }
			else if ((sub == _T("M20")) || (sub == _T("M60"))) { bTok = TRUE; tokCol = RGB(0,255, 0); }
			else if ((sub == _T("M00")) || (sub == _T("M01"))) { bTok = TRUE; tokCol = RGB(255,  0,255); }
		}
		if (bTok)
		{
			if (i > start)   // flush the pending default-color run
			{
				CString run = str.Mid(start, i - start);
				dc.SetTextColor(def);
				dc.TextOut(x, y, run);
				x += dc.GetTextExtent(run).cx;
			}
			CString tok = str.Mid(i, 3);
			dc.SetTextColor(tokCol);
			dc.TextOut(x, y, tok);
			x += dc.GetTextExtent(tok).cx;
			i += 3;
			start = i;
		}
		else
			i++;
	}
	if (len > start)     // trailing run
	{
		CString run = str.Mid(start);
		dc.SetTextColor(def);
		dc.TextOut(x, y, run);
	}

	dc.SetBkMode(nOldBkMode);

	if (lpDrawItemStruct->itemState & ODS_FOCUS)
		dc.DrawFocusRect(&lpDrawItemStruct->rcItem);

	dc.SetTextColor(crOldText);
	dc.SetBkColor(crOldBk);
	dc.Detach();
}

void CNcColorListBox::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	CDC* pDC = GetDC();
	TEXTMETRIC tm;
	CFont* pFont = GetFont();
	CFont* pOld = NULL;
	if (pFont)
		pOld = pDC->SelectObject(pFont);
	pDC->GetTextMetrics(&tm);
	if (pOld)
		pDC->SelectObject(pOld);
	ReleaseDC(pDC);
	lpMeasureItemStruct->itemHeight = tm.tmHeight + 2;
}


/////////////////////////////////////////////////////////////////////////////
// CNcListBar

IMPLEMENT_DYNAMIC(CNcListBar, CDockablePane)

CNcListBar::CNcListBar()
{
	m_bSelfSelect = false;
}

CNcListBar::~CNcListBar()
{
}


BEGIN_MESSAGE_MAP(CNcListBar, CDockablePane)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_LBN_SELCHANGE(IDC_NC_LISTBOX, OnSelChange)
	ON_LBN_DBLCLK(IDC_NC_LISTBOX, OnDblClk)
END_MESSAGE_MAP()


int CNcListBar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDockablePane::OnCreate(lpCreateStruct) == -1)
		return -1;

	CRect rectDummy;
	rectDummy.SetRectEmpty();

	// owner-drawn so each NC block can be colored by its G-code
	if (!m_list.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | LBS_NOINTEGRALHEIGHT | LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS,
		rectDummy, this, IDC_NC_LISTBOX))
	{
		TRACE0("Failed to create NC list box.\n");
		return -1;
	}

  ShowPane(FALSE, FALSE, FALSE);

	return 0;
}


void CNcListBar::OnSize(UINT nType, int cx, int cy)
{
	CDockablePane::OnSize(nType, cx, cy);
	AdjustLayout();
}


void CNcListBar::AdjustLayout()
{
	if (GetSafeHwnd() == NULL)
		return;

	CRect rectClient;
	GetClientRect(rectClient);

	m_list.SetWindowPos(NULL, rectClient.left + 1, rectClient.top + 1,
		rectClient.Width() - 2, rectClient.Height() - 2, SWP_NOACTIVATE | SWP_NOZORDER);
}


// Rebuild the list from the trace element chain. Each row keeps a pointer back
// to its CCl_Ele so selection can be mapped both ways.
void CNcListBar::FillFromHead(CCl_Ele * pHead)
{
	if (GetSafeHwnd() == NULL)
		return;

	m_bSelfSelect = true;
	m_list.ResetContent();
	m_eleArr.RemoveAll();

	int nWidth = 0;
	CClientDC dc(&m_list);
	CFont * pOld = dc.SelectObject(m_list.GetFont());

	CCl_Ele * pEle = pHead;
	while (pEle != NULL)
	{
		CString str = pEle->GetNCString();
		str.TrimRight();
		int idx = m_list.AddString(str);
		if (idx >= 0)
		{
			m_list.SetItemDataPtr(idx, (void*)pEle);
			m_eleArr.Add((void*)pEle);
			CSize sz = dc.GetTextExtent(str);
			if (sz.cx > nWidth)
				nWidth = sz.cx;
		}
		pEle = pEle->GetNext();
	}

	dc.SelectObject(pOld);
	m_list.SetHorizontalExtent(nWidth + 8);
	m_bSelfSelect = false;

	ShowPane(TRUE, FALSE, TRUE);   // reveal the pane when a trace file is loaded
}



// Highlight the row that belongs to pEle and scroll it into view.
void CNcListBar::SelectByEle(CCl_Ele * pEle)
{
	if (GetSafeHwnd() == NULL || pEle == NULL)
		return;

	int cnt = (int)m_eleArr.GetSize();
	for (int i = 0; i < cnt; i++)
	{
		if ((CCl_Ele*)m_eleArr.GetAt(i) == pEle)
		{
			m_bSelfSelect = true;
			m_list.SetCurSel(i);
			m_list.SetTopIndex(i);
			m_bSelfSelect = false;
			return;
		}
	}
}


void CNcListBar::ClearList()
{
	if (GetSafeHwnd() == NULL)
		return;
	m_bSelfSelect = true;
	m_list.ResetContent();
	m_eleArr.RemoveAll();
	m_bSelfSelect = false;

	SetWindowText(_T("NC Program"));   // drop the file name from the caption
	ShowPane(FALSE, FALSE, FALSE);     // hide the pane when the trace ends
}


// Append the loaded NC file name to the pane caption: "NC Program - foo.nc".
void CNcListBar::SetTitle(LPCTSTR lpszPath)
{
	if (GetSafeHwnd() == NULL)
		return;

	CString path = lpszPath;
	int pos = path.ReverseFind(_T('\\'));
	int pos2 = path.ReverseFind(_T('/'));
	if (pos2 > pos)
		pos = pos2;
	CString name = (pos >= 0) ? path.Mid(pos + 1) : path;

	CString caption = _T("NC Program");
	if (!name.IsEmpty())
		caption += _T(" - ") + path;//name;
	SetWindowText(caption);
}


void CNcListBar::OnSelChange()
{
	OnDblClk();
}


// A user click/double-click jumps the 3D trace to the picked element by
// posting EMT_TRACE_GOTO to the active view (which routes it to CNC_Trace).
void CNcListBar::OnDblClk()
{
	if (m_bSelfSelect)
		return;

	int sel = m_list.GetCurSel();
	if (sel < 0 || sel >= (int)m_eleArr.GetSize())
		return;

	CCl_Ele * pEle = (CCl_Ele*)m_eleArr.GetAt(sel);
	if (pEle == NULL)
		return;

	CMainFrame * pFrm = (CMainFrame*)AfxGetMainWnd();
	if (pFrm == NULL || pFrm->m_pDoc == NULL)
		return;
	CMyCAM2View * pView = pFrm->m_pDoc->m_pView;
	if (pView == NULL)
		return;

	::SendMessage(pView->GetSafeHwnd(), WM_USER_RULER, EMT_TRACE_GOTO, (LPARAM)pEle);
}
