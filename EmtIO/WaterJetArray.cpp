// WaterJetArray.cpp : implementation file.
//

#include "stdafx.h"
#include "WaterJetArray.h"
#include "afxdialogex.h"
#include "LangApply.h"
#include "../mydraw/cl_Group.h"
#include "global.h"


// CWaterJetArray dialog.

IMPLEMENT_DYNAMIC(CWaterJetArray, CDialogEx)

CWaterJetArray::CWaterJetArray(CPtrList * pList,CPtrList * pListDraw,CWnd* pParent /*=NULL*/)
	: CDialogEx(CWaterJetArray::IDD, pParent),m_pList(pList),m_pListDraw(pListDraw)
{
	m_Size_x = 3000.;
	m_Size_y = 2000.0;
	m_Addmargin_x = m_Addmargin_y = 7;
	m_noArr_x = m_noArr_y = 0;
	m_margin_right = m_margin_upper = m_margin_left = m_margin_bottom = 0.0;
}

CWaterJetArray::~CWaterJetArray()
{
}

void CWaterJetArray::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_WT_SIZE_0, m_Size_x);
	DDX_Text(pDX, IDC_WT_SIZE_1, m_Size_y);
	DDX_Text(pDX, IDC_WT_SIZE_2, m_Addmargin_x);
	DDX_Text(pDX, IDC_WT_SIZE_3, m_Addmargin_y);
	DDX_Text(pDX, IDC_WT_SIZE_4, m_noArr_x);
	DDX_Text(pDX, IDC_WT_SIZE_5, m_noArr_y);
	DDX_Text(pDX, IDC_WT_SIZE_6, m_margin_right);
	DDX_Text(pDX, IDC_WT_SIZE_7, m_margin_upper);
	DDX_Text(pDX, IDC_WT_SIZE_8, m_margin_left);
	DDX_Text(pDX, IDC_WT_SIZE_9, m_margin_bottom);
	DDX_Text(pDX, IDC_WT_SIZE_10, m_Block_x);
	DDX_Text(pDX, IDC_WT_SIZE_11, m_Block_y);
}


BEGIN_MESSAGE_MAP(CWaterJetArray, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RECAL, &CWaterJetArray::OnClickedRecal)
	ON_BN_CLICKED(IDC_CAL_MARGIN, &CWaterJetArray::OnClickedCalMargin)
END_MESSAGE_MAP()


// CWaterJetArray message handlers.


HBRUSH CWaterJetArray::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{

	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	// TODO:  specify DC attributes here.
//	CEdit * pReadOnlyEdit = (CEdit*)GetDlgItem(IDC_WT_SIZE_6);
//	HWND hWndReadOnly = pReadOnlyEdit->GetSafeHwnd();
/*	if(nCtlColor == CTLCOLOR_STATIC && pWnd->GetDlgCtrlID() == IDC_WT_SIZE_6)
	{
		pDC->SetBkColor(RGB(0,0,0));
		pDC->SetTextColor(RGB(255,0,0));
		hbr =  (HBRUSH)m_brush;
	}
*/
		switch(nCtlColor)
    {
				case CTLCOLOR_STATIC:
        {
           if(pWnd->GetDlgCtrlID() == IDC_WT_SIZE_6)
					 {
						 if(m_margin_right < 0)
						 {
								pDC->SetTextColor(RGB(255, 0, 0));
								hbr =  (HBRUSH)m_brush;
						 }
					 }
           else if(pWnd->GetDlgCtrlID() == IDC_WT_SIZE_7)
					 {
						 if(m_margin_upper < 0)
						 {
								pDC->SetTextColor(RGB(255, 0, 0));
								hbr =  (HBRUSH)m_brush;
						 }
					 }
           else if(pWnd->GetDlgCtrlID() == IDC_WT_SIZE_8)
					 {
						 if(m_margin_left < 0)
						 {
								pDC->SetTextColor(RGB(255, 0, 0));
								hbr =  (HBRUSH)m_brush;
						 }
					 }
           else if(pWnd->GetDlgCtrlID() == IDC_WT_SIZE_9)
					 {
						 if(m_margin_bottom < 0)
						 {
								pDC->SetTextColor(RGB(255, 0, 0));
								hbr =  (HBRUSH)m_brush;
						 }
					 }
        }break;
    }

	// TODO:  return a different brush if the default is not desired.
	return hbr;
}


