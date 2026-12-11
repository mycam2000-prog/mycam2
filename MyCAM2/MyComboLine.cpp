// MyComboBox.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Mycam2.h"
#include "MyComboline.h"


#define COMBO_LINE 60
#define COMBO_LINE_WIDTH 40
#define COMBO_LINE_COLOR 16


//////////////////////////////////////////////////////////////////
//// CMyComboLine
//////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC(CMyComboLine, CComboBox)

CMyComboLine::CMyComboLine()
{
	InitImgList();
}

CMyComboLine::~CMyComboLine()
{
}


BEGIN_MESSAGE_MAP(CMyComboLine, CComboBox)
END_MESSAGE_MAP()



// CMyComboBox 메시지 처리기입니다.

void CMyComboLine::InitImgList()
{
	CBitmap		bmpTemp;

	if (!m_ilCombo.Create(COMBO_LINE, 15, ILC_COLOR32|ILC_MASK, 2, 1))
		return;

	if (!bmpTemp.LoadBitmap(IDB_LINETYPE))
		return;

	if (m_ilCombo.Add(&bmpTemp, RGB(255,0,255)) == -1)
		return;
}



void CMyComboLine::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	ASSERT(lpDrawItemStruct->CtlType == ODT_COMBOBOX); 
	
	CRect rc = lpDrawItemStruct->rcItem;

	CDC dc;
	dc.Attach(lpDrawItemStruct->hDC);

	if (lpDrawItemStruct->itemState & ODS_FOCUS)
		dc.DrawFocusRect(&rc);
	
	if (lpDrawItemStruct->itemID == -1)
		return;

	int nIndexDC = dc.SaveDC();
	
	CBrush br;
	
	COLORREF clrSample = RGB(0, 0, 0);

	if (lpDrawItemStruct->itemState & ODS_SELECTED)
	{
		br.CreateSolidBrush(::GetSysColor(COLOR_HIGHLIGHT));
		dc.SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		clrSample = ::GetSysColor(COLOR_HIGHLIGHTTEXT);
	}
	else
	{
		br.CreateSolidBrush(dc.GetBkColor());
	}
	
	dc.SetBkMode(TRANSPARENT);
	dc.FillRect(&rc, &br);
	
	CString strText;
	GetLBText(lpDrawItemStruct->itemID, strText);

	// Image 그리기 : ItemData쪽에 ImageList 이미지 인덱스 저장
	DWORD dwData = GetItemData(lpDrawItemStruct->itemID);
	m_ilCombo.Draw(&dc, dwData, CPoint(rc.left+5, rc.top),ILD_TRANSPARENT);

	rc.left += (COMBO_LINE);
	
	int iOffsetX = 10;

	// 텍스트 그리기
	CSize sz = dc.GetTextExtent(strText);
	int iPosY = (rc.Height() - sz.cy) / 2;
	dc.TextOut(rc.left+iOffsetX, rc.top + iPosY, strText);
//	SetDroppedWidth(100);
//	CRect drop_rect;
//	GetDroppedControlRect(drop_rect);

	dc.RestoreDC(nIndexDC);

	dc.Detach();
}


void CMyComboLine::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
     ASSERT(lpMeasureItemStruct->CtlType == ODT_COMBOBOX);
  
     if (lpMeasureItemStruct->itemID != (UINT) -1)
     {
        //LPCTSTR lpszText = (LPCTSTR) lpMeasureItemStruct->itemData;
        //ASSERT(lpszText != NULL);
        CSize   sz;
        CDC*    pDC = GetDC();
  
        sz = pDC->GetTextExtent(_T("가"));
  
        ReleaseDC(pDC);
  
        lpMeasureItemStruct->itemHeight = 18;
     }
}



//////////////////////////////////////////////////////////////////
//// CMyComboLine
//////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC(CMyComboLineWidth, CComboBox)

CMyComboLineWidth::CMyComboLineWidth()
{
	InitImgList();
}

CMyComboLineWidth::~CMyComboLineWidth()
{
}


BEGIN_MESSAGE_MAP(CMyComboLineWidth, CComboBox)
END_MESSAGE_MAP()



// CMyComboBox 메시지 처리기입니다.

void CMyComboLineWidth::InitImgList()
{
	CBitmap		bmpTemp;

	if (!m_ilCombo.Create(COMBO_LINE_WIDTH, 15, ILC_COLOR32|ILC_MASK, 2, 1))
		return;

	if (!bmpTemp.LoadBitmap(IDB_LINEWIDTH))
		return;

	if (m_ilCombo.Add(&bmpTemp, RGB(255,0,255)) == -1)
		return;
}



