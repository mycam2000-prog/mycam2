// DwgConvert.cpp
#include "stdafx.h"
#include "DwgConvert.h"
#include "DwgProgressDlg.h"
#include <process.h>
#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

// ============================================================
//  Global state  (access only from main thread except g_hThread)
// ============================================================

// Progress dialog (main thread only)
static CDwgProgressDlg* g_pProgressDlg = NULL;

void DwgProgressStart(HWND hParent)
{
    if (g_pProgressDlg) return;
    g_pProgressDlg = new CDwgProgressDlg(CWnd::FromHandle(hParent));
    g_pProgressDlg->Start();
}

void DwgProgressStop()
{
    if (g_pProgressDlg) {
        g_pProgressDlg->Stop();
        delete g_pProgressDlg;
        g_pProgressDlg = NULL;
    }
}

static HANDLE             g_hThread  = NULL;   // conversion thread handle
static DwgConvertResult*  g_pResult  = NULL;   // result written by worker
static CRITICAL_SECTION   g_cs;
static BOOL               g_csInited = FALSE;

static void CS_Init()
{
    if (!g_csInited) {
        InitializeCriticalSection(&g_cs);
        g_csInited = TRUE;
    }
}

// Worker writes result here; main thread reads with DwgTakeResult()
static void StoreResult(DwgConvertResult* p)
{
    CS_Init();
    EnterCriticalSection(&g_cs);
    delete g_pResult;   // discard previous if any
    g_pResult = p;
    LeaveCriticalSection(&g_cs);
}

DwgConvertResult* DwgTakeResult()
{
    CS_Init();
    EnterCriticalSection(&g_cs);
    DwgConvertResult* p = g_pResult;
    g_pResult = NULL;
    LeaveCriticalSection(&g_cs);
    return p;
}

// ============================================================
//  Thread parameter  (plain POD)
// ============================================================

struct DwgConvertParam
{
    wchar_t dwgPath[MAX_PATH];
    wchar_t odaExe[MAX_PATH];
    wchar_t tempDir[MAX_PATH];
    wchar_t fileName[MAX_PATH];
    HWND    hNotify;
};

// ============================================================
//  Find ODA File Converter
// ============================================================

static BOOL FindOdaExe(wchar_t* out, int maxLen)
{
    out[0] = L'\0';

    static const wchar_t* s_keys[] = {
        L"SOFTWARE\\ODA\\ODAFileConverter",
        L"SOFTWARE\\ODA\\ODAFileConverter 27.1.0",
        L"SOFTWARE\\ODA\\ODAFileConverter 27.0",
        L"SOFTWARE\\ODA\\ODAFileConverter 26.12",
        L"SOFTWARE\\ODA\\ODAFileConverter 25.12",
        L"SOFTWARE\\ODA\\ODAFileConverter 24.12",
        L"SOFTWARE\\ODA\\ODAFileConverter 23.12",
        L"SOFTWARE\\ODA\\ODAFileConverter 22.12",
        L"SOFTWARE\\ODA\\ODAFileConverter 21.12",
        L"SOFTWARE\\ODA\\Teigha File Converter",
        NULL
    };
    static const REGSAM s_views[] = {
        KEY_READ|KEY_WOW64_32KEY,
        KEY_READ|KEY_WOW64_64KEY,
        KEY_READ, 0
    };

    for (int vi = 0; s_views[vi]; ++vi)
    for (int ki = 0; s_keys[ki];  ++ki)
    {
        HKEY hKey = NULL;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, s_keys[ki], 0,
                          s_views[vi], &hKey) != ERROR_SUCCESS) continue;
        wchar_t dir[MAX_PATH] = {0};
        DWORD type=0, size=sizeof(dir);
        LONG ret = RegQueryValueExW(hKey, L"Install_Dir", NULL,
                                    &type, (LPBYTE)dir, &size);
        if (ret != ERROR_SUCCESS || !dir[0]) {
            size = sizeof(dir);
            RegQueryValueExW(hKey, L"", NULL, &type, (LPBYTE)dir, &size);
        }
        RegCloseKey(hKey);
        if (dir[0]) {
            wchar_t exe[MAX_PATH];
            wcscpy_s(exe, MAX_PATH, dir);
            if (exe[wcslen(exe)-1] != L'\\')
                wcscat_s(exe, MAX_PATH, L"\\");
            wcscat_s(exe, MAX_PATH, L"ODAFileConverter.exe");
            if (GetFileAttributesW(exe) != INVALID_FILE_ATTRIBUTES) {
                wcscpy_s(out, maxLen, exe);
                return TRUE;
            }
        }
    }

    static const wchar_t* s_def[] = {
        L"C:\\Program Files\\ODA\\ODAFileConverter 27.1.0\\ODAFileConverter.exe",
        L"C:\\Program Files\\ODA\\ODAFileConverter 27.0\\ODAFileConverter.exe",
        L"C:\\Program Files\\ODA\\ODAFileConverter 26.12\\ODAFileConverter.exe",
        L"C:\\Program Files\\ODA\\ODAFileConverter 25.12\\ODAFileConverter.exe",
        L"C:\\Program Files\\ODA\\ODAFileConverter\\ODAFileConverter.exe",
        L"C:\\Program Files (x86)\\ODA\\ODAFileConverter 27.1.0\\ODAFileConverter.exe",
        L"C:\\Program Files (x86)\\ODA\\ODAFileConverter\\ODAFileConverter.exe",
        L"C:\\Program Files\\ODA\\Teigha File Converter\\TeighaFileConverter.exe",
        NULL
    };
    for (int i = 0; s_def[i]; ++i)
        if (GetFileAttributesW(s_def[i]) != INVALID_FILE_ATTRIBUTES) {
            wcscpy_s(out, maxLen, s_def[i]);
            return TRUE;
        }
    return FALSE;
}

