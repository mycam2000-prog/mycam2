// LayerDialog.cpp : implementation file.
//

#include "stdafx.h"
#include "LayerDialog.h"
#include "LangManager.h"

#include "global_draw.h"
#include "drawlinkarray.h"
#include "cllinklist.h"

//#include "afxdialogex.h"


// CLayerDialog dialog.

/*
__forceinline HMODULE get_my_module_handle( void )
{
 static int s_module_marker = 0;
 MEMORY_BASIC_INFORMATION memory_basic_information;
 if( !VirtualQuery( &s_module_marker, &memory_basic_information, sizeof( memory_basic_information ) ) )
 {
  return NULL;
 }
 return (HMODULE)memory_basic_information.AllocationBase;
}
*/


//IMPLEMENT_DYNAMIC(CLayerDialog, CDialogEx)

CLayerDialog::CLayerDialog(CDrawLinkArray * pArr,CImageSelBar * pSelBar,CWnd* pParent /*=NULL*/)
	: CDialogEx(CLayerDialog::IDD, pParent), m_pArr(pArr), m_pSelBar(pSelBar)
{
	m_nFixCols = 1;
	m_nFixRows = 1;
	m_nCols = 10;
	m_nRows = 20;
//	m_grid.RegisterWindowClass(get_my_module_handle());
	m_grid.RegisterWindowClass(g_hInstance);
	m_grid.SetImageSelBar(m_pSelBar);
}

CLayerDialog::~CLayerDialog()
{
}

void CLayerDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_GridControl(pDX, IDC_GRID, m_grid);             // associate the grid window with a C++ object
	DDX_Control(pDX, IDC_LAYER_FILTER, m_combo);
}


BEGIN_MESSAGE_MAP(CLayerDialog, CDialogEx)
ON_CBN_SELCHANGE(IDC_LAYER_FILTER, &CLayerDialog::OnCbnSelchangeLayerFilter)
ON_BN_CLICKED(IDC_LAYER_NEW, &CLayerDialog::OnClickedLayerNew)
ON_BN_CLICKED(IDC_LAYER_DEL, &CLayerDialog::OnClickedLayerDel)
ON_CONTROL_RANGE(BN_CLICKED, IDC_DRAWALL, IDC_DRAWREVERSE_CL, OnSetButton)
END_MESSAGE_MAP()


// CLayerDialog message handlers.


BOOL CLayerDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	m_ImageList.Create(MAKEINTRESOURCE(IDB_ONOFF), 16, 1, RGB(255,255,255));
	m_combo.SetImageList(&m_ImageList);
	m_grid.SetImageList(&m_ImageList);

	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid.SetFont(&font);

	m_grid.SetEditable(TRUE);   
	m_grid.SetListMode(FALSE);  // selected line
	m_grid.EnableDragAndDrop(TRUE);
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	try {
TRACE(_T("Group Size %d\n"),m_pArr->GetSize());
		m_grid.SetRowCount(m_pArr->GetSize());
		m_grid.SetColumnCount(NO_MAX_COL);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}
	for (int col = 0; col < m_grid.GetColumnCount(); col++)
	{
		GV_ITEM item;
		item.row = 0;
		item.col = col;
		item.mask = GVIF_TEXT | GVIF_FORMAT;
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		switch(col)
		{
			case NO_COL_NO:	item.strText.Format(_T("No"));break;
			case NO_COL_NAME: item.strText.Format(_T("Name"));break;
			case NO_COL_VIEW: item.strText.Format(_T("View"));break;
			case NO_COL_SELECT: item.strText.Format(_T("Select"));break;
			case NO_COL_CL_VIEW: item.strText.Format(_T("CL-View"));break;
			case NO_COL_DIM_HT: item.strText.Format(_T("DHt"));break;
			case NO_COL_DIM_SCALE: item.strText.Format(_T("DSc"));break;
			case NO_COL_CIRCLE: item.strText.Format(_T("Circle"));break;
			case NO_COL_TOL:	item.strText.Format(_T("Tol")); break;
			case NO_COL_DRILL_NO:	item.strText.Format(_T("Drill No"));break;
			case NO_COL_SIZE:	item.strText.Format(_T("Size"));	break;
			case NO_COL_REMARK:	item.strText.Format(_T("Remark")); break;
		}
		m_grid.SetItem(&item);
	}
	CDrawLinkProperty * pGrp;
	pGrp = m_pArr->GetHead()->m_pNext;
	int size = m_combo.GetCount();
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
	ApplyDialogLabels(this);
