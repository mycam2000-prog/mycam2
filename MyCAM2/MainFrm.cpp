?// MainFrm.cpp : CMainFrame class implementation
//

#include "stdafx.h"
//#define WM_LANG_APPLY (WM_APP + 100)
#include "MyCAM2.h"
#include "LangApply.h"
#include "LangManager.h"
#include "LangSelectDlg.h"

#include "MainFrm.h"
#include "MyCAM2Doc.h"
#include "CrashRecovery.h"
#include "ChildFrm.h"
#include "MyCAM2View.h"
#include "SplashWindow.h"
#include "PrintColorDlg.h"

#include "../mydraw/GlobalSet_Draw.h"

//#include "../mydraw/draw.h"

//#include "Splash.h"
extern CString g_strNewVerMsg;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame
UINT AFX_WM_GET_MY_COPY = ::RegisterWindowMessage(_T("AFX_WM_GET_MY_COPY"));
UINT AFX_WM_GET_MY_PASTE = ::RegisterWindowMessage(_T("AFX_WM_GET_MY_PASTE"));

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWndEx)

const int  iMaxUserToolbars = 10;

const UINT uiImageSelBarId		= AFX_IDW_CONTROLBAR_FIRST + 19;
const UINT uiMenuBarId			= AFX_IDW_CONTROLBAR_FIRST + 20;
const UINT uiToolBarId			= AFX_IDW_CONTROLBAR_FIRST + 21;
const UINT uiDrawToolBarId		= AFX_IDW_CONTROLBAR_FIRST + 22;
const UINT uiArrayToolBarId			= AFX_IDW_CONTROLBAR_FIRST + 23;
const UINT uiLayerToolBarId		= AFX_IDW_CONTROLBAR_FIRST + 24;
const UINT uiSnapToolBarId		= AFX_IDW_CONTROLBAR_FIRST + 25;
const UINT uiWireToolBarId	= AFX_IDW_CONTROLBAR_FIRST + 26;
const UINT uiTrimToolBarId		= AFX_IDW_CONTROLBAR_FIRST + 27;
const UINT uiWireEditToolBarId		= AFX_IDW_CONTROLBAR_FIRST + 28;
const UINT uiMiscToolBarId		= AFX_IDW_CONTROLBAR_FIRST + 29;
const UINT uiWireInsertBarId		= AFX_IDW_CONTROLBAR_FIRST + 30;
const UINT uiWireModifyBarId		= AFX_IDW_CONTROLBAR_FIRST + 31;
const UINT uiDimBarId		= AFX_IDW_CONTROLBAR_FIRST + 32;
const UINT uitool_toolBarId		= AFX_IDW_CONTROLBAR_FIRST + 33;
const UINT uitool_TraceBarId		= AFX_IDW_CONTROLBAR_FIRST + 34;

const UINT uiSelectToolBarId		= AFX_IDW_CONTROLBAR_FIRST + 38;
const UINT uiItemMaskId		= AFX_IDW_CONTROLBAR_FIRST + 39;
const UINT uiFirstUserToolBarId = AFX_IDW_CONTROLBAR_FIRST + 40;

// Wire "main" toolbar + its two flyouts (above the user-toolbar range +40..+49)
const UINT uiWireMainBarId		= AFX_IDW_CONTROLBAR_FIRST + 50;
const UINT uiWireMakeFlyoutId		= AFX_IDW_CONTROLBAR_FIRST + 51;
const UINT uiWireInsFlyoutId		= AFX_IDW_CONTROLBAR_FIRST + 52;
const UINT uiWireModFlyoutId		= AFX_IDW_CONTROLBAR_FIRST + 53;

const UINT uiMainDrawBarId		= AFX_IDW_CONTROLBAR_FIRST + 60;
const UINT uiPointFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 61;
const UINT uiLineFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 62;
const UINT uiCircleFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 63;
const UINT uiArcFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 64;
const UINT uiPolygonFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 65;
const UINT uiDimensionFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 66;


const UINT uiMainEditBarId		= AFX_IDW_CONTROLBAR_FIRST + 70;
const UINT uiFilletFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 71;
const UINT uiTrimFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 72;
const UINT uiExtendFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 73;
const UINT uiCopyFlyoutBarId		= AFX_IDW_CONTROLBAR_FIRST + 74;


const UINT uiLastUserToolBarId = uiFirstUserToolBarId + iMaxUserToolbars - 1;

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWndEx)
	ON_WM_CREATE()
	ON_COMMAND(ID_WINDOW_MANAGER, &CMainFrame::OnWindowManager)
	ON_COMMAND(ID_VIEW_CUSTOMIZE, &CMainFrame::OnViewCustomize)
	ON_COMMAND(ID_LAYER_SET, &CMainFrame::OnLayerSet)
	ON_COMMAND(ID_FILE_SAVE_ALL, &CMainFrame::OnFileSaveAll)
	ON_COMMAND(ID_LANG_SELECT, &CMainFrame::OnLangSelect)
  ON_COMMAND(ID_PRINT_COLOR_SET, &CMainFrame::OnPrintColorSet)

	ON_REGISTERED_MESSAGE(AFX_WM_CREATETOOLBAR, &CMainFrame::OnToolbarCreateNew)
	ON_REGISTERED_MESSAGE(AFX_WM_RESETTOOLBAR, &CMainFrame::OnToolbarReset)
	ON_REGISTERED_MESSAGE(AFX_WM_MY_ACTIVATE_VIEW, &CMainFrame::OnMyActivateView)
	ON_REGISTERED_MESSAGE(AFX_WM_MY_FRAME_HANDLE, &CMainFrame::OnMyViewHandle)
	ON_REGISTERED_MESSAGE(AFX_WM_GET_MY_COPY, &CMainFrame::OnMyDrawGroupCopy)
	ON_COMMAND_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnApplicationLook)
	ON_UPDATE_COMMAND_UI_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnUpdateApplicationLook)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MASK_LINE, ID_MASK_SPLINE, &CMainFrame::OnUpdateItemMaskTools)

	ON_CBN_SELCHANGE(ID_DUMMY_LINETYPE, &CMainFrame::OnCbnSelchangeMyCombo_LineType)
	ON_CBN_SELCHANGE(ID_DUMMY_LINEWIDTH, &CMainFrame::OnCbnSelchangeMyCombo_LineWidth)
	ON_CBN_SELCHANGE(ID_DUMMY_LAYER, &CMainFrame::OnCbnSelchangeMyCombo_Layer)
	ON_WM_CLOSE()
	ON_WM_SIZE()
	ON_WM_MBUTTONUP()
  ON_MESSAGE(WM_APP + 100, OnNewVersionNotify)  // new version beep
  ON_MESSAGE(WM_APP + 101, OnCloseSplash)       // close splash
  ON_MESSAGE(WM_APP + 102, OnRestoreFiles)      // reopen files after lang restart

	ON_WM_INITMENUPOPUP()
	ON_WM_TIMER()
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_SNAP,
	ID_INDICATOR_COORD,
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

static UINT imageSel[] =
{
	// same order as in the bitmap 'ImageSel.bmp'
	ID_IMAGESELBASE + 0,
	ID_IMAGESELBASE + 1,
	ID_IMAGESELBASE + 2,
	ID_IMAGESELBASE + 3,
	ID_IMAGESELBASE + 4,
	ID_IMAGESELBASE + 5,
	ID_IMAGESELBASE + 6,
	ID_IMAGESELBASE + 7,
	ID_IMAGESELBASE + 8,
	ID_IMAGESELBASE + 9,
	ID_IMAGESELBASE + 10,
	ID_IMAGESELBASE + 11
};

// CMainFrame 

CMainFrame::CMainFrame()
{
	// TODO:
	theApp.m_nAppLook = theApp.GetInt(_T("ApplicationLook"), ID_VIEW_APPLOOK_VS_2008);
	m_pMsgBoxDlg = new CMessageBoxDlg;
	m_pMsgBoxDlg->Create(IDD_MESSAGEBOX,this);
	CGlobalSet_Draw drawInit;
	drawInit.InitSet();
	m_autosavetime = 1;
	m_dwLastCrashSave = 0;
	m_bItemMaskTools = FALSE;
}

CMainFrame::~CMainFrame()
{
	delete m_pMsgBoxDlg;
	RemoveClipBoard();
}

// MainFrm.cpp
BOOL CMainFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
	if(nCode == CN_UPDATE_COMMAND_UI && pHandlerInfo == NULL &&
	   nID >= ID_MASK_LINE && nID <= ID_MASK_SPLINE)
	{
		if(m_bItemMaskTools)
		{
			((CCmdUI*)pExtra)->Enable(FALSE);
			return TRUE;      // 뷰로 넘기지 않고 여기서 종료
		}
	}
	return CMDIFrameWndEx::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

void CMainFrame::OnPrintColorSet()
{
#ifdef _DEBUG
	CPrintColorDlg dlg(this);
	dlg.DoModal();
#endif
}


void CMainFrame::SetItemMaskUI(BOOL rt)
{
	m_bItemMaskTools = rt;
}

void CMainFrame::RemoveClipBoard()
{
	CDraw * pDraw;
	POSITION pos = m_pClipBoard.GetHeadPosition();
	int cnt = 0;
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_pClipBoard.GetNext(pos);
		delete pDraw;
		cnt++;
	}
	m_pClipBoard.RemoveAll();
}

LRESULT CMainFrame::OnNewVersionNotify(WPARAM, LPARAM)
{
    MessageBeep(MB_ICONEXCLAMATION);
    return 0;
}

LRESULT CMainFrame::OnCloseSplash(WPARAM, LPARAM)
{
    CSplashWindow::HideSplashScreen();  // UI thread - safe
    return 0;
}

LRESULT CMainFrame::OnRestoreFiles(WPARAM, LPARAM)
{
	CString strRestartFiles = AfxGetApp()->GetProfileString(_T("Settings"), _T("RestartFiles"), _T(""));
	if (strRestartFiles.IsEmpty()) return 0;
	AfxGetApp()->WriteProfileString(_T("Settings"), _T("RestartFiles"), _T(""));

	int nPos = 0;
	BOOL bFirst = TRUE;
	CString strToken = strRestartFiles.Tokenize(_T("|"), nPos);
	while (!strToken.IsEmpty())
	{
		CString strLoadPath;
		CString strOrigTitle;
		BOOL bTemp = FALSE;

		if (!strToken.IsEmpty() && strToken.GetAt(0) == _T('~'))
		{
			// Temp file: ~temppath~originaltitle
			int nSep = strToken.Find(_T('~'), 1);
			if (nSep > 1)
			{
				strLoadPath  = strToken.Mid(1, nSep - 1);
				strOrigTitle = strToken.Mid(nSep + 1);
			}
			bTemp = TRUE;
		}
		else
		{
			strLoadPath = strToken;
		}

		if (!strLoadPath.IsEmpty())
		{
			if (bFirst && m_pDoc != NULL)
			{
				m_pDoc->OnOpenDocument(strLoadPath);
				if (bTemp)
				{
						m_pDoc->SetTitle(strOrigTitle);
					m_pDoc->SetModifiedFlag(TRUE);
					::DeleteFile(strLoadPath);
				}
				else
				{
					m_pDoc->SetPathName(strLoadPath);
				}
				bFirst = FALSE;
			}
			else
			{
				CDocument* pNewDoc = AfxGetApp()->OpenDocumentFile(strLoadPath);
				if (pNewDoc && bTemp)
				{
					pNewDoc->SetTitle(strOrigTitle);
					pNewDoc->SetModifiedFlag(TRUE);
					::DeleteFile(strLoadPath);
				}
			}
		}
		strToken = strRestartFiles.Tokenize(_T("|"), nPos);
	}
	return 0;
}



