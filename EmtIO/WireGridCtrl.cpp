// WireGridCtrl.cpp : implementation file
//


#include "stdafx.h"
//#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
#include "WireGridCtrl.h"
#include "ImageSelBar.h"
#include "resource.h"

#include "../MyDraw/Global_draw.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int GridArr_d[NO_ROW_DOUBLE] = {1,2,3,4,5,6,7,8,9,10,15,20,22};
int GridArr_s[NO_ROW_STR] = {11,12,13,14,16,17,18,19,21,23,24};
int GridArr_cid[NO_ROW_STR] = {0,1,2,3,5,6,7,8,10,12,13};

#define COLOR_DISABLE RGB(120,120,120)

/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl
BEGIN_MESSAGE_MAP(CWireGridCtrl, CGridCtrl)
	//{{AFX_MSG_MAP(CWireGridCtrl)
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
	ON_COMMAND_RANGE(ID_IMAGESELBASE, ID_IMAGESELBASE+11, OnImageSel)
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

CWireGridCtrl::CWireGridCtrl()
{
	m_nCurrentRow = -1;
	m_nClickRow = -1;
	CString str,str1;
	str.LoadString(IDS_MESSAGE_187);
	str1 = str.Left(str.Find(','));
//offset
	m_aOffset.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aOffset.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aOffset.Add(str1);
//taper
	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aTaper.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aTaper.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aTaper.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aTaper.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aTaper.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aTaper.Add(str1);

	// Cutmode
	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aCutMode.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aCutMode.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aCutMode.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aCutMode.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aCutMode.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aCutMode.Add(str1);

	str = str.Mid(str.Find(',')+1);
	str1 = str.Left(str.Find(','));
	m_aCutMode.Add(str1);

	str = str.Mid(str.Find(',')+1);
	m_aCutMode.Add(str);

//	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);

}

CWireGridCtrl::~CWireGridCtrl()
{
	m_aOffset.RemoveAll();
	m_aTaper.RemoveAll();
	m_aCutMode.RemoveAll();

//	m_toolbar->DestroyWindow();
//	delete m_toolbar;
}


/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl message handlers