//	OnInit();
//	m_grid.AutoSize();
//	m_grid.SetColumnWidth(0, m_grid.GetColumnWidth(0) + 5);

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

  m_grid.SetFixedColumnSelection(TRUE);
  m_grid.SetFixedRowSelection(TRUE);
	m_grid.EnableColumnHide();

//    UpdateMenuUI();

    m_grid.AutoSize();

*/
//	m_grid.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}

void CLayerDialog::AddLayerInfo(int nRow, CDrawLinkProperty * pGrp)
{
	GV_ITEM item;
	CString str;
	item.row = nRow;

	item.col = NO_COL_NO;
	item.mask = GVIF_TEXT | GVIF_FORMAT | GVIF_PARAM | GVIF_STATE;
	item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	str.Format(_T("%d"),nRow);
	item.strText = str;
	item.lParam = (LPARAM)pGrp;
//	item.state = GVIS_READONLY;
	m_grid.SetItem(&item);

	//
	item.col = NO_COL_SIZE;
	str.Format(_T("%d(%d)"),pGrp->GetSize(),pGrp->GetHead()->GetSizePoint());
	item.strText = str;
	m_grid.SetItem(&item);

	item.col = NO_COL_NAME;
	item.mask = GVIF_TEXT | GVIF_FORMAT | GVIF_PARAM;
	item.strText = pGrp->GetName();
	item.lParam =(LPARAM)pGrp;
	m_grid.SetItem(&item);

	//
	item.col = NO_COL_DIM_HT;
	str.Format(_T("%0.1f"),pGrp->GetDimTextHeight());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	//
	item.col = NO_COL_DIM_SCALE;
	str.Format(_T("%0.3f"),pGrp->GetDimScaleSize());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	//
	item.col = NO_COL_CIRCLE;
	str.Format(_T("%0.3f"),pGrp->GetPcbCircle());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	item.col = NO_COL_TOL;
	str.Format(_T("%0.3f"),pGrp->GetPcbPinSize());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	item.col = NO_COL_DRILL_NO;
	str.Format(_T("%d"),pGrp->GetPcbDrillCutNo());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	item.col = NO_COL_REMARK;
	item.strText = pGrp->GetRemark();
	m_grid.SetItem(&item);
	//
	item.col = NO_COL_VIEW;
	item.mask = GVIF_IMAGE | GVIF_FORMAT | GVIF_STATE;
	item.nFormat = DT_CENTER | DT_VCENTER;
//	item.state = GVIS_READONLY;
	item.iImage = pGrp->IsDraw() ? 0 : 1;
	m_grid.SetItem(&item);
	//
	item.col = NO_COL_SELECT;
	item.iImage = pGrp->IsSelected() ? 3 : 2;
	m_grid.SetItem(&item);
	//
	item.col = NO_COL_CL_VIEW;
	item.iImage =pGrp->IsDrawCL() ? 0 : 1;
	m_grid.SetItem(&item);
	//

/*	for (int col = 0; col < m_grid.GetColumnCount(); col++)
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
				item.state = GVIS_READONLY;
				str.Format(_T("%d"),nRow);
				item.strText = str;
			}break;
			case 1:
			{
				item.col = 1;
				item.mask = GVIF_TEXT | GVIF_FORMAT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
				item.state = 0;
				item.strText = pGrp->GetName();
				item.lParam = (LPARAM)pGrp;
			}break;
			case 2:
			{
				item.col = 2;
				item.mask = GVIF_IMAGE | GVIF_PARAM;
				item.nFormat = DT_CENTER | DT_VCENTER;
				item.state = GVIS_READONLY;
				item.crBkClr = RGB(128,128,128);             // or - m_grid.SetItemBkColour(row, col, clr);
				item.crFgClr = RGB(255,0,0);    // or - m_grid.SetItemFgColour(row, col, RGB(255,0,0));				    
				item.lParam = (LPARAM)pGrp;
				item.iImage = pGrp->IsDraw() ? 0 : 1;
			}break;
			case 3:
			{
				item.col = 3;
				item.mask = GVIF_IMAGE | GVIF_PARAM;
				item.state = GVIS_READONLY;
				item.nFormat = DT_CENTER | DT_VCENTER;
				item.lParam = (LPARAM)pGrp;
				item.iImage = pGrp->IsSelected() ? 3 : 2;
			}break;
			case 4:
			{
				item.col = 4;
				item.mask = GVIF_IMAGE | GVIF_PARAM;
				item.state = GVIS_READONLY;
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
				item.state = GVIS_READONLY;
				str.Format(_T("%0.3f"),pGrp->GetPcbCircle());
				item.strText = str;
			}break;
			case 6:
			{
				item.col = 6;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.state = GVIS_READONLY;
				str.Format(_T("%0.3f"),pGrp->GetPcbPinSize());
				item.strText = str;
			}break;
			case 7:
			{
				item.col = 7;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.state = GVIS_READONLY;
				str.Format(_T("%d"),pGrp->GetPcbDrillCutNo());
				item.strText = str;
			}break;
			case 8:
			{
				item.col = 8;
				item.mask = GVIF_TEXT | GVIF_PARAM;
				item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS ;
				item.lParam = (LPARAM)pGrp;
				item.state = GVIS_READONLY;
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
		m_grid.SetItem(&item);
	}
*/
	m_grid.EnsureVisible(nRow, 0);
	m_grid.RedrawRow(nRow);
}


