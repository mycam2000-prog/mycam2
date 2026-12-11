// PrintColorDlg.cpp : 인쇄 색상 지정 다이얼로그
//
#include "stdafx.h"
#include "resource.h"
#include "..\interface\vc\colors.h"      // MAX_COLOR
#include "PrintColorDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define SWATCH_W    46      // 색 견본 가로
#define ROW_H       22      // 한 줄 높이

/////////////////////////////////////////////////////////////////////////////
// COLORREF -> AutoCAD 색 인덱스
int ColorRefToDefaultIndex(COLORREF cr)
{
	int i;
	for(i = 0; i < 256; i++)
	{
		if(GetDefaultColour(i) == cr) return i;
	}

	return -1;      // 팔레트에 없는 색 (자동 보정으로 만들어진 색 등)
}

/////////////////////////////////////////////////////////////////////////////
// 색 번호 -> 이름
//
// CadColor 는 10 번부터 10 개 단위로 색 계열이 바뀐다.
// (10 빨강, 20 주홍, 30 주황 ... 240 진분홍)
// 같은 계열 안에서는 밝기만 다르므로 계열 이름 + 번호로 충분히 구분된다.
static LPCTSTR ColorIndexName(int n)
{
	static LPCTSTR s_family[24] =
	{
		_T("빨강"),   _T("주홍"),   _T("주황"),   _T("귤색"),     //  10  20  30  40
		_T("노랑"),   _T("연두"),   _T("연두"),   _T("풀색"),     //  50  60  70  80
		_T("초록"),   _T("초록"),   _T("민트"),   _T("민트"),     //  90 100 110 120
		_T("청록"),   _T("하늘"),   _T("하늘"),   _T("남색"),     // 130 140 150 160
		_T("파랑"),   _T("보라"),   _T("보라"),   _T("자주"),     // 170 180 190 200
		_T("자홍"),   _T("분홍"),   _T("분홍"),   _T("진분홍"),   // 210 220 230 240
	};

	if(n < 0 || n >= MAX_COLOR) return _T("?");

	// 0 ~ 9 : 기본색
	switch(n)
	{
	case 0:  return _T("흰색");
	case 1:  return _T("빨강");
	case 2:  return _T("노랑");
	case 3:  return _T("초록");
	case 4:  return _T("청록");
	case 5:  return _T("파랑");
	case 6:  return _T("자홍");
	case 7:  return _T("흰색");
	case 8:  return _T("회색");
	case 9:  return _T("연회색");
	}

	// 250 ~ 255 : 무채색 계열
	if(n >= 250)
	{
		if(n == 250) return _T("검정");     // 51,51,51  - 팔레트에서 가장 어두움
		if(n == 255) return _T("흰색");
		return _T("회색");
	}

	return s_family[(n - 10) / 10];
}

// 색 하나를 "이름(번호)" 형태로. 팔레트에 없는 색이면 "R,G,B".
static CString ColorLabel(COLORREF cr)
{
	CString str;
	int n = ColorRefToDefaultIndex(cr);

	if(n >= 0) str.Format(_T("%s(%d)"), ColorIndexName(n), n);
	else       str.Format(_T("%d,%d,%d"),
	                      GetRValue(cr), GetGValue(cr), GetBValue(cr));

	return str;
}

/////////////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC(CPrintColorDlg, CDialog)

CPrintColorDlg::CPrintColorDlg(CWnd* pParent)
	: CDialog(CPrintColorDlg::IDD, pParent)
{
	m_bMono         = FALSE;
	m_nLuma         = PRINT_LUMA_DEFAULT;
	m_bInPickerSync = FALSE;
}

CPrintColorDlg::~CPrintColorDlg()
{
}

void CPrintColorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_PRINTCOLOR, m_wndList);
	DDX_Control(pDX, IDC_SCREEN_PICKER,   m_wndScreenPicker);
	DDX_Control(pDX, IDC_COLOR_PICKER,    m_wndPicker);
	DDX_Check(pDX, IDC_CHK_MONO, m_bMono);
	DDX_Text(pDX, IDC_EDIT_LUMA, m_nLuma);
	DDV_MinMaxInt(pDX, m_nLuma, PRINT_LUMA_MIN, PRINT_LUMA_MAX);
}

