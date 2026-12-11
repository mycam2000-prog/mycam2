// -----------------------------------------------------------------------------
// CRemoteClient implementation. Does NOT use the MFC precompiled header so that
// <winsock2.h> precedes <windows.h>. Saved as UTF-8 with BOM so the Korean
// status strings compile correctly under VS2010.
// -----------------------------------------------------------------------------
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <wininet.h>
#include <objbase.h>
#include <process.h>

#include "RemoteClient.h"
#include "../Remote/RemoteProtocol.h"
#include "../Remote/RemoteNet.h"
#include "../Remote/RemoteImage.h"

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "ole32.lib")

using namespace remote;

namespace {
struct SendFileParam {
    CRemoteClient* self;
    std::wstring   path;
};

// True when the host address is an ngrok http tunnel reached over HTTPS(443).
bool IsNgrokHost(const std::wstring& host) {
    return host.find(L"ngrok-free.app") != std::wstring::npos;
}

// Buffered reader that pulls exactly N bytes from a WinInet response body.
struct HttpStream {
    HINTERNET     h;
    volatile LONG* connected;
    bool ReadExact(char* buf, int len) {
        int got = 0;
        while (got < len) {
            DWORD n = 0;
            if (!InternetReadFile(h, buf + got, (DWORD)(len - got), &n)) return false;
            if (n == 0) return false;                 // tunnel closed
            got += (int)n;
            if (connected && *connected == 0) return false;
        }
        return true;
    }
};
}

CRemoteClient::CRemoteClient()
    : m_hNotify(NULL),
      m_sock((UINT_PTR)INVALID_SOCKET),
      m_hRecv(NULL),
      m_hReq(NULL), m_hInet(NULL), m_hUpConn(NULL), m_httpMode(0),
      m_connected(0), m_allowed(0), m_hostW(0), m_hostH(0),
      m_pBitmap(NULL),
      m_hIncoming(INVALID_HANDLE_VALUE)
{
    InitializeCriticalSection(&m_sendLock);
    InitializeCriticalSection(&m_stateLock);
    InitializeCriticalSection(&m_bmpLock);
}

CRemoteClient::~CRemoteClient()
{
    Disconnect();
    EnterCriticalSection(&m_bmpLock);
    if (m_pBitmap) { delete (Gdiplus::Bitmap*)m_pBitmap; m_pBitmap = NULL; }
    LeaveCriticalSection(&m_bmpLock);
    DeleteCriticalSection(&m_sendLock);
    DeleteCriticalSection(&m_stateLock);
    DeleteCriticalSection(&m_bmpLock);
}

std::wstring CRemoteClient::ExeDir()
{
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(NULL, path, MAX_PATH);
    wchar_t* slash = wcsrchr(path, L'\\');
    if (slash) *(slash + 1) = L'\0';
    return std::wstring(path);
}

std::wstring CRemoteClient::DownloadDir()
{
    return ExeDir() + L"RemoteFiles";
}

void CRemoteClient::SetStatus(const std::wstring& s)
{
    EnterCriticalSection(&m_stateLock);
    m_status = s;
    LeaveCriticalSection(&m_stateLock);
    Notify(VN_STATUS);
}

std::wstring CRemoteClient::GetStatus()
{
    EnterCriticalSection(&m_stateLock);
    std::wstring s = m_status;
    LeaveCriticalSection(&m_stateLock);
    return s;
}

void CRemoteClient::Log(const std::wstring& s)
{
    EnterCriticalSection(&m_stateLock);
    m_logs.push_back(s);
    if (m_logs.size() > 200) m_logs.pop_front();
    LeaveCriticalSection(&m_stateLock);
    Notify(VN_LOG);
}

bool CRemoteClient::PopLog(std::wstring& line)
{
    EnterCriticalSection(&m_stateLock);
    bool has = !m_logs.empty();
    if (has) { line = m_logs.front(); m_logs.pop_front(); }
    LeaveCriticalSection(&m_stateLock);
    return has;
}

void CRemoteClient::Notify(WPARAM ev)
{
    if (m_hNotify && ::IsWindow(m_hNotify))
        ::PostMessage(m_hNotify, WM_VIEWER_NOTIFY, ev, 0);
}

