// -----------------------------------------------------------------------------
// CRemoteHost implementation. This file intentionally does NOT use the MFC
// precompiled header (see project settings) so that <winsock2.h> is included
// before <windows.h> and the gdiplus helpers stay isolated.
// -----------------------------------------------------------------------------
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <wininet.h>
#include <process.h>
#include <shlwapi.h>
#include <objbase.h>
#include <ctype.h>
#include <stdlib.h>

#include "RemoteHost.h"
#include "../Remote/RemoteProtocol.h"
#include "../Remote/RemoteNet.h"
#include "../Remote/RemoteImage.h"
#include "../Remote/RemoteFirewall.h"
#include "../Remote/RemoteMatch.h"

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "ole32.lib")

using namespace remote;

namespace {

// Simple HTTP GET via WinInet. Returns the response body (empty on failure).
std::string HttpGet(const wchar_t* url) {
    std::string body;
    HINTERNET hNet = InternetOpenW(L"MyCAM2Remote", INTERNET_OPEN_TYPE_PRECONFIG,
                                   NULL, NULL, 0);
    if (!hNet) return body;
    HINTERNET hUrl = InternetOpenUrlW(hNet, url, NULL, 0,
                                      INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE, 0);
    if (hUrl) {
        char buf[4096];
        DWORD read = 0;
        while (InternetReadFile(hUrl, buf, sizeof(buf), &read) && read > 0) {
            body.append(buf, read);
        }
        InternetCloseHandle(hUrl);
    }
    InternetCloseHandle(hNet);
    return body;
}

// Extracts the host from the first https:// public_url in the ngrok API JSON.
// The ngrok http tunnel exposes an address like "https://abcd-1234.ngrok-free.app";
// the host is everything after the "https://" prefix and the port is always 443.
std::wstring ParseNgrokHttps(const std::string& json) {
    const char* key = "https://";
    size_t pos = json.find("\"public_url\":\"https://");
    if (pos == std::string::npos) pos = json.find(key); else pos = json.find(key, pos);
    if (pos == std::string::npos) return L"";
    pos += strlen(key);
    size_t end = json.find('"', pos);
    if (end == std::string::npos) return L"";
    std::string host = json.substr(pos, end - pos);
    std::wstring w(host.begin(), host.end());
    return w;
}

// ngrok's http tunnel speaks HTTP to this local port. Each viewer request arrives
// as its own connection: a GET for the frame stream (host -> viewer) or a POST
// carrying viewer input (viewer -> host). The responses below are written back to
// the tunnel so WinInet on the viewer side sees a valid HTTP reply.

// Response header for the GET frame stream. "Connection: close" lets the viewer
// read the body until the tunnel closes, since the stream length is not known.
static const char kStreamResp[] =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: application/octet-stream\r\n"
    "Cache-Control: no-cache\r\n"
    "Connection: close\r\n"
    "\r\n";

// Empty 200 reply for each POST input request; keep-alive lets the viewer reuse
// the same connection for the next packet.
static const char kPostResp[] =
    "HTTP/1.1 200 OK\r\n"
    "Content-Length: 0\r\n"
    "Connection: keep-alive\r\n"
    "\r\n";

// Reads one HTTP request (request line + headers) without sending a response.
// Fills the method ("GET"/"POST"), the Content-Length body size (0 if absent) and
// whether the client asked to keep the connection alive. Returns false when the
// connection closes before a complete request header was received.
bool ReadHttpRequest(SOCKET c, std::string& method, long& contentLen, bool& keepAlive) {
    method.clear();
    contentLen = 0;
    keepAlive = false;
    std::string line, headers;
    bool firstLine = true;
    char ch = 0;
    int total = 0;
    for (;;) {
        if (recv(c, &ch, 1, 0) <= 0) return false;
        if (++total > 65536) return false;             // header flood guard
        if (ch == '\r') continue;                      // ignore CR
        if (ch == '\n') {
            if (line.empty()) break;                   // blank line ends the headers
            if (firstLine) {
                size_t sp = line.find(' ');
                method = (sp == std::string::npos) ? line : line.substr(0, sp);
                firstLine = false;
            } else {
                headers += line;
                headers += '\n';
            }
            line.clear();
        } else {
            line += ch;
        }
    }
    // Parse Content-Length and Connection (both case-insensitive).
    for (size_t i = 0; i < headers.size(); ) {
        size_t eol = headers.find('\n', i);
        if (eol == std::string::npos) eol = headers.size();
        std::string h = headers.substr(i, eol - i);
        i = eol + 1;
        std::string lower = h;
        for (size_t k = 0; k < lower.size(); ++k)
            lower[k] = (char)tolower((unsigned char)lower[k]);
        if (lower.compare(0, 15, "content-length:") == 0) {
            contentLen = atol(h.c_str() + 15);
        } else if (lower.compare(0, 11, "connection:") == 0) {
            if (lower.find("keep-alive") != std::string::npos) keepAlive = true;
            if (lower.find("close") != std::string::npos) keepAlive = false;
        }
    }
    return true;
}

struct ConnParam {
    CRemoteHost* self;
    UINT_PTR     sock;
};

std::wstring QuotePath(const std::wstring& p) {
    return L"\"" + p + L"\"";
}

// Launches a process hidden with no console window. Returns process handle.
// Optionally reports the CreateProcess result and the last error to the caller
// (used for the ngrok launch debug logging).
HANDLE LaunchHidden(const std::wstring& cmdline, bool wait,
                    BOOL* pCreated = NULL, DWORD* pLastErr = NULL) {
    STARTUPINFOW si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof(pi));

