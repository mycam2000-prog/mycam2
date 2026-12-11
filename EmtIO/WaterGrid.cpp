// WaterGrid.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "WaterGrid.h"

//#include "../GridCtrl_src/GridCtrl.h"

// CWaterGrid

CWaterGrid::CWaterGrid()
{
	m_sel = 1;
}

CWaterGrid::~CWaterGrid()
{
}


BEGIN_MESSAGE_MAP(CWaterGrid, CGridCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CWaterGrid 메시지 처리기입니다.
void CWaterGrid::Init()
{
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);


	SetEditable(FALSE);
	SetListMode(FALSE);
	EnableDragAndDrop(TRUE);
	SetFont(&font);
//	m_grid.SetTextBkColor(G_arrRGB[15]);
	SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	SetSingleRowSelection(FALSE);


}



void CWaterGrid::SetCell(int nRow, int nCol, CString str)
{
	int i = 0;


	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(str);
	SetItem(&item);

}


	BOOL CWaterGrid::SetMaxRow(int nRow)
	{
		try {
		SetRowCount(nRow);
		SetColumnCount(3);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
	item.strText.Format(_T("No"));
	SetItem(&item);
	item.col = 1;
	item.strText.Format(_T("단품명"));
	SetItem(&item);

	item.col = 2;
	item.strText.Format(_T("수량"));
	SetItem(&item);

	for(int i=1; i < nRow; i++)
	{
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText.Format(_T("P%d"),i);
		SetItem(&item);
	}

	SetColumnWidth(0,30);
	SetColumnWidth(1,120);
	return TRUE;
}

	BOOL CWaterGrid::LoadNameGroup(int nRow,CDrawLinkArray * pLink)
	{
		try {
		SetRowCount(nRow);
		SetColumnCount(3);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
	item.strText.Format(_T("No"));
	SetItem(&item);
	item.col = 1;
	item.strText.Format(_T("단품명"));
	SetItem(&item);

	item.col = 2;
	item.strText.Format(_T("수량"));
	SetItem(&item);
	for(int i=1; i < nRow; i++)
	{
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText = pLink->GetAtProductCL(i-1)->GetNameLink();
		SetItem(&item);

		item.row = i;
		item.col = 2;
		item.strText.Format(_T("%d/%d"),pLink->GetAtProductCL(i-1)->GetWaterTotalAmount(),pLink->GetAtProductCL(i-1)->GetWaterAmount());
		SetItem(&item);
	}

	SetColumnWidth(0,30);
	SetColumnWidth(1,90);
	SetColumnWidth(2,70);
	return TRUE;
}

void CWaterGrid::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	// 다른 버튼이나 키와 같이 누르지 않고 단독으로 눌렀을 경우에만 적용
	if(cell.col <= 0)
		return;
	int col = cell.col;
	int sel = col << 16;
	sel += cell.row;
	m_sel = cell.row;
	if(m_sel > 0)
	{
		CString str;
		str = GetItemText(cell.row,col);
		GetParent()->SendMessage( WM_APP_CELL_ID, (WPARAM)&str, (LPARAM)sel );
	}

	CGridCtrl::OnLButtonDown(nFlags, point);
	return;
}

void CWaterGrid::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
	str.Trim();
	if(nRow > 0)
	{
		int col = nCol;
		int sel = col << 16;
		sel += nRow;
		GetParent()->SendMessage( WM_APP_CELL_ID, (WPARAM)&str, (LPARAM)sel );
	}
/*	if(nCol == 1)
		m_pLink->GetAtGroupCL(m_sel-1)->SetNameLink(str);
	else if(nCol == 2)
	{
		int no = _wtoi(str);
		m_pLink->GetAtGroupCL(m_sel-1)->SetWaterAmount(no);
	}
*/
}
////////////////////////////////////////////////////////////////
//Arrange Grid
/////////////////////////////////////////////////////////////////
CWaterArrangeGrid::CWaterArrangeGrid()
{
	m_sel = 1;
}

CWaterArrangeGrid::~CWaterArrangeGrid()
{
}


BEGIN_MESSAGE_MAP(CWaterArrangeGrid, CGridCtrl)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

// CWaterGrid 메시지 처리기입니다.
void CWaterArrangeGrid::Init()
{
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);


	SetEditable(FALSE);
	SetListMode(FALSE);
	EnableDragAndDrop(TRUE);
	SetFont(&font);
//	m_grid.SetTextBkColor(G_arrRGB[15]);
	SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	SetSingleRowSelection(FALSE);


}

