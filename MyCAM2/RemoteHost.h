#pragma once
// -----------------------------------------------------------------------------
// CRemoteHost - customer (host) side of the remote support feature.
//
// Responsibilities:
//   * launch the ngrok HTTP tunnel (the authtoken must be pre-configured by the
//     user via "ngrok config add-authtoken"; this class never touches ngrok.yml)
//   * listen for a single viewer, stream the primary desktop as JPEG frames
//   * inject received mouse/keyboard input (only while control is allowed)
//   * receive files (saved under <exe>\RemoteFiles) and send files to the viewer
//
// Pure Win32 (no MFC). Progress is reported to a window via WM_REMOTE_NOTIFY;
// the window then pulls state through the thread-safe accessors below.
// Socket handles are stored as UINT_PTR so this header stays winsock-free.
// -----------------------------------------------------------------------------
#include <windows.h>
#include <string>
#include <deque>
#include <vector>

// Posted to the notify window (wParam = one of RN_*).
#define WM_REMOTE_NOTIFY (WM_APP + 137)

enum RemoteNotify {
    RN_CODE = 1,      // connection code became available
    RN_STATUS,        // status text changed
    RN_LOG,           // a new log line is available (drain with PopLog)
    RN_CONNECTED,     // a viewer connected
    RN_DISCONNECTED,  // the viewer disconnected
    RN_FILEPROGRESS   // file transfer progress changed
};

class CRemoteHost
{
public:
    CRemoteHost();
    ~CRemoteHost();

    // Starts winsock, the listen socket, ngrok and the worker threads. The
    // 6-digit code (entered by the customer) is published to the matching server
    // together with the ngrok address once the tunnel is up.
    // Returns false on immediate failure (details reported via status/log).
    bool Start(HWND hNotify, const std::wstring& code);
    void Stop();

    bool IsRunning()   const { return m_running   != 0; }
    bool IsConnected() const { return m_connected != 0; }

    void SetAllowControl(bool allow);
    bool IsAllowControl() const { return m_allowControl != 0; }

    // Sends a local file to the connected viewer (async; returns false if idle).
    bool SendFileToViewer(const std::wstring& path);

    // Thread-safe state accessors used by the dialog.
    std::wstring GetCode();
    std::wstring GetStatus();
    bool PopLog(std::wstring& line);
    void GetFileProgress(bool& active, int& percent, std::wstring& label);

private:
    static unsigned __stdcall AcceptThreadStub(void* p);
    static unsigned __stdcall ConnThreadStub(void* p);
    static unsigned __stdcall CaptureThreadStub(void* p);
    static unsigned __stdcall NgrokThreadStub(void* p);
    static unsigned __stdcall SendFileThreadStub(void* p);

    void AcceptThread();
    void HandleConnection(UINT_PTR sock);                 // one ngrok-forwarded HTTP connection
    void HandleIncomingPacket(DWORD type, std::vector<char>& pl);  // viewer -> host packet
    void CaptureThread();
    void NgrokThread();

    bool SendPacketLocked(unsigned long type, const void* data, unsigned long len);
    void ApplyMouse(const void* ev);
    void ApplyKey(const void* ev);

    void Log(const std::wstring& s);
    void SetStatus(const std::wstring& s);
    void SetCode(const std::wstring& s);
    void SetFileProgress(bool active, int percent, const std::wstring& label);
    void Notify(WPARAM ev);

    std::wstring ExeDir();

    HWND     m_hNotify;
    UINT_PTR m_listenSock;
    UINT_PTR m_clientSock;

    HANDLE   m_hAccept;
    HANDLE   m_hCapture;
    HANDLE   m_hNgrok;
    HANDLE   m_hNgrokProc;

    volatile LONG m_running;
    volatile LONG m_connected;
    volatile LONG m_allowControl;

    CRITICAL_SECTION m_sendLock;   // serializes all sends on the client socket
    CRITICAL_SECTION m_stateLock;  // guards m_code / m_status / m_logs

    std::wstring            m_code;
    std::wstring            m_status;
    std::deque<std::wstring> m_logs;

    std::wstring m_matchCode;   // 6-digit code registered on the matching server

    // file transfer progress (reported to the dialog)
    volatile LONG m_fileActive;
    volatile LONG m_filePercent;
    std::wstring  m_fileLabel;      // guarded by m_stateLock

    // incoming file receive state (touched only by the recv loop)
    HANDLE            m_hIncoming;
    unsigned __int64  m_incomingTotal;
    unsigned __int64  m_incomingReceived;
    int               m_incomingLastPct;
    std::wstring      m_incomingName;
};