    std::vector<wchar_t> buf(cmdline.begin(), cmdline.end());
    buf.push_back(L'\0');

    BOOL created = CreateProcessW(NULL, &buf[0], NULL, NULL, FALSE,
                                  CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    if (pCreated) *pCreated = created;
    if (pLastErr) *pLastErr = created ? 0 : GetLastError();   // read before any other API call
    if (!created) {
        return NULL;
    }
    CloseHandle(pi.hThread);
    if (wait) {
        WaitForSingleObject(pi.hProcess, 15000);
        CloseHandle(pi.hProcess);
        return NULL;
    }
    return pi.hProcess;
}

struct SendFileParam {
    CRemoteHost* self;
    std::wstring path;
};

} // namespace

CRemoteHost::CRemoteHost()
    : m_hNotify(NULL),
      m_listenSock((UINT_PTR)INVALID_SOCKET),
      m_clientSock((UINT_PTR)INVALID_SOCKET),
      m_hAccept(NULL), m_hCapture(NULL), m_hNgrok(NULL), m_hNgrokProc(NULL),
      m_running(0), m_connected(0), m_allowControl(0),
      m_fileActive(0), m_filePercent(0),
      m_hIncoming(INVALID_HANDLE_VALUE),
      m_incomingTotal(0), m_incomingReceived(0), m_incomingLastPct(-1)
{
    InitializeCriticalSection(&m_sendLock);
    InitializeCriticalSection(&m_stateLock);
}

CRemoteHost::~CRemoteHost() {
    Stop();
    DeleteCriticalSection(&m_sendLock);
    DeleteCriticalSection(&m_stateLock);
}

std::wstring CRemoteHost::ExeDir() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(NULL, path, MAX_PATH);
    wchar_t* slash = wcsrchr(path, L'\\');
    if (slash) *(slash + 1) = L'\0';
    return std::wstring(path);
}

void CRemoteHost::Log(const std::wstring& s) {
    EnterCriticalSection(&m_stateLock);
    m_logs.push_back(s);
    if (m_logs.size() > 200) m_logs.pop_front();
    LeaveCriticalSection(&m_stateLock);
    Notify(RN_LOG);
}

void CRemoteHost::SetStatus(const std::wstring& s) {
    EnterCriticalSection(&m_stateLock);
    m_status = s;
    LeaveCriticalSection(&m_stateLock);
    Notify(RN_STATUS);
}

void CRemoteHost::SetCode(const std::wstring& s) {
    EnterCriticalSection(&m_stateLock);
    m_code = s;
    LeaveCriticalSection(&m_stateLock);
    Notify(RN_CODE);
}

std::wstring CRemoteHost::GetCode() {
    EnterCriticalSection(&m_stateLock);
    std::wstring s = m_code;
    LeaveCriticalSection(&m_stateLock);
    return s;
}

std::wstring CRemoteHost::GetStatus() {
    EnterCriticalSection(&m_stateLock);
    std::wstring s = m_status;
    LeaveCriticalSection(&m_stateLock);
    return s;
}

