// MyCAM2ViewerDlg.cpp : viewer main dialog.
// Saved as UTF-8 with BOM so the Korean literals compile correctly under VS2010.
#include "stdafx.h"
#include "MyCAM2Viewer.h"
#include "MyCAM2ViewerDlg.h"
#include "afxdialogex.h"
#include "../Remote/RemoteProtocol.h"
#include "../Remote/RemoteFirewall.h"
#include "../Remote/RemoteMatch.h"
#include <stdlib.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static const UINT kPollTimerId  = 1;
static const UINT kPollMaxTicks = 200; // 200 * 3s = 10 minutes

CMyCAM2ViewerDlg::CMyCAM2ViewerDlg(CWnd* pParent /*=NULL*/)
    : CDialogEx(CMyCAM2ViewerDlg::IDD, pParent), m_hIcon(NULL), m_captured(false), m_pollTicks(0)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMyCAM2ViewerDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMyCAM2ViewerDlg, CDialogEx)
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_SIZE()
    ON_WM_DESTROY()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_RBUTTONDOWN()
    ON_WM_RBUTTONUP()
    ON_WM_MOUSEWHEEL()
    ON_WM_TIMER()
    ON_BN_CLICKED(IDC_VIEW_ISSUE,      &CMyCAM2ViewerDlg::OnBnClickedIssue)
    ON_BN_CLICKED(IDC_VIEW_CONNECT,    &CMyCAM2ViewerDlg::OnBnClickedConnect)
    ON_BN_CLICKED(IDC_VIEW_DISCONNECT, &CMyCAM2ViewerDlg::OnBnClickedDisconnect)
    ON_BN_CLICKED(IDC_VIEW_SENDFILE,   &CMyCAM2ViewerDlg::OnBnClickedSendFile)
    ON_BN_CLICKED(IDC_VIEW_OPENFOLDER, &CMyCAM2ViewerDlg::OnBnClickedOpenFolder)
    ON_MESSAGE(WM_VIEWER_NOTIFY,       &CMyCAM2ViewerDlg::OnViewerNotify)
END_MESSAGE_MAP()

BOOL CMyCAM2ViewerDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    // Large font for the issued 6-digit code display.
    m_codeFont.CreatePointFont(220, _T("Arial"), NULL);
    GetDlgItem(IDC_VIEW_CODE)->SetFont(&m_codeFont);

    srand((unsigned)GetTickCount());
    UpdateButtons();
    return TRUE;
}

void CMyCAM2ViewerDlg::UpdateButtons()
{
    BOOL connected = m_client.IsConnected();
    GetDlgItem(IDC_VIEW_CONNECT)->EnableWindow(!connected);
    GetDlgItem(IDC_VIEW_DISCONNECT)->EnableWindow(connected);
    GetDlgItem(IDC_VIEW_SENDFILE)->EnableWindow(connected);
    GetDlgItem(IDC_VIEW_HOST)->EnableWindow(!connected);
    GetDlgItem(IDC_VIEW_ISSUE)->EnableWindow(!connected && m_issueCode.IsEmpty());
}

void CMyCAM2ViewerDlg::GetScreenRect(CRect& rc)
{
    GetClientRect(&rc);
    CWnd* pStatus = GetDlgItem(IDC_VIEW_STATUS);
    if (pStatus) {
        CRect s;
        pStatus->GetWindowRect(&s);
        ScreenToClient(&s);
        rc.top = s.bottom + 4;
    }
    rc.DeflateRect(4, 0, 4, 4);
    if (rc.bottom < rc.top) rc.bottom = rc.top;
}