void CWaterArrangeGrid::SetCell(int nRow, int nCol, CString str)
{
	int i = 0;


	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(str);
	SetItem(&item);

}


	BOOL CWaterArrangeGrid::SetMaxRow(int nRow)
	{
		try {
		SetRowCount(nRow);
		SetColumnCount(3);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
	item.strText.Format(_T("No"));
	SetItem(&item);
	item.col = 1;
	item.strText.Format(_T(",제품명"));
	SetItem(&item);

	item.col = 2;
	item.strText.Format(_T("수량"));
	SetItem(&item);
	for(int i=1; i < nRow; i++)
	{
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText.Format(_T("P%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 2;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);
	}

	SetColumnWidth(0,30);
	SetColumnWidth(1,90);
	SetColumnWidth(2,40);
	return TRUE;
}

	BOOL CWaterArrangeGrid::LoadNameGroup(int nRow,CDrawLinkArray * pLink)
	{
		try {
		SetRowCount(nRow);
		SetColumnCount(3);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
	item.strText.Format(_T("No"));
	SetItem(&item);
	item.col = 1;
	item.strText.Format(_T("제품명"));
	SetItem(&item);

	item.col = 2;
	item.strText.Format(_T("수량"));
	SetItem(&item);

	for(int i=1; i < nRow; i++)
	{
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText = pLink->GetArrangeLinkProperty(i-1)->GetNameArrange();
		SetItem(&item);
	}

	SetColumnWidth(0,30);
	SetColumnWidth(1,90);
	SetColumnWidth(2,40);
	return TRUE;
}

void CWaterArrangeGrid::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	// 다른 버튼이나 키와 같이 누르지 않고 단독으로 눌렀을 경우에만 적용
	if(cell.col <= 0)
		return;
	m_sel = cell.row;
	if(m_sel > 0)
	{
		CString str;
		str = GetItemText(cell.row,1);
		GetParent()->SendMessage( WM_APP_CELL_ID_ARR, (WPARAM)&str, (LPARAM)m_sel );
	}

	CGridCtrl::OnLButtonDown(nFlags, point);
	return;
}

void CWaterArrangeGrid::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
	str.Trim();
	m_pLink->GetAtProductCL(m_sel-1)->SetNameLink(str);
}
///////////////////////////////////////////////////////////
/////////CLaserSetGrid
///////////////////////////////////////////////////////////
CLaserSetGrid::CLaserSetGrid()
{
	m_sel = 1;
	m_cntCol = 4;
}

CLaserSetGrid::~CLaserSetGrid()
{
}


BEGIN_MESSAGE_MAP(CLaserSetGrid, CGridCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CWaterGrid 메시지 처리기입니다.
void CLaserSetGrid::SetCell(int nRow, int nCol, CString str)
{
	int i = 0;


	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(str);
	SetItem(&item);

}


	BOOL CLaserSetGrid::SetMaxRow(int nRow)
	{
		try {
		SetRowCount(nRow);
		SetColumnCount(m_cntCol);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
		SetFixedRowCount(3);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
	item.strText.Format(_T("No"));
	SetItem(&item);
	item.col = 1;
	item.strText.Format(_T("단품명"));
	SetItem(&item);

	item.col = 2;
	item.strText.Format(_T("수량"));
	SetItem(&item);

	item.col = 3;
	item.strText.Format(_T("완료"));
	SetItem(&item);

	for(int i=1; i < nRow; i++)
	{
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText.Format(_T("P%d"),i);
		SetItem(&item);
	}

	SetColumnWidth(0,30);
	SetColumnWidth(1,120);
	SetColumnWidth(1,40);
	SetColumnWidth(1,40);
	return TRUE;
}

	BOOL CLaserSetGrid::LoadNameGroup(int nRow,CDrawLinkArray * pLink)
	{
		try {
		SetRowCount(nRow);
		SetColumnCount(m_cntCol);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
	item.strText.Format(_T("No"));
	SetItem(&item);
	item.col = 1;
	item.strText.Format(_T("단품명"));
	SetItem(&item);

	item.col = 2;
	item.strText.Format(_T("수량"));
	SetItem(&item);

	item.col = 3;
	item.strText.Format(_T("완료"));
	SetItem(&item);
	for(int i=1; i < nRow; i++)
	{
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText = pLink->GetAtProductCL(i-1)->GetNameLink();
		SetItem(&item);

		item.row = i;
		item.col = 2;
		item.strText.Format(_T("%d"),pLink->GetAtProductCL(i-1)->GetWaterTotalAmount());
		SetItem(&item);

		item.row = i;

		item.col = 3;
		item.strText.Format(_T("%d"),pLink->GetAtProductCL(i-1)->GetWaterAmount());
		SetItem(&item);
	}

	SetColumnWidth(0,30);
	SetColumnWidth(1,90);
	SetColumnWidth(2,40);
	SetColumnWidth(3,40);
	return TRUE;
}

void CLaserSetGrid::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	// 다른 버튼이나 키와 같이 누르지 않고 단독으로 눌렀을 경우에만 적용
	if((cell.col <= 0) || (cell.col == 3))
		return;
	int col = cell.col;
	int sel = col << 16;
	sel += cell.row;
	m_sel = cell.row;
	if(m_sel > 0)
	{
		CString str;
		str = GetItemText(cell.row,col);
		GetParent()->SendMessage( WM_APP_CELL_ID, (WPARAM)&str, (LPARAM)sel );
	}

	CGridCtrl::OnLButtonDown(nFlags, point);
	return;
}

void CLaserSetGrid::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
	str.Trim();
	if(nRow > 0)
	{
		int col = nCol;
		int sel = col << 16;
		sel += nRow;
		GetParent()->SendMessage( WM_APP_CELL_ID, (WPARAM)&str, (LPARAM)sel );
	}
/*	if(nCol == 1)
		m_pLink->GetAtGroupCL(m_sel-1)->SetNameLink(str);
	else if(nCol == 2)
	{
		int no = _wtoi(str);
		m_pLink->GetAtGroupCL(m_sel-1)->SetWaterAmount(no);
	}
*/
}
