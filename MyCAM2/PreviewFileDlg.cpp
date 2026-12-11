
// PreviewFileDlg.cpp 
//

#include "stdafx.h"
#include "resource.h"
#include "Dib2.h"
#include "DibStatic.h"
#include "PreviewFileDlg.h"

#include <dlgs.h>
#include "LangManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPreviewFileDlg

IMPLEMENT_DYNAMIC(CPreviewFileDlg, CFileDialog)

CPreviewFileDlg::CPreviewFileDlg(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd)
{
	m_ofn.Flags |= (OFN_EXPLORER |OFN_HIDEREADONLY| OFN_ENABLETEMPLATE);
	m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_FILEOPENPREVIEW);

  m_bPreview = TRUE;
	m_bLaySplit = TRUE;
	m_bAllView = FALSE;
	m_bVistaStyle = FALSE;
}

CPreviewFileDlg::~CPreviewFileDlg()
{
	m_bVistaStyle = TRUE;
}

BEGIN_MESSAGE_MAP(CPreviewFileDlg, CFileDialog)
	//{{AFX_MSG_MAP(CPreviewFileDlg)
	ON_BN_CLICKED(IDC_PREVIEW, OnPreview)
	ON_WM_QUERYNEWPALETTE()
	ON_WM_PALETTECHANGED()
	ON_WM_SETFOCUS()
	ON_BN_CLICKED(IDC_LAY_SPLIT, OnLaySplit)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_LAYER_ALL_VIEW, OnLayerAllView)
	ON_WM_SIZE()
	ON_WM_MOVE()
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

static BOOL CALLBACK EnglishifyFileDlgEnum(HWND hwnd, LPARAM)
{
    char szClass[64] = {0};
    ::GetClassNameA(hwnd, szClass, 63);
    if (_stricmp(szClass, "SysListView32") == 0)
    {
        HWND hHeader = ListView_GetHeader(hwnd);
        if (hHeader)
        {
            int nCount = Header_GetItemCount(hHeader);
            for (int i = 0; i < nCount; i++)
            {
                HDITEM hdi = {0};
                TCHAR szHdr[256] = {0};
                hdi.mask = HDI_TEXT;
                hdi.pszText = szHdr;
                hdi.cchTextMax = 255;
                Header_GetItem(hHeader, i, &hdi);
                CString sCol(szHdr); CString sNew;
                if      (sCol == _T("이름"))        sNew = _T("Name");
                else if (sCol == _T("수정한 날짜"))  sNew = _T("Date modified");
                else if (sCol == _T("유형"))        sNew = _T("Type");
                else if (sCol == _T("크기"))        sNew = _T("Size");
                if (!sNew.IsEmpty()) {
                    hdi.pszText = (LPTSTR)(LPCTSTR)sNew;
                    Header_SetItem(hHeader, i, &hdi);
                }
            }
        }
        return TRUE;
    }
    TCHAR sz[256] = {0};
    ::GetWindowText(hwnd, sz, 255);
    CString s(sz);
    if (s.IsEmpty()) return TRUE;
    if      (s.Find(_T("찾는 위치")) >= 0)  ::SetWindowText(hwnd, _T("Look in(&I):"));
    else if (s.Find(_T("파일 이름")) >= 0)  ::SetWindowText(hwnd, _T("File name(&N):"));
    else if (s.Find(_T("파일 형식")) >= 0)  ::SetWindowText(hwnd, _T("Files of type(&T):"));
    else if (s.Find(_T("열기")) >= 0 && s.GetLength() < 10)
        ::SetWindowText(hwnd, _T("Open"));
    else if (s == _T("취소"))
        ::SetWindowText(hwnd, _T("Cancel"));
    return TRUE;
}