BOOL CMainFrame::CreateImageSelBar()
{

	CMyCAM2App* pApp = (CMyCAM2App*)AfxGetApp();
	CImageSelBar& bar = pApp->GetImageSelBar();
	/*	
	CMyCAM2App* pApp = (CMyCAM2App*)AfxGetApp();
	CImageSelBar& bar = pApp->GetImageSelBar();

	DWORD dockStyle = CBRS_TOP| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
	if (!bar.CreateEx(this, TBSTYLE_FLAT|TBSTYLE_WRAPABLE, WS_CHILD | WS_VISIBLE | 
		dockStyle) ||
		!bar.LoadBitmap(IDB_IMAGESEL) ||
		!bar.SetButtons(imageSel, sizeof(imageSel)/sizeof(UINT)))
	{
		TRACE0("Jewel-Bar konnte nicht erstellt werden\n");
		return -1;      // Fehler bei Erstellung
	}
*/
	// create image selection bar 
/*	DWORD dockStyle = CBRS_TOP| CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC;
	if (!m_wndSubTool.CreateEx(this, TBSTYLE_FLAT|TBSTYLE_WRAPABLE, WS_CHILD | 
		dockStyle) ||
		!m_wndSubTool.LoadBitmap(IDB_IMAGESEL) ||
		!m_wndSubTool.SetButtons(imageSel, sizeof(imageSel)/sizeof(UINT)))
	{
		TRACE0("Failed to create image selection bar\n");
		return FALSE;
	}
*/
	if (!bar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD 
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		, CRect(0,0,0,0), uiImageSelBarId) ||
		!bar.LoadBitmap(IDB_IMAGESEL) ||
		!bar.SetButtons(imageSel, sizeof(imageSel)/sizeof(UINT)))
	{
		TRACE0("Failed to create image selection bar\n");
		return FALSE;
	}
	EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&bar);



//	m_wndSubTool->SetWindowText(_T("Select"));
//	m_wndSubTool.EnableDocking(0);
//	m_wndSubTool.SetColumns(4);
//	bar.SetColumns(4);
//	EnableDocking(CBRS_ALIGN_ANY);
//	DockPane(&bar);
//	DockControlBar(&bar);//	DockPane(bar);

//	RepositionBars(AFX_IDW_CONTROLBAR_FIRST,AFX_IDW_CONTROLBAR_LAST, 0);
//	bar.EnableDocking(CBRS_ALIGN_ANY);
//	FloatControlBar(&bar, CPoint(100,100), CBRS_NOALIGN);
	return TRUE;
}


CMFCToolBar* CMainFrame::GetToolBar(int mode)
{
	CMFCToolBar* pBar = NULL;
	switch(mode)
	{
		case 1:
		{
			if(m_wndToolBarSnap.GetSafeHwnd())
				pBar = &m_wndToolBarSnap;
		}break;
		case 2:
		{
			if(m_wndToolSelect.GetSafeHwnd())
				pBar = &m_wndToolSelect;
		}break;
	}
	return pBar;
}

#if 0
void CMainFrame::OnMyCustbtn()
{
	CMFCToolBarButton*	pButton = NULL;
	int					nIdxCmd = -1;
	int					nIdxImg = -1;


	// Image loading is not handled here when confirmed.
	if (m_nIdxOrgImg < 0 || m_nIdxChkImg < 0)
		return;

	// Click check state
	m_bClicked = !m_bClicked;

	// Image index matching click state
	// m_nIdxChkImg : checked image index, m_nIdxOrgImg : unchecked image index
	nIdxImg = ((m_bClicked == TRUE)? m_nIdxChkImg : m_nIdxOrgImg);

	// Check button index by Command ID
	nIdxCmd = m_wndTool_tool.CommandToIndex(ID_WORK_AREA);
	
	// Image index matching click state
	if ((pButton = m_wndTool_tool.GetButton(nIdxCmd)) != NULL)
		pButton->SetImage(nIdxImg);
}


 
BOOL CMainFrame::InitMyToolBar()
{
	CMFCToolBarImages*	pImage = NULL;
	

	if (m_wndTool_tool.GetSafeHwnd() == NULL)
		return FALSE;

	if ((pImage = m_wndTool_tool.GetImages()) == NULL)
		return FALSE;

	// Check current image index
	m_nIdxOrgImg = m_wndTool_tool.GetDefaultImage(ID_WORK_AREA);

	// Set newly added image index
	m_nIdxChkImg = pImage->GetCount();

	// Load image index shown on click
	if (!pImage->Load(IDB_WORK_AREA, 0, TRUE))
		return FALSE;

	return TRUE;
}
#endif
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWndEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	BOOL bNameValid;
	// The following comment describes the MDI tab appearance.
	OnApplicationLook(theApp.m_nAppLook);

	CMDITabInfo mdiTabParams;
	mdiTabParams.m_style = CMFCTabCtrl::STYLE_3D_ONENOTE; // other available styles...
	mdiTabParams.m_bActiveTabCloseButton = TRUE;      // set FALSE to place close button at right of tab area
	mdiTabParams.m_bTabIcons = FALSE;    // set TRUE to enable MDI tab icons
	mdiTabParams.m_bAutoColor = TRUE;    // set FALSE to disable MDI tab auto-color
	mdiTabParams.m_bDocumentMenu = TRUE; // enable document menu at right edge of tab area
	EnableMDITabbedGroups(FALSE, mdiTabParams);


	if (!m_wndMenuBar.Create(this))
	{
		TRACE0("Failed to create tab window.\n");
		return -1;      // failed to create
	}

//	if (!CreateImageSelBar())
//	{
//		return -1;
//	}


	m_wndMenuBar.SetPaneStyle(m_wndMenuBar.GetPaneStyle() | CBRS_SIZE_DYNAMIC | CBRS_TOOLTIPS | CBRS_FLYBY);

	// Enabling this pane does not move focus.
	CMFCPopupMenu::SetForceMenuFocus(TRUE);

/*	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(theApp.m_bHiColorIcons ? IDR_MAINFRAME_256 : IDR_MAINFRAME))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
*/


	if (!m_wndToolBar.CreateEx(this,
		TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE 
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC,
		CRect(0,0,0,0), uiToolBarId) ||
		!m_wndToolBar.LoadToolBar(theApp.m_bHiColorIcons ? IDR_MAINFRAME_256 : IDR_MAINFRAME))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	// Set toolbar image size to 24x24
	m_wndToolBar.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolBarDraw.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiDrawToolBarId) ||
		!m_wndToolBarDraw.LoadToolBar(theApp.m_bHiColorIcons ? IDR_DRAW_256 : IDR_DRAW_256))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolBarDraw.SetLockedSizes(CSize(31,31), CSize(24,24));

	CMFCDropDownToolbarButton::m_uiShowBarDelay = 200;
// Compact "main" draw toolbar: Line / Circle (flyouts) + Text.
	// NOT locked: the bar is user-movable and its docked position is persisted
	// like every other toolbar.  The flyout drop-down buttons use CMyFlyoutButton
	// whose Serialize is restore-safe, so persisting/restoring them is fine.
	TRACE(_T("[MainDraw] === create main draw toolbar (barId=%u) ===\n"), uiMainDrawBarId);
	if (!m_wndMainDraw.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiMainDrawBarId) ||
		!m_wndMainDraw.LoadToolBar(IDR_DRAW_256))
	{
		TRACE0("Failed to create main draw toolbar.\n");
		return -1;      // failed to create
	}
	TRACE(_T("[MainDraw] main toolbar created + loaded (count=%d), building flyouts...\n"),
		m_wndMainDraw.GetCount());
	UINT flyid[10];
	UINT toolid[10];
	flyid[0] = uiPointFlyoutBarId;
	flyid[1] = uiLineFlyoutBarId;
	flyid[2] = uiCircleFlyoutBarId;
	flyid[3] = uiArcFlyoutBarId;
	flyid[4] = uiPolygonFlyoutBarId;
	flyid[5] = uiDimensionFlyoutBarId;
//	flyid[6] = uiEditFlyoutBarId;
//	flyid[7] = uiCopyFlyoutBarId;
	m_wndMainDraw.SetLockedSizes(CSize(31,31), CSize(24,24));
	m_wndMainDraw.InitDrawFlyouts(this, flyid);
	TRACE(_T("[MainEdit] main toolbar created + loaded (count=%d), building flyouts...\n"),
		m_wndMainDraw.GetCount());

	TRACE(_T("[MainEdit] === create main edit toolbar (barId=%u) ===\n"), m_wndEditMain);
	if (!m_wndEditMain.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiMainEditBarId) ||
		!m_wndEditMain.LoadToolBar(IDR_EDIT_MAIN))
	{
		TRACE0("Failed to create main draw toolbar.\n");
		return -1;      // failed to create
	}
	flyid[0] = uiFilletFlyoutBarId;
	flyid[1] = uiTrimFlyoutBarId;
	flyid[2] = uiExtendFlyoutBarId;
	flyid[3] = uiCopyFlyoutBarId;
	m_wndEditMain.SetLockedSizes(CSize(31,31), CSize(24,24));
	m_wndEditMain.InitEditFlyouts(this, flyid);
	TRACE(_T("[EditDraw] main toolbar created + loaded (count=%d), building flyouts...\n"),
		m_wndEditMain.GetCount());

	// Compact "main" wire toolbar: Insert / Modify flyouts (2 buttons).
	TRACE(_T("[WireMain] === create main wire toolbar (barId=%u) ===\n"), uiWireMainBarId);
	if (!m_wndWireMain.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiWireMainBarId) ||
		!m_wndWireMain.LoadToolBar(IDR_WIRE_MAIN))
	{
		TRACE0("Failed to create main wire toolbar.\n");
		return -1;      // failed to create
	}
	flyid[0] = uiWireMakeFlyoutId;
	flyid[1] = uiWireInsFlyoutId;
	flyid[2] = uiWireModFlyoutId;
	toolid[0] =IDR_WIRE_MAKE_SUB;
	toolid[1] = IDR_WIRE_SUB;
	toolid[2] = IDR_WIRE_MOD_SUB;
	m_wndWireMain.SetLockedSizes(CSize(31,31), CSize(24,24));
	m_wndWireMain.InitWireFlyouts(this, flyid,toolid);
	TRACE(_T("[WireMain] === main wire toolbar ready ===\n"));

	if (!m_wndToolBarArray.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiArrayToolBarId) ||
		!m_wndToolBarArray.LoadToolBar(theApp.m_bHiColorIcons ? IDR_ARRAY_256 : IDR_ARRAY_256))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolBarArray.SetLockedSizes(CSize(31,31), CSize(24,24));


	if (!m_wndLayerBar.CreateEx(this,
		TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE 
		| CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC,
		CRect(0,0,0,0), uiLayerToolBarId) ||
		!m_wndLayerBar.LoadToolBar(theApp.m_bHiColorIcons ? IDR_LAYERLINETYPE : IDR_LAYERLINETYPE))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndLayerBar.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolBarTrim.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiTrimToolBarId) ||
		!m_wndToolBarTrim.LoadToolBar(IDR_EDIT_TRIM))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create  m_wndToolBarWire
	}
	m_wndToolBarTrim.SetLockedSizes(CSize(31,31), CSize(24,24));

	CWnd * pWnd;
	HWND hwnd;
	hwnd = m_wndLayerBar.GetSafeHwnd();
	pWnd = CWnd::FromHandle(hwnd);
	BOOL rt;
	m_wndLayerBar.SetButtonInfo(5,ID_DUMMY_COLOR,TBBS_SEPARATOR,40);
	CRect itemRect;
	m_wndLayerBar.GetItemRect(5,&itemRect);
//	itemRect.left += 15;
	//itemRect.right += 1;
	rt = m_ColorBtn.Create(_T("xxx"),WS_CHILD|WS_VISIBLE,itemRect,pWnd,ID_DUMMY_COLOR);
	m_ColorBtn.SetColour(7);

/*	TBBUTTONINFO inf;
    inf.cbSize=sizeof(inf);
    inf.dwMask=TBIF_STYLE;
    inf.fsStyle=BTNS_DROPDOWN | BTNS_AUTOSIZE ;
    m_wndToolBar.SendMessage(TB_HIDEBUTTON, ID_TESTVIEW, (LPARAM)&inf); 
*/

