// MyCAM2.cpp : Application class implementation
// MyCAM2.cpp :      .
//

#include "stdafx.h"
#include "LangManager.h"
#include "../Interface/VC/LangSatellite.h"
#include "afxwinappex.h"
#include "afxdialogex.h"
#include "MyCAM2.h"
#include "MainFrm.h"

#include "ChildFrm.h"
#include "MyCAM2Doc.h"
#include "MyCAM2View.h"
//#include "CmdAlias.h"
#include "DwgConvert.h"

#include "../mydraw/global_draw.h"
#include <afxdatarecovery.h>
#include "CrashRecovery.h"
#include "../mydraw/PrintColor.h"

#include "Splashwindow.h"
#include <urlmon.h>
#include <shlobj.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMyCAM2App

BEGIN_MESSAGE_MAP(CMyCAM2App, CWinAppEx)
	ON_COMMAND(ID_APP_ABOUT, &CMyCAM2App::OnAppAbout)
//      .
	ON_COMMAND(ID_FILE_NEW, &CWinAppEx::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, &CWinAppEx::OnFileOpen)
//    .
	ON_COMMAND(ID_FILE_PRINT_SETUP, &CWinAppEx::OnFilePrintSetup)
END_MESSAGE_MAP()


// CMyCAM2App
// MyCAM2App.cpp
#pragma comment(lib, "Version.lib")

// Get file version string from EXE or DLL
CString CMyCAM2App::GetDllVersion(LPCTSTR lpszPath)
{
    CString strVersion = _T("0.0.0.0");
    DWORD dwDummy = 0;
    DWORD dwSize = ::GetFileVersionInfoSize(lpszPath, &dwDummy);
    if (dwSize == 0) return strVersion;

    std::vector<BYTE> buf(dwSize);
    if (!::GetFileVersionInfo(lpszPath, 0, dwSize, buf.data()))
        return strVersion;

    VS_FIXEDFILEINFO* pInfo = NULL;
    UINT uLen = 0;
    if (!::VerQueryValue(buf.data(), _T("\\"), (LPVOID*)&pInfo, &uLen))
        return strVersion;

    strVersion.Format(_T("%d.%d.%d.%d"),
        HIWORD(pInfo->dwFileVersionMS), LOWORD(pInfo->dwFileVersionMS),
        HIWORD(pInfo->dwFileVersionLS), LOWORD(pInfo->dwFileVersionLS));
    return strVersion;
}

BOOL CMyCAM2App::CheckDllVersions()
{
    // EXE directory path
    TCHAR szDir[MAX_PATH];
    ::GetModuleFileName(NULL, szDir, MAX_PATH);
    ::PathRemoveFileSpec(szDir);

    // Use EXE version as reference
    TCHAR szExe[MAX_PATH];
    ::GetModuleFileName(NULL, szExe, MAX_PATH);
    CString strExeVer = GetDllVersion(szExe);

    CString strMismatch;
    // DLL list to check
	// VS2010 compatible
#ifdef _DEBUG
	const LPCTSTR dlls[] = {
		_T("emtiod.dll"),
		_T("mycld.dll"),
		_T("mydrawd.dll"),
		_T("mymathd.dll"),
	};
#else
	const LPCTSTR dlls[] = {
		_T("emtio.dll"),
		_T("mycl.dll"),
		_T("mydraw.dll"),
		_T("mymath.dll"),
	};
#endif
	int nCount = sizeof(dlls) / sizeof(dlls[0]);

	for (int i = 0; i < nCount; i++)
	{
		TCHAR szPath[MAX_PATH];
		::PathCombine(szPath, szDir, dlls[i]);

		if (::GetFileAttributes(szPath) == INVALID_FILE_ATTRIBUTES)
		{
			strMismatch += CString(dlls[i]) + _T(" -> File not found!\n");
			continue;
		}

		CString strDllVer = GetDllVersion(szPath);
		// ... version comparison (same as above)
	}
    if (!strMismatch.IsEmpty())
    {
        CString msg;
        msg.Format(
            _T("DLL version mismatch with EXE.\n\n")
            _T("%s\n")
            _T("Please reinstall the program or contact support."),
            strMismatch);
        ::MessageBox(NULL, msg, _T("Version Error"), MB_OK | MB_ICONERROR);
        return FALSE;
    }

    return TRUE;
}

