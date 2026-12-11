// LayerDialog.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LayerDialog.h"
#include "afxdialogex.h"


// CLayerDialog 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLayerDialog, CDialogEx)

CLayerDialog::CLayerDialog(CDrawLinkArray * pArr,CWnd* pParent /*=NULL*/)
	: CDialogEx(CLayerDialog::IDD, pParent), m_pArr(pArr)
{
	m_OldSize = CSize(-1,-1);
	m_nFixCols = 1;
	m_nFixRows = 1;
	m_nCols = 10;
	m_nRows = 20;
}

CLayerDialog::~CLayerDialog()
{
}

void CLayerDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_GRID, m_Grid);             // associate the grid window with a C++ object
	DDX_Control(pDX, IDC_LAYER_FILTER, m_combo);
}


BEGIN_MESSAGE_MAP(CLayerDialog, CDialogEx)
ON_CBN_SELCHANGE(IDC_LAYER_FILTER, &CLayerDialog::OnCbnSelchangeLayerFilter)
ON_BN_CLICKED(IDC_LAYER_NEW, &CLayerDialog::OnClickedLayerNew)
ON_BN_CLICKED(IDC_LAYER_DEL, &CLayerDialog::OnClickedLayerDel)
END_MESSAGE_MAP()


// CLayerDialog 메시지 처리기입니다.


BOOL CLayerDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_ImageList.Create(MAKEINTRESOURCE(IDB_ONOFF), 16, 1, RGB(255,255,255));
	m_combo.SetImageList(&m_ImageList);
	m_Grid.SetImageList(&m_ImageList);

	m_Grid.EnableDragAndDrop(TRUE);
	m_Grid.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));

	try {
		m_Grid.SetRowCount(m_pArr->GetSize());
		m_Grid.SetColumnCount(10);
		m_Grid.SetFixedRowCount(1);
		m_Grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}
	for (int col = 0; col < m_Grid.GetColumnCount(); col++)
	{
		GV_ITEM item;
		item.row = 0;
		item.col = col;
		item.mask = GVIF_TEXT | GVIF_FORMAT;
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		switch(col)
		{
			case 0:	item.strText.Format(_T("No"));break;
			case 1: item.strText.Format(_T("Name"));break;
			case 2: item.strText.Format(_T("View"));break;
			case 3: item.strText.Format(_T("Select"));break;
			case 4: item.strText.Format(_T("CL-View"));break;
			case 5: item.strText.Format(_T("Circle"));break;
			case 6:	item.strText.Format(_T("Tol")); break;
			case 7:	item.strText.Format(_T("Drill No"));break;
			case 8:	item.strText.Format(_T("Size"));	break;
			case 9:	item.strText.Format(_T("Remark")); break;
		}
		m_Grid.SetItem(&item);
	}

	CDrawLinkProperty * pGrp;
	pGrp = m_pArr->GetHead()->m_pNext;
	int nRow = 1;
	while(pGrp)
	{
		AddLayerInfo(nRow++, pGrp);
		//
		int nIndex = m_combo.AddString(pGrp->GetName());
		ASSERT(nIndex >= 0);
		m_combo.SetItemDataPtr(nIndex, (void*)pGrp);
		pGrp = pGrp->m_pNext;
	}
	m_combo.SetCurSel(m_pArr->GetLayer()-1);
	Redraw();

//	OnInit();
//	m_grid.AutoSize();
//	m_Grid.SetColumnWidth(0, m_Grid.GetColumnWidth(0) + 5);

/*
    OnEditable();
		OnVirtualMode();    // Sets the grid mode, fills the grid
		OnListmode();
    OnCellReadonly();
//    OnItalics();
//    OnTitletips();
//    OnTrackfocus();
//    OnFramefocus();
    OnRowResize();
    OnColResize();
    OnSingleselmode();
    OnSingleColMode();
    OnVertGridLines();
    OnHorzGridLines();
    OnAllowSelection();
    OnCallbackFunction();
//    OnVertical();
//    OnHeaderSort();
//    OnExpandUseFixed();
//		OnRejectEditAttempts();
//		OnRejectEditChanges();

  m_Grid.SetFixedColumnSelection(TRUE);
  m_Grid.SetFixedRowSelection(TRUE);
	m_Grid.EnableColumnHide();

//    UpdateMenuUI();

    m_Grid.AutoSize();

*/
	m_Grid.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CLayerDialog::AddLayerInfo(int nRow, CDrawLinkProperty * pGrp)
{
	for (int col = 0; col < m_Grid.GetColumnCount(); col++)
	{ 
		GV_ITEM item;
		CString str;
		item.row = nRow;
		switch(col)
		{
			case 0:
			{
				item.col = 0;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.nState = GVIS_READONLY;
				str.Format(_T("%d"),nRow);
				item.strText = str;
			}break;
			case 1:
			{
				item.col = 1;
				item.mask = GVIF_TEXT | GVIF_FORMAT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
				item.nState = 0;
				item.strText = pGrp->GetName();
				item.lParam = (LPARAM)pGrp;
			}break;
			case 2:
			{
				item.col = 2;
				item.mask = GVIF_IMAGE | GVIF_PARAM;
//				item.nFormat = DT_CENTER | DT_VCENTER;
//				item.nState = GVIS_READONLY;
										item.crBkClr = RGB(128,128,128);             // or - m_Grid.SetItemBkColour(row, col, clr);
										item.crFgClr = RGB(255,0,0);    // or - m_Grid.SetItemFgColour(row, col, RGB(255,0,0));				    
				item.lParam = (LPARAM)pGrp;
				item.iImage = pGrp->IsDraw() ? 0 : 1;
			}break;
			case 3:
			{
				item.col = 3;
				item.mask = GVIF_IMAGE | GVIF_PARAM;
				item.nState = GVIS_READONLY;
				item.nFormat = DT_CENTER | DT_VCENTER;
				item.lParam = (LPARAM)pGrp;
				item.iImage = pGrp->IsSelected() ? 3 : 2;
			}break;
			case 4:
			{
				item.col = 4;
				item.mask = GVIF_IMAGE | GVIF_PARAM;
				item.nState = GVIS_READONLY;
				item.nFormat = DT_CENTER | DT_VCENTER;
				item.lParam = (LPARAM)pGrp;
				item.iImage = pGrp->IsDraw() ? 0 : 1;
			}break;
			case 5:
			{
				item.col = 5;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.nState = GVIS_READONLY;
				str.Format(_T("%0.3f"),pGrp->GetPcbCircle());
				item.strText = str;
			}break;
			case 6:
			{
				item.col = 6;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.nState = GVIS_READONLY;
				str.Format(_T("%0.3f"),pGrp->GetPcbPinSize());
				item.strText = str;
			}break;
			case 7:
			{
				item.col = 7;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.nState = GVIS_READONLY;
				str.Format(_T("%d"),pGrp->GetPcbDrillCutNo());
				item.strText = str;
			}break;
			case 8:
			{
				item.col = 8;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.nState = GVIS_READONLY;
				str.Format(_T("%d(%d)"),pGrp->GetSize(),pGrp->GetHead()->GetSizePoint());
				item.strText = str;
			}break;
			case 9:
			{
				item.col = 9;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.strText = pGrp->GetRemark();
			}break;
		}
		m_Grid.SetItem(&item);
	}
	m_Grid.EnsureVisible(nRow, 0);
	m_Grid.RedrawRow(nRow);
}