BOOL CWireGridCtrl::ShowImageSelBar(CPoint point)
{
/*
	CWinApp *pApp = AfxGetApp();

	m_toolbar = new CToolBar();
	DWORD style = WS_CHILD | WS_VISIBLE | CBRS_TOOLTIPS;
	style |= (CBRS_ALIGN_TOP & CBRS_ALIGN_ANY);
	m_toolbar->CreateEx(this, TBSTYLE_FLAT, style);
	m_toolbar->LoadToolBar(IDR_WIREAPP);
//	m_toolbar->ModifyStyle(WS_CAPTION, NULL);
	CFrameWnd* pFrame = this->GetParentFrame();
	ASSERT_KINDOF(CFrameWnd, pFrame);
	
	//pFrame->ShowControlBar(&bar, FALSE, FALSE); // hide
	pFrame->FloatControlBar(m_toolbar, point); // position
	pFrame->ShowControlBar(m_toolbar,TRUE,FALSE);
	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
*/

	/*
	CImageSelBar& bar = ((CMyCAM2000App*)AfxGetApp())->GetImageSelBar();
	
	bar.m_wndTarget = this;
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
	return TRUE;
}

void CWireGridCtrl::OnRButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	if(!IsValid(cell) && nFlags == MK_RBUTTON)
	{
		if(cell.col == -1)
		{
			AdjustInOutStrip(cell.row);
		}
	}
	if(IsValid(cell) && nFlags == MK_RBUTTON)
	{
		if(cell.col >= 1)
			Adjust1stBase(cell.row,cell.col);
	}

}

void CWireGridCtrl::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
	str.Trim();
	if(str.GetLength() > 127)
	{
		str = str.Left(127);
	}
	int n;
	CString stri;
	switch(nRow)
	{
		case WIRE_GRID_OFFSET:
		{
			CGridCellBase *pCellBase = GetCell(nRow, nCol);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_COMBO)
			{
				SetCellType(nRow, nCol, RUNTIME_CLASS(CGridCell));
				SetItemText(nRow, nCol,str);
				SetItemState(nRow, nCol, GetItemState(nRow, nCol) & ~GVIS_READONLY);
				Invalidate();
			}
			n = m_aOffset.GetSize();
			for (int i=0; i<n; i++)
			{
				if(m_aOffset.GetAt(i) == str)
				{
					m_pWireInfor->SetOffsetDir(nCol-1,i);
					break;
				}
			}
		}break;
		case WIRE_GRID_TAPER:
		{
			CGridCellBase *pCellBase = GetCell(nRow, nCol);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_COMBO)
			{
				SetCellType(nRow, nCol, RUNTIME_CLASS(CGridCell));
				SetItemText(nRow, nCol,str);
				SetItemState(nRow, nCol, GetItemState(nRow, nCol) & ~GVIS_READONLY);
				Invalidate();
			}
			n = m_aTaper.GetSize();
			for (int i=0; i<n; i++)
			{
				if(m_aTaper.GetAt(i) == str)
				{
					stri.Format(_T("%d"),i);
					m_pWireInfor->SetGridTaperDir(nCol-1,i);
				}
			}
		}break;
		case WIRE_GRID_CUTMODE:
		{
			CGridCellBase *pCellBase = GetCell(nRow, nCol);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_COMBO)
			{
				SetCellType(nRow, nCol, RUNTIME_CLASS(CGridCell));
				SetItemText(nRow, nCol,str);
				SetItemState(nRow, nCol, GetItemState(nRow, nCol) & ~GVIS_READONLY);
				Invalidate();
			}
			n = m_aCutMode.GetSize();
			for (int i=0; i<n; i++)
			{
				if(m_aCutMode.GetAt(i) == str)
				{
					stri.Format(_T("%d"),i);
					m_pWireInfor->SetGridCutModeDir(nCol-1,i);
				}
			}
		}break;
		case WIRE_GRID_APP_TYPE:
		{
			int n = pgvDispInfo->combono;
			CGridCellBase *pCellBase = GetCell(nRow, nCol);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_COMBO)
			{
				SetCellType(nRow, nCol, RUNTIME_CLASS(CGridCell));
				SetItemText(nRow, nCol,str);
				SetItemState(nRow, nCol, GetItemState(nRow, nCol) & ~GVIS_READONLY);
				Invalidate();
			}
			if(n == 3)
			{
				SetItemImage(nRow, nCol,n);
				m_pWireInfor->SetApproachType(nCol-1,n);
				SetItemImage(nRow+NO_RELATION, nCol,NO_MAX_APP_TYPE);
				m_pWireInfor->SetRetractType(nCol-1,0);
			}
			else
			{
				SetItemImage(nRow, nCol,n);
				m_pWireInfor->SetApproachType(nCol-1,n);
				SetItemImage(nRow+NO_RELATION, nCol,n+NO_MAX_APP_TYPE);
				m_pWireInfor->SetRetractType(nCol-1,n);
			}
//			cell.row += NO_RELATION;
		}break;
		case WIRE_GRID_APP_RADIUS:
		case WIRE_GRID_APP_NOR_LNG:
		{
			m_pWireInfor->SetGridData_2(nCol-1,nRow-1-MAX_ROW_GRID,str);
			m_pWireInfor->SetGridData_2(nCol-1,nRow-1-MAX_ROW_GRID+NO_RELATION,str);
			SetItemText(nRow+NO_RELATION,nCol,str);
		}break;
		case WIRE_GRID_APP_EXT_LNG:
		{
			m_pWireInfor->SetApproachLength(nCol-1,str);
		}break;
		case WIRE_GRID_RETRACT_TYPE:
		{
			int n = pgvDispInfo->combono;
			CGridCellBase *pCellBase = GetCell(nRow, nCol);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_COMBO)
			{
				SetCellType(nRow, nCol, RUNTIME_CLASS(CGridCell));
				SetItemText(nRow, nCol,str);
				SetItemState(nRow, nCol, GetItemState(nRow, nCol) & ~GVIS_READONLY);
				Invalidate();
			}
			SetItemImage(nRow+NO_RELATION, nCol,n+NO_MAX_APP_TYPE);
			m_pWireInfor->SetRetractType(nCol-1,n);
		}break;
		case WIRE_GRID_RCT_EXT_LNG:
		{
			if((nCol == 1) && (m_pWireInfor->GetPathType() == PATH_PUNCH))
			{
				m_pWireInfor->SetPunchExtLength(1,str);
			}
			else if((nCol == 1) && 
				((m_pWireInfor->GetPathType() == PATH_AUTO_ONE) || (m_pWireInfor->GetPathType() == PATH_AUTO_ZIGZAG)))
			{
				m_pWireInfor->SetRctExtLength(0,str);
//				m_pWireInfor->SetAutoCutExtLength(1,str);
//				m_pWireInfor->AdjustAutoOnewayType(0,TRUE);
			}
			else
				m_pWireInfor->SetGridData_2(nCol-1,nRow-1-MAX_ROW_GRID,str);
		}break;
		case WIRE_GRID_RCT_NOR_LNG:
		{
			if((nCol == 1) && (m_pWireInfor->GetPathType() == PATH_PUNCH))
			{
				m_pWireInfor->SetGridData_2(nCol-1,nRow-1-MAX_ROW_GRID,str);
				m_pWireInfor->AdjustPunchType(1,TRUE);
			}
			else if((nCol == 1) && (m_pWireInfor->GetPathType() == PATH_AUTO_ONE))
			{
				m_pWireInfor->SetRctNorLength(0,str);
				m_pWireInfor->SetRctNorLength(1,str);
				m_pWireInfor->AdjustAutoOnewayType(0,TRUE);
			}
			else if((nCol == 1) && (m_pWireInfor->GetPathType() == PATH_AUTO_ZIGZAG))
			{
				m_pWireInfor->SetRctNorLength(0,str);
				m_pWireInfor->SetRctNorLength(1,str);
				m_pWireInfor->AdjustAutoZigZagType(FALSE,TRUE);
			}
			else
				m_pWireInfor->SetGridData_2(nCol-1,nRow-1-MAX_ROW_GRID,str);
		}break;
		case WIRE_GRID_INCONER_TYPE:
		{
			int n = pgvDispInfo->combono;
			CGridCellBase *pCellBase = GetCell(nRow, nCol);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_COMBO)
			{
				SetCellType(nRow, nCol, RUNTIME_CLASS(CGridCell));
				SetItemText(nRow, nCol,str);
				SetItemState(nRow, nCol, GetItemState(nRow, nCol) & ~GVIS_READONLY);
				Invalidate();
			}
			SetItemImage(nRow+NO_RELATION, nCol,n+NO_MAX_APP_TYPE);
			m_pWireInfor->SetEdgeInType(nCol-1,(float)n);
			if(n == 1)
				m_pWireInfor->SetEdgeInRadius(nCol-1,g_GetConcaveText());
			else if(n == 2)
				m_pWireInfor->SetEdgeInRadius(nCol-1,g_GetConcaveRadius());
			else
				m_pWireInfor->SetEdgeInRadius(nCol-1,_T(""));
		}break;
		case WIRE_GRID_OUTCONER_TYPE:
		{
			int n = pgvDispInfo->combono;
			CGridCellBase *pCellBase = GetCell(nRow, nCol);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_COMBO)
			{
				SetCellType(nRow, nCol, RUNTIME_CLASS(CGridCell));
				SetItemText(nRow, nCol,str);
				SetItemState(nRow, nCol, GetItemState(nRow, nCol) & ~GVIS_READONLY);
				Invalidate();
			}
			SetItemImage(nRow+NO_RELATION, nCol,n+NO_MAX_APP_TYPE);
			m_pWireInfor->SetEdgeOutType(nCol-1,(float)n);
			if(n == 1)
				m_pWireInfor->SetEdgeOutRadius(nCol-1,g_GetConvexText());
			else if(n == 2)
				m_pWireInfor->SetEdgeOutRadius(nCol-1,g_GetConvexRadius());
			else
				m_pWireInfor->SetEdgeOutRadius(nCol-1,_T(""));
		}break;
		default:
		{
			if(nRow <= MAX_ROW_GRID)
				m_pWireInfor->SetGridData(nCol-1,nRow-1,_ttof(str));
			else
				m_pWireInfor->SetGridData_2(nCol-1,nRow-1-MAX_ROW_GRID,str);
		}	break;
	}
	Redraw();
	AutoSize();
}

void CWireGridCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	// 다른 버튼이나 키와 같이 누르지 않고 단독으로 눌렀을 경우에만 적용
	if((cell.col <= 0) || (m_pWireInfor->GetCutNoGrid() < cell.col))
		return;
	if(!IsValid(cell) && nFlags == MK_LBUTTON)
	{
		Adjust1stBase(cell.row,cell.col);
		m_nClickRow = cell.row;
	}

	CGridCtrl::OnLButtonDown(nFlags, point);
	return;
/*
	switch(cell.row)
	{
		case WIRE_GRID_TAPER:
		case WIRE_GRID_OFFSET:
		case WIRE_GRID_CUTMODE:
		case WIRE_GRID_APP_TYPE:
		case WIRE_GRID_RETRACT_TYPE:
		case WIRE_GRID_OUTCONER_TYPE:
		case WIRE_GRID_INCONER_TYPE:
		{
//			GetCellType();
			int n;
			CGridCellBase *pCellBase = GetCell(cell.row,cell.col);
			DWORD ii;
			ii = pCellBase->GetCellType();
			if(ii == CELL_NORMAL)
			{
				SetCellType(cell.row,cell.col, RUNTIME_CLASS(CGridCellCombo));
				CGridCellCombo *pCell = (CGridCellCombo*) GetCell(cell.row,cell.col);
				pCell->SetStyle(CBS_DROPDOWNLIST); //CBS_DROPDOWN, CBS_DROPDOWNLIST, CBS_SIMPLE
				
				switch(cell.row)
				{
					case WIRE_GRID_OFFSET:pCell->SetOptions(m_aOffset);break;
					case WIRE_GRID_TAPER:pCell->SetOptions(m_aTaper);break;
					case WIRE_GRID_CUTMODE:pCell->SetOptions(m_aCutMode);break;
					case WIRE_GRID_APP_TYPE:
					{
						((CGridCellCombo*)pCell)->SetNoImage(IDB_WIRE_RCT);
						pCell->SetImgageAble(TRUE);
						n = m_pWireInfor->GetApproachType(cell.col-1);
						SetItemImage(cell.row, cell.col,n);
					}break;
					case WIRE_GRID_RETRACT_TYPE:
					{
						((CGridCellCombo*)pCell)->SetNoImage(IDB_WIRE_APP2);
						pCell->SetImgageAble(TRUE);
						n = m_pWireInfor->GetRetractType(cell.col-1);
						SetItemImage(cell.row, cell.col,n);
					}break;
					case WIRE_GRID_INCONER_TYPE:
					{
						((CGridCellCombo*)pCell)->SetNoImage(IDB_WIRE_IN);
						pCell->SetImgageAble(TRUE);
						n = m_pWireInfor->GetEdgeInType(cell.col-1);
						SetItemImage(cell.row, cell.col,n);
					}break;
					case WIRE_GRID_OUTCONER_TYPE:
					{
						((CGridCellCombo*)pCell)->SetNoImage(IDB_WIRE_OUT);
						pCell->SetImgageAble(TRUE);
						n = m_pWireInfor->GetEdgeOutType(cell.col-1);
						SetItemImage(cell.row, cell.col,n);
					}break;
				}
			}
		}break;
	}
*/
	/*
		case WIRE_GRID_OUTCONER_TYPE:
		{
			n = m_pWireInfor->GetEdgeOutType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_OUT,n);
			break;
		}
		case WIRE_GRID_INCONER_TYPE:
		{
			n = m_pWireInfor->GetEdgeInType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_IN,n);
			break;
		}
		case	WIRE_GRID_APP_TYPE:
		{
			n = m_pWireInfor->GetApproachType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_APP2,n);
			break;
		}
		case WIRE_GRID_RETRACT_TYPE:
		{
			n = m_pWireInfor->GetRetractType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_RCT,n);
			break;
		}
		if(cell.row == WIRE_GRID_APP_TYPE)
		{
//			ClientToScreen(&point);
//			point.Offset(5, -5);
//			ShowImageSelBar(point);
			n = m_pWireInfor->GetApproachType(cell.col-1);
			if(n >= (NO_MAX_APP_TYPE-1))
				n = 0;
			else
				n++;

			if(n == 3)
			{
				SetItemImage(cell.row, cell.col,n);
				m_pWireInfor->SetApproachType(cell.col-1,n);
				if(m_iMode != 2)
				{
					SetItemImage(cell.row+NO_RELATION, cell.col,NO_MAX_APP_TYPE);
					m_pWireInfor->SetRetractType(cell.col-1+NO_RELATION,0);
				}
			}
			else
			{
				SetItemImage(cell.row, cell.col,n);
				m_pWireInfor->SetApproachType(cell.col-1,n);
				if(m_iMode != 2)
				{// 망치로 수정할땐 건너뛴다.
					SetItemImage(cell.row+NO_RELATION, cell.col,n+NO_MAX_APP_TYPE);
					m_pWireInfor->SetRetractType(cell.col-1,n);
				}
			}
				RedrawCell(cell);
			cell.row += NO_RELATION;
			RedrawCell(cell);
		}
		else if(cell.row == WIRE_GRID_RETRACT_TYPE)
		{
			n = m_pWireInfor->GetRetractType(cell.col-1);
			if(n >= (NO_MAX_RCT_TYPE-1))
				n = 0;
			else
				n++;

			SetItemImage(cell.row, cell.col,n+NO_MAX_APP_TYPE);
			m_pWireInfor->SetRetractType(cell.col-1,n);
			RedrawCell(cell);
		}
		else if(cell.row == WIRE_GRID_INCONER_TYPE)
		{
			n = m_pWireInfor->GetEdgeInType(cell.col-1);
			if(n >= (NO_MAX_INCONER_TYPE-1))
				n = 0;
			else
				n++;
			SetItemImage(cell.row, cell.col,n+NO_MAX_APP_TYPE+NO_MAX_RCT_TYPE);
			m_pWireInfor->SetEdgeInType(cell.col-1,n);
			RedrawCell(cell);
		}
		else if(cell.row == WIRE_GRID_OUTCONER_TYPE)
		{
			n = m_pWireInfor->GetEdgeOutType(cell.col-1);
			if(n >= (NO_MAX_OUTCONER_TYPE-1))
				n = 0;
			else
				n++;
			SetItemImage(cell.row, cell.col,n+NO_MAX_APP_TYPE+NO_MAX_INCONER_TYPE+NO_MAX_RCT_TYPE);
			m_pWireInfor->SetEdgeOutType(cell.col-1,n);
			RedrawCell(cell);
		}
*/
		CGridCtrl::OnLButtonDown(nFlags, point);
	}