//	ModifyStyle(m_wndToolBarSnap.GetSafeHwnd(),WS_CAPTION, NULL,0);
//		ModifyStyle(WS_CAPTION, NULL); // remove title bar

	if (!m_wndToolBarWire.CreateEx(this, TBSTYLE_FLAT,
		WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiWireToolBarId) ||
		!m_wndToolBarWire.LoadToolBar(IDR_TOOL_WIRE))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create  m_wndToolBarWire
	}
	m_wndToolBarWire.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolBarSnap.CreateEx(this, TBSTYLE_FLAT, 
			WS_CHILD | WS_VISIBLE |	CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS |  CBRS_FLYBY | CBRS_SIZE_DYNAMIC |CBRS_FLOAT_MULTI, 
			CRect(0,0,0,0), uiSnapToolBarId) ||
		!m_wndToolBarSnap.LoadToolBar(IDR_TOOL_SNAP))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolBarSnap.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolTrace.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uitool_TraceBarId) ||
		!m_wndToolTrace.LoadToolBar(IDR_TOOLTRACE))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create  m_wndToolBarWire
	}
	m_wndToolTrace.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolWireInsert.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiWireInsertBarId) ||
		!m_wndToolWireInsert.LoadToolBar(IDR_WIRE_INSERT))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolWireInsert.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolWireModify.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiWireModifyBarId) ||
		!m_wndToolWireModify.LoadToolBar(IDR_WIRE_MODIFY))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolWireModify.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolWireEdit.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiWireEditToolBarId) ||
		!m_wndToolWireEdit.LoadToolBar(IDR_WIRE_EDIT))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create  m_wndToolBarWire
	}
	m_wndToolWireEdit.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolBarMisc.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC
		,CRect(0,0,0,0), uiMiscToolBarId) ||
		!m_wndToolBarMisc.LoadToolBar(IDR_TOOL_MISC))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolBar.SetLockedSizes(CSize(31,31), CSize(24,24));

/*
	if (!m_wndToolDim.CreateEx(this, TBSTYLE_FLAT, 
			WS_CHILD | WS_VISIBLE | 	CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS |  CBRS_FLYBY | CBRS_SIZE_DYNAMIC |CBRS_FLOAT_MULTI, 
			CRect(0,0,0,0), uiDimBarId) ||
		!m_wndToolDim.LoadToolBar(IDR_TOOL_DIM))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolDim.SetLockedSizes(CSize(31,31), CSize(24,24));
*/
	if (!m_wndTool_tool.CreateEx(this, 
			TBSTYLE_FLAT, 
			WS_CHILD | 	CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS |  CBRS_FLYBY | CBRS_SIZE_DYNAMIC |CBRS_FLOAT_MULTI, 
			CRect(0,0,0,0), uitool_toolBarId) ||
		!m_wndTool_tool.LoadToolBar(IDR_TOOL_TOOL))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolBar.SetLockedSizes(CSize(31,31), CSize(24,24));
	
	if (!m_wndToolSelect.CreateEx(this, TBSTYLE_FLAT, 
			WS_CHILD | WS_VISIBLE | 	CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS |  CBRS_FLYBY | CBRS_SIZE_DYNAMIC |CBRS_FLOAT_MULTI, 
			CRect(0,0,0,0), uiSelectToolBarId) ||
		!m_wndToolSelect.LoadToolBar(IDR_TOOL_SEL))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolSelect.SetLockedSizes(CSize(31,31), CSize(24,24));

	if (!m_wndToolItemMask.CreateEx(this, TBSTYLE_FLAT, 
			WS_CHILD | WS_VISIBLE | 	CBRS_TOP | CBRS_GRIPPER | CBRS_TOOLTIPS |  CBRS_FLYBY | CBRS_SIZE_DYNAMIC |CBRS_FLOAT_MULTI, 
			CRect(0,0,0,0), uiItemMaskId) ||
		!m_wndToolItemMask.LoadToolBar(IDR_ITEM_MASK))
	{
		TRACE0("Failed to create output window.\n");
		return -1;      // failed to create
	}
	m_wndToolItemMask.SetLockedSizes(CSize(31,31), CSize(24,24));

//	InitMyToolBar();

	CString strToolBarName;
	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_STANDARD);
	ASSERT(bNameValid);
	m_wndToolBar.SetWindowText(strToolBarName);
	
	bNameValid = strToolBarName.LoadString(IDS_LAYER_LINE);
	ASSERT(bNameValid);
	m_wndLayerBar.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_DRAW);
	ASSERT(bNameValid);
	m_wndToolBarDraw.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_DRAW_FLY);
	ASSERT(bNameValid);
	m_wndMainDraw.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_EDIT_FLY);
	ASSERT(bNameValid);
	m_wndEditMain.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_WIRE);
		ASSERT(bNameValid);
	m_wndWireMain.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_ARRAY);
	ASSERT(bNameValid);
	m_wndToolBarArray.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_SNAP);
	ASSERT(bNameValid);
	m_wndToolBarSnap.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_SELECT);
	ASSERT(bNameValid);
	m_wndToolSelect.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_TRIM);
	ASSERT(bNameValid);
	m_wndToolBarTrim.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_MISC);
	ASSERT(bNameValid);
	m_wndToolBarMisc.SetWindowText(strToolBarName);

#ifdef _WIRE_
	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_WIREINS);
	ASSERT(bNameValid);
	m_wndToolWireInsert.SetWindowText(strToolBarName);
#endif
	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_WIRE);
	ASSERT(bNameValid);
	m_wndToolBarWire.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLTRACE);
	ASSERT(bNameValid);
	m_wndToolTrace.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_WIREEDIT);
	ASSERT(bNameValid);
	m_wndToolWireEdit.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_WIREMODI);
	ASSERT(bNameValid);
	m_wndToolWireModify.SetWindowText(strToolBarName);

//	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_DIM);
//	ASSERT(bNameValid);
//	m_wndToolDim.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_ITEMMASK);
	ASSERT(bNameValid);
	m_wndToolItemMask.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_TOOL);
	ASSERT(bNameValid);
	m_wndTool_tool.SetWindowText(strToolBarName);

	bNameValid = strToolBarName.LoadString(IDS_TOOLBAR_ARRAY);
	ASSERT(bNameValid);
	m_wndToolBarArray.SetWindowText(strToolBarName);

	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);
	m_wndToolBar.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndLayerBar.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolBarSnap.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolSelect.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolBarDraw.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndMainDraw.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndEditMain.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndWireMain.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolBarArray.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolBarWire.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolTrace.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolWireEdit.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolBarTrim.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolBarMisc.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndToolItemMask.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
//	m_wndToolDim.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	m_wndTool_tool.EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);

	// Perform work that should be done before showing the frame.
	InitUserToolbars(NULL, uiFirstUserToolBarId, uiLastUserToolBarId);

	if (!m_wndStatusBar.Create(this))
	{
		TRACE0("Failed to create view window.\n");
		return -1;      // failed to create
	}
	m_wndStatusBar.SetIndicators(indicators, sizeof(indicators)/sizeof(UINT));
	m_wndStatusBar.SetPaneInfo(1,ID_INDICATOR_SNAP,SBPS_NORMAL,40);
	m_wndStatusBar.SetPaneInfo(2,ID_INDICATOR_COORD,SBPS_NORMAL,110);

	// TODO: Add extra initialization here after docking panes are created.
	EnableDocking(CBRS_ALIGN_ANY);

	// Pin menu bar to top so new toolbars cannot push it away
	m_wndMenuBar.SetPaneStyle(m_wndMenuBar.GetPaneStyle() | CBRS_SIZE_DYNAMIC);
	m_wndMenuBar.EnableDocking(CBRS_ALIGN_TOP);
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	m_wndEditMain.EnableDocking(CBRS_ALIGN_ANY);
	m_wndLayerBar.EnableDocking(CBRS_ALIGN_ANY);

	m_wndToolBarSnap.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolSelect.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolBarDraw.EnableDocking(CBRS_ALIGN_ANY);
	m_wndMainDraw.EnableDocking(CBRS_ALIGN_ANY);
	m_wndWireMain.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolBarArray.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolBarTrim.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolBarMisc.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolWireInsert.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolBarWire.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolTrace.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolWireEdit.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolWireModify.EnableDocking(CBRS_ALIGN_ANY);
	m_wndToolItemMask.EnableDocking(CBRS_ALIGN_ANY);
//	m_wndToolDim.EnableDocking(CBRS_ALIGN_ANY);
	m_wndTool_tool.EnableDocking(CBRS_ALIGN_ANY);

	EnableDocking(CBRS_ALIGN_ANY);


	DockPane(&m_wndMenuBar);  // dock menu bar first
	DockPane(&m_wndToolBar);
	DockPane(&m_wndEditMain);
	m_dockManager.DockPaneLeftOf(&m_wndEditMain, &m_wndToolBar);
	DockPane(&m_wndToolBarDraw);
	m_dockManager.DockPaneLeftOf(&m_wndToolBar, &m_wndToolBarDraw);
	DockPane(&m_wndMainDraw);
	m_dockManager.DockPaneLeftOf(&m_wndToolBarDraw, &m_wndMainDraw);
	DockPane(&m_wndWireMain);
	DockPane(&m_wndToolItemMask);
	m_dockManager.DockPaneLeftOf(&m_wndWireMain, &m_wndToolItemMask);
	DockPane(&m_wndLayerBar);
	DockPane(&m_wndToolBarTrim);
	m_dockManager.DockPaneLeftOf(&m_wndLayerBar, &m_wndToolBarTrim);
	DockPane(&m_wndToolBarArray);
	DockPane(&m_wndToolBarMisc);
	m_dockManager.DockPaneLeftOf(&m_wndToolBarArray, &m_wndToolBarMisc);

//	DockPane(&m_wndToolBarTrim);
	DockPane(&m_wndToolBarWire);
	DockPane(&m_wndToolWireModify);
	m_dockManager.DockPaneLeftOf(&m_wndToolBarWire, &m_wndToolWireModify);
	DockPane(&m_wndToolWireInsert);
	DockPane(&m_wndToolWireEdit);
	m_dockManager.DockPaneLeftOf(&m_wndToolWireInsert, &m_wndToolWireEdit);

// If docking fails, CPaneWnd object is deleted.
//	DockPane(&m_wndToolDim);
//	CBasePane* pFirstBar = &m_wndToolDim;
//	m_dockManager.DockPane(pFirstBar);

//	DockPane(&m_wndToolDim);
//	DockPane(&m_wndToolItemMask);
//	m_dockManager.DockPaneLeftOf(&m_wndToolDim, &m_wndToolItemMask);

	DockPane(&m_wndToolBarSnap);
	DockPane(&m_wndToolSelect);
	m_dockManager.DockPaneLeftOf(&m_wndToolBarSnap, &m_wndToolSelect);

	DockPane(&m_wndTool_tool);
	DockPane(&m_wndToolTrace);

//	LocateToolBar(this,(CToolBar*)&m_wndToolBar,(CToolBar*)&m_wndToolBarDraw);
//	DockControlBar((CControlBar *)&m_wndToolBar, AFX_IDW_DOCKBAR_TOP); 

//	DockControlBarLeftOf(&m_wndLayerBar,&m_wndToolBar);
//	DockControlBarLeftOf((CToolBar*)&m_wndToolBarDraw,(CToolBar*)&m_wndToolBar);

	// Enable Visual Studio 2005-style docking pane.
	CDockingManager::SetDockingMode(DT_SMART);
	// Enable Visual Studio 2005-style docking pane auto-hide.
	EnableAutoHidePanes(CBRS_ALIGN_ANY);

	// Load images (standard size and large size).
	CMFCToolBar::AddToolBarForImageCollection(IDR_MENU_IMAGES, theApp.m_bHiColorIcons ? IDB_MENU_IMAGES_24 : 0);

	// Create docking pane.
	if (!CreateDockingWindows())
	{
		TRACE0("Failed to create docking pane.\n");
		return -1;
	}

//	m_wndFileView.EnableDocking(CBRS_ALIGN_ANY);
//	m_wndClassView.EnableDocking(CBRS_ALIGN_ANY);
	m_wndMyBarView.EnableDocking(CBRS_ALIGN_ANY);
//	DockPane(&m_wndFileView);
	CDockablePane* pTabbedBar = NULL;
//	m_wndClassView.AttachToTabWnd(&m_wndFileView, DM_SHOW, TRUE, &pTabbedBar);

	DockPane(&m_wndMyBarView);

