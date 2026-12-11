// MyMainToolBar.cpp : implementation file.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "MyMainToolBar.h"
#include "resource.h"
#include <afxtoolbarscustomizedialog.h>


// CMyFlyoutButton

IMPLEMENT_SERIAL(CMyFlyoutButton, CMFCDropDownToolbarButton, 1)

void CMyFlyoutButton::Serialize(CArchive& ar)
{
	if (!ar.IsLoading())
	{
		// Saving: the stock implementation is fine.
		CMFCDropDownToolbarButton::Serialize(ar);
		return;
	}

	// Loading: replicate the stock read order, but resolve the flyout toolbar
	// and only set the default command when it is actually available - this
	// prevents the SetDefaultCommand() assert (afxdropdowntoolbar.cpp:614).
	CMFCToolBarButton::Serialize(ar);   // m_nID, style, image, text, flags

	UINT uiToolbarResID = 0;
	ar >> uiToolbarResID;
	ar >> m_strName;
	ar >> m_iSelectedImage;

	m_pToolBar = NULL;
	const CObList& lstBars = CMFCToolBar::GetAllToolbars();
	for (POSITION pos = lstBars.GetHeadPosition(); pos != NULL; )
	{
		CMFCDropDownToolBar* pBar = DYNAMIC_DOWNCAST(CMFCDropDownToolBar, lstBars.GetNext(pos));
		if (pBar != NULL && CWnd::FromHandlePermanent(pBar->m_hWnd) != NULL &&
			pBar->GetResourceID() == uiToolbarResID)
		{
			m_pToolBar = pBar;
			break;
		}
	}

	if (m_pToolBar != NULL && m_pToolBar->CommandToIndex(m_nID) >= 0)
		SetDefaultCommand(m_nID);      // safe: command exists in the flyout
	else if (m_iSelectedImage < 0)
		m_iSelectedImage = 0;          // keep a valid image, never assert

	// The grid layout is a property of the flyout, not of the persisted state,
	// so it is lost when MFC restores the toolbar from the registry (the stock
	// Serialize does not carry it).  Every flyout opens as a 5-column grid, so
	// restore it unconditionally for any restored flyout button.
	m_nGridCols = 5;
}

// The base drop-down button keeps its hold-to-open state in a file-static
// pointer plus a timer, both private to afxdropdowntoolbar.cpp.  The grid
// override needs the same mechanism with its own storage.
static CMyFlyoutButton* g_pMyFlyoutDown = NULL;
static const UINT       uiMyFlyoutTimerId = 1;

static void CALLBACK MyFlyoutTimerProc(HWND hWnd, UINT, UINT_PTR, DWORD)
{
	CWnd* pwnd = CWnd::FromHandle(hWnd);
	if (g_pMyFlyoutDown != NULL)
		g_pMyFlyoutDown->OnClick(pwnd, FALSE);
}

BOOL CMyFlyoutButton::OnClick(CWnd* pWnd, BOOL bDelay)
{
	// Scope: every CMyMainToolBar flyout (draw / wire / edit) uses the
	// dual-monitor aware flyout frame; anything else keeps the stock behavior.
	if (DYNAMIC_DOWNCAST(CMyMainToolBar, m_pWndParent) == NULL)
		return CMFCDropDownToolbarButton::OnClick(pWnd, bDelay);

	ASSERT_VALID(pWnd);

	// First click: arm the hold-to-open timer, exactly like the base class.
	if (m_uiTimer == 0)
	{
		if (m_pWndParent != NULL)
			m_uiTimer = (UINT) m_pWndParent->SetTimer(uiMyFlyoutTimerId, m_uiShowBarDelay, MyFlyoutTimerProc);

		g_pMyFlyoutDown = this;
		return CMFCToolBarButton::OnClick(pWnd, bDelay);
	}

	// Second entry (timer fired or clicked again): open or close the flyout.
	if (m_pWndParent != NULL)
		m_pWndParent->KillTimer(m_uiTimer);

	m_uiTimer = 0;
	g_pMyFlyoutDown = NULL;

	if (m_pPopupMenu != NULL)
	{
		// A second click closes the open flyout.
		m_pPopupMenu->m_bAutoDestroyParent = FALSE;
		m_pPopupMenu->DestroyWindow();
		m_pPopupMenu = NULL;
	}
	else
	{
		// Unqualified call => CMyFlyoutButton::DropDownToolbar (grid frame).
		DropDownToolbar(pWnd);
	}

	if (m_pWndParent != NULL)
		m_pWndParent->InvalidateRect(m_rect);

	return FALSE;
}


