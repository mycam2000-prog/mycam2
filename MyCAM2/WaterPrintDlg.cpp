// WaterPrintDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "WaterPrintDlg.h"
#include "afxdialogex.h"
#include "../mydraw/global_draw.h"
#include "LangApply.h"


// CWaterPrintDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CWaterPrintDlg, CDialogEx)

CWaterPrintDlg::CWaterPrintDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CWaterPrintDlg::IDD, pParent)
{
//	m_grid.RegisterWindowClass(g_hInstanceEmt);
//	m_gridArrange.RegisterWindowClass(g_hInstanceEmt);
}

CWaterPrintDlg::~CWaterPrintDlg()
{
}

void CWaterPrintDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMAGE_WATER, m_Picture);
	DDX_Control(pDX, IDC_PRINT_LIST, m_wndComboPrinters);
//////// grid
	DDX_GridControl(pDX, IDC_GRID_GROUP, m_grid);
	DDX_GridControl(pDX, IDC_GRID_ARRANGE, m_gridArrange);
}


BEGIN_MESSAGE_MAP(CWaterPrintDlg, CDialogEx)
	//{{AFX_MSG_MAP(CMyPrintSetDlg)
	ON_CBN_SELCHANGE(IDC_PRINT_LIST, &CWaterPrintDlg::OnSelchangePrintList)
	ON_BN_CLICKED(IDOK, &CWaterPrintDlg::OnBnClickedOk)
	ON_MESSAGE(WM_APP_CELL_ID_ARR, OnCell_ID_ARR)
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CWaterPrintDlg 메시지 처리기입니다.
void CWaterPrintDlg::OnSelchangePrintList()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nSel = m_wndComboPrinters.GetCurSel();
	CString strSelect = _T("");
	m_wndComboPrinters.GetLBText(nSel, m_strPrinterName);
	UpdateData();
}



BOOL CWaterPrintDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_gridArrange.SetLinkArray(m_pLink);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);

	m_gridArrange.SetLinkArray(m_pLink);
	m_gridArrange.SetEditable(FALSE);
	m_gridArrange.SetListMode(FALSE);
	m_gridArrange.EnableDragAndDrop(TRUE);
	m_gridArrange.SetFont(&font);
//	m_grid.SetTextBkColor(G_arrRGB[15]);
	m_gridArrange.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_gridArrange.SetSingleRowSelection(FALSE);
	m_pSelProperty = m_gridArrange.SetGrid();

	m_grid.SetLinkProperty(m_pSelProperty);
	if(m_pSelProperty)
		m_pSelProperty->SearchLinkListCount();
	m_grid.SetEditable(FALSE);
	m_grid.SetListMode(FALSE);
	m_grid.EnableDragAndDrop(TRUE);
	m_grid.SetFont(&font);