void CMyCAM2ViewerDlg::OnPaint()
{
    if (IsIconic()) {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);
        int cx = GetSystemMetrics(SM_CXICON), cy = GetSystemMetrics(SM_CYICON);
        CRect r; GetClientRect(&r);
        dc.DrawIcon((r.Width() - cx + 1) / 2, (r.Height() - cy + 1) / 2, m_hIcon);
        return;
    }

    CPaintDC dc(this);
    CRect rc;
    GetScreenRect(rc);

    if (m_client.IsConnected()) {
        m_client.PaintTo(dc.GetSafeHdc(), rc);
    } else {
        dc.FillSolidRect(rc, RGB(40, 40, 40));
        dc.SetBkMode(TRANSPARENT);
        dc.SetTextColor(RGB(200, 200, 200));
        dc.DrawText(_T("접속되어 있지 않습니다."), rc,
                    DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
}

HCURSOR CMyCAM2ViewerDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

void CMyCAM2ViewerDlg::OnSize(UINT nType, int cx, int cy)
{
    CDialogEx::OnSize(nType, cx, cy);
    Invalidate(FALSE);
}

void CMyCAM2ViewerDlg::OnDestroy()
{
    StopPolling();
    m_client.Disconnect();
    CDialogEx::OnDestroy();
}

void CMyCAM2ViewerDlg::OnOK()
{
    // Enter in the host box connects instead of closing the dialog.
    if (!m_client.IsConnected()) OnBnClickedConnect();
}

void CMyCAM2ViewerDlg::OnBnClickedConnect()
{
    StopPolling();
    CString hostPort;
    GetDlgItemText(IDC_VIEW_HOST, hostPort);
    hostPort.Trim();
    if (hostPort.IsEmpty()) {
        AfxMessageBox(_T("접속 코드를 입력하세요. (예: 0.tcp.ngrok.io:12345)"));
        return;
    }

    int colon = hostPort.ReverseFind(_T(':'));
    if (colon <= 0 || colon >= hostPort.GetLength() - 1) {
        AfxMessageBox(_T("접속 코드 형식이 올바르지 않습니다. host:port 형식으로 입력하세요."));
        return;
    }
    CString host = hostPort.Left(colon);
    int port = _ttoi(hostPort.Mid(colon + 1));
    if (port <= 0 || port > 65535) {
        AfxMessageBox(_T("포트 번호가 올바르지 않습니다."));
        return;
    }

    {
        // Add a Windows Firewall exception for the viewer (once, best-effort).
        wchar_t self[MAX_PATH];
        GetModuleFileNameW(NULL, self, MAX_PATH);
        remote::EnsureFirewallExceptions(L"FwViewer", self, L"MyCAM2 Viewer", L"");
    }    if (m_client.Connect(std::wstring((LPCWSTR)host), port, GetSafeHwnd())) {
        SetFocus(); // route keyboard to the remote screen
    }
    SetDlgItemText(IDC_VIEW_STATUS, CString(m_client.GetStatus().c_str()));
    UpdateButtons();
    Invalidate(FALSE);
}

void CMyCAM2ViewerDlg::OnBnClickedDisconnect()
{
    m_client.Disconnect();
    UpdateButtons();
    Invalidate(FALSE);
}

void CMyCAM2ViewerDlg::OnBnClickedSendFile()
{
    CFileDialog dlg(TRUE, NULL, NULL,
                    OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
                    _T("All Files (*.*)|*.*||"), this);
    if (dlg.DoModal() == IDOK) {
        CString path = dlg.GetPathName();
        m_client.SendFile(std::wstring((LPCWSTR)path));
    }
}

void CMyCAM2ViewerDlg::OnBnClickedOpenFolder()
{
    std::wstring dir = m_client.DownloadDir();
    CreateDirectoryW(dir.c_str(), NULL);
    ShellExecuteW(GetSafeHwnd(), L"open", dir.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

bool CMyCAM2ViewerDlg::MapPoint(CPoint pt, bool clamp, LONG& nx, LONG& ny)
{
    CRect rc;
    GetScreenRect(rc);
    if (rc.Width() <= 0 || rc.Height() <= 0) return false;
    if (!clamp && !rc.PtInRect(pt)) return false;

    int x = pt.x - rc.left;
    int y = pt.y - rc.top;
    if (x < 0) x = 0; if (x > rc.Width())  x = rc.Width();
    if (y < 0) y = 0; if (y > rc.Height()) y = rc.Height();

    nx = (LONG)((double)x * 65535.0 / rc.Width());
    ny = (LONG)((double)y * 65535.0 / rc.Height());
    return true;
}

void CMyCAM2ViewerDlg::SendMouseFlag(CPoint pt, DWORD flag)
{
    if (!m_client.IsConnected() || !m_client.IsControlAllowed()) return;
    LONG nx = 0, ny = 0;
    if (!MapPoint(pt, m_captured, nx, ny)) return;
    m_client.SendMouse(flag | remote::RMF_MOVE, nx, ny, 0);
}

void CMyCAM2ViewerDlg::OnMouseMove(UINT nFlags, CPoint point)
{
    SendMouseFlag(point, 0);
    CDialogEx::OnMouseMove(nFlags, point);
}

void CMyCAM2ViewerDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
    SetFocus();
    CRect rc; GetScreenRect(rc);
    if (rc.PtInRect(point)) { m_captured = true; SetCapture(); }
    SendMouseFlag(point, remote::RMF_LDOWN);
    CDialogEx::OnLButtonDown(nFlags, point);
}

void CMyCAM2ViewerDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
    SendMouseFlag(point, remote::RMF_LUP);
    if (m_captured) { m_captured = false; ReleaseCapture(); }
    CDialogEx::OnLButtonUp(nFlags, point);
}

void CMyCAM2ViewerDlg::OnRButtonDown(UINT nFlags, CPoint point)
{
    SetFocus();
    SendMouseFlag(point, remote::RMF_RDOWN);
    CDialogEx::OnRButtonDown(nFlags, point);
}

void CMyCAM2ViewerDlg::OnRButtonUp(UINT nFlags, CPoint point)
{
    SendMouseFlag(point, remote::RMF_RUP);
    CDialogEx::OnRButtonUp(nFlags, point);
}

BOOL CMyCAM2ViewerDlg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
    if (m_client.IsConnected() && m_client.IsControlAllowed()) {
        CPoint cli = pt;
        ScreenToClient(&cli);
        LONG nx = 0, ny = 0;
        if (MapPoint(cli, false, nx, ny))
            m_client.SendMouse(remote::RMF_WHEEL, nx, ny, zDelta);
    }
    return CDialogEx::OnMouseWheel(nFlags, zDelta, pt);
}

