// InPlaceList.cpp : implementation file
//
// Written by Chris Maunder (chrismaunder@codeguru.com)
// Copyright (c) 1998.
//
// The code contained in this file is based on the original
// CInPlaceList from http://www.codeguru.com/listview
//
// This code may be used in compiled form in any way you desire. This
// file may be redistributed unmodified by any means PROVIDING it is 
// not sold for profit without the authors written consent, and 
// providing that this notice and the authors name is included. If 
// the source code in  this file is used in any commercial application 
// then acknowledgement must be made to the author of this file 
// (in whatever form you wish).
//
// This file is provided "as is" with no expressed or implied warranty.
// The author accepts no liability for any damage/loss of business that
// this product may cause.
//
// Expect bugs!
// 
// Please use and enjoy. Please let me know of any bugs/mods/improvements 
// that you have found/implemented and I will fix/incorporate them into this
// file. 
//
// 6 Aug 1998 - Added CComboEdit to subclass the edit control - code provided by 
//              Roelf Werkman <rdw@inn.nl>. Added nID to the constructor param list.
// 29 Nov 1998 - bug fix in onkeydown (Markus Irtenkauf)
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "InPlaceImageList.h"

#include "../GridCtrl_src/GridCtrl.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



/////////////////////////////////////////////////////////////////////////////
// CInPlaceImageList

CInPlaceImageList::CInPlaceImageList(CWnd* pParent, CRect& rect, DWORD dwStyle, UINT nID,
																				int nRow, int nCol, int noImage ,int nCnt)
{
	m_nRow = nRow;
	m_nCol = nCol;
//	m_pImageList = pItems;
	m_nCnt = nCnt;

	m_bExitOnArrows = FALSE; //(nFirstChar != VK_LBUTTON);	// If mouse click brought us here,

	// Create the combobox
	m_pImageList = new CImageList();
	m_pImageList->Create(MAKEINTRESOURCE(noImage), 32, 1, (COLORREF)0xFFFFFF);
	m_nNumLines = m_pImageList->GetImageCount();
	
 	DWORD dwComboStyle = WS_BORDER|WS_CHILD|WS_VISIBLE|WS_VSCROLL|
 					     CBS_AUTOHSCROLL | CBS_OWNERDRAWVARIABLE | dwStyle;
	int nHeight = rect.Height();
	rect.bottom = rect.bottom + m_nNumLines*nHeight + ::GetSystemMetrics(SM_CYHSCROLL);
	if (!Create(dwComboStyle, rect, pParent, nID)) return;

	// Add the strings
	int i;
	for (i = 0; i < m_pImageList->GetImageCount(); i++) 
		AddString(_T("t"));

	// Resize the edit window and the drop down window
	MoveWindow(rect);

	for(i = -1; i < m_pImageList->GetImageCount(); i++)
		SetItemHeight(i, nHeight);

	SetHorizontalExtent(0); // no horz scrolling

	SetCurSel(m_nCnt);

 	//SetFocus();


}

CInPlaceImageList::~CInPlaceImageList()
{
	delete m_pImageList;
}


void CInPlaceImageList::EndEdit()
{
    CString str;
		str.Empty();
//    GetWindowText(str);
// 		str.Format("%d",GetCurSel());

    // Send Notification to parent
    GV_DISPINFO dispinfo;
//		int i = GetCurSel();

    dispinfo.hdr.hwndFrom = GetSafeHwnd();
    dispinfo.hdr.idFrom   = GetDlgCtrlID();
    dispinfo.hdr.code     = GVN_ENDLABELEDIT;
     dispinfo.item.row     = m_nRow;
    dispinfo.item.col     = m_nCol;

    dispinfo.item.mask    = LVIF_TEXT|LVIF_PARAM;
    dispinfo.item.strText  = str;
    dispinfo.item.lParam  = (LPARAM) m_nLastChar; 
 
    CWnd* pOwner = GetOwner();
    if (IsWindow(pOwner->GetSafeHwnd()))
        pOwner->SendMessage(WM_NOTIFY, GetDlgCtrlID(), (LPARAM)&dispinfo );
		
    // Close this window (PostNcDestroy will delete this)
    PostMessage(WM_CLOSE, 0, 0);
}



void CInPlaceImageList::PostNcDestroy() 
{
	CComboBox::PostNcDestroy();

	delete this;
}



BEGIN_MESSAGE_MAP(CInPlaceImageList, CComboBox)
	//{{AFX_MSG_MAP(CInPlaceImageList)
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CInPlaceImageList message handlers



void CInPlaceImageList::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	LPDRAWITEMSTRUCT& p = lpDrawItemStruct;
	CRect rect(p->rcItem);
	CString str;
  int nItem = p->itemData;

  
	TRACE("CInPlaceImageList::DrawItem = %d\n", p->itemAction);
	if ( (int)p->itemData != -1 && m_pImageList != NULL)
	{
//			CImageList imageList;
//			imageList.Create(MAKEINTRESOURCE(352), 32, 1, (COLORREF)0xFFFFFF);
		IMAGEINFO info;
		if(m_pImageList->GetImageInfo(0, &info))
		{
			const int nImageWidth = info.rcImage.right - info.rcImage.left + 1 + 6/*margin*/;
			CDC* pDC = CDC::FromHandle(p->hDC);
      TRACE("p->itemID = %d\n", p->itemID); 
			m_pImageList->Draw(pDC, p->itemID, rect.TopLeft(), ILD_NORMAL);
		}
	}
}

void CInPlaceImageList::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct) 
{
	return;
}


void CInPlaceImageList::OnKillFocus(CWnd* pNewWnd) 
{
	CComboBox::OnKillFocus(pNewWnd);
	
	int n = GetCurSel();
	if (GetSafeHwnd() == pNewWnd->GetSafeHwnd())
        return;

    // Only end editing on change of focus if we're using the CBS_DROPDOWNLIST style
    if ((GetStyle() & CBS_DROPDOWNLIST) == CBS_DROPDOWNLIST)
        EndEdit();
//			PostNcDestroy();
}

