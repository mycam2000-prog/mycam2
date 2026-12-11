// -----------------------------------------------------------------------------
// CRemoteMatch implementation. Kept free of the MFC precompiled header so it can
// be shared between MyCAM2 (host) and MyCAM2Viewer (viewer). ASCII-only: every
// user-visible string lives in the calling dialog, not here.
// -----------------------------------------------------------------------------
#include <windows.h>
#include <wininet.h>
#include <string>
#include <stdlib.h>

#include "RemoteMatch.h"

#pragma comment(lib, "wininet.lib")

namespace remote {

namespace {

// Simple HTTP GET via WinInet. Returns the response body (empty on failure).
std::string HttpGetA(const std::wstring& url) {
    std::string body;
    HINTERNET hNet = InternetOpenW(L"MyCAM2Match", INTERNET_OPEN_TYPE_PRECONFIG,
                                   NULL, NULL, 0);
    if (!hNet) return body;
    HINTERNET hUrl = InternetOpenUrlW(hNet, url.c_str(), NULL, 0,
                                      INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE |
                                      INTERNET_FLAG_PRAGMA_NOCACHE, 0);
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

// Extracts the value of "key" from a flat JSON string. Handles both quoted
// ("key":"value") and unquoted numeric ("key":123) values.
bool JsonFindValue(const std::string& j, const char* key, std::string& out) {
    std::string pat = std::string("\"") + key + "\"";
    size_t p = j.find(pat);
    if (p == std::string::npos) return false;
    p = j.find(':', p + pat.size());
    if (p == std::string::npos) return false;
    ++p;
    while (p < j.size() && (j[p] == ' ' || j[p] == '\t')) ++p;
    if (p < j.size() && j[p] == '"') {
        ++p;
        size_t e = j.find('"', p);
        if (e == std::string::npos) return false;
        out = j.substr(p, e - p);
        return true;
    }
    size_t e = p;
    while (e < j.size() && j[e] != ',' && j[e] != '}' && j[e] != ' ') ++e;
    out = j.substr(p, e - p);
    return !out.empty();
}

std::wstring Widen(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
    if (n <= 0) return L"";
    std::wstring w((size_t)n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}

} // namespace

bool CRemoteMatch::IssueCode(const std::wstring& code) {
    std::wstring url = std::wstring(MATCH_URL) + L"?action=issue&code=" + code;
    std::string r = HttpGetA(url);
    return r.find("waiting") != std::string::npos ||
           r.find("ready")   != std::string::npos;
}

bool CRemoteMatch::RegisterHost(const std::wstring& code, const std::wstring& host, int port) {
    wchar_t portStr[16];
    wsprintfW(portStr, L"%d", port);
    std::wstring url = std::wstring(MATCH_URL) + L"?action=register&code=" + code +
                       L"&host=" + host + L"&port=" + portStr;
    std::string r = HttpGetA(url);
    return r.find("ready") != std::string::npos;
}

bool CRemoteMatch::QueryCode(const std::wstring& code, bool& ready,
                             std::wstring& host, int& port) {
    ready = false;
    std::wstring url = std::wstring(MATCH_URL) + L"?action=query&code=" + code;
    std::string r = HttpGetA(url);
    if (r.empty()) return false; // no answer from the server
    std::string status;
    if (!JsonFindValue(r, "status", status)) return false;
    if (status == "ready") {
        std::string h, p;
        if (JsonFindValue(r, "host", h) && JsonFindValue(r, "port", p)) {
            host  = Widen(h);
            port  = atoi(p.c_str());
            ready = (port > 0 && !host.empty());
        }
    }
    return true;
}

bool CRemoteMatch::DeleteCode(const std::wstring& code) {
    std::wstring url = std::wstring(MATCH_URL) + L"?action=delete&code=" + code;
    std::string r = HttpGetA(url);
    return !r.empty();
}

std::wstring CRemoteMatch::QueryNgrokTcp() {
    std::string json = HttpGetA(L"http://127.0.0.1:4040/api/tunnels");
    const char* key = "tcp://";
    size_t pos = json.find("\"public_url\":\"tcp://");
    if (pos == std::string::npos) pos = json.find(key);
    else                          pos = json.find(key, pos);
    if (pos == std::string::npos) return L"";
    pos += strlen(key);
    size_t end = json.find('"', pos);
    if (end == std::string::npos) return L"";
    std::string hp = json.substr(pos, end - pos);
    return std::wstring(hp.begin(), hp.end());
}

bool CRemoteMatch::SplitHostPort(const std::wstring& hostPort, std::wstring& host, int& port) {
    size_t c = hostPort.rfind(L':');
    if (c == std::wstring::npos || c == 0 || c + 1 >= hostPort.size()) return false;
    host = hostPort.substr(0, c);
    port = _wtoi(hostPort.substr(c + 1).c_str());
    return port > 0;
}

} // namespace remote
