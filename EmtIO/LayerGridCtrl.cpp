#include "StdAfx.h"
#include "LayerGridCtrl.h"

#include "..\mydraw\drawlinkproperty.h"

CLayerGridCtrl::CLayerGridCtrl(void)
{
}


CLayerGridCtrl::~CLayerGridCtrl(void)
{
}
BEGIN_MESSAGE_MAP(CLayerGridCtrl, CGridCtrl)
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


void CLayerGridCtrl::OnDestroy()
{
	CGridCtrl::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CLayerGridCtrl::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CCellID cell = GetCellFromPt(point, FALSE);
	// 다른 버튼이나 키와 같이 누르지 않고 단독으로 눌렀을 경우에만 적용
	if(!IsValid(cell) && nFlags == MK_LBUTTON)
		m_nClickRow = cell.row;
	if(IsValid(cell) && nFlags == MK_LBUTTON)
	{
		if(cell.col == 2)
		{
			CDrawLinkProperty* pInfo = (CDrawLinkProperty*)GetItemData(cell.row, 0);
			ASSERT(pInfo);
			pInfo->SetDraw(!pInfo->IsDraw());
			SetItemImage(cell.row, cell.col, pInfo->IsDraw() ? 0 : 1);
		}
		else if (cell.col == 3)
		{
			CDrawLinkProperty* pInfo = (CDrawLinkProperty*)GetItemData(cell.row, 0);
			ASSERT(pInfo);
			pInfo->SetSeleted(!pInfo->IsSelected());
			SetItemImage(cell.row, cell.col, pInfo->IsSelected() ? 2 : 3);
		}
		else if(cell.col == 4)
		{
			CDrawLinkProperty* pInfo = (CDrawLinkProperty*)GetItemData(cell.row, 0);
			ASSERT(pInfo);
			pInfo->SetDraw(!pInfo->IsDraw());
			SetItemImage(cell.row, cell.col, pInfo->IsDraw() ? 4 : 5);
		}
		RedrawCell(cell);
	}
	

	CGridCtrl::OnLButtonDown(nFlags, point);
}
