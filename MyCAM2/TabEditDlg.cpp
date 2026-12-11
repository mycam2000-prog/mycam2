﻿﻿﻿﻿// TabEditDlg.cpp : 탭 텍스트 에디터 다이얼로그
//
#include "stdafx.h"
#include "resource.h"
#include "..\interface\vc\colors.h"
#include "TabEditDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CTabEditDlg, CDialog)

CTabEditDlg::CTabEditDlg(CWnd* pParent)
	: CDialog(CTabEditDlg::IDD, pParent)
{
	m_nCurTab   = -1;
	m_bChanging = FALSE;
}

CTabEditDlg::~CTabEditDlg()
{
}

void CTabEditDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_EDIT,    m_wndTab);
	DDX_Control(pDX, IDC_EDIT_TEXT,   m_wndEdit);
	DDX_Control(pDX, IDC_BTN_OPEN,    m_btnOpen);
	DDX_Control(pDX, IDC_BTN_SAVE,    m_btnSave);
	DDX_Control(pDX, IDC_BTN_SAVEALL, m_btnSaveAll);
	DDX_Control(pDX, IDC_BTN_CLOSE,   m_btnClose);
}

BEGIN_MESSAGE_MAP(CTabEditDlg, CDialog)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_EDIT, &CTabEditDlg::OnTcnSelchange)
	ON_BN_CLICKED(IDC_BTN_OPEN,    &CTabEditDlg::OnBnClickedOpen)
	ON_BN_CLICKED(IDC_BTN_SAVE,    &CTabEditDlg::OnBnClickedSave)
	ON_BN_CLICKED(IDC_BTN_SAVEALL, &CTabEditDlg::OnBnClickedSaveAll)
	ON_BN_CLICKED(IDC_BTN_CLOSE,   &CTabEditDlg::OnBnClickedClose)
	ON_EN_CHANGE(IDC_EDIT_TEXT,    &CTabEditDlg::OnEnChangeEdit)
	ON_WM_SIZE()
	ON_WM_GETMINMAXINFO()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
void CTabEditDlg::AddFile(LPCTSTR lpszPath)
{
	int i;
	for(i = 0; i < m_aTabs.GetSize(); i++)
	{
		if(m_aTabs[i].strPath.CompareNoCase(lpszPath) == 0)
		{
			if(::IsWindow(m_wndTab.GetSafeHwnd()))
				m_wndTab.SetCurSel(i), LoadTab(i);
			return;
		}
	}

	TAB_FILE tf;
	tf.strPath   = lpszPath;
	tf.bModified = FALSE;

	// 파일 읽기 (바이너리 -> 정규화 -> CP949->Unicode)
	CFile f;
	if(f.Open(lpszPath, CFile::modeRead | CFile::shareDenyNone))
	{
		ULONGLONG nLen = f.GetLength();
		if(nLen > 0 && nLen < 16 * 1024 * 1024)
		{
			CStringA buf;
			f.Read(buf.GetBuffer((int)nLen), (UINT)nLen);
			buf.ReleaseBuffer((int)nLen);

			buf.Replace("\r\n", "\n");
			buf.Replace("\r",   "\n");
			buf.Replace("\n",   "\r\n");

			// 유럽식 소수점 변환: 숫자,숫자 -> 숫자.숫자
			for(int ci = 1; ci < buf.GetLength() - 1; ci++)
				if(buf[ci] == ',' &&
				   isdigit((unsigned char)buf[ci-1]) &&
				   isdigit((unsigned char)buf[ci+1]))
					buf.SetAt(ci, '.');

#ifdef _UNICODE
			int nWLen = ::MultiByteToWideChar(949, 0,
			                buf, buf.GetLength(), NULL, 0);
			CStringW wstr;
			::MultiByteToWideChar(949, 0, buf, buf.GetLength(),
			                      wstr.GetBuffer(nWLen), nWLen);
			wstr.ReleaseBuffer(nWLen);
			tf.strText = wstr;
#else
			tf.strText = buf;
#endif
		}
		f.Close();
	}

	int nIdx = (int)m_aTabs.Add(tf);

	if(::IsWindow(m_wndTab.GetSafeHwnd()))
	{
		CString strTitle = CString(::PathFindFileName(lpszPath));
		TCITEM ti = {0};
		ti.mask    = TCIF_TEXT;
		ti.pszText = strTitle.GetBuffer();
		m_wndTab.InsertItem(nIdx, &ti);
		strTitle.ReleaseBuffer();
		m_wndTab.SetCurSel(nIdx);
		LoadTab(nIdx);
		UpdateButtons();
	}
}