// Sends the packet body to the host's /input endpoint over the reused HTTPS
// connection. The caller must hold m_sendLock. Content-Length is set by WinInet
// from the optional body, so no chunked encoding is involved.
bool CRemoteClient::HttpPost(const char* body, DWORD len)
{
    HINTERNET hConn = (HINTERNET)m_hUpConn;
    if (!hConn) return false;
    DWORD flags = INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD |
                  INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_KEEP_CONNECTION;
    HINTERNET hReq = HttpOpenRequestW(hConn, L"POST", L"/input", NULL, NULL, NULL, flags, 0);
    if (!hReq) return false;
    static const wchar_t* ct = L"Content-Type: application/octet-stream\r\n";
    BOOL ok = HttpSendRequestW(hReq, ct, (DWORD)wcslen(ct), (LPVOID)body, len);
    if (ok) {
        char tmp[128];
        DWORD r = 0;
        while (InternetReadFile(hReq, tmp, sizeof(tmp), &r) && r > 0) {}
    }
    InternetCloseHandle(hReq);
    return ok != FALSE;
}

bool CRemoteClient::SendPacketLocked(unsigned long type, const void* data, unsigned long len)
{
    if (m_httpMode) {
        // Frame the packet exactly like the TCP path, then POST it to the host.
        std::vector<char> buf(sizeof(PacketHeader) + len);
        PacketHeader h;
        h.magic  = kMagic;
        h.type   = type;
        h.length = len;
        memcpy(&buf[0], &h, sizeof(h));
        if (len && data) memcpy(&buf[sizeof(h)], data, len);
        EnterCriticalSection(&m_sendLock);
        bool ok = HttpPost(&buf[0], (DWORD)buf.size());
        LeaveCriticalSection(&m_sendLock);
        return ok;
    }
    if (m_sock == (UINT_PTR)INVALID_SOCKET) return false;
    EnterCriticalSection(&m_sendLock);
    bool ok = SendPacket((SOCKET)m_sock, type, data, len);
    LeaveCriticalSection(&m_sendLock);
    return ok;
}

bool CRemoteClient::Connect(const std::wstring& host, int port, HWND notify)
{
    m_hNotify = notify;

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        SetStatus(L"소켓 초기화 실패");
        return false;
    }

    // ngrok's http tunnel is reached over HTTPS(443). For an ngrok host address,
    // tunnel over WinInet instead of a raw TCP socket: a long-lived GET carries the
    // frame stream (host -> viewer) and short POSTs carry input/files (viewer ->
    // host). (port is ignored here; HTTPS always uses 443.)
    if (IsNgrokHost(host)) {
        m_httpHost = host;
        InterlockedExchange(&m_httpMode, 1);

        m_hInet = InternetOpenW(L"MyCAM2Viewer", INTERNET_OPEN_TYPE_PRECONFIG,
                                NULL, NULL, 0);
        if (m_hInet) {
            m_hUpConn = InternetConnectW((HINTERNET)m_hInet, host.c_str(),
                                         INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL,
                                         INTERNET_SERVICE_HTTP, 0, 0);
        }
        if (!m_hInet || !m_hUpConn) {
            SetStatus(L"접속 실패. 호스트가 대기 중인지 확인하세요.");
            if (m_hUpConn) { InternetCloseHandle((HINTERNET)m_hUpConn); m_hUpConn = NULL; }
            if (m_hInet)   { InternetCloseHandle((HINTERNET)m_hInet);   m_hInet   = NULL; }
            InterlockedExchange(&m_httpMode, 0);
            WSACleanup();
            return false;
        }

        InterlockedExchange(&m_connected, 1);
        SetStatus(L"접속됨. 화면 수신 대기 중...");
        Notify(VN_CONNECTED);
        m_hRecv = (HANDLE)_beginthreadex(NULL, 0, HttpRecvThreadStub, this, 0, NULL);
        return true;
    }

    char hostA[512];
    WideCharToMultiByte(CP_ACP, 0, host.c_str(), -1, hostA, sizeof(hostA), NULL, NULL);
    char portA[16];
    wsprintfA(portA, "%d", port);

    addrinfo hints;
    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    addrinfo* result = NULL;
    if (getaddrinfo(hostA, portA, &hints, &result) != 0 || !result) {
        SetStatus(L"주소를 찾을 수 없습니다. 접속 코드를 확인하세요.");
        WSACleanup();
        return false;
    }

    SOCKET s = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (s == INVALID_SOCKET) {
        SetStatus(L"소켓 생성 실패");
        freeaddrinfo(result);
        WSACleanup();
        return false;
    }

    if (connect(s, result->ai_addr, (int)result->ai_addrlen) == SOCKET_ERROR) {
        SetStatus(L"접속 실패. 호스트가 대기 중인지 확인하세요.");
        closesocket(s);
        freeaddrinfo(result);
        WSACleanup();
        return false;
    }
    freeaddrinfo(result);

    BOOL nodelay = TRUE;
    setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (const char*)&nodelay, sizeof(nodelay));

    m_sock = (UINT_PTR)s;
    InterlockedExchange(&m_connected, 1);
    SetStatus(L"접속됨. 화면 수신 대기 중...");
    Notify(VN_CONNECTED);

    m_hRecv = (HANDLE)_beginthreadex(NULL, 0, RecvThreadStub, this, 0, NULL);
    return true;
}