void CWireGridCtrl::AdjustInOutStrip(int no)
{
	switch(no)
	{
		case WIRE_GRID_APP_RADIUS:
			m_pWireInfor->SetApproachRadiusUnused(m_pWireInfor->IsApproachRadiusUnused()^1);break;
		case WIRE_GRID_APP_EXT_LNG:
			m_pWireInfor->SetApproachExtendLngUnused(m_pWireInfor->IsApproachExtendLngUnused()^1);break;
		case WIRE_GRID_APP_NOR_LNG:
			m_pWireInfor->SetApproachNormalLngUnused(m_pWireInfor->IsApproachNormalLngUnused()^1);break;
		case WIRE_GRID_APP_CODE:
			m_pWireInfor->SetApproachCodeUnused(m_pWireInfor->IsApproachCodeUnused()^1);break;
		case WIRE_GRID_RCT_RADIUS:
			m_pWireInfor->SetRetractRadiusUnused(m_pWireInfor->IsRetractRadiusUnused()^1);break;
		case WIRE_GRID_RCT_EXT_LNG:
			m_pWireInfor->SetRetractExtendLngUnused(m_pWireInfor->IsRetractExtendLngUnused()^1);break;
		case WIRE_GRID_RCT_NOR_LNG:
			m_pWireInfor->SetRetractNormalLngUnused(m_pWireInfor->IsRetractNormalLngUnused()^1);break;
		case WIRE_GRID_RCT_CODE:
			m_pWireInfor->SetRetractCodeUnused(m_pWireInfor->IsRetractCodeUnused()^1);break;
		case WIRE_GRID_INCONER_TYPE+1:
			m_pWireInfor->SetIncornerUnused(m_pWireInfor->IsIncornerUnused()^1);break;
		case WIRE_GRID_OUTCONER_TYPE+1:
			m_pWireInfor->SetOutcornerUnused(m_pWireInfor->IsOutcornerUnused()^1);break;
		case WIRE_GRID_STRIPER_TYPE:
			m_pWireInfor->SetStriperUnused(m_pWireInfor->IsStriperUnused()^1);break;
	}
	SetDisableColor(m_pWireInfor->GetCuttingNo());
}