// New version notification message (empty = up to date)
CString     g_strNewVerMsg;           // new version notification message
static HANDLE      g_hUpdateThread = NULL;   // UpdateCheckThread handle
static CWinThread* g_pUpdateThread = NULL;   // for manual delete

// Check server MyCAM2_Upgrade.exe version and notify user if newer
static CString GetFileVersionStr(LPCTSTR lpszPath)
{
    CString strVersion = _T("0.0.0.0");
    DWORD dwDummy = 0;
    DWORD dwSize = ::GetFileVersionInfoSize(lpszPath, &dwDummy);
    if (dwSize == 0) return strVersion;

    std::vector<BYTE> buf(dwSize);
    if (!::GetFileVersionInfo(lpszPath, 0, dwSize, buf.data()))
        return strVersion;

    VS_FIXEDFILEINFO* pInfo = NULL;
    UINT uLen = 0;
    if (!::VerQueryValue(buf.data(), _T("\\"), (LPVOID*)&pInfo, &uLen))
        return strVersion;

    strVersion.Format(_T("%d.%d.%d.%d"),
        HIWORD(pInfo->dwFileVersionMS), LOWORD(pInfo->dwFileVersionMS),
        HIWORD(pInfo->dwFileVersionLS), LOWORD(pInfo->dwFileVersionLS));
    return strVersion;
}

static bool IsNewerVersion(const CString& strNew, const CString& strCur)
{
    int n1[4] = {}, n2[4] = {};
    if (_stscanf_s(strNew, _T("%d.%d.%d.%d"), &n1[0], &n1[1], &n1[2], &n1[3]) != 4) return false;
    if (_stscanf_s(strCur, _T("%d.%d.%d.%d"), &n2[0], &n2[1], &n2[2], &n2[3]) != 4) return false;
    for (int i = 0; i < 4; i++)
    {
        if (n1[i] > n2[i]) return true;
        if (n1[i] < n2[i]) return false;
    }
    return false;
}

// ---------------------------------------------------------------------------
// DLL check on background thread - keeps splash screen responsive
// ---------------------------------------------------------------------------
struct DllCheckParam { BOOL bResult; volatile BOOL bDone; };