void CRemoteClient::Disconnect()
{
    if (m_sock == (UINT_PTR)INVALID_SOCKET && !m_connected && !m_httpMode && !m_hInet) return;
    InterlockedExchange(&m_connected, 0);

    if (m_sock != (UINT_PTR)INVALID_SOCKET) {
        closesocket((SOCKET)m_sock);
        m_sock = (UINT_PTR)INVALID_SOCKET;
    }
    // Close the GET request handle (if any) to unblock a pending InternetReadFile.
    CloseHttpRequest();
    if (m_hRecv) {
        WaitForSingleObject(m_hRecv, 3000);
        CloseHandle(m_hRecv);
        m_hRecv = NULL;
    }
    // Close the input POST channel under the send lock so no POST is mid-flight.
    EnterCriticalSection(&m_sendLock);
    if (m_hUpConn) { InternetCloseHandle((HINTERNET)m_hUpConn); m_hUpConn = NULL; }
    LeaveCriticalSection(&m_sendLock);
    if (m_hInet) { InternetCloseHandle((HINTERNET)m_hInet); m_hInet = NULL; }
    InterlockedExchange(&m_httpMode, 0);
    if (m_hIncoming != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hIncoming);
        m_hIncoming = INVALID_HANDLE_VALUE;
    }
    WSACleanup();
}

unsigned __stdcall CRemoteClient::RecvThreadStub(void* p)
{
    ((CRemoteClient*)p)->RecvThread();
    return 0;
}

unsigned __stdcall CRemoteClient::HttpRecvThreadStub(void* p)
{
    ((CRemoteClient*)p)->HttpRecvThread();
    return 0;
}

void CRemoteClient::CloseHttpRequest()
{
    // Atomically grab the shared request handle so the receive thread and
    // Disconnect() never close the same handle twice.
    HINTERNET h = (HINTERNET)InterlockedExchangePointer((PVOID volatile*)&m_hReq, NULL);
    if (h) InternetCloseHandle(h);
}