// CMyMainToolBar

IMPLEMENT_DYNAMIC(CMyMainToolBar, CMyToolBar)

CMyMainToolBar::CMyMainToolBar()
{
	m_nKeep = 0;
	m_nAnchors = 0;
}

CMyMainToolBar::~CMyMainToolBar()
{
}

BEGIN_MESSAGE_MAP(CMyMainToolBar, CMyToolBar)
END_MESSAGE_MAP()


// Create pFlyout and load its dedicated packed toolbar resource.  The flyout
// window MUST be created and loaded before it is referenced by a drop-down
// button / ReplaceButton().
//
// IMPORTANT: the flyout is a hidden helper toolbar - it is only ever shown as a
// pop-up by CMFCDropDownFrame.  It must NOT be visible or dockable (no
// WS_VISIBLE / CBRS_TOP / gripper), otherwise it appears as a real docked
// toolbar and can push the menu bar out of the way.
void CMyMainToolBar::BuildFlyout(CMFCDropDownToolBar* pFlyout, CWnd* pParentFrame,
	UINT uiBarId, UINT uiToolbarResID)
{
	// 이미 생성된 경우 skip (LoadBarState 후 재호출 시 중복 방지)
	if (::IsWindow(pFlyout->GetSafeHwnd()))
	{
		::OutputDebugString(_T("[BuildFlyout] already created, skip\n"));
		return;
	}
	CString sMsg;
	sMsg.Format(_T("[BuildFlyout] barId=%u resId=%u\n"), uiBarId, uiToolbarResID);
	::OutputDebugString(sMsg);
	BOOL bCreated = pFlyout->CreateEx(pParentFrame, TBSTYLE_FLAT,
		WS_CHILD | CBRS_TOOLTIPS | CBRS_FLYBY, CRect(0, 0, 0, 0), uiBarId);
	TRACE(_T("[MainDraw] BuildFlyout: CreateEx(barId=%u) -> %d\n"), uiBarId, bCreated);

	BOOL bLoaded = pFlyout->LoadToolBar(uiToolbarResID);
	TRACE(_T("[MainDraw] BuildFlyout: LoadToolBar(resId=%u) -> %d, count=%d\n"),
		uiToolbarResID, bLoaded, pFlyout->GetCount());

	// Register the flyout sub-toolbar images in the global image collection so
	// that commands living ONLY in the flyout (not on any visible toolbar) still
	// get their icon in menus and the customize dialog.
	CMFCToolBar::AddToolBarForImageCollection(uiToolbarResID);

	pFlyout->SetPaneStyle(pFlyout->GetPaneStyle() | CBRS_TOOLTIPS | CBRS_FLYBY);

	// Keep it hidden and out of the docking layout.
	pFlyout->ShowWindow(SW_HIDE);
	pFlyout->EnableDocking(0);

	// Icon size 24x24.
	pFlyout->SetLockedSizes(CSize(31, 31), CSize(24, 24));
}

