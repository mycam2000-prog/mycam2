#pragma once
// -----------------------------------------------------------------------------
// Reads the ngrok authtoken from remote.ini:
//   [ngrok]
//   authtoken=<token>
// Header-only.
// -----------------------------------------------------------------------------
#include <windows.h>
#include <string>

namespace remote {

inline std::wstring TrimWs(const std::wstring& in) {
    size_t b = 0, e = in.size();
    while (b < e && (in[b] == L' ' || in[b] == L'\t')) ++b;
    while (e > b && (in[e-1] == L' ' || in[e-1] == L'\t' ||
                     in[e-1] == L'\r' || in[e-1] == L'\n')) --e;
    return in.substr(b, e - b);
}

inline std::wstring ReadNgrokToken(const std::wstring& iniPath) {
    WCHAR buf[1024];
    DWORD n = GetPrivateProfileStringW(L"ngrok", L"authtoken", L"",
                                       buf, 1024, iniPath.c_str());
    return TrimWs(std::wstring(buf, n));
}

} // namespace remote