bool CRemoteHost::PopLog(std::wstring& line) {
    EnterCriticalSection(&m_stateLock);
    bool has = !m_logs.empty();
    if (has) { line = m_logs.front(); m_logs.pop_front(); }
    LeaveCriticalSection(&m_stateLock);
    return has;
}

void CRemoteHost::SetFileProgress(bool active, int percent, const std::wstring& label) {
    InterlockedExchange(&m_fileActive, active ? 1 : 0);
    InterlockedExchange(&m_filePercent, percent);
    EnterCriticalSection(&m_stateLock);
    m_fileLabel = label;
    LeaveCriticalSection(&m_stateLock);
    Notify(RN_FILEPROGRESS);
}

void CRemoteHost::GetFileProgress(bool& active, int& percent, std::wstring& label) {
    active = (m_fileActive != 0);
    percent = m_filePercent;
    EnterCriticalSection(&m_stateLock);
    label = m_fileLabel;
    LeaveCriticalSection(&m_stateLock);
}

void CRemoteHost::Notify(WPARAM ev) {
    if (m_hNotify && ::IsWindow(m_hNotify)) {
        ::PostMessage(m_hNotify, WM_REMOTE_NOTIFY, ev, 0);
    }
}

bool CRemoteHost::SendPacketLocked(unsigned long type, const void* data, unsigned long len) {
    if (m_clientSock == (UINT_PTR)INVALID_SOCKET) return false;
    EnterCriticalSection(&m_sendLock);
    bool ok = SendPacket((SOCKET)m_clientSock, type, data, len);
    LeaveCriticalSection(&m_sendLock);
    return ok;
}

void CRemoteHost::SetAllowControl(bool allow) {
    InterlockedExchange(&m_allowControl, allow ? 1 : 0);
    ControlState cs;
    cs.allowed = allow ? 1u : 0u;
    SendPacketLocked(MSG_CONTROL_STATE, &cs, sizeof(cs));
    Log(allow ? L"원격제어를 허용했습니다." : L"원격제어를 차단했습니다.");
}

bool CRemoteHost::Start(HWND hNotify, const std::wstring& code) {
    m_hNotify = hNotify;
    m_matchCode = code;
    EnsureGdiplus();

    // Add Windows Firewall exceptions for this app and ngrok (once, best-effort).
    {
        wchar_t self[MAX_PATH];
        GetModuleFileNameW(NULL, self, MAX_PATH);
        EnsureFirewallExceptions(L"FwHost", self, L"MyCAM2 Remote (host)",
                                 ExeDir() + L"ngrok.exe");
    }

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        SetStatus(L"소켓 초기화 실패");
        return false;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) { SetStatus(L"소켓 생성 실패"); WSACleanup(); return false; }

    BOOL reuse = TRUE;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));

    sockaddr_in addr;
    ZeroMemory(&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((u_short)kHostPort);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(s, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR ||
        listen(s, 1) == SOCKET_ERROR) {
        SetStatus(L"로컬 포트 바인딩 실패");
        closesocket(s);
        WSACleanup();
        return false;
    }
    m_listenSock = (UINT_PTR)s;

    InterlockedExchange(&m_running, 1);
    SetStatus(L"ngrok 터널 생성 중...");

    m_hNgrok  = (HANDLE)_beginthreadex(NULL, 0, NgrokThreadStub,  this, 0, NULL);
    m_hAccept = (HANDLE)_beginthreadex(NULL, 0, AcceptThreadStub, this, 0, NULL);
    return true;
}

void CRemoteHost::Stop() {
    if (!m_running && m_listenSock == (UINT_PTR)INVALID_SOCKET) return;
    InterlockedExchange(&m_running, 0);
    InterlockedExchange(&m_connected, 0);

    if (m_clientSock != (UINT_PTR)INVALID_SOCKET) {
        closesocket((SOCKET)m_clientSock);
        m_clientSock = (UINT_PTR)INVALID_SOCKET;
    }
    if (m_listenSock != (UINT_PTR)INVALID_SOCKET) {
        closesocket((SOCKET)m_listenSock);
        m_listenSock = (UINT_PTR)INVALID_SOCKET;
    }

    // AcceptThread owns the capture thread handle (it joins it on disconnect),
    // so we only wait on the accept thread here to avoid a double-close race.
    if (m_hAccept)  { WaitForSingleObject(m_hAccept,  5000); CloseHandle(m_hAccept);  m_hAccept  = NULL; }
    if (m_hNgrok)   { WaitForSingleObject(m_hNgrok,   3000); CloseHandle(m_hNgrok);   m_hNgrok   = NULL; }

    if (m_hNgrokProc) {
        TerminateProcess(m_hNgrokProc, 0);
        CloseHandle(m_hNgrokProc);
        m_hNgrokProc = NULL;
    }
    if (m_hIncoming != INVALID_HANDLE_VALUE) {
        CloseHandle(m_hIncoming);
        m_hIncoming = INVALID_HANDLE_VALUE;
    }
    WSACleanup();
    SetStatus(L"중지됨");
}

