// LayerGridCtrl.cpp : implementation file
//


#include "stdafx.h"
#include "drawlinkarray.h"
#include "DrawLinkProperty.h"
#include "../NewCellTypes/GridCellCombo.h"

#include "LayerGridCtrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define ROUNDING(x, dig)    (floor((x) * _Pow_int(10, dig) + 0.5f) / _Pow_int(10, dig));


/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl

static UINT imageSel[] =
{
	// same order as in the bitmap 'ImageSel.bmp'
	ID_IMAGESELBASE + 0,
	ID_IMAGESELBASE + 1,
	ID_IMAGESELBASE + 2,
	ID_IMAGESELBASE + 3,
	ID_IMAGESELBASE + 4,
	ID_IMAGESELBASE + 5,
	ID_IMAGESELBASE + 6,
	ID_IMAGESELBASE + 7,
	ID_IMAGESELBASE + 8,
	ID_IMAGESELBASE + 9,
	ID_IMAGESELBASE + 10,
	ID_IMAGESELBASE + 11
};

const UINT uiImageSelBarId		= AFX_IDW_CONTROLBAR_FIRST + 50;

CLayerGridCtrl::CLayerGridCtrl()
{
	m_nClickRow = -1;
}

CLayerGridCtrl::CLayerGridCtrl(CImageSelBar * pSelBar)
{
	m_nClickRow = -1;
	m_pImageSelBar = pSelBar;
}

CLayerGridCtrl::~CLayerGridCtrl()
{
}


BEGIN_MESSAGE_MAP(CLayerGridCtrl, CGridCtrl)
	//{{AFX_MSG_MAP(CLayerGridCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
	ON_COMMAND_RANGE(ID_IMAGESELBASE, ID_IMAGESELBASE+11, OnImageSel)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl message handlers

void CLayerGridCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	// 다른 버튼이나 키와 같이 누르지 않고 단독으로 눌렀을 경우에만 적용
	if(!IsValid(cell) && nFlags == MK_LBUTTON)
		m_nClickRow = cell.row;
	if(IsValid(cell) && nFlags == MK_LBUTTON)
	{
		CDrawLinkProperty* pInfo = (CDrawLinkProperty*)GetItemData(cell.row, 0);
		ASSERT(pInfo);
		if(cell.col == NO_COL_VIEW)
		{
			pInfo->SetDraw(!pInfo->IsDraw());
			SetItemImage(cell.row, cell.col, pInfo->IsDraw() ? 0 : 1);
		}
		else if (cell.col == NO_COL_SELECT)
		{
			pInfo->SetSeleted(!pInfo->IsSelected());
			SetItemImage(cell.row, cell.col, pInfo->IsSelected() ? 3 : 2);
	//		ClientToScreen(&point);
	//		point.Offset(5, -5);
	//		ShowImageSelBar(point);
		}
		else if(cell.col == NO_COL_CL_VIEW)
		{
			pInfo->SetDrawCL(!pInfo->IsDrawCL());
			SetItemImage(cell.row, cell.col, pInfo->IsDrawCL() ? 0 : 1);
		}
		RedrawCell(cell);
	}
	
	CGridCtrl::OnLButtonDown(nFlags, point);
}

void CLayerGridCtrl::ShowImageSelBar(CPoint point)
{
//	 AFX_MANAGE_STATE(AfxGetAppModuleState());
	m_pImageSelBar->m_wndTarget = this;
	CFrameWnd* pFrame = GetParentFrame();
	ASSERT_KINDOF(CFrameWnd, pFrame);
	pFrame->FloatControlBar(m_pImageSelBar, point); // position

	CMiniDockFrameWnd* pMini = (CMiniDockFrameWnd*)m_pImageSelBar->GetParentFrame();
	ASSERT_KINDOF(CMiniDockFrameWnd, pMini);
	pMini->ModifyStyle(WS_CAPTION, NULL);

	pFrame->ShowControlBar(m_pImageSelBar, TRUE, FALSE); // show
	pMini->EnableWindow(); // mouse
	pMini->SetFocus(); // keyboard

//	pFrame->FloatControlBar(&bar, point); // position
	
/*	CImageSelBar& bar	= ((CMycad2App*)AfxGetApp())->GetImageSelBar();
	CFrameWnd* pFrame = GetParentFrame();
	ASSERT_KINDOF(CFrameWnd, pFrame);
	//pFrame->ShowControlBar(&bar, FALSE, FALSE); // hide
	pFrame->FloatControlBar(&bar, point); // position
	// hide the caption
	CMiniDockFrameWnd* pMini = (CMiniDockFrameWnd*)bar.GetParentFrame();
	ASSERT_KINDOF(CMiniDockFrameWnd, pMini);
	pMini->ModifyStyle(WS_CAPTION, NULL);
	
	pFrame->ShowControlBar(&bar, TRUE, FALSE); // show
	pMini->EnableWindow(); // mouse
	pMini->SetFocus(); // keyboard
*/
}

