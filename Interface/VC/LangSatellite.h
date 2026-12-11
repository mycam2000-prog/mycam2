#pragma once
// LangSatellite.h : per-language satellite resource DLLs for MyCAM2
//
// Every module keeps its Korean resources (MyCAM2.rc, EmtIO.rc, MyCL.rc, MyDraw.rc).
// For another language a resource-only DLL is built from a generated .rc
// (tools\satellite\gen_satellite_rc.py -> <Module>\<Module>_<LANG>.rc):
//
//      <exe dir>\Lang\<Module>_<LANG>.dll        e.g. Lang\EmtIO_ENU.dll
//
// MyCAM2.exe calls LangSat_InitApp() once at startup (before menus, toolbars and
// doc templates are loaded). It loads the satellites, points MFC's resource search
// (AfxSetResourceHandle + CDynLinkLibrary::m_hResource of each extension DLL) to
// them, and publishes the language suffix in the environment variable
// MYCAM2_RESLANG so that every module sees the same choice.
//
// Code that loads resources with an explicit module handle, e.g.
//      str.LoadString(g_hInstanceEmt, nID);
// should use LangSat_ResHandle(g_hInstanceEmt) instead of the raw handle.
//
// If a satellite DLL is missing, the module's own (Korean) resources are used and
// the .lng runtime translation (LangManager / CEmtLang) works exactly as before.
//
// Header only, Win32 API only: include it AFTER stdafx.h (MFC headers) in MyCAM2.exe
// and in the DLLs.

#include <tchar.h>
#include <stdio.h>

#define LANGSAT_ENV _T("MYCAM2_RESLANG")

// MyCAM2 language index (LangManager.h LANG_KOREAN=0, LANG_ENGLISH=1, ...) -> satellite suffix.
// NULL means the built-in Korean resources.
inline LPCTSTR LangSat_Suffix(int nLang)
{
    switch (nLang)
    {
    case 1:  return _T("ENU");   // LANG_ENGLISH
    case 2:  return _T("CHS");   // LANG_CHINESE
    case 3:  return _T("JPN");   // LANG_JAPANESE
    default: return NULL;        // LANG_KOREAN
    }
}

// "<dir of hModule>\Lang\<base>_<suffix>.dll". The Debug 'd' postfix of the module
// file name (EmtIOd.dll, MyCAM2d.exe) is dropped so Debug and Release share satellites.
inline BOOL LangSat_BuildPath(HMODULE hModule, LPCTSTR pszSuffix, LPTSTR pszOut, int cchOut)
{
    TCHAR szPath[MAX_PATH];
    DWORD n = ::GetModuleFileName(hModule, szPath, MAX_PATH);
    if (n == 0 || n >= MAX_PATH)
        return FALSE;
    TCHAR* pSlash = _tcsrchr(szPath, _T('\\'));
    if (pSlash == NULL)
        return FALSE;

    TCHAR szBase[MAX_PATH];
    _tcscpy_s(szBase, MAX_PATH, pSlash + 1);
    TCHAR* pDot = _tcsrchr(szBase, _T('.'));
    if (pDot != NULL)
        *pDot = 0;
#ifdef _DEBUG
    size_t nLen = _tcslen(szBase);
    if (nLen > 1 && (szBase[nLen - 1] == _T('d') || szBase[nLen - 1] == _T('D')))
        szBase[nLen - 1] = 0;
#endif
    *(pSlash + 1) = 0;
    return _stprintf_s(pszOut, cchOut, _T("%sLang\\%s_%s.dll"), szPath, szBase, pszSuffix) > 0;
}

// Current satellite suffix ("ENU" ...) or FALSE when Korean / not initialized.
inline BOOL LangSat_GetSuffix(LPTSTR pszSuffix, int cch)
{
    DWORD n = ::GetEnvironmentVariable(LANGSAT_ENV, pszSuffix, cch);
    return (n > 0 && n < (DWORD)cch);
}

// Loads (or finds the already loaded) satellite of hModule. NULL if none.
inline HINSTANCE LangSat_Load(HMODULE hModule)
{
    TCHAR szSuffix[16];
    if (!LangSat_GetSuffix(szSuffix, 16))
        return NULL;
    TCHAR szSat[MAX_PATH];
    if (!LangSat_BuildPath(hModule, szSuffix, szSat, MAX_PATH))
        return NULL;
    HMODULE h = ::GetModuleHandle(szSat);
    if (h == NULL)
        h = ::LoadLibraryEx(szSat, NULL, 0);   // resource-only DLL (/NOENTRY): no code runs
    return (HINSTANCE)h;
}

// Resource handle to use instead of hModule: its satellite if one is loaded,
// otherwise hModule itself. The result is cached once the language is known.
inline HINSTANCE LangSat_ResHandle(HINSTANCE hModule)
{
    static HINSTANCE s_hModule = NULL;
    static HINSTANCE s_hRes = NULL;
    if (hModule == NULL)
        return hModule;
    if (s_hModule == hModule)
        return s_hRes;

    TCHAR szSuffix[16];
    if (!LangSat_GetSuffix(szSuffix, 16))
        return hModule;                 // not decided yet (or Korean): do not cache

    HINSTANCE hSat = LangSat_Load(hModule);
    s_hRes = (hSat != NULL) ? hSat : hModule;
    s_hModule = hModule;
    return s_hRes;
}

// Implemented in MyCAM2\LangSatelliteApp.cpp (MyCAM2.exe only).
// Returns the number of satellite DLLs that were loaded.
int LangSat_InitApp(int nLang);