void CWireGridCtrl::Adjust1stBase(int nRow,int nCol)
{
	int no,i;
	if((nCol > 0) && (nRow == -1))
	{
		if(m_pWireInfor->GetCuttingNo() >= nCol)
		{
			m_pWireInfor->SetSkipCut(nCol);
			SetDisableColor(m_pWireInfor->GetCuttingNo());
		}
		return;
	}

	if(nCol == -1)
		nCol = 1;

	if(nRow > MAX_ROW_GRID)
	{
		switch(nRow)
		{
			case WIRE_GRID_RETRACT_TYPE:
			{
				no = m_pWireInfor->GetRetractType(nCol-1);
				for(i = nCol; i < m_pWireInfor->GetCuttingNo(); i++)
					m_pWireInfor->SetRetractType(i,no);
				Redraw();
			}break;
			case WIRE_GRID_INCONER_TYPE:
			{
				no = m_pWireInfor->GetEdgeInType(nCol-1);
				for(i = nCol; i < m_pWireInfor->GetCuttingNo(); i++)
					m_pWireInfor->SetEdgeInType(i,(double)no);
				Redraw();
			}break;
			case WIRE_GRID_OUTCONER_TYPE:
			{
				no = m_pWireInfor->GetEdgeOutType(nCol-1);
				for(i = nCol; i < m_pWireInfor->GetCuttingNo(); i++)
					m_pWireInfor->SetEdgeOutType(i,(double)no);
				Redraw();
			}break;
			default:
			{
				CString val = m_pWireInfor->GetGridData_2(nCol-1,nRow-(MAX_ROW_GRID+1));
				for(i = nCol; i < m_pWireInfor->GetCuttingNo(); i++)
				{
					m_pWireInfor->SetGridData_2(i,nRow-(MAX_ROW_GRID+1),val);
				}
				Redraw();
			}break;
		}
	}
	else
	{
		int noCut = m_pWireInfor->GetCutNoGrid();
		switch(nRow)
		{
			case WIRE_GRID_OFFADD:
			{
				int id = (int)m_pWireInfor->GetOffsetAddress(nCol-1);
				for(i = nCol; i < noCut; i++)
					m_pWireInfor->SetOffsetAddress(i,(double)++id);
				Redraw();
			}break;
			case WIRE_GRID_ELEC:
			{
				int id = (int)m_pWireInfor->GetElectronic(nCol-1);
				for(i = nCol; i < noCut; i++)
					m_pWireInfor->SetElectronic(i,(double)++id);
				Redraw();
			}break;
			case WIRE_GRID_ANGLE:
			{
/*				ang = m_pWireInfor->GetGridTaperAngle(nCol-1);
				int pathtp = m_pWireInfor->GetPathType();
				if((pathtp == PATH_ONE_WAY) || (pathtp == PATH_AUTO_ONE))
				{
					for(i = nCol; i < noCut; i++)
						m_pWireInfor->SetGridTaperAngle(i,ang);
				}
				else
				{
					BOOL dir;
					for(i = nCol; i < noCut; i++)
					{
						dir = i & 1;
						if(dir == TRUE)
							m_pWireInfor->SetGridTaperAngle(i,-ang);
						else
							m_pWireInfor->SetGridTaperAngle(i,ang);
					}
				}
*/
				m_pWireInfor->AdjustPath(TRUE,FALSE);
				Redraw();
			}break;
			case WIRE_GRID_TAPER:
			{
				no = m_pWireInfor->GetGridTaperDir(nCol-1);
				for(i = nCol; i < m_pWireInfor->GetCuttingNo(); i++)
					m_pWireInfor->SetGridTaperDir(i,(double)no);
				Redraw();
			}break;
			case WIRE_GRID_APP_TYPE:
			{
				no = m_pWireInfor->GetApproachType(nCol-1);
				for(i = nCol; i < m_pWireInfor->GetCuttingNo(); i++)
					m_pWireInfor->SetApproachType(i,no);
				Redraw();
			}break;
		}
	}
}