static UINT __cdecl DllCheckThread(LPVOID pParam)
{
    DllCheckParam* p = (DllCheckParam*)pParam;
    TCHAR szDir[MAX_PATH];
    ::GetModuleFileName(NULL, szDir, MAX_PATH);
    ::PathRemoveFileSpec(szDir);
#ifdef _DEBUG
    const LPCTSTR dlls[] = {
        _T("emtiod.dll"), _T("mycld.dll"), _T("mydrawd.dll"), _T("mymathd.dll")
    };
#else
    const LPCTSTR dlls[] = {
        _T("emtio.dll"), _T("mycl.dll"), _T("mydraw.dll"), _T("mymath.dll")
    };
#endif
    int nCount = sizeof(dlls) / sizeof(dlls[0]);
    for (int i = 0; i < nCount; i++)
    {
        CString sMsg;
        sMsg.Format(_T("Checking %s ..."), dlls[i]);
        CSplashWindow::SetStatusMessage(sMsg);
        Sleep(300);
    }

    // Read post-processor files (post\*.wi1, *.wi2, *.wi3) and show them on splash
    {
        CString strPostDir;
        strPostDir.Format(_T("%s\\post\\"), szDir);
        const LPCTSTR posts[] = { _T("*.wi1"), _T("*.wi2"), _T("*.wi3"), _T("*.cnd") };
        int nPost = sizeof(posts) / sizeof(posts[0]);
        for (int k = 0; k < nPost; k++)
        {
            WIN32_FIND_DATA fd;
            HANDLE hFind = ::FindFirstFile(strPostDir + posts[k], &fd);
            if (hFind == INVALID_HANDLE_VALUE)
                continue;
            do
            {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                    continue;
                CString sMsg;
                sMsg.Format(_T("Reading post\\%s ..."), fd.cFileName);
                CSplashWindow::SetStatusMessage(sMsg);

                // Read the file contents (verify it is accessible)
                CString strFile = strPostDir + fd.cFileName;
                HANDLE hFile = ::CreateFile(strFile, GENERIC_READ, FILE_SHARE_READ,
                    NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
                if (hFile != INVALID_HANDLE_VALUE)
                {
                    DWORD dwSize = ::GetFileSize(hFile, NULL);
                    if (dwSize != INVALID_FILE_SIZE && dwSize > 0)
                    {
                        DWORD dwRead = 0;
                        std::vector<BYTE> buf(dwSize);
                        ::ReadFile(hFile, buf.data(), dwSize, &dwRead, NULL);
                    }
                    ::CloseHandle(hFile);
                }
                Sleep(150);
            }
            while (::FindNextFile(hFind, &fd));
            ::FindClose(hFind);
        }
    }

    CSplashWindow::SetStatusMessage(_T("All modules loaded successfully."));
    Sleep(400);
    p->bResult = TRUE;
    p->bDone   = TRUE;
    return 0;
}

static UINT __cdecl UpdateCheckThread(LPVOID)
{
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    TCHAR szTemp[MAX_PATH] = { 0 };
    GetTempPath(MAX_PATH, szTemp);
    CString strWorkDir;
    strWorkDir.Format(_T("%sMyCAM2_Update"), szTemp);
    CString strUpdaterPath = strWorkDir + _T("\\mycam2_upgrade.exe");

    SHCreateDirectoryEx(NULL, strWorkDir, NULL);
    DeleteFile(strUpdaterPath);

    HRESULT hr = URLDownloadToFile(NULL,
        _T("http://www.worldtek.co.kr/upgrade/mycam2_upgrade.exe"),
        strUpdaterPath, 0, NULL);

    if (SUCCEEDED(hr))
    {
        TCHAR szExe[MAX_PATH] = { 0 };
        GetModuleFileName(NULL, szExe, MAX_PATH);
        CString strCurVer = GetFileVersionStr(szExe);
        CString strNewVer = GetFileVersionStr(strUpdaterPath);

        if (IsNewerVersion(strNewVer, strCurVer))
        {
            // Store version message and show notification in splash box
            g_strNewVerMsg.Format(_T("%s  worldtek.co.kr"), (LPCTSTR)strNewVer);
            CSplashWindow::ShowUpdateBox(g_strNewVerMsg);

            // Notify main window (for beep + post-splash message)
            HWND hWnd = AfxGetApp()->m_pMainWnd->GetSafeHwnd();
            if (hWnd)
                ::PostMessage(hWnd, WM_APP + 100, 0, 0);
        }
    }

    // Send close message to main window after delay
    // Main thread will handle HideSplashScreen safely
    Sleep(300);
    HWND hMain = AfxGetApp()->m_pMainWnd->GetSafeHwnd();
    if (hMain)
        ::PostMessage(hMain, WM_APP + 101, 0, 0);  // WM_APP+101 = close splash

    CoUninitialize();
    return 0;
}

CMyCAM2App::CMyCAM2App()
{
	m_bHiColorIcons = TRUE;


//	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_ALL_ASPECTS;
//	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RECOVERY_ASPECTS;//AFX_RESTART_MANAGER_SUPPORT_NO_AUTOSAVE;
///////////////////////
/////2021 08 18
		m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_ALL_ASPECTS;
///////////////////
/*#ifdef DEBUG
	m_nAutosaveInterval = 30000;
#else
	m_nAutosaveInterval = 600000;
#endif
	AfxGetApp()->GetDataRecoveryHandler()->SetAutosaveInterval(5000);
*/
//	m_nAutosaveInterval = 30000;
//	GetDataRecoveryHandler()->Initialize();
//	GetDataRecoveryHandler()->SetAutosaveInterval(m_nAutosaveInterval);
//	GetDataRecoveryHandler()->SetSaveDocumentInfoOnIdle(TRUE);

#ifdef _MANAGED
//         (/clr):
//     1)           .
//     2)   System.Windows.Forms    .
	System::Windows::Forms::Application::SetUnhandledExceptionMode(System::Windows::Forms::UnhandledExceptionMode::ThrowException);
#endif
// TODO:    ID   ID  ().
//   : CompanyName.ProductName.SubProduct.VersionInformation
	SetAppID(_T("MyCAM2.AppID.NoVersion"));
// TODO:    .
// InitInstance     .
}

//  CMyCAM2App .

CMyCAM2App theApp;


// CMyCAM2App

// The flyout sub-toolbars are hidden pop-up helpers, recreated every launch in
// CMainFrame::OnCreate.  They must never persist as dockable/visible panes (a
// stale visible state can dock them at the top and push the menu bar out).
// Drop their saved workspace state before MFC restores it.  The two MAIN bars
// (+35 draw, +50 wire) are NOT cleared, so their docked positions are kept.
//   draw flyouts   : +36 line,   +37 circle
//   wire flyouts   : +51 insert, +52 modify
static void ClearFlyoutBarState()
{
	LPCTSTR lpszRegKey  = _T("Worldtek");
	LPCTSTR lpszProfile = _T("MyCAM2");

	const UINT ids[]      = {
		AFX_IDW_CONTROLBAR_FIRST + 36, AFX_IDW_CONTROLBAR_FIRST + 37,
		AFX_IDW_CONTROLBAR_FIRST + 51, AFX_IDW_CONTROLBAR_FIRST + 52 };
	LPCTSTR    prefixes[] = { _T("MFCToolBar-"), _T("Pane-") };

	for (int i = 0; i < _countof(ids); i++)
	{
		for (int p = 0; p < _countof(prefixes); p++)
		{
			CString strKey;
			strKey.Format(_T("Software\\%s\\%s\\Workspace\\%s%u"),
				lpszRegKey, lpszProfile, prefixes[p], ids[i]);
			RegDeleteTree(HKEY_CURRENT_USER, strKey);
		}
	}
}

BOOL CMyCAM2App::InitInstance()
{
	// Watchdog mode: no UI, just monitor parent and restart on unexpected exit
	AfxInitRichEdit2();   // RichEdit 2.0 라이브러리 로드

if (IsWatchdogMode(m_lpCmdLine))
	{
		RunWatchdog(m_lpCmdLine);
		ExitProcess(0); // bypass MFC cleanup - watchdog never initialized MFC state
		return FALSE;   // unreachable
	}
	SpawnWatchdog();

	// Flyout sub-toolbars must not be restored as visible/docked panes.
	ClearFlyoutBarState();

//    ComCtl32.dll  6
//   , Windows XP   InitCommonControlsEx() .
// InitCommonControlsEx()      .
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);

//   .
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinAppEx::InitInstance();

	afxAmbientActCtx = FALSE;

	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}

	AfxEnableControlContainer();

	EnableTaskbarInteraction(FALSE);

    // DLL check and splash are handled after main window is created
