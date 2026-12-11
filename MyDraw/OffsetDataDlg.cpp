// OffsetDataDlg.cpp : implementation file
//

#include "stdafx.h"
#include "OffsetDataDlg.h"
#include "global_draw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COffsetDataDlg dialog


COffsetDataDlg::COffsetDataDlg(double * pd,BOOL bView,CWnd* pParent /*=NULL*/)
	: CDialog(COffsetDataDlg::IDD, pParent), m_poffdata(pd), m_bView(bView)
{
	//{{AFX_DATA_INIT(COffsetDataDlg)
	m_bSave = FALSE;
	m_grid.RegisterWindowClass(g_hInstance);
	//}}AFX_DATA_INIT
}


void COffsetDataDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COffsetDataDlg)
	DDX_Check(pDX, IDC_OFFSET_VIEW, m_bView);
	DDX_Check(pDX, IDC_OFFSET_SAVE, m_bSave);
	//}}AFX_DATA_MAP
	DDX_GridControl(pDX, IDC_OFFSET_GRID, m_grid);
}


BEGIN_MESSAGE_MAP(COffsetDataDlg, CDialog)
	//{{AFX_MSG_MAP(COffsetDataDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COffsetDataDlg message handlers

void COffsetDataDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData();
	SaveData();	
	if(m_bSave == TRUE)
		g_WriteOffsetData();

	CDialog::OnOK();
}

BOOL COffsetDataDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	CWinApp *pApp = AfxGetApp();
	m_grid.SetEditable(TRUE);
	m_grid.SetListMode(FALSE);
	m_grid.EnableDragAndDrop(FALSE);
//	m_grid.SetTextBkColor(RGB(255,0,0));
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	try {
		m_grid.SetRowCount(OFF_MAX_ROW+1);
		m_grid.SetColumnCount(OFF_MAX_COLUMN * 2);
		m_grid.SetFixedRowCount(1);
//		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

/*
	BYTE * b;
	unsigned int  jj;
	pApp->GetProfileBinary("INITIAL", "OUTANG_MAX",&b,&jj);
*/

//	m_grid.RedrawCell();

	SetColumnTitle();
	SetRowTitle();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
void COffsetDataDlg::CreateRow(int n)
{
	GV_ITEM item;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	for(int i = 0; i < n; i++)
	{
	//	SetColumn(i);
	}
//	m_grid.AutoSize();
}

void COffsetDataDlg::SaveData()
{
	CString str;
	int quotient, remainder;
	int row,col;
	for(int i = 0; i < NO_OFFSET_ARR; i++)
	{
		quotient = (int)(i / OFF_MAX_ROW);
		if(quotient == 0)
			remainder = i;
		else
			remainder =i % OFF_MAX_ROW;

		row = remainder+1;
		col = (quotient*2)+1;
		str = m_grid.GetItemText(row,col);
		m_poffdata[i] = _wtof(str);
	}
}

void COffsetDataDlg::SetColumn(int nCol)
{
	GV_ITEM item;
	item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

	CString sno;

	int nPos = 0;
	for(int j=0; j <= OFF_MAX_ROW; j++)
	{
		item.mask = GVIF_TEXT | GVIF_FORMAT | GVIS_READONLY;
		sno.Format(_T("%d"),j + (nCol * OFF_MAX_ROW));
		item.row = j+1;
		item.col = nCol * 2;
//		item.mask = GVIS_READONLY;
//		item.crFgClr = RGB(0xFF, 0, 0);
		item.strText.Format(sno);
		m_grid.SetItem(&item);

		item.mask = GVIF_TEXT | GVIF_FORMAT;
		sno.Format(_T("%0.3f"),m_poffdata[j + (nCol * OFF_MAX_ROW)]);
		item.row = j+1;
		item.col = nCol * 2 + 1;
		item.strText.Format(sno);
//		item.mask = 0;
		m_grid.SetItem(&item);
/*
		item.row = j;
		item.col = 1;
		nPos = strinit.Find(',');
		str = strinit.Left(nPos);
		item.strText.Format(str);
		m_grid.SetItem(&item);
		strinit.Delete(0,nPos+1);
*/
	}
}


void COffsetDataDlg::SetColumnTitle()
{
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	int no = 0;
	for(int i = 0; i < OFF_MAX_COLUMN * 2; i++)
	{
		item.row = 0;
		item.col = i;
		item.strText.Format(_T("No"));
		m_grid.SetColumnWidth(item.col,35);
		m_grid.SetItem(&item);
		SetColumn(no++);

		item.row = 0;
		item.col = ++i;
		item.strText.Format(_T("Data"));
		m_grid.SetColumnWidth(item.col,50);
		m_grid.SetItem(&item);
	}
}

void COffsetDataDlg::SetRowTitle()
{
/*
	CString sTitle;

	GV_ITEM item;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	for(int i = 1; i <= 2; i++)
	{
		item.strText.Format("M-%d",i);
		m_grid.SetRowHeight(i+1,24);
		item.col = 0;
		item.row = i;
		m_grid.SetItem(&item);
	}
*/
}
