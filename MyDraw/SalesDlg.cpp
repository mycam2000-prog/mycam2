// SalesDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "SalesDlg.h"
#include "afxdialogex.h"

#include "global_draw.h"

// CSalesDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSalesDlg, CDialogEx)

CSalesDlg::CSalesDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CSalesDlg::IDD, pParent)
{
	m_grid.RegisterWindowClass(g_hInstance);

}

CSalesDlg::~CSalesDlg()
{
}

void CSalesDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_GridControl(pDX, IDC_GRID_SALE, m_grid);
}


BEGIN_MESSAGE_MAP(CSalesDlg, CDialogEx)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CSalesDlg 메시지 처리기입니다.


BOOL CSalesDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_nCpy = 0;
	m_grid.SetEditable(FALSE);   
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
	m_nMaxCol = 15;
	try {
		m_grid.SetRowCount((m_nCpy)+1);
		m_grid.SetColumnCount(m_nMaxCol);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	DrawColumn();
	DrawRow();
  m_grid.Refresh();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSalesDlg::DrawColumn()
{
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE ;
//	item.nState = GVIS_EDITABLE;
	CString str;
	item.row = 0;
	for(int i = 1; i < m_nMaxCol-1; i++)
	{
		item.col = i+1;
		item.strText.Format(_T("%d"), i);
		m_grid.SetItem(&item);
	}
	item.col = m_nMaxCol-1;
	item.strText.Format(_T("Total"));
	m_grid.SetItem(&item);
	m_grid.SetColumnWidth(item.col,100);

	item.col = 0;
	item.strText.Format(_T("No"));
	m_grid.SetItem(&item);
	m_grid.SetColumnWidth(item.col,30);

	str.LoadString(IDS_MESSAGE_1005);
	item.col = 1;
	item.strText.Format(str);
	m_grid.SetItem(&item);
	m_grid.SetColumnWidth(item.col,30);
}

void CSalesDlg::DrawRow()
{

	m_nCpy = m_pList->GetSizeCompany();
	m_grid.SetRowCount((m_nCpy)+2);


	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE ;
//	item.nState = GVIS_EDITABLE;
	COMPANYHEADER * pCop;
	BUSINESS_TABLE * pBus;
	CString str;
	double dtot,dmon,dyea;
	double arrmon[12] ={0};
	dyea = 0;
	for(int yy=0; yy < m_nCpy; yy++)
	{
		item.row = yy+1;
		item.col = 0;
		item.strText.Format(_T("%d"), yy+1);
		m_grid.SetItem(&item);
		pCop = m_pList->GetCompanyData(yy);
		item.row = yy+1;
		item.col = 1;
		item.strText.Format(_T("%s"), pCop->name_cpm);
		m_grid.SetItem(&item);
		pBus = m_pList->GetBusinessSize(&pCop->notax);
		dtot = 0;
		for(int i = 2; i < m_nMaxCol-1; i++)
		{
			dmon = m_pList->GetRegidtTotal(pBus,i-1);
			arrmon[i-2] += dmon;
			item.row = yy+1;
			item.col = i;
			str.Format(_T("%0.1f"), dmon);
			str = ChangeNumber2Money(str);
			item.strText = str;
			m_grid.SetItem(&item);
			dtot += dmon;
		}

		item.row = yy+1;
		item.col = m_nMaxCol-1;
		str.Format(_T("%0.1f"), dtot);
		str = ChangeNumber2Money(str);
		item.strText = str;
		m_grid.SetItem(&item);
		dtot += dmon;
		dyea += dtot;
	}

	COLORREF clr;
	clr = RGB(235,245,245);
	item.crBkClr = clr;
	int i;
	for(i = 0; i < 12; i++)
	{
		item.row = m_nCpy+1;
		item.col = i+2;
		str.Format(_T("%0.1f"), arrmon[i]);
		str = ChangeNumber2Money(str);
		item.strText = str;
		m_grid.SetItem(&item);
		m_grid.SetItemBkColour(m_nCpy+1, i+2, clr);
	}
	item.row = m_nCpy+1;
	item.col = i+2;
	str.Format(_T("%0.1f"), dyea);
	str = ChangeNumber2Money(str);
	item.strText = str;
	m_grid.SetItemBkColour(m_nCpy+1, i+2, clr);
	m_grid.SetItem(&item);

	m_grid.SetItemBkColour(m_nCpy+1, 1, clr);

	clr = RGB(245,235,245);
	for(int yy=0; yy < m_nCpy; yy++)
	{
		if((yy & 1) > 0)
		{
			for(int i = 0; i < m_nMaxCol-1; i++)
			{
				m_grid.SetItemBkColour(yy+1, i+1, clr);
			}
		}
	}

	m_grid.AutoSize();
}

CString CSalesDlg::ChangeNumber2Money(CString & str)
{
	CString szTemp;
	int cnt = str.GetLength();
	szTemp = str.Left(cnt -2);
	cnt -= 2;
	if(cnt < 4)
		return szTemp;
	for(;;)
	{
		cnt -= 3;
		szTemp.Insert(cnt,',');
		if(cnt <= 3) break;
	}
	return szTemp;
}

void CSalesDlg::ReCalcu()
{
	DrawColumn();
	DrawRow();
}


void CSalesDlg::OnPaint()
{
	ReCalcu();
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
}