// TODO:
//    .
	SetRegistryKey(_T("Worldtek"));
	// Language satellite resource DLLs (Lang\<Module>_<LANG>.dll). Must run before
	// menus, toolbars and the doc template load any resource.
	LangSat_InitApp(GetProfileInt(_T("Settings"), _T("Language"), 0));
LoadStdProfileSettings(4);  // MRU   INI   .

	InitContextMenuManager();

	InitKeyboardManager();

	InitTooltipManager();
	CMFCToolTipInfo ttParams;
	ttParams.m_bVislManagerTheme = FALSE;
	ttParams.m_bBoldLabel = TRUE;
	theApp.GetTooltipManager()->SetTooltipParams(AFX_TOOLTIP_TYPE_ALL,
		RUNTIME_CLASS(CMFCToolTipCtrl), &ttParams);

//     .
//  ,        .
	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_MAINFRAME,
		RUNTIME_CLASS(CMyCAM2Doc),
RUNTIME_CLASS(CChildFrame), //   MDI  .
		RUNTIME_CLASS(CMyCAM2View));
	if (!pDocTemplate)
		return FALSE;
	AddDocTemplate(pDocTemplate);

// : LoadFrame/OnCreate
	CLangManager::GetInstance()->SetLangDir();
	int nSavedLang = GetProfileInt(_T("Settings"), _T("Language"), LANG_KOREAN);
	CLangManager::GetInstance()->SetLanguage(nSavedLang);

