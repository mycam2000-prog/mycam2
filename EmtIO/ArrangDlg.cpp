// ArrangDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ArrangDlg.h"
#include "afxdialogex.h"
#include "global.h"
#include "createdraw.h"
#include "../mydraw/polyline.h"


//class CDrawLinkArray;

// CArrangDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CArrangDlg, CDialogEx)

CArrangDlg::CArrangDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CArrangDlg::IDD, pParent)
{

	m_grid.RegisterWindowClass(g_hInstanceEmt);
	m_gridArrange.RegisterWindowClass(g_hInstanceEmt);
	m_name = _T("T1");
	m_x = g_Get_Water_Matirial_X();
	m_y = g_Get_Water_Matirial_Y();
	m_dmargin = g_Get_Water_Margin();
}
CArrangDlg::CArrangDlg(CDrawLinkArray * pLink,CWnd* pParent /*=NULL*/)
	: CDialogEx(CArrangDlg::IDD, pParent),m_pLink(pLink)
{
	m_grid.RegisterWindowClass(g_hInstanceEmt);
	m_gridArrange.RegisterWindowClass(g_hInstanceEmt);
	m_name = _T("T1");
	m_x = g_Get_Water_Matirial_X();
	m_y = g_Get_Water_Matirial_Y();
	m_dmargin = g_Get_Water_Margin();
}


CArrangDlg::~CArrangDlg()
{
}

void CArrangDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMAGE_WATER, m_Picture);
	DDX_Control(pDX, IDC_IMAGE_PRODUCT, m_PictureProduct);

	DDX_GridControl(pDX, IDC_GRID_GROUP, m_grid);
	DDX_GridControl(pDX, IDC_GRID_ARRANGE, m_gridArrange);
	DDX_Text(pDX, IDC_MAT_NAME, m_name);
	DDX_Text(pDX, IDC_MAT_X, m_x);
	DDX_Text(pDX, IDC_MAT_Y, m_y);
	DDX_Text(pDX, IDC_MAT_MARGIN, m_dmargin);
}


BEGIN_MESSAGE_MAP(CArrangDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CArrangDlg::OnBnClickedOk)
	ON_MESSAGE(WM_APP_CELL_ID, OnCell_ID)
	ON_MESSAGE(WM_APP_CELL_ID_ARR, OnCell_ID_ARR)
	ON_BN_CLICKED(IDC_BUTTON1, &CArrangDlg::OnBnClickedAddArrange)
END_MESSAGE_MAP()


// CArrangDlg 메시지 처리기입니다.


void CArrangDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	m_grid.Print();
	if(m_selArg == 0)
		OnBnClickedAddArrange();
	CDialogEx::OnOK();
}

void CArrangDlg::SetDrawLinkArray(CDrawLinkArray * pArr)
{
	m_pLink = pArr;
}


BOOL CArrangDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_grid.Init();
	m_selGrp = m_pLink->GetSize_CL_Group();
 	m_grid.LoadNameGroup(m_selGrp+1,m_pLink);

	m_grid.SetLinkArray(m_pLink);

	m_gridArrange.Init();
	m_gridArrange.SetLinkArray(m_pLink);
	m_selArg = m_pLink->GetSize_CL_Arrange();
	if(m_selArg > 0)
	{
		m_gridArrange.LoadNameGroup(m_selArg+1,m_pLink);
		m_name = m_pLink->GetNameArrange(m_selArg-1);
		m_name = IncreaseFileName(m_name);
	}
	m_selGrp = 0;
	m_pLinkGroup = NULL;
	m_pLinkArrange = NULL;
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
LRESULT CArrangDlg::OnCell_ID(WPARAM wParam, LPARAM lParam)
{
	m_selGrp = (int)lParam;
	m_selGrp &= 0xffff;
	CString name = *(CString*)wParam;
	m_pLinkGroup = m_pLink->GetAtProductCL(m_selGrp-1);
	m_pLinkGroup->SetNameLink(name);
	DrawImage(m_pLinkGroup);

	return FALSE;
}

LRESULT CArrangDlg::OnCell_ID_ARR(WPARAM wParam, LPARAM lParam)
{
	double ratio = 4;
	m_selArg = (int)lParam;
	CString name = *(CString*)wParam;
	m_pLinkArrange = m_pLink->GetArrangeLinkProperty(m_selArg-1);
	m_pLinkArrange->GetHeadCL()->SetNameLink(name);
	DrawImageProperty(m_pLinkArrange);
	return FALSE;
}

void CArrangDlg::DrawImage(CClLinkList * pList)
{
	VIEW view;
	memset(&view,0,sizeof(VIEW));
	CRect rect;
	m_PictureProduct.GetClientRect(rect);

//	memcpy(&view,m_pView,sizeof(VIEW));
	view.WindowRight = rect.right;
	view.WindowBottom = rect.bottom;
	view.WindowCen_X = (int)(view.WindowRight / 2);
	view.WindowCen_Y = (int)(view.WindowBottom / 2);
	g_DefCenterPt(&view,pList->m_Rect.left,pList->m_Rect.bottom,pList->m_Rect.right,pList->m_Rect.top);
//	pList->ZoomExtend(&view,CDPoint(rect.left,rect.top),CDPoint(rect.right,rect.bottom));

	CDC * pDC = m_PictureProduct.GetDC();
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
	pList->WriteBitmap(&view,&MemDC,hdc,0);

	pDC->BitBlt(0,0,rect.Width(), rect.Height(),&MemDC,0,0,SRCCOPY);

	MemDC.SelectObject(pOldBitmap);
	MemDC.DeleteDC();
	m_PictureProduct.ReleaseDC(pDC);

}

void CArrangDlg::DrawImageProperty(CDrawLinkProperty * pList)
{
	VIEW view;
	memset(&view,0,sizeof(VIEW));
	CRect rect;
	m_Picture.GetClientRect(rect);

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

void CArrangDlg::OnBnClickedAddArrange()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	double x,y;
	x = m_x;
	y = m_y;
	m_pLink->SaveLaserArrange(m_x,m_y,m_dmargin,m_name);
	m_selArg++;
	m_gridArrange.LoadNameGroup(m_selArg+1,m_pLink);
	m_name = IncreaseFileName(m_name);
	UpdateData(FALSE);
}

CString CArrangDlg::IncreaseFileName(CString strFile)
{
	CString str;
	int count;
	count = strFile.ReverseFind('.');
	if(count >= 0)
		strFile = strFile.Left(count);
	count = strFile.GetLength();
	if(count == 0)
	{
		str = '1';
		return str;
	}
	int i;
	for(i=count-1; i >= 0; i--)
	{ 
		wchar_t temp = strFile.GetAt(i); 
		
		// 입력된 키가 0 ~ 9 사이인가를 체크. 
		if(temp >= '0' && temp <= '9') continue; 
        else break; 
	}

	CString sz1,sz2;
	sz1 = strFile.Left(i+1);
	sz2 = strFile.Mid(i+1);
	if(sz2.IsEmpty())
	{
		str = sz1 + '1';
	}
	else
	{
		int no;
		no = _ttoi(sz2);
		no++;
		if(no > 10000)
			no = 0;
		str.Format(_T("%s%d"),sz1,no);
	}
	return str;
}