//	SetMessageHandleWnd(m_wndMyBarView.GetMsgDialogBox()->GetSafeHwnd());

	// Enable output pane resize.
	EnableWindowsDialog(ID_WINDOW_MANAGER, ID_WINDOW_MANAGER, FALSE);

	// Enable docking pane resize while output pane visible.
	EnablePaneMenu(TRUE, ID_VIEW_CUSTOMIZE, strCustomize, ID_VIEW_TOOLBAR);

	// Enable drag (while holding <Alt>) to float and dock panes.
	CMFCToolBar::EnableQuickCustomization();

	if (CMFCToolBar::GetUserImages() == NULL)
	{
		// Load images for standard size and large size.
		if (m_UserImages.Load(_T(".\\UserImages.bmp")))
		{
       m_UserImages.SetImageSize(CSize(24,24));
			CMFCToolBar::SetUserImages(&m_UserImages);
		}
	}

	// Enable full-row select (most recently used list).
	// TODO: Replace default images with better ones matching the toolbar.
	CList<UINT, UINT> lstBasicCommands;

	lstBasicCommands.AddTail(ID_FILE_NEW);
	lstBasicCommands.AddTail(ID_FILE_OPEN);
	lstBasicCommands.AddTail(ID_FILE_SAVE);
	lstBasicCommands.AddTail(ID_FILE_PRINT);
	lstBasicCommands.AddTail(ID_APP_EXIT);
	lstBasicCommands.AddTail(ID_EDIT_CUT);
	lstBasicCommands.AddTail(ID_EDIT_PASTE);
	lstBasicCommands.AddTail(ID_EDIT_UNDO);
	lstBasicCommands.AddTail(ID_APP_ABOUT);
	lstBasicCommands.AddTail(ID_VIEW_STATUS_BAR);
	lstBasicCommands.AddTail(ID_VIEW_TOOLBAR);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2003);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_VS_2005);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_BLUE);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_SILVER);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_BLACK);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_OFF_2007_AQUA);
	lstBasicCommands.AddTail(ID_VIEW_APPLOOK_WINDOWS_7);
	lstBasicCommands.AddTail(ID_SORTING_SORTALPHABETIC);
	lstBasicCommands.AddTail(ID_SORTING_SORTBYTYPE);
	lstBasicCommands.AddTail(ID_SORTING_SORTBYACCESS);
	lstBasicCommands.AddTail(ID_SORTING_GROUPBYTYPE);

	LoadBarState(_T("ToolBarState"));
	// LoadBarState ?? flyout ??? ???
	{
		UINT flyid2[10] = {0};
		flyid2[0] = uiPointFlyoutBarId;
		flyid2[1] = uiLineFlyoutBarId;
		flyid2[2] = uiCircleFlyoutBarId;
		flyid2[3] = uiArcFlyoutBarId;
		flyid2[4] = uiPolygonFlyoutBarId;
		flyid2[5] = uiDimensionFlyoutBarId;
		m_wndMainDraw.InitDrawFlyouts(this, flyid2);
		UINT flyid3[10] = {0};
		flyid3[0] = uiFilletFlyoutBarId;
		flyid3[1] = uiTrimFlyoutBarId;
		flyid3[2] = uiExtendFlyoutBarId;
		flyid3[3] = uiCopyFlyoutBarId;
		m_wndEditMain.InitEditFlyouts(this, flyid3);
	}
//	CMFCToolBar::SetBasicCommands(lstBasicCommands);

	SetBitMap(IDB_LOGO);
	UpdateWindow();

//	CSplashWnd::ShowSplashScreen(this);

	// Note: call after OnShowWindow (after CMFCMenuBar initialization)
	// Note: call after OnCreate completes (after RestoreOriginalstate completes)
//	PostMessage(WM_LANG_APPLY, 0, 0);
	// Always show keyboard shortcut underlines (use MFC's own flag, not UISTATE)
	afxGlobalData.m_bSysUnderlineKeyboardShortcuts = TRUE;
	afxGlobalData.m_bUnderlineKeyboardShortcuts = TRUE;
	return 0;
}

/*
LRESULT CMainFrame::OnLangApply(WPARAM, LPARAM)
{
	// Called after OnCreate - after RestoreOriginalstate completes
	ApplyLanguageToUI();
	return 0;
}
*/

// Note: current state + new state
void CMainFrame::GetMessageString(UINT nID, CString& rMessage) const
{
	CLangManager* pLM = CLangManager::GetInstance();
	if (pLM && pLM->GetLanguage() != LANG_KOREAN && pLM->HasCommandStrings())
	{
		LPCTSTR szSym = FindSymbolByCmd(nID);
		if (szSym)
		{
			// Replace "text\ntext" format in rMessage
			// MFC \n before=current state, \n after=new state separated
			CString strStatus  = pLM->GetCommandString(szSym, false);
			CString strTooltip = pLM->GetCommandString(szSym, true);
			if (!strStatus.IsEmpty() || !strTooltip.IsEmpty())
			{
				rMessage = strStatus + _T("\n") + strTooltip;
				return;
			}
		}
	}
	CMDIFrameWndEx::GetMessageString(nID, rMessage);
}

// Central tooltip provider.  CMFCToolBar::OnUserToolTip routes every toolbar
// button's tooltip request here (including buttons on the flyout drop-down
// popup, which are hosted by a base CMFCDropDownToolBar we cannot subclass).
// Returning TRUE with strTTText overrides the default (Korean resource) text.
BOOL CMainFrame::GetToolbarButtonToolTipText(CMFCToolBarButton* pButton, CString& strTTText)
{
	if (pButton == NULL || pButton->m_nID == 0)
		return FALSE;

	CLangManager* pLM = CLangManager::GetInstance();
	if (pLM == NULL || pLM->GetLanguage() == LANG_KOREAN || !pLM->HasCommandStrings())
		return FALSE;   // Korean / no translations -> use the default text

	LPCTSTR szSym = FindSymbolByCmd(pButton->m_nID);
	if (szSym == NULL)
		return FALSE;

	CString strTooltip = pLM->GetCommandString(szSym, true);
	if (strTooltip.IsEmpty())
		return FALSE;

	strTTText = strTooltip;
	return TRUE;
}

static std::map<UINT,CString> s_korPopupText;

void CMainFrame::ApplyLanguageToUI()
{
	if (!::IsWindow(m_hWnd) || !::IsWindow(m_wndMenuBar.GetSafeHwnd())) return;

	CLangManager* pLM = CLangManager::GetInstance();
	if (!pLM) return;

	// Load current language strings from RC file
	if (!pLM->HasMenuBarOriginal())
	{
		std::vector<std::wstring> orig;
		HMENU hRC = ::LoadMenu(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));
		if (hRC)
		{
			int n = ::GetMenuItemCount(hRC);
			for (int j = 0; j < n; j++)
			{
				if (!(::GetMenuState(hRC,j,MF_BYPOSITION) & MF_POPUP)) continue;
				TCHAR sz[256]; ZeroMemory(sz,sizeof(sz));
				::GetMenuString(hRC,j,sz,255,MF_BYPOSITION);
				if (sz[0]) orig.push_back(std::wstring(sz));
			}
			::DestroyMenu(hRC);
		}
		if (!orig.empty()) pLM->SaveMenuBarOriginal(orig);
	}

	if (!pLM->HasMenuBarOriginal()) return;

	const std::vector<std::wstring>& orig = pLM->GetMenuBarOriginal();
	int   nLang    = pLM->GetLanguage();
	int   nCount   = m_wndMenuBar.GetCount();
	HMENU hMenuBar = m_wndMenuBar.GetHMenu();
	bool  bChanged = false;

	// GetPopupMenu() returns submenu; check if valid
	// m_strText is used to identify button as popup button
	int nOrigIdx = 0;
	for (int i = 0; i < nCount && nOrigIdx < (int)orig.size(); i++)
	{
		CMFCToolBarMenuButton* pBtn =
			DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, m_wndMenuBar.GetButton(i));
		if (!pBtn) continue;

		// m_strText is system button (MDI window menu); skip
		if (pBtn->m_strText.IsEmpty()) continue;

		CString strOrig(orig[nOrigIdx].c_str());
		nOrigIdx++;

		CString strTarget;
		if (nLang == LANG_KOREAN)
			strTarget = strOrig;
		else
		{
			strTarget = pLM->GetPopupString(strOrig);
			if (strTarget.IsEmpty()) strTarget = strOrig;
		}

		if (pBtn->m_strText == strTarget) continue;
		pBtn->m_strText = strTarget;

		if (hMenuBar && ::IsMenu(hMenuBar))
		{
			MENUITEMINFO mii;
			ZeroMemory(&mii, sizeof(MENUITEMINFO));
			mii.cbSize     = sizeof(MENUITEMINFO);
			mii.fMask      = MIIM_STRING;
			mii.dwTypeData = strTarget.GetBuffer(0);
			::SetMenuItemInfo(hMenuBar, i, TRUE, &mii);
			strTarget.ReleaseBuffer();
		}
		bChanged = true;
	}

	if (bChanged && ::IsWindow(m_wndMenuBar.GetSafeHwnd()))
	{
		m_wndMenuBar.AdjustLayout();
		m_wndMenuBar.RedrawWindow(NULL, NULL,
			RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN | RDW_FRAME | RDW_ERASE);
		if (::IsWindow(m_hWnd)) RecalcLayout();
	}

	// Pre-capture Korean popup text from button list (runs once, at startup)
	if (s_korPopupText.empty())
	{
		int nBarCnt = m_wndMenuBar.GetCount();
		for (int ki = 0; ki < nBarCnt; ki++)
		{
			CMFCToolBarMenuButton* pTopBtn =
				DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, m_wndMenuBar.GetButton(ki));
			if (!pTopBtn) continue;
			CaptureButtonListText(pTopBtn->GetCommands(), s_korPopupText);
		}
	}
	// Restore Korean text to button list when switching to Korean
	if (nLang == LANG_KOREAN && !s_korPopupText.empty())
	{
		int nBarCnt2 = m_wndMenuBar.GetCount();
		for (int ki = 0; ki < nBarCnt2; ki++)
		{
			CMFCToolBarMenuButton* pTopBtn =
				DYNAMIC_DOWNCAST(CMFCToolBarMenuButton, m_wndMenuBar.GetButton(ki));
			if (!pTopBtn) continue;
			RestoreKorTextInButtonList(pTopBtn->GetCommands(), s_korPopupText);
		}
	}

	// Update menu item name
#define SET_TB(tb,lid) do{if(::IsWindow((tb).GetSafeHwnd()))(tb).SetWindowText(pLM->GetCString(lid));}while(0)
	SET_TB(m_wndToolBar,       LID_TOOLBAR_STANDARD);
	SET_TB(m_wndToolBarDraw,   LID_TOOLBAR_DRAW);
	SET_TB(m_wndMainDraw,      LID_TOOLBAR_DRAW_FLY);
	SET_TB(m_wndWireMain,      LID_TOOLBAR_WIRE_FLY);
	SET_TB(m_wndEditMain,      LID_TOOLBAR_EDIT_FLY);
	SET_TB(m_wndToolBarArray,  LID_TOOLBAR_ARRAY);
	SET_TB(m_wndToolBarSnap,   LID_TOOLBAR_SNAP);
	SET_TB(m_wndToolSelect,    LID_TOOLBAR_SELECT);
	SET_TB(m_wndToolBarTrim,   LID_TOOLBAR_TRIM);
	SET_TB(m_wndToolBarMisc,   LID_TOOLBAR_MISC);
	SET_TB(m_wndToolBarWire,   LID_TOOLBAR_WIRE);
	SET_TB(m_wndToolTrace,     LID_TOOLBAR_TRACE);
	SET_TB(m_wndToolWireEdit,  LID_TOOLBAR_WIREEDIT);
	SET_TB(m_wndToolWireInsert,LID_TOOLBAR_WIREINS);
	SET_TB(m_wndToolWireModify,LID_TOOLBAR_WIREMODI);
