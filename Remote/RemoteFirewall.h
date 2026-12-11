#pragma once
// -----------------------------------------------------------------------------
// Adds Windows Firewall exceptions for the remote support programs.
// Header-only. Adding an "allow" rule requires administrator rights, so this
// first tries a silent (non-elevated) netsh call and, only if that is denied,
// re-runs it once through a UAC elevation prompt. Success is remembered per
// user in HKCU so the prompt appears at most once.
// -----------------------------------------------------------------------------
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>

#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "advapi32.lib")

namespace remote {

inline bool FirewallFlagSet(const wchar_t* valueName) {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\MyCAM2\\Remote", 0,
                      KEY_READ, &hKey) != ERROR_SUCCESS)
        return false;
    DWORD val = 0, sz = sizeof(val), type = 0;
    LONG r = RegQueryValueExW(hKey, valueName, NULL, &type, (LPBYTE)&val, &sz);
    RegCloseKey(hKey);
    return (r == ERROR_SUCCESS && type == REG_DWORD && val == 1);
}

inline void SetFirewallFlag(const wchar_t* valueName) {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\MyCAM2\\Remote", 0, NULL,
                        0, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        DWORD val = 1;
        RegSetValueExW(hKey, valueName, 0, REG_DWORD, (const BYTE*)&val, sizeof(val));
        RegCloseKey(hKey);
    }
}

// Builds the netsh commands (delete old + add inbound & outbound allow) for one
// program, chained with cmd '&'.
inline std::wstring FwRuleCmds(const std::wstring& name, const std::wstring& exe) {
    const std::wstring q = L"\"";
    std::wstring s;
    s += L"netsh advfirewall firewall delete rule name=" + q + name + q + L" >nul 2>&1 & ";
    s += L"netsh advfirewall firewall add rule name=" + q + name + q +
         L" dir=in action=allow program=" + q + exe + q + L" enable=yes & ";
    s += L"netsh advfirewall firewall add rule name=" + q + name + q +
         L" dir=out action=allow program=" + q + exe + q + L" enable=yes";
    return s;
}

// Runs "cmd.exe <params>" hidden without elevation. Returns true on exit code 0.
inline bool FwRunDirect(const std::wstring& params) {
    std::wstring cmd = L"cmd.exe " + params;
    STARTUPINFOW si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof(pi));

    std::vector<wchar_t> buf(cmd.begin(), cmd.end());
    buf.push_back(L'\0');
    if (!CreateProcessW(NULL, &buf[0], NULL, NULL, FALSE,
                        CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
        return false;
    CloseHandle(pi.hThread);
    WaitForSingleObject(pi.hProcess, 20000);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    return code == 0;
}

// Runs "cmd.exe <params>" elevated (UAC prompt). Returns true on exit code 0.
inline bool FwRunElevated(const std::wstring& params) {
    SHELLEXECUTEINFOW sei;
    ZeroMemory(&sei, sizeof(sei));
    sei.cbSize = sizeof(sei);
    sei.fMask  = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NO_CONSOLE;
    sei.lpVerb = L"runas";
    sei.lpFile = L"cmd.exe";
    sei.lpParameters = params.c_str();
    sei.nShow = SW_HIDE;
    if (!ShellExecuteExW(&sei) || !sei.hProcess) return false;
    WaitForSingleObject(sei.hProcess, 30000);
    DWORD code = 1;
    GetExitCodeProcess(sei.hProcess, &code);
    CloseHandle(sei.hProcess);
    return code == 0;
}

// Ensures firewall exceptions for mainExe (and optional ngrokExe) exist.
// flagName scopes the "done" marker (e.g. L"FwHost" / L"FwViewer").
// Best-effort: does nothing harmful if the user declines the UAC prompt.
inline void EnsureFirewallExceptions(const std::wstring& flagName,
                                     const std::wstring& mainExe,
                                     const std::wstring& mainName,
                                     const std::wstring& ngrokExe) {
    if (FirewallFlagSet(flagName.c_str())) return;

    std::wstring params = L"/c " + FwRuleCmds(mainName, mainExe);
    if (!ngrokExe.empty())
        params += L" & " + FwRuleCmds(L"MyCAM2 Remote (ngrok)", ngrokExe);

    if (FwRunDirect(params) || FwRunElevated(params))
        SetFirewallFlag(flagName.c_str());
}

} // namespace remote