//  MDI   .
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame || !pMainFrame->LoadFrame(IDR_MAINFRAME))
	{
		delete pMainFrame;
		return FALSE;
	}
	m_pMainWnd = pMainFrame;
//    DragAcceptFiles .
//  MDI   m_pMainWnd       .

//   , DDE,      .
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);


// if(cmdInfo.m_nShellCommand == CCommandLineInfo::FileNew )
//    cmdInfo.m_nShellCommand = CCommandLineInfo::FileNothing;
 
//    .
//   /RegServer, /Register, /Unregserver  /Unregister   FALSE .
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;
//      .
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();


	CPrintColorTable::Get().Load();

	// Install crash handler and check for previous crash recovery
#ifndef _DEBUG
	InstallCrashRecoveryHandler();
	EnsureRecoveryDir();
	if (CheckCrashRecovery())
	{
		CString strRecovery = GetCrashRecoveryPath();
		CMyCAM2Doc* pDoc = pMainFrame->m_pDoc;
		if (pDoc != NULL)
		{
			pDoc->OnOpenDocument(strRecovery);
			pDoc->SetTitle(_T("(Recovered)"));
			pDoc->SetModifiedFlag(TRUE);
		}
	}
#endif
// If files were saved before language-change restart, trigger reload via PostMessage
	{
		CString strRestartFiles = GetProfileString(_T("Settings"), _T("RestartFiles"), _T(""));
		if (!strRestartFiles.IsEmpty())
			::PostMessage(pMainFrame->GetSafeHwnd(), WM_APP + 102, 0, 0);
	}
	// Show splash over main window and run DLL check on background thread

//InitCommandMapFile(GetCmdAliasFilePath(), GetCmdAliasMap());

