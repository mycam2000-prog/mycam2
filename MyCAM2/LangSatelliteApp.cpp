// LangSatelliteApp.cpp : loads the language satellite resource DLLs at startup.
// See Interface\VC\LangSatellite.h for the overall design.

#include "stdafx.h"
#include <afxstat_.h>
#include "../Interface/VC/LangSatellite.h"

int LangSat_InitApp(int nLang)
{
    LPCTSTR pszSuffix = LangSat_Suffix(nLang);
    if (pszSuffix == NULL)
    {
        ::SetEnvironmentVariable(LANGSAT_ENV, NULL);   // Korean: built-in resources
        return 0;
    }
    ::SetEnvironmentVariable(LANGSAT_ENV, pszSuffix);

    int nLoaded = 0;

    // 1) MyCAM2.exe: MFC searches AfxGetResourceHandle() first.
    HINSTANCE hSat = LangSat_Load(AfxGetInstanceHandle());
    if (hSat != NULL)
    {
        AfxSetResourceHandle(hSat);
        ++nLoaded;
        TRACE(_T("LangSat: MyCAM2 resources -> %s\n"), pszSuffix);
    }

    // 2) MFC extension DLLs (EmtIO, MyCL, MyDraw ...): each has a CDynLinkLibrary
    //    entry in the resource chain. Replacing its resource handle keeps the
    //    search order of the chain unchanged.
    AFX_MODULE_STATE* pState = AfxGetModuleState();
    for (CDynLinkLibrary* pDLL = pState->m_libraryList; pDLL != NULL; pDLL = pDLL->m_pNextDLL)
    {
        if (pDLL->m_bSystem || pDLL->m_hModule == NULL)
            continue;
        HINSTANCE hDllSat = LangSat_Load(pDLL->m_hModule);
        if (hDllSat != NULL)
        {
            pDLL->m_hResource = hDllSat;
            ++nLoaded;
#ifdef _DEBUG
            TCHAR szName[MAX_PATH] = { 0 };
            ::GetModuleFileName(pDLL->m_hModule, szName, MAX_PATH);
            TRACE(_T("LangSat: %s resources -> %s\n"), szName, pszSuffix);
#endif
        }
    }

    // No satellite at all: fall back to Korean resources + .lng translation.
    if (nLoaded == 0)
        ::SetEnvironmentVariable(LANGSAT_ENV, NULL);
    return nLoaded;
}
