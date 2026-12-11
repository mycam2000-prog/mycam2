#include "stdafx.h"

#include "MemDC.h"
#include "GenericPickerwire.h"

// Messages from the popup to the parent
#define CPN_SELCHANGE        WM_USER + 1001        // Colour Picker Selection change
#define CPN_DROPDOWN         WM_USER + 1002        // Colour Picker drop down
#define CPN_CLOSEUP          WM_USER + 1003        // Colour Picker close up
#define CPN_SELENDOK         WM_USER + 1004        // Colour Picker end OK
#define CPN_SELENDCANCEL     WM_USER + 1005        // Colour Picker end (cancelled)


IMPLEMENT_DYNAMIC(CGenericPickerWire, CButton);

BEGIN_MESSAGE_MAP(CGenericPickerWire, CButton)
//{{AFX_MSG_MAP(CColourPickerDefault)
ON_CONTROL_REFLECT_EX(BN_CLICKED, OnClicked)
ON_WM_CREATE()
//}}AFX_MSG_MAP
ON_MESSAGE(CPN_SELENDOK,     OnSelEndOK)
ON_MESSAGE(CPN_SELENDCANCEL, OnSelEndCancel)
ON_MESSAGE(CPN_SELCHANGE,    OnSelChange)
END_MESSAGE_MAP()

CGenericPickerWire::CGenericPickerWire ()
{
	m_bActive = FALSE;
	m_ptCurrent.x = m_ptCurrent.y = -1;
}

void CGenericPickerWire::PreSubclassWindow() 
{
    ModifyStyle(0, BS_OWNERDRAW);        // Make it owner drawn
    CButton::PreSubclassWindow();
    SetWindowSize();                     // resize appropriately
}

int CGenericPickerWire::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
    if (CButton::OnCreate(lpCreateStruct) == -1)
        return -1;
    
    SetWindowSize();    // resize appropriately
    return 0;
}

POINTS CGenericPickerWire::GetCurSel () const
{ 
    return m_ptCurrent; 
}

void CGenericPickerWire::SetCurSel (POINTS ptCurSel)
{
	m_ptCurrent = ptCurSel;
    if (IsWindow(m_hWnd))
        RedrawWindow();
}

void CGenericPickerWire::NotifyParent (WORD wCode)
{
	CWnd *pParent = GetParent ();
	if (!pParent)
		return;

	pParent->SendMessage (WM_COMMAND, MAKEWPARAM((WORD)GetDlgCtrlID(), wCode), (LPARAM)m_hWnd);
}

LONG CGenericPickerWire::OnSelEndOK(UINT lParam, LONG /*wParam*/)
{
	m_bActive = FALSE;
	
	POINTS ptOld = GetCurSel ();
	POINTS ptNew = MAKEPOINTS(lParam);
	
	SetCurSel(ptNew);
	
	NotifyParent (CBN_CLOSEUP);
	NotifyParent (CBN_SELENDOK);
	
	//CWnd *pParent = GetParent();
	//if (pParent)
	//{
	//pParent->SendMessage(CPN_CLOSEUP, lParam, (WPARAM) GetDlgCtrlID());
	//pParent->SendMessage(CPN_SELENDOK, lParam, (WPARAM) GetDlgCtrlID());
	//}
    if ((ptOld.x != ptNew.x) || (ptOld.y != ptNew.y)) // was a bug in Maunder's code! hehe.
	{
        //if (pParent)
		//	pParent->SendMessage(CPN_SELCHANGE, lParam, (WPARAM) GetDlgCtrlID());
		NotifyParent (CBN_SELCHANGE);
	}
	
	return TRUE;
}

LONG CGenericPickerWire::OnSelEndCancel(UINT lParam, LONG /*wParam*/)
{
    m_bActive = FALSE;
    SetCurSel (MAKEPOINTS(lParam));

	NotifyParent (CBN_CLOSEUP);
	NotifyParent (CBN_SELENDCANCEL);
	
/*    CWnd *pParent = GetParent();
    if (pParent)
	{
        pParent->SendMessage(CPN_CLOSEUP, lParam, (WPARAM) GetDlgCtrlID());
        pParent->SendMessage(CPN_SELENDCANCEL, lParam, (WPARAM) GetDlgCtrlID());
    }
*/	
    return TRUE;
}