//DEL void CLayerGridCtrl::CreateInPlaceEditControl(CRect& rect, DWORD dwStyle, UINT nID,
//DEL                                               int nRow, int nCol,
//DEL                                               LPCTSTR szText, int nChar)
//DEL {
//DEL 	// column 3인 경우에만 combobox로 edit
//DEL 	if (nCol == 3)
//DEL 	{
//DEL 		CStringArray items;
//DEL 		items.Add("1");
//DEL 		items.Add("2");
//DEL 		items.Add("3");
//DEL 		items.Add("4");
//DEL 		items.Add("5");
//DEL 		
//DEL 		// InPlaceList and auto-deletes itself
//DEL 		new CInPlaceList(this, rect, CBS_DROPDOWNLIST, nID, nRow, nCol, items, szText, nChar);
//DEL 	}
//DEL 	else
//DEL 	{
//DEL 		CGridCtrl::CreateInPlaceEditControl(rect, dwStyle, nID, nRow, nCol, szText, nChar);
//DEL 	}
//DEL }

void CLayerGridCtrl::CreateInPlaceEditControl(CRect& rect, DWORD dwStyle, UINT nID,
                                              int nRow, int nCol,
                                              LPCTSTR szText, int nChar)
{
	switch(nCol)
	{
		case NO_COL_VIEW:
		case NO_COL_SELECT:
		case NO_COL_CL_VIEW:
			break;
		default:
			CGridCtrl::CreateInPlaceEditControl(rect, dwStyle, nID, nRow, nCol, szText, nChar);
			break;
	}
}
void CLayerGridCtrl::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
#define ROW_NO 7
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);

/*
	if(nCol == ROW_NO)
	{
	  CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
		CLayerInfoPtrList & list = pFrame->m_pDoc->m_pDArray->m_layerInfoList; //
		POSITION pos = list.GetHeadPosition();
		int no = atoi(str);
		BOOL bSame = FALSE;
		int j = 1;
		while (pos != NULL)
		{
			CLayerInfo* pLayer = list.GetNext(pos);
			if((j != nRow) && (pLayer->GetDrillCutNo() == no))
			{
				bSame = TRUE;
				break;
			}
			j++;
		}
		if((bSame) && (no != 0))
		{
			pos = list.GetHeadPosition();
			int i = 1;
			CString strinc;
			int noinc;
			while (pos != NULL)
			{
				CLayerInfo* pLayer = list.GetNext(pos);
				noinc = pLayer->GetDrillCutNo();
				if(noinc >= no)
				{
					strinc.Format("%d",noinc+1);
					pLayer->SetDrillCutNo(noinc+1);
					SetItemText(i,ROW_NO,strinc);
				}
				i++;
			}
			RedrawColumn(ROW_NO);
		}
	}
*/
	CDrawLinkProperty* pInfo = (CDrawLinkProperty*)GetItemData(nRow, 0);
	ASSERT(pInfo);
	if (pInfo == NULL)
		return;
	switch(nCol)
	{
		case NO_COL_NAME:
		{
			pInfo->SetName(str);
		}break;
		case NO_COL_DIM_HT:
		{
			double dcir = _tstof(str);
			ROUNDING(dcir,1);
			pInfo->SetDimTextHeight(dcir);
		}break;
		case NO_COL_DIM_SCALE:
		{
			double dcir = _tstof(str);
			ROUNDING(dcir,3);
			pInfo->SetDimScaleSize(dcir);
		}break;
		case NO_COL_CIRCLE:
		{
			double dcir = _tstof(str);
			ROUNDING(dcir,3);
			pInfo->SetPcbCircle(dcir);
		}break;
		case NO_COL_TOL:
		{
			pInfo->SetPcbPinSize(atof((LPSTR)(LPCTSTR)str));
		}break;
		case NO_COL_DRILL_NO:
		{
			pInfo->SetPcbDrillCutNo(atoi((LPSTR)(LPCTSTR)str));
		}break;
		case NO_COL_REMARK:
		{
			pInfo->SetRemark(str);
		}break;
	}
}

