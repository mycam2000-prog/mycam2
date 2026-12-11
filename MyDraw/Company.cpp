// Company.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Company.h"
#include "afxdialogex.h"

#include "global_draw.h"
#include "AddCompanyDlg.h"
#include "../NewCellTypes/GridCellCheck.h"
	// CCompany 대화 상자입니다.

IMPLEMENT_DYNAMIC(CCompany, CDialogEx)

CCompany::CCompany(CWnd* pParent /*=NULL*/)
	: CDialogEx(CCompany::IDD, pParent)
{
	m_grid.RegisterWindowClass(g_hInstance);
	m_pList = NULL;
}

CCompany::~CCompany()
{
}

void CCompany::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_GridControl(pDX, IDC_GRID_CMY, m_grid);
}


BEGIN_MESSAGE_MAP(CCompany, CDialogEx)
	ON_BN_CLICKED(IDC_ADD_CMY, &CCompany::OnClickedAddCmy)
	ON_MESSAGE(WM_USER_REPLEACE, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnRepelaceItem)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_ADD_CMY2, &CCompany::OnClickedAddCmy2)
END_MESSAGE_MAP()


// CCompany 메시지 처리기입니다.


BOOL CCompany::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_grid.SetHandle(GetSafeHwnd());
	m_grid.SetListData(m_pList);
	m_grid.SetEditable(TRUE);   
	m_grid.SetListMode(FALSE);  // selected line
	m_grid.EnableDragAndDrop(FALSE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid.SetFont(&font);
//	m_grid.SetGridColor(0);
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	m_grid.GetDefaultCell(FALSE, FALSE)->SetBackClr(RGB(0xFF, 0xFF, 0xE0));
	m_nMaxRow = m_pList->m_arrAdd.GetSize();
	m_nMaxCol = 14;
	try {
		m_grid.SetRowCount((m_nMaxRow*2)+2);
		m_grid.SetColumnCount(m_nMaxCol);
		m_grid.SetFixedRowCount(2);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}


  CString strarr;
	strarr.LoadString(IDS_MESSAGE_1002);
	CString stri;

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE ;
//  item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);

	COLORREF clr;
	int row1;
	for(int row=0;row< m_nMaxRow;row++)
	{
		row1 = row*2+2;
		if((row & 1) == 0)
			clr = RGB(245,235,245);
		else// or - 
			clr =CLR_DEFAULT;

		for(int col = 1; col < m_nMaxCol; col++)
		{
//			m_grid.SetItemFgColour(row1, col, 0);
//			m_grid.SetItemFgColour(row1+1, col, 0);
			m_grid.SetItemBkColour(row1, col, clr);
			m_grid.SetItemBkColour(row1+1, col, clr);
		}
	}
//	const char *headers[MAX_ROW_GRID-1] = strarr;
	int i,j,k;
	k = 1;
	for(i = 2; i < 11; i++)
	{
		item.row = 1;
		item.col = i-1;
		item.strText.Format(_T("No%d"), i);
		m_grid.SetItem(&item);

	}
	item.row = 1;
	item.col += 1;
	item.strText.Format(_T("Taper"));
	m_grid.SetItem(&item);

	item.row = 1;
	item.col += 1;
	item.strText.Format(_T("Set"));
	m_grid.SetItem(&item);

	item.row = 1;
	item.col += 1;
	item.strText.Format(_T("etc"));
	m_grid.SetItem(&item);

	for(i = 0; i < m_nMaxCol; i++)
	{
		item.row = 0;
		item.col = k++;
		j = strarr.Find(_T(","));
		if(j < 0)
		{
			stri = strarr;
			strarr.Empty();
		}
		else
		{
			stri = strarr.Left(j);
			strarr = strarr.Mid(j+1);
		}
//		item.strText.Format(_T("%s"), stri);
		item.strText.Format(_T("%s"), stri);
		m_grid.SetItem(&item);
		m_grid.SetColumnWidth(i,50);
		if(i < 4)
			k++;
	}
	m_grid.SetColumnWidth(0,30);
	m_grid.MergeCells(0,1,0,2);
	m_grid.MergeCells(0,3,0,4);
	m_grid.MergeCells(0,5,0,6);
	m_grid.MergeCells(0,7,0,8);
//		m_grid.Refresh();

//	range.Set(0,0,1,0);
//  item.mask    |= (GVIF_BKCLR|GVIF_FGCLR);
//	item.crFgClr = 0;

	for(i=0;i< m_nMaxRow ;i++)
	{
		SetData(i);
	}

	if(m_pList->m_MyCmp.notax.noTax > 0)
	{
		CString str;
		str = m_pList->m_MyCmp.name_cpm;
		SetDlgItemText( IDC_ADD_CMY2, str);
		UpdateData(FALSE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CCompany::SetData(int row)
{
	COMPANYHEADER  * data;
	data = (PCOMPANYHEADER)m_pList->m_arrAdd.GetAt(row);
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE ;
	CString str;
	item.row = row*2+2;
	item.col = 0;

	item.strText.Format(_T("%d"), data->ID+1);
	m_grid.SetItem(&item);

	m_grid.MergeCells(item.row,1,item.row,2);
	m_grid.MergeCells(item.row,3,item.row,4);
	m_grid.MergeCells(item.row,5,item.row,6);
	m_grid.MergeCells(item.row,7,item.row,8);

	item.col = 1;
	item.strText.Format(_T("%s"), data->name_cpm);
	m_grid.SetItem(&item);

	item.col = 3;
	item.strText.Format(_T("%s"), data->name_pst);
	m_grid.SetItem(&item);

	item.col = 5;
	item.strText.Format(_T("%d-%d-%d"), data->notax.noTax, data->notax.noTax_2, data->notax.noTax_5);
	m_grid.SetItem(&item);

	item.col = 7;
	item.strText.Format(_T("%s"), data->tel_pst);
	m_grid.SetItem(&item);

	item.col = 9;
	item.strText.Format(_T("%0.1f"), data->unit.addRate[UNIT_LNG]);
	m_grid.SetItem(&item);

	item.col = 10;
	item.strText.Format(_T("%0.1f"), data->unit.addRate[UNIT_SUPER]);
	m_grid.SetItem(&item);

	item.col = 11;
	item.strText.Format(_T("%0.1f"), data->unit.addRate[UNIT_SHORT]);
	m_grid.SetItem(&item);

	item.col = 12;
	item.strText.Format(_T("%0.1f"), data->unit.addRate[UNIT_THREAD]);
	m_grid.SetItem(&item);

	item.col = 13;
	item.strText.Format(_T("%0.1f"), data->unit.lngsmall);
	m_grid.SetItem(&item);

	item.row++;
	item.col = 10;
	item.strText.Format(_T("%0.1f"), data->unit.addRate[UNIT_TAPER]);
	m_grid.SetItem(&item);

	item.col = 11;
	item.strText.Format(_T("%0.1f"), data->unit.addRate[UNIT_SET]);
	m_grid.SetItem(&item);

	item.col = 12;
	item.strText.Format(_T("%0.1f"), data->unit.addRate[UNIT_ETC]);
	m_grid.SetItem(&item);

	for(int ii=1; ii < NO_MAX_RATE-NO_EDIT_DLG; ii++)
	{
		item.col = ii;
		item.strText.Format(_T("%0.1f"), data->unit.addRate[ii]);
		m_grid.SetItem(&item);
	}

//  m_grid.SetCellType(2,0, RUNTIME_CLASS(CGridCellCheck));
//  m_grid.SetItemText(3,1, _T("1"));
//  m_grid.SetItemState(2,0, m_grid.GetItemState(2,0) & ~GVIS_READONLY);
//  m_grid.Invalidate();

}
void CCompany::SaveData()
{
	COMPANYHEADER  * data;
	int cnt = m_pList->m_arrAdd.GetSize();
	GV_ITEM item;
	CString str;
	int len,i;
	UINT val;
	double dval;
	i=0;
	for(int row=0;row<cnt;row++)
	{
		i = row*2+2;
		data = (PCOMPANYHEADER)m_pList->m_arrAdd.GetAt(row);
		str = m_grid.GetItemText(i,0);
		data->ID = _tstoi(str);

// 회사명
		str = m_grid.GetItemText(i,1);
		len = str.GetLength()+1;
		_tcscpy_s(data->name_cpm, len, str);
// 대표자명
		str = m_grid.GetItemText(i,3);
		len = str.GetLength()+1;
		_tcscpy_s(data->name_pst, len, str);
// 주소
//		str = m_grid.GetItemText(row+1,3);
//		len = str.GetLength()+1;
//		_tcscpy_s(data->address, len, str);
// 사업자번호
		CString sztemp;
		str = m_grid.GetItemText(i,5);
		sztemp = str.Left(3);
		val = _tstoi(sztemp);
		data->notax.noTax = val;
		sztemp = str.Mid(4,2);
		val = _tstoi(sztemp);
		data->notax.noTax_2 = val;

		sztemp = str.Right(5);
		val = _tstoi(sztemp);
		data->notax.noTax_5 = val;
// 전화번호
		str = m_grid.GetItemText(i,7);
		len = str.GetLength()+1;
		_tcscpy_s(data->tel_pst, len, str);

		str = m_grid.GetItemText(i,9);
		dval = _tstof(str);
		data->unit.addRate[UNIT_LNG] = dval;

		str = m_grid.GetItemText(i,10);
		dval = _tstof(str);
		data->unit.addRate[UNIT_SUPER] = dval;

		str = m_grid.GetItemText(i,11);
		dval = _tstof(str);
		data->unit.addRate[UNIT_SHORT] = dval;

		str = m_grid.GetItemText(i,12);
		dval = _tstof(str);
		data->unit.addRate[UNIT_THREAD] = dval;

		str = m_grid.GetItemText(i+1,10);
		dval = _tstof(str);
		data->unit.addRate[UNIT_TAPER] = dval;

		str = m_grid.GetItemText(i+1,11);
		dval = _tstof(str);
		data->unit.addRate[UNIT_SET] = dval;

		str = m_grid.GetItemText(i+1,12);
		dval = _tstof(str);
		data->unit.addRate[UNIT_ETC] = dval;


		i++;
		for(int ii=1; ii < NO_MAX_RATE-NO_EDIT_DLG; ii++)
		{
			str = m_grid.GetItemText(i,ii);
			len = str.GetLength()+1;
			dval = _tstof(str);
			data->unit.addRate[ii] = dval;
		}
	}
}

void CCompany::AddData()
{
	COMPANYHEADER  * data;
	m_nMaxRow = m_pList->m_arrAdd.GetSize();
	GV_ITEM item;
	CString str;
	int i;
	i=0;
	data = (PCOMPANYHEADER)m_pList->m_arrAdd.GetAt(m_nMaxRow-1);
	int norow = (m_nMaxRow * 2)+2;

	m_grid.SetRowCount(norow);

	str.Format(_T("%d"),m_nMaxRow);
	item.row = norow-2;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText = str;
	m_grid.SetItem(&item);

//	m_grid.MergeCells(item.row,0,item.row+1,0);
//	m_grid.MergeCells(item.row,1,item.row,2);
//	m_grid.MergeCells(item.row,3,item.row,4);
//	m_grid.MergeCells(item.row,5,item.row,6);
//	m_grid.MergeCells(item.row,7,item.row,8);
	COLORREF clr;

	if((m_nMaxRow & 1) == 1)
		clr = RGB(245,235,245);
	else// or - 
		clr =CLR_DEFAULT;

	for(int col = 1; col < m_nMaxCol; col++)
	{
		m_grid.SetItemBkColour(item.row, col, clr);
		m_grid.SetItemBkColour(item.row+1, col, clr);
	}

	SetData(m_nMaxRow-1);
}
//		m_grid.SetRowCount(nRow + 1);
//		AddLayerInfo(nRow, pGrp);

void CCompany::OnClickedAddCmy()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CAddCompanyDlg dlg(m_hwncount);
	dlg.SetData(m_pList);
	if(dlg.DoModal() != IDOK)
		return;
	AddData();
//	m_grid
}


void CCompany::OnClickedAddCmy2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CAddCompanyDlg dlg(m_hwncount,&m_pList->m_MyCmp);
	dlg.SetData(m_pList,false);
	if(dlg.DoModal() == IDOK)
	{
		CString str;
		str = m_pList->m_MyCmp.name_cpm;
		SetDlgItemText( IDC_ADD_CMY2, str);
		UpdateData(FALSE);
	}
}

void CCompany::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
}