BEGIN_MESSAGE_MAP(CPrintColorDlg, CDialog)
	ON_WM_DRAWITEM()
	ON_WM_MEASUREITEM()
	ON_LBN_SELCHANGE(IDC_LIST_PRINTCOLOR, &CPrintColorDlg::OnLbnSelchangeList)
	ON_LBN_DBLCLK(IDC_LIST_PRINTCOLOR,    &CPrintColorDlg::OnLbnDblclkList)
	ON_BN_CLICKED(IDC_BTN_AUTO,           &CPrintColorDlg::OnBnClickedAuto)
	ON_BN_CLICKED(IDC_BTN_DEFAULT,        &CPrintColorDlg::OnBnClickedDefault)
	ON_BN_CLICKED(IDC_CHK_MONO,           &CPrintColorDlg::OnBnClickedMono)
	ON_EN_CHANGE(IDC_EDIT_LUMA,           &CPrintColorDlg::OnEnChangeLuma)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
BOOL CPrintColorDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CPrintColorTable& tbl = CPrintColorTable::Get();
	tbl.Load();

	// 열었을 때의 상태를 통째로 백업. 취소하면 이대로 되돌린다.
	m_backup = tbl.GetData();

	m_bMono = tbl.IsMono();
	m_nLuma = tbl.GetLumaLimit();

	UpdateData(FALSE);
	FillList();
	SyncPickerToSelection();
	UpdateEnableState();

	return TRUE;
}

void CPrintColorDlg::FillList()
{
	CPrintColorTable& tbl = CPrintColorTable::Get();

	int nSel = m_wndList.GetCurSel();

	m_wndList.ResetContent();

	int i;
	for(i = 0; i < tbl.GetCount(); i++)
	{
		int n = m_wndList.AddString(tbl.GetName(i));
		if(n >= 0) m_wndList.SetItemData(n, (DWORD_PTR)i);
	}

	if(nSel >= 0 && nSel < m_wndList.GetCount()) m_wndList.SetCurSel(nSel);
	else                                         m_wndList.SetCurSel(0);
}

int CPrintColorDlg::GetSelectedIndex()
{
	int nSel = m_wndList.GetCurSel();
	if(nSel < 0) return -1;

	return (int)m_wndList.GetItemData(nSel);
}

void CPrintColorDlg::UpdateEnableState()
{
	// 흑백 인쇄면 개별 색 지정은 의미가 없으므로 잠근다
	BOOL bEnable = !m_bMono;

	GetDlgItem(IDC_LIST_PRINTCOLOR)->EnableWindow(bEnable);
	GetDlgItem(IDC_SCREEN_PICKER)->EnableWindow(bEnable);
	GetDlgItem(IDC_COLOR_PICKER)->EnableWindow(bEnable);
	GetDlgItem(IDC_BTN_AUTO)->EnableWindow(bEnable);
	GetDlgItem(IDC_EDIT_LUMA)->EnableWindow(bEnable);
}

/////////////////////////////////////////////////////////////////////////////
// 리스트에서 고른 항목의 현재 색으로 두 피커 위치를 맞춘다.
void CPrintColorDlg::SyncPickerToSelection()
{
	int nIdx = GetSelectedIndex();
	if(nIdx < 0) return;

	CPrintColorTable& tbl = CPrintColorTable::Get();

	int nScr = ColorRefToDefaultIndex(tbl.GetScreenColor(nIdx));
	int nPrt = ColorRefToDefaultIndex(tbl.GetPrintColorAt(nIdx));

	if(nScr < 0) nScr = 0;      // 팔레트에 없는 색이면 0 번으로
	if(nPrt < 0) nPrt = 0;

	// SetColour 가 알림을 유발하더라도 되먹임되지 않도록 막는다
	m_bInPickerSync = TRUE;
	m_wndScreenPicker.SetColour(nScr);
	m_wndPicker.SetColour(nPrt);
	m_bInPickerSync = FALSE;
}

// 화면색 피커에서 고른 색을 테이블에 반영한다.
void CPrintColorDlg::ApplyScreenPicker()
{
	if(m_bInPickerSync) return;

	int nIdx = GetSelectedIndex();
	if(nIdx < 0) return;

	int nColour = m_wndScreenPicker.GetColour();
	if(nColour < 0 || nColour > 255) return;

	CPrintColorTable::Get().SetScreenColor(nIdx, GetDefaultColour(nColour));
	m_wndList.Invalidate();
}