// Receives the binary frame stream through the ngrok HTTPS tunnel. WinInet parses
// the host's HTTP response header, then InternetReadFile yields the packet stream
// that the same framing/parsing as the TCP path expects.
void CRemoteClient::HttpRecvThread()
{
    std::wstring host = m_httpHost;

    // Open a dedicated connection off the shared session handle so the long-lived
    // GET stream does not block the input POSTs.
    HINTERNET hConn = InternetConnectW((HINTERNET)m_hInet, host.c_str(),
                                       INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL,
                                       INTERNET_SERVICE_HTTP, 0, 0);
    HINTERNET hReq = NULL;
    if (hConn) {
        DWORD flags = INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD |
                      INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_KEEP_CONNECTION;
        hReq = HttpOpenRequestW(hConn, L"GET", L"/", NULL, NULL, NULL, flags, 0);
    }

    bool ok = (hReq != NULL);
    if (ok) {
        m_hReq = hReq;   // publish so Disconnect() can unblock the read
        ok = (HttpSendRequestW(hReq, NULL, 0, NULL, 0) != FALSE);
    }

    if (!ok) {
        SetStatus(L"접속 실패. 호스트가 대기 중인지 확인하세요.");
        CloseHttpRequest();
        if (hConn) InternetCloseHandle(hConn);
        if (m_connected) InterlockedExchange(&m_connected, 0);
        Notify(VN_DISCONNECTED);
        return;
    }

    HttpStream stream;
    stream.h = hReq;
    stream.connected = &m_connected;

    std::vector<char> pl;
    while (m_connected) {
        PacketHeader hpk;
        if (!stream.ReadExact((char*)&hpk, sizeof(hpk))) break;
        if (hpk.magic != kMagic) break;
        if (hpk.length > kMaxPacket) break;
        pl.resize(hpk.length);
        if (hpk.length > 0) {
            if (!stream.ReadExact(&pl[0], (int)hpk.length)) break;
        }
        HandlePacket(hpk.type, pl);
    }

    CloseHttpRequest();
    if (hConn) InternetCloseHandle(hConn);

    if (m_connected) {
        InterlockedExchange(&m_connected, 0);
        SetStatus(L"연결이 끊어졌습니다.");
    }
    Notify(VN_DISCONNECTED);
}

void CRemoteClient::RecvThread()
{
    DWORD type = 0;
    std::vector<char> pl;
    while (m_connected) {
        if (!RecvPacket((SOCKET)m_sock, &type, pl)) break;
        HandlePacket(type, pl);
    }

    if (m_connected) {
        InterlockedExchange(&m_connected, 0);
        SetStatus(L"연결이 끊어졌습니다.");
    }
    Notify(VN_DISCONNECTED);
}

