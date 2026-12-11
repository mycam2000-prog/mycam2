#pragma once

// MyMainToolBar.h
//
// A compact "main" drawing toolbar that inherits from CMyToolBar.
// It shows only three anchor buttons - Line, Circle and Text.
// The Line and Circle buttons are AutoCAD-style flyout buttons: clicking the
// drop-down arrow pops up a sub-toolbar that contains all commands of that
// group, while a plain click runs the default command of the group.
// The Text button has no flyout.
//
// Each flyout uses its own dedicated (packed) toolbar resource with a UNIQUE
// resource id (IDR_DRAW_LINE_SUB / IDR_DRAW_CIR_SUB).  A unique id is required
// so MFC can reconnect a drop-down button to the right flyout when it restores
// persisted toolbar state, and a packed bitmap makes the collapsed image line
// up with the default command without any manual image fix-ups.

#include "MyToolBar.h"
#include <afxdropdowntoolbar.h>

class CMFCToolBarsCustomizeDialog;   // fwd (customize dialog integration)


// CMyDropDownFrame : RecalcLayout 오버라이드로 N열 M행 크기 조정 + 듀얼 모니터 배치
class CMyDropDownFrame : public CMFCDropDownFrame
{
public:
    CMyDropDownFrame() : m_nMaxCols(0), m_nBtnW(31), m_nBtnH(31), m_pOwnerBar(NULL) {}

    void SetGrid(int nCols, int nBtnW = 31, int nBtnH = 31)
    { m_nMaxCols = nCols; m_nBtnW = nBtnW; m_nBtnH = nBtnH; }

    void SetParentButton(CMFCDropDownToolbarButton* p) { m_pParentBtn = p; }

    // Owning main toolbar (CMFCToolBarButton::m_pWndParent is protected and not
    // reachable from this frame class, so the anchor button passes it in).
    void SetOwnerBar(CMFCToolBar* p) { m_pOwnerBar = p; }