/////////////////////////////////////////////////////////////////////////////
BOOL CTabEditDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	int i;
	for(i = 0; i < m_aTabs.GetSize(); i++)
	{
		CString strTitle = CString(::PathFindFileName(m_aTabs[i].strPath));
		TCITEM ti = {0};
		ti.mask    = TCIF_TEXT;
		ti.pszText = strTitle.GetBuffer();
		m_wndTab.InsertItem(i, &ti);
		strTitle.ReleaseBuffer();
	}

	// 고정폭 폰트
	CHARFORMAT cf;
	memset(&cf, 0, sizeof(cf));
	cf.cbSize   = sizeof(cf);
	cf.dwMask   = CFM_FACE | CFM_SIZE | CFM_CHARSET;
	cf.yHeight  = 180;
	cf.bCharSet = HANGUL_CHARSET;
	lstrcpy(cf.szFaceName, _T("Courier New"));
	m_wndEdit.SetDefaultCharFormat(cf);

	// 배경 흰색
	m_wndEdit.SendMessage(EM_SETBKGNDCOLOR, 0, (LPARAM)RGB(255, 255, 255));

	if(m_aTabs.GetSize() > 0)
	{
		m_wndTab.SetCurSel(0);
		LoadTab(0);
	}

	UpdateButtons();
	Layout();

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
void CTabEditDlg::LoadTab(int nTab)
{
	if(nTab < 0 || nTab >= m_aTabs.GetSize()) return;

	m_bChanging = TRUE;
	m_wndEdit.SetWindowText(m_aTabs[nTab].strText);

	// 색 강조 (NC 코드용)
	ResetColor();
//	HighlightAll(_T("N"),    RGB(  0, 160,   0), TRUE);  // 블록번호 -> 초록
//	HighlightPrefix(_T("G"), RGB(255,   0,   0));        // G 코드  -> 빨강
//	HighlightPrefix(_T("M"), RGB(  0,   0, 200));        // M 코드  -> 파랑
//	HighlightAll(_T("F"),    RGB(  0, 160,   0), TRUE);  // 이송속도 -> 초록
//	HighlightAll(_T("E"),    RGB(255,   0,   0), TRUE);  // E 조건  -> 빨강
	HighlightPrefix(_T("H"), RGB(255,   0,   0));          // H 보정  -> 빨강 (H17 H34 등)
//	HighlightAll(_T("%"),    RGB(128, 128, 128), FALSE); // % -> 회색

	m_bChanging = FALSE;

	m_nCurTab = nTab;
	UpdateButtons();
}

void CTabEditDlg::SaveTab(int nTab)
{
	if(nTab < 0 || nTab >= m_aTabs.GetSize()) return;
	m_wndEdit.GetWindowText(m_aTabs[nTab].strText);
}

