// WaterGrid.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "WaterPrintGrid.h"

//#include "../GridCtrl_src/GridCtrl.h"

// CWaterGrid

CWaterPrintGrid::CWaterPrintGrid()
{
	m_sel = 1;
}

CWaterPrintGrid::~CWaterPrintGrid()
{
}


BEGIN_MESSAGE_MAP(CWaterPrintGrid, CGridCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CWaterGrid 메시지 처리기입니다.
void CWaterPrintGrid::SetCell(int nRow, int nCol, CString str)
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


	BOOL CWaterPrintGrid::SetMaxRow(int nRow)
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

	void CWaterPrintGrid::SetLinkProperty(CDrawLinkProperty * pLink)
	{
		m_pLink = pLink;
//		m_pLink->SearchLinkListCount();
	}

	BOOL CWaterPrintGrid::LoadNameGroup()
	{
		int nRow = m_pLink->m_arrAccount.GetCount() + 1;
		DeleteAllItems();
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
	CString str;
	int no;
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
	int i = 1;
	WATERGRUOP * wp;
	POSITION pos;
	pos = m_pLink->m_arrAccount.GetHeadPosition();
	while(pos)
	{
		wp = (WATERGRUOP*)m_pLink->m_arrAccount.GetNext(pos);
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText = wp->Nmae;
		SetItem(&item);

		item.row = i;
		item.col = 2;
		item.strText.Format(_T("%d"),wp->cnt);
		SetItem(&item);
//		RedrawColumn(i);
		i++;
	}

/*
	for(int i=1; i < nRow; i++)
	{
		item.row = i;
		item.col = 0;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);

		item.row = i;
		item.col = 1;
		item.strText = m_pLink->GetAtLink(i-1)->GetNameLink();
		SetItem(&item);

		item.row = i;
		item.col = 2;
		item.strText.Format(_T("%d"),pLink->GetAtGroupCL(i-1)->GetWaterAmount());
		SetItem(&item);
	}
*/
	SetColumnWidth(0,30);
	SetColumnWidth(1,90);
	SetColumnWidth(2,40);
	return TRUE;
}

void CWaterPrintGrid::OnLButtonDown(UINT nFlags, CPoint point) 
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
		GetParent()->SendMessage( WM_APP_CELL_ID, (WPARAM)&str, (LPARAM)m_sel );
	}

	CGridCtrl::OnLButtonDown(nFlags, point);
	return;
}

////////////////////////////////////////////////////////////////
//Arrange Grid
/////////////////////////////////////////////////////////////////
CWaterPringArrangeGrid::CWaterPringArrangeGrid()
{
	m_sel = 1;
}

CWaterPringArrangeGrid::~CWaterPringArrangeGrid()
{
}


BEGIN_MESSAGE_MAP(CWaterPringArrangeGrid, CGridCtrl)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

// CWaterGrid 메시지 처리기입니다.
void CWaterPringArrangeGrid::SetCell(int nRow, int nCol, CString str)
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


	CDrawLinkProperty * CWaterPringArrangeGrid::SetGrid()
	{
		CDrawLinkProperty * pPro = NULL;
		m_size = m_pLink->GetSize_CL_Arrange();
		int nRow = m_size + 1;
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
	CString strName;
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
		item.strText = m_pLink->GetNameArrange(i-1);
		SetItem(&item);

		item.row = i;
		item.col = 2;
		item.strText.Format(_T("%d"),i);
		SetItem(&item);
	}

	SetColumnWidth(0,30);
	SetColumnWidth(1,90);
	SetColumnWidth(2,40);
	if(m_size == 0)
		pPro = NULL;
	else
		pPro = m_pLink->GetArrangeLinkProperty(m_size-1);
	return pPro;
}

	BOOL CWaterPringArrangeGrid::LoadNameGroup(int nRow,CDrawLinkArray * pLink)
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

void CWaterPringArrangeGrid::OnLButtonDown(UINT nFlags, CPoint point) 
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

void CWaterPringArrangeGrid::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
	str.Trim();
	m_pLink->GetAtProductCL(m_sel-1)->SetNameLink(str);
}
