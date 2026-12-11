// LayerDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LayerDlg.h"
#include "afxdialogex.h"


// CLayerDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLayerDlg, CDialogEx)

CLayerDlg::CLayerDlg(CDrawLinkArray * pArr,CWnd* pParent /*=NULL*/)
	: CDialogEx(CLayerDlg::IDD, pParent), m_pArr(pArr)
{
	ASSERT_VALID(pArr);
	m_pArr = pArr;
	m_hParent = pParent->GetSafeHwnd();
	m_noLay = pArr->GetLayer()-1;
}

CLayerDlg::~CLayerDlg()
{
}

void CLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_GridControl(pDX, IDC_GRID, m_grid);
	DDX_Control(pDX, IDC_LAYER_FILTER, m_combo);
}


BEGIN_MESSAGE_MAP(CLayerDlg, CDialogEx)
	ON_WM_CLOSE()
//	ON_WM_INITMENU()
ON_WM_DESTROY()
ON_CBN_SELCHANGE(IDC_LAYER_FILTER, &CLayerDlg::OnCbnSelchangeLayerFilter)
ON_BN_CLICKED(IDC_LAYER_NEW, &CLayerDlg::OnClickedLayerNew)
ON_BN_CLICKED(IDC_LAYER_DEL, &CLayerDlg::OnClickedLayerDel)
END_MESSAGE_MAP()


// CLayerDlg 메시지 처리기입니다.


void CLayerDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnClose();
}


//void CLayerDlg::OnInitMenu(CMenu* pMenu)
//{
//	CDialogEx::OnInitMenu(pMenu);
//
//	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
//}


BOOL CLayerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_ImageList.Create(MAKEINTRESOURCE(IDB_ONOFF), 16, 1, (COLORREF)0xFFFFFF);
	//	CBitmap bitmap;
	//	bitmap.LoadBitmap(IDB_HIDDEN);
	//	m_ImageList.Add(&bitmap, RGB(255,255,255));

	m_grid.SetImageList(&m_ImageList);
	m_combo.SetImageList(&m_ImageList);

 
/*
m_grid.SetEditable(TRUE);   
	m_grid.SetListMode(FALSE);  // selected line
	m_grid.EnableDragAndDrop(FALSE);
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(TRUE);
	try {
		m_grid.SetRowCount(m_pArr->GetSize());
		m_grid.SetColumnCount(10);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	DWORD dwTextStyle = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
*/
	m_grid.EnableDragAndDrop(TRUE);
	m_grid.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));

  m_grid.SetFixedColumnSelection(TRUE);
  m_grid.SetFixedRowSelection(TRUE);
	m_grid.EnableColumnHide();

  m_grid.AutoSize();
	m_grid.SetCompareFunction(CGridCtrl::pfnCellNumericCompare);


	// fill rows/cols with text
	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(_T("No"));
	m_grid.SetColumnWidth(0,30);
	m_grid.SetItem(&item);

	item.col = 1;
	item.strText.Format(_T("Name"));
	m_grid.SetColumnWidth(1,100);
	m_grid.SetItem(&item);
	//
	item.col = 2;
	item.strText.Format(_T("View"));
	m_grid.SetColumnWidth(2,30);
	m_grid.SetItem(&item);
	//
	item.col = 3;
	item.strText.Format(_T("Select"));
	m_grid.SetColumnWidth(3,30);
	m_grid.SetItem(&item);
	//
	item.col = 4;
	item.strText.Format(_T("CL-View"));
	m_grid.SetColumnWidth(4,30);
	m_grid.SetItem(&item);
	//
	//
	item.col = 5;
	item.strText.Format(_T("Circle"));
	m_grid.SetColumnWidth(5,50);
	m_grid.SetItem(&item);
	//
	item.col = 6;
	item.strText.Format(_T("Tol"));
	m_grid.SetColumnWidth(6,50);
	m_grid.SetItem(&item);
	//
	item.col = 7;
	item.strText.Format(_T("Drill No"));
	m_grid.SetColumnWidth(7,50);
	m_grid.SetItem(&item);
	//
	item.col = 8;
	item.strText.Format(_T("Size"));
	m_grid.SetColumnWidth(8,50);
	m_grid.SetItem(&item);
	//
	item.col = 9;
	item.strText.Format(_T("Remark"));
	m_grid.SetColumnWidth(9,100);
	m_grid.SetItem(&item);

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
	m_combo.SetCurSel(m_noLay);
	//	m_grid.AutoSize();
	m_grid.SetColumnWidth(0, m_grid.GetColumnWidth(0) + 5);

	return TRUE;  // return TRUE unless you set the focus to a control
// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CLayerDlg::AddLayerInfo(int nRow, CDrawLinkProperty * pGrp)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT | GVIF_PARAM | GVIF_STATE;
  item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	CString str;
	str.Format(_T("%d"),nRow);
	item.strText = str;
	item.lParam = (LPARAM)pGrp;
	item.nState = GVIS_READONLY;
	m_grid.SetItem(&item);
	//
	item.col = 8;
	str.Format(_T("%d(%d)"),pGrp->GetSize(),pGrp->GetHead()->GetSizePoint());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	item.col = 1;
	item.mask = GVIF_TEXT | GVIF_FORMAT | GVIF_PARAM;
	item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText = pGrp->GetName();
	item.lParam = (LPARAM)pGrp;
	m_grid.SetItem(&item);
	//
	item.col = 5;
	str.Format(_T("%0.3f"),pGrp->GetPcbCircle());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	item.col = 6;
	str.Format(_T("%0.3f"),pGrp->GetPcbPinSize());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	item.col = 7;
	str.Format(_T("%d"),pGrp->GetPcbDrillCutNo());
	item.strText = str;
	m_grid.SetItem(&item);
	//
	item.col = 9;
	item.strText = pGrp->GetRemark();
	m_grid.SetItem(&item);
	//
	item.col = 2;
	item.mask = GVIF_IMAGE | GVIF_FORMAT | GVIF_STATE;
	item.nFormat = DT_CENTER | DT_VCENTER;
	item.iImage = pGrp->IsDraw() ? 0 : 1;
	item.nState = GVIS_READONLY;
	m_grid.SetItem(&item);
	//
	item.col = 3;
	item.iImage = pGrp->IsSelected() ? 2 : 3;
	m_grid.SetItem(&item);
	//
	item.col = 4;
	item.iImage = pGrp->IsDraw() ? 0 : 1;
	m_grid.SetItem(&item);
	//
/*
	item.col = 5;
	item.iImage = pInfo->GetSymbol() + 5;
//	int nn = pInfo->GetSymbol();
	m_grid.SetItem(&item);
*/

	m_grid.EnsureVisible(nRow, 0);
	m_grid.RedrawRow(nRow);
}



void CLayerDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
		m_ImageList.DeleteImageList();	
}


void CLayerDlg::OnCbnSelchangeLayerFilter()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CLayerDlg::OnClickedLayerNew()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	const int nRow = m_grid.GetRowCount();
	if(nRow < 0xff)
	{
		CDrawLinkProperty* pGrp;
		CString str;
		str.Format(_T("%d"),nRow);
		pGrp = m_pArr->AddName(str);
//		int size = m_pArr->GetSize();
		m_grid.SetRowCount(nRow + 1);
		AddLayerInfo(nRow, pGrp);

		int nIndex = m_combo.AddString(pGrp->GetName());
		ASSERT(nIndex >= 0);
		m_combo.SetItemDataPtr(nIndex, (void*)pGrp);
	}
}

int CLayerDlg::GetLayer()
{
	return m_noLay+1;
}


void CLayerDlg::OnClickedLayerDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nRow;
	CCellRange crange = m_grid.GetSelectedCellRange();
	int min = crange.GetMinRow();
	int max = crange.GetMaxRow();
	min = (min == 0) ? 1 : min;
	for(nRow = min; nRow <= max; nRow++)
	{
		int drawsize = m_pArr->GetAt(min)->GetSize();
//		int size = m_pArr->GetSize();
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
}


void CLayerDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	UpdateData();
	m_grid.UpdateData();
	CDrawLinkProperty* pGrp;
	pGrp = m_pArr->GetAt(1);
	GV_ITEM item;
	CString stText;
	int nRow=1;
	while(pGrp)
	{
		stText = m_grid.GetItemText(nRow,1);
		pGrp->SetName(stText);
		nRow++;
		pGrp = pGrp->m_pNext;
	}
	m_noLay = m_combo.GetCurSel();
	CDialogEx::OnOK();
}
