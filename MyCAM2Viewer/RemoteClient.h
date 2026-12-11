#pragma once
// -----------------------------------------------------------------------------
// CRemoteClient - viewer (technician) side of the remote support feature.
// Connects to the host via the ngrok tcp endpoint, receives JPEG frames,
// sends mouse/keyboard input, and transfers files. Pure Win32.
// Socket stored as UINT_PTR and the decoded bitmap as void* so this header
// stays free of <winsock2.h> / <gdiplus.h>.
// -----------------------------------------------------------------------------
#include <windows.h>
#include <string>
#include <deque>
#include <vector>

#define WM_VIEWER_NOTIFY (WM_APP + 140)

enum ViewerNotify {
    VN_FRAME = 1,     // a new frame is ready to paint
    VN_STATUS,        // status text changed
    VN_CONNECTED,
    VN_DISCONNECTED,
    VN_CONTROL,       // control-allowed state changed
    VN_LOG            // a new log line is available
};

class CRemoteClient
{
public:
    CRemoteClient();
    ~CRemoteClient();

    bool Connect(const std::wstring& host, int port, HWND notify);
    void Disconnect();

    bool IsConnected()      const { return m_connected != 0; }
    bool IsControlAllowed() const { return m_allowed   != 0; }
    void GetHostSize(int& w, int& h) const { w = m_hostW; h = m_hostH; }

    // Paints the latest frame stretched into rc.
    void PaintTo(HDC hdc, const RECT& rc);

    void SendMouse(DWORD flags, LONG nx, LONG ny, LONG wheel);
    void SendKey(DWORD vk, DWORD scan, DWORD flags);
    bool SendFile(const std::wstring& path);

    std::wstring GetStatus();
    std::wstring DownloadDir();
    bool PopLog(std::wstring& line);

private:
    static unsigned __stdcall RecvThreadStub(void* p);
    static unsigned __stdcall HttpRecvThreadStub(void* p);
    static unsigned __stdcall SendFileThreadStub(void* p);
    void RecvThread();
    void HttpRecvThread();                        // receives frames over the ngrok HTTPS tunnel
    void HandlePacket(DWORD type, std::vector<char>& pl);
    void CloseHttpRequest();                      // unblocks a pending HTTP read

    bool SendPacketLocked(unsigned long type, const void* data, unsigned long len);
    bool HttpPost(const char* body, DWORD len);   // POST one framed packet to the host (caller holds m_sendLock)
    void SetStatus(const std::wstring& s);
    void Log(const std::wstring& s);
    void Notify(WPARAM ev);
    std::wstring ExeDir();

    HWND     m_hNotify;
    UINT_PTR m_sock;
    HANDLE   m_hRecv;

    std::wstring m_httpHost;   // ngrok host name when tunneling over HTTPS
    void*        m_hReq;       // HINTERNET GET request handle (shared with Disconnect)
    void*        m_hInet;      // HINTERNET session handle (InternetOpen)
    void*        m_hUpConn;    // HINTERNET connection handle reused for input POSTs
    volatile LONG m_httpMode;  // non-zero when the HTTPS tunnel path is in use

    volatile LONG m_connected;
    volatile LONG m_allowed;
    volatile LONG m_hostW;
    volatile LONG m_hostH;

    CRITICAL_SECTION m_sendLock;
    CRITICAL_SECTION m_stateLock;
    CRITICAL_SECTION m_bmpLock;

    void*                    m_pBitmap;  // Gdiplus::Bitmap*
    std::wstring             m_status;
    std::deque<std::wstring> m_logs;

    HANDLE m_hIncoming;
};