BOOL CPreviewFileDlg::OnInitDialog() 
{
	CFileDialog::OnInitDialog();
/*
	CLangManager* pLM = CLangManager::GetInstance();
	if (pLM && pLM->GetLanguage() != LANG_KOREAN)
	{
		SetDlgItemText(IDC_PREVIEW,        _T("Preview"));
		SetDlgItemText(IDC_LAY_SPLIT,      _T("UV=SPM Type"));
		SetDlgItemText(IDC_LAYER_ALL_VIEW, _T("Use 4Axis"));
	}
*/	
	m_DIBStaticCtrl.SubclassDlgItem(IDC_IMAGE, this);
	GetDlgItem(IDC_PREVIEW)->SendMessage(BM_SETCHECK, (m_bPreview) ? 1 : 0);
	GetDlgItem(IDC_LAY_SPLIT)->SendMessage(BM_SETCHECK, (m_bLaySplit) ? 1 : 0);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPreviewFileDlg::OnFileNameChange() 
{
	CFileDialog::OnFileNameChange();
	if (m_bPreview)
		m_DIBStaticCtrl.LoadDib(GetPathName().GetBuffer()); // the control will handle errors
}

void CPreviewFileDlg::OnPreview() 
{
	m_bPreview = !m_bPreview;
	if (!m_bPreview)
		m_DIBStaticCtrl.RemoveDib(); // no preview
	else
		m_DIBStaticCtrl.LoadDib(GetPathName()); // the control will handle errors
}

BOOL CPreviewFileDlg::OnQueryNewPalette() 
{
	m_DIBStaticCtrl.SendMessage(WM_QUERYNEWPALETTE);	// redo the palette if necessary
	return CFileDialog::OnQueryNewPalette();
}

void CPreviewFileDlg::OnPaletteChanged(CWnd* pFocusWnd) 
{
	CFileDialog::OnPaletteChanged(pFocusWnd);
	m_DIBStaticCtrl.SendMessage(WM_PALETTECHANGED, (WPARAM)pFocusWnd->GetSafeHwnd());	// redo the palette if necessary
}

void CPreviewFileDlg::OnSetFocus(CWnd* pOldWnd) 
{
	CFileDialog::OnSetFocus(pOldWnd);
	m_DIBStaticCtrl.SendMessage(WM_QUERYNEWPALETTE);	// redo the palette if necessary
}

#ifdef _DEBUG
void CPreviewFileDlg::Dump(CDumpContext& dc) const
{
	CFileDialog::Dump(dc);
	if (m_bPreview)
		dc << "preview is enabled\n";
	else
		dc << "preview is disabled\n";
}
#endif //_DEBUG

void CPreviewFileDlg::OnLaySplit() 
{
	// TODO: Add your control notification handler code here
	m_bLaySplit	= !m_bLaySplit;
}

void CPreviewFileDlg::OnDestroy() 
{
	CFileDialog::OnDestroy();
	
	// TODO: Add your message handler code here
}

void CPreviewFileDlg::OnLayerAllView() 
{
	// TODO: Add your control notification handler code here
	m_bAllView	= !m_bAllView;
}

void CPreviewFileDlg::OnSize(UINT nType, int cx, int cy) 
{
	CFileDialog::OnSize(nType, cx, cy);
	TRACE("CPreviewFileDlg::OnSize %d,%d\n",cx,cy);

	CRect myRect,myRect1,myRect2,myRect3;
	CWnd* pWnd  = GetDlgItem(IDC_PREVIEW);
	CWnd* pWnd1 = GetDlgItem(IDC_GROUP_4AXIS);
	CWnd* pWnd2 = GetDlgItem(IDC_LAYER_ALL_VIEW);
	CWnd* pWnd3 = GetDlgItem(IDC_LAY_SPLIT);

	pWnd ->GetClientRect(&myRect);
	pWnd1->GetClientRect(&myRect1);
	pWnd2->GetClientRect(&myRect2);
	pWnd3->GetClientRect(&myRect3);

	int nGroupX = cx - (myRect1.Width() + 20);

	pWnd ->MoveWindow(nGroupX - myRect.Width() - 15, cy-75, myRect.Width(),  myRect.Height());
	pWnd1->MoveWindow(nGroupX,                        cy-95, myRect1.Width(), myRect1.Height());
	pWnd2->MoveWindow(nGroupX + 8,                    cy-75, myRect2.Width(), myRect2.Height());
	pWnd3->MoveWindow(nGroupX + 8,                    cy-50, myRect3.Width(), myRect3.Height());

	pWnd ->Invalidate();
	pWnd1->Invalidate();
	pWnd2->Invalidate();
	pWnd3->Invalidate();
	Invalidate(TRUE);
}

void CPreviewFileDlg::OnMove(int x, int y) 
{
	CFileDialog::OnMove(x, y);
	
	// TODO: Add your message handler code here
	
}

void CPreviewFileDlg::OnInitDone()
{
	CFileDialog::OnInitDone();
	CLangManager* pLM = CLangManager::GetInstance();
	if (pLM && pLM->GetLanguage() != LANG_KOREAN)
		SetTimer(1, 300, NULL);
}

void CPreviewFileDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		KillTimer(1);
		CWnd* pParent = GetParent();
		if (pParent)
		{
			pParent->SetWindowText(_T("Open"));
			::EnumChildWindows(pParent->GetSafeHwnd(), EnglishifyFileDlgEnum, 0);
		}
		return;
	}
	CFileDialog::OnTimer(nIDEvent);
}