// ============================================================
//  Temp directory
// ============================================================

static void GetTempDir(wchar_t* out, int maxLen)
{
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(NULL, exe, MAX_PATH);
    PathRemoveFileSpecW(exe);
    wcscpy_s(out, maxLen, exe);
    wcscat_s(out, maxLen, L"\\_dwgtmp\\");
    CreateDirectoryW(out, NULL);
}

// ============================================================
//  Worker thread
// ============================================================

// Inner function using __try (no C++ objects allowed inside)
static BOOL RunOdaConverter(
    const wchar_t* odaExe,
    const wchar_t* dwgPath,
    const wchar_t* tempDir,
    const wchar_t* dxfPath)
{
    // ODA 27.x GUI version ignores cmd args for output folder.
    // It always outputs to tempDir root with original filename.
    // Strategy:
    //   1. Delete all .dxf in tempDir root (clean state)
    //   2. Copy DWG as _conv.dwg into tempDir root
    //   3. Run ODA with tempDir as both input scan base
    //      and a separate output folder (dwgout)
    //   4. After ODA exits, find any new .dxf in tempDir root or dwgout
    //   5. Move found .dxf to dxfPath

    // Clean existing .dxf files in tempDir root
    {
        wchar_t pat[MAX_PATH];
        wcscpy_s(pat, MAX_PATH, tempDir); wcscat_s(pat, MAX_PATH, L"*.dxf");
        WIN32_FIND_DATAW fd = {0};
        HANDLE hF = FindFirstFileW(pat, &fd);
        if (hF != INVALID_HANDLE_VALUE) {
            do {
                wchar_t fp[MAX_PATH];
                wcscpy_s(fp,MAX_PATH,tempDir); wcscat_s(fp,MAX_PATH,fd.cFileName);
                DeleteFileW(fp);
            } while (FindNextFileW(hF,&fd));
            FindClose(hF);
        }
    }

    // Copy DWG as _conv.dwg into tempDir root
    wchar_t srcDwg[MAX_PATH];
    wcscpy_s(srcDwg, MAX_PATH, tempDir);
    wcscat_s(srcDwg, MAX_PATH, L"_conv.dwg");
    TRACE(L"DwgConvert: copy %s -> %s\n", dwgPath, srcDwg);
    if (!CopyFileW(dwgPath, srcDwg, FALSE)) {
        TRACE(L"DwgConvert: CopyFile failed err=%u\n", GetLastError());
        return FALSE;
    }

    // Separate output folder
    wchar_t outDir[MAX_PATH];
    wcscpy_s(outDir, MAX_PATH, tempDir); wcscat_s(outDir, MAX_PATH, L"out\\");
    CreateDirectoryW(outDir, NULL);

    // Strip trailing backslash for quoted args
    wchar_t inArg[MAX_PATH], outArg[MAX_PATH];
    wcscpy_s(inArg,  MAX_PATH, tempDir);
    wcscpy_s(outArg, MAX_PATH, outDir);
    size_t n;
    n = wcslen(inArg);  if(n>0&&inArg[n-1]==L'\\')  inArg[n-1]=L'\0';
    n = wcslen(outArg); if(n>0&&outArg[n-1]==L'\\') outArg[n-1]=L'\0';

    wchar_t cmd[MAX_PATH*4];
    _snwprintf_s(cmd, MAX_PATH*4, _TRUNCATE,
        L"\"%s\" \"%s\" \"%s\" ACAD2010 DXF 0 1",
        odaExe, inArg, outArg);
    TRACE(L"DwgConvert cmd: %s\n", cmd);

    STARTUPINFOW        si = {0};
    PROCESS_INFORMATION pi = {0};
    si.cb=sizeof(si); si.dwFlags=STARTF_USESHOWWINDOW; si.wShowWindow=SW_MINIMIZE;

    BOOL result = FALSE;

    __try
    {
        BOOL ok = CreateProcessW(NULL, cmd, NULL, NULL, FALSE, 0,
                                  NULL, NULL, &si, &pi);
        TRACE(L"DwgConvert CreateProcess=%d\n", ok);
        if (ok) {
            DWORD waitRes = WAIT_TIMEOUT;
            for (int i = 0; i < 120 && waitRes==WAIT_TIMEOUT; ++i) {
                waitRes = WaitForSingleObject(pi.hProcess, 500);
                HWND hDlg = FindWindowW(NULL, L"Error");
                if (!hDlg) hDlg = FindWindowW(NULL, L"Warning");
                if (hDlg) {
                    HWND hOK = FindWindowExW(hDlg,NULL,L"Button",L"OK");
                    if (hOK) SendMessageW(hOK,BM_CLICK,0,0);
                }
            }
            DWORD exitCode=0;
            GetExitCodeProcess(pi.hProcess,&exitCode);
            TRACE(L"DwgConvert ODA exitCode=%u\n", exitCode);
            CloseHandle(pi.hProcess); CloseHandle(pi.hThread);

            // Search tempDir root AND outDir for any .dxf
            const wchar_t* dirs[3] = { outDir, tempDir, NULL };
            for (int di = 0; dirs[di] && !result; ++di) {
                wchar_t pat[MAX_PATH];
                wcscpy_s(pat,MAX_PATH,dirs[di]); wcscat_s(pat,MAX_PATH,L"*.dxf");
                WIN32_FIND_DATAW fd={0};
                HANDLE hF = FindFirstFileW(pat,&fd);
                if (hF==INVALID_HANDLE_VALUE) continue;
                do {
                    wchar_t found[MAX_PATH];
                    wcscpy_s(found,MAX_PATH,dirs[di]);
                    wcscat_s(found,MAX_PATH,fd.cFileName);
                    TRACE(L"DwgConvert: found dxf=%s\n", found);
                    if (wcscmp(found,dxfPath)!=0)
                        MoveFileExW(found, dxfPath, MOVEFILE_REPLACE_EXISTING);
                    result=(GetFileAttributesW(dxfPath)!=INVALID_FILE_ATTRIBUTES);
                } while (!result && FindNextFileW(hF,&fd));
                FindClose(hF);
            }
            TRACE(L"DwgConvert: result=%d\n", result);
        }
    }
    __except(EXCEPTION_EXECUTE_HANDLER)
    {
        TRACE(L"DwgConvert: SEH exception\n");
        result = FALSE;
    }

    DeleteFileW(srcDwg);
    return result;
}