BOOL CTabEditDlg::SaveFile(int nTab)
{
	if(nTab < 0 || nTab >= m_aTabs.GetSize()) return FALSE;

	if(nTab == m_nCurTab) SaveTab(nTab);

	CStdioFile f;
	if(!f.Open(m_aTabs[nTab].strPath,
	   CFile::modeWrite | CFile::modeCreate | CFile::typeText))
	{
		AfxMessageBox(_T("파일을 저장할 수 없습니다.\n") + m_aTabs[nTab].strPath);
		return FALSE;
	}

	CString str = m_aTabs[nTab].strText;
	str.Replace(_T("\r\n"), _T("\n"));
	f.WriteString(str);
	f.Close();

	m_aTabs[nTab].bModified = FALSE;
	UpdateTabTitle(nTab);
	UpdateButtons();
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
void CTabEditDlg::UpdateTabTitle(int nTab)
{
	if(nTab < 0 || nTab >= m_aTabs.GetSize()) return;

	CString strTitle = CString(::PathFindFileName(m_aTabs[nTab].strPath));
	if(m_aTabs[nTab].bModified) strTitle += _T(" *");

	TCITEM ti = {0};
	ti.mask    = TCIF_TEXT;
	ti.pszText = strTitle.GetBuffer();
	m_wndTab.SetItem(nTab, &ti);
	strTitle.ReleaseBuffer();
}

void CTabEditDlg::UpdateButtons()
{
	BOOL bHasTab = (m_aTabs.GetSize() > 0);
	BOOL bMod    = FALSE;
	BOOL bAnyMod = FALSE;

	if(bHasTab && m_nCurTab >= 0 && m_nCurTab < m_aTabs.GetSize())
		bMod = m_aTabs[m_nCurTab].bModified;

	int i;
	for(i = 0; i < m_aTabs.GetSize(); i++)
		if(m_aTabs[i].bModified) { bAnyMod = TRUE; break; }

	if(::IsWindow(m_btnSave.GetSafeHwnd()))
	{
		m_btnSave.EnableWindow(bMod);
		m_btnSaveAll.EnableWindow(bAnyMod);
		m_btnClose.EnableWindow(bHasTab);
	}
}

/////////////////////////////////////////////////////////////////////////////
void CTabEditDlg::OnTcnSelchange(NMHDR* pNMHDR, LRESULT* pResult)
{
	if(m_nCurTab >= 0) SaveTab(m_nCurTab);
	LoadTab(m_wndTab.GetCurSel());
	*pResult = 0;
}

void CTabEditDlg::OnEnChangeEdit()
{
	if(m_bChanging) return;
	if(m_nCurTab < 0 || m_nCurTab >= m_aTabs.GetSize()) return;

	if(!m_aTabs[m_nCurTab].bModified)
	{
		m_aTabs[m_nCurTab].bModified = TRUE;
		UpdateTabTitle(m_nCurTab);
		UpdateButtons();
	}
}

/////////////////////////////////////////////////////////////////////////////
void CTabEditDlg::OnBnClickedOpen()
{
	CFileDialog dlg(TRUE, NULL, NULL,
	                OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT | OFN_EXPLORER,
	                _T("모든 파일 (*.*)|*.*|NC 파일 (*.nc)|*.nc|텍스트 (*.txt)|*.txt||"),
	                this);
	TCHAR szBuf[4096] = {0};
	dlg.m_ofn.lpstrFile = szBuf;
	dlg.m_ofn.nMaxFile  = _countof(szBuf);

	if(dlg.DoModal() != IDOK) return;

	POSITION pos = dlg.GetStartPosition();
	while(pos) AddFile(dlg.GetNextPathName(pos));
}

void CTabEditDlg::OnBnClickedSave()    { SaveFile(m_nCurTab); }

void CTabEditDlg::OnBnClickedSaveAll()
{
	for(int i = 0; i < m_aTabs.GetSize(); i++)
		if(m_aTabs[i].bModified) SaveFile(i);
}

void CTabEditDlg::OnBnClickedClose()
{
	if(m_nCurTab < 0 || m_nCurTab >= m_aTabs.GetSize()) return;

	if(m_aTabs[m_nCurTab].bModified)
	{
		CString msg;
		msg.Format(_T("%s\n\n저장하시겠습니까?"),
		           (LPCTSTR)m_aTabs[m_nCurTab].strPath);
		int nRet = AfxMessageBox(msg, MB_YESNOCANCEL);
		if(nRet == IDCANCEL) return;
		if(nRet == IDYES)    SaveFile(m_nCurTab);
	}

	m_wndTab.DeleteItem(m_nCurTab);
	m_aTabs.RemoveAt(m_nCurTab);

	int nCount = (int)m_aTabs.GetSize();
	if(nCount == 0)
	{
		m_wndEdit.SetWindowText(_T(""));
		m_nCurTab = -1;
	}
	else
	{
		int nNext = (m_nCurTab < nCount) ? m_nCurTab : nCount - 1;
		m_wndTab.SetCurSel(nNext);
		LoadTab(nNext);
	}

	UpdateButtons();
}

void CTabEditDlg::OnCancel()
{
	for(int i = 0; i < m_aTabs.GetSize(); i++)
	{
		if(m_aTabs[i].bModified)
		{
			if(AfxMessageBox(_T("저장하지 않은 파일이 있습니다.\n닫으시겠습니까?"),
			                 MB_YESNO) == IDNO)
				return;
			break;
		}
	}
	CDialog::OnCancel();
}

/////////////////////////////////////////////////////////////////////////////
void CTabEditDlg::Layout()
{
	if(!::IsWindow(m_wndTab.GetSafeHwnd())) return;

	CRect rc;
	GetClientRect(&rc);

	int nM  = 6;
	int nBH = 24;
	int nBW = 72;
	int nBY = rc.bottom - nM - nBH;

	int x = rc.right - nM;
	x -= nBW; m_btnClose.MoveWindow(x, nBY, nBW, nBH);
	x -= nM + nBW; m_btnSaveAll.MoveWindow(x, nBY, nBW, nBH);
	x -= nM + nBW; m_btnSave.MoveWindow(x, nBY, nBW, nBH);
	m_btnOpen.MoveWindow(nM, nBY, nBW, nBH);

	int nTabH = 26;
	m_wndTab.MoveWindow(nM, nM, rc.Width() - nM*2, nTabH);

	int nEditTop = nM + nTabH + 2;
	int nEditBot = nBY - nM;
	m_wndEdit.MoveWindow(nM, nEditTop, rc.Width() - nM*2, nEditBot - nEditTop);
}

void CTabEditDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	Layout();
}

void CTabEditDlg::OnGetMinMaxInfo(MINMAXINFO* pMMI)
{
	pMMI->ptMinTrackSize.x = 400;
	pMMI->ptMinTrackSize.y = 300;
}

int CTabEditDlg::GetCurTab() const { return m_nCurTab; }