    // Lay the flyout out (grid when m_nMaxCols > 0, otherwise the stock single
    // line) and place it dual-monitor aware: clamp to the work area of the
    // monitor under the popup origin, flipping to the opposite side on overflow.
    virtual void RecalcLayout(BOOL bNotify = TRUE)
    {
        if (!::IsWindow(m_hWnd) || !::IsWindow(m_wndToolBar.m_hWnd))
            return;

        const int nBorderSize = 2;

        CMFCToolBar* pParentBar = m_pOwnerBar;
        BOOL bParentHorz = (pParentBar == NULL) ? TRUE : pParentBar->IsHorizontal();

        CSize size;
        if (m_nMaxCols > 0)
        {
            // Grid: force horizontal orientation and wrap after every
            // m_nMaxCols-th button (the stock flyout is a single column).
            DWORD dwStyle = m_wndToolBar.GetPaneStyle();
            dwStyle &= ~CBRS_ALIGN_ANY;
            dwStyle |= CBRS_ALIGN_TOP;          // == CBRS_ORIENT_HORZ
            m_wndToolBar.SetPaneStyle(dwStyle);

            int nTotal = m_wndToolBar.GetCount();
            int nBtnCount = 0;
            int i;
            for (i = 0; i < nTotal; i++)
            {
                CMFCToolBarButton* p = m_wndToolBar.GetButton(i);
                if (p == NULL)
                    continue;
                p->m_bWrap = FALSE;
                if ((p->m_nStyle & TBBS_SEPARATOR) == 0)
                    nBtnCount++;
            }
            int nSeen = 0;
            for (i = 0; i < nTotal; i++)
            {
                CMFCToolBarButton* p = m_wndToolBar.GetButton(i);
                if (p == NULL || (p->m_nStyle & TBBS_SEPARATOR))
                    continue;
                if (++nSeen % m_nMaxCols == 0 && nSeen < nBtnCount)
                    p->m_bWrap = TRUE;
            }

            // CalcSize(FALSE) == horizontal, honoring the wrap flags => grid.
            size = m_wndToolBar.CalcSize(FALSE);
        }
        else
        {
            // Stock single line, oriented like the parent bar.
            size = m_wndToolBar.CalcSize(bParentHorz);
        }
        size.cx += nBorderSize * 3;
        size.cy += nBorderSize * 3;

        // Work area of the monitor the ANCHOR BUTTON sits on, taken from the
        // button SCREEN rect (not the toolbar window).  In windowed mode the
        // app window can straddle two monitors, so the toolbar's dominant
        // monitor may differ from where the clicked button actually is; the
        // button screen position picks the correct monitor either way.
        CRect rectScreen;
        MONITORINFO mi;
        mi.cbSize = sizeof(MONITORINFO);
        HMONITOR hMon;
        if (m_pParentBtn != NULL && pParentBar != NULL && ::IsWindow(pParentBar->GetSafeHwnd()))
        {
            CRect rcBtn = m_pParentBtn->Rect();   // button rect in toolbar client
            pParentBar->ClientToScreen(&rcBtn);   // -> screen coordinates
            hMon = MonitorFromRect(&rcBtn, MONITOR_DEFAULTTONEAREST);
        }
        else
        {
            hMon = MonitorFromPoint(CPoint(m_x, m_y), MONITOR_DEFAULTTONEAREST);
        }
        if (GetMonitorInfo(hMon, &mi))
            rectScreen = mi.rcWork;
        else
            ::SystemParametersInfo(SPI_GETWORKAREA, 0, &rectScreen, 0);


        // Also keep the flyout inside the owning app window (when docked).  In
        // windowed mode the monitor has room to the right of / below the window,
        // so a monitor-only bound lets the popup spill outside the window; when
        // maximized the window and monitor coincide (why maximized looked fine).
        if (pParentBar != NULL && !pParentBar->IsFloating())
        {
            CWnd* pFrame = pParentBar->GetTopLevelFrame();
            if (pFrame != NULL && ::IsWindow(pFrame->GetSafeHwnd()))
            {
                CRect rcFrame, rcInt;
                pFrame->GetWindowRect(&rcFrame);
                rcInt.IntersectRect(rectScreen, rcFrame);
                if (!rcInt.IsRectEmpty())
                    rectScreen = rcInt;
            }
        }
        // Horizontal overflow: flip to the opposite side.
        if (m_x + size.cx > rectScreen.right)
        {
            if (pParentBar != NULL && !pParentBar->IsHorizontal())
            {
                // Parent bar docked vertically: drop the flyout to its left.
                CRect rectParent;
                pParentBar->GetWindowRect(rectParent);
                m_x = rectParent.left - size.cx;
            }
            else
            {
                // NOTE: rectScreen.right (absolute), not rectScreen.Width() -
                // the stock code uses Width(), which mis-places the popup on a
                // secondary monitor whose work area does not start at x = 0.
                m_x = rectScreen.right - size.cx - 1;
            }
        }
        if (m_x < rectScreen.left)
            m_x = rectScreen.left;

        // Vertical overflow: flip above the drop point / anchor button.
        if (m_y + size.cy > rectScreen.bottom)
        {
            m_y -= size.cy;
            if (m_pParentBtn != NULL)
                m_y -= m_pParentBtn->Rect().Height() + 4;
            if (m_y < rectScreen.top)
                m_y = rectScreen.top;
        }

        // Resizing the frame triggers OnSize -> m_wndToolBar OnSize ->
        // AdjustLocations(), which honors the wrap flags for the grid case.
        SetWindowPos(NULL, m_x, m_y, size.cx, size.cy,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }

    int m_nMaxCols, m_nBtnW, m_nBtnH;
    CMFCToolBar* m_pOwnerBar;
};


// CMyFlyoutButton
class CMyFlyoutButton : public CMFCDropDownToolbarButton
{
    DECLARE_SERIAL(CMyFlyoutButton)
public:
    CMyFlyoutButton() : m_nGridCols(0) {}
    CMyFlyoutButton(LPCTSTR lpszName, CMFCDropDownToolBar* pToolBar)
        : CMFCDropDownToolbarButton(lpszName, pToolBar), m_nGridCols(0) {}

    virtual void Serialize(CArchive& ar);

    void SetGrid(int nCols) { m_nGridCols = nCols; }

    // The base CMFCDropDownToolbarButton::DropDownToolbar is NOT virtual and
    // is reached through a non-virtual call inside the base OnClick, so the
    // grid DropDownToolbar override above can never run on its own.  Override
    // the (virtual) OnClick and route it to our DropDownToolbar instead.
    virtual BOOL OnClick(CWnd* pWnd, BOOL bDelay = TRUE);