//	SET_TB(m_wndToolDim,       LID_TOOLBAR_DIM);
	SET_TB(m_wndToolItemMask,  LID_TOOLBAR_ITEMMASK);
	SET_TB(m_wndTool_tool,     LID_TOOLBAR_TOOL);
#undef SET_TB
}

void CMainFrame::OnLangSelect()
{
	CLangSelectDlg dlg(this);
	if (dlg.DoModal() == IDOK)
	{
		int nNew = dlg.GetSelectedLang();
		CLangManager::GetInstance()->SetLanguage(nNew);
		AfxGetApp()->WriteProfileInt(_T("Settings"), _T("Language"), nNew);

		// Prompt restart to apply language change
		CString strMsg, strTitle;
		if (nNew == LANG_KOREAN)
		{
			strMsg   = _T("언어 변경을 적용하려면 프로그램을 재시작해야 합니다.\n지금 재시작하시겠습니까?");
			strTitle = _T("재시작");
		}
		else
		{
			strMsg   = _T("The application needs to restart to apply the language change.\nRestart now?");
			strTitle = _T("Restart");
		}
		if (AfxMessageBox(strMsg, MB_YESNO | MB_ICONQUESTION) == IDYES)
		{
			// Save all open documents (including unsaved ones to temp files) for reload after restart
			CString strAllEntries;
			CMyCAM2App* pApp = (CMyCAM2App*)AfxGetApp();
			TCHAR szTempDir[MAX_PATH] = {0};
			::GetTempPath(MAX_PATH, szTempDir);
			int nTempIdx = 0;

			POSITION posT = pApp->GetFirstDocTemplatePosition();
			while (posT != NULL)
			{
				CDocTemplate* pTmpl = pApp->GetNextDocTemplate(posT);
				POSITION posD = pTmpl->GetFirstDocPosition();
				while (posD != NULL)
				{
					CDocument* pDoc = pTmpl->GetNextDoc(posD);
					CString strPath = pDoc->GetPathName();
					CString strEntry;

					if (!strPath.IsEmpty())
					{
						// Saved doc: save in-place, record path
						pDoc->OnSaveDocument(strPath);
						strEntry = strPath;
					}
					else
					{
						// Unsaved doc: serialize to temp file
						CString strTemp;
						strTemp.Format(_T("%sMyCAM2_rst_%d.emt"), szTempDir, nTempIdx++);
						if (pDoc->OnSaveDocument(strTemp))
						{
							// Format: ~temppath~originaltitle  (~ cannot appear in paths/titles)
							CString strOrigTitle = pDoc->GetTitle();
							strEntry.Format(_T("~%s~%s"), strTemp, strOrigTitle);
						}
					}

					if (!strEntry.IsEmpty())
					{
						if (!strAllEntries.IsEmpty())
							strAllEntries += _T("|");
						strAllEntries += strEntry;
					}
				}
			}
			if (!strAllEntries.IsEmpty())
				AfxGetApp()->WriteProfileString(_T("Settings"), _T("RestartFiles"), strAllEntries);

			TCHAR szExePath[MAX_PATH] = {0};
			::GetModuleFileName(NULL, szExePath, MAX_PATH);
			::ShellExecute(NULL, _T("open"), szExePath, NULL, NULL, SW_SHOW);
			AfxGetMainWnd()->PostMessage(WM_CLOSE);
		}
		else
		{
			ApplyLanguageToUI();
		}
	}
}

void CMainFrame::OnInitMenuPopup(CMenu* pPopupMenu, UINT nIndex, BOOL bSysMenu)
{
	CMDIFrameWndEx::OnInitMenuPopup(pPopupMenu, nIndex, bSysMenu);
	// Remove ID_WINDOW_NEW item that MFC adds automatically to Window menu
	if (!bSysMenu && pPopupMenu)
	{
		for (int i = 0; i < (int)pPopupMenu->GetMenuItemCount(); i++)
		{
			if (pPopupMenu->GetMenuItemID(i) == ID_WINDOW_NEW)
			{
				pPopupMenu->DeleteMenu(i, MF_BYPOSITION);
				break;
			}
		}
	}
	if (!bSysMenu && pPopupMenu)
	{
		HMENU hPopup = pPopupMenu->GetSafeHmenu();
		if (!hPopup || !::IsMenu(hPopup)) return;
		CLangManager* pLM = CLangManager::GetInstance();
		int nLang = pLM ? pLM->GetLanguage() : LANG_KOREAN;
		int nCnt = ::GetMenuItemCount(hPopup);
		if (nLang == LANG_KOREAN)
		{
			// Live-capture Korean text first time each item is seen in Korean mode
			for (int i = 0; i < nCnt; i++)
			{
				UINT nID = ::GetMenuItemID(hPopup, i);
				if (nID == 0 || nID == (UINT)-1) continue;
				if (s_korPopupText.find(nID) == s_korPopupText.end())
				{
					TCHAR sz[256] = {0};
					::GetMenuString(hPopup, i, sz, 255, MF_BYPOSITION);
					if (sz[0]) s_korPopupText[nID] = sz;
				}
			}
			// Restore Korean text via SetMenuItemInfo
			for (int i = 0; i < nCnt; i++)
			{
				UINT nID = ::GetMenuItemID(hPopup, i);
				if (nID == 0 || nID == (UINT)-1) continue;
				std::map<UINT,CString>::iterator it = s_korPopupText.find(nID);
				if (it != s_korPopupText.end())
				{
					MENUITEMINFO mii;
					ZeroMemory(&mii, sizeof(MENUITEMINFO));
					mii.cbSize = sizeof(MENUITEMINFO);
					mii.fMask = MIIM_STRING;
					mii.dwTypeData = it->second.GetBuffer(0);
					::SetMenuItemInfo(hPopup, i, TRUE, &mii);
					it->second.ReleaseBuffer();
				}
			}
		}
		else
		{
			ApplyLangToHMenu(hPopup);
		}
	}
}


void CMainFrame::LocateToolBar(CFrameWnd *pFW, CToolBar *pBar1, CToolBar *pBar2)
{
DWORD dw;
int n=0;
CRect rect;
pFW->RecalcLayout();
pBar1->GetWindowRect(&rect);
rect.OffsetRect(1,0);
dw=pBar1->GetBarStyle();
n = (dw & CBRS_ALIGN_TOP) ? AFX_IDW_DOCKBAR_TOP : n;
n = (dw & CBRS_ALIGN_BOTTOM && n==0) ? AFX_IDW_DOCKBAR_BOTTOM : n;
n = (dw & CBRS_ALIGN_LEFT && n==0) ? AFX_IDW_DOCKBAR_LEFT : n;
n = (dw & CBRS_ALIGN_RIGHT && n==0) ? AFX_IDW_DOCKBAR_RIGHT : n;
pFW->DockControlBar(pBar2, n, &rect);
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CMDIFrameWndEx::PreCreateWindow(cs) )
		return FALSE;
	// TODO: Modify CREATESTRUCT cs to change window class or style
	//  or other window attributes.

	return TRUE;
}

BOOL CMainFrame::CreateDockingWindows()
{
	BOOL bNameValid;

/*
// Create class pane.
	CString strClassView;
	bNameValid = strClassView.LoadString(IDS_CLASS_VIEW);
	ASSERT(bNameValid);
	if (!m_wndClassView.Create(strClassView, this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_CLASSVIEW, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT | CBRS_FLOAT_MULTI))
	{
		TRACE0("Failed to create class pane window.\n");
		return FALSE; // failed to create
	}

	// Create output pane.
	CString strFileView;
	bNameValid = strFileView.LoadString(IDS_FILE_VIEW);
	ASSERT(bNameValid);
	if (!m_wndFileView.Create(strFileView, this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_FILEVIEW, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_LEFT| CBRS_FLOAT_MULTI))
	{
		TRACE0("Failed to create output pane window.\n");
		return FALSE; // failed to create
	}
*/
	// Create MyBar pane.
	if (!m_wndMyBarView.Create(_T("CommandBar"), this, CRect(0, 0, 200, 200), TRUE, ID_VIEW_MY_LOG, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_BOTTOM| CBRS_FLOAT_MULTI))
	{
		TRACE0("Failed to create pane window.\n");
		return FALSE; // failed to create
	}

	// Create NC List pane (hidden until NC file is loaded).
	if (!m_wndNcListBar.Create(_T("NC Program"), this, CRect(0, 0, 250, 400), TRUE, ID_VIEW_NC_LIST,
		WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | CBRS_RIGHT | CBRS_FLOAT_MULTI))
	{
		TRACE0("Failed to create NC list pane.\n");
		return FALSE;
	}
	m_wndNcListBar.EnableDocking(CBRS_ALIGN_ANY);
	DockPane(&m_wndNcListBar);
	m_wndNcListBar.ShowPane(FALSE, FALSE, FALSE); // hidden until NC file loaded

	SetDockingWindowIcons(theApp.m_bHiColorIcons);
	return TRUE;
}

void CMainFrame::SetDockingWindowIcons(BOOL bHiColorIcons)
{
//	HICON hFileViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_FILE_VIEW_HC : IDI_FILE_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
//	m_wndFileView.SetIcon(hFileViewIcon, FALSE);

//	HICON hClassViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_CLASS_VIEW_HC : IDI_CLASS_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
//	m_wndClassView.SetIcon(hClassViewIcon, FALSE);

	HICON hMyBarViewIcon = (HICON) ::LoadImage(::AfxGetResourceHandle(), MAKEINTRESOURCE(bHiColorIcons ? IDI_CLASS_VIEW_HC : IDI_CLASS_VIEW), IMAGE_ICON, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON), 0);
	m_wndMyBarView.SetIcon(hMyBarViewIcon, FALSE);

}

// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWndEx::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWndEx::Dump(dc);
}
#endif //_DEBUG


// CMainFrame message handlers

void CMainFrame::OnWindowManager()
{
	ShowWindowsDialog();
}


