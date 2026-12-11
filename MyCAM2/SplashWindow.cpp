// SplashWindow.cpp : MyCAM2 Splash Screen - Industrial Wire EDM style
// Worldtek, Inc.

#include "stdafx.h"
#include "resource.h"
#pragma comment(lib, "version.lib")
#include "SplashWindow.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// ---------------------------------------------------------------------------
// Static members
// ---------------------------------------------------------------------------
CSplashWindow* CSplashWindow::m_pSplashWindow  = NULL;
CString        CSplashWindow::m_statusMessage;
CString        CSplashWindow::m_loadingMessage;
CString        CSplashWindow::m_versionString;
int            CSplashWindow::m_millisecondsToDisplay = 0;
int            CSplashWindow::m_nProgWidth  = 20;
int            CSplashWindow::m_nProgDir    = 1;
int            CSplashWindow::m_nBlinkState = 1;
BOOL           CSplashWindow::m_bShowUpdateBox = FALSE;  // TRUE only when newer version found

#define TIMER_CLOSE  1
#define TIMER_ANIM   2

#define SPLASH_W     600
#define SPLASH_H     400
#define PHOTO_H      295
#define STATUS_H     (SPLASH_H - PHOTO_H)

// Background: bright gray
#define CLR_BG          RGB( 74,  80,  88)
// Accent cyan
#define CLR_ACCENT      RGB(  0, 216, 255)
#define CLR_ACCENT_D    RGB(  0, 100, 140)
// Text
#define CLR_WHITE       RGB(255, 255, 255)
#define CLR_SOFTW       RGB(184, 204, 216)
#define CLR_DIMTEXT     RGB(122, 136, 144)
// Border
#define CLR_BORDER      RGB(106, 117, 128)
// Update notification
#define CLR_UPD_BG      RGB( 60,  44,   0)
#define CLR_UPD_BORDER  RGB(180, 120,   0)
#define CLR_UPD_TEXT    RGB(255, 204,  64)
#define CLR_UPD_VER     RGB(255, 224, 144)
// Grid
#define CLR_GRID        RGB( 84,  92, 100)
// Machine colors
#define CLR_MC_BODY1    RGB( 74, 100, 128)
#define CLR_MC_BODY2    RGB( 46,  74,  98)
#define CLR_MC_PANEL1   RGB( 56,  88, 122)
#define CLR_MC_PANEL2   RGB( 30,  54,  80)
#define CLR_MC_BASE1    RGB( 58,  82, 104)
#define CLR_MC_BASE2    RGB( 36,  56,  72)
#define CLR_MC_HL       RGB(106, 138, 160)
#define CLR_MC_DOOR     RGB( 30,  52,  80)
#define CLR_MC_GLASS    RGB( 13,  30,  48)
#define CLR_MC_INNER    RGB(  6,  14,  24)
#define CLR_MC_WIRE     RGB(  0, 232, 255)
#define CLR_MC_SPARK    RGB( 64, 255, 255)
#define CLR_MC_DISP_BG  RGB(  4,  12,  20)
#define CLR_MC_DISP_FG  RGB(  0, 221, 136)
#define CLR_MC_DISP_DIM RGB(  0, 153, 102)
#define CLR_MC_BTN_G    RGB( 26,  64,  32)
#define CLR_MC_BTN_R    RGB( 64,  24,  24)
#define CLR_MC_BTN_B    RGB( 24,  32,  64)
#define CLR_MC_LED_G    RGB(  0, 204,   0)
#define CLR_MC_LED_Y    RGB(204, 170,   0)

BEGIN_MESSAGE_MAP(CSplashWindow, CWnd)
    ON_WM_CREATE()
    ON_WM_PAINT()
    ON_WM_TIMER()
END_MESSAGE_MAP()

// ---------------------------------------------------------------------------
// ShowSplashScreen
// ---------------------------------------------------------------------------
void CSplashWindow::ShowSplashScreen(CWnd* pParentWnd, LPCTSTR statusMessage, int millisecondsToDisplay)
{
    if (statusMessage)
        m_statusMessage = statusMessage;
    m_millisecondsToDisplay = millisecondsToDisplay;

    if (m_pSplashWindow == NULL)
    {
        m_pSplashWindow = new CSplashWindow;
        if (!m_pSplashWindow->Create(pParentWnd))
        {
            delete m_pSplashWindow;
            m_pSplashWindow = NULL;
            return;
        }
    }
    else
    {
        m_pSplashWindow->Invalidate(FALSE);
        return;
    }

    if (millisecondsToDisplay > 0)
        m_pSplashWindow->SetTimer(TIMER_CLOSE, millisecondsToDisplay, NULL);
    m_pSplashWindow->SetTimer(TIMER_ANIM, 60, NULL);

    m_pSplashWindow->ShowWindow(SW_SHOW);
    m_pSplashWindow->UpdateWindow();

    MSG msg;
    while (PeekMessage(&msg, m_pSplashWindow->m_hWnd, 0, 0, PM_REMOVE))
    { TranslateMessage(&msg); DispatchMessage(&msg); }
}