void CCompany::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
//	CRect rect1;
//	CWnd* pWnd1 = GetDlgItem(IDC_ADD_CMY);
//	pWnd1->GetClientRect(&rect1);
//  pWnd1->ClientToScreen(rect1);
//	pWnd1->MoveWindow();
//	
}


void CCompany::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnClose();
}

void CCompany::OnRepelaceItem(WPARAM wParam, LPARAM lParam) 
{
	int mode;
	mode =(int) wParam;
	switch(mode)
	{
		case COMPANY_DELETE:
		{
			int * no = (int*)lParam;
			m_pList->m_arrAdd.RemoveAt(*no);
			m_nMaxRow = m_pList->m_arrAdd.GetSize();

			int norow = (m_nMaxRow * 2)+2;
			m_grid.SetRowCount(norow);
			for(int i=0;i< m_nMaxRow ;i++)
			{
				SetData(i);
			}
			m_grid.Refresh();
			::SendMessage(m_hwncount,WM_USER_STACOUNT,COMPANY_DELETE,(LPARAM)no);
		}break;
		case COMPANY_ADD:
		{
			COMPANYHEADER * pCpy;
			pCpy = (COMPANYHEADER*)lParam;
			CAddCompanyDlg dlg(m_hwncount,pCpy);
			dlg.SetData(m_pList);
			if(dlg.DoModal() == IDOK)
			{
				for(int i=0;i< m_nMaxRow ;i++)
				{
					SetData(i);
				}
			}
			m_grid.Refresh();
		}break;
	}
}