// Replace the button that currently carries command uiCmd with a drop-down
// button opening pFlyout, and make uiCmd its default command.
void CMyMainToolBar::MakeFlyoutButton(UINT uiCmd, CMFCDropDownToolBar* pFlyout)
{
	// The flyout must already be created & loaded here (BuildFlyout ran first).
	TRACE(_T("[MainDraw] MakeFlyoutButton: cmd=%u, flyout hWnd=%p count=%d\n"),
		uiCmd, pFlyout->GetSafeHwnd(), pFlyout->GetCount());

	if (CommandToIndex(uiCmd) < 0)
	{
		TRACE(_T("[MainDraw]   -> anchor cmd %u not on main toolbar, skip\n"), uiCmd);
		return;                        // anchor is not on the main toolbar
	}
	if (pFlyout->CommandToIndex(uiCmd) < 0)
	{
		TRACE(_T("[MainDraw]   -> cmd %u not in flyout, skip\n"), uiCmd);
		return;                        // default command is not in the flyout
	}

	CMyFlyoutButton dropBtn(_T(""), pFlyout);
	int nReplaced = ReplaceButton(uiCmd, dropBtn);
	TRACE(_T("[MainDraw]   -> ReplaceButton(cmd=%u) replaced %d button(s)\n"), uiCmd, nReplaced);
	if (nReplaced <= 0)
		return;

	int idx = CommandToIndex(uiCmd);
	if (idx < 0)
		return;

	CMyFlyoutButton* pDrop =
		DYNAMIC_DOWNCAST(CMyFlyoutButton, GetButton(idx));
	if (pDrop != NULL)
	{
		pDrop->SetDefaultCommand(uiCmd);
		pDrop->SetGrid(5);   // all flyouts: 5-column grid (wraps beyond 5 per row)
	}
	TRACE(_T("[MainDraw]   -> flyout button installed for cmd=%u\n"), uiCmd);
}

void CMyMainToolBar::InitEditFlyouts(CWnd* pParentFrame, UINT uiLineBarId[10])
{
	m_nKeep = 0;
	BuildFlyout(&m_wndFilletFlyout, pParentFrame, uiLineBarId[m_nKeep++], IDR_EDIT_FILLET_SUB);
	BuildFlyout(&m_wndTrimFlyout, pParentFrame, uiLineBarId[m_nKeep++], IDR_EDIT_TRIM_SUB);
	BuildFlyout(&m_wndExtendFlyout, pParentFrame, uiLineBarId[m_nKeep++], IDR_EDIT_EXTEND_SUB);
	BuildFlyout(&m_wndCopyFlyout, pParentFrame, uiLineBarId[m_nKeep++], IDR_EDIT_COPY_SUB);

	m_nKeep = 0;
	m_keepCmds[m_nKeep++] = ID_EDIT_FILLET;
	m_keepCmds[m_nKeep++] = ID_TRIM_BOTH;
	m_keepCmds[m_nKeep++] = ID_EDIT_EXTEND;
	m_keepCmds[m_nKeep++] = ID_EDIT_DUPLICATE;
	 
	m_nAnchors = 0;
	m_anchorCmds[m_nAnchors] = ID_EDIT_FILLET; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndFilletFlyout;
	m_anchorCmds[m_nAnchors] = ID_TRIM_BOTH; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndTrimFlyout;
	m_anchorCmds[m_nAnchors] = ID_EDIT_EXTEND; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndExtendFlyout;
	m_anchorCmds[m_nAnchors] = ID_EDIT_DUPLICATE; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndCopyFlyout;

	ReapplyFlyouts();
	TRACE(_T("[EditMain] InitEditFlyouts END\n"));
}

