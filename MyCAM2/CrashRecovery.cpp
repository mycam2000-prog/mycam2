#include "stdafx.h"
#include "CrashRecovery.h"
#include <shlobj.h>
#include <shellapi.h>
#include <tlhelp32.h>

// ------------------------------------------------------------
// Internal helpers
// ------------------------------------------------------------

static void BuildRecoveryDir(TCHAR* szOut, int nMax)
{
    TCHAR szAppData[MAX_PATH] = { 0 };
    GetEnvironmentVariable(_T("APPDATA"), szAppData, MAX_PATH);
    _sntprintf(szOut, nMax - 1, _T("%s\\Worldtek\\MyCAM2"), szAppData);
    szOut[nMax - 1] = 0;
}

static void WriteWatchdogLog(LPCTSTR szMsg)
{
    TCHAR szDir[MAX_PATH] = { 0 };
    BuildRecoveryDir(szDir, MAX_PATH);
    SHCreateDirectoryEx(NULL, szDir, NULL);

    TCHAR szLog[MAX_PATH * 2] = { 0 };
    _sntprintf(szLog, MAX_PATH * 2 - 1, _T("%s\\watchdog.log"), szDir);

    HANDLE hFile = CreateFile(szLog, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) return;
    SetFilePointer(hFile, 0, NULL, FILE_END);
    char buf[512] = { 0 };
    WideCharToMultiByte(CP_ACP, 0, szMsg, -1, buf, sizeof(buf) - 1, NULL, NULL);
    DWORD dw = 0;
    WriteFile(hFile, buf, (DWORD)strlen(buf), &dw, NULL);
    WriteFile(hFile, "\r\n", 2, &dw, NULL);
    CloseHandle(hFile);
}