LONG CGenericPickerWire::OnSelChange(UINT lParam, LONG /*wParam*/)
{
    //if (m_bTrackSelection)
	SetCurSel (MAKEPOINTS(lParam));
	
/*    CWnd *pParent = GetParent();
    if (pParent)
		pParent->SendMessage(CPN_SELCHANGE, lParam, (WPARAM) GetDlgCtrlID());
*/

	NotifyParent (CBN_SELCHANGE);
	
    return TRUE;
}

void CGenericPickerWire::SetWindowSize()
{
    // Get size dimensions of edges
    CSize MarginSize(::GetSystemMetrics(SM_CXEDGE), ::GetSystemMetrics(SM_CYEDGE));
	
    // Get size of dropdown arrow
    int nArrowWidth = max(::GetSystemMetrics(SM_CXHTHUMB), 5*MarginSize.cx);
    int nArrowHeight = max(::GetSystemMetrics(SM_CYVTHUMB), 5*MarginSize.cy);
    CSize ArrowSize(max(nArrowWidth, nArrowHeight), max(nArrowWidth, nArrowHeight));
	
    // Get window size
    CRect rect;
    GetWindowRect(rect);
	
    CWnd* pParent = GetParent();
    if (pParent)
        pParent->ScreenToClient(rect);
	
    // Set window size at least as wide as 2 arrows, and as high as arrow + margins
    int nWidth = max(rect.Width(), 2*ArrowSize.cx + 2*MarginSize.cx);
	int nHeight = max( rect.Height(), ArrowSize.cy+2*MarginSize.cy);
	
    MoveWindow(rect.left, rect.top, nWidth, nHeight, TRUE);
	
    // Get the new coords of this window
    GetWindowRect(rect);
    ScreenToClient(rect);
	
    // Get the rect where the arrow goes, and convert to client coords.
    m_ArrowRect.SetRect(rect.right - ArrowSize.cx - MarginSize.cx, 
		rect.top + MarginSize.cy, rect.right - MarginSize.cx,
		rect.bottom - MarginSize.cy);
}

void RGB2HSL_(unsigned long clr, long & hsl_h, long & hsl_s, long & hsl_l)
{
  const long var_r = GetRValue(clr) << 2;
  const long var_g = GetGValue(clr) << 2;
  const long var_b = GetBValue(clr) << 2;
  
  const long var_min = min(var_r, min(var_g, var_b));
  const long var_max = max(var_r, max(var_g, var_b));

  const long del_max  = var_max - var_min;
  
  hsl_l = (var_max + var_min) >> 1;
  
  if(del_max == 0)
  {
    hsl_h = 0;
    hsl_s = 0;
  }
  else
  {
    if(hsl_l < 512)
    {
      hsl_s = (del_max << 10) / (var_max + var_min);
    }
    else
    {
      hsl_s = (del_max << 10) / (2048 - var_max - var_min);
    }
    
    const long temp = (var_max << 9) / 3 / del_max + (del_max << 9) / del_max;

    const long del_r = temp - ((var_r << 9) / 3) / del_max;
    const long del_g = temp - ((var_g << 9) / 3) / del_max;
    const long del_b = temp - ((var_b << 9) / 3) / del_max;
    
    if(var_r == var_max)
    {
      hsl_h = del_b - del_g;
    }
    else if(var_g == var_max)
    {
      hsl_h = (1024 / 3) + del_r - del_b;
    }
    else if(var_b == var_max)
    {
      hsl_h = (2048 / 3) + del_g - del_r;
    }
    
    if(hsl_h < 0)
    {
      hsl_h += 1024;
    }
    else if(hsl_h > 1024)
    {
      hsl_h -= 1024;
    }
  }
}

long HUE2RGB_(long var_1, long var_2, long var_h)
{
  if(var_h < 0)
  {
    var_h += 1024;
  }
  else if(var_h > 1024)
  {
    var_h -= 1024;
  }

  const long temp1 = 3 * var_h;
  if(temp1 < 512)
  {
    return (var_1 + (((3 * var_2 * var_h) >> 9) - ((3 * var_1 * var_h) >> 9)));
  }
  else if(var_h < 512)
  {
    return var_2;
  }
  else if(temp1 < 2048)
  {
    const long temp2 = 4096 - (temp1 << 1);
    return (var_1 + ((var_2 * temp2 - var_1 * temp2) >> 10));
  }
  
  return var_1;
}