// Apply English labels to MFC Customize dialog children (title+tabs+statics+buttons).
// Handles all 5 tabs: Commands, Toolbars, Keyboard, Menu, Options.
static BOOL CALLBACK EnglishifyCustomizeDlgEnum(HWND hwnd, LPARAM)
{
    // --- Tab control items ---
    char szClass[64] = {0};
    ::GetClassNameA(hwnd, szClass, 63);
    if (_stricmp(szClass, "SysTabControl32") == 0)
    {
        TC_ITEM tci;
        tci.mask = TCIF_TEXT;
        TCHAR szTab[256] = {0};
        tci.pszText    = szTab;
        tci.cchTextMax = 255;
        int nTabs = TabCtrl_GetItemCount(hwnd);
        for (int t = 0; t < nTabs; t++)
        {
            szTab[0] = 0;
            tci.pszText = szTab;
            if (!TabCtrl_GetItem(hwnd, t, &tci)) continue;
            CString sTab(szTab);
            if      (sTab == _T("명령"))      sTab = _T("Commands");
            else if (sTab == _T("도구 모음"))  sTab = _T("Toolbars");
            else if (sTab == _T("키보드"))     sTab = _T("Keyboard");
            else if (sTab == _T("메뉴"))       sTab = _T("Menu");
            else if (sTab == _T("옵션"))       sTab = _T("Options");
            else continue;
            tci.pszText = (LPTSTR)(LPCTSTR)sTab;
            TabCtrl_SetItem(hwnd, t, &tci);
        }
        return TRUE;
    }

    if (_stricmp(szClass, "ComboBox") == 0)
    {
        int nSel = (int)::SendMessage(hwnd, CB_GETCURSEL, 0, 0);
        int nCount = (int)::SendMessage(hwnd, CB_GETCOUNT, 0, 0);
        for (int i = 0; i < nCount; i++)
        {
            TCHAR szItem[256] = {0};
            ::SendMessage(hwnd, CB_GETLBTEXT, i, (LPARAM)szItem);
            CString sItem(szItem);
            CString sNew;
            if      (sItem == _T("기본값"))  sNew = _T("Default");
            else if (sItem == _T("없음"))    sNew = _T("None");
            else if (sItem == _T("펼침"))    sNew = _T("Unfold");
            if (!sNew.IsEmpty())
            {
                LRESULT lData = ::SendMessage(hwnd, CB_GETITEMDATA, i, 0);
                ::SendMessage(hwnd, CB_DELETESTRING, i, 0);
                int nNew = (int)::SendMessage(hwnd, CB_INSERTSTRING, i, (LPARAM)(LPCTSTR)sNew);
                if (nNew != CB_ERR)
                {
                    ::SendMessage(hwnd, CB_SETITEMDATA, nNew, lData);
                    if (nSel == i)
                        ::SendMessage(hwnd, CB_SETCURSEL, nNew, 0);
                }
            }
        }
        return TRUE;
    }

    if (_stricmp(szClass, "ListBox") == 0)
    {
        int nSel = (int)::SendMessage(hwnd, LB_GETCURSEL, 0, 0);
        int nCount = (int)::SendMessage(hwnd, LB_GETCOUNT, 0, 0);
        for (int i = 0; i < nCount; i++)
        {
            TCHAR szItem[256] = {0};
            ::SendMessage(hwnd, LB_GETTEXT, i, (LPARAM)szItem);
            CString sItem(szItem);
            CString sNew;
            if      (sItem == _T("새 메뉴"))   sNew = _T("New Menu");
            else if (sItem == _T("모든 명령"))  sNew = _T("All Commands");
            if (!sNew.IsEmpty())
            {
                LRESULT lData = ::SendMessage(hwnd, LB_GETITEMDATA, i, 0);
                ::SendMessage(hwnd, LB_DELETESTRING, i, 0);
                int nNew = (int)::SendMessage(hwnd, LB_INSERTSTRING, i, (LPARAM)(LPCTSTR)sNew);
                if (nNew != LB_ERR)
                {
                    ::SendMessage(hwnd, LB_SETITEMDATA, nNew, lData);
                    if (nSel == i)
                        ::SendMessage(hwnd, LB_SETCURSEL, nNew, 0);
                }
            }
        }
        return TRUE;
    }

    TCHAR sz[512] = {0};
    ::GetWindowText(hwnd, sz, 511);
    CString s(sz);
    if (s.IsEmpty()) return TRUE;

    // --- Static labels with colon ---
    if (s.Find(_T(':')) >= 0)
    {
        if      (s.Find(_T("범주")) >= 0)
            ::SetWindowText(hwnd, _T("Category:"));
        else if (s.Find(_T("도구 모음")) >= 0)
            ::SetWindowText(hwnd, _T("Toolbars(&T):"));
        else if (s.Find(_T("명령")) >= 0)
            ::SetWindowText(hwnd, _T("Commands:"));
        else if (s.Find(_T("현재 키")) >= 0)
            ::SetWindowText(hwnd, _T("Current keys(&U):"));
        else if (s.Find(_T("새 바로 가기")) >= 0)
            ::SetWindowText(hwnd, _T("New shortcut key(&N):"));
        else if (s.Find(_T("현재 할당")) >= 0)
            ::SetWindowText(hwnd, _T("Currently assigned to:"));
        else if (s.Find(_T("응용 프로그램")) >= 0)
            ::SetWindowText(hwnd, _T("Application Frame Menus(&M):"));
        else if (s.Find(_T("메뉴 애니메이션")) >= 0)
            ::SetWindowText(hwnd, _T("Menu animations(&U):"));
        else if (s.Find(_T("상황에 맞는 메뉴 선택")) >= 0)
            ::SetWindowText(hwnd, _T("Select context menu(&C):"));
        else if (s.Find(_T("상황에 맞는 메뉴")) >= 0)
            ::SetWindowText(hwnd, _T("Context Menus:"));
        else if (s.Find(_T("메뉴 표시 대상")) >= 0)
            ::SetWindowText(hwnd, _T("Show menus for(&S):"));
        else if (s.Find(_T("액셀러레이터 설정 대상")) >= 0)
            ::SetWindowText(hwnd, _T("Save in(&F):"));
    }

    // --- Buttons and checkboxes (no colon) ---
    if      (s == _T("닫기"))
        ::SetWindowText(hwnd, _T("Close"));
    // Toolbars tab
    else if (s.Find(_T("모두 다시 설정")) >= 0)
        ::SetWindowText(hwnd, _T("Reset All(&A)"));
    else if (s.Find(_T("다시 설정")) >= 0)
        ::SetWindowText(hwnd, _T("Reset(&R)"));
    else if (s.Find(_T("새로 만들기")) >= 0)
        ::SetWindowText(hwnd, _T("New...(&N)"));
    else if (s.Find(_T("이름 바꾸기")) >= 0)
        ::SetWindowText(hwnd, _T("Rename...(&M)"));
    else if (s.Find(_T("삭제")) >= 0 && s.Find(_T(":")) < 0)
        ::SetWindowText(hwnd, _T("Delete(&D)"));
    else if (s.Find(_T("텍스트 레이블")) >= 0)
        ::SetWindowText(hwnd, _T("Show text labels(&S)"));
    // Keyboard tab
    else if (s.Find(_T("모두 초기화")) >= 0)
        ::SetWindowText(hwnd, _T("Reset All..."));
    else if (s.Find(_T("지정")) >= 0 && s.GetLength() < 15)
        ::SetWindowText(hwnd, _T("Assign(&A)"));
    else if (s.Find(_T("제거")) >= 0 && s.GetLength() < 15)
        ::SetWindowText(hwnd, _T("Remove(&R)"));
    else if (s.Find(_T("설명")) >= 0 && s.GetLength() < 15)
        ::SetWindowText(hwnd, _T("Description"));
    else if (s.Find(_T("할당")) >= 0 && s.GetLength() < 15)
        ::SetWindowText(hwnd, _T("Assign(&A)"));
    else if (s == _T("기본값"))
        ::SetWindowText(hwnd, _T("Default"));
    // Menu tab
    else if (s.Find(_T("항상 전체 메뉴")) >= 0)
        ::SetWindowText(hwnd, _T("Always show full menus(&S)"));
    else if (s.Find(_T("없음")) >= 0 && s.GetLength() < 10)
        ::SetWindowText(hwnd, _T("None"));
    else if (s.Find(_T("펼침")) >= 0 && s.GetLength() < 10)
        ::SetWindowText(hwnd, _T("Unfold"));
    else if (s.Find(_T("메뉴 그림자")) >= 0)
        ::SetWindowText(hwnd, _T("Menu shadows(&H)"));
    // Options tab
    else if (s == _T("도구 모음"))
        ::SetWindowText(hwnd, _T("Toolbars"));
    else if (s.Find(_T("큰 아이콘")) >= 0)
        ::SetWindowText(hwnd, _T("Large icons(&L)"));
    else if (s.Find(_T("스크린 팁에 바로 가기")) >= 0)
        ::SetWindowText(hwnd, _T("Show shortcut keys in ScreenTips(&H)"));
    else if (s.Find(_T("스크린 팁")) >= 0)
        ::SetWindowText(hwnd, _T("Show ScreenTips on toolbars(&T)"));
    else if (s.Find(_T("화면 설명에 바로 가기")) >= 0)
        ::SetWindowText(hwnd, _T("Show shortcut keys in ScreenTips(&H)"));
    else if (s.Find(_T("화면 설명")) >= 0)
        ::SetWindowText(hwnd, _T("Show ScreenTips on toolbars(&T)"));
    else if (s.Find(_T("최근에 사용한")) >= 0)
        ::SetWindowText(hwnd, _T("Show recently used commands first(&F)"));
    else if (s.Find(_T("개인 설정")) >= 0)
        ::SetWindowText(hwnd, _T("Personalize Menus and Toolbars"));
    else if (s.Find(_T("초기화")) >= 0 && s.Find(_T("메뉴")) >= 0)
        ::SetWindowText(hwnd, _T("Reset my usage data(&R)..."));

    return TRUE;
}


// Re-apply English labels after each tab page activates (lazy creation).
static LRESULT CALLBACK CustomizeDlgSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                                  UINT_PTR, DWORD_PTR)
{
    if (msg == WM_NOTIFY)
    {
        const NMHDR* pNM = reinterpret_cast<const NMHDR*>(lp);
        if (pNM->code == TCN_SELCHANGE)
            ::PostMessage(hwnd, WM_APP + 110, 0, 0);
    }
    else if (msg == WM_APP + 110)
    {
        ::EnumChildWindows(hwnd, EnglishifyCustomizeDlgEnum, 0);
        return 0;
    }
    else if (msg == WM_NCDESTROY)
        ::RemoveWindowSubclass(hwnd, CustomizeDlgSubclassProc, 0);
    return ::DefSubclassProc(hwnd, msg, wp, lp);
}
class CMyCustomizeDlg : public CMFCToolBarsCustomizeDialog
{
public:
    CMyCustomizeDlg(CFrameWnd* pWndParentFrame, BOOL bAutoSetFromMenus)
        : CMFCToolBarsCustomizeDialog(pWndParentFrame, bAutoSetFromMenus) {}
    virtual BOOL OnInitDialog();
};

BOOL CMyCustomizeDlg::OnInitDialog()
{
    BOOL bResult = CMFCToolBarsCustomizeDialog::OnInitDialog();
    CLangManager* pLM = CLangManager::GetInstance();
    if (pLM && pLM->GetLanguage() != LANG_KOREAN)
    {
        SetWindowText(_T("Customize"));
        ::EnumChildWindows(GetSafeHwnd(), EnglishifyCustomizeDlgEnum, 0);
        ::SetWindowSubclass(GetSafeHwnd(), CustomizeDlgSubclassProc, 0, 0);
    }
    CWnd* pParent = GetParent();
    if (pParent)
    {
        CRect rcParent, rcDlg;
        pParent->GetWindowRect(&rcParent);
        GetWindowRect(&rcDlg);
        int x = rcParent.left + (rcParent.Width() - rcDlg.Width()) / 2;
        int y = rcParent.top + (rcParent.Height() - rcDlg.Height()) / 2;
        SetWindowPos(NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return bResult;
}

void CMainFrame::OnViewCustomize()
{
	CMyCustomizeDlg* pDlgCust = new CMyCustomizeDlg(this, TRUE);
	pDlgCust->EnableUserDefinedToolbars();

	// Expose flyout sub-toolbar commands so their icons are customizable too
	// (they live only in hidden flyouts, so the menu scan alone misses them).
	m_wndMainDraw.AddFlyoutCommandsToCustomize(pDlgCust, _T("Draw (flyout)"));
	m_wndWireMain.AddFlyoutCommandsToCustomize(pDlgCust, _T("Wire (flyout)"));
	m_wndEditMain.AddFlyoutCommandsToCustomize(pDlgCust, _T("Edit (flyout)"));
	pDlgCust->Create();
}



LRESULT CMainFrame::OnToolbarCreateNew(WPARAM wp,LPARAM lp)
{
	LRESULT lres = CMDIFrameWndEx::OnToolbarCreateNew(wp,lp);
	if (lres == 0)
	{
		return 0;
	}

	CMFCToolBar* pUserToolbar = (CMFCToolBar*)lres;
	ASSERT_VALID(pUserToolbar);

	BOOL bNameValid;
	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);

	pUserToolbar->EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
	return lres;
}


LRESULT CMainFrame::OnToolbarReset(WPARAM wp, LPARAM)
{
	UINT uiToolBarId = (UINT) wp;
	int nWidth;

	switch (uiToolBarId)
	{
		case IDR_LAYERLINETYPE:
		{
			int bNameValid;
			CString stName;
			nWidth = 130;
/////////   line type
			CMyComboLineButton comboButton(ID_DUMMY_LINETYPE, GetCmdMgr()->GetCmdImage(ID_DUMMY_LINETYPE, FALSE),
				CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_AUTOHSCROLL | CBS_HASSTRINGS,
				nWidth);

			comboButton.SetDropDownHeight(10);

			bNameValid = stName.LoadString(IDS_LTYPE_BYLAYER);
			ASSERT(bNameValid);
			comboButton.AddItem(stName, 0);

			bNameValid = stName.LoadString(IDS_LTYPE_CONTINOUS);
			ASSERT(bNameValid);
			comboButton.AddItem(stName, 1);

			bNameValid = stName.LoadString(IDS_LTYPE_CENTER);
			ASSERT(bNameValid);
			comboButton.AddItem(stName, 2);

			bNameValid = stName.LoadString(IDS_LTYPE_HIDDEN);
			ASSERT(bNameValid);
			comboButton.AddItem(stName, 3);

			bNameValid = stName.LoadString(IDS_LTYPE_DASH);
			ASSERT(bNameValid);
			comboButton.AddItem(stName, 4);

			comboButton.SelectItem(0);
			m_wndLayerBar.ReplaceButton(ID_DUMMY_LINETYPE, comboButton);	

/////////   line width
			nWidth = 110;
			CMyComboLineWidthButton 	combowidthButton(ID_DUMMY_LINEWIDTH, GetCmdMgr()->GetCmdImage(ID_DUMMY_LINEWIDTH, FALSE),
				CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_AUTOHSCROLL | CBS_HASSTRINGS,
				nWidth);

			combowidthButton.SetDropDownHeight(50);
			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_0);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 0);

			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_1);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 1);

			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_2);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 2);

			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_3);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 3);

			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_4);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 4);

			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_5);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 5);

			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_6);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 6);

			bNameValid = stName.LoadString(IDS_LTYPEWIDTH_7);
			ASSERT(bNameValid);
			combowidthButton.AddItem(stName, 7);

			combowidthButton.SelectItem(0);

			m_wndLayerBar.ReplaceButton(ID_DUMMY_LINEWIDTH, combowidthButton);		


