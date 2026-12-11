#include "stdafx.h"
#include "MyCAM2Viewer.h"
#include "MyCAM2ViewerDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CMyCAM2ViewerApp, CWinApp)
END_MESSAGE_MAP()

CMyCAM2ViewerApp::CMyCAM2ViewerApp() : m_gdiplusToken(0)
{
}

CMyCAM2ViewerApp theApp;

BOOL CMyCAM2ViewerApp::InitInstance()
{
    CWinApp::InitInstance();

    Gdiplus::GdiplusStartupInput gi;
    Gdiplus::GdiplusStartup(&m_gdiplusToken, &gi, NULL);

    CMyCAM2ViewerDlg dlg;
    m_pMainWnd = &dlg;
    dlg.DoModal();

    if (m_gdiplusToken) {
        Gdiplus::GdiplusShutdown(m_gdiplusToken);
        m_gdiplusToken = 0;
    }
    return FALSE;
}

int CMyCAM2ViewerApp::ExitInstance()
{
    return CWinApp::ExitInstance();
}