void CMyMainToolBar::InitDrawFlyouts(CWnd* pParentFrame, UINT uiLineBarId[10])
{
	TRACE(_T("[MainDraw] InitDrawFlyouts BEGIN (count=%d)\n"), GetCount());

	// Build the flyout sub-toolbars ONCE.  Order matters: each flyout must be
	// Created + LoadToolBar'ed BEFORE its ReplaceButton (MakeFlyoutButton) runs.
	BuildFlyout(&m_wndPointFlyout, pParentFrame, uiLineBarId[0], IDR_DRAW_POINT_SUB);
	BuildFlyout(&m_wndLineFlyout, pParentFrame, uiLineBarId[1], IDR_DRAW_LINE_SUB);
	BuildFlyout(&m_wndCircleFlyout, pParentFrame, uiLineBarId[2], IDR_DRAW_CIR_SUB);
	BuildFlyout(&m_wndArcFlyout, pParentFrame, uiLineBarId[3], IDR_DRAW_ARC_SUB);
	BuildFlyout(&m_wndPolygonFlyout, pParentFrame, uiLineBarId[4], IDR_DRAW_POLYGON_SUB);
	BuildFlyout(&m_wndDimensionFlyout, pParentFrame, uiLineBarId[5], IDR_TOOL_DIM_SUB);
//	BuildFlyout(&m_wndEditFlyout, pParentFrame, uiLineBarId[6], IDR_EDIT_TRIM_SUB);
//	BuildFlyout(&m_wndCopyFlyout, pParentFrame, uiLineBarId[7], IDR_ARRAY_256_);
	
	// Capture the config so it can be replayed after a toolbar reset.
	m_nKeep = 0;
	m_keepCmds[m_nKeep++] = ID_DRAW_POINT;
	m_keepCmds[m_nKeep++] = ID_DRAW_LINE;
	m_keepCmds[m_nKeep++] = ID_DRAW_CIR_CEN;
	m_keepCmds[m_nKeep++] = ID_DRAW_ARC_3P;
	m_keepCmds[m_nKeep++] = ID_DRAW_RECT;
	m_keepCmds[m_nKeep++] = ID_DIM_LINER;
//	m_keepCmds[m_nKeep++] = ID_EDIT_FIL_ADJUST;
//	m_keepCmds[m_nKeep++] = ID_EDIT_DUPLICATE;
	
	
//	m_keepCmds[m_nKeep++] = ID_DRAW_TEXT;   // plain button, no flyout
//	m_keepCmds[m_nKeep++] = ID_SUPER_GEAR;

	m_nAnchors = 0;
	m_anchorCmds[m_nAnchors] = ID_DRAW_POINT; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndPointFlyout;
	m_anchorCmds[m_nAnchors] = ID_DRAW_LINE; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndLineFlyout;
	m_anchorCmds[m_nAnchors] = ID_DRAW_CIR_CEN; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndCircleFlyout;
	m_anchorCmds[m_nAnchors] = ID_DRAW_ARC_3P; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndArcFlyout;
	m_anchorCmds[m_nAnchors] = ID_DRAW_RECT; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndPolygonFlyout;
	m_anchorCmds[m_nAnchors] = ID_DIM_LINER; 
	m_anchorFlyouts[m_nAnchors++] = &m_wndDimensionFlyout;
//	m_anchorCmds[m_nAnchors] = ID_EDIT_FIL_ADJUST; 
//	m_anchorFlyouts[m_nAnchors++] = &m_wndEditFlyout;

	ReapplyFlyouts();
	TRACE(_T("[MainDraw] InitDrawFlyouts END\n"));
}

void CMyMainToolBar::InitWireFlyouts(CWnd* pParentFrame,  UINT uiBarId[10],  UINT uiToolbarId[10])
{
	TRACE(_T("[WireMain] InitWireFlyouts BEGIN (count=%d)\n"), GetCount());

	// Build the flyout sub-toolbars ONCE.
	// Insert group : IDR_WIRE_SUB      (= IDR_WIRE_INSERT commands)
	// Modify group : IDR_WIRE_MOD_SUB  (= IDR_WIRE_MODIFY commands)
	TRACE(_T("[WireMain] --- build INSERT flyout ---\n"));
	BuildFlyout(&m_wnd_Wire_make_Flyout, pParentFrame, uiBarId[0], uiToolbarId[0]);
	TRACE(_T("[WireMain] --- build MODIFY flyout ---\n"));
	BuildFlyout(&m_wnd_Wire_Ins_Flyout, pParentFrame, uiBarId[1], uiToolbarId[1]);
	TRACE(_T("[WireMain] --- build MODIFY flyout ---\n"));
	BuildFlyout(&m_wnd_Wire_Modi_Flyout, pParentFrame, uiBarId[2], uiToolbarId[2]);

	// Capture the config so it can be replayed after a toolbar reset.
	m_nKeep = 0;
	
	m_keepCmds[m_nKeep++] = ID_WIRE_MACH_SET;
	m_keepCmds[m_nKeep++] = ID_W_INS_TRY;
	m_keepCmds[m_nKeep++] = ID_W_MODI_REVERSE;
	m_nAnchors = 0;
	m_anchorCmds[m_nAnchors] = ID_WIRE_MACH_SET;
	m_anchorFlyouts[m_nAnchors++] = &m_wnd_Wire_make_Flyout;
	m_anchorCmds[m_nAnchors] = ID_W_INS_TRY;
	m_anchorFlyouts[m_nAnchors++] = &m_wnd_Wire_Ins_Flyout;
	m_anchorCmds[m_nAnchors] = ID_W_MODI_REVERSE;
	m_anchorFlyouts[m_nAnchors++] = &m_wnd_Wire_Modi_Flyout;

	ReapplyFlyouts();
	TRACE(_T("[WireMain] InitWireFlyouts END\n"));
}