COLORREF HSL2RGB_(long hsl_h, long hsl_s, long hsl_l)
{
  BYTE clrR = 0, clrG = 0, clrB = 0;
  long var_1 = 0, var_2 = 0;

  const long var_h = hsl_h;
  const long var_s = hsl_s;
  const long var_l = hsl_l;

  if(hsl_s == 0)
  {
    clrR = clrG = clrB = (BYTE)(var_l >> 2);
  }
  else
  {
    if(var_l < 512)
    {
      var_2 = var_l + ((var_l * var_s) >> 10);
    }
    else
    {
      var_2 = var_l + var_s - ((var_l * var_s) >> 10);
    }

    var_1 = (var_l << 1) - var_2;

    clrR = (BYTE)(HUE2RGB_(var_1, var_2, var_h + (1024 / 3)) >> 2);
    clrG = (BYTE)(HUE2RGB_(var_1, var_2, var_h) >> 2);
    clrB = (BYTE)(HUE2RGB_(var_1, var_2, var_h - (1024 / 3)) >> 2);
  }

  return RGB(clrR, clrG, clrB);
}

void RGB2HSL(COLORREF clr, double & hue, double & saturation, double & lightness)
{
  long hsl_h = 0, hsl_s = 0, hsl_l = 0;
  RGB2HSL_(clr, hsl_h, hsl_s, hsl_l);

  // long to double
  hue = 2.0 * 3.141592 * (double)hsl_h / 1024.0;
  saturation = (double)hsl_s / 1024.0;
  lightness = (double)hsl_l / 1024.0;
}

//
// HSL to RGB conversion
//
// @param hue : [in] double, input hue value (0 ~ 2*PI)
// @param saturation : [in] double, input saturation value (0% ~ 100%)
// @param lightnelss : [in] double, input lightness value (0% ~ 100%)
//
// @return converted RGB color value from the input HSL value
COLORREF HSL2RGB(double hue, double saturation, double lightness)
{
  // double to long
  const long hsl_h = (long)(hue / 2.0 / 3.141592 * 1024.0);
  const long hsl_s = (long)(saturation * 1024.0);
  const long hsl_l = (long)(lightness * 1024.0);

  return HSL2RGB_(hsl_h, hsl_s, hsl_l);
}
COLORREF CGenericPickerWire::CalcComplemental(COLORREF clr)
{
	COLORREF rt;
	int r,g,b;
	b = clr & 0xff;
	g = clr >> 8;
	g = g &  0xff;
	r = clr >> 16;
	r = r &  0xff;
	if((r != g) && (r != b) && (g != b))
	{
		switch(clr)
		{
			case 0x134c00:
			case 0x4c9900:
			case 0x26424c:
				return 0xffffff;
			case 0x7f3f6f:
			case 0x7f001f:
			case 0xcc3300:
				return 0;
		}
		if(clr == 0x134c00)
			return 0xffffff;
		long hsl_h = 0, hsl_s = 0, hsl_l = 0;
		RGB2HSL_(clr, hsl_h, hsl_s, hsl_l);   // CONV RGB to HSL
		hsl_h += 0x200;                       // HUE, ADD 180 deg (0x200 = 0x400 / 2)
		hsl_h &= 0x7ff;                       // HUE, MOD 360 deg to HUE
		rt = HSL2RGB_(hsl_h, hsl_s, hsl_l); // CONV HSL to RGB
	}
	else 
	{
		if(clr <= 0x994c4c)
			rt = 0xffffff;
		else 
			rt = 0x0;
	}
  return rt;
}

void CGenericPickerWire::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
    ASSERT(lpDrawItemStruct);

	CDC* pDC   = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rect = lpDrawItemStruct->rcItem;
	UINT state = lpDrawItemStruct->itemState;

	CString strText;
	GetWindowText(strText);

	// draw the control edges (DrawFrameControl is handy!)

	if (state & ODS_SELECTED)
		pDC->DrawFrameControl(rect, DFC_BUTTON, DFCS_BUTTONPUSH | DFCS_PUSHED);
	else
		pDC->DrawFrameControl(rect, DFC_BUTTON, DFCS_BUTTONPUSH);

	// Deflate the drawing rect by the size of the button's edges

	rect.DeflateRect( CSize(GetSystemMetrics(SM_CXEDGE), GetSystemMetrics(SM_CYEDGE)));

	DrawItemSubStruct dis;
	dis.pDC		= pDC;
	dis.rcItem	= rect;
	dis.nColumn = m_ptCurrent.x;
	dis.nRow	= m_ptCurrent.y;
	dis.bSelected = TRUE;
	
	DrawSubItem (dis);