BOOL CMyCAM2ViewerDlg::PreTranslateMessage(MSG* pMsg)
{
    if (m_client.IsConnected() && m_client.IsControlAllowed() && GetFocus() == this) {
        if (pMsg->message == WM_KEYDOWN || pMsg->message == WM_KEYUP ||
            pMsg->message == WM_SYSKEYDOWN || pMsg->message == WM_SYSKEYUP) {
            DWORD vk    = (DWORD)pMsg->wParam;
            DWORD scan  = (pMsg->lParam >> 16) & 0xFF;
            DWORD flags = 0;
            if (pMsg->message == WM_KEYUP || pMsg->message == WM_SYSKEYUP) flags |= remote::RKF_UP;
            if ((pMsg->lParam >> 24) & 1) flags |= remote::RKF_EXTENDED;
            m_client.SendKey(vk, scan, flags);
            return TRUE; // swallow so it does not affect the local dialog
        }
    }
    return CDialogEx::PreTranslateMessage(pMsg);
}

LRESULT CMyCAM2ViewerDlg::OnViewerNotify(WPARAM wParam, LPARAM /*lParam*/)
{
    switch (wParam) {
    case VN_FRAME: {
        CRect rc; GetScreenRect(rc);
        InvalidateRect(rc, FALSE);
        break;
    }
    case VN_STATUS:
    case VN_CONTROL:
    case VN_LOG:
        SetDlgItemText(IDC_VIEW_STATUS, CString(m_client.GetStatus().c_str()));
        break;
    case VN_CONNECTED:
        UpdateButtons();
        break;
    case VN_DISCONNECTED:
        UpdateButtons();
        Invalidate(FALSE);
        break;
    default:
        break;
    }
    return 0;
}

void CMyCAM2ViewerDlg::StopPolling()
{
    if (!m_issueCode.IsEmpty()) {
        KillTimer(kPollTimerId);
        m_issueCode.Empty();
    }
}

void CMyCAM2ViewerDlg::OnBnClickedIssue()
{
    if (m_client.IsConnected()) return;
    StopPolling();

    // Random 6-digit code (leading zeros allowed). rand() alone tops out at
    // RAND_MAX (32767), so mix two draws and the tick count for full range.
    unsigned r = ((unsigned)rand() << 15) ^ (unsigned)rand() ^ (unsigned)GetTickCount();
    m_issueCode.Format(_T("%06d"), (int)(r % 1000000));

    if (!remote::CRemoteMatch::IssueCode(std::wstring((LPCWSTR)m_issueCode))) {
        AfxMessageBox(_T("매칭 서버에 코드를 등록하지 못했습니다. 인터넷 연결을 확인하세요."));
        m_issueCode.Empty();
        UpdateButtons();
        return;
    }

    SetDlgItemText(IDC_VIEW_CODE, m_issueCode);
    SetDlgItemText(IDC_VIEW_STATUS,
        _T("발급된 코드를 고객에게 알려주세요. 고객 접속을 기다리는 중..."));

    m_pollTicks = 0;
    SetTimer(kPollTimerId, 3000, NULL); // poll the matching server every 3s
    UpdateButtons();
}

void CMyCAM2ViewerDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == kPollTimerId) {
        ++m_pollTicks;

        // Give up after 10 minutes with no host.
        if (m_pollTicks > kPollMaxTicks) {
            StopPolling();
            SetDlgItemText(IDC_VIEW_STATUS,
                _T("시간 초과: 코드가 만료되었습니다. [코드 발급]을 다시 눌러주세요."));
            SetDlgItemText(IDC_VIEW_CODE, _T("------"));
            UpdateButtons();
            CDialogEx::OnTimer(nIDEvent);
            return;
        }

        bool ready = false;
        std::wstring host;
        int port = 0;
        std::wstring code((LPCWSTR)m_issueCode);
        if (remote::CRemoteMatch::QueryCode(code, ready, host, port) && ready) {
            CString issued = m_issueCode;
            StopPolling(); // stop the timer before connecting

            {
                // Add a Windows Firewall exception for the viewer (best-effort).
                wchar_t self[MAX_PATH];
                GetModuleFileNameW(NULL, self, MAX_PATH);
                remote::EnsureFirewallExceptions(L"FwViewer", self, L"MyCAM2 Viewer", L"");
            }

            if (m_client.Connect(host, port, GetSafeHwnd())) {
                // One-shot: remove the record from the matching server.
                remote::CRemoteMatch::DeleteCode(std::wstring((LPCWSTR)issued));
                SetDlgItemText(IDC_VIEW_CODE, _T(""));
                SetFocus(); // route keyboard to the remote screen
            }
            SetDlgItemText(IDC_VIEW_STATUS, CString(m_client.GetStatus().c_str()));
            UpdateButtons();
            Invalidate(FALSE);
        }
    }
    CDialogEx::OnTimer(nIDEvent);
}