// Trim the toolbar to the configured anchor/plain commands and turn each anchor
// back into a drop-down button.  Safe to call repeatedly (e.g. after MFC resets
// the toolbar to its resource default).  Does NOT recreate the flyouts.
void CMyMainToolBar::ReapplyFlyouts()
{
	TRACE(_T("[ReapplyFlyouts] called: m_nAnchors=%d count=%d\n"),
		  m_nAnchors, GetCount());
	if (m_nAnchors == 0) return;

	TRACE(_T("[MainToolBar] ReapplyFlyouts BEGIN (count=%d)\n"), GetCount());

	// GetCustomizeButton() returns CMFCCustomizeButton* (only forward-declared
	// here); compare as void* to identify the button without the full type.
	void* pCustomize = (void*)GetCustomizeButton();
	for (int i = GetCount() - 1; i >= 0; i--)
	{
		CMFCToolBarButton* pBtn = GetButton(i);
		if (pBtn == NULL)
			continue;
		if ((void*)pBtn == pCustomize)
			continue;                 // never remove the "Customize" (>>) button
		UINT id = pBtn->m_nID;
		bool bKeep = false;
		for (int k = 0; k < m_nKeep; k++)
			if (id == m_keepCmds[k]) { bKeep = true; break; }
		if (!bKeep)
			RemoveButton(i);
	}
	TRACE(_T("[MainToolBar] after trim: count=%d\n"), GetCount());

	for (int a = 0; a < m_nAnchors; a++)
		MakeFlyoutButton(m_anchorCmds[a], m_anchorFlyouts[a]);

	// Icon size 24x24.
	SetLockedSizes(CSize(31, 31), CSize(24, 24));

	if (GetSafeHwnd() != NULL)
		AdjustLayout();
	TRACE(_T("[MainToolBar] ReapplyFlyouts END\n"));

	// TEMP diagnostic (registry is reliable from this app): record the result
	// so a manual "Reset All" test can be inspected afterwards.
	{
		CStringA s;
		s.Format("count=%d", GetCount());
		for (int a = 0; a < m_nAnchors; a++)
		{
			int idx = CommandToIndex(m_anchorCmds[a]);
			CMFCToolBarButton* pb = (idx >= 0) ? GetButton(idx) : NULL;
			int isFly = (DYNAMIC_DOWNCAST(CMyFlyoutButton, pb) != NULL) ? 1 : 0;
			int flyCnt = (m_anchorFlyouts[a] != NULL) ? m_anchorFlyouts[a]->GetCount() : -1;
			CStringA t;
			t.Format(" | a%d cmd=%u idx=%d fly=%d flyCnt=%d", a, m_anchorCmds[a], idx, isFly, flyCnt);
			s += t;
		}
		HKEY hK;
		if (RegCreateKeyEx(HKEY_CURRENT_USER, _T("Software\\Worldtek\\MyCAM2\\Settings"),
			0, NULL, 0, KEY_SET_VALUE, NULL, &hK, NULL) == ERROR_SUCCESS)
		{
			CStringA name; name.Format("Reapply_%u", (unsigned) GetResourceID());
			RegSetValueExA(hK, name, 0, REG_SZ, (const BYTE*)(LPCSTR)s, s.GetLength() + 1);
			RegCloseKey(hK);
		}
	}
}

// Add every flyout sub-toolbar's commands to the Customize dialog's Commands
// page under lpszCategory, so commands that live only in a flyout can still be
// dragged onto toolbars / menus (with their icons).  Call before pDlg->Create().
void CMyMainToolBar::AddFlyoutCommandsToCustomize(CMFCToolBarsCustomizeDialog* pDlg, LPCTSTR lpszCategory)
{
	if (pDlg == NULL)
		return;
	for (int i = 0; i < m_nAnchors; i++)
	{
		if (m_anchorFlyouts[i] == NULL)
			continue;
		UINT uiResID = m_anchorFlyouts[i]->GetResourceID();
		if (uiResID != 0)
			pDlg->AddToolBar(lpszCategory, uiResID);
	}
}
