// WireGridCtrl.cpp : implementation file
//

#include "stdafx.h"
//#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
#include "inforsumgrid.h"
#include "resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl
BEGIN_MESSAGE_MAP(CInforsumGrid, CGridCtrl)
	//{{AFX_MSG_MAP(CWireGridCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CInforsumGrid::CInforsumGrid()
{
	m_nClickRow = AfxGetApp()->GetProfileInt(_T("DEFAULT_VALUE"),_T("INFORSUM_ROW"),0xff);
	m_nClickCol = AfxGetApp()->GetProfileInt(_T("DEFAULT_VALUE"),_T("INFORSUM_COL"),0xff);
}

CInforsumGrid::~CInforsumGrid()
{
	m_nClickRow = m_nClickCol = 0xff;
	AfxGetApp()->WriteProfileInt(_T("DEFAULT_VALUE"),_T("INFORSUM_ROW"),m_nClickRow);
	AfxGetApp()->WriteProfileInt(_T("DEFAULT_VALUE"),_T("INFORSUM_COL"),m_nClickCol);
}


/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl message handlers
void CInforsumGrid::DrawEnable(int nRow,BOOL bDis) 
{
	CCellID cell;
	cell.row = nRow;
	for(int i = 1;i < m_nCol; i++)
	{
		cell.col = i;
		if(bDis)
			SetItemBkColour(nRow,i,CLR_DEFAULT);
		else
			SetItemBkColour(nRow,i,RGB(120,120,120));
		RedrawCell(cell);
	}
}

void CInforsumGrid::DrawEnableRow(int nCol,BOOL bDis) 
{
	CCellID cell;
	cell.col = nCol;
	for(UINT i = 1;i < m_nMaxRow; i++)
	{
		cell.row = i;
		if(bDis)
			SetItemBkColour(i,nCol,CLR_DEFAULT);
		else
			SetItemBkColour(i,nCol,RGB(120,120,120));
		RedrawCell(cell);
	}
}
void CInforsumGrid::OnRButtonDown(UINT nFlags, CPoint point) 
{
	BOOL rt;
	CCellID cell = GetCellFromPt(point, FALSE);
	UINT n,s;
	if(!IsValid(cell))
	{
		if(cell.col == -1)
		{
			n = cell.row;
			s = 1 << (n-1);
			m_nClickRow ^= s;
			if((m_nClickRow & s) > 0)
				rt = TRUE;
			else
				rt = FALSE;
			DrawEnable(n,rt);
		}
		else if(cell.row == -1)
		{
			n = cell.col;
			s = 1 << (n-1);
			m_nClickCol ^= s;
			if((m_nClickCol & s) > 0)
				rt = TRUE;
			else
				rt = FALSE;
			DrawEnableRow(n,rt);
		}
	}
		CGridCtrl::OnRButtonDown(nFlags, point);

}

void CInforsumGrid::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	// 다른 버튼이나 키와 같이 누르지 않고 단독으로 눌렀을 경우에만 적용
	if(!IsValid(cell))
	{
	}
		CGridCtrl::OnLButtonDown(nFlags, point);
}

void CInforsumGrid::Redraw()
{
	CString str;
	str = "     ";
	GV_ITEM item;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	int zz = m_pWireSetInfor->GetMachineID();

}

void CInforsumGrid::OnEndEditCell(int nRow, int nCol, CString str)
{
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
}
void CInforsumGrid::OnDestroy() 
{
	CGridCtrl::OnDestroy();
}

CString CInforsumGrid::GetCellText(int nRow, int nCol)
{
  CGridCellBase * pCell = GetCell(nRow,nCol);
	return pCell->GetText();
}