// 인쇄색 피커에서 고른 색을 테이블에 반영한다.
void CPrintColorDlg::ApplyPrintPicker()
{
	if(m_bInPickerSync) return;

	int nIdx = GetSelectedIndex();
	if(nIdx < 0) return;

	int nColour = m_wndPicker.GetColour();
	if(nColour < 0 || nColour > 255) return;

	CPrintColorTable::Get().SetUserColor(nIdx, GetDefaultColour(nColour));
	m_wndList.Invalidate();
}

/////////////////////////////////////////////////////////////////////////////
// CGenericPicker::NotifyParent() 가 보내는 WM_COMMAND 를 받는다.
// 알림 코드(SELCHANGE / SELENDOK / SELENDCANCEL)가 헤더에 없으므로
// 이 컨트롤에서 온 알림이면 종류를 가리지 않고 현재 선택을 반영한다.
// 취소 시에는 피커가 원래 선택으로 되돌아가므로 결과가 달라지지 않는다.
BOOL CPrintColorDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// ★ 반드시 기본 클래스를 먼저 호출하고, 알림을 삼키지 말 것.
	//    CGenericPicker 는 ON_CONTROL_REFLECT(BN_CLICKED) 로 자기 클릭을
	//    되돌려받아 팔레트 팝업을 연다. 그 반사를 수행하는 것이
	//    CWnd::OnCommand 이므로, 여기서 TRUE 로 가로채면
	//    OnClicked() 가 호출되지 않아 팔레트가 뜨지 않는다.
	BOOL bRet = CDialog::OnCommand(wParam, lParam);

	// 그 다음 피커의 현재 선택을 테이블에 반영
	if(lParam != 0)
	{
		if(LOWORD(wParam) == IDC_SCREEN_PICKER) ApplyScreenPicker();
		if(LOWORD(wParam) == IDC_COLOR_PICKER)  ApplyPrintPicker();
	}

	return bRet;
}

/////////////////////////////////////////////////////////////////////////////
void CPrintColorDlg::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMIS)
{
	if(nIDCtl == IDC_LIST_PRINTCOLOR)
	{
		lpMIS->itemHeight = ROW_H;
		return;
	}

	CDialog::OnMeasureItem(nIDCtl, lpMIS);
}

void CPrintColorDlg::DrawSwatch(CDC* pDC, CRect rc, COLORREF cr)
{
	CBrush br(cr);
	pDC->FillRect(rc, &br);
	pDC->Draw3dRect(rc, RGB(90,90,90), RGB(90,90,90));
}

void CPrintColorDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDIS)
{
	// 피커는 스스로 그리므로 리스트박스만 처리한다
	if(nIDCtl != IDC_LIST_PRINTCOLOR || (int)lpDIS->itemID < 0)
	{
		CDialog::OnDrawItem(nIDCtl, lpDIS);
		return;
	}

	CDC* pDC = CDC::FromHandle(lpDIS->hDC);
	CRect rc = lpDIS->rcItem;

	CPrintColorTable& tbl = CPrintColorTable::Get();
	int nIdx = (int)m_wndList.GetItemData(lpDIS->itemID);

	BOOL bSel = (lpDIS->itemState & ODS_SELECTED) ? TRUE : FALSE;

	pDC->FillSolidRect(rc, GetSysColor(bSel ? COLOR_HIGHLIGHT : COLOR_WINDOW));

	// 화면 색 견본 (검은 배경 위에 그려 실제 보이는 느낌을 재현)
	CRect rcScr(rc.left + 4, rc.top + 3, rc.left + 4 + SWATCH_W, rc.bottom - 3);
	pDC->FillSolidRect(rcScr, RGB(0,0,0));
	CRect rcIn = rcScr;
	rcIn.DeflateRect(3, 3);
	DrawSwatch(pDC, rcIn, tbl.GetScreenColor(nIdx));

	// 화살표
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(GetSysColor(bSel ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));

	CRect rcArrow(rcScr.right + 2, rc.top, rcScr.right + 20, rc.bottom);
	pDC->DrawText(_T("->"), rcArrow, DT_SINGLELINE | DT_VCENTER | DT_CENTER);

	// 인쇄 색 견본 (흰 종이 위)
	CRect rcPrt(rcArrow.right + 2, rc.top + 3,
	            rcArrow.right + 2 + SWATCH_W, rc.bottom - 3);
	pDC->FillSolidRect(rcPrt, RGB(255,255,255));
	rcIn = rcPrt;
	rcIn.DeflateRect(3, 3);
	DrawSwatch(pDC, rcIn, tbl.GetPrintColorAt(nIdx));

	// "흰색(7) -> 검정(250)" 형태로 표시.
	// 자동 보정 항목은 인쇄 색 뒤에 (자동) 을 붙인다.
	CString str;
	str.Format(_T("%s -> %s%s"),
	           ColorLabel(tbl.GetScreenColor(nIdx)),
	           ColorLabel(tbl.GetPrintColorAt(nIdx)),
	           tbl.IsAuto(nIdx) ? _T(" (자동)") : _T(""));

	CRect rcText(rcPrt.right + 6, rc.top, rc.right - 2, rc.bottom);
	pDC->DrawText(str, rcText, DT_SINGLELINE | DT_VCENTER | DT_LEFT);

	if(lpDIS->itemState & ODS_FOCUS) pDC->DrawFocusRect(rc);
}