void CWireGridCtrl::CreateInPlaceEditControl(CRect& rect, DWORD dwStyle, UINT nID,
                                              int nRow, int nCol,
                                              LPCTSTR szText, int nChar)
{
	int n;
	switch(nRow)
	{
		case WIRE_GRID_OFFSET:
		{
			new CInPlaceList(this, rect, CBS_DROPDOWNLIST, nID, nRow, nCol, m_aOffset, szText, nChar);
			break;
		}
		case WIRE_GRID_TAPER:
		{
			new CInPlaceList(this, rect, CBS_DROPDOWNLIST, nID, nRow, nCol, m_aTaper, szText, nChar);
			break;
		}
		case WIRE_GRID_CUTMODE:
		{
			new CInPlaceList(this, rect, CBS_DROPDOWNLIST, nID, nRow, nCol, m_aCutMode, szText, nChar);
			break;
		}
		case WIRE_GRID_OUTCONER_TYPE:
		{
			n = m_pWireInfor->GetEdgeOutType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_OUT,n);
			break;
		}
		case WIRE_GRID_INCONER_TYPE:
		{
			n = m_pWireInfor->GetEdgeInType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_IN,n);
			break;
		}
		case	WIRE_GRID_APP_TYPE:
		{
			n = m_pWireInfor->GetApproachType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_APP2,n);
			break;
		}
		case WIRE_GRID_RETRACT_TYPE:
		{
			n = m_pWireInfor->GetRetractType(nCol-1);
			m_pInPlaceImg = new CInPlaceImageList(this, rect, CBS_DROPDOWNLIST, nID, nRow,nCol,IDB_WIRE_RCT,n);
			break;
		}
		default:
			CGridCtrl::CreateInPlaceEditControl(rect, dwStyle, nID, nRow, nCol, szText, nChar);
			break;
	}
}