/////////   color
		nWidth = 120;
	CMyComboLayerButton comboLayerButton(ID_DUMMY_LAYER, GetCmdMgr()->GetCmdImage(ID_DUMMY_LAYER, FALSE),
				CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_AUTOHSCROLL | CBS_HASSTRINGS,
				nWidth);
			comboLayerButton.AddItem(_T("stName1"), 0);
			comboLayerButton.AddItem(_T("stName2"), 0);
			comboLayerButton.AddItem(_T("stName3"), 0);
			comboLayerButton.SelectItem(0);
	m_wndLayerBar.ReplaceButton(ID_DUMMY_LAYER, comboLayerButton);		
/////////   color
/*
			nWidth = 90;
			CMyComboColorButton 	combocolorButton(ID_DUMMY_COLOR, GetCmdMgr()->GetCmdImage(ID_DUMMY_COLOR, FALSE), 
				CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_AUTOHSCROLL | CBS_HASSTRINGS,
				nWidth);

			combocolorButton.SetDropDownHeight(50);
			bNameValid = stName.LoadString(IDS_LTYPECOLOR_0);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 0);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_1);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 1);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_2);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 2);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_3);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 3);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_4);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 4);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_5);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 5);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_6);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 6);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_7);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 7);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_8);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 8);

			bNameValid = stName.LoadString(IDS_LTYPECOLOR_9);
			ASSERT(bNameValid);
			combocolorButton.AddItem(stName, 9);

			combocolorButton.SelectItem(2);
			m_wndLayerBar.ReplaceButton(ID_DUMMY_COLOR, combocolorButton);		
*/
		}break;

		// After MFC resets these bars to their resource default, re-install the
		// flyout drop-down buttons synchronously here - same pattern the app
		// already uses for the layer combo (case IDR_LAYERLINETYPE above).
		case IDR_DRAW_256:      // shared with m_wndToolBarDraw; only the compact bar has flyouts
			m_wndMainDraw.ReapplyFlyouts();
			break;
		case IDR_WIRE_MAIN:
			m_wndWireMain.ReapplyFlyouts();
			break;
		case IDR_EDIT_MAIN:
			m_wndEditMain.ReapplyFlyouts();
			break;
	}
	return 0;
}


void CMainFrame::OnApplicationLook(UINT id)
{
	CWaitCursor wait;

	theApp.m_nAppLook = id;

	switch (theApp.m_nAppLook)
	{
	case ID_VIEW_APPLOOK_WIN_2000:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
		break;

	case ID_VIEW_APPLOOK_OFF_XP:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOfficeXP));
		break;

	case ID_VIEW_APPLOOK_WIN_XP:
		CMFCVisualManagerWindows::m_b3DTabsXPTheme = TRUE;
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
		break;

	case ID_VIEW_APPLOOK_OFF_2003:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2003));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2005:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2005));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2008:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2008));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_WINDOWS_7:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows7));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	default:
		switch (theApp.m_nAppLook)
		{
		case ID_VIEW_APPLOOK_OFF_2007_BLUE:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_LunaBlue);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_BLACK:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_ObsidianBlack);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_SILVER:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Silver);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_AQUA:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Aqua);
			break;
		}

		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2007));
		CDockingManager::SetDockingMode(DT_SMART);
	}

	RedrawWindow(NULL, NULL, RDW_ALLCHILDREN | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME | RDW_ERASE);

	theApp.WriteInt(_T("ApplicationLook"), theApp.m_nAppLook);
}

void CMainFrame::OnUpdateItemMaskTools(CCmdUI* pCmdUI)
{
	if(m_bItemMaskTools)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	pCmdUI->Enable(TRUE);
	// 기존 체크 상태 처리 등
}
void CMainFrame::OnUpdateApplicationLook(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(theApp.m_nAppLook == pCmdUI->m_nID);
}

BOOL CMainFrame::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext) 
{
	// Perform default class operation.

	if (!CMDIFrameWndEx::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext))
	{
		return FALSE;
	}


	// Enable all bars to allow resize on any side.
	BOOL bNameValid;
	CString strCustomize;
	bNameValid = strCustomize.LoadString(IDS_TOOLBAR_CUSTOMIZE);
	ASSERT(bNameValid);

	for (int i = 0; i < iMaxUserToolbars; i ++)
	{
		CMFCToolBar* pUserToolbar = GetUserToolBarByIndex(i);
		if (pUserToolbar != NULL)
		{
			pUserToolbar->EnableCustomizeButton(TRUE, ID_VIEW_CUSTOMIZE, strCustomize);
		}
	}

	m_wndMenuBar.RestoreOriginalstate();
	m_wndToolBar.RestoreOriginalstate();
	m_wndLayerBar.RestoreOriginalstate();

//	m_wndMainDraw.ReapplyFlyouts();
//	m_wndWireMain.ReapplyFlyouts();
	return TRUE;
}

void CMainFrame::OnCbnSelchangeMyCombo_LineWidth()
{
	CMyComboLineWidthButton*	pMyComboLineWidthButton = NULL;
	int					nCurSel = CB_ERR;

	pMyComboLineWidthButton = (CMyComboLineWidthButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LINEWIDTH);
	if (pMyComboLineWidthButton == NULL)
		return;

	nCurSel = pMyComboLineWidthButton->GetCurSel();
	if (nCurSel < 0)
		return;

	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
	CMainFrame *pMainFrm = (CMainFrame*)pApp->m_pMainWnd; //MainFrame pointer
	CChildFrame *pChildFrm = (CChildFrame*)pMainFrm->MDIGetActive();  //Active ChildFrame pointer
  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::SET_LINE_WIDTH, (LPARAM)nCurSel);
	pChildFrm->GetActiveView()->SetFocus();
}
void CMainFrame::OnCbnSelchangeMyCombo_Layer()
{
	CMyComboLayerButton*	pMyComboLayerButton = NULL;
	int					nCurSel = CB_ERR;

	pMyComboLayerButton = (CMyComboLayerButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LAYER);
	if (pMyComboLayerButton == NULL)
		return;

	nCurSel = pMyComboLayerButton->GetCurSel();
	if (nCurSel < 0)
		return;

	nCurSel++;
	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
	CMainFrame *pMainFrm = (CMainFrame*)pApp->m_pMainWnd; //MainFrame pointer
	CChildFrame *pChildFrm = (CChildFrame*)pMainFrm->MDIGetActive();  //Active ChildFrame pointer
  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::SET_LAYER_NO, (LPARAM)nCurSel);
	pChildFrm->GetActiveView()->SetFocus();
}

void CMainFrame::OnCbnSelchangeMyCombo_LineType()
{
	// TODO: Add your notification handler code here.
	CMyComboLineButton*	pMyComboLineButton = NULL;
	int					nCurSel = CB_ERR;

	pMyComboLineButton = (CMyComboLineButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LINETYPE);
	if (pMyComboLineButton == NULL)
		return;

	nCurSel = pMyComboLineButton->GetCurSel();
	if (nCurSel < 0)
		return;

	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
	CMainFrame *pMainFrm = (CMainFrame*)pApp->m_pMainWnd; //MainFrame pointer
	CChildFrame *pChildFrm = (CChildFrame*)pMainFrm->MDIGetActive();  //Active ChildFrame pointer
  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::SET_LINE_TYPE, (LPARAM)nCurSel);
	pChildFrm->GetActiveView()->SetFocus();
}

LRESULT CMainFrame::OnMyDrawGroupCopy(WPARAM wParam, LPARAM lParam)
{
	int i = wParam;
	RemoveClipBoard();
	return 0;
}

LRESULT CMainFrame::OnMyActivateView(WPARAM wParam, LPARAM lParam)
{
 CMDIChildWnd* pActiveChild = (CMDIChildWnd*)lParam;
 CStringArray saContents;
 CWordArray waLayer;  // 0 linetype,1 = linewidth, 2 = layer 3 = color
 CString  strTitle = _T("");

 if (pActiveChild != NULL)
 {
//	 ::SetActiveWindow(pActiveChild->GetActiveView()->GetSafeHwnd());
  CMyComboLayerButton* pMyComboBoxButton = NULL;
  pActiveChild->GetWindowText(strTitle);
  // Document list - retrieve container child window
	SetInputWnd(pActiveChild->GetActiveView()->GetSafeHwnd());
  pActiveChild->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::SET_LAYERNAME, (LPARAM)&saContents);
  pMyComboBoxButton = (CMyComboLayerButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LAYER);
	if (pMyComboBoxButton != NULL)
	{
		waLayer.RemoveAll();
	  pActiveChild->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::GET_LAYER_NO, (LPARAM)&waLayer);

		CMyComboLineButton* pMyComboLineButton = NULL;
		pMyComboLineButton = (CMyComboLineButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LINETYPE);
		pMyComboLineButton->SelectItem(waLayer.GetAt(NO_COMBO_LINETYPE));

		CMyComboLineWidthButton* pMyComboWidthButton = NULL;
		pMyComboWidthButton = (CMyComboLineWidthButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LINEWIDTH);
		pMyComboWidthButton->SelectItem(waLayer.GetAt(NO_COMBO_LINEWIDTH));

		pMyComboBoxButton->RemoveAllItems();
		CString str,strText;
		for (int i = 0; i < saContents.GetCount(); i++)
		{
			strText = saContents.GetAt(i);
			str = strText;
//			str.Format(_T("%d) %s"),i+1,strText);
			if(str.GetLength() > 10)
				str = str.Left(10) + _T("...");
			pMyComboBoxButton->AddItem(str, 0);
		}

		pMyComboBoxButton->SelectItem((waLayer.GetAt(NO_COMBO_LAYER))-1);

		m_ColorBtn.SetColour(waLayer.GetAt(NO_COMBO_LINCOLOR));

		m_wndLayerBar.RedrawWindow();
	}
//#ifdef _DEBUG
//		pActivateView->GetWindowText(strTitle);
		::SendMessage(GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)strTitle.GetBuffer());
		strTitle.ReleaseBuffer();
//#endif
 }
	return 0;
}

LRESULT CMainFrame::OnMyViewHandle(WPARAM wParam, LPARAM lParam)
{
	CChildFrame*	pChild = (CChildFrame*)lParam;
	if (pChild != NULL)
	{
#ifdef _DEBUG
		CString		strTitle = _T("");
//		pActivateView->GetWindowText(strTitle
		::SendMessage(GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)strTitle.GetBuffer());
		strTitle.ReleaseBuffer();
#endif
	}

	return 0;
}

void CMainFrame::SetInputWnd(HWND hwnd)
{
	m_wndMyBarView.m_ctrlMyBar.m_input.SetViewWindow(hwnd);
}