///////////
void CLayerGridCtrl::OnDrawModeAllChange(int type, CDrawLinkArray * list)
{  //
	int nRow = 0;
	CDrawLinkProperty * pGrp;
	pGrp = list->GetAt(1);
	while(pGrp)
	{
		nRow++;
		switch(type)
		{
			case DRAW_VIEW:
			{
				pGrp->SetDraw(TRUE);
				SetItemImage(nRow, 2, pGrp->IsDraw() ? 0 : 1);
				RedrawColumn(2);
			}break;
			case DRAW_HIDE:
			{
				pGrp->SetDraw(FALSE);
				SetItemImage(nRow, 2, pGrp->IsDraw() ? 0 : 1);
				RedrawColumn(2);
			}break;
			case DRAW_RVS:
			{
				pGrp->SetDraw(!pGrp->IsDraw());
				SetItemImage(nRow, 2, pGrp->IsDraw() ? 0 : 1);
				RedrawColumn(2);
			}break;
			case SEL_ALL:
			{
				pGrp->SetSeleted(TRUE);
				SetItemImage(nRow, 3, (pGrp->IsSelected() == TRUE) ? 3 : 2);
				RedrawColumn(3);
			}break;
			case SEL_NONE:
			{
				pGrp->SetSeleted(FALSE);
				SetItemImage(nRow, 3, (pGrp->IsSelected() == TRUE) ? 3 : 2);
				RedrawColumn(3);
			}break;
			case SEL_RVS:
			{
				pGrp->SetSeleted(!pGrp->IsSelected());
				SetItemImage(nRow, 3, (pGrp->IsSelected() == TRUE) ? 3 : 2);
				RedrawColumn(3);
			}break;
			case CL_VIEW:
			{
				pGrp->SetDrawCL(TRUE);
				SetItemImage(nRow, 4, (pGrp->IsDrawCL() == TRUE) ? 0 : 1);
				RedrawColumn(4);
			}break;
			case CL_HIDE:
			{
				pGrp->SetDrawCL(FALSE);
				SetItemImage(nRow, 4, (pGrp->IsDrawCL() == TRUE) ? 0 : 1);
				RedrawColumn(4);
			}break;
			case CL_RVS:
			{
				pGrp->SetDrawCL(!pGrp->IsDrawCL());
				SetItemImage(nRow, 4, (pGrp->IsDrawCL() == TRUE) ? 0 : 1);
				RedrawColumn(4);
			}break;
		}

		pGrp = pGrp->m_pNext;
	}
}
///////////
void CLayerGridCtrl::OnSelectModeAllChange(int type, CDrawLinkProperty * list)
{  //
	CDrawLinkProperty * pGrp;
	pGrp = list;
	int nRow = 1;
	while(pGrp)
	{
		if(type == NO_COL_NAME)
			pGrp->SetDraw(FALSE);
		else if(type == NO_COL_VIEW)
			pGrp->SetSeleted(TRUE);
		else if(type == NO_COL_SELECT)
			pGrp->SetDraw(!pGrp->IsDraw());
		SetItemImage(nRow++, 3, pGrp->IsSelected() ? 2 : 3);
		pGrp = pGrp->m_pNext;
	}
	RedrawColumn(3);
}

void CLayerGridCtrl::OnImageSel(UINT nID)
{
/*	ASSERT(ID_IMAGESELBASE <= nID && nID <= ID_IMAGESELBASE + 11);
	// test... 0 ~ 11까지...
	ASSERT(m_nCurrentRow != -1);
	if (m_nCurrentRow == -1)
		return;

	const int index = nID - ID_IMAGESELBASE;
	CLayerInfo* pInfo = (CLayerInfo*)GetItemData(m_nCurrentRow, 0);
	ASSERT(pInfo);
	pInfo->SetImageIndex(index);
	SetItemImage(m_nCurrentRow, 3, index + 4);
	RedrawCell(m_nCurrentRow, 3);
*/
}

void CLayerGridCtrl::OnDestroy() 
{
	CGridCtrl::OnDestroy();
}