TRACE(_T("CGenericPicker = col %d,row %d\n"),GetCurSel().x,GetCurSel().y);
	DrawSubItemTxt (pDC,rect,state,GetCurSel(),strText);

	// Draw the text
/*
	if (!strText.IsEmpty())
	{
		CSize Extent = pDC->GetTextExtent(strText);
		CPoint pt( rect.CenterPoint().x - Extent.cx/2, 
			rect.CenterPoint().y - Extent.cy/2 );

		if (state & ODS_SELECTED) 
			pt.Offset(1,1);

		int nMode = pDC->SetBkMode(TRANSPARENT);
		COLORREF col_com;
		COLORREF col_txt;
		col_txt = GetDefaultColour (m_ptCurrent.y + 16 * m_ptCurrent.x);
		col_com = CalcComplemental(col_txt);
		pDC->SetTextColor(col_com);

		if (state & ODS_DISABLED)
			pDC->DrawState(pt, Extent, strText, DSS_DISABLED, TRUE, 0, (HBRUSH)NULL);
		else
			pDC->TextOut(pt.x, pt.y, strText);

		pDC->SetBkMode(nMode);
	}
*/


/*
	CDC*    pDC     = CDC::FromHandle(lpDrawItemStruct->hDC);
    CRect   rect    = lpDrawItemStruct->rcItem;
    UINT    state   = lpDrawItemStruct->itemState;
    CString m_strText;
	
    CSize Margins(::GetSystemMetrics(SM_CXEDGE), ::GetSystemMetrics(SM_CYEDGE));
	
    // Draw arrow
    if (m_bActive) state |= ODS_SELECTED;
    pDC->DrawFrameControl(&m_ArrowRect, DFC_SCROLL, DFCS_SCROLLDOWN  | 
		((state & ODS_SELECTED) ? DFCS_PUSHED : 0) |
		((state & ODS_DISABLED) ? DFCS_INACTIVE : 0));
	
    pDC->DrawEdge(rect, EDGE_SUNKEN, BF_RECT);
	
    // Must reduce the size of the "client" area of the button due to edge thickness.
    rect.DeflateRect(Margins.cx, Margins.cy);
	
    // Fill remaining area with colour
    rect.right -= m_ArrowRect.Width();
	
	// Hand over drawing to the inheriting class.
	DrawItemSubStruct dis;
	dis.pDC		= pDC;
	dis.rcItem	= rect;
	dis.nColumn = m_ptCurrent.x;
	dis.nRow	= m_ptCurrent.y;
	dis.bSelected = TRUE;
	
	DrawSubItem (dis);
*/

/*	//	CBrush brush( ::GetSysColor(COLOR_3DFACE) );
	//	CBrush* pOldBrush = (CBrush*) pDC->SelectObject(&brush);
	//	pDC->SelectStockObject(NULL_PEN);
	//	pDC->Rectangle(rect);
	//	pDC->SelectObject(pOldBrush);
	pDC->FillSolidRect (&rect, CGlobals::GetDefaultColour (m_nColour));
	
	  // Draw the window text (if any)
	  GetWindowText(m_strText);
	  if (m_strText.GetLength())
	  {
	  pDC->SetBkMode(TRANSPARENT);
	  if (state & ODS_DISABLED)
	  {
	  rect.OffsetRect(1,1);
	  pDC->SetTextColor(::GetSysColor(COLOR_3DHILIGHT));
	  pDC->DrawText(m_strText, rect, DT_CENTER|DT_SINGLELINE|DT_VCENTER);
	  rect.OffsetRect(-1,-1);
	  pDC->SetTextColor(::GetSysColor(COLOR_3DSHADOW));
	  pDC->DrawText(m_strText, rect, DT_CENTER|DT_SINGLELINE|DT_VCENTER);
	  }
	  else
	  {
	  //pDC->SetTextColor((m_crColourText == CLR_DEFAULT)? 0 : m_crColourText);
	  //pDC->DrawText(m_strText, rect, DT_CENTER|DT_SINGLELINE|DT_VCENTER);
	  }
	  }
	*/