//	m_grid.SetTextBkColor(G_arrRGB[15]);
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	m_selGrp = m_pLink->GetSize_CL_Group();
 	m_grid.LoadNameGroup();

	DisplayPrinter();
	ApplyCommonButtons(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CWaterPrintDlg::DisplayPrinter()
{
	BOOL bSuccess;
	DWORD cbRequired, cbBuffer, nEntries;
	PRINTER_INFO_1 *lpBuffer = NULL;

	m_wndComboPrinters.ResetContent();

	EnumPrinters(PRINTER_ENUM_CONNECTIONS | PRINTER_ENUM_LOCAL, NULL, 1, (unsigned char *)lpBuffer, 0, &cbRequired, &nEntries);
	cbBuffer = cbRequired;

	lpBuffer = (PRINTER_INFO_1 *)malloc(cbBuffer);

	bSuccess = EnumPrinters(PRINTER_ENUM_CONNECTIONS | PRINTER_ENUM_LOCAL, NULL, 1, (unsigned char *)lpBuffer, cbRequired, &cbRequired, &nEntries);

	if(bSuccess == FALSE)
	{
		free(lpBuffer);
		return;
	}

	for(unsigned int i = 0; i < nEntries; i++)
	{
		m_wndComboPrinters.AddString(lpBuffer[i].pName);
	}

	free(lpBuffer);	

	GetDefault(m_strPrinterName);

	if(m_strPrinterName.IsEmpty())
		m_wndComboPrinters.SetCurSel(0);
	else
	{
			CWinApp *pApp = AfxGetApp();
		int nFind = pApp->GetProfileInt(_T("PRINT"), _T("NO_NAME_LIST"), -1);
		if(nFind == -1)
			nFind = m_wndComboPrinters.FindString(-1, m_strPrinterName);
			m_wndComboPrinters.SetCurSel(nFind);
	}
}


BOOL CWaterPrintDlg::GetDefault(CString& strDefault)
{
	BOOL bSuccess;
	DWORD cbRequired = MAX_PATH;
	TCHAR szBuffer[MAX_PATH];

	bSuccess = GetDefaultPrinter(szBuffer, &cbRequired);
	if(bSuccess == FALSE)
	{
		return FALSE;
	}

	strDefault = szBuffer;
	return TRUE;
}

void CWaterPrintDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	m_grid.Print();
	if(m_pSelProperty)
		m_pSelProperty->RemoveArrAccount();
	CDialogEx::OnOK();
}
void CWaterPrintDlg::DrawImageProperty(CDrawLinkProperty * pList)
{
	VIEW view;
	CRect rect;
	m_Picture.GetClientRect(rect);

	memset(&view,0,sizeof(VIEW));
//	memcpy(&view,m_pView,sizeof(VIEW));
	view.WindowRight = rect.right;
	view.WindowBottom = rect.bottom;
	view.WindowCen_X = (int)(view.WindowRight / 2);
	view.WindowCen_Y = (int)(view.WindowBottom / 2);
	g_DefCenterPt(&view,pList->GetHead()->m_Rect.left,
											pList->GetHead()->m_Rect.bottom,
											pList->GetHead()->m_Rect.right,
											pList->GetHead()->m_Rect.top);
//	pList->ZoomExtend(&view,CDPoint(rect.left,rect.top),CDPoint(rect.right,rect.bottom));

	CDC * pDC = m_Picture.GetDC();
//	HDC hdc = pDC->GetSafeHdc();

	CDC MemDC;
	CBitmap * pOldBitmap;
	CBitmap bmp;

	MemDC.CreateCompatibleDC(pDC);
	bmp.CreateCompatibleBitmap(pDC,rect.Width(), rect.Height());
	pOldBitmap = (CBitmap*)MemDC.SelectObject(&bmp);
	MemDC.PatBlt(0, 0, rect.Width(), rect.Height(), BLACKNESS);
	HDC hdc = MemDC.GetSafeHdc();

	int size = pList->GetSize();
	pList->WriteBitmap(&view,pDC,hdc,0);

	pDC->BitBlt(0,0,rect.Width(), rect.Height(),&MemDC,0,0,SRCCOPY);

	MemDC.SelectObject(pOldBitmap);
	MemDC.DeleteDC();
	m_Picture.ReleaseDC(pDC);

}

LRESULT CWaterPrintDlg::OnCell_ID_ARR(WPARAM wParam, LPARAM lParam)
{
	double ratio = 4;
	m_selArg = (int)lParam;
	CString name = *(CString*)wParam;
	m_pSelProperty = m_pLink->GetArrangeLinkProperty(m_selArg-1);
	DrawImageProperty(m_pSelProperty);
	m_pLink->SetCurrentArrange_Link(m_pSelProperty);
	if(m_pSelProperty)
		m_pSelProperty->SearchLinkListCount();
	m_grid.SetLinkProperty(m_pSelProperty);
	m_grid.LoadNameGroup();
	return FALSE;
}

void CWaterPrintDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	CDialog::OnCancel();
}



void CWaterPrintDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnClose();
}