void CMyComboLineWidth::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	ASSERT(lpDrawItemStruct->CtlType == ODT_COMBOBOX); 
	
	CRect rc = lpDrawItemStruct->rcItem;
	
	CDC dc;
	dc.Attach(lpDrawItemStruct->hDC);

	if (lpDrawItemStruct->itemState & ODS_FOCUS)
		dc.DrawFocusRect(&rc);
	
	if (lpDrawItemStruct->itemID == -1)
		return;

	int nIndexDC = dc.SaveDC();
	
	CBrush br;
	
	COLORREF clrSample = RGB(0, 0, 0);

	if (lpDrawItemStruct->itemState & ODS_SELECTED)
	{
		br.CreateSolidBrush(::GetSysColor(COLOR_HIGHLIGHT));
		dc.SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		clrSample = ::GetSysColor(COLOR_HIGHLIGHTTEXT);
	}
	else
	{
		br.CreateSolidBrush(dc.GetBkColor());
	}
	
	dc.SetBkMode(TRANSPARENT);
	dc.FillRect(&rc, &br);
	
	CString strText;
	GetLBText(lpDrawItemStruct->itemID, strText);

	// Image 그리기 : ItemData쪽에 ImageList 이미지 인덱스 저장
	DWORD dwData = GetItemData(lpDrawItemStruct->itemID);
	m_ilCombo.Draw(&dc, dwData, CPoint(rc.left+5, rc.top),ILD_TRANSPARENT);

	rc.left += COMBO_LINE_WIDTH;
	
	int iOffsetX = 10;

	// 텍스트 그리기
	CSize sz = dc.GetTextExtent(strText);
	int iPosY = (rc.Height() - sz.cy) / 2;
	dc.TextOut(rc.left+iOffsetX, rc.top + iPosY, strText);


	dc.RestoreDC(nIndexDC);

	dc.Detach();
}


void CMyComboLineWidth::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
     ASSERT(lpMeasureItemStruct->CtlType == ODT_COMBOBOX);
  
     if (lpMeasureItemStruct->itemID != (UINT) -1)
     {
        //LPCTSTR lpszText = (LPCTSTR) lpMeasureItemStruct->itemData;
        //ASSERT(lpszText != NULL);
        CSize   sz;
        CDC*    pDC = GetDC();
  
        sz = pDC->GetTextExtent(_T("가"));
  
        ReleaseDC(pDC);
  
        lpMeasureItemStruct->itemHeight = 18;
     }
}

//////////////////////////////////////////////////////////////////
//// CMyComboColor
//////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC(CMyComboColor, CComboBox)

CMyComboColor::CMyComboColor()
{
	InitImgList();
}

CMyComboColor::~CMyComboColor()
{
}


BEGIN_MESSAGE_MAP(CMyComboColor, CComboBox)
END_MESSAGE_MAP()



// CMyComboBox 메시지 처리기입니다.

void CMyComboColor::InitImgList()
{
	CBitmap		bmpTemp;

	if (!m_ilCombo.Create(COMBO_LINE_COLOR, 15, ILC_COLOR32|ILC_MASK, 2, 1))
		return;

	if (!bmpTemp.LoadBitmap(IDB_LINECOLOR))
		return;

	if (m_ilCombo.Add(&bmpTemp, RGB(255,0,255)) == -1)
		return;
}



void CMyComboColor::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	ASSERT(lpDrawItemStruct->CtlType == ODT_COMBOBOX); 
	
	CRect rc = lpDrawItemStruct->rcItem;
	
	CDC dc;
	dc.Attach(lpDrawItemStruct->hDC);

	if (lpDrawItemStruct->itemState & ODS_FOCUS)
		dc.DrawFocusRect(&rc);
	
	if (lpDrawItemStruct->itemID == -1)
		return;

	int nIndexDC = dc.SaveDC();
	
	CBrush br;
	
	COLORREF clrSample = RGB(0, 0, 0);

	if (lpDrawItemStruct->itemState & ODS_SELECTED)
	{
		br.CreateSolidBrush(::GetSysColor(COLOR_HIGHLIGHT));
		dc.SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		clrSample = ::GetSysColor(COLOR_HIGHLIGHTTEXT);
	}
	else
	{
		br.CreateSolidBrush(dc.GetBkColor());
	}
	
	dc.SetBkMode(TRANSPARENT);
	dc.FillRect(&rc, &br);
	
	CString strText;
	GetLBText(lpDrawItemStruct->itemID, strText);

	// Image 그리기 : ItemData쪽에 ImageList 이미지 인덱스 저장
	DWORD dwData = GetItemData(lpDrawItemStruct->itemID);
	m_ilCombo.Draw(&dc, dwData, CPoint(rc.left+5, rc.top),ILD_TRANSPARENT);

	rc.left += COMBO_LINE_COLOR;
	
	int iOffsetX = 10;

	// 텍스트 그리기
	CSize sz = dc.GetTextExtent(strText);
	int iPosY = (rc.Height() - sz.cy) / 2;
	dc.TextOut(rc.left+iOffsetX, rc.top + iPosY, strText);


	dc.RestoreDC(nIndexDC);

	dc.Detach();
}