void CWireGridCtrl::SetDisableColor(int nNo)
{
	CCellID cell ;
	int nRow,nCol,noCut;
	noCut = m_pWireInfor->GetCutNoGrid();
	for(nCol = 1; nCol <= nNo; nCol++)
		{
			for(nRow = 1; nRow <= MAX_ROW_GRID+MAX_ROW_GRID_2-GRID_NOT_USED; nRow++)
			{
				switch (nRow)
				{
					case WIRE_GRID_APP_TYPE:
					case WIRE_GRID_APP_TYPE+1:
					case WIRE_GRID_APP_TYPE+2:
					case WIRE_GRID_APP_TYPE+3:
					case WIRE_GRID_APP_TYPE+4:
					 {
							 SetItemBkColour(nRow,nCol,APP_COLOR);
							 break;
					 }
					case WIRE_GRID_RETRACT_TYPE:
					case WIRE_GRID_RETRACT_TYPE+1:
					case WIRE_GRID_RETRACT_TYPE+2:
					case WIRE_GRID_RETRACT_TYPE+3:
					case WIRE_GRID_RETRACT_TYPE+4:
					 {
							 SetItemBkColour(nRow,nCol,RCT_COLOR);
							 break;
					 }
					default :
					{
						cell.col = nCol; cell.row = nRow;
						RedrawCell(cell);
						SetItemBkColour(nRow,nCol,CLR_DEFAULT);
					}
				}
			}
		}

	int cnt =1;
	for(nCol = 1; nCol <= nNo; nCol++)
	{
		cnt = m_pWireInfor->GetSquareNumber(nCol);
		for(nRow = 1; nRow <= MAX_ROW_GRID+MAX_ROW_GRID_2-GRID_NOT_USED; nRow++)
		{
			if((m_pWireInfor->GetCuttingAble() & cnt) != 0)
			{
				SetItemBkColour(nRow,nCol,COLOR_DISABLE);
			}
		}
	}
	for(nCol = nNo+1; nCol <= noCut; nCol++)
	{
		for(nRow = 1; nRow <= MAX_ROW_GRID+MAX_ROW_GRID_2-GRID_NOT_USED; nRow++)
		{
			SetItemBkColour(nRow,nCol,COLOR_DISABLE);
//				SetItemBkColour(3,3,RGB(0,255,0));
		}
	}
	
	if(m_pWireInfor->IsApproachRadiusUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_APP_RADIUS,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsApproachExtendLngUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_APP_EXT_LNG,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsApproachNormalLngUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_APP_NOR_LNG,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsApproachCodeUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_APP_CODE,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsRetractRadiusUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_RCT_RADIUS,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsRetractExtendLngUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_RCT_EXT_LNG,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsRetractNormalLngUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_RCT_NOR_LNG,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsRetractCodeUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_RCT_CODE,nCol,COLOR_DISABLE);
		}
	}

	if(m_pWireInfor->IsIncornerUnused() == TRUE)
	{  
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_INCONER_TYPE+1,nCol,COLOR_DISABLE);
		}
	}
	if(m_pWireInfor->IsOutcornerUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_OUTCONER_TYPE+1,nCol,COLOR_DISABLE);
		}
	}
	if(m_pWireInfor->IsStriperUnused() == TRUE)
	{
		for(nCol = 1; nCol <= noCut; nCol++)
		{
			SetItemBkColour(WIRE_GRID_STRIPER_TYPE,nCol,COLOR_DISABLE);
		}
	}
	AutoSize();
	Invalidate();
	return;
}