unsigned __stdcall CRemoteHost::NgrokThreadStub(void* p)  { ((CRemoteHost*)p)->NgrokThread();  return 0; }
unsigned __stdcall CRemoteHost::AcceptThreadStub(void* p) { ((CRemoteHost*)p)->AcceptThread(); return 0; }
unsigned __stdcall CRemoteHost::CaptureThreadStub(void* p){ ((CRemoteHost*)p)->CaptureThread();return 0; }

unsigned __stdcall CRemoteHost::ConnThreadStub(void* p) {
    ConnParam* param = (ConnParam*)p;
    CRemoteHost* self = param->self;
    UINT_PTR sock = param->sock;
    delete param;
    self->HandleConnection(sock);
    return 0;
}

void CRemoteHost::NgrokThread() {
    std::wstring exe = ExeDir() + L"ngrok.exe";
    if (!PathFileExistsW(exe.c_str())) {
        SetStatus(L"ngrok.exe 를 찾을 수 없습니다. (Release 폴더)");
        Log(exe + L" 없음");
        return;
    }

    // The ngrok authtoken must be pre-configured by the user via
    // "ngrok.exe config add-authtoken <token>". This program never creates or
    // modifies ngrok.yml. Start the HTTP tunnel and keep the process handle.
    wchar_t portStr[16];
    wsprintfW(portStr, L"%d", kHostPort);
    std::wstring cmd = QuotePath(exe) + L" http " + portStr;

    // Diagnostics: this runs on the worker thread, but every line reaches the
    // dialog's log list box only through Log() -> Notify(RN_LOG) ->
    // PostMessage(WM_REMOTE_NOTIFY). No UI control is touched from this thread.
    // 1) ngrok.exe path.  2) the exact command line.
    Log(L"ngrok.exe 경로: " + exe);
    Log(L"실행 명령어: " + cmd);

    // 3) CreateProcess success/failure and GetLastError().
    BOOL  created = FALSE;
    DWORD lastErr = 0;
    m_hNgrokProc = LaunchHidden(cmd, false, &created, &lastErr);
    {
        wchar_t dbg[128];
        wsprintfW(dbg, L"CreateProcess %s (GetLastError=%lu)",
                  created ? L"성공" : L"실패", lastErr);
        Log(dbg);
    }

    if (!m_hNgrokProc) {
        SetStatus(L"ngrok 실행 실패");
        return;
    }

    // 4) Wait 10 seconds for ngrok to come up, then read /api/tunnels. If the
    //    response is empty, retry up to 10 times at 2-second intervals and log
    //    each attempt. Finally log the full raw response.
    Sleep(10000);
    {
        std::string resp;
        for (int attempt = 1; attempt <= 10 && m_running; ++attempt) {
            wchar_t dbg[64];
            wsprintfW(dbg, L"api/tunnels 조회 시도 %d/10", attempt);
            Log(dbg);
            resp = HttpGet(L"http://127.0.0.1:4040/api/tunnels");
            if (!resp.empty()) break;
            if (attempt < 10) Sleep(2000);
        }
        std::wstring wresp(resp.begin(), resp.end());
        Log(L"api/tunnels 응답: " + wresp);
    }

    // Poll the local ngrok API for the public https:// endpoint.
    for (int i = 0; i < 60 && m_running; ++i) {
        std::string json = HttpGet(L"http://127.0.0.1:4040/api/tunnels");
        std::wstring rhost = ParseNgrokHttps(json);
        if (!rhost.empty()) {
            // The ngrok http tunnel is always reached over HTTPS on port 443.
            int rport = 443;
            Log(L"ngrok 주소: https://" + rhost);
            if (!remote::CRemoteMatch::RegisterHost(m_matchCode, rhost, rport)) {
                SetStatus(L"매칭 서버 등록에 실패했습니다.");
                Log(L"매칭 서버 등록 실패");
                return;
            }
            SetStatus(L"등록 완료 - 상담원의 접속을 기다리는 중입니다.");
            Log(L"매칭 서버에 코드 " + m_matchCode + L" 로 등록했습니다.");
            return;
        }
        Sleep(1000);
    }
    if (m_running) SetStatus(L"ngrok 주소를 가져오지 못했습니다.");
}