void CMyComboColor::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
     ASSERT(lpMeasureItemStruct->CtlType == ODT_COMBOBOX);
  
     if (lpMeasureItemStruct->itemID != (UINT) -1)
     {
        //LPCTSTR lpszText = (LPCTSTR) lpMeasureItemStruct->itemData;
        //ASSERT(lpszText != NULL);
        CSize   sz;
        CDC*    pDC = GetDC();
  
        sz = pDC->GetTextExtent(_T("가"));
  
        ReleaseDC(pDC);
  
        lpMeasureItemStruct->itemHeight = 18;
     }
}


//////////////////////////////////////////////////////////////////
//// CMyComboLayer
//////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC(CMyComboLayer, CComboBox)

CMyComboLayer::CMyComboLayer()
{
	InitImgList();
}

CMyComboLayer::~CMyComboLayer()
{
}


BEGIN_MESSAGE_MAP(CMyComboLayer, CComboBox)
	ON_WM_KILLFOCUS()
END_MESSAGE_MAP()



// CMyComboBox 메시지 처리기입니다.

void CMyComboLayer::InitImgList()
{
	CBitmap		bmpTemp;

	if (!m_ilCombo.Create(COMBO_LINE_COLOR, 15, ILC_COLOR32|ILC_MASK, 2, 1))
		return;

	if (!bmpTemp.LoadBitmap(IDB_LINECOLOR))
		return;

	if (m_ilCombo.Add(&bmpTemp, RGB(255,0,255)) == -1)
		return;
}



void CMyComboLayer::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	ASSERT(lpDrawItemStruct->CtlType == ODT_COMBOBOX); 
	
	CRect rc = lpDrawItemStruct->rcItem;
	
	CDC dc;
	dc.Attach(lpDrawItemStruct->hDC);

	if (lpDrawItemStruct->itemState & ODS_FOCUS)
		dc.DrawFocusRect(&rc);
	
	if (lpDrawItemStruct->itemID == -1)
		return;

	int nIndexDC = dc.SaveDC();
	
	CBrush br;
	
	COLORREF clrSample = RGB(0, 0, 0);

	if (lpDrawItemStruct->itemState & ODS_SELECTED)
	{
		br.CreateSolidBrush(::GetSysColor(COLOR_HIGHLIGHT));
		dc.SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		clrSample = ::GetSysColor(COLOR_HIGHLIGHTTEXT);
	}
	else
	{
		br.CreateSolidBrush(dc.GetBkColor());
	}
	
	dc.SetBkMode(TRANSPARENT);
	dc.FillRect(&rc, &br);
	
	CString strText;
	GetLBText(lpDrawItemStruct->itemID, strText);

	// Image 그리기 : ItemData쪽에 ImageList 이미지 인덱스 저장
//	DWORD dwData = GetItemData(lpDrawItemStruct->itemID);
//	m_ilCombo.Draw(&dc, dwData, CPoint(rc.left+5, rc.top),ILD_TRANSPARENT);

//	rc.left += COMBO_LINE_COLOR;
	
	int iOffsetX;
	iOffsetX = 0;

	// 텍스트 그리기
	CString str;
	str.Format(_T("%d>%s"),lpDrawItemStruct->itemID+1, strText);
	CSize sz = dc.GetTextExtent(str);
	int iPosY = (rc.Height() - sz.cy) / 2;
	dc.TextOut(rc.left+iOffsetX, rc.top + iPosY, str);


	dc.RestoreDC(nIndexDC);

	dc.Detach();
}


void CMyComboLayer::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
     ASSERT(lpMeasureItemStruct->CtlType == ODT_COMBOBOX);
  
     if (lpMeasureItemStruct->itemID != (UINT) -1)
     {
        //LPCTSTR lpszText = (LPCTSTR) lpMeasureItemStruct->itemData;
        //ASSERT(lpszText != NULL);
        CSize   sz;
        CDC*    pDC = GetDC();
  
        sz = pDC->GetTextExtent(_T("가"));
  
        ReleaseDC(pDC);
  
        lpMeasureItemStruct->itemHeight = 18;
     }
}

