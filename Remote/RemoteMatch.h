#pragma once
// -----------------------------------------------------------------------------
// CRemoteMatch - talks to the TeamViewer-style matching server (remote_match.php)
// and to the local ngrok API. Shared by both the host (MyCAM2) and the viewer
// (MyCAM2Viewer). Pure Win32 + WinINet, no MFC, so it can be compiled without the
// precompiled header in either project.
//
// Flow:
//   viewer  : IssueCode(code)            -> server marks the code "waiting"
//   host    : QueryNgrokTcp()/RegisterHost(code, host, port)
//   viewer  : QueryCode(code, ...)       -> "ready" once the host has registered
//   viewer  : DeleteCode(code)           -> one-shot record removed after connect
// -----------------------------------------------------------------------------
#include <windows.h>
#include <string>

namespace remote {

// Matching-server URL. Defined in exactly one place; switch to HTTPS here once
// the hosting supports it. MYCAM2_MATCH_URL may be predefined (e.g. via a build
// /D or /FI) to redirect at compile time for local testing.
#ifndef MYCAM2_MATCH_URL
#define MYCAM2_MATCH_URL L"http://worldtek.co.kr/remote_match.php"
#endif
static const wchar_t* MATCH_URL = MYCAM2_MATCH_URL;

class CRemoteMatch
{
public:
    // Viewer: register a freshly issued 6-digit code (state = waiting).
    static bool IssueCode(const std::wstring& code);

    // Host: publish the ngrok tcp endpoint for a code (state = ready).
    static bool RegisterHost(const std::wstring& code, const std::wstring& host, int port);

    // Viewer poll. Returns true when the server answered; sets ready=true and
    // fills host/port once the host has registered.
    static bool QueryCode(const std::wstring& code, bool& ready, std::wstring& host, int& port);

    // Viewer: remove the one-shot record after a successful connect.
    static bool DeleteCode(const std::wstring& code);

    // Reads the local ngrok API (http://127.0.0.1:4040/api/tunnels) and returns
    // "host:port" of the first tcp:// tunnel, or an empty string.
    static std::wstring QueryNgrokTcp();

    // Splits "host:port" into its parts. Returns false on a malformed input.
    static bool SplitHostPort(const std::wstring& hostPort, std::wstring& host, int& port);
};

} // namespace remote