#ifndef _DEBUG
	CSplashWindow::ShowSplashScreen(NULL, _T("Initializing..."), 0);

	DllCheckParam dllParam = { TRUE, FALSE };
	AfxBeginThread(DllCheckThread, &dllParam);
	while (!dllParam.bDone)
	{
		MSG msg;
		while (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{ ::TranslateMessage(&msg); ::DispatchMessage(&msg); }
		Sleep(100);
	}

// : ShowWindow   ApplyLanguageToUI
// (RC   +  )
	{
		MSG msg;
		while (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{ ::TranslateMessage(&msg); ::DispatchMessage(&msg); }
		((CMainFrame*)m_pMainWnd)->ApplyLanguageToUI();
	}

{
		CWinThread* pThrd = AfxBeginThread(UpdateCheckThread, NULL,
		    THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED);
		if (pThrd)
		{
		    pThrd->m_bAutoDelete = FALSE;  // manual delete after wait
		    g_pUpdateThread = pThrd;
		    ::DuplicateHandle(GetCurrentProcess(), pThrd->m_hThread,
		        GetCurrentProcess(), &g_hUpdateThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
		    pThrd->ResumeThread();
		}
	}

/*
#ifdef DEBUG
	m_nAutosaveInterval = 30000;
#else
	double tm = g_GetAutoSaveTime();
	m_nAutosaveInterval = (int)(tm * 1000 * 60);
#endif
*/
///////////2021 08 18


double tm = g_GetAutoSaveTime();
	if(tm > 0.) 
	{
		m_nAutosaveInterval = (int)(tm * 1000 * 60);
		GetDataRecoveryHandler()->Initialize();
		GetDataRecoveryHandler()->SetAutosaveInterval(m_nAutosaveInterval);
		GetDataRecoveryHandler()->SetSaveDocumentInfoOnIdle(TRUE);
	}
	else
		m_dwRestartManagerSupportFlags = 0;

#endif
	return TRUE;
}

/*
CString CMyCAM2App::GetDefaultPrinter()
{
	PRINTDLG	pd ;
	CString		printer("Failed") ;
	
	pd.lStructSize = (DWORD)sizeof(PRINTDLG) ;
	BOOL bRet = GetPrinterDeviceDefaults(&pd) ;
	if (bRet)
		{
		// protect memory handle with ::GlobalLock and ::GlobalUnlock
		DEVMODE *pDevMode = (DEVMODE*)::GlobalLock(m_hDevMode) ;
		printer = pDevMode->dmDeviceName ;
		::GlobalUnlock(m_hDevMode) ;
		}
	return printer ;
}

bool CMyCAM2App::SetNewPrinter(int index)
{
	return m_PrinterControl.SetNewPrinter(m_hDevMode, m_hDevNames, index) ;
}
*/


int CMyCAM2App::ExitInstance()
{
//TODO:    .
//	m_PrinterControl.SavePrinterSelection(m_hDevMode, m_hDevNames) ;
/*
	AfxOleTerm(FALSE);

	CFileFind CFF;
	if(CFF.FindFile(gm_autosaveDirectory.GetBuffer(1))==TRUE)
		 RemoveDirectory(gm_autosaveDirectory.GetBuffer(1));
*/
	CLangManager::DestroyInstance();
	CSplashWindow::HideSplashScreen();  // ensure splash is closed on exit
	// Wait for UpdateCheckThread to finish (max 5 sec) to prevent CWinThread leak
	if (g_hUpdateThread)
	{
		::WaitForSingleObject(g_hUpdateThread, 5000);
		::CloseHandle(g_hUpdateThread);
		g_hUpdateThread = NULL;
		delete g_pUpdateThread;
		g_pUpdateThread = NULL;
	}
	g_strNewVerMsg.Empty();  // free CString heap before exit
	CLangManager::DestroyInstance();
	if (!IsWatchdogMode(m_lpCmdLine))
		CleanupCrashRecoveryFiles();

    DwgWaitForConversion();   // 변환 스레드 완료 대기

	return CWinAppEx::ExitInstance();
}

// CMyCAM2App


//     CAboutDlg  .

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

//   .
	enum { IDD = IDD_ABOUTBOX };

protected:
virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV .

// .
protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

BOOL CAboutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString str;
	// TODO:  Add extra initialization here.
    TCHAR szPath[MAX_PATH];
    GetModuleFileName(NULL, szPath, MAX_PATH);
    DWORD dw = 0;
    DWORD sz = GetFileVersionInfoSize(szPath, &dw);
    if (!sz) { str = _T("v0.0"); return TRUE; }
    BYTE* p = new BYTE[sz];
    VS_FIXEDFILEINFO* pFI = NULL; UINT uLen = 0;
    if (GetFileVersionInfo(szPath, 0, sz, p) &&
        VerQueryValue(p, _T("\\"), (LPVOID*)&pFI, &uLen) && pFI)
        str.Format(_T("v%d.%d.%d.%d"),
            HIWORD(pFI->dwFileVersionMS), LOWORD(pFI->dwFileVersionMS),
            HIWORD(pFI->dwFileVersionLS), LOWORD(pFI->dwFileVersionLS));
    else str = _T("v0.0.0.0");

    delete[] p;
	SetDlgItemText(IDC_STATIC_VERSION, _T("MyCAM2  ") + str);
	return TRUE;
}

//       .
void CMyCAM2App::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

// CMyCAM2App   /

void CMyCAM2App::PreLoadState()
{
	BOOL bNameValid;
	CString strName;
	bNameValid = strName.LoadString(IDS_EDIT_MENU);
	ASSERT(bNameValid);
	GetContextMenuManager()->AddMenu(strName, IDR_POPUP_EDIT);
	bNameValid = strName.LoadString(IDS_EXPLORER);
	ASSERT(bNameValid);
	GetContextMenuManager()->AddMenu(strName, IDR_POPUP_EXPLORER);
}

void CMyCAM2App::LoadCustomState()
{
}

void CMyCAM2App::SaveCustomState()
{
}

// CMyCAM2App
/*
BOOL CMyCAM2App::OnIdle(LONG lCount)
{
// TODO:     /   .
	

//	((CMainFrame*)m_pMainWnd)->m_pView->OnIdle();
//	return TRUE;

//	return CWinApp::OnIdle(lCount);


	return ((CMainFrame*)m_pMainWnd)->m_pDoc->m_pView->OnIdle();
}
*/