/*	
    // Draw focus rect
    if (state & ODS_FOCUS) 
    {
        rect.DeflateRect(1,1);
        pDC->DrawFocusRect(rect);
    }
		*/
}

///////////////////////////////////////////////////////////////////////////////




///////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////

BOOL CGenericPickerWire::OnClicked()
{
    m_bActive = TRUE;
    CRect rect;
    GetWindowRect(rect);
		CWnd* pParent = GetParent();
//    if (pParent)
//        pParent->ScreenToClient(rect);

    new CGenericPickerPopupWire (CPoint(rect.left, rect.bottom),// Point to display popup
		GetCurSel(),										// Selected colour
		//-1,												// default code
		this,												// parent
		0													// Put in to handle things for Iain's flavour of CColourPopup
		);
	
    if (pParent)
        pParent->SendMessage(CPN_DROPDOWN, LPARAMFROMPOINTS(GetCurSel ()), (WPARAM) GetDlgCtrlID());
	
	// this comment by C Maunder
    // Docs say I should return FALSE to stop the parent also getting the message.
    // HA! What a joke.
	
    return TRUE;
}

///////////////////////////////////////////////////////////////////////////////





///////////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CGenericPickerPopupWire, CWnd)
//{{AFX_MSG_MAP(CColourPopupDefault)
ON_WM_NCDESTROY()
ON_WM_LBUTTONUP()
ON_WM_PAINT()
ON_WM_MOUSEMOVE()
ON_WM_KILLFOCUS()
//ON_WM_ACTIVATEAPP()
//}}AFX_MSG_MAP
ON_WM_LBUTTONDOWN()
ON_WM_KEYDOWN()
END_MESSAGE_MAP()

CGenericPickerPopupWire::CGenericPickerPopupWire(void)
{
}

CGenericPickerPopupWire::~CGenericPickerPopupWire(void)
{
}

CGenericPickerPopupWire::CGenericPickerPopupWire (CPoint p, POINTS ptCurSel, CGenericPickerWire* pParent, LPARAM lCallback)
{
	//    Initialise();
	
    CGenericPickerPopupWire::Create (p, ptCurSel, pParent, lCallback);
}

BOOL CGenericPickerPopupWire::Create(CPoint p, POINTS ptCurSel, CGenericPickerWire* pParentWnd, LPARAM lCallback)
{
    ASSERT(pParentWnd && ::IsWindow(pParentWnd->GetSafeHwnd()));
	
	m_ptCurSel = ptCurSel;
	m_pParent	= pParentWnd;
	
    // Get the class name and create the window
    CString szClassName = AfxRegisterWndClass(CS_CLASSDC|CS_SAVEBITS|CS_HREDRAW|CS_VREDRAW,
		0,
		NULL, 
		0);
	
    if (!CWnd::CreateEx(0, szClassName, _T(""), WS_VISIBLE|WS_POPUP, 
		p.x, p.y, 100, 100, // size updated soon
		pParentWnd->GetSafeHwnd(), 0, NULL))
        return FALSE;
	m_lCallback = lCallback;
	
    // Set the window size
    SetWindowSize();
	
    // Create the tooltips
    //CreateToolTips();
	
    // Find which cell (if any) corresponds to the initial colour
	//    FindCellFromColour(crColour);
	
    // Capture all mouse events for the life of this window
    SetCapture();
	
    return TRUE;
}