/////////////////////////////////////////////////////////////////////////////
// 전체 텍스트를 검정으로 초기화한다.
// HighlightPrefix / HighlightAll 을 여러 번 부르기 전에 한 번만 호출.
void CTabEditDlg::ResetColor()
{
	if(!::IsWindow(m_wndEdit.GetSafeHwnd())) return;

	CHARFORMAT cf;
	memset(&cf, 0, sizeof(cf));
	cf.cbSize      = sizeof(cf);
	cf.dwMask      = CFM_COLOR;
	cf.dwEffects   = 0;                 // CFE_AUTOCOLOR 해제
	cf.crTextColor = RGB(0, 0, 0);

	m_wndEdit.SetSel(0, -1);
	m_wndEdit.SetSelectionCharFormat(cf);
	m_wndEdit.SetSel(0, 0);
}

// 접두어+숫자 토큰 강조 (G01 G90 M20 N0010 등)
// = 다음에 오는 값 (H17=0.000) 은 제외한다.
void CTabEditDlg::HighlightPrefix(LPCTSTR lpszPrefix, COLORREF cr)
{
	if(!lpszPrefix || !*lpszPrefix) return;

	CString strAll;
	m_wndEdit.GetWindowText(strAll);

	int nPrefLen = lstrlen(lpszPrefix);
	int nAllLen  = strAll.GetLength();

	CHARFORMAT cf;
	memset(&cf, 0, sizeof(cf));
	cf.cbSize      = sizeof(cf);
	cf.dwMask      = CFM_COLOR;
	cf.dwEffects   = 0;
	cf.crTextColor = cr;

	int nPos = 0;
	while(nPos <= nAllLen - nPrefLen)
	{
		int nFound = strAll.Find(lpszPrefix, nPos);
		if(nFound < 0) break;

		// 앞 문자가 영숫자면 토큰 중간 -> 스킵
		if(nFound > 0 && _istalnum(strAll[nFound - 1]))
		{
			nPos = nFound + 1;
			continue;
		}

		int nEnd = nFound + nPrefLen;

		// 접두어 바로 뒤가 = 이면 변수 정의 -> 스킵
		if(nEnd < nAllLen && strAll[nEnd] == _T('='))
		{
			nPos = nFound + 1;
			continue;
		}

		// 선택적 부호
		if(nEnd < nAllLen &&
		   (strAll[nEnd] == _T('-') || strAll[nEnd] == _T('+')))
			nEnd++;

		// 숫자 + 소수점
		int nDigStart = nEnd;
		while(nEnd < nAllLen &&
		      (_istdigit(strAll[nEnd]) || strAll[nEnd] == _T('.')))
			nEnd++;

		if(nEnd > nDigStart)
		{
			m_wndEdit.SetSel(nFound, nEnd);
			m_wndEdit.SetSelectionCharFormat(cf);
		}

		nPos = nFound + 1;
	}

	m_wndEdit.SetSel(-1, 0);
}

// 정확한 문자열 강조
// bExact=TRUE: 앞뒤에 영숫자/점이 없을 때만 일치
void CTabEditDlg::HighlightAll(LPCTSTR lpszFind, COLORREF cr, BOOL bExact)
{
	if(!lpszFind || !*lpszFind) return;

	CString strAll;
	m_wndEdit.GetWindowText(strAll);

	int nFindLen = lstrlen(lpszFind);
	int nAllLen  = strAll.GetLength();

	CHARFORMAT cf;
	memset(&cf, 0, sizeof(cf));
	cf.cbSize      = sizeof(cf);
	cf.dwMask      = CFM_COLOR;
	cf.dwEffects   = 0;
	cf.crTextColor = cr;

	int nPos = 0;
	while(nPos <= nAllLen - nFindLen)
	{
		int nFound = strAll.Find(lpszFind, nPos);
		if(nFound < 0) break;

		BOOL bMatch = TRUE;
		if(bExact)
		{
			if(nFound > 0)
			{
				TCHAR ch = strAll[nFound - 1];
				if(_istalnum(ch) || ch == _T('.')) bMatch = FALSE;
			}
			if(bMatch && nFound + nFindLen < nAllLen)
			{
				TCHAR ch = strAll[nFound + nFindLen];
				if(_istalnum(ch) || ch == _T('.')) bMatch = FALSE;
			}
		}

		if(bMatch)
		{
			m_wndEdit.SetSel(nFound, nFound + nFindLen);
			m_wndEdit.SetSelectionCharFormat(cf);
		}

		nPos = nFound + 1;
	}

	m_wndEdit.SetSel(-1, 0);
}

BOOL CTabEditDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN &&
	   pMsg->wParam  == 'S' &&
	   GetKeyState(VK_CONTROL) & 0x8000)
	{
		if(GetKeyState(VK_SHIFT) & 0x8000)
			OnBnClickedSaveAll();
		else
			OnBnClickedSave();
		return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}