void CMainFrame::OnClose()
{
	// TODO: Add your message handler code here and/or call default.
	if(g_isRButton_Enter() == FALSE)
	{
		if(m_wndToolBarSnap.IsVisible())
			m_wndToolBarSnap.ShowPane(FALSE, FALSE, FALSE);

		if(m_wndToolSelect.IsVisible())
			m_wndToolSelect.ShowPane(FALSE, FALSE, FALSE);
	}
	SaveBarState(_T("ToolBarState"));
	CMDIFrameWndEx::OnClose();
}


void CMainFrame::OnChangeLayerCombo(int no)
{
	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
	CMainFrame *pMainFrm = (CMainFrame*)pApp->m_pMainWnd; //MainFrame pointer
	CChildFrame *pChildFrm = (CChildFrame*)pMainFrm->MDIGetActive();  //Active ChildFrame pointer
  CMyComboLayerButton* pMyComboBoxButton = NULL;
  pMyComboBoxButton = (CMyComboLayerButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LAYER);
	pMyComboBoxButton->SelectItem(no-1);
	m_wndToolBar.RedrawWindow();
  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::SET_LAYER_NO, (LPARAM)no);
}
void CMainFrame::OnLayerSet()
{

	// TODO: Add your command handler code here.
	CStringArray saContents;
	CString str;
	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
	CMainFrame *pMainFrm = (CMainFrame*)pApp->m_pMainWnd; //MainFrame pointer
	CChildFrame *pChildFrm = (CChildFrame*)pMainFrm->MDIGetActive();  //Active ChildFrame pointer
	//// load layerdlg;
  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::CREATE_LAYER, (LPARAM)NULL);
	
  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::SET_LAYERNAME, (LPARAM)&saContents);
  CMyComboLayerButton* pMyComboBoxButton = NULL;
  pMyComboBoxButton = (CMyComboLayerButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LAYER);
	if (pMyComboBoxButton != NULL)
	{
		pMyComboBoxButton->RemoveAllItems();
		for (int i = 0; i < saContents.GetCount(); i++)
		{
			str = saContents.GetAt(i);
			if(str.GetLength() > 10)
				str = str.Left(10) + _T("...");
			pMyComboBoxButton->AddItem(str, 0);
		}
		CWordArray waLayer;
		waLayer.RemoveAll();
	  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::GET_LAYER_NO, (LPARAM)&waLayer);
		pMyComboBoxButton->SelectItem((waLayer.GetAt(NO_COMBO_LAYER))-1);

		m_wndToolBar.RedrawWindow();
	}
}

void CMainFrame::ResetLayer()
{

	// TODO: Add your command handler code here.
	CStringArray saContents;
	CString str;
	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
	CMainFrame *pMainFrm = (CMainFrame*)pApp->m_pMainWnd; //MainFrame pointer
	CChildFrame *pChildFrm = (CChildFrame*)pMainFrm->MDIGetActive();  //Active ChildFrame pointer
	//// load layerdlg;
//  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::CREATE_LAYER, (LPARAM)NULL);
	
  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::SET_LAYERNAME, (LPARAM)&saContents);
  CMyComboLayerButton* pMyComboBoxButton = NULL;
  pMyComboBoxButton = (CMyComboLayerButton*)CMFCToolBarComboBoxButton::GetByCmd(ID_DUMMY_LAYER);
	if (pMyComboBoxButton != NULL)
	{
		pMyComboBoxButton->RemoveAllItems();
		for (int i = 0; i < saContents.GetCount(); i++)
		{
			str = saContents.GetAt(i);
			if(str.GetLength() > 10)
				str = str.Left(10) + _T("...");
			pMyComboBoxButton->AddItem(str, 0);
		}
		CWordArray waLayer;
		waLayer.RemoveAll();
	  pChildFrm->GetActiveView()->SendMessage(AFX_WM_GET_COMBO_LAYER, (WPARAM)VIEW_MSG::GET_LAYER_NO, (LPARAM)&waLayer);
		pMyComboBoxButton->SelectItem((waLayer.GetAt(NO_COMBO_LAYER))-1);

		m_wndToolBar.RedrawWindow();
	}
}


void CMainFrame::OnFileSaveAll()
{
	// TODO: Add your command handler code here.
	CString strDocName;
//	CDocTemplate* pSelectedTemplate;
  CMyCAM2App* app = (CMyCAM2App*)AfxGetApp();

  POSITION pos = app->GetFirstDocTemplatePosition();
	while (pos != NULL)
  {
    CDocTemplate* pTemplate = app->GetNextDocTemplate(pos);
		POSITION posdoc;
		posdoc = pTemplate->GetFirstDocPosition();
		while(posdoc)
		{
			CDocument* pDoc = pTemplate->GetNextDoc(posdoc);
	    CString str;
			str = pDoc->GetTitle();
			pDoc->OnSaveDocument(str);
		}
	}
}

void CMainFrame::DockControlBarLeftOf(CToolBar* Bar,CToolBar* LeftOf)
{
     CRect rect;
     DWORD dw;
     UINT n;

     // get MFC to adjust the dimensions of all docked ToolBars
     // so that GetWindowRect will be accurate
     RecalcLayout();
     LeftOf->GetWindowRect(&rect);
     rect.OffsetRect(1,0);
     dw=LeftOf->GetBarStyle();
     n = 0;
     n = (dw&CBRS_ALIGN_TOP) ? AFX_IDW_DOCKBAR_TOP : n;
     n = (dw&CBRS_ALIGN_BOTTOM && n==0) ? AFX_IDW_DOCKBAR_BOTTOM : n;
     n = (dw&CBRS_ALIGN_LEFT && n==0) ? AFX_IDW_DOCKBAR_LEFT : n;
     n = (dw&CBRS_ALIGN_RIGHT && n==0) ? AFX_IDW_DOCKBAR_RIGHT : n;

     // When we take the default parameters on rect, DockControlBar will dock
     // each Toolbar on a seperate line.  By calculating a rectangle, we in effect
     // are simulating a Toolbar being dragged to that location and docked.
     DockControlBar(Bar,n,&rect);
}

BOOL CMainFrame::OnEraseMDIClientBackground(CDC* pDC)
{
	CBrush backBrush;
	backBrush.CreateSolidBrush(RGB( 128, 128, 128 ));

	//GetClientRect(rMDI);  // This does not get the area lost to the panes (toolbars and statusbar)
	CRect rMDI;
	m_wndClientArea.GetClientRect(rMDI);  // this gets the coreect area.
	pDC->FillRect(rMDI, &backBrush);

	if ( HBITMAP(m_bitmap) )
	{
		CDC memDC;

		memDC.CreateCompatibleDC( pDC );
		memDC.SelectObject( &m_bitmap );
		memDC.DrawState( CPoint(0,0), m_sizeImage, &m_bitmap, DST_BITMAP | DSS_NORMAL );

		// find a single scaling factor to keep image aspect ratio square,
		// but scaled to fit on screen.
		double dX = double(rMDI.Width()) / double(m_sizeImage.cx);
		double dY = double(rMDI.Height()) / double(m_sizeImage.cy);
		double dScale = min (dX, dY) * 0.95;  // Leave a border of 5%

		int lWidth = (int)(m_sizeImage.cx * dScale);
		int lHeight = (int)(m_sizeImage.cy * dScale);
		int iX = ( rMDI.Width() - lWidth ) / 2;
		int iY = ( rMDI.Height() - lHeight ) / 2;
		pDC->SetStretchBltMode( COLORONCOLOR );
		pDC->StretchBlt( iX, iY, lWidth, lHeight, &memDC, 
			0, 0, m_sizeImage.cx, m_sizeImage.cy, SRCCOPY );
	}

   // let CMFCVisualManager do its job
	CMFCVisualManager::GetInstance()->OnEraseMDIClientArea(pDC, rMDI);

   return TRUE; // no further default processing
}



/*
void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
//	CMDIFrameWndEx::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here and/or call default.
   if ( nType != SIZE_MINIMIZED )   // Force repainting if center mode is selected
	  Invalidate();
	CMDIFrameWndEx::OnSize(nType, cx, cy);
//	m_nToolBar.m_recentDockInfo;
}
*/

BOOL CMainFrame::SetBitMap(LPCTSTR lpszFileName)
{
	UINT uFlags = LR_LOADMAP3DCOLORS;

	HANDLE handle = ::LoadImage( AfxGetInstanceHandle(),
		lpszFileName, IMAGE_BITMAP, 0, 0, uFlags | LR_LOADFROMFILE );
	
	if ( !handle ) // There was some problem during loading the image
		return FALSE;
   
   m_bitmap.DeleteObject();
   m_bitmap.Attach( (HBITMAP)handle );
   if ( IsWindow( m_hWnd ) )
	   Invalidate();
   
   BITMAP bi;
   m_bitmap.GetBitmap( &bi );
   m_sizeImage.cx = bi.bmWidth;
   m_sizeImage.cy = bi.bmHeight;

   return TRUE;
}

BOOL CMainFrame::SetBitMap( UINT nBitmapID )
{
   m_bitmap.DeleteObject();

	if (m_bitmap.LoadBitmap( nBitmapID ) == FALSE )
		 return FALSE;

   BITMAP bi;
   m_bitmap.GetBitmap( &bi );
   m_sizeImage.cx = bi.bmWidth;
   m_sizeImage.cy = bi.bmHeight;

   if ( IsWindow( m_hWnd ) )
	  Invalidate();
   return TRUE;
}

BOOL CMainFrame::SetBitMap( CBitmap* bmIn )
{
	if (bmIn)
	{
		m_bitmap.DeleteObject();

		m_bitmap.Attach(bmIn);
		m_sizeImage.cx = bmIn->GetBitmapDimension().cx;
		m_sizeImage.cy = bmIn->GetBitmapDimension().cy;

		if ( IsWindow( m_hWnd ) )
		   Invalidate();

		return TRUE;
	}
	else
		return FALSE;
}


void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
//	CMDIFrameWndEx::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here and/or call default.
//	CMDIFrameWndEx::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here and/or call default.
   if ( nType != SIZE_MINIMIZED )   // Force repainting if center mode is selected
	  Invalidate();
	CMDIFrameWndEx::OnSize(nType, cx, cy);
//	m_nToolBar.m_recentDockInfo;

	// Note: safe call (check IsWindow/null inside function)
	ApplyLanguageToUI();
}

void CMainFrame::HideButton(CMFCToolBar* pToolBar, int nID, bool bHide)
{ 
    //NOTE: TB_HIDEBUTTON does not work anymore

    const int nIndex = pToolBar->CommandToIndex(nID);
 
    if (nIndex != -1)
    {
        CMFCToolBarButton* pButton = pToolBar->GetButton(nIndex);
        
        if (pButton)
        {
            pButton->SetVisible(!bHide);
 
            pToolBar->AdjustSizeImmediate();
        }
    }
}


HMENU CMainFrame::GetWindowMenuPopup(HMENU hMenuBar)
{
	// TODO: Add extra initialization here and/or call base class.
//	return NULL;
	return CMDIFrameWndEx::GetWindowMenuPopup(hMenuBar);
}

void CMainFrame::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent == 0 && m_pDoc != NULL && m_pDoc->m_pView != NULL
        && ::IsWindow(m_pDoc->m_hWndView))
    {
        // Autosave interval from Tools->Settings->Shape tab (minutes).
        // 0 = autosave disabled.
        double dMinutes = g_GetAutoSaveTime();
        if (dMinutes <= 0.0)
        {
            CMDIFrameWndEx::OnTimer(nIDEvent);
            return;
        }
        DWORD kAutosaveInterval = (DWORD)(dMinutes * 60.0 * 1000.0);
        DWORD dwNow = GetTickCount();
        if (dwNow - m_dwLastCrashSave >= kAutosaveInterval)
        {
            m_dwLastCrashSave = dwNow;
            CString strPath = GetCrashRecoveryPath();
            BOOL bMod = m_pDoc->IsModified();
            m_pDoc->m_bCrashSave = TRUE;
            m_pDoc->OnSaveDocument(strPath);
            m_pDoc->m_bCrashSave = FALSE;
            m_pDoc->SetModifiedFlag(bMod);
            WriteAutosaveLog(_T("[autosave] sync save done"));
        }
    }
    CMDIFrameWndEx::OnTimer(nIDEvent);
}