void CRemoteClient::HandlePacket(DWORD type, std::vector<char>& pl)
{
    switch (type) {
        case MSG_SCREEN_INFO:
            if (pl.size() >= sizeof(ScreenInfo)) {
                const ScreenInfo* si = (const ScreenInfo*)&pl[0];
                InterlockedExchange(&m_hostW, si->w);
                InterlockedExchange(&m_hostH, si->h);
            }
            break;
        case MSG_FRAME:
            if (pl.size() >= sizeof(FrameHdr)) {
                const FrameHdr* fh = (const FrameHdr*)&pl[0];
                if (pl.size() >= sizeof(FrameHdr) + fh->jpegBytes && fh->jpegBytes > 0) {
                    const BYTE* jpg = (const BYTE*)&pl[sizeof(FrameHdr)];
                    Gdiplus::Bitmap* bmp = DecodeJpegToBitmap(jpg, fh->jpegBytes);
                    if (bmp) {
                        EnterCriticalSection(&m_bmpLock);
                        if (m_pBitmap) delete (Gdiplus::Bitmap*)m_pBitmap;
                        m_pBitmap = bmp;
                        LeaveCriticalSection(&m_bmpLock);
                        Notify(VN_FRAME);
                    }
                }
            }
            break;
        case MSG_CONTROL_STATE:
            if (pl.size() >= sizeof(ControlState)) {
                const ControlState* cs = (const ControlState*)&pl[0];
                InterlockedExchange(&m_allowed, cs->allowed ? 1 : 0);
                SetStatus(cs->allowed ? L"원격제어가 허용되었습니다."
                                      : L"보기 전용 (호스트 승인 대기 중).");
                Notify(VN_CONTROL);
            }
            break;
        case MSG_FILE_BEGIN:
            if (pl.size() >= sizeof(FileBegin)) {
                const FileBegin* fb = (const FileBegin*)&pl[0];
                std::wstring dir = DownloadDir();
                CreateDirectoryW(dir.c_str(), NULL);
                wchar_t name[260];
                lstrcpynW(name, fb->name, 260);
                std::wstring full = dir + L"\\" + name;
                if (m_hIncoming != INVALID_HANDLE_VALUE) CloseHandle(m_hIncoming);
                m_hIncoming = CreateFileW(full.c_str(), GENERIC_WRITE, 0, NULL,
                                          CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
                Log(std::wstring(L"파일 수신 시작: ") + name);
            }
            break;
        case MSG_FILE_DATA:
            if (m_hIncoming != INVALID_HANDLE_VALUE && !pl.empty()) {
                DWORD written = 0;
                WriteFile(m_hIncoming, &pl[0], (DWORD)pl.size(), &written, NULL);
            }
            break;
        case MSG_FILE_END:
            if (m_hIncoming != INVALID_HANDLE_VALUE) {
                CloseHandle(m_hIncoming);
                m_hIncoming = INVALID_HANDLE_VALUE;
                Log(L"파일 수신 완료 (RemoteFiles 폴더).");
            }
            break;
        default:
            break;
    }
}

void CRemoteClient::PaintTo(HDC hdc, const RECT& rc)
{
    EnterCriticalSection(&m_bmpLock);
    Gdiplus::Bitmap* bmp = (Gdiplus::Bitmap*)m_pBitmap;
    if (bmp) {
        Gdiplus::Graphics g(hdc);
        g.SetInterpolationMode(Gdiplus::InterpolationModeLowQuality);
        Gdiplus::Rect dst(rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top);
        g.DrawImage(bmp, dst, 0, 0, bmp->GetWidth(), bmp->GetHeight(), Gdiplus::UnitPixel);
    }
    LeaveCriticalSection(&m_bmpLock);
}

void CRemoteClient::SendMouse(DWORD flags, LONG nx, LONG ny, LONG wheel)
{
    MouseEvent m;
    m.flags = flags;
    m.nx = nx;
    m.ny = ny;
    m.wheel = wheel;
    SendPacketLocked(MSG_INPUT_MOUSE, &m, sizeof(m));
}

void CRemoteClient::SendKey(DWORD vk, DWORD scan, DWORD flags)
{
    KeyEvent k;
    k.vk = vk;
    k.scan = scan;
    k.flags = flags;
    SendPacketLocked(MSG_INPUT_KEY, &k, sizeof(k));
}

unsigned __stdcall CRemoteClient::SendFileThreadStub(void* p)
{
    SendFileParam* param = (SendFileParam*)p;
    CRemoteClient* self = param->self;
    std::wstring path = param->path;
    delete param;

    HANDLE hf = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hf == INVALID_HANDLE_VALUE) {
        self->Log(L"파일 열기 실패: " + path);
        return 0;
    }

    LARGE_INTEGER sz;
    sz.QuadPart = 0;
    GetFileSizeEx(hf, &sz);

    const wchar_t* base = wcsrchr(path.c_str(), L'\\');
    base = base ? base + 1 : path.c_str();

    FileBegin fb;
    ZeroMemory(&fb, sizeof(fb));
    lstrcpynW(fb.name, base, 260);
    fb.size = (unsigned __int64)sz.QuadPart;
    self->SendPacketLocked(MSG_FILE_BEGIN, &fb, sizeof(fb));

    std::vector<char> chunk(64 * 1024);
    DWORD read = 0;
    bool ok = true;
    while (ReadFile(hf, &chunk[0], (DWORD)chunk.size(), &read, NULL) && read > 0) {
        if (!self->SendPacketLocked(MSG_FILE_DATA, &chunk[0], read)) { ok = false; break; }
    }
    CloseHandle(hf);
    self->SendPacketLocked(MSG_FILE_END, NULL, 0);
    self->Log(ok ? (std::wstring(L"파일 전송 완료: ") + base)
                 : L"파일 전송이 중단되었습니다.");
    return 0;
}

bool CRemoteClient::SendFile(const std::wstring& path)
{
    if (!m_connected) return false;
    SendFileParam* param = new SendFileParam;
    param->self = this;
    param->path = path;
    HANDLE h = (HANDLE)_beginthreadex(NULL, 0, SendFileThreadStub, param, 0, NULL);
    if (!h) { delete param; return false; }
    CloseHandle(h);
    return true;
}