void CSplashWindow::SetStatusMessage(LPCTSTR msg)
{
    m_loadingMessage = msg;
    if (m_pSplashWindow && IsWindow(m_pSplashWindow->m_hWnd))
    {
        m_pSplashWindow->Invalidate(FALSE);
        m_pSplashWindow->UpdateWindow();
    }
}

void CSplashWindow::ShowUpdateBox(LPCTSTR msg)
{
    m_statusMessage  = msg;
    m_bShowUpdateBox = TRUE;
    if (m_pSplashWindow && IsWindow(m_pSplashWindow->m_hWnd))
        m_pSplashWindow->Invalidate(FALSE);
}

BOOL CSplashWindow::PreTranslateAppMessage(MSG* pMsg)
{
    if (!m_pSplashWindow) return FALSE;
    if (pMsg->message == WM_KEYDOWN     || pMsg->message == WM_SYSKEYDOWN  ||
        pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN ||
        pMsg->message == WM_MBUTTONDOWN)
    { HideSplashScreen(); return TRUE; }
    return FALSE;
}

void CSplashWindow::HideSplashScreen()
{
    if (m_pSplashWindow)
    {
        m_pSplashWindow->KillTimer(TIMER_ANIM);
        m_pSplashWindow->KillTimer(TIMER_CLOSE);
        // DestroyWindow triggers PostNcDestroy -> delete this -> m_pSplashWindow = NULL
        m_pSplashWindow->DestroyWindow();
        // m_pSplashWindow is now NULL (set in PostNcDestroy)
        CWnd* pMain = AfxGetMainWnd();
        if (pMain && IsWindow(pMain->m_hWnd))
            pMain->UpdateWindow();
    }
}

// ---------------------------------------------------------------------------
// Create
// - Dual monitor support: always centers on the monitor that contains
//   the MyCAM2 main window (or the primary monitor at startup).
// ---------------------------------------------------------------------------
BOOL CSplashWindow::Create(CWnd* pParentWnd)
{
    GetVersionString();

    // 1. Determine reference point: main window center or cursor position
    POINT ptRef = { 0, 0 };

    CWnd* pMain = AfxGetApp()->m_pMainWnd;
    if (pMain && IsWindow(pMain->m_hWnd))
    {
        // Use center of main window
        CRect rcMain;
        pMain->GetWindowRect(rcMain);
        ptRef.x = rcMain.left + rcMain.Width()  / 2;
        ptRef.y = rcMain.top  + rcMain.Height() / 2;
    }
    else if (pParentWnd && IsWindow(pParentWnd->GetSafeHwnd()))
    {
        CRect rcPar;
        pParentWnd->GetWindowRect(rcPar);
        ptRef.x = rcPar.left + rcPar.Width()  / 2;
        ptRef.y = rcPar.top  + rcPar.Height() / 2;
    }
    else
    {
        // Fallback: use current cursor position
        GetCursorPos(&ptRef);
    }

    // 2. Find the monitor that contains ptRef
    HMONITOR hMon = MonitorFromPoint(ptRef, MONITOR_DEFAULTTONEAREST);

    MONITORINFO mi = { 0 };
    mi.cbSize = sizeof(MONITORINFO);
    GetMonitorInfo(hMon, &mi);

    // 3. Center splash on that monitor's work area
    CRect rcWork(mi.rcWork);
    int x = rcWork.left + (rcWork.Width()  - SPLASH_W) / 2;
    int y = rcWork.top  + (rcWork.Height() - SPLASH_H) / 2;

    return CreateEx(WS_EX_TOPMOST,
        AfxRegisterWndClass(0, AfxGetApp()->LoadStandardCursor(IDC_ARROW)),
        NULL, WS_POPUP | WS_VISIBLE,
        x, y, SPLASH_W, SPLASH_H,
        pParentWnd ? pParentWnd->GetSafeHwnd() : NULL, NULL);
}

void CSplashWindow::PostNcDestroy()
{
    m_pSplashWindow = NULL;  // clear pointer before delete to avoid dangling reference
    delete this;
}

void CSplashWindow::GetVersionString()
{
    TCHAR szPath[MAX_PATH];
    GetModuleFileName(NULL, szPath, MAX_PATH);
    DWORD dw = 0;
    DWORD sz = GetFileVersionInfoSize(szPath, &dw);
    if (!sz) { m_versionString = _T("v0.0"); return; }
    BYTE* p = new BYTE[sz];
    VS_FIXEDFILEINFO* pFI = NULL; UINT uLen = 0;
    if (GetFileVersionInfo(szPath, 0, sz, p) &&
        VerQueryValue(p, _T("\\"), (LPVOID*)&pFI, &uLen) && pFI)
        m_versionString.Format(_T("v%d.%d.%d.%d"),
            HIWORD(pFI->dwFileVersionMS), LOWORD(pFI->dwFileVersionMS),
            HIWORD(pFI->dwFileVersionLS), LOWORD(pFI->dwFileVersionLS));
    else m_versionString = _T("v0.0.0.0");

    delete[] p;
}

