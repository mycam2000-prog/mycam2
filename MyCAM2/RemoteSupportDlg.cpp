// RemoteSupportDlg.cpp : host-side remote support popup.
// All user-visible strings live in the dialog template / string table (.rc),
// so this file stays ASCII-only.
#include "stdafx.h"
#include "MyCAM2.h"
#include "RemoteSupportDlg.h"
#include "afxdialogex.h"

IMPLEMENT_DYNAMIC(CRemoteSupportDlg, CDialogEx)

CRemoteSupportDlg::CRemoteSupportDlg(CWnd* pParent /*=NULL*/)
    : CDialogEx(CRemoteSupportDlg::IDD, pParent), m_ppOwnerSlot(NULL)
{
}

CRemoteSupportDlg::~CRemoteSupportDlg()
{
}

void CRemoteSupportDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CRemoteSupportDlg, CDialogEx)
    ON_BN_CLICKED(IDC_REMOTE_START,    &CRemoteSupportDlg::OnBnClickedStart)
    ON_BN_CLICKED(IDC_REMOTE_STOP,     &CRemoteSupportDlg::OnBnClickedStop)
    ON_BN_CLICKED(IDC_REMOTE_COPY,     &CRemoteSupportDlg::OnBnClickedCopy)
    ON_BN_CLICKED(IDC_REMOTE_ALLOW,    &CRemoteSupportDlg::OnBnClickedAllow)
    ON_BN_CLICKED(IDC_REMOTE_SENDFILE, &CRemoteSupportDlg::OnBnClickedSendFile)
    ON_BN_CLICKED(IDC_REMOTE_CLOSE,    &CRemoteSupportDlg::OnBnClickedClose)
    ON_WM_CLOSE()
    ON_MESSAGE(WM_REMOTE_NOTIFY,       &CRemoteSupportDlg::OnRemoteNotify)
END_MESSAGE_MAP()

BOOL CRemoteSupportDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    UpdateButtons();
    SendDlgItemMessage(IDC_REMOTE_PROGRESS, PBM_SETRANGE32, 0, 100);
    SendDlgItemMessage(IDC_REMOTE_PROGRESS, PBM_SETPOS, 0, 0);
    // Limit the code box to 6 characters and wait for the customer to type the
    // technician-provided code before connecting.
    SendDlgItemMessage(IDC_REMOTE_CODE, EM_SETLIMITTEXT, 6, 0);
    GetDlgItem(IDC_REMOTE_CODE)->SetFocus();
    return FALSE; // focus set manually
}

void CRemoteSupportDlg::OnOK()
{
    // Modeless: do not let Enter call EndDialog.
}

void CRemoteSupportDlg::OnCancel()
{
    OnClose();
}

void CRemoteSupportDlg::PostNcDestroy()
{
    if (m_ppOwnerSlot) *m_ppOwnerSlot = NULL;
    CDialogEx::PostNcDestroy();
    delete this;
}

void CRemoteSupportDlg::UpdateButtons()
{
    BOOL running   = m_host.IsRunning();
    BOOL connected = m_host.IsConnected();

    GetDlgItem(IDC_REMOTE_START)->EnableWindow(!running);
    GetDlgItem(IDC_REMOTE_STOP)->EnableWindow(running);
    GetDlgItem(IDC_REMOTE_CODE)->EnableWindow(!running);
    GetDlgItem(IDC_REMOTE_COPY)->EnableWindow(running);
    GetDlgItem(IDC_REMOTE_ALLOW)->EnableWindow(connected);
    GetDlgItem(IDC_REMOTE_SENDFILE)->EnableWindow(connected);

    CheckDlgButton(IDC_REMOTE_ALLOW, m_host.IsAllowControl() ? BST_CHECKED : BST_UNCHECKED);
}

void CRemoteSupportDlg::OnBnClickedStart()
{
    if (m_host.IsRunning()) return;

    // Read the 6-digit code the technician read out to the customer.
    CString code;
    GetDlgItemText(IDC_REMOTE_CODE, code);
    code.Trim();
    if (code.GetLength() != 6 ||
        code.SpanIncluding(_T("0123456789")).GetLength() != 6) {
        AfxMessageBox(_T("Enter the 6-digit connection code from the technician."));
        GetDlgItem(IDC_REMOTE_CODE)->SetFocus();
        return;
    }

    // Start ngrok + registration on the host's worker threads (non-blocking).
    m_host.Start(GetSafeHwnd(), std::wstring((LPCWSTR)code));
    UpdateButtons();
}

void CRemoteSupportDlg::OnBnClickedStop()
{
    m_host.Stop();
    SetDlgItemText(IDC_REMOTE_CODE, _T(""));
    UpdateButtons();
}

void CRemoteSupportDlg::OnBnClickedCopy()
{
    CString code;
    GetDlgItemText(IDC_REMOTE_CODE, code);
    if (code.IsEmpty()) return;

    if (OpenClipboard()) {
        EmptyClipboard();
        int bytes = (code.GetLength() + 1) * sizeof(TCHAR);
        HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (hg) {
            void* p = GlobalLock(hg);
            memcpy(p, (LPCTSTR)code, bytes);
            GlobalUnlock(hg);
            SetClipboardData(CF_UNICODETEXT, hg);
        }
        CloseClipboard();
    }
}

void CRemoteSupportDlg::OnBnClickedAllow()
{
    m_host.SetAllowControl(IsDlgButtonChecked(IDC_REMOTE_ALLOW) == BST_CHECKED);
}

void CRemoteSupportDlg::OnBnClickedSendFile()
{
    CFileDialog dlg(TRUE, NULL, NULL,
                    OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
                    _T("All Files (*.*)|*.*||"), this);
    if (dlg.DoModal() == IDOK) {
        CString path = dlg.GetPathName();
        m_host.SendFileToViewer(std::wstring((LPCWSTR)path));
    }
}

void CRemoteSupportDlg::OnBnClickedClose()
{
    OnClose();
}

void CRemoteSupportDlg::OnClose()
{
    m_host.Stop();
    DestroyWindow();
}

LRESULT CRemoteSupportDlg::OnRemoteNotify(WPARAM wParam, LPARAM /*lParam*/)
{
    switch (wParam) {
    case RN_CODE:
        SetDlgItemText(IDC_REMOTE_CODE, CString(m_host.GetCode().c_str()));
        break;
    case RN_STATUS:
        SetDlgItemText(IDC_REMOTE_STATUS, CString(m_host.GetStatus().c_str()));
        break;
    case RN_LOG: {
        CListBox* pLog = (CListBox*)GetDlgItem(IDC_REMOTE_LOG);
        std::wstring line;
        while (m_host.PopLog(line)) {
            int idx = pLog->AddString(CString(line.c_str()));
            pLog->SetCurSel(idx);
        }
        break;
    }
    case RN_CONNECTED:
    case RN_DISCONNECTED:
        UpdateButtons();
        break;
    case RN_FILEPROGRESS: {
        bool active = false; int pct = 0; std::wstring label;
        m_host.GetFileProgress(active, pct, label);
        SendDlgItemMessage(IDC_REMOTE_PROGRESS, PBM_SETPOS, (WPARAM)pct, 0);
        CString text(label.c_str());
        if (active) {
            CString t;
            t.Format(_T("%s (%d%%)"), (LPCTSTR)text, pct);
            SetDlgItemText(IDC_REMOTE_PROGLABEL, t);
        } else {
            SetDlgItemText(IDC_REMOTE_PROGLABEL, text);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}