void CWireGridCtrl::Redraw()
{
	double val;
	int i,j;
	CString str;
	str = "     ";
	GV_ITEM item;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	int cnt;
	cnt = m_pWireInfor->GetCutNoGrid();
	SetColumnCount(cnt+1);
	for(i = 1; i < cnt+1; i++)
		SetCell(0,i,i);
	for(i = 0; i < cnt; i++)
	{
		for(j = 0; j < MAX_ROW_GRID; j++)
		{
			if(cnt > i)
			{
				val = m_pWireInfor->GetGridData(i,j);
				if(j == WIRE_GRID_APP_TYPE-1)
						SetItemImage(WIRE_GRID_APP_TYPE,i+1,int(val));
				else
					SetCell(j+1,i+1,val);
			}
			else
				SetCell(j+1,i+1,str);
		}
	}

	for(i = 0; i < cnt; i++)
	{
		for(j = 0; j < MAX_ROW_GRID_2; j++)
		{
			if(cnt > i)
			{
				switch(j)
				{
					case WIRE_GRID_RETRACT_TYPE-1-MAX_ROW_GRID:
					{
						val = m_pWireInfor->GetGridValue_2(i,j);
						SetItemImage(j+1+MAX_ROW_GRID,i+1,int(val+NO_MAX_APP_TYPE));
						break;
					}
					case WIRE_GRID_INCONER_TYPE-1-MAX_ROW_GRID:
					{
						val = m_pWireInfor->GetGridValue_2(i,j);
						SetItemImage(j+1+MAX_ROW_GRID,i+1,int(val+NO_MAX_APP_TYPE+NO_MAX_RCT_TYPE));
						break;
					}
					case WIRE_GRID_OUTCONER_TYPE-1-MAX_ROW_GRID:
					{
						val = m_pWireInfor->GetGridValue_2(i,j);
						SetItemImage(j+1+MAX_ROW_GRID,i+1,int(val+NO_MAX_APP_TYPE+NO_MAX_RCT_TYPE+NO_MAX_INCONER_TYPE));
						break;
					}
					default:
					{
						SetCell(j+1+MAX_ROW_GRID,i+1,m_pWireInfor->GetGridData_2(i,j));
						break;
					}
				}
			}
			else
				SetCell(j+1+MAX_ROW_GRID,i+1,str);
		}
	}
//	for(i = 0; i < MAX_ROW_GRID; i++)
//	{
//		RedrawRow(i);
//	}
	SetDisableColor(m_pWireInfor->GetCutNoGrid());

}

void CWireGridCtrl::RepleaceData(NO_CUT source,NO_CUT target)
{
	int src_no,src_mt,src_th,src_mch;
	int cnt,no,mt,th,mch;
	int size,size_ch;
	GV_ITEM item;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

	src_no = source.noCut;
	src_mt = source.Matrial;
	src_th = source.Thick;
	src_mch = source.Mach;

	no = target.noCut;
	mt = target.Matrial;
	th = target.Thick;
	mch = target.Mach;
	cnt = source.noCutGrid;
//	size = 20*11*40;
//	memcpy(m_pWireInfor->m_pGridDouble[no][mt][th],m_pWireInfor->m_pGridDouble[9][0][0],size);
	size = _msize(m_pWireInfor->m_pGridDouble[0][0][0][0][0]);
	size_ch = _msize(m_pWireInfor->m_pGrid_ch[0][0][0][0][0][0]);
	for(int i = 0; i < cnt; i++)
	{
		for(int j=0; j < MAX_ROW_GRID_2; j++)
		{
			memcpy(m_pWireInfor->m_pGridDouble[no][mt][th][i][j],m_pWireInfor->m_pGridDouble[src_no][src_mt][src_th][i][j],size);
			for(int k= 0; k < MAX_MACHINE_NO; k++)
				memcpy(m_pWireInfor->m_pGrid_ch[no][mt][th][i][j][k],m_pWireInfor->m_pGrid_ch[src_no][src_mt][src_th][i][j][k],size);
		}
	}
	Redraw();
	SetDisableColor(m_pWireInfor->GetCuttingNo());
}


