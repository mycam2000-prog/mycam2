// DwgProgressDlg.cpp - Circular progress dialog
// MyCAM2 / VS2010 / ASCII only

#include "stdafx.h"
#include "DwgProgressDlg.h"
#include <math.h>

#define TIMER_ID    501
#define TIMER_MS    30       // ~33fps
#define ANGLE_STEP  8        // degrees per frame
#define DLG_W       120
#define DLG_H       140
#define ARC_R       35       // circle radius
#define ARC_W       7        // arc stroke width

static const double PI = 3.14159265358979323846;

// ============================================================
BEGIN_MESSAGE_MAP(CDwgProgressDlg, CDialog)
    ON_WM_TIMER()
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

// ============================================================

CDwgProgressDlg::CDwgProgressDlg(CWnd* pParent)
    : CDialog()
    , m_angle(0)
    , m_nTimerID(0)
{
    // Create dialog on the fly (no resource needed)
}

CDwgProgressDlg::~CDwgProgressDlg()
{
    Stop();
}

void CDwgProgressDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

// ============================================================

void CDwgProgressDlg::Start()
{
    // Create as popup (no resource ID needed)
    BOOL ok = CreateEx(0,
        AfxRegisterWndClass(CS_HREDRAW|CS_VREDRAW,
            LoadCursor(NULL,IDC_ARROW),
            (HBRUSH)(COLOR_BTNFACE+1), NULL),
        L"DWG Converting...",
        WS_POPUP | WS_CAPTION,
        0, 0, DLG_W, DLG_H,
        AfxGetMainWnd()->GetSafeHwnd(), NULL);

    if (!ok) return;

    // Center on parent
    CWnd* pParent = AfxGetMainWnd();
    if (pParent) {
        CRect rcParent, rcSelf;
        pParent->GetWindowRect(&rcParent);
        GetWindowRect(&rcSelf);
        int x = rcParent.left + (rcParent.Width()  - rcSelf.Width())  / 2;
        int y = rcParent.top  + (rcParent.Height() - rcSelf.Height()) / 2;
        SetWindowPos(NULL, x, y, DLG_W, DLG_H,
                     SWP_NOZORDER | SWP_SHOWWINDOW);
    }

    m_angle    = 0;
    m_nTimerID = SetTimer(TIMER_ID, TIMER_MS, NULL);
}

void CDwgProgressDlg::Stop()
{
    if (m_nTimerID) {
        KillTimer(m_nTimerID);
        m_nTimerID = 0;
    }
    if (GetSafeHwnd())
        DestroyWindow();
}

// ============================================================

BOOL CDwgProgressDlg::OnInitDialog()
{
    // called if created via DoModal -- not used here
    return TRUE;
}

void CDwgProgressDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == TIMER_ID) {
        m_angle = (m_angle + ANGLE_STEP) % 360;
        Invalidate(FALSE);
        UpdateWindow();
    }
}

BOOL CDwgProgressDlg::OnEraseBkgnd(CDC* pDC)
{
    // Fill background
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(&rc, RGB(40, 40, 40));
    return TRUE;
}

void CDwgProgressDlg::OnPaint()
{
    CPaintDC dc(this);
    CRect rc;
    GetClientRect(&rc);

    // Off-screen buffer
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap bmp;
    bmp.CreateCompatibleBitmap(&dc, rc.Width(), rc.Height());
    CBitmap* pOldBmp = memDC.SelectObject(&bmp);

    // Background
    memDC.FillSolidRect(&rc, RGB(40, 40, 40));

    DrawCircularProgress(&memDC, rc);

    // Label
    memDC.SetBkMode(TRANSPARENT);
    memDC.SetTextColor(RGB(200, 200, 200));
    CFont font;
    font.CreateFont(13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    CFont* pOldFont = memDC.SelectObject(&font);

    CRect rcText(0, rc.Height() - 28, rc.Width(), rc.Height() - 8);
    memDC.DrawText(L"Converting...", &rcText,
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    memDC.SelectObject(pOldFont);
    dc.BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
    memDC.SelectObject(pOldBmp);
}

void CDwgProgressDlg::DrawCircularProgress(CDC* pDC, CRect rc)
{
    // Center of circle
    int cx = rc.Width()  / 2;
    int cy = (rc.Height() - 28) / 2;  // leave space for label

    // Draw background circle (dark gray)
    HPEN hPenBg  = CreatePen(PS_SOLID, ARC_W, RGB(70, 70, 70));
    HPEN hPenFg  = CreatePen(PS_SOLID, ARC_W, RGB(0, 174, 239));  // cyan
    HPEN hPenOld = (HPEN)SelectObject(pDC->m_hDC, hPenBg);

    // Draw full circle as background
    int r = ARC_R;
    // Simulate thick arc using polyline
    const int SEG = 72;
    POINT pts[SEG + 1];
    for (int i = 0; i <= SEG; ++i) {
        double a = 2.0 * PI * i / SEG;
        pts[i].x = cx + (int)(r * cos(a));
        pts[i].y = cy + (int)(r * sin(a));
    }
    SelectObject(pDC->m_hDC, hPenBg);
    Polyline(pDC->m_hDC, pts, SEG + 1);

    // Draw spinning arc (270 degrees, starting from m_angle)
    const int ARC_SPAN = 270;
    const int FG_SEG   = ARC_SPAN;
    POINT fgPts[FG_SEG + 1];
    double startRad = (m_angle - 90) * PI / 180.0;  // start from top

    for (int i = 0; i <= FG_SEG; ++i) {
        double a = startRad + (2.0 * PI * i / 360.0);
        // Fade: head is bright, tail is dim
        int alpha = 255 - (255 * i / FG_SEG);
        COLORREF col = RGB(0, (int)(174 * (255 - alpha) / 255 + alpha * 0 / 255),
                              (int)(239 * (255 - alpha) / 255 + alpha * 0 / 255));
        // Use individual segments for color fade
        if (i < FG_SEG) {
            HPEN hSeg = CreatePen(PS_SOLID, ARC_W,
                RGB(0,
                    (int)(174.0 * (FG_SEG - i) / FG_SEG),
                    (int)(239.0 * (FG_SEG - i) / FG_SEG)));
            SelectObject(pDC->m_hDC, hSeg);
            POINT seg[2];
            double a2 = startRad + (2.0 * PI * (i+1) / 360.0);
            seg[0].x = cx + (int)(r * cos(a));
            seg[0].y = cy + (int)(r * sin(a));
            seg[1].x = cx + (int)(r * cos(a2));
            seg[1].y = cy + (int)(r * sin(a2));
            Polyline(pDC->m_hDC, seg, 2);
            DeleteObject(hSeg);
        }
    }

    SelectObject(pDC->m_hDC, hPenOld);
    DeleteObject(hPenBg);
    DeleteObject(hPenFg);
}