BOOL CLayerDialog::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class.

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
	// TODO: Add your control notification handler code here.
}

void CLayerDialog::Redraw()
{
	m_grid.AutoSize();
	m_grid.SetColumnWidth(NO_COL_NO,30);
	m_grid.SetColumnWidth(NO_COL_NAME,100);
	m_grid.SetColumnWidth(NO_COL_VIEW,30);
	m_grid.SetColumnWidth(NO_COL_SELECT,30);
	m_grid.SetColumnWidth(NO_COL_CL_VIEW,30);

	m_grid.SetColumnWidth(NO_COL_DIM_HT,40);
	m_grid.SetColumnWidth(NO_COL_DIM_SCALE,40);

	m_grid.SetColumnWidth(NO_COL_CIRCLE,50);
	m_grid.SetColumnWidth(NO_COL_TOL,50);
	m_grid.SetColumnWidth(NO_COL_DRILL_NO,50);
	m_grid.SetColumnWidth(NO_COL_SIZE,50);
	m_grid.SetColumnWidth(NO_COL_REMARK,100);
}

void CLayerDialog::OnClickedLayerNew()
{
	// TODO: Add your control notification handler code here.
	const int nRow = m_grid.GetRowCount();
	if(nRow < 0xff)
	{
		CDrawLinkProperty* pGrp;
		CString str;
		str.Format(_T("%d"),nRow);
		pGrp = m_pArr->AddName(str);
		int size = m_pArr->GetSize();
		m_grid.SetRowCount(nRow + 1);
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
	int nCol;
	nCol = m_grid.GetFocusCell().col;
	nCol++;
	CDrawLinkProperty * pGroup;
	pGroup = m_pArr->GetAt(nCol);
	if(pGroup)
		pGroup->GetHead()->RemoveAll();
/*	CCellRange crange = m_grid.GetSelectedCellRange();
	int min = crange.GetMinRow();
	int max = crange.GetMaxRow();
	min = (min == 0) ? 1 : min;
	for(nRow = min; nRow <= max; nRow++)
	{
		int drawsize = m_pArr->GetAt(min)->GetSize();
		int size = m_pArr->GetSize();
		int clsize = m_pArr->GetAt(min-1)->GetSize();
		if((min >= 1) && (drawsize == 0) && (clsize == 0))
		{
			m_pArr->RemoveAt(min);
			m_grid.DeleteRow(min);	
			m_grid.Invalidate();
		}
		else
			min++;
	}
*/
}


void CLayerDialog::OnOK()
{
	UpdateData();
	m_grid.UpdateData();
	CDrawLinkProperty* pGrp;
	pGrp = m_pArr->GetAtNo(0);
	GV_ITEM item;
	CString stText;
	int nRow=1;
	while(pGrp)
	{
		stText = pGrp->GetName();
		stText = m_grid.GetItemText(nRow,1);
		pGrp->SetName(stText);
		nRow++;
		pGrp = pGrp->m_pNext;
	}
	m_noLay = m_combo.GetCurSel();
	CDialogEx::OnOK();
}

void CLayerDialog::OnSetButton(UINT ID)
{
	UINT id = ID - IDC_DRAWALL + 1;
	m_grid.OnDrawModeAllChange(id,m_pArr);
}