// Find the PID of explorer.exe (first instance)
static DWORD FindExplorerPID()
{
    DWORD dwPID = 0;
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32 pe;
    memset(&pe, 0, sizeof(pe));
    pe.dwSize = sizeof(pe);
    if (Process32First(hSnap, &pe))
    {
        do {
            if (_tcsicmp(pe.szExeFile, _T("explorer.exe")) == 0)
            {
                dwPID = pe.th32ProcessID;
                break;
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);
    return dwPID;
}

// Create a process reparented to explorer.exe so it is outside VS's job object.
// Falls back to ShellExecuteEx, then plain CreateProcess.
static BOOL SpawnOutsideJob(LPTSTR szCmd, BOOL bVisible)
{
    // ---- Attempt 1: reparent to explorer.exe ----
    DWORD dwExpPID = FindExplorerPID();
    if (dwExpPID)
    {
        HANDLE hExp = OpenProcess(PROCESS_CREATE_PROCESS, FALSE, dwExpPID);
        if (hExp)
        {
            SIZE_T cbAttr = 0;
            InitializeProcThreadAttributeList(NULL, 1, 0, &cbAttr);
            LPPROC_THREAD_ATTRIBUTE_LIST pAttr =
                (LPPROC_THREAD_ATTRIBUTE_LIST)HeapAlloc(GetProcessHeap(), 0, cbAttr);
            if (pAttr && InitializeProcThreadAttributeList(pAttr, 1, 0, &cbAttr)
                && UpdateProcThreadAttribute(pAttr, 0,
                       PROC_THREAD_ATTRIBUTE_PARENT_PROCESS,
                       &hExp, sizeof(hExp), NULL, NULL))
            {
                STARTUPINFOEX siex;
                memset(&siex, 0, sizeof(siex));
                siex.StartupInfo.cb = sizeof(siex);
                siex.lpAttributeList = pAttr;
                PROCESS_INFORMATION pi;
                memset(&pi, 0, sizeof(pi));
                BOOL bOk = CreateProcess(NULL, szCmd, NULL, NULL, FALSE,
                    EXTENDED_STARTUPINFO_PRESENT | CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP,
                    NULL, NULL, &siex.StartupInfo, &pi);
                DeleteProcThreadAttributeList(pAttr);
                HeapFree(GetProcessHeap(), 0, pAttr);
                CloseHandle(hExp);
                if (bOk)
                {
                    CloseHandle(pi.hProcess);
                    CloseHandle(pi.hThread);
                    WriteWatchdogLog(_T("[spawn] reparent to explorer: OK"));
                    return TRUE;
                }
            }
            else
            {
                if (pAttr) HeapFree(GetProcessHeap(), 0, pAttr);
                CloseHandle(hExp);
            }
        }
    }
    WriteWatchdogLog(_T("[spawn] reparent failed, trying ShellExecuteEx"));

    // ---- Attempt 2: ShellExecuteEx ----
    SHELLEXECUTEINFO sei;
    memset(&sei, 0, sizeof(sei));
    sei.cbSize = sizeof(sei);
    sei.fMask  = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI;
    sei.lpVerb = _T("open");
    sei.lpFile = szCmd;  // full cmd including args won't work; split below
    sei.nShow  = bVisible ? SW_SHOWNORMAL : SW_HIDE;

    // ShellExecuteEx needs file and parameters separate
    // szCmd is like: "path\exe" /watchdog 123  -- extract exe and params
    TCHAR szFile[MAX_PATH] = { 0 };
    TCHAR szParams[64]     = { 0 };
    if (szCmd[0] == _T('"'))
    {
        TCHAR* pEnd = _tcschr(szCmd + 1, _T('"'));
        if (pEnd)
        {
            int len = (int)(pEnd - (szCmd + 1));
            _tcsncpy(szFile, szCmd + 1, len);
            szFile[len] = 0;
            _tcscpy(szParams, pEnd + 1);
            // trim leading space
            TCHAR* ps = szParams;
            while (*ps == _T(' ')) ++ps;
            if (ps != szParams) memmove(szParams, ps, (_tcslen(ps) + 1) * sizeof(TCHAR));
        }
    }
    sei.lpFile       = szFile[0] ? szFile : szCmd;
    sei.lpParameters = szFile[0] ? szParams : NULL;

    if (ShellExecuteEx(&sei))
    {
        if (sei.hProcess) CloseHandle(sei.hProcess);
        WriteWatchdogLog(_T("[spawn] ShellExecuteEx: OK"));
        return TRUE;
    }
    WriteWatchdogLog(_T("[spawn] ShellExecuteEx failed, trying CreateProcess"));

    // ---- Attempt 3: plain CreateProcess ----
    STARTUPINFO si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi;
    memset(&pi, 0, sizeof(pi));
    if (CreateProcess(NULL, szCmd, NULL, NULL, FALSE,
                      CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP | CREATE_BREAKAWAY_FROM_JOB,
                      NULL, NULL, &si, &pi))
    {
        CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
        WriteWatchdogLog(_T("[spawn] CreateProcess breakaway: OK"));
        return TRUE;
    }
    if (CreateProcess(NULL, szCmd, NULL, NULL, FALSE,
                      CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP,
                      NULL, NULL, &si, &pi))
    {
        CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
        WriteWatchdogLog(_T("[spawn] CreateProcess plain: OK"));
        return TRUE;
    }
    WriteWatchdogLog(_T("[spawn] all methods FAILED"));
    return FALSE;
}

// ------------------------------------------------------------
// Public API
// ------------------------------------------------------------

CString GetCrashRecoveryPath()
{
    TCHAR szDir[MAX_PATH] = { 0 };
    BuildRecoveryDir(szDir, MAX_PATH);
    return CString(szDir) + _T("\\crash_recovery.emt");
}

void EnsureRecoveryDir()
{
    TCHAR szDir[MAX_PATH] = { 0 };
    BuildRecoveryDir(szDir, MAX_PATH);
    SHCreateDirectoryEx(NULL, szDir, NULL);
}

static LONG WINAPI CrashHandler(EXCEPTION_POINTERS* /*pInfo*/)
{
    return EXCEPTION_CONTINUE_SEARCH;
}

void InstallCrashRecoveryHandler()
{
    SetUnhandledExceptionFilter(CrashHandler);
}

// ------------------------------------------------------------
// Watchdog
// ------------------------------------------------------------

BOOL IsWatchdogMode(LPCTSTR lpszCmdLine)
{
    if (lpszCmdLine == NULL) return FALSE;
    return (_tcsstr(lpszCmdLine, _T("/watchdog")) != NULL) ? TRUE : FALSE;
}

void SpawnWatchdog()
{
    TCHAR szExe[MAX_PATH] = { 0 };
    GetModuleFileName(NULL, szExe, MAX_PATH);

    TCHAR szCmd[MAX_PATH + 32] = { 0 };
    _sntprintf(szCmd, MAX_PATH + 31, _T("\"%s\" /watchdog %lu"),
               szExe, GetCurrentProcessId());

    SpawnOutsideJob(szCmd, FALSE);
}

void RunWatchdog(LPCTSTR lpszCmdLine)
{
    WriteWatchdogLog(_T("[watchdog] started"));

    // Report whether we escaped the job object
    BOOL bInJob = FALSE;
    IsProcessInJob(GetCurrentProcess(), NULL, &bInJob);
    WriteWatchdogLog(bInJob ? _T("[watchdog] WARNING: still in job object!")
                            : _T("[watchdog] OK: not in job object"));

    DWORD dwParentPID = 0;
    const TCHAR* p = _tcsstr(lpszCmdLine, _T("/watchdog"));
    if (p)
    {
        p += 9;
        while (*p == _T(' ')) ++p;
        dwParentPID = (DWORD)_ttoi(p);
    }

    TCHAR szMsg[64] = { 0 };
    _sntprintf(szMsg, 63, _T("[watchdog] parent PID=%lu"), dwParentPID);
    WriteWatchdogLog(szMsg);

    if (dwParentPID == 0)
    {
        WriteWatchdogLog(_T("[watchdog] ERROR: PID=0, exit"));
        return;
    }

    HANDLE hParent = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_INFORMATION,
                                  FALSE, dwParentPID);
    if (hParent == NULL)
    {
        WriteWatchdogLog(_T("[watchdog] ERROR: OpenProcess failed"));
        return;
    }

    WriteWatchdogLog(_T("[watchdog] waiting for parent..."));
    WaitForSingleObject(hParent, INFINITE);
    CloseHandle(hParent);
    WriteWatchdogLog(_T("[watchdog] parent exited"));

    TCHAR szAppData[MAX_PATH] = { 0 };
    GetEnvironmentVariable(_T("APPDATA"), szAppData, MAX_PATH);
    TCHAR szRecovery[MAX_PATH * 2] = { 0 };
    _sntprintf(szRecovery, MAX_PATH * 2 - 1,
               _T("%s\\Worldtek\\MyCAM2\\crash_recovery.emt"), szAppData);

    if (GetFileAttributes(szRecovery) == INVALID_FILE_ATTRIBUTES)
    {
        WriteWatchdogLog(_T("[watchdog] no recovery file, clean exit"));
        return;
    }

    WriteWatchdogLog(_T("[watchdog] recovery file found, restarting..."));

    TCHAR szExe[MAX_PATH] = { 0 };
    GetModuleFileName(NULL, szExe, MAX_PATH);
    TCHAR szCmd[MAX_PATH + 4] = { 0 };
    _sntprintf(szCmd, MAX_PATH + 3, _T("\"%s\""), szExe);

    // Need COM for ShellExecuteEx (not initialized in watchdog mode)
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    SpawnOutsideJob(szCmd, TRUE);
    CoUninitialize();
}

// ------------------------------------------------------------
// Startup recovery check
// ------------------------------------------------------------

BOOL CheckCrashRecovery()
{
    CString strRecovery = GetCrashRecoveryPath();

    if (GetFileAttributes(strRecovery) == INVALID_FILE_ATTRIBUTES)
        return FALSE;

    int nRes = AfxMessageBox(
        _T("MyCAM2 was not closed normally.\n")
        _T("Would you like to recover the last autosaved data?"),
        MB_YESNO | MB_ICONQUESTION);

    if (nRes != IDYES)
    {
        DeleteFile(strRecovery);
        return FALSE;
    }
    return TRUE;
}

void WriteAutosaveLog(LPCTSTR szMsg)
{
    WriteWatchdogLog(szMsg);
}

void CleanupCrashRecoveryFiles()
{
    DeleteFile(GetCrashRecoveryPath());
}