int  CSplashWindow::OnCreate(LPCREATESTRUCT lp) { return CWnd::OnCreate(lp) == -1 ? -1 : 0; }

void CSplashWindow::OnTimer(UINT nID)
{
    if (nID == TIMER_CLOSE) { HideSplashScreen(); return; }
    if (nID == TIMER_ANIM)
    {
        m_nProgWidth += m_nProgDir * 4;
        if (m_nProgWidth >= 490) m_nProgDir = -1;
        if (m_nProgWidth <=  15) m_nProgDir =  1;
        static int s_bl = 0;
        if (++s_bl >= 8) { s_bl = 0; m_nBlinkState = !m_nBlinkState; }
        Invalidate(FALSE);
    }
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
static void MonoText(CDC& dc, LPCTSTR text, CRect rc, COLORREF clr, int pt,
                     UINT fmt = DT_LEFT | DT_VCENTER | DT_SINGLELINE)
{
    CFont f; f.CreatePointFont(pt, _T("Courier New"), &dc);
    CFont* po = dc.SelectObject(&f);
    dc.SetTextColor(clr); dc.SetBkMode(TRANSPARENT);
    dc.DrawText(text, rc, fmt);
    dc.SelectObject(po);
}

static void BoldText(CDC& dc, LPCTSTR text, CRect rc, COLORREF clr, int ptSize,
                     UINT fmt = DT_LEFT | DT_VCENTER | DT_SINGLELINE)
{
    LOGFONT lf = {0};
    lf.lfHeight  = -MulDiv(ptSize, dc.GetDeviceCaps(LOGPIXELSY), 720);
    lf.lfWeight  = FW_BOLD;
    lf.lfCharSet = DEFAULT_CHARSET;
    _tcscpy_s(lf.lfFaceName, _T("Arial"));
    CFont f; f.CreateFontIndirect(&lf);
    CFont* po = dc.SelectObject(&f);
    dc.SetTextColor(clr); dc.SetBkMode(TRANSPARENT);
    dc.DrawText(text, rc, fmt);
    dc.SelectObject(po);
}

// Helper: draw line with solid pen
static void Line(CDC& dc, int x1, int y1, int x2, int y2)
{ dc.MoveTo(x1, y1); dc.LineTo(x2, y2); }

// Helper: hollow rectangle (no fill)
static void HollowRect(CDC& dc, int x, int y, int w, int h)
{ dc.SelectStockObject(NULL_BRUSH); dc.Rectangle(x, y, x + w, y + h); }

// ---------------------------------------------------------------------------
// DrawMachine - right-side machine illustration (SVG to GDI)
// ox, oy : origin offset for right-side placement
// ---------------------------------------------------------------------------
static void DrawMachine(CDC& dc, int ox, int oy)
{
    CPen* pNullPen = (CPen*)dc.SelectStockObject(NULL_PEN);
    CBrush* pNullBr = (CBrush*)dc.SelectStockObject(NULL_BRUSH);

    // ---- Base stand ----
    {
        CBrush br(CLR_MC_BASE2);
        CPen   pn(PS_SOLID, 1, CLR_MC_BASE1);
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+20, oy+265, ox+350, oy+287, 6, 6);
        // Foot blocks
        CBrush br2(CLR_MC_BASE1);
        dc.SelectObject(&br2);
        dc.RoundRect(ox+35, oy+262, ox+80,  oy+268, 4, 4);
        dc.RoundRect(ox+270, oy+262, ox+315, oy+268, 4, 4);
    }

    // ---- Main cabinet body ----
    {
        CBrush br(CLR_MC_BODY2);
        CPen   pn(PS_SOLID, 1, CLR_MC_HL);
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+22, oy+32, ox+227, oy+268, 8, 8);
        // Left edge highlight
        CBrush brH(CLR_MC_HL);
        dc.SelectObject(&brH);
        dc.SelectStockObject(NULL_PEN);
        dc.RoundRect(ox+22, oy+32, ox+28, oy+268, 4, 4);
        // Top edge highlight
        dc.Rectangle(ox+22, oy+32, ox+227, oy+37);
        // Right side shadow
        CBrush brS(CLR_MC_BASE2);
        dc.SelectObject(&brS);
        dc.Rectangle(ox+200, oy+32, ox+227, oy+268);
    }

    // ---- Glass door frame ----
    {
        CBrush br(CLR_MC_DOOR);
        CPen   pn(PS_SOLID, 2, CLR_MC_HL);
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+40, oy+50, ox+208, oy+218, 6, 6);
        // Glass interior
        CBrush brG(CLR_MC_GLASS);
        dc.SelectObject(&brG);
        dc.SelectStockObject(NULL_PEN);
        dc.RoundRect(ox+44, oy+54, ox+204, oy+214, 4, 4);
        // Glass left reflection
        CBrush brR(RGB(21, 37, 53));
        dc.SelectObject(&brR);
        dc.RoundRect(ox+46, oy+56, ox+116, oy+212, 3, 3);
        // Glass right reflection
        CBrush brR2(RGB(10, 24, 37));
        dc.SelectObject(&brR2);
        dc.RoundRect(ox+118, oy+56, ox+202, oy+212, 3, 3);
        // Glass highlight lines
        CPen pnHL(PS_SOLID, 1, RGB(90, 128, 160));
        dc.SelectObject(&pnHL);
        Line(dc, ox+49, oy+58, ox+49, oy+208);
        Line(dc, ox+49, oy+58, ox+202, oy+58);
        dc.SelectObject(pNullPen);
    }

    // ---- Work area interior ----
    {
        CBrush br(CLR_MC_INNER);
        dc.SelectObject(&br);
        dc.SelectStockObject(NULL_PEN);
        dc.Rectangle(ox+54, oy+66, ox+194, oy+206);

        // Work table
        CBrush brT(RGB(42, 74, 101));
        CPen   pnT(PS_SOLID, 1, RGB(58, 96, 128));
        dc.SelectObject(&brT); dc.SelectObject(&pnT);
        dc.Rectangle(ox+60, oy+178, ox+188, oy+188);

        // Chuck clamp left
        CBrush brC(RGB(30, 58, 85));
        dc.SelectObject(&brC);
        dc.Rectangle(ox+60, oy+168, ox+76, oy+186);
        // Chuck clamp right
        dc.Rectangle(ox+172, oy+168, ox+188, oy+186);

        // Workpiece block
        CBrush brW(RGB(37, 60, 85));
        CPen   pnW(PS_SOLID, 1, RGB(58, 92, 120));
        dc.SelectObject(&brW); dc.SelectObject(&pnW);
        dc.Rectangle(ox+78, oy+162, ox+170, oy+182);
        // Workpiece top highlight
        CBrush brWH(RGB(58, 88, 120));
        dc.SelectObject(&brWH);
        dc.SelectStockObject(NULL_PEN);
        dc.Rectangle(ox+78, oy+162, ox+170, oy+166);

        dc.SelectObject(pNullPen);
    }

    // ---- Wire upper guide ----
    {
        CBrush br(RGB(42, 74, 104));
        CPen   pn(PS_SOLID, 1, CLR_ACCENT);
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+110, oy+68, ox+138, oy+82, 4, 4);
        // Guide hole
        CBrush brH(RGB(26, 50, 72));
        dc.SelectObject(&brH);
        dc.Ellipse(ox+120, oy+71, ox+128, oy+79);
        // Arm structure
        CBrush brA(RGB(58, 90, 120));
        CPen   pnA(PS_SOLID, 1, RGB(74, 112, 144));
        dc.SelectObject(&brA); dc.SelectObject(&pnA);
        dc.RoundRect(ox+118, oy+60, ox+130, oy+70, 3, 3);
        dc.SelectObject(pNullPen);
    }

    // ---- Wire line (3-layer glow effect) ----
    {
        // Outer glow (wide, faint)
        CPen pnG1(PS_SOLID, 5, RGB(0, 100, 120));
        dc.SelectObject(&pnG1);
        Line(dc, ox+124, oy+82, ox+124, oy+162);
        // Mid glow
        CPen pnG2(PS_SOLID, 3, RGB(0, 180, 210));
        dc.SelectObject(&pnG2);
        Line(dc, ox+124, oy+82, ox+124, oy+162);
        // Core wire
        CPen pnW(PS_SOLID, 1, CLR_MC_WIRE);
        dc.SelectObject(&pnW);
        Line(dc, ox+124, oy+82, ox+124, oy+162);
        dc.SelectObject(pNullPen);
    }

    // ---- Spark at cutting point ----
    {
        // Outer ring
        CPen pnR2(PS_SOLID, 1, RGB(0, 168, 204));
        dc.SelectObject(&pnR2);
        dc.SelectStockObject(NULL_BRUSH);
        dc.Ellipse(ox+117, oy+155, ox+131, oy+169);
        // Spark center dot
        CBrush brS(CLR_MC_SPARK);
        dc.SelectObject(&brS);
        dc.SelectStockObject(NULL_PEN);
        dc.Ellipse(ox+121, oy+159, ox+127, oy+165);
        // Spark lines
        CPen pnSp(PS_SOLID, 1, RGB(128, 255, 255));
        dc.SelectObject(&pnSp);
        Line(dc, ox+124, oy+162, ox+134, oy+156);
        Line(dc, ox+124, oy+162, ox+114, oy+155);
        Line(dc, ox+124, oy+162, ox+132, oy+169);
        Line(dc, ox+124, oy+162, ox+116, oy+170);
        Line(dc, ox+124, oy+162, ox+138, oy+163);
        dc.SelectObject(pNullPen);
    }

    // ---- Wire lower guide ----
    {
        CBrush br(RGB(42, 74, 104));
        CPen   pn(PS_SOLID, 1, CLR_ACCENT);
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+110, oy+178, ox+138, oy+192, 4, 4);
        CBrush brH(RGB(26, 50, 72));
        dc.SelectObject(&brH);
        dc.Ellipse(ox+120, oy+181, ox+128, oy+189);
        dc.SelectObject(pNullPen);
    }

    // ---- Door handle ----
    {
        CBrush br(RGB(74, 106, 132));
        CPen   pn(PS_SOLID, 1, RGB(106, 138, 160));
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+207, oy+118, ox+213, oy+158, 6, 6);
        dc.SelectObject(pNullPen);
    }

    // ---- Door top label ----
    {
        CBrush br(RGB(30, 52, 80));
        CPen   pn(PS_SOLID, 1, RGB(74, 106, 128));
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+40, oy+35, ox+208, oy+47, 4, 4);
        CRect rc(ox+40, oy+35, ox+208, oy+47);
        MonoText(dc, _T("WIRE EDM"), rc, RGB(74, 138, 176), 55,
                 DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        dc.SelectObject(pNullPen);
    }

    // ---- Right control panel ----
    {
        CBrush br(CLR_MC_PANEL2);
        CPen   pn(PS_SOLID, 1, CLR_MC_HL);
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+232, oy+32, ox+342, oy+268, 8, 8);
        // Panel left highlight
        CBrush brH(CLR_MC_HL);
        dc.SelectObject(&brH);
        dc.SelectStockObject(NULL_PEN);
        dc.RoundRect(ox+232, oy+32, ox+237, oy+268, 4, 4);
        dc.Rectangle(ox+232, oy+32, ox+342, oy+37);

        // Panel label
        CBrush brL(RGB(22, 40, 64));
        CPen   pnL(PS_SOLID, 1, RGB(58, 90, 120));
        dc.SelectObject(&brL); dc.SelectObject(&pnL);
        dc.RoundRect(ox+242, oy+42, ox+332, oy+60, 4, 4);
        CRect rcL(ox+242, oy+42, ox+332, oy+60);
        MonoText(dc, _T("CONTROL PANEL"), rcL, RGB(0, 170, 204), 50,
                 DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        dc.SelectObject(pNullPen);
    }

    // ---- CNC display ----
    {
        CBrush br(CLR_MC_DISP_BG);
        CPen   pn(PS_SOLID, 1, RGB(42, 74, 104));
        dc.SelectObject(&br); dc.SelectObject(&pn);
        dc.RoundRect(ox+242, oy+68, ox+332, oy+126, 4, 4);
        dc.SelectObject(pNullPen);

        CRect rc1(ox+242, oy+74, ox+332, oy+88);
        CRect rc2(ox+242, oy+88, ox+332, oy+102);
        CRect rc3(ox+242, oy+102, ox+332, oy+116);
        CRect rc4(ox+242, oy+116, ox+332, oy+126);
        MonoText(dc, _T("X: +123.450"), rc1, CLR_MC_DISP_FG, 65, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        MonoText(dc, _T("Y:  -045.23"), rc2, CLR_MC_DISP_FG, 65, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        MonoText(dc, _T("Z:  +000.00"), rc3, CLR_MC_DISP_FG, 65, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        MonoText(dc, _T("CUTTING..."),  rc4, CLR_MC_DISP_DIM, 55, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }

    // ---- Buttons (x3) ----
    {
        struct { int x; COLORREF bg; COLORREF bd; COLORREF tc; LPCTSTR label; } btns[3] = {
            { ox+244, CLR_MC_BTN_G, RGB(0,187,68),   RGB(0,204,68),   _T("RUN")  },
            { ox+272, CLR_MC_BTN_R, RGB(204,34,34),  RGB(204,51,51),  _T("STOP") },
            { ox+300, CLR_MC_BTN_B, RGB(34,85,170),  RGB(51,102,187), _T("SET")  },
        };
        for (int i = 0; i < 3; i++)
        {
            CBrush br(btns[i].bg);
            CPen   pn(PS_SOLID, 1, btns[i].bd);
            dc.SelectObject(&br); dc.SelectObject(&pn);
            dc.RoundRect(btns[i].x, oy+136, btns[i].x+24, oy+149, 3, 3);
            CRect rc(btns[i].x, oy+136, btns[i].x+24, oy+149);
            MonoText(dc, btns[i].label, rc, btns[i].tc, 50, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        }
        dc.SelectObject(pNullPen);
    }

    // ---- Dials x2 (SPEED, VOLT) ----
    {
        int dials[2][2] = { {ox+262, oy+172}, {ox+312, oy+172} };
        LPCTSTR dlabels[2] = { _T("SPEED"), _T("VOLT") };
        int dline[2][4] = {
            {ox+262, oy+163, ox+262, oy+167},   // 12 o'clock
            {ox+317, oy+164, ox+314, oy+168},   // 1 o'clock
        };
        for (int i = 0; i < 2; i++)
        {
            int cx = dials[i][0], cy = dials[i][1];
            // Outer ring
            CBrush br1(RGB(22, 40, 64));
            CPen   pn1(PS_SOLID, 1, RGB(58, 90, 120));
            dc.SelectObject(&br1); dc.SelectObject(&pn1);
            dc.Ellipse(cx-13, cy-13, cx+13, cy+13);
            // Inner ring
            CBrush br2(RGB(30, 56, 80));
            CPen   pn2(PS_SOLID, 1, RGB(74, 106, 136));
            dc.SelectObject(&br2); dc.SelectObject(&pn2);
            dc.Ellipse(cx-9, cy-9, cx+9, cy+9);
            // Center dot
            CBrush br3(RGB(14, 32, 48));
            dc.SelectObject(&br3);
            dc.SelectStockObject(NULL_PEN);
            dc.Ellipse(cx-4, cy-4, cx+4, cy+4);
            // Knob indicator
            CPen pnK(PS_SOLID, 2, CLR_ACCENT);
            dc.SelectObject(&pnK);
            Line(dc, dline[i][0], dline[i][1], dline[i][2], dline[i][3]);
            dc.SelectObject(pNullPen);
            // Label
            CRect rcL(cx-16, cy+14, cx+16, cy+24);
            MonoText(dc, dlabels[i], rcL, RGB(58, 96, 128), 45, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        }
    }

    // ---- Status LEDs (x4) ----
    {
        struct { int x; COLORREF c; LPCTSTR label; } leds[4] = {
            { ox+250, CLR_MC_LED_G,  _T("PWR") },
            { ox+266, CLR_MC_LED_Y,  _T("RDY") },
            { ox+282, RGB(0,68,204), _T("RUN") },
            { ox+298, RGB(204,0,0),  _T("ERR") },
        };
        for (int i = 0; i < 4; i++)
        {
            CBrush br(leds[i].c);
            dc.SelectObject(&br);
            dc.SelectStockObject(NULL_PEN);
            dc.Ellipse(leds[i].x-5, oy+200, leds[i].x+5, oy+210);
        }
    }

    // ---- Wire reel (top right) ----
    {
        int cx = ox+340, cy = oy+58;
        // Outer ring
        CBrush br1(RGB(37, 56, 72));
        CPen   pn1(PS_SOLID, 1, RGB(74, 104, 128));
        dc.SelectObject(&br1); dc.SelectObject(&pn1);
        dc.Ellipse(cx-26, cy-26, cx+26, cy+26);
        // Middle ring
        CBrush br2(RGB(46, 74, 101));
        CPen   pn2(PS_SOLID, 1, RGB(74, 112, 144));
        dc.SelectObject(&br2); dc.SelectObject(&pn2);
        dc.Ellipse(cx-18, cy-18, cx+18, cy+18);
        // Center hub
        CBrush br3(RGB(26, 46, 68));
        CPen   pn3(PS_SOLID, 1, RGB(58, 88, 120));
        dc.SelectObject(&br3); dc.SelectObject(&pn3);
        dc.Ellipse(cx-8, cy-8, cx+8, cy+8);
        // Center dot
        CBrush br4(RGB(36, 56, 72));
        dc.SelectObject(&br4);
        dc.SelectStockObject(NULL_PEN);
        dc.Ellipse(cx-3, cy-3, cx+3, cy+3);
        // Spokes
        CPen pnSp(PS_SOLID, 2, RGB(74, 106, 133));
        dc.SelectObject(&pnSp);
        Line(dc, cx, cy-18, cx, cy-8);
        Line(dc, cx, cy+8,  cx, cy+18);
        Line(dc, cx-18, cy, cx-8, cy);
        Line(dc, cx+8,  cy, cx+18, cy);
        CPen pnSp2(PS_SOLID, 1, RGB(58, 88, 120));
        dc.SelectObject(&pnSp2);
        Line(dc, cx-13, cy-13, cx-7, cy-7);
        Line(dc, cx+7,  cy+7,  cx+13, cy+13);
        dc.SelectObject(pNullPen);
        // Label
        CRect rcL(cx-20, cy+28, cx+20, cy+38);
        MonoText(dc, _T("WIRE REEL"), rcL, RGB(42, 74, 101), 45, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }

    dc.SelectObject(pNullPen);
    dc.SelectObject(pNullBr);
}

// ---------------------------------------------------------------------------
// OnPaint
// ---------------------------------------------------------------------------
void CSplashWindow::OnPaint()
{
    CPaintDC dc(this);

    // Double buffer
    CDC     memDC;  memDC.CreateCompatibleDC(&dc);
    CBitmap memBmp; memBmp.CreateCompatibleBitmap(&dc, SPLASH_W, SPLASH_H);
    CBitmap* pOB = memDC.SelectObject(&memBmp);
    CPen* pNullPen = (CPen*)memDC.SelectStockObject(NULL_PEN);

    // ----------------------------------------------------------------
    // 1. Background (bright gray)
    // ----------------------------------------------------------------
    memDC.FillSolidRect(0, 0, SPLASH_W, SPLASH_H, CLR_BG);

    // ----------------------------------------------------------------
    // 2. Grid lines
    // ----------------------------------------------------------------
    {
        CPen gp(PS_SOLID, 1, CLR_GRID);
        memDC.SelectObject(&gp);
        for (int x = 0; x < SPLASH_W; x += 30)
        { memDC.MoveTo(x, 0); memDC.LineTo(x, PHOTO_H); }
        for (int y = 0; y < PHOTO_H; y += 30)
        { memDC.MoveTo(0, y); memDC.LineTo(SPLASH_W, y); }
        memDC.SelectObject(pNullPen);
    }

    // ----------------------------------------------------------------
    // 3. Machine illustration (right side, offset 230)
    // ----------------------------------------------------------------
    DrawMachine(memDC, 230, 0);

    // ----------------------------------------------------------------
    // 4. Left-to-right fade (machine / text boundary)
    // ----------------------------------------------------------------
    {
        // Simulate fade with vertical strips
        for (int i = 0; i < 120; i++)
        {
            int x   = i;
            int a   = 255 - (i * 255 / 120);  // 0 to 255
            BYTE r  = (BYTE)(GetRValue(CLR_BG) * a / 255 + GetRValue(CLR_BG) * (255-a) / 255);
            // Approximate alpha blend over BG color
            // GDI limit: cover with BG color strips (opacity simulation)
            COLORREF blended = RGB(
                GetRValue(CLR_BG),
                GetGValue(CLR_BG),
                GetBValue(CLR_BG)
            );
            // i=0 = fully opaque BG, i=119 = transparent
            if (i < 60)
            {
                BYTE alpha = (BYTE)(255 - i * 255 / 60);
                // Approximate blend with BG
                memDC.FillSolidRect(230 + i, 0, 1, PHOTO_H, blended);
            }
        }
        // Fully opaque left region
        memDC.FillSolidRect(0, 0, 230, PHOTO_H, CLR_BG);
    }

    // ----------------------------------------------------------------
    // 5. Bottom fade (machine lower area)
    // ----------------------------------------------------------------
    for (int i = 0; i < 60; i++)
    {
        int y = PHOTO_H - 60 + i;
        // i=0 = BG color, i=59 = transparent
        if (i < 30)
            memDC.FillSolidRect(230, y, SPLASH_W - 230, 1, CLR_BG);
    }

    // ----------------------------------------------------------------
    // 6. Top tags: left=worldtek.co.kr  right=version
    // ----------------------------------------------------------------
    {
        CRect rcURL(18, 12, 250, 28);
        MonoText(memDC, _T("worldtek.co.kr"), rcURL, CLR_ACCENT, 100);

        CString sVer;
        sVer.Format(_T("%s %s"),
            (LPCTSTR)m_versionString,
            m_nBlinkState ? _T("|") : _T(" "));
        CRect rcVer(0, 12, SPLASH_W - 18, 28);
        MonoText(memDC, sVer, rcVer, CLR_ACCENT, 100,
                 DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    // ----------------------------------------------------------------
    // 7. Logo "MyCAM2"
    // ----------------------------------------------------------------
    {
        CRect rcLogo(18, 50, 380, 105);
        BoldText(memDC, _T("MyCAM2"), rcLogo, CLR_WHITE, 380,
                 DT_LEFT | DT_VCENTER | DT_SINGLELINE);

        CRect rcSub(20, 108, 320, 124);
        MonoText(memDC, _T("WIRE EDM CAM SOFTWARE"), rcSub, CLR_ACCENT, 95);

        // Accent line below logo
        CPen lp(PS_SOLID, 1, CLR_ACCENT_D);
        memDC.SelectObject(&lp);
        memDC.MoveTo(20, 132); memDC.LineTo(260, 132);
        memDC.SelectObject(pNullPen);
    }

    // ----------------------------------------------------------------
    // 8. New version notification box (only when message is set)
    // ----------------------------------------------------------------
    if (m_bShowUpdateBox)
    {
        int bx = 20, by = 178, bw = 240, bh = 40;
        // Background fill
        memDC.FillSolidRect(bx, by, bw, bh, CLR_UPD_BG);
        // Border
        CPen pnU(PS_SOLID, 1, CLR_UPD_BORDER);
        memDC.SelectObject(&pnU);
        memDC.SelectStockObject(NULL_BRUSH);
        memDC.Rectangle(bx, by, bx + bw, by + bh);
        memDC.SelectObject(pNullPen);
        // Blinking dot
        if (m_nBlinkState)
        {
            memDC.FillSolidRect(bx + 10, by + 17, 6, 6,
                                RGB(255, 180, 0));
            // Draw as circle
            CBrush brDot(RGB(255, 180, 0));
            memDC.SelectObject(&brDot);
            memDC.SelectStockObject(NULL_PEN);
            memDC.Ellipse(bx + 10, by + 17, bx + 16, by + 23);
            memDC.SelectObject(pNullPen);
        }
        // Text line 1
        CRect rcU1(bx + 22, by + 6, bx + bw - 4, by + 22);
        MonoText(memDC, _T("NEW VERSION AVAILABLE"), rcU1, CLR_UPD_TEXT, 85);
        // Text line 2 (version + URL)
        CRect rcU2(bx + 22, by + 22, bx + bw - 4, by + 38);
        MonoText(memDC, m_statusMessage, rcU2, CLR_UPD_VER, 85);
    }

    // ----------------------------------------------------------------
    // 9. Corner brackets
    // ----------------------------------------------------------------
    {
        CPen cp(PS_SOLID, 2, CLR_ACCENT);
        memDC.SelectObject(&cp);
        int c = 16, m = 10;
        // Top-left
        memDC.MoveTo(m, m+c); memDC.LineTo(m, m); memDC.LineTo(m+c, m);
        // Top-right
        memDC.MoveTo(SPLASH_W-m-c, m); memDC.LineTo(SPLASH_W-m, m); memDC.LineTo(SPLASH_W-m, m+c);
        // Bottom-left
        memDC.MoveTo(m, SPLASH_H-m-c); memDC.LineTo(m, SPLASH_H-m); memDC.LineTo(m+c, SPLASH_H-m);
        // Bottom-right
        memDC.MoveTo(SPLASH_W-m-c, SPLASH_H-m); memDC.LineTo(SPLASH_W-m, SPLASH_H-m); memDC.LineTo(SPLASH_W-m, SPLASH_H-m-c);
        memDC.SelectObject(pNullPen);
    }

    // ----------------------------------------------------------------
    // 10. Divider line
    // ----------------------------------------------------------------
    {
        CPen lp(PS_SOLID, 1, CLR_BORDER);
        memDC.SelectObject(&lp);
        memDC.MoveTo(0, PHOTO_H); memDC.LineTo(SPLASH_W, PHOTO_H);
        memDC.SelectObject(pNullPen);
    }

    // ----------------------------------------------------------------
    // 11. Status bar area (bottom)
    // ----------------------------------------------------------------
    memDC.FillSolidRect(0, PHOTO_H, SPLASH_W, STATUS_H, CLR_BG);

    // INITIALIZING label + copyright
    {
        int y0 = PHOTO_H + 8;
        CRect rcI(18, y0, 250, y0 + 14);
        MonoText(memDC, _T("INITIALIZING"), rcI, CLR_ACCENT_D, 85);
        CRect rcC(0, y0, SPLASH_W - 18, y0 + 14);
        MonoText(memDC, _T("(C) WORLDTEK INC."), rcC, CLR_DIMTEXT, 85,
                 DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    // Progress bar
    {
        int barX = 18, barY = PHOTO_H + 26, barW = SPLASH_W - 36, barH = 3;
        memDC.FillSolidRect(barX, barY, barW, barH, RGB(0, 50, 70));
        CPen tp(PS_SOLID, 1, CLR_ACCENT_D);
        memDC.SelectObject(&tp);
        memDC.SelectStockObject(NULL_BRUSH);
        memDC.Rectangle(barX, barY, barX + barW, barY + barH);
        memDC.SelectObject(pNullPen);
        int fw = min(m_nProgWidth, barW - 2);
        memDC.FillSolidRect(barX + 1, barY + 1, fw, barH - 2, CLR_ACCENT);
    }

    // Status message (loading progress - independent from update box)
    {
        CString sMsg = m_loadingMessage.IsEmpty()
                       ? _T("Loading modules...") : m_loadingMessage;
        CRect rcMsg(18, PHOTO_H + 34, SPLASH_W - 18, SPLASH_H - 10);
        MonoText(memDC, sMsg, rcMsg, CLR_SOFTW, 90);
    }

    // ----------------------------------------------------------------
    // Blit
    // ----------------------------------------------------------------
    dc.BitBlt(0, 0, SPLASH_W, SPLASH_H, &memDC, 0, 0, SRCCOPY);
    memDC.SelectObject(pOB);
}