static unsigned __stdcall ConvertWorker(void* pv)
{
    DwgConvertParam* p = (DwgConvertParam*)pv;

    // Copy all needed data to stack
    wchar_t dwgPath[MAX_PATH],  odaExe[MAX_PATH];
    wchar_t tempDir[MAX_PATH],  fileName[MAX_PATH];
    HWND    hNotify = p->hNotify;

    wcscpy_s(dwgPath,  MAX_PATH, p->dwgPath);
    wcscpy_s(odaExe,   MAX_PATH, p->odaExe);
    wcscpy_s(tempDir,  MAX_PATH, p->tempDir);
    wcscpy_s(fileName, MAX_PATH, p->fileName);

    delete p;
    p = NULL;

    // Build paths (stack only, no C++ objects)
    wchar_t baseName[MAX_PATH];
    wcscpy_s(baseName, MAX_PATH, PathFindFileNameW(dwgPath));
    wchar_t* dot = wcsrchr(baseName, L'.');
    if (dot) *dot = L'\0';

    wchar_t inputDir[MAX_PATH];
    wcscpy_s(inputDir, MAX_PATH, dwgPath);
    PathRemoveFileSpecW(inputDir);

    wchar_t dxfPath[MAX_PATH];
    wcscpy_s(dxfPath, MAX_PATH, tempDir);
    wcscat_s(dxfPath, MAX_PATH, baseName);
    wcscat_s(dxfPath, MAX_PATH, L".dxf");
    DeleteFileW(dxfPath);

    // Run converter in separate function (SEH-safe)
    BOOL success = RunOdaConverter(odaExe, dwgPath, tempDir, dxfPath);

    // Build result object AFTER __try block
    DwgConvertResult* res = new DwgConvertResult();
    wcscpy_s(res->fileName, MAX_PATH, fileName);
    wcscpy_s(res->dxfPath,  MAX_PATH, dxfPath);
    res->success = success;

    TRACE(L"DwgConvert: StoreResult success=%d\n", res->success);

    // Always store -- DwgWaitForConversion cleans up if PostMessage fails
    StoreResult(res);

    if (IsWindow(hNotify))
        ::PostMessage(hNotify, WM_DWG_DONE, (WPARAM)res->success, 0);

    return 0;
}