void CWireGridCtrl::Load1stData(int cnt,int no,int mt,int th,int mch)
{
	int size,size_ch;
	GV_ITEM item;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	return;
	if((mt == 0) && (th == 0) && (mch == 0))
		return;
//	size = 20*11*40;
//	memcpy(m_pWireInfor->m_pGridDouble[no][mt][th],m_pWireInfor->m_pGridDouble[9][0][0],size);
	size = _msize(m_pWireInfor->m_pGridDouble[0][0][0][0][0]);
	size_ch = _msize(m_pWireInfor->m_pGrid_ch[0][0][0][0][0][0]);

	if(mch != 0)
	{
		for(int i = 0; i < cnt; i++)
		{
			for(int j=0; j < MAX_ROW_GRID_2; j++)
			{
				memcpy(m_pWireInfor->m_pGridDouble[no][mt][th][i][j],m_pWireInfor->m_pGridDouble[no][mt][th][i][j],size);
				for(int k= 0; k < MAX_MACHINE_NO; k++)
					memcpy(m_pWireInfor->m_pGrid_ch[no][mt][th][i][j][k],m_pWireInfor->m_pGrid_ch[no][mt][th][i][j][0],size);
			}
		}
	}
	else
	{
	}
/*
	if((mt == 0) && (th == 0))
	{
		for(int i = 0; i < cnt; i++)
		{
			for(int j=0; j < MAX_ROW_GRID_2; j++)
			{
				memcpy(m_pWireInfor->m_pGridDouble[no][mt][th][i][j],m_pWireInfor->m_pGridDouble[9][0][0][i][j],size);
				for(int k= 0; k < MAX_MACHINE_NO; k++)
					memcpy(m_pWireInfor->m_pGrid_ch[no][mt][th][i][j][k],m_pWireInfor->m_pGrid_ch[9][0][0][i][j][k],size);
			}
		}
	}
	else if(th == 0)
	{
		for(int i = 0; i < cnt; i++)
		{
			for(int j=0; j < MAX_ROW_GRID_2; j++)
			{
				memcpy(m_pWireInfor->m_pGridDouble[no][mt][th][i][j],m_pWireInfor->m_pGridDouble[no][0][0][i][j],size);
				for(int k= 0; k < MAX_MACHINE_NO; k++)
					memcpy(m_pWireInfor->m_pGrid_ch[no][mt][th][i][j][k],m_pWireInfor->m_pGrid_ch[no][0][0][i][j][k],size);
			}
		}
	}
	else
	{
		for(int i = 0; i < cnt; i++)
		{
			for(int j=0; j < MAX_ROW_GRID_2; j++)
			{
				memcpy(m_pWireInfor->m_pGridDouble[no][mt][th][i][j],m_pWireInfor->m_pGridDouble[no][mt][0][i][j],size);
				for(int k= 0; k < MAX_MACHINE_NO; k++)
					memcpy(m_pWireInfor->m_pGrid_ch[no][mt][th][i][j][k],m_pWireInfor->m_pGrid_ch[no][mt][0][i][j][k],size);
			}
		}
	}
*/
	Redraw();
	SetDisableColor(m_pWireInfor->GetCuttingNo());
}

void CWireGridCtrl::OnImageSel(UINT nID)
{

	ASSERT(ID_IMAGESELBASE <= nID && nID <= ID_IMAGESELBASE + 11);
	// test... 0 ~ 11까지...
	ASSERT(m_nCurrentRow != -1);
	if (m_nCurrentRow == -1)
		return;

	const int index = nID - ID_IMAGESELBASE;
/*
	CLayerInfo* pInfo = (CLayerInfo*)GetItemData(m_nCurrentRow, 0);
	ASSERT(pInfo);
	pInfo->SetImageIndex(index);
	SetItemImage(m_nCurrentRow, 3, index + 4);
*/
	RedrawCell(m_nCurrentRow, 3);
}


CString CWireGridCtrl::GetCellText(int nRow, int nCol)
{
  CGridCellBase * pCell = GetCell(nRow,nCol);
	return pCell->GetText();
}

void CWireGridCtrl::SetCellColor(int nRow, int nCol, int i)
{
  CGridCellBase * pCell = GetCell(nRow,nCol);

	if(nCol == WIRE_GRID_OFFSET)
	{
		pCell->SetTextClr((i == OFFSET_RIGHT) ? RGB(255,0,0) : RGB(0,0,0));	
	}
	else if(nCol == WIRE_GRID_TAPER)
	{
		pCell->SetTextClr((i == EJECT_TAPER) ? RGB(255,0,0) : RGB(0,0,0));	
	}
}

void CWireGridCtrl::SetCell(int nRow, int nCol, double value)
{
	CString str;
	switch(nRow)
	{
		case 0:
			str.Format(_T("%d"),(int)value);
			break;
		case WIRE_GRID_OFFSET:
		{
			str = m_aOffset.GetAt(int(value));
		}break;
		case WIRE_GRID_TAPER:
		{
			str = m_aTaper.GetAt(int(value));
		}break;
		case WIRE_GRID_CUTMODE:
		{
			str = m_aCutMode.GetAt(int(value));
		}break;
		default:
		{
			str = SetItemDouble(nRow,nCol,value);
		}
	}
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(str);
	SetItem(&item);

//	SetItemText(nRow,nCol,str);
}

void CWireGridCtrl::SetCell(int nRow, int nCol, CString str)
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

void CWireGridCtrl::SetItemTextInt(int nRow,int nCol,int value)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(_T("%d"),value);
	SetItem(&item);
	return;
}


CString CWireGridCtrl::SetItemDouble(int nRow,int nCol,double value)
{
	CString str;
	str.Format(_T("%.8f"),value);
	CString strNew = str;
	int nFind = str.Find('.');
	if(nFind > 0)
	{
		CString strleft = str.Left(nFind+1);
		CString strright = str.Mid(nFind+1);
		do
		{
			nFind = strright.GetLength();
			if(strright.GetAt(--nFind) == '0')
				strright = strright.Left(nFind);
			else
				break;
		}while(strright.GetLength() > 0);
		if(strright.GetLength() > 0)
			strNew = strleft + strright;
		else
			strNew = strleft.Left(strleft.GetLength()-1);
	}
	return strNew;
}

void CWireGridCtrl::OnDestroy() 
{
	CGridCtrl::OnDestroy();
}



void CWireGridCtrl::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

//	CGridCtrl::OnMouseMove(nFlags, point);
}