void CRemoteHost::AcceptThread() {
    while (m_running) {
        sockaddr_in from;
        int fromLen = sizeof(from);
        SOCKET c = accept((SOCKET)m_listenSock, (sockaddr*)&from, &fromLen);
        if (c == INVALID_SOCKET) {
            if (!m_running) break;
            Sleep(50);
            continue;
        }

        BOOL nodelay = TRUE;
        setsockopt(c, IPPROTO_TCP, TCP_NODELAY, (const char*)&nodelay, sizeof(nodelay));

        // Every ngrok-forwarded HTTP request is its own connection (a GET frame
        // stream or a POST input request). Hand each to a dedicated thread so the
        // accept loop keeps servicing the concurrent stream and input connections.
        ConnParam* param = new ConnParam;
        param->self = this;
        param->sock = (UINT_PTR)c;
        HANDLE h = (HANDLE)_beginthreadex(NULL, 0, ConnThreadStub, param, 0, NULL);
        if (!h) { delete param; closesocket(c); continue; }
        CloseHandle(h);
    }
}

void CRemoteHost::HandleConnection(UINT_PTR sockPtr) {
    SOCKET c = (SOCKET)sockPtr;
    std::string method;
    long clen = 0;
    bool keep = false;
    if (!ReadHttpRequest(c, method, clen, keep)) { closesocket(c); return; }

    if (method == "GET") {
        // Downstream frame channel = the session. Reply with the streaming header,
        // publish this socket for sends, then feed frames until the viewer leaves.
        if (!SendAll(c, kStreamResp, (int)(sizeof(kStreamResp) - 1))) { closesocket(c); return; }
        m_clientSock = sockPtr;

        ScreenInfo si;
        si.w = GetSystemMetrics(SM_CXSCREEN);
        si.h = GetSystemMetrics(SM_CYSCREEN);
        SendPacketLocked(MSG_SCREEN_INFO, &si, sizeof(si));

        ControlState cs;
        cs.allowed = m_allowControl ? 1u : 0u;
        SendPacketLocked(MSG_CONTROL_STATE, &cs, sizeof(cs));

        InterlockedExchange(&m_connected, 1);
        Log(L"기사가 접속했습니다.");
        Notify(RN_CONNECTED);

        m_hCapture = (HANDLE)_beginthreadex(NULL, 0, CaptureThreadStub, this, 0, NULL);

        // The viewer sends nothing on the frame socket; block until it closes.
        char tmp[64];
        while (m_running && m_connected) {
            int n = recv(c, tmp, sizeof(tmp), 0);
            if (n <= 0) break;
        }

        InterlockedExchange(&m_connected, 0);
        if (m_clientSock != (UINT_PTR)INVALID_SOCKET) {
            closesocket((SOCKET)m_clientSock);
            m_clientSock = (UINT_PTR)INVALID_SOCKET;
        }
        if (m_hCapture) {
            WaitForSingleObject(m_hCapture, 3000);
            CloseHandle(m_hCapture);
            m_hCapture = NULL;
        }
        if (m_hIncoming != INVALID_HANDLE_VALUE) {
            CloseHandle(m_hIncoming);
            m_hIncoming = INVALID_HANDLE_VALUE;
        }
        SetFileProgress(false, 0, L"");
        if (m_running) {
            Log(L"기사 접속이 종료되었습니다.");
            Notify(RN_DISCONNECTED);
        }
        return;
    }

    if (method == "POST") {
        // Input channel: each request body carries one or more framed packets.
        // Keep-alive lets the viewer reuse this connection for subsequent packets.
        for (;;) {
            std::vector<char> body;
            if (clen > 0) {
                if ((DWORD)clen > kMaxPacket) break;
                body.resize((size_t)clen);
                if (!RecvAll(c, &body[0], clen)) break;
            }
            size_t off = 0;
            while (off + sizeof(PacketHeader) <= body.size()) {
                PacketHeader h;
                memcpy(&h, &body[off], sizeof(h));
                if (h.magic != kMagic) break;
                if (h.length > kMaxPacket) break;
                if (off + sizeof(h) + h.length > body.size()) break;
                std::vector<char> pl(body.begin() + off + sizeof(h),
                                     body.begin() + off + sizeof(h) + h.length);
                HandleIncomingPacket(h.type, pl);
                off += sizeof(h) + h.length;
            }
            if (!SendAll(c, kPostResp, (int)(sizeof(kPostResp) - 1))) break;
            if (!keep || !m_running) break;
            if (!ReadHttpRequest(c, method, clen, keep) || method != "POST") break;
        }
        closesocket(c);
        return;
    }

    closesocket(c);
}