    virtual BOOL DropDownToolbar(CWnd* pWnd)
    {
        if (m_pToolBar == NULL || m_pPopupMenu != NULL) return FALSE;
        if (pWnd == NULL) { pWnd = m_pWndParent; if (!pWnd) return FALSE; }

        CPoint pt;
        CMFCToolBar* pBar = DYNAMIC_DOWNCAST(CMFCToolBar, m_pWndParent);
        if (pBar && !pBar->IsHorizontal())
        { pt = CPoint(m_rect.right + 1, m_rect.top); pWnd->ClientToScreen(&pt); }
        else
        { pt = CPoint(m_rect.left - 1, m_rect.bottom); pWnd->ClientToScreen(&pt); }

        // Route every flyout (grid or plain) through CMyDropDownFrame so the
        // dual-monitor aware RecalcLayout above positions it correctly.
        CMyDropDownFrame* pFrame = new CMyDropDownFrame;
        pFrame->SetGrid(m_nGridCols);
        pFrame->SetParentButton(this);
        pFrame->SetOwnerBar(pBar);
        m_pPopupMenu = pFrame;
        return pFrame->Create(pWnd, pt.x, pt.y, m_pToolBar);
    }

    int m_nGridCols;
};


// CMyMainToolBar

class CMyMainToolBar : public CMyToolBar
{
	DECLARE_DYNAMIC(CMyMainToolBar)

public:
	CMyMainToolBar();
	virtual ~CMyMainToolBar();

	// Build the Line/Circle flyouts and reduce the main toolbar to the three
	// anchor buttons.  Call this after the toolbar has been created and
	// IDR_DRAW_256 has been loaded into it.  pParentFrame owns the flyout
	// sub-toolbars.
	void InitDrawFlyouts(CWnd* pParentFrame, UINT uiLineBarId[10]);

	// Wire "main" toolbar: two flyouts (IDR_WIRE_SUB = insert, IDR_WIRE_MOD_SUB
	// = modify).  Call after the toolbar was created and IDR_WIRE_MAIN loaded.
	void InitWireFlyouts(CWnd* pParentFrame,  UINT uiBarId[10],  UINT uiToolbarId[10]);
	void InitEditFlyouts(CWnd* pParentFrame, UINT uiLineBarId[10]);

	// Re-apply the flyout buttons after MFC has reset the toolbar to its
	// resource default (Customize -> "Reset All").  The flyout sub-toolbars are
	// NOT recreated - only the anchor buttons are turned back into drop-downs.
	void ReapplyFlyouts();

	// Register every flyout sub-toolbar's commands into the Customize dialog's
	// Commands page (category lpszCategory) so flyout-only icons are customizable.
	void AddFlyoutCommandsToCustomize(CMFCToolBarsCustomizeDialog* pDlg, LPCTSTR lpszCategory);

protected:
	// Two generic flyout sub-toolbars (reused for whichever main toolbar this
	// instance represents - draw: line/circle, wire: insert/modify).
	CMFCDropDownToolBar m_wndPointFlyout;
	CMFCDropDownToolBar m_wndLineFlyout;
	CMFCDropDownToolBar m_wndCircleFlyout;
	CMFCDropDownToolBar m_wndArcFlyout;
	CMFCDropDownToolBar m_wndPolygonFlyout;
	CMFCDropDownToolBar m_wndDimensionFlyout;

	CMFCDropDownToolBar m_wndFilletFlyout;
	CMFCDropDownToolBar m_wndTrimFlyout;
	CMFCDropDownToolBar m_wndExtendFlyout;
	CMFCDropDownToolBar m_wndCopyFlyout;

	CMFCDropDownToolBar m_wnd_Wire_make_Flyout;
	CMFCDropDownToolBar m_wnd_Wire_Ins_Flyout;
	CMFCDropDownToolBar m_wnd_Wire_Modi_Flyout;

	// Flyout configuration captured by InitDrawFlyouts/InitWireFlyouts and
	// replayed by ReapplyFlyouts().
	UINT                 m_keepCmds[10];      // commands to keep after a reset
	int                  m_nKeep;
	UINT                 m_anchorCmds[8];    // commands turned into drop-downs
	CMFCDropDownToolBar* m_anchorFlyouts[8];
	int                  m_nAnchors;

	// Create pFlyout (as a locked drop-down toolbar) and load its dedicated
	// packed toolbar resource uiToolbarResID.
	static void BuildFlyout(CMFCDropDownToolBar* pFlyout, CWnd* pParentFrame,
		UINT uiBarId, UINT uiToolbarResID);

	// Replace the button that currently carries command uiCmd on this toolbar
	// with a drop-down button that opens pFlyout.
	void MakeFlyoutButton(UINT uiCmd, CMFCDropDownToolBar* pFlyout);

	DECLARE_MESSAGE_MAP()
};