/////////////////////////////////////////////////////////////////////////////
void CPrintColorDlg::OnLbnSelchangeList()
{
	SyncPickerToSelection();
}

void CPrintColorDlg::OnLbnDblclkList()
{
	// 더블클릭하면 인쇄색 피커 팔레트를 펼친다
	m_wndPicker.SetFocus();
	m_wndPicker.SendMessage(BM_CLICK);
}

void CPrintColorDlg::OnBnClickedAuto()
{
	int nIdx = GetSelectedIndex();
	if(nIdx < 0) return;

	CPrintColorTable::Get().SetAuto(nIdx);

	m_wndList.Invalidate();
	SyncPickerToSelection();
}

void CPrintColorDlg::OnBnClickedDefault()
{
	CPrintColorTable& tbl = CPrintColorTable::Get();
	tbl.SetDefault();

	m_bMono = tbl.IsMono();
	m_nLuma = tbl.GetLumaLimit();

	UpdateData(FALSE);
	UpdateEnableState();
	m_wndList.Invalidate();
	SyncPickerToSelection();
}

void CPrintColorDlg::OnBnClickedMono()
{
	UpdateData(TRUE);

	// 미리보기에 바로 반영. 취소하면 백업에서 되돌아간다.
	CPrintColorTable::Get().SetMono(m_bMono);

	UpdateEnableState();
	m_wndList.Invalidate();
}

void CPrintColorDlg::OnEnChangeLuma()
{
	CString str;
	GetDlgItemText(IDC_EDIT_LUMA, str);

	int n = _ttoi(str);
	if(n < PRINT_LUMA_MIN || n > PRINT_LUMA_MAX) return;   // 입력 중이면 무시

	CPrintColorTable::Get().SetLumaLimit(n);
	m_wndList.Invalidate();      // 자동 색 견본 즉시 갱신
}

/////////////////////////////////////////////////////////////////////////////
void CPrintColorDlg::OnOK()
{
	if(!UpdateData(TRUE)) return;

	// 여기서 처음으로 확정된다. 레지스트리에 기록.
	CPrintColorTable& tbl = CPrintColorTable::Get();
	tbl.SetMono(m_bMono);
	tbl.SetLumaLimit(m_nLuma);
	tbl.Save();

	CDialog::OnOK();
}

/////////////////////////////////////////////////////////////////////////////
// 취소 / ESC / 제목표시줄 X 로 닫을 때 모두 여기를 지난다.
// 미리보기를 위해 테이블을 직접 고쳐 왔으므로, 열었을 때 상태로 되돌린다.
// 저장(Save)은 하지 않으므로 레지스트리는 애초에 손대지 않은 상태다.
void CPrintColorDlg::OnCancel()
{
	CPrintColorTable::Get().SetData(m_backup);

	CDialog::OnCancel();
}