void CRemoteHost::CaptureThread() {
    DWORD lastHash = 0;
    while (m_running && m_connected) {
        int w = 0, h = 0;
        void* bits = NULL;
        HBITMAP hb = CaptureDesktopDIB(&w, &h, &bits);
        if (hb) {
            DWORD hh = FrameHash(bits, w, h);
            if (hh != lastHash) {
                std::vector<BYTE> jpg;
                if (EncodeHBitmapToJpeg(hb, 60, jpg)) {
                    std::vector<char> buf(sizeof(FrameHdr) + jpg.size());
                    FrameHdr fh;
                    fh.w = w; fh.h = h; fh.jpegBytes = (DWORD)jpg.size();
                    memcpy(&buf[0], &fh, sizeof(fh));
                    if (!jpg.empty()) memcpy(&buf[sizeof(fh)], &jpg[0], jpg.size());
                    if (!SendPacketLocked(MSG_FRAME, &buf[0], (DWORD)buf.size())) {
                        DeleteObject(hb);
                        break;
                    }
                    lastHash = hh;
                }
            }
            DeleteObject(hb);
        }
        Sleep(100); // ~10 fps target
    }
}

void CRemoteHost::ApplyMouse(const void* ev) {
    const MouseEvent* m = (const MouseEvent*)ev;
    INPUT in;
    ZeroMemory(&in, sizeof(in));
    in.type = INPUT_MOUSE;
    in.mi.dx = m->nx;
    in.mi.dy = m->ny;
    DWORD f = MOUSEEVENTF_ABSOLUTE;
    if (m->flags & RMF_MOVE)  f |= MOUSEEVENTF_MOVE;
    if (m->flags & RMF_LDOWN) f |= MOUSEEVENTF_LEFTDOWN;
    if (m->flags & RMF_LUP)   f |= MOUSEEVENTF_LEFTUP;
    if (m->flags & RMF_RDOWN) f |= MOUSEEVENTF_RIGHTDOWN;
    if (m->flags & RMF_RUP)   f |= MOUSEEVENTF_RIGHTUP;
    if (m->flags & RMF_MDOWN) f |= MOUSEEVENTF_MIDDLEDOWN;
    if (m->flags & RMF_MUP)   f |= MOUSEEVENTF_MIDDLEUP;
    if (m->flags & RMF_WHEEL) { f |= MOUSEEVENTF_WHEEL; in.mi.mouseData = (DWORD)m->wheel; }
    in.mi.dwFlags = f;
    SendInput(1, &in, sizeof(INPUT));
}

void CRemoteHost::ApplyKey(const void* ev) {
    const KeyEvent* k = (const KeyEvent*)ev;
    INPUT in;
    ZeroMemory(&in, sizeof(in));
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = (WORD)k->vk;
    in.ki.wScan = (WORD)k->scan;
    DWORD f = 0;
    if (k->flags & RKF_UP)       f |= KEYEVENTF_KEYUP;
    if (k->flags & RKF_EXTENDED) f |= KEYEVENTF_EXTENDEDKEY;
    in.ki.dwFlags = f;
    SendInput(1, &in, sizeof(INPUT));
}