void CGenericPickerPopupWire::SetWindowSize()
{
    // If we are showing a custom or default text area, get the font and text size.
	
    // Get the number of columns and rows
	
    // Get the current window position, and set the new size
    CRect rect, rectParent;
    GetWindowRect(rect);
	
	m_pParent->GetWindowRect (rectParent);
	m_szSubItem = rectParent.Size ();
	m_pParent->MeasureSubItem (m_szSubItem);
	
	m_Margins.cx = ::GetSystemMetrics(SM_CXEDGE);
	m_Margins.cy = ::GetSystemMetrics(SM_CYEDGE);
	
	
    m_WindowRect.SetRect(rect.left, rect.top, 
		rect.left + (m_pParent->GetColumns () * (m_szSubItem.cx + 2*m_Margins.cx)) + 2*m_Margins.cx,
		rect.top  + (m_pParent->GetRows () * (m_szSubItem.cy + 2*m_Margins.cy)) + 2*m_Margins.cy);
	
	if (m_pParent->ShowDefaultItem ()) // add another row
		m_WindowRect.bottom += (m_pParent->GetRows () * m_szSubItem.cy + 2*m_Margins.cy);
	
	
    // Need to check it'll fit on screen: Too far right?
    CSize ScreenSize(::GetSystemMetrics(SM_CXSCREEN), ::GetSystemMetrics(SM_CYSCREEN));
    if (m_WindowRect.right > ScreenSize.cx)
        m_WindowRect.OffsetRect(-(m_WindowRect.right - ScreenSize.cx), 0);
	
    // Too far left?
    if (m_WindowRect.left < 0)
        m_WindowRect.OffsetRect( -m_WindowRect.left, 0);
	
    // Bottom falling out of screen?
    if (m_WindowRect.bottom > ScreenSize.cy)
    {
        CRect ParentRect;
        m_pParent->GetWindowRect(ParentRect);
        m_WindowRect.OffsetRect(0, -(ParentRect.Height() + m_WindowRect.Height()));
    }
	
    // Set the window size and position
    MoveWindow(m_WindowRect, TRUE);
}


// auto-deletion
void CGenericPickerPopupWire::OnNcDestroy() 
{
    CWnd::OnNcDestroy();
    delete this;
}

void CGenericPickerPopupWire::OnKillFocus(CWnd* pNewWnd) 
{
	CWnd::OnKillFocus(pNewWnd);
	
    ReleaseCapture();
    //DestroyWindow(); - causes crash when Custom colour dialog appears.
}

void CGenericPickerPopupWire::EndSelection(int nMessage)
{
    ReleaseCapture();
	
    // If custom text selected, perform a custom colour selection
////	if (nMessage == CPN_SELENDCANCEL)
//		m_nColour = m_nInitialColour;
	
	int nCtrlID = GetDlgCtrlID ();
	
	if (nMessage == CPN_SELENDOK)  
		m_pParent->SendMessage(nMessage, LPARAMFROMPOINTS(m_ptCurSel), m_lCallback);  // GetDlgCtrlID added by Iain Clarke.
    
    // Kill focus bug fixed by Martin Wawrusch
	//if (!m_bChildWindowVisible)
	DestroyWindow();
}

///////////////////////////////////////////////////////////////////////////////
// KillFocus problem fix suggested by Paul Wilkerson.
#if    _MFC_VER <= 0x0600
void OnActivateApp(BOOL bActive, HTASK hTask)
{
	CWnd::OnActivateApp(bActive, hTask);
	
	// If Deactivating App, cancel this selection
	if (!bActive)
		EndSelection(CPN_SELENDCANCEL);
}
#else
void OnActivateApp( BOOL bActive, DWORD dwThreadID )
{
	::OnActivateApp(bActive, dwThreadID);
	
	// If Deactivating App, cancel this selection
//	if (!bActive)
	//	EndSelection(CPN_SELENDCANCEL);
}
#endif


// which cell are we tracking over?
void CGenericPickerPopupWire::OnMouseMove(UINT nFlags, CPoint point) 
{
	// let's find out which one we're at!
	point.x -= m_Margins.cx;
	point.y -= m_Margins.cy;
	
	point.x /= (m_szSubItem.cx + 2*m_Margins.cx);
	point.y /= (m_szSubItem.cy + 2*m_Margins.cy);
	
	int nRows = m_pParent->GetRows () + (m_pParent->ShowDefaultItem () ? 1 : 0);
	
	if (point.x < 0 || point.x >= m_pParent->GetColumns ())
	{
		return;
	}
	else if (point.y < 0 || point.y >= nRows)
	{
		return;
	}
	
	if (m_pParent->ShowDefaultItem ())
	{
		point.y--;
		if (point.y == -1)
			point.x = -1;
	}
	
	if (!m_pParent->IsCellValid (point.x, point.y)) // is this a valid trackable cell?
		return;
	
	
	if ( (point.x != m_ptCurSel.x) || (point.y != m_ptCurSel.y) )
	{
		m_ptCurSel.x = (short)point.x;
		m_ptCurSel.y = (short)point.y;
		
//		m_pParent->SendMessage(CPN_SELCHANGE, LPARAMFROMPOINTS(m_ptCurSel), m_lCallback);
		
		Invalidate ();
	}
}

void CGenericPickerPopupWire::OnPaint() 
{
    CPaintDC dcPaint(this); // device context for painting
	
	CMmDC dc (&dcPaint);
	
	CRect rc, rcItem;
	GetClientRect (&rc);
	
	dc.FillSolidRect (&rc, GetSysColor (COLOR_BTNHILIGHT));
	CGenericPickerWire::DrawItemSubStruct dis;
	dis.pDC = &dc;
	
	if (m_pParent->ShowDefaultItem ())
	{
		dis.nColumn = dis.nRow = -1;
		dis.rcItem.TopLeft () = rc.TopLeft ();
		dis.rcItem.right = rc.right;
		dis.rcItem.bottom = rc.top + m_szSubItem.cy + 2*m_Margins.cy;
		m_pParent->DrawSubItem (dis);
		rc.top = rc.bottom;
	}
	
	for (dis.nRow = 0; dis.nRow < m_pParent->GetRows (); dis.nRow++)
	{
		rcItem.top = rc.top + dis.nRow * (m_szSubItem.cy + 2*m_Margins.cy) + m_Margins.cy;
		rcItem.bottom = rcItem.top + m_szSubItem.cy + 2*m_Margins.cy;
		
		for (dis.nColumn = 0; dis.nColumn < m_pParent->GetColumns (); dis.nColumn++)
		{
			if (!m_pParent->IsCellValid (dis.nColumn, dis.nRow))
				continue;
			
			rcItem.left = rc.left + dis.nColumn * (m_szSubItem.cx + 2*m_Margins.cx) + m_Margins.cx;
			rcItem.right = rcItem.left + m_szSubItem.cx + 2*m_Margins.cx;
			
			if ((dis.nColumn == m_ptCurSel.x) && (dis.nRow == m_ptCurSel.y))
			{
				dis.bSelected = TRUE;
				dc.FillSolidRect (&rcItem, GetSysColor (COLOR_BTNHILIGHT));
				dc.DrawEdge(rcItem, EDGE_RAISED, BF_RECT);
			}
			else
				dis.bSelected = FALSE;
			
			dis.rcItem = rcItem;
			dis.rcItem.DeflateRect (m_Margins);
			m_pParent->DrawSubItem (dis);
			
		}
	}
	
    dc.DrawEdge(rc, EDGE_RAISED, BF_RECT);
}

// End selection on LButtonUp
void CGenericPickerPopupWire::OnLButtonUp(UINT nFlags, CPoint point) 
{    
    CWnd::OnLButtonUp(nFlags, point);
	
    DWORD pos = GetMessagePos();
    point = CPoint(LOWORD(pos), HIWORD(pos));
	
    if (m_WindowRect.PtInRect(point))
        EndSelection(CPN_SELENDOK);
    else
        EndSelection(CPN_SELENDCANCEL);
}


void CGenericPickerPopupWire::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	point.x -= m_Margins.cx;
	point.y -= m_Margins.cy;
	
	point.x /= (m_szSubItem.cx + 2*m_Margins.cx);
	point.y /= (m_szSubItem.cy + 2*m_Margins.cy);
	
	int nRows = m_pParent->GetRows () + (m_pParent->ShowDefaultItem () ? 1 : 0);
	
	if (point.x < 0 || point.x >= m_pParent->GetColumns ())
	{
		return;
	}
	else if (point.y < 0 || point.y >= nRows)
	{
		return;
	}
	
	if (m_pParent->ShowDefaultItem ())
	{
		point.y--;
		if (point.y == -1)
			point.x = -1;
	}
	
	if (!m_pParent->IsCellValid (point.x, point.y)) // is this a valid trackable cell?
		return;
	
	
	if ( (point.x != m_ptCurSel.x) || (point.y != m_ptCurSel.y) )
	{
		m_ptCurSel.x = (short)point.x;
		m_ptCurSel.y = (short)point.y;
		
		m_pParent->SendMessage(CPN_SELCHANGE, LPARAMFROMPOINTS(m_ptCurSel), m_lCallback);
		
		Invalidate ();
	}

	CWnd::OnLButtonDown(nFlags, point);
}


void CGenericPickerPopupWire::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

  EndSelection(CPN_SELENDCANCEL);
//	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