BOOL CLayerDialog::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CDialogEx::OnNotify(wParam, lParam, pResult);
}

BOOL CLayerDialog::PreTranslateMessage(MSG* pMsg) 
{
    if( pMsg->message == WM_KEYDOWN )
    {
        if(pMsg->wParam == VK_RETURN
            || pMsg->wParam == VK_ESCAPE )
        {
            ::TranslateMessage(pMsg);
            ::DispatchMessage(pMsg);
            return TRUE;                    // DO NOT process further
        }
    }
    return CDialog::PreTranslateMessage(pMsg);
}	



void CLayerDialog::OnCbnSelchangeLayerFilter()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CLayerDialog::Redraw()
{
	m_Grid.AutoSize();
	m_Grid.SetColumnWidth(0,30);
	m_Grid.SetColumnWidth(1,100);
	m_Grid.SetColumnWidth(2,30);
	m_Grid.SetColumnWidth(3,30);
	m_Grid.SetColumnWidth(4,30);
	m_Grid.SetColumnWidth(5,50);
	m_Grid.SetColumnWidth(6,50);
	m_Grid.SetColumnWidth(7,50);
	m_Grid.SetColumnWidth(8,50);
	m_Grid.SetColumnWidth(9,100);
}

void CLayerDialog::OnClickedLayerNew()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	const int nRow = m_Grid.GetRowCount();
	if(nRow < 0xff)
	{
		CDrawLinkProperty* pGrp;
		CString str;
		str.Format(_T("%d"),nRow);
		pGrp = m_pArr->AddName(str);
		m_Grid.SetRowCount(nRow + 1);
		AddLayerInfo(nRow, pGrp);

		int nIndex = m_combo.AddString(pGrp->GetName());
		ASSERT(nIndex >= 0);
		m_combo.SetItemDataPtr(nIndex, (void*)pGrp);

		Redraw();
	}
}

int CLayerDialog::GetLayer()
{
	return m_noLay+1;
}


void CLayerDialog::OnClickedLayerDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nRow;
	CCellRange crange = m_Grid.GetSelectedCellRange();
	int min = crange.GetMinRow();
	int max = crange.GetMaxRow();
	min = (min == 0) ? 1 : min;
	for(nRow = min; nRow <= max; nRow++)
	{
		int drawsize = m_pArr->GetAt(min)->GetSize();
		int clsize = m_pArr->GetAt(min-1)->GetSize();
		if((min >= 1) && (drawsize == 0) && (clsize == 0))
		{
			m_pArr->RemoveAt(min);
			m_Grid.DeleteRow(min);	
			m_Grid.Invalidate();
		}
		else
			min++;
	}
}


void CLayerDialog::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	UpdateData();
	m_Grid.UpdateData();
	CDrawLinkProperty* pGrp;
	pGrp = m_pArr->GetAt(1);
	GV_ITEM item;
	CString stText;
	int nRow=1;
	while(pGrp)
	{
		stText = m_Grid.GetItemText(nRow,1);
		pGrp->SetName(stText);
		nRow++;
		pGrp = pGrp->m_pNext;
	}
	m_noLay = m_combo.GetCurSel();
	CDialogEx::OnOK();
}

////////////////////////////////////////////////////
////  load layer dialog
void CLoadLayerDialog::LoadDlg(CDrawLinkArray * pArr)
{
	CLayerDialog dlg(pArr);
			if(dlg.DoModal() == IDOK)
			{
				int no = dlg.GetLayer();
				pArr->SetLayerNo(no);
			}
}