void CRemoteHost::HandleIncomingPacket(DWORD type, std::vector<char>& pl) {
    switch (type) {
        case MSG_INPUT_MOUSE:
            if (m_allowControl && pl.size() >= sizeof(MouseEvent)) ApplyMouse(&pl[0]);
            break;
        case MSG_INPUT_KEY:
            if (m_allowControl && pl.size() >= sizeof(KeyEvent)) ApplyKey(&pl[0]);
            break;
        case MSG_FILE_BEGIN:
            if (pl.size() >= sizeof(FileBegin)) {
                const FileBegin* fb = (const FileBegin*)&pl[0];
                std::wstring dir = ExeDir() + L"RemoteFiles";
                CreateDirectoryW(dir.c_str(), NULL);
                wchar_t name[260];
                lstrcpynW(name, fb->name, 260);
                std::wstring full = dir + L"\\" + name;
                if (m_hIncoming != INVALID_HANDLE_VALUE) CloseHandle(m_hIncoming);
                m_hIncoming = CreateFileW(full.c_str(), GENERIC_WRITE, 0, NULL,
                                          CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
                Log(L"파일 수신 시작: " + std::wstring(name));
                m_incomingTotal = fb->size;
                m_incomingReceived = 0;
                m_incomingLastPct = -1;
                m_incomingName = name;
                SetFileProgress(true, 0, L"받는 중: " + m_incomingName);
            }
            break;
        case MSG_FILE_DATA:
            if (m_hIncoming != INVALID_HANDLE_VALUE && !pl.empty()) {
                DWORD written = 0;
                WriteFile(m_hIncoming, &pl[0], (DWORD)pl.size(), &written, NULL);
                m_incomingReceived += pl.size();
                int pct = m_incomingTotal
                    ? (int)((m_incomingReceived * 100) / m_incomingTotal) : 0;
                if (pct != m_incomingLastPct) {
                    m_incomingLastPct = pct;
                    SetFileProgress(true, pct, L"받는 중: " + m_incomingName);
                }
            }
            break;
        case MSG_FILE_END:
            if (m_hIncoming != INVALID_HANDLE_VALUE) {
                CloseHandle(m_hIncoming);
                m_hIncoming = INVALID_HANDLE_VALUE;
                Log(L"파일 수신 완료 (RemoteFiles 폴더).");
                SetFileProgress(false, 100, L"수신 완료: " + m_incomingName);
            }
            break;
        case MSG_PING:
            SendPacketLocked(MSG_PONG, NULL, 0);
            break;
        default:
            break;
    }
}

unsigned __stdcall CRemoteHost::SendFileThreadStub(void* p) {
    SendFileParam* param = (SendFileParam*)p;
    CRemoteHost* self = param->self;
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
    unsigned __int64 total = (unsigned __int64)sz.QuadPart;

    const wchar_t* base = wcsrchr(path.c_str(), L'\\');
    base = base ? base + 1 : path.c_str();

    FileBegin fb;
    ZeroMemory(&fb, sizeof(fb));
    lstrcpynW(fb.name, base, 260);
    fb.size = total;
    self->SendPacketLocked(MSG_FILE_BEGIN, &fb, sizeof(fb));

    std::wstring sendLabel = std::wstring(L"보내는 중: ") + base;
    self->SetFileProgress(true, 0, sendLabel);

    std::vector<char> chunk(64 * 1024);
    DWORD read = 0;
    bool ok = true;
    unsigned __int64 sent = 0;
    int lastPct = -1;
    while (ReadFile(hf, &chunk[0], (DWORD)chunk.size(), &read, NULL) && read > 0) {
        if (!self->SendPacketLocked(MSG_FILE_DATA, &chunk[0], read)) { ok = false; break; }
        sent += read;
        int pct = total ? (int)((sent * 100) / total) : 100;
        if (pct != lastPct) {
            lastPct = pct;
            self->SetFileProgress(true, pct, sendLabel);
        }
    }
    CloseHandle(hf);
    self->SendPacketLocked(MSG_FILE_END, NULL, 0);
    self->Log(ok ? (L"파일 전송 완료: " + std::wstring(base))
                 : L"파일 전송이 중단되었습니다.");
    self->SetFileProgress(false, ok ? 100 : (lastPct < 0 ? 0 : lastPct),
                          ok ? (std::wstring(L"전송 완료: ") + base)
                             : std::wstring(L"전송 중단"));
    return 0;
}

bool CRemoteHost::SendFileToViewer(const std::wstring& path) {
    if (!m_connected) return false;
    SendFileParam* param = new SendFileParam;
    param->self = this;
    param->path = path;
    HANDLE h = (HANDLE)_beginthreadex(NULL, 0, SendFileThreadStub, param, 0, NULL);
    if (!h) { delete param; return false; }
    CloseHandle(h);
    return true;
}