BOOL CWaterJetArray::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	m_brush.CreateSolidBrush(RGB(255, 255, 255));
	CString str;
	str = ::AfxGetApp()->GetProfileString(_T("WATERJET"), _T("SIZE_X"), _T("3000"));
	m_Size_x = _wtof(str);
	m_Size_x = ROUNDING(m_Size_x,2);
	str = ::AfxGetApp()->GetProfileString(_T("WATERJET"), _T("SIZE_Y"), _T("2000"));
	m_Size_y = _wtof(str);
	m_Size_y = ROUNDING(m_Size_y,2);
	str = ::AfxGetApp()->GetProfileString(_T("WATERJET"), _T("SIZE_X_MAGIN"), _T("5"));
	m_Addmargin_x = _wtof(str);
	m_Addmargin_x = ROUNDING(m_Addmargin_x,2);
	str = ::AfxGetApp()->GetProfileString(_T("WATERJET"), _T("SIZE_Y_MAGIN"), _T("5"));
	m_Addmargin_y = _wtof(str);
	m_Addmargin_y = ROUNDING(m_Addmargin_y,2);

	CalRect();
	CalCount();
	CalMargin();
	UpdateData(FALSE);

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}



void CWaterJetArray::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class.
	CString str;
	str.Format(_T("%0.2f"),m_Size_x);
	::AfxGetApp()->WriteProfileString(_T("WATERJET"), _T("SIZE_X"), str);
	str.Format(_T("%0.2f"),m_Size_y);
	::AfxGetApp()->WriteProfileString(_T("WATERJET"), _T("SIZE_Y"), str);
	str.Format(_T("%0.2f"),m_Addmargin_x);
	::AfxGetApp()->WriteProfileString(_T("WATERJET"), _T("SIZE_X_MAGIN"), str);
	str.Format(_T("%0.2f"),m_Addmargin_y);
	::AfxGetApp()->WriteProfileString(_T("WATERJET"), _T("SIZE_Y_MAGIN"), str);
	UpdateData(TRUE);
	CDialogEx::OnOK();
}

void CWaterJetArray::CalCount()
{
	m_width = fabs(m_rect.right - m_rect.left) + m_Addmargin_x;
	m_height = fabs(m_rect.top - m_rect.bottom + m_Addmargin_y);
	m_noArr_x = (int)((m_Size_x - m_rect.left) / (m_width));
	m_noArr_y = (int)((m_Size_y - m_rect.bottom) / (m_height));
}

void CWaterJetArray::CalRect()
{
	CCl_Group * pGrp;
	int size = m_pList->GetSize();
	POSITION pos;
	pos = m_pList->GetHeadPosition();
	m_rect.bottom = m_rect.left = DBL_MAX;
	m_rect.right = m_rect.top = -DBL_MAX;
	while (pos != NULL)
	{
		pGrp = (CCl_Group*)m_pList->GetNext(pos);
		m_rect.left = __min(m_rect.left, pGrp->GetRect()->left);
		m_rect.bottom = __min(m_rect.bottom, pGrp->GetRect()->bottom);
		m_rect.right = __max(m_rect.right, pGrp->GetRect()->right);
		m_rect.top = __max(m_rect.top, pGrp->GetRect()->top);
	}
	CDraw * pDraw;
	pos = m_pListDraw->GetHeadPosition();
	while (pos != NULL)
	{
		pDraw = (CDraw*)m_pListDraw->GetNext(pos);
		m_rect.left = __min(m_rect.left, pDraw->GetRect()->left);
		m_rect.bottom = __min(m_rect.bottom, pDraw->GetRect()->bottom);
		m_rect.right = __max(m_rect.right, pDraw->GetRect()->right);
		m_rect.top = __max(m_rect.top, pDraw->GetRect()->top);
	}
	m_Block_x = m_rect.right - m_rect.left;
	m_Block_y = m_rect.top - m_rect.bottom;
}

void CWaterJetArray::CalMargin()
{
	m_width = fabs(m_rect.right - m_rect.left) + m_Addmargin_x;
	m_height = fabs(m_rect.top - m_rect.bottom + m_Addmargin_y);

	m_margin_left = fabs(m_rect.left),3;
	m_margin_bottom = fabs(m_rect.bottom);
	m_margin_right = m_Size_x - (m_margin_left + (m_width * m_noArr_x) - m_Addmargin_x);
	m_margin_upper = m_Size_y - (m_margin_bottom + (m_height * m_noArr_y) - m_Addmargin_y);

	m_margin_left = ROUNDING(m_margin_left,3);
	m_margin_bottom = ROUNDING(m_margin_bottom,3);
	m_margin_right = ROUNDING(m_margin_right,3);
	m_margin_upper = ROUNDING(m_margin_upper,3);
}

void CWaterJetArray::OnClickedRecal()
{
	// TODO: Add your control notification handler code here.
	UpdateData(TRUE);
	CalCount();
	CalMargin();
	UpdateData(FALSE);
}


void CWaterJetArray::OnClickedCalMargin()
{
	// TODO: Add your control notification handler code here.
	UpdateData(TRUE);
	CalMargin();
	UpdateData(FALSE);
}