// ============================================================
//  Public API
// ============================================================

void DwgStartConvert(const wchar_t* dwgPath, HWND hNotifyWnd)
{
    wchar_t odaExe[MAX_PATH];
    if (!FindOdaExe(odaExe, MAX_PATH)) {
        MessageBoxW(hNotifyWnd,
            L"ODA File Converter is not installed.\n"
            L"https://www.opendesign.com/guestfiles/oda_file_converter",
            L"DWG Open", MB_OK | MB_ICONWARNING);
        return;
    }

    DwgConvertParam* p = new DwgConvertParam();
    wcscpy_s(p->dwgPath,  MAX_PATH, dwgPath);
    wcscpy_s(p->odaExe,   MAX_PATH, odaExe);
    p->hNotify = hNotifyWnd;
    GetTempDir(p->tempDir, MAX_PATH);

    const wchar_t* fn = PathFindFileNameW(dwgPath);
    wcscpy_s(p->fileName, MAX_PATH, fn ? fn : dwgPath);

    uintptr_t hThread = _beginthreadex(
        NULL, 0, ConvertWorker, p, 0, NULL);

    if (hThread == 0) {
        MessageBoxW(hNotifyWnd,
            L"Failed to start conversion thread.",
            L"DWG Open", MB_OK | MB_ICONWARNING);
        delete p;
        return;
    }

    // Show progress dialog
    DwgProgressStart(hNotifyWnd);

    CS_Init();
    EnterCriticalSection(&g_cs);
    if (g_hThread) CloseHandle(g_hThread);
    g_hThread = (HANDLE)hThread;  // keep handle for WaitForConversion
    LeaveCriticalSection(&g_cs);
}

void DwgWaitForConversion()
{
    CS_Init();
    EnterCriticalSection(&g_cs);
    HANDLE h = g_hThread;
    g_hThread = NULL;
    LeaveCriticalSection(&g_cs);

    if (h) {
        WaitForSingleObject(h, 15000);
        CloseHandle(h);
    }

    // Free any unconsumed result
    DwgConvertResult* res = DwgTakeResult();
    delete res;
}