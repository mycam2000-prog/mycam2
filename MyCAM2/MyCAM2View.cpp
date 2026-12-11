
// MyCAM2View.cpp : CMyCAM2View class implementation
//

#include "stdafx.h"
// SHARED_HANDLERScan be defined in an ATL project that implements preview, thumbnail, and search filter handlers, enabling document code sharing
// and allows sharing document code with that project.
#ifndef SHARED_HANDLERS
#include "MyCAM2.h"
#endif

#include "MyCAM2Doc.h"
#include "MyCAM2View.h"
#include "childFrm.h"
#include "ImageSelBar.h"

#include "resource.h"

#include "mainfrm.h"
#include "DllUpdater.h"
#include "RemoteSupportDlg.h"
static CRemoteSupportDlg* g_pRemoteDlg = NULL;
#include "lockcheckdlg.h"
#include "cmdalias.h"

#include "DwgConvert.h"
#include "DxfLoadThread.h"
#include "DwgProgressDlg.h"

#include "../mydraw/uni2ansi.h"
#include "../mydraw/GlobalSet_Draw.h"
#include "../mydraw/cad_io.h"
#include "../mydraw/printcolor.h"

#include "../emtio/SetEMTInit.h"
#include "../emtio/globalset.h"
#include "../emtio/serialdlg.h"


#include "initsetdlg.h"
#include "MyPrintSetDlg.h"

#include "../GridCtrl_src/GridCtrl.h"

#ifdef _WIRE_
#include "../mycl/global_wire.h"
#endif
#ifdef _LASER_
#include "../mytool/global_laser.h"
#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMyCAM2View
UINT AFX_WM_MY_FRAME_HANDLE = ::RegisterWindowMessage(_T("AFX_WM_MY_FRAME_HANDLE"));

IMPLEMENT_DYNCREATE(CMyCAM2View, CView)

BEGIN_MESSAGE_MAP(CMyCAM2View, CView)
	// standard printing commands.
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEMOVE() 
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONDOWN()
	ON_WM_MBUTTONDOWN()
	ON_WM_SETFOCUS()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_SIZE()
	ON_WM_SETCURSOR()
	ON_WM_RBUTTONDOWN()

	ON_CBN_SELCHANGE(ID_DUMMY_COLOR, OnSetColor)
	ON_MESSAGE(WM_USER + 210, &CMyCAM2View::OnDwgDone)
	ON_MESSAGE(WM_USER_DXF_GENLIST_DONE, &CMyCAM2View::OnDxfGenListDone)
	ON_MESSAGE(WM_USER_CTRL, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnUserCtrl)
	ON_MESSAGE(WM_USER_RULER, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnRuler)
	ON_MESSAGE(WM_USER_MSG_DOC, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnSendMessageBox)
	ON_MESSAGE(WM_USER_RUNCOMMAND, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnRunCommand)
	ON_MESSAGE(WM_USER_LOADTOOLBAR, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnLoadToolBar)
	ON_MESSAGE(WM_MYVIEW_AUTOSAVETIMER, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnAutosaveTimer)
	ON_MESSAGE(WM_ZOOM_WINDOW, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnSetZoomWindow)
	ON_REGISTERED_MESSAGE(AFX_WM_GET_COMBO_LAYER, &CMyCAM2View::OnGetLayerContents)

	ON_COMMAND_RANGE(ID_DRAW_POINT, ID_SUPER_GEAR, OnToolCreateEntities)
	ON_COMMAND_RANGE(ID_EDIT_DUPLICATE, ID_BLOCKINS, OnToolEdit)
	ON_COMMAND_RANGE(ID_EDIT_FILLET, ID_EDIT_JOIN, OnToolTrim)
	ON_COMMAND_RANGE(ID_DIM_LINER, ID_DIM_UPDATE, OnToolDim)

	ON_COMMAND_RANGE(ID_MODE_SNAP, ID_MODE_ORTHO, OnToolMode)
	ON_COMMAND_RANGE(ID_SNAP_END, ID_SNAP_NEAR, OnToolSnap)
	ON_COMMAND_RANGE(ID_MASK_LINE, ID_MASK_SPLINE, OnItemMask)
	ON_COMMAND_RANGE(ID_SEL_CLICK, ID_SEL_OVERLAP, OnToolSelect)
	ON_COMMAND_RANGE(ID_INI_SET, ID_HIDE_EMT, On_Ini_Hide)
	ON_COMMAND_RANGE(ID_MISC_ORG, ID_DNC, OnToolMisc)

	ON_COMMAND_RANGE(ID_W_LINK_START,ID_ELE_PROPERTY_CHANGE, OnToolWire)
	ON_COMMAND_RANGE(ID_CUT_TRACE,ID_W_INSERT_PART, OnToolTrace)
	ON_COMMAND_RANGE(ID_WIRE_CLEARALL,ID_DELETE_CL_ZOOM, OnToolWireEdit)
	ON_COMMAND_RANGE(ID_W_INS_TRY,ID_W_INS_RAPID, OnToolWireInsert)
	ON_COMMAND_RANGE(ID_W_MODI_REVERSE,ID_RESET_ST_POINT, OnToolWireModify)

//	ON_COMMAND_RANGE(ID_WATER_START,ID_WATER_CHANGE, OnToolLaser)
//	ON_COMMAND_RANGE(ID_WATER_RESQC,ID_PLANAR_FG_POLYGON, OnToolLaser_Misc)

	ON_COMMAND(ID_DUMMY_LINETYPE, &CMyCAM2View::OnDummyLinetype)
	ON_COMMAND(ID_DUMMY_LINEWIDTH, &CMyCAM2View::OnDummyLinewidth)
	ON_COMMAND(ID_DUMMY_COLOR, &CMyCAM2View::OnDummyColor)
	ON_COMMAND(ID_DUMMY_LAYER, &CMyCAM2View::OnDummyLayer)
	ON_COMMAND(ID_FILE_PRINT, &CMyCAM2View::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CMyCAM2View::OnFilePrintPreview)

	ON_COMMAND(ID_FILE_OPEN_DXF, &CMyCAM2View::OnFileOpen_DXF)
	ON_COMMAND(ID_EDIT_REDO, &CMyCAM2View::OnEditRedo)
	ON_COMMAND(ID_EDIT_UNDO, &CMyCAM2View::OnEditUndo)
	ON_COMMAND(ID_EDIT_COPY, &CMyCAM2View::OnEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CMyCAM2View::OnEditPaste)
	ON_COMMAND(ID_EXPLODE, &CMyCAM2View::OnExplode)
	ON_COMMAND(ID_REMOTE_ONLINE, &CMyCAM2View::OnRemoteSupport)
	ON_COMMAND(ID_DLL_UPDATE, &CMyCAM2View::OnDllUpdate)

	ON_UPDATE_COMMAND_UI(ID_INDICATOR_COORD, OnUpdateCoordViewer)
	ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, &CMyCAM2View::OnUpdateEditUndo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, &CMyCAM2View::OnUpdateEditRedo)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MODE_SNAP, ID_MODE_ORTHO, &CMyCAM2View::OnUpdateToolMode)
	ON_UPDATE_COMMAND_UI_RANGE(ID_SNAP_END, ID_SNAP_NEAR, &CMyCAM2View::OnUpdateToolSnap)
	ON_UPDATE_COMMAND_UI_RANGE(ID_DRAW_POINT, ID_EDIT_JOIN, &CMyCAM2View::OnUpdateToolCreateEntities)
	ON_UPDATE_COMMAND_UI_RANGE(ID_MASK_LINE, ID_MASK_SPLINE, &CMyCAM2View::OnUpdateToolItemMask)
	ON_UPDATE_COMMAND_UI_RANGE(ID_SEL_CLICK, ID_SEL_OVERLAP, &CMyCAM2View::OnUpdateToolSelect)
	ON_UPDATE_COMMAND_UI(ID_INDICATOR_SNAP, &CMyCAM2View::OnUpdateIndicatorSnap)
//	ON_COMMAND(ID_LAYER_SET, &CMyCAM2View::OnLayerSet)
ON_WM_MBUTTONUP()
//ON_COMMAND(ID_WORK_AREA, &CMyCAM2View::OnWorkArea)
//ON_COMMAND(ID_INI_SET, &CMyCAM2View::OnIniSet)
ON_COMMAND(ID_FILE_PRINT, &CMyCAM2View::OnFilePrint)
ON_WM_DESTROY()
ON_WM_LBUTTONUP()
ON_COMMAND(ID_VIEW_ISO, &CMyCAM2View::OnViewIso)
ON_COMMAND(ID_VIEW_TOP, &CMyCAM2View::OnViewTop)
ON_COMMAND(ID_VIEW_FRONT, &CMyCAM2View::OnViewFront)
ON_COMMAND(ID_VIEW_LEFT, &CMyCAM2View::OnViewLeft)
ON_COMMAND(ID_VIEW_RIGHT, &CMyCAM2View::OnViewRight)
ON_COMMAND(ID_VIEW_BOTTOM, &CMyCAM2View::OnViewBottom)

ON_MESSAGE_VOID(WM_IDLEUPDATECMDUI, OnIdleUpdateCmdUI)

ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()

// CMyCAM2View construction/destruction
//extern "C" __declspec(dllimport) HWND g_hwndParentView;
bool bGfxUserAbort;
BOOL CALLBACK EXPORT _GfxAbortProc( HDC, int )
{
	MSG msg;
	while (!bGfxUserAbort && ::PeekMessage(&msg, NULL, NULL, NULL, PM_NOREMOVE))
	{
		if (!AfxGetThread()->PumpMessage()) return FALSE;
	}
	return !bGfxUserAbort;
}

BOOL CALLBACK AutosaveTimerChildProc( HWND hwnd,  LPARAM lParam)
{
    if(DYNAMIC_DOWNCAST(CMyCAM2View,CWnd::FromHandle(hwnd)) != NULL)
    {
        ::PostMessage(hwnd,WM_MYVIEW_AUTOSAVETIMER,0,0);
    }
    return(TRUE);
}

CMyCAM2View::CMyCAM2View()
{
	// TODO: add construction code here.
	m_bIsMyPrinting = FALSE;
//	m_pPrintDC = NULL;
	memset(&m_view,0,sizeof(VIEW));
	m_pDevmodeWork = NULL;
	m_noCreateno = 0;
	m_view.layer = 1;
	m_mButton = FALSE;
	LoadDirectCommand();
}

CMyCAM2View::~CMyCAM2View()
{
//	if(m_pDevmodeWork)
	//	::free(m_pDevmodeWork);
}

void CMyCAM2View::OnDestroy()
{
	CView::OnDestroy();

	// TODO: Add your message handler code here.
	m_view.snap = 0;
	m_noCreateno = 0;
	RemovePrinterDevice();
	delete m_glView;

	CWinApp *pApp = AfxGetApp();
	CString * str = g_Get_Height_Land();
	pApp->WriteProfileString(_T("INITIAL"), _T("STR_LAND_HT"),*str);

}

void CMyCAM2View::ReplaceCommand(CGridCtrl* pGridCtrl)
{
	int size = m_mapCommand.size();
	m_mapCommand.clear();
	size = m_mapCommand.size();
	int rowcnt = pGridCtrl->GetRowCount();
	CString str;
	int idx=0;
	for(int i =0; i < rowcnt; i++)
	{
		str = pGridCtrl->GetItemText(i,1);
		str.MakeUpper();
		if(str.IsEmpty() != TRUE)
		{
			if(str.Find('*') >= 0)
			{
				if(str.Find(_T("ENTITIES")) > 0)
					idx = ID_DRAW_POINT;
				else if(str.Find(_T("DIMENSION")) > 0)
					idx = ID_DIM_LINER;
				else if(str.Find(_T("EDIT")) > 0)
					idx = ID_EDIT_FILLET;
				else if(str.Find(_T("COPY/ARRAY")) > 0)
					idx = ID_EDIT_DUPLICATE;
				else if(str.Find(_T("MISC")) > 0)
					idx = ID_MISC_ORG;
				else if(str.Find(_T("CLCUT")) > 0)
					idx = ID_W_LINK_START;
				else if(str.Find(_T("CLMODIFY")) > 0)
					idx = ID_WIRE_CLEARALL;
				else if(str.Find(_T("ETC")) > 0)
					idx = ID_INI_SET;
			}
			else
			{
				m_mapCommand[str]=idx;
				idx++;
			}
		}
		else
			idx++;
	}
}

void CMyCAM2View::InitDefaultCommandMap()
{
		m_mapCommand[_T("P")]=ID_DRAW_POINT;
		m_mapCommand[_T("PI")]=ID_DRAW_POINT_INC;
		m_mapCommand[_T("PM")]=ID_DRAW_POINT_MID;
		m_mapCommand[_T("PN")]=ID_DRAW_POINT_PER;
		m_mapCommand[_T("PC")]=ID_DRAW_POINT_CEN;
		m_mapCommand[_T("L")]=ID_DRAW_LINE;
		m_mapCommand[_T("LH")]=ID_DRAW_LINE_HORI;
		m_mapCommand[_T("LV")]=ID_DRAW_LINE_VERT;
		m_mapCommand[_T("LA")]=ID_DRAW_LINE_ANGLE;
		m_mapCommand[_T("LP")]=ID_DRAW_LINE_PERPEN;
		m_mapCommand[_T("LM")]=ID_DRAW_LINE_MIDDLE;
		m_mapCommand[_T("LR")]=ID_DRAW_LINE_ROTATE;
		m_mapCommand[_T("LE")]=ID_DRAW_LINE_EXT;
		m_mapCommand[_T("LT")]=ID_DRAW_LINE_ANGLE_TAN;
		m_mapCommand[_T("LTT")]=ID_DRAW_LINE_TAN2TAN;
		m_mapCommand[_T("LN")]=ID_DRAW_LINE_ANGLE_TAN_ST;
		m_mapCommand[_T("LNF")]=ID_DRAW_LINE_PERPEN_FULL;

		m_mapCommand[_T("C")]=ID_DRAW_CIR_CEN;
		m_mapCommand[_T("C3")]=ID_DRAW_CIR_3P;
		m_mapCommand[_T("C3T")]=ID_DRAW_CIR_3TAN;
		m_mapCommand[_T("C1T")]=ID_DRAW_1P_TAN;
		m_mapCommand[_T("CO")]=ID_DRAW_TAN_ON;

		m_mapCommand[_T("AC")]=ID_DRAW_ARC_CEN;
		m_mapCommand[_T("A")]=ID_DRAW_ARC_3P;
		m_mapCommand[_T("AP")]=ID_DRAW_ARC_2PR;
		m_mapCommand[_T("AT")]=ID_DRAW_ARC_PR_TAN;
		m_mapCommand[_T("AE")]=ID_EDIT_QUADRANT;
		m_mapCommand[_T("ATT")]=ID_DRAW_ARC_2PR_TAN;

		m_mapCommand[_T("RC")]=ID_DRAW_RECT;
		m_mapCommand[_T("RP")]=ID_DRAW_RECT2;
		m_mapCommand[_T("TX")]=ID_DRAW_TEXT; // Text
		m_mapCommand[_T("ES")]=ID_DRAW_ELLIPSE;
		m_mapCommand[_T("GE")]=ID_SUPER_GEAR;

	// OnToolEdit
		m_mapCommand[_T("F")]=ID_EDIT_FILLET;
		m_mapCommand[_T("FA")]=ID_EDIT_FIL_ADJUST;
		m_mapCommand[_T("FO")]=ID_EDIT_ROUND;
		m_mapCommand[_T("T")]=ID_TRIM_BOTH;
		m_mapCommand[_T("O")]=ID_EDIT_OFFSET;
		m_mapCommand[_T("OI")]=ID_OFFSET_POLY;
		m_mapCommand[_T("OR")]=ID_OFFSET_POLY_REMOVE;
		m_mapCommand[_T("T1")]=ID_TRIM_ONE;
		m_mapCommand[_T("T2")]=ID_TRIM_TWO;
		m_mapCommand[_T("TI")]=ID_TRIM_OUT;
		m_mapCommand[_T("TO")]=ID_TRIM_IN;
		m_mapCommand[_T("BK")]=ID_EDIT_BREAK;
		m_mapCommand[_T("BI")]=ID_EDIT_BREAK_2;
		m_mapCommand[_T("CF")]=ID_EDIT_CHAMFER;
		
		m_mapCommand[_T("EX")]=ID_EDIT_EXTEND;
		m_mapCommand[_T("ET")]=ID_EDIT_EXTEND2;
		m_mapCommand[_T("CP")]=ID_EDIT_DUPLICATE;
		m_mapCommand[_T("MR")]=ID_EDIT_MIRROR;
		m_mapCommand[_T("RT")]=ID_EDIT_ROTATE;
		m_mapCommand[_T("M")]=ID_EDIT_MOVE;
		m_mapCommand[_T("DI")]=ID_DIVIDE_N;
	// OnToolMisc
		m_mapCommand[_T("OG")]=ID_MISC_ORG;
		m_mapCommand[_T("I")]=ID_MISC_INFO;
		m_mapCommand[_T("E")]=ID_MISC_DEL;
		m_mapCommand[_T("LG")]=ID_LENGTH;
		m_mapCommand[_T("ME")]=ID_DIVIDE;
		m_mapCommand[_T("CC")]=ID_CHANGE_COLOR;
		m_mapCommand[_T("XC")]=ID_CHANGE_ELE_PRO;

	//Wire
		m_mapCommand[_T("WS")]=ID_W_LINK_START;
		m_mapCommand[_T("WQ")]=ID_W_LINK_START_UCS;
		m_mapCommand[_T("W")]=ID_CUT_CLOSE;
		m_mapCommand[_T("WC")]=ID_CUT_CLOSE_COPY;
		m_mapCommand[_T("WW")]=ID_CUT_CLOSE_COLOR;
		m_mapCommand[_T("WO")]=ID_CUT_OPEN_PER;
		m_mapCommand[_T("NL")]=ID_WIRE_OPEN;
		m_mapCommand[_T("W4")]=ID_CUT_4AXIS;
		m_mapCommand[_T("WP")]=ID_W_MODI_PROPERTY;
		m_mapCommand[_T("CS")]=ID_COLOR_SET;
		m_mapCommand[_T("SU")]=ID_SUPER_NC;
		m_mapCommand[_T("PP")]=ID_WIRE_SAVE;
		m_mapCommand[_T("4C")]=ID_CUT_4AXIS_C;
		m_mapCommand[_T("4O")]=ID_CUT_4AXIS_O;
		m_mapCommand[_T("CW")]=ID_W_AUTOZOOM;
		m_mapCommand[_T("4B")]=ID_W_INSERT_BLOCK_4AXIS;

	//WireEdit
		m_mapCommand[_T("WA")]=ID_WIRE_CLEARALL;
		m_mapCommand[_T("WE")]=ID_DELETE_CL;
		m_mapCommand[_T("WZ")]=ID_DELETE_CL_ZOOM;
		m_mapCommand[_T("OO")]=ID_OFFSET_ON_OFF;
		m_mapCommand[_T("SN")]=ID_SHOWNO_CLELEMENT;
		m_mapCommand[_T("4D")]=ID_DEL_CL_ORIGIN;
}

// ?§Ìñâ ?åÏùº(MyCAM2.exe)???àÎäî ?¥Îçî Í≤ΩÎ°ú (?ùÏóê '\' ?ÜÏùå)
static CString GetAppPath()
{
    TCHAR szPath[MAX_PATH] = { 0 };
    ::GetModuleFileName(NULL, szPath, MAX_PATH);

    TCHAR* p = _tcsrchr(szPath, _T('\\'));
    if (p) *p = _T('\0');

    return CString(szPath);
}

#include <shlobj.h>   // SHGetFolderPath

// %APPDATA%\Worldtek\MyCAM2  (?ÜÏúºÎ©??ùÏÑ±)
static CString GetUserDataPath()
{
    TCHAR szPath[MAX_PATH] = { 0 };
    if (FAILED(::SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, 0, szPath)))
        return GetAppPath();                 // ?§Ìå® ???§Ìñâ ?¥ÎçîÎ°??ÄÏ≤?

    CString strPath(szPath);
    strPath += _T("\\Worldtek");
    ::CreateDirectory(strPath, NULL);        // ?¥Î? ?àÏúºÎ©?Î¨¥Ïãú??
    strPath += _T("\\MyCAM2");
    ::CreateDirectory(strPath, NULL);

    return strPath;
}

void CMyCAM2View::LoadDirectCommand()
{
    InitDefaultCommandMap();     // Í∏∞Ï°¥ m_mapCommand[_T("P")]=... ÏΩîÎìú
//    CString strPath = GetAppPath() + _T("\\hotkey.dat");
		CString strPath = GetUserDataPath() + _T("\\CmdAlias.txt");
//    if (!LoadCommandMap(strPath, m_mapCommand, FALSE))
//        SaveCommandMap(strPath, m_mapCommand);   // ?åÏùº???ÜÏúºÎ©?Í∏∞Î≥∏Í∞íÏúºÎ°??ùÏÑ±
		InitCommandMapFile(strPath, m_mapCommand);
}

#if 0
void CMyCAM2View::LoadDirectCommand()
{
//////// OnToolCreateEntities
	FILE * inifile;
	char linbuf[1024];
	char * buf;
	CString strPath,strFile,str;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath +_T("hotkey.dat");
	if((inifile = _tfopen( strFile, _T("rt") )) != NULL )
	{
		char * ptr;
		int idx=0;
		do
		{
			fgets(linbuf,1024,inifile);
			buf = strtok(linbuf,"\n");
			if(buf != NULL)
			{
				str =  buf;
				ptr =  strstr(buf, "*");
				if(ptr != NULL)
				{
					str.MakeUpper();
					if(str.Find(_T("ENTITIES")) > 0)
						idx = ID_DRAW_POINT;
					else if(str.Find(_T("DIMENSION")) > 0)
						idx = ID_DIM_LINER;
					else if(str.Find(_T("EDIT")) > 0)
						idx = ID_EDIT_FILLET;
					else if(str.Find(_T("COPY/ARRAY")) > 0)
						idx = ID_EDIT_DUPLICATE;
					else if(str.Find(_T("MISC")) > 0)
						idx = ID_MISC_ORG;
					else if(str.Find(_T("CLCUT")) > 0)
						idx = ID_W_LINK_START;
					else if(str.Find(_T("CLMODIFY")) > 0)
						idx = ID_WIRE_CLEARALL;
					else if(str.Find(_T("ETC")) > 0)
						idx = ID_INI_SET;
				}
				else
				{
					m_mapCommand[str]=idx;
					idx++;
				}
			}
			else
				idx++;
		}while (!feof(inifile));
		fclose(inifile);
	}
	else
	{
//Draw
		m_mapCommand[_T("P")]=ID_DRAW_POINT;
		m_mapCommand[_T("PI")]=ID_DRAW_POINT_INC;
		m_mapCommand[_T("PM")]=ID_DRAW_POINT_MID;
		m_mapCommand[_T("PN")]=ID_DRAW_POINT_PER;
		m_mapCommand[_T("PC")]=ID_DRAW_POINT_CEN;
		m_mapCommand[_T("L")]=ID_DRAW_LINE;
		m_mapCommand[_T("LH")]=ID_DRAW_LINE_HORI;
		m_mapCommand[_T("LV")]=ID_DRAW_LINE_VERT;
		m_mapCommand[_T("LA")]=ID_DRAW_LINE_ANGLE;
		m_mapCommand[_T("LP")]=ID_DRAW_LINE_PERPEN;
		m_mapCommand[_T("LM")]=ID_DRAW_LINE_MIDDLE;
		m_mapCommand[_T("LR")]=ID_DRAW_LINE_ROTATE;
		m_mapCommand[_T("LE")]=ID_DRAW_LINE_EXT;
		m_mapCommand[_T("LT")]=ID_DRAW_LINE_ANGLE_TAN;
		m_mapCommand[_T("LTT")]=ID_DRAW_LINE_TAN2TAN;
		m_mapCommand[_T("LN")]=ID_DRAW_LINE_ANGLE_TAN_ST;
		m_mapCommand[_T("LNF")]=ID_DRAW_LINE_PERPEN_FULL;

		m_mapCommand[_T("C")]=ID_DRAW_CIR_CEN;
		m_mapCommand[_T("C3")]=ID_DRAW_CIR_3P;
		m_mapCommand[_T("C3T")]=ID_DRAW_CIR_3TAN;
		m_mapCommand[_T("C1T")]=ID_DRAW_1P_TAN;
		m_mapCommand[_T("CO")]=ID_DRAW_TAN_ON;

		m_mapCommand[_T("AC")]=ID_DRAW_ARC_CEN;
		m_mapCommand[_T("A")]=ID_DRAW_ARC_3P;
		m_mapCommand[_T("AP")]=ID_DRAW_ARC_2PR;
		m_mapCommand[_T("AT")]=ID_DRAW_ARC_PR_TAN;
		m_mapCommand[_T("AE")]=ID_EDIT_QUADRANT;
		m_mapCommand[_T("ATT")]=ID_DRAW_ARC_2PR_TAN;

		m_mapCommand[_T("RC")]=ID_DRAW_RECT;
		m_mapCommand[_T("RP")]=ID_DRAW_RECT2;
		m_mapCommand[_T("TX")]=ID_DRAW_TEXT; // Text
		m_mapCommand[_T("ES")]=ID_DRAW_ELLIPSE;
		m_mapCommand[_T("GE")]=ID_SUPER_GEAR;

	// OnToolEdit
		m_mapCommand[_T("F")]=ID_EDIT_FILLET;
		m_mapCommand[_T("FA")]=ID_EDIT_FIL_ADJUST;
		m_mapCommand[_T("FO")]=ID_EDIT_ROUND;
		m_mapCommand[_T("T")]=ID_TRIM_BOTH;
		m_mapCommand[_T("O")]=ID_EDIT_OFFSET;
		m_mapCommand[_T("OI")]=ID_OFFSET_POLY;
		m_mapCommand[_T("OR")]=ID_OFFSET_POLY_REMOVE;
		m_mapCommand[_T("T1")]=ID_TRIM_ONE;
		m_mapCommand[_T("T2")]=ID_TRIM_TWO;
		m_mapCommand[_T("TI")]=ID_TRIM_OUT;
		m_mapCommand[_T("TO")]=ID_TRIM_IN;
		m_mapCommand[_T("BK")]=ID_EDIT_BREAK;
		m_mapCommand[_T("BI")]=ID_EDIT_BREAK_2;
		m_mapCommand[_T("CF")]=ID_EDIT_CHAMFER;
		
		m_mapCommand[_T("EX")]=ID_EDIT_EXTEND;
		m_mapCommand[_T("ET")]=ID_EDIT_EXTEND2;
		m_mapCommand[_T("CP")]=ID_EDIT_DUPLICATE;
		m_mapCommand[_T("MR")]=ID_EDIT_MIRROR;
		m_mapCommand[_T("RT")]=ID_EDIT_ROTATE;
		m_mapCommand[_T("M")]=ID_EDIT_MOVE;
		m_mapCommand[_T("DI")]=ID_DIVIDE_N;
	// OnToolMisc
		m_mapCommand[_T("OG")]=ID_MISC_ORG;
		m_mapCommand[_T("I")]=ID_MISC_INFO;
		m_mapCommand[_T("E")]=ID_MISC_DEL;
		m_mapCommand[_T("LG")]=ID_LENGTH;
		m_mapCommand[_T("ME")]=ID_DIVIDE;
		m_mapCommand[_T("CC")]=ID_CHANGE_COLOR;
		m_mapCommand[_T("XC")]=ID_CHANGE_ELE_PRO;

	//Wire
		m_mapCommand[_T("WS")]=ID_W_LINK_START;
		m_mapCommand[_T("WQ")]=ID_W_LINK_START_UCS;
		m_mapCommand[_T("W")]=ID_CUT_CLOSE;
		m_mapCommand[_T("WC")]=ID_CUT_CLOSE_COPY;
		m_mapCommand[_T("WW")]=ID_CUT_CLOSE_COLOR;
		m_mapCommand[_T("WO")]=ID_CUT_OPEN_PER;
		m_mapCommand[_T("NL")]=ID_WIRE_OPEN;
		m_mapCommand[_T("W4")]=ID_CUT_4AXIS;
		m_mapCommand[_T("WP")]=ID_W_MODI_PROPERTY;
		m_mapCommand[_T("CS")]=ID_COLOR_SET;
		m_mapCommand[_T("SU")]=ID_SUPER_NC;
		m_mapCommand[_T("PP")]=ID_WIRE_SAVE;
		m_mapCommand[_T("4C")]=ID_CUT_4AXIS_C;
		m_mapCommand[_T("4O")]=ID_CUT_4AXIS_O;
		m_mapCommand[_T("CW")]=ID_W_AUTOZOOM;

	//WireEdit
		m_mapCommand[_T("WA")]=ID_WIRE_CLEARALL;
		m_mapCommand[_T("WE")]=ID_DELETE_CL;
		m_mapCommand[_T("WZ")]=ID_DELETE_CL_ZOOM;
		m_mapCommand[_T("OO")]=ID_OFFSET_ON_OFF;


/*	////  select
		m_mapCommand[_T("C0")]=ID_SEL_CLICK;
		m_mapCommand[_T("C1")]=ID_SEL_COLOR;
		m_mapCommand[_T("C2")]=ID_SEL_CHAIN;
		m_mapCommand[_T("C3")]=ID_SEL_POLY;
		m_mapCommand[_T("C4")]=ID_SEL_WINDOW;
		m_mapCommand[_T("C5")]=ID_SEL_OVERLAP;
	////  mask
		m_mapCommand[_T("M0")]=ID_MASK_LINE;
		m_mapCommand[_T("M1")]=ID_MASK_CIRCLE;
		m_mapCommand[_T("M2")]=ID_MASK_ARC;
		m_mapCommand[_T("M3")]=ID_MASK_POINT;
		m_mapCommand[_T("M4")]=ID_SEL_WINDOW;
		m_mapCommand[_T("M5")]=ID_MASK_PLOYLINE;
		m_mapCommand[_T("M6")]=ID_MASK_TEXT;
		m_mapCommand[_T("M7")]=ID_MASK_DIM;
		m_mapCommand[_T("M8")]=ID_MASK_SPLINE;
	////  snap
		m_mapCommand[_T("S1")]=ID_SNAP_END;
		m_mapCommand[_T("S2")]=ID_SNAP_MID;
		m_mapCommand[_T("S3")]=ID_SNAP_CEN;
		m_mapCommand[_T("S4")]=ID_SNAP_TAN;
		m_mapCommand[_T("S5")]=ID_SNAP_INT;
		m_mapCommand[_T("S6")]=ID_SNAP_PER;
		m_mapCommand[_T("S7")]=ID_SNAP_QRT;
		m_mapCommand[_T("S8")]=ID_SNAP_NEAR;
	//	
*/
		m_mapCommand[_T("X")]=ID_ZOOM_EXT;
		m_mapCommand[_T("Z")]=ID_ZOOM_WINDOW;
		m_mapCommand[_T("Q")]=ID_ZOOM_PRE;
	}
}
#endif


void CMyCAM2View::RemovePrinterDevice()
{
	if(m_pDevmodeWork)
	{
		if( !PrinterUtils::SetPrinterSetting(m_strPrinterName, m_DevmodeOld) )
		{
			PRINT(_T("Can't set printer settings"));
		}
		else
		{
			PRINT(_T("SetPrinterSetting Ok"));
		}
		::free(m_pDevmodeWork);
		m_pDevmodeWork = NULL;
	}
}

BOOL CMyCAM2View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT csmodify the CREATESTRUCT cs here to
	//  Window class or styles.

	return CView::PreCreateWindow(cs);
}


// CMyCAM2View drawing

void CMyCAM2View::OnDraw(CDC* /*pDC*/)
{
	CMyCAM2Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	m_glView->Draw();

	// TODO: add your custom drawing code here.
}

LRESULT CMyCAM2View::OnDwgDone(WPARAM wParam, LPARAM lParam)
{
    DwgProgressStop();
		DwgConvertResult* res = (DwgConvertResult*)lParam;

    // Clear the global backup so DwgWaitForConversion won't double-free it.
    // Normally the same pointer received via lParam; if lParam is NULL
    // (window alive but payload lost), fall back to the backup.
    DwgConvertResult* backup = DwgTakeResult();
    if (!res) res = backup;
    TRACE(L"OnDwgDone: res=%p success=%d\n", res, res ? res->success : -1);
    if (!res) return 0;

    // ?¥Îñ§ Í≤ΩÎ°úÎ°?Ï¢ÖÎ£å?òÎì† res??Î∞òÎìú??delete
    // -> ?®Ïàò ?ùÏóê????Í≥≥Ïóê?úÎßå delete
		BOOL success = res->success;

    if (success)
    {
        CMyCAM2Doc* pDoc = GetDocument();
        if (pDoc)
        {
            CCAD_IO cadio;
            cadio.LoadDXF(res->dxfPath, pDoc->GetEntityArray());

            DeleteFileW(res->dxfPath);

            pDoc->SetTitle(res->fileName);
            pDoc->SetModifiedFlag(FALSE);
            Invalidate();
            UpdateWindow();
						SendMessage(WM_USER_RULER, EMT_ZOOM_EXT, NULL);

        }
    }
    else
    {
        AfxMessageBox(
            L"DWG conversion failed.\n"
            L"File may be corrupted or unsupported version.",
            MB_OK | MB_ICONWARNING);
    }

    // ??ÉÅ ?¨Í∏∞?úÎßå delete
    delete res;
    TRACE(L"OnDwgDone: res deleted OK\n");
		return 0;
}


LRESULT CMyCAM2View::OnDxfGenListDone(WPARAM wParam, LPARAM lParam)
{
    if(wParam)
        SendMessage(WM_USER_RULER, EMT_ZOOM_EXT, NULL);
    return 0;
}


// CMyCAM2View printing


void CMyCAM2View::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

void CMyCAM2View::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CMyCAM2View diagnostics

#ifdef _DEBUG
void CMyCAM2View::AssertValid() const
{
	CView::AssertValid();
}

void CMyCAM2View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMyCAM2Doc* CMyCAM2View::GetDocument() const // the non-debug version is inline.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMyCAM2Doc)));
	return (CMyCAM2Doc*)m_pDocument;
}
#endif //_DEBUG


// CMyCAM2View message handlers
void CMyCAM2View::OnRButtonUp(UINT nFlags , CPoint point)
{
//	m_pMyView->OnRButtonUp(nFlags,point);
//	ClientToScreen(&point);
//	OnContextMenu(this, point);

}

void CMyCAM2View::OnLoadToolBar(WPARAM wParam, LPARAM lParam) 
{
	CPoint * point;
	point = (CPoint*)wParam;
	int mode = (int)lParam;
	switch((int)lParam)
	{
			case 0:
				HideFloatToolBar();break;
			case BAR_SNAP: // 1
			ShowFloatToolBar(*point,mode);break;
		case BAR_SELECT:   // 2
			ShowFloatToolBar(*point,mode);break;
	}
}


void CMyCAM2View::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.
/*
	if(g_isRButton_Enter() == TRUE)
	{
		HWND hwnd = m_pFrame->m_wndMyBarView.m_ctrlMyBar.m_input.GetSafeHwnd();
		::SendMessage(hwnd, WM_CHAR, VK_RETURN, NULL);
	}
	else
		m_glView->OnRButtonDown(nFlags,point);
*/
	RemovePrinterDevice();
	m_glView->OnRButtonDown(nFlags,point);
	CView::OnRButtonDown(nFlags, point);
}


void CMyCAM2View::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.
//	TRACE(_T("CMyCAM2View::OnMouseMove \n"));
	CDPoint pt,ptOrg;
	pt = point;
	pt = pt.Screen2Real(&m_view);	
	ptOrg = GetDocument()->GetEntityArray()->GetAt(m_view.layer)->GetOriginPoint();
	pt.x -= ptOrg.x;
	pt.y -= ptOrg.y;
	m_Coord.Format(_T("X %0.3f Y %0.3f"),(double)pt.x,(double)pt.y);
	m_glView->OnMouseMove(nFlags,point);
/*	m_glView->ScreenToPoint(point.x, point.y, pt);
	m_Coord.Format(_T("X %0.3f Y %0.3f"),(double)pt.x,(double)pt.y);
	m_glView->OnMouseMove(nFlags,point);
*/
//	m_ptLastCursor = point;
	CView::OnMouseMove(nFlags, point);
}


BOOL CMyCAM2View::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: Add your message handler code here and/or call the base class.
//	HideFloatToolBar();
	m_glView->OnMouseWheel(nFlags,zDelta,pt);
	return FALSE;
//	return CView::OnMouseWheel(nFlags, zDelta, pt);
}

void CMyCAM2View::ShowImageSelBar(CPoint point)
{
	CImageSelBar& bar = ((CMyCAM2App*)AfxGetApp())->GetImageSelBar();
	bar.m_wndTarget = this;
	CFrameWnd* pFrame = GetParentFrame();
	ASSERT_KINDOF(CFrameWnd, pFrame);
	
	TBBUTTONINFO inf;
  inf.cbSize=sizeof(inf);
  inf.dwMask=TBIF_STYLE;
  inf.fsStyle=BTNS_DROPDOWN | BTNS_AUTOSIZE ;
  bar.SendMessage(TB_HIDEBUTTON, IDB_IMAGESEL, (LPARAM)&inf); 
/*//	pFrame->ShowControlBar(&bar, FALSE, FALSE); // hide
	pFrame->FloatControlBar(&bar, point); // position
	// hide the caption
	CMiniDockFrameWnd* pMini = (CMiniDockFrameWnd*)bar.GetParentFrame();
	ASSERT_KINDOF(CMiniDockFrameWnd, pMini);
	pMini->ModifyStyle(WS_CAPTION, NULL);
	
//	pFrame->ShowControlBar(&bar, TRUE, FALSE); // show
	pMini->EnableWindow(); // mouse
	pMini->SetFocus(); // keyboard
*/
}

void CMyCAM2View::ShowFloatToolBar(CPoint point,UINT nFlags)
{
		CMFCToolBar*	pToolBar = NULL;
		if ((pToolBar = ((CMainFrame*)AfxGetMainWnd())->GetToolBar(nFlags)) != NULL)
		{
			if (!pToolBar->IsVisible())
			{
				pToolBar->ShowPane(TRUE, FALSE, TRUE);
			}

			CSize	sz = pToolBar->CalcSize(FALSE);
			CRect	rc(point.x, point.y, point.x + sz.cx, point.y + sz.cy);

			ClientToScreen(&rc);

			if (pToolBar->IsDocked())
				pToolBar->FloatPane(rc);
			else
				pToolBar->GetParentMiniFrame()->SetWindowPos(NULL, rc.left, rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

			pToolBar->RecalcLayout();
			::SetFocus(GetSafeHwnd());
		}
}

bool CMyCAM2View::HideFloatToolBar(UINT nFlags)
{
	bool rt = false;
	if(g_isRButton_Enter() == TRUE)
		return false;
	CMFCToolBar*	pToolBar = NULL;
	if ((pToolBar = ((CMainFrame*)AfxGetMainWnd())->GetToolBar(1)) != NULL)
	{
		if (pToolBar->IsVisible())
		{
			rt = true;
			pToolBar->ShowPane(FALSE, FALSE, FALSE);
		}
	}
	if ((pToolBar = ((CMainFrame*)AfxGetMainWnd())->GetToolBar(2)) != NULL)
	{
		if (pToolBar->IsVisible())
		{
			rt = true;
			pToolBar->ShowPane(FALSE, FALSE, FALSE);
		}
	}
	return rt;
}

void CMyCAM2View::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.
	m_glView->OnLButtonDblClk(nFlags,point);

	CView::OnLButtonDblClk(nFlags, point);
}


void CMyCAM2View::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.
//			ClientToScreen(&point);
//			point.Offset(5, -5);
//			ShowImageSelBar(point);
//	HideFloatToolBar();
//	m_pMyView->OnLButtonDown(nFlags,point);
//	GetDocument()->SetModifiedFlag(); // update for dialog
	m_glView->OnLButtonDown(nFlags,point);
/*
CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer

	CMainFrame *pMainFrm =  (CMainFrame*)pApp->m_pMainWnd;
	CChildFrame *pChild = (CChildFrame *)pMainFrm->MDIGetActive();
	CMyCAM2View *pView = (CMyCAM2View*)pChild->GetActiveView();
	CMyCAM2Doc *pDoc = pView->GetDocument();
	CString stTitle = pDoc->GetTitle();
	pChild->SetActiveViewandDoc();
	HWND hh = pMainFrm->GetMessageHandleWnd();
//	::SendMessage(pMainFrm->GetMessageHandleWnd(),WM_USER_LOG,1,(LPARAM)stTitle.GetBuffer());
*/
	CView::OnLButtonDown(nFlags, point);
}


void CMyCAM2View::OnMButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.
//	HideFloatToolBar();
	m_mButton = TRUE;
	m_glView->OnMButtonDown(nFlags,point);

	CView::OnMButtonDown(nFlags, point);
}

void CMyCAM2View::OnMButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.
//	HideFloatToolBar();
	m_mButton = FALSE;
	m_glView->OnMButtonUp(nFlags,point);

	CView::OnMButtonUp(nFlags, point);
}

void CMyCAM2View::OnSetFocus(CWnd* pOldWnd)
{
	CView::OnSetFocus(pOldWnd);
	// TODO: Add your message handler code here.
}



void CMyCAM2View::OnDummyLinetype()
{
	// TODO: Add your command handler code here.
}


void CMyCAM2View::OnDummyLinewidth()
{
	// TODO: Add your command handler code here.
}


void CMyCAM2View::OnDummyColor()
{
	// TODO: Add your command handler code here.
}


void CMyCAM2View::OnDummyLayer()
{
	// TODO: Add your command handler code here.
//	GetDocument()->GetEntityArray()->LoadLayerDlg();
}
void CMyCAM2View::OnUpdateCoordViewer(CCmdUI* pCmdUI)
{
/*
if(myView->GetViewType() == GLAXONVIEW || myView->GetViewType() == GLUNDEFINEDVIEW)
		pCmdUI->SetText(_T(""));
	else
		pCmdUI->SetText((LPCTSTR)coord);
*/
	pCmdUI->SetText((LPCTSTR)m_Coord);
	pCmdUI->Enable(TRUE);

}


void CMyCAM2View::SetDrawParam()
{
//	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
//	CMainFrame *pMainFrm =  (CMainFrame*)pApp->m_pMainWnd;
TRACE(_T("SetDrawParam\n"));

	CGlobalSet_Draw CreatedrawSet;
	CreatedrawSet.SetHandleCommandWindow(m_pFrame->GetMessageHandleWnd());
	CreatedrawSet.SetViewProperty(&this->m_view);
	CreatedrawSet.SetHDCView(this->GetglView()->m_hDC,this->GetglView()->m_hRC);
	CreatedrawSet.SetOffsetData(GetDocument()->GetEntityArray()->GetOffsetArr());
	CreatedrawSet.SetDrawLinkArray(GetDocument()->GetEntityArray());
}

void CMyCAM2View::SetEMTParam()
{
//	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer
	//CMainFrame *pMainFrm =  (CMainFrame*)pApp->m_pMainWnd;
TRACE(_T("SetEMTParam\n"));
CMainFrame * pMainFrm = (CMainFrame*) AfxGetMainWnd();
//CChildFrame * pChildFrm = (CChildFrame*)pMainFrm->GetActiveFrame();
//CView * pView = (CView*) pChildFrm->GetActiveView();
 

//	CGlobalSet emtset;
//	emtset.IniSet();
//	emtset.SetDrawLinkArrar(GetDocument()->GetEntityArray());
//	emtset.SetDrawView(this,m_pMyView->GetDC_BackGround());
//	emtset.SetViewProperty(&this->m_view,this->GetSafeHwnd());
//	emtset.SetHandleCommandWindow(pMainFrm->GetMessageHandleWnd());

	g_Emt_SetViewProperty(&this->m_view,this->GetSafeHwnd());
	g_SetDrawLinkArrary(GetDocument()->GetEntityArray());
	g_SetHandleCommandWindow(pMainFrm->GetMessageHandleWnd());
	g_SetDrawView(this,this->GetDC(),this->GetglView()->m_hRC);

	///////////mycl
	g_WireSetDrawLinkArrary(GetDocument()->GetEntityArray());
	g_WireSetViewProperty(&this->m_view,this->GetSafeHwnd(),pMainFrm->GetMessageHandleWnd());
	g_WireSetDrawView(this,this->GetDC(),this->GetglView()->m_hRC);
}
void CMyCAM2View::RemoveView()
{
//	m_pMyView->RemoveCreateDraw();
}

int CMyCAM2View::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  add specialized creation code here.
	CMyCAM2App *pApp = (CMyCAM2App*)AfxGetApp(); //App pointer

	CMainFrame *pMainFrm =  (CMainFrame*)pApp->m_pMainWnd;
	this->m_pFrame = pMainFrm;
	GetDocument()->m_pView = this;
	pMainFrm->m_pDoc = GetDocument();

//	m_pMyView = new CMyView(this, GetDocument()->GetEntityArray(),GetViewProperty());
	GetDocument()->GetEntityArray()->SetCommandHWND(pMainFrm->GetMessageHandleWnd());
	GetDocument()->m_hWndView = this->GetSafeHwnd();
	m_hMsgDlg = pMainFrm->m_pMsgBoxDlg->GetSafeHwnd();
	GetDocument()->GetEntityArray()->SetView(this,&this->m_view);
	pMainFrm->SetInputWnd(GetSafeHwnd());
	pMainFrm->SetMessageHandleWnd(pMainFrm->m_wndMyBarView.GetMsgDialogBox()->GetSafeHwnd());
	pMainFrm->m_wndMyBarView.GetMsgDialogBox()->SetMessageBoxDlg(pMainFrm->m_pMsgBoxDlg->GetSafeHwnd());
//2016 12 05 autosave
	m_pFrame->SetTimer(0, m_pFrame->m_autosavetime * /*60 **/ 1000, NULL);
	::EnumChildWindows(this->GetSafeHwnd(),AutosaveTimerChildProc,NULL);

	m_glView = new CGLView(this, GetDocument()->GetEntityArray(),&this->m_view);
	m_glView->SetMessageWnd(pMainFrm->m_wndMyBarView.GetMsgDialogBox()->GetSafeHwnd());
	m_hWndView = this->GetSafeHwnd();
	m_hWndInput = m_pFrame->m_wndMyBarView.m_ctrlMyBar.m_input.GetSafeHwnd();
	m_hWndDllProcess = g_GetMessageHandle();
	g_Emt_SetViewProperty(&this->m_view,m_hWndView);
	m_glView->SetViewWnd(m_hWndView);
	CString  str;
	str = pApp->GetProfileString(_T("INITIAL"), _T("STR_LAND_HT"),_T("0"));
	g_Set_Height_Land(&str);

	return 0;
}

void CMyCAM2View::OnIdleUpdateCmdUI()
{
//	UpdateDialogControls(this, FALSE);
//	TRACE(_T("CMyCAM2View::OnIdle()\n"));
}

BOOL CMyCAM2View::OnIdle()
{
//	BOOL rt = TRUE;
//	TRACE(_T("CMyCAM2View::OnIdle()\n"));
//	return m_pMyView->OnIdle();
	return FALSE;
}
/*
void CMyCAM2View::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here.
	// Do not call CView::OnPaint() for painting messages.
	TRACE(_T("CMyCAM2View::OnPaint\n"));
//	CDC * pDC = this->GetDC();
//	m_pMyView->OnDraw(pDC);
	OnDraw(&dc);
//	ReleaseDC(pDC);
}
*/

BOOL CMyCAM2View::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call the base class.
//TRACE(_T("CMyCAM2View::OnEraseBkgnd\n"));
	return FALSE;
//	return CView::OnEraseBkgnd(pDC);
}


void CMyCAM2View::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here.
//	if(m_pMyView)
//		m_pMyView->ReSize(cx, cy);
		m_glView->ReSize(cx, cy);
//	Invalidate();
}


BOOL CMyCAM2View::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	// TODO: Add your message handler code here and/or call the base class.
	static CPoint oldPos(-50,-50);
	
	if(nHitTest == HTCLIENT)
	{
//		m_pFrame->SetActiveWindow();
		GetCursorPos(&oldPos);
		m_ptMousePoint = oldPos;
		ScreenToClient(&m_ptMousePoint);
		if(m_mButton == TRUE)
			::SetCursor(LoadCursor(NULL, MAKEINTRESOURCE(IDC_HAND)));
		else
			::SetCursor(NULL);
//	TRACE(_T("CMyCAM2View::OnSetCursor HTCLIENT ()\n"));
		return TRUE;
	}
	else if(nHitTest == HTCAPTION)
	{
		//m_pFrame->SetActiveWindow();	
//		m_glView->DrawRuler(oldPos,true);
//		g_RemoveRuler();
	TRACE(_T("CMyCAM2View::HTCAPTION ()\n"));
		return TRUE;
	}
	else
	{
//		g_RemoveRuler();
//	TRACE(_T("CMyCAM2View::NULL()\n"));
//		m_glView->RemoveRuler();
//		m_glView->DrawRuler(m_ptMousePoint,true);
//		if(m_mButton == TRUE)
//			TRACE(_T("CMyCAM2View::OnSetCursor NONE\n"));
		return TRUE;
	}
	//return CView::OnSetCursor(pWnd, nHitTest, message);
}

void CMyCAM2View::OnToolCreateEntities(UINT nID)
{
	m_noCreateno = nID;
	m_glView->CreateEntities(nID);
}
void CMyCAM2View::OnUpdateToolCreateEntities(CCmdUI *pCmdUI)
{
if(pCmdUI->m_nID == m_noCreateno)
		pCmdUI->SetCheck(TRUE);
	else
		pCmdUI->SetCheck(FALSE);
}

void CMyCAM2View::OnUpdateToolItemMask(CCmdUI *pCmdUI)
{
	UINT selid = pCmdUI->m_nID - ID_MASK_LINE;
	UINT sel;
	sel = 1 << selid;
	if(sel & m_view.itemmask) 
		pCmdUI->SetCheck(FALSE);
	else
		pCmdUI->SetCheck(TRUE);
}

void CMyCAM2View::OnUpdateToolMode(CCmdUI *pCmdUI)
{
	UINT id = pCmdUI->m_nID - ID_MODE_SNAP;
	UINT shift = 1 << id;
	UINT rt = m_view.SelectMode >> NO_SNAP_SHIFT;
	if((shift & rt) > 0)
		pCmdUI->SetCheck(TRUE);
	else
		pCmdUI->SetCheck(FALSE);
}

void CMyCAM2View::OnUpdateToolSnap(CCmdUI *pCmdUI)
{
	UINT id = pCmdUI->m_nID - ID_SNAP_END;
	UINT shift = 1 << id;
/*	if(shift == 1) shift = 0;
	if(shift == m_view.snap)
		pCmdUI->SetCheck(TRUE);
	else
		pCmdUI->SetCheck(FALSE);
*/
	if((shift & m_view.snap) > 0)
		pCmdUI->SetCheck(TRUE);
	else
		pCmdUI->SetCheck(FALSE);
}

void CMyCAM2View::OnUpdateToolSelect(CCmdUI *pCmdUI)
{
	UINT sel = m_view.SelectMode;
	sel &= 0xff;
	UINT id = pCmdUI->m_nID - ID_SEL_CLICK;
	if(id == sel)
		pCmdUI->SetCheck(TRUE);
	else
		pCmdUI->SetCheck(FALSE);
}

void CMyCAM2View::OnItemMask(UINT nID)
{
	UINT sel = nID - ID_MASK_LINE;
	UINT selid = 1 << sel;
	m_view.itemmask ^= selid;
	m_glView->ToolItemMask(nID);
}

void CMyCAM2View::OnToolMode(UINT nID)
{
//	m_glView->ToolMode(nID);
	UINT clk = nID - ID_MODE_SNAP;
	UINT bt = 1 << (clk + NO_SNAP_SHIFT);
	m_view.SelectMode ^= bt;
}

void CMyCAM2View::OnToolSnap(UINT nID)
{
//	m_noSnap = nID;
	m_glView->ToolSnap(nID);

/*	CMFCToolBar*	pToolBar = NULL;
	if((pToolBar = ((CMainFrame*)AfxGetMainWnd())->GetToolBar(1)) != NULL)
	{
		if(g_isRButton_Enter() == FALSE)
		{
			if(pToolBar->IsVisible())
				pToolBar->ShowPane(FALSE, FALSE, FALSE);
		}
	}
*/
}

void CMyCAM2View::OnToolSelect(UINT nID)
{
//	m_noSnap = nID;
	m_view.SelectMode &=  0xffffff00;
	if(nID == ID_SEL_OVERLAP)
	{
		m_view.SelectMode |= (0);
	}
	else
		m_view.SelectMode |= (nID - ID_SEL_CLICK);
	m_glView->ToolSelect(nID - ID_SEL_CLICK);
/*	CMFCToolBar*	pToolBar = NULL;
	if((pToolBar = ((CMainFrame*)AfxGetMainWnd())->GetToolBar(2)) != NULL)
	{
		if(g_isRButton_Enter() == FALSE)
		{
			if(pToolBar->IsVisible())
				pToolBar->ShowPane(FALSE, FALSE, FALSE);
		}
	}
*/
}

void CMyCAM2View::OnToolMisc(UINT nID)
{
/*	if(nID == ID_CHANGE_COLOR)
	{
    CRect rect;
    GetWindowRect(rect);
		POINTS pt;
		pt.x = 3;
		pt.y = 2;
//		CGenericPickerPopup pCol;
//		pCol.Create(CPoint(rect.left, rect.bottom),pt,(CGenericPicker*)this,0);
		m_noCreateno = nID;
		m_glView->ToolMisc(nID);
	}
	else if(nID == ID_DNC)
	{
		CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
		ASSERT_VALID(pFrame);
//		m_pFrame->m_machines.Initialize(m_pFrame);

			CSerialDlg dlg(m_pFrame);
			dlg.DoModal();
	}
	else if (nID == ID_INI_SET) 	
			OnIniSet();
//	OnEditUndo
	else
	{
		m_noCreateno = nID;
		m_glView->ToolMisc(nID);
	}
*/
	switch(nID)
	{
		case ID_DNC:
		{
			CMainFrame* pFrame = DYNAMIC_DOWNCAST(CMainFrame, AfxGetMainWnd());
			ASSERT_VALID(pFrame);
	//		m_pFrame->m_machines.Initialize(m_pFrame);

				CSerialDlg dlg(m_pFrame);
				dlg.DoModal();
		}break;
		case ID_INI_SET:
		{
			OnIniSet();
		}break;
		default:
		{
			m_noCreateno = nID;
			m_glView->ToolMisc(nID);
		}break;
	}
}

void CMyCAM2View::OnEditCopy()
{
	// TODO: Add your command handler code here.
	m_noCreateno = ID_EDIT_COPY;
	::SendMessage(((HWND)0xffff),AFX_WM_GET_MY_COPY, (WPARAM)0, (LPARAM)0);
	m_glView->ClipCopy(&m_pFrame->m_pClipBoard);
}

void CMyCAM2View::OnEditPaste()
{
	// TODO: Add your command handler code here.
	m_glView->ClipPaste(&m_pFrame->m_pClipBoard);
//	::PostMessage(((HWND)0xffff),AFX_WM_GET_MY_COPY, (WPARAM)0, (LPARAM)0);
}


void CMyCAM2View::OnToolEdit(UINT nID)
{
	m_noCreateno = nID;
	switch(nID)
	{
		case ID_CLIP_COPY:
		{
			::SendMessage(((HWND)0xffff),AFX_WM_GET_MY_COPY, (WPARAM)0, (LPARAM)0);
			m_glView->ClipCopy(&m_pFrame->m_pClipBoard);
		}break;
		case ID_CLIP_PASTE:
		{
			m_glView->ClipPaste(&m_pFrame->m_pClipBoard);
		}break;
		default:
		{
			m_glView->ToolEdit(nID);
		}break;
	}
}

void CMyCAM2View::On_Ini_Hide(UINT nID)
{
//		m_glView->ToolEdit(nID);
	switch(nID)
	{
		case ID_INI_SET: 	
			OnIniSet();break;
		case ID_DRAW_KMT:
				m_glView->CreateEntities(nID);break;
		case ID_HIDE_EMT:
			m_glView->ToolEdit(nID);break;
		case ID_LANG_SELECT:
			m_pFrame->OnLangSelect();break;
	}

}

void CMyCAM2View::CopyHard2USB()
{
			CWinApp *pApp = AfxGetApp();
//			CString ext = pApp->GetProfileString(_T("DIRECTORY"), _T("EXTENTION"), _T(".nc?"));
			CString ext = _T(".nc");
			CString str,s1,s2,s3,s4,strFileList;
			s1 = _T("NC Files(*")+ext+_T(")|*");
			s2 = _T("|NC files(*.ncM)|*.ncM|NC files(*.ncF)|*.ncF|NC files(*.nc?)|*.nc?|Agie files(*.geo)|*.geo|Job files(*.job)|*.job|Drill files(*.drl)|*.drl|ISO files(Charmill)(*.iso)|*.iso|command files(Charmill)(*.cmd)|*.cmd|post files(*.pst)|*.pst|header files(*.hed)|*.hed|Lib. files(*.lib)|*.lib|All files(*.*)|*.*||");
			str.Format(_T("%s%s%s"),s1,ext,s2);
			CString strFile = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
			CString strDir = pApp->GetProfileString(_T("DIRECTORY"), _T("CURRENTDIR_NC"), _T("c:\\"));


  CString strPreNetLinkDownPath = _T("d:\\aaa.exe");

  CString strNextNetLinkDownPath = _T("d:\\bbb.exe");   // C:\AAA\DDD copy to a specific folder.



	SHFILEOPSTRUCT	shfo;

	TCHAR	pszTo[1024] = {0,};        // the target buffer must end with two null characters.

	TCHAR	pszFrom[1024] = {0,};

	TCHAR	pszTitle[MAX_PATH] = _T("ÔøΩÔøΩÔøΩÔøΩÔøΩÃµÔøΩ");

	memset(pszTo, 0, sizeof(pszTo));

	memset(pszFrom, 0, sizeof(pszFrom));



	_tcscpy(pszTo, strNextNetLinkDownPath);

	_tcscpy(pszFrom, strPreNetLinkDownPath);



	ZeroMemory(&shfo, sizeof(shfo));

	if (AfxGetMainWnd() != NULL)
		shfo.hwnd = AfxGetMainWnd()->m_hWnd;
	else
		shfo.hwnd = NULL;

//	shfo.hwnd = GetOwner()->GetSafeHwnd();


	shfo.wFunc = FO_COPY;            // Copy sampleFO_COPY copies the sample, FO_MOVE moves it

	shfo.lpszProgressTitle=pszTitle;

	shfo.pTo=pszTo;

	shfo.pFrom=pszFrom;

	shfo.fFlags=FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR | FOF_NOERRORUI; 



	int ret = SHFileOperation(&shfo);   // retret is 0 when the operation succeeds, nonzero on failure.
	if( shfo.fAnyOperationsAborted)
	{
    MessageBox(_T("Aborted"));
    return;
	}


#if 0

	CFileDialog dlg(TRUE, ext, strDir+strFile,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_ALLOWMULTISELECT,str,NULL );
			const int c_cMaxFiles = 400 /*max files to open*/ ;	// increase this if you need to open more files at once
			const int c_cbBuffSize = (c_cMaxFiles * (MAX_PATH + 1)) + 1;
			dlg.GetOFN().lpstrFile = strFileList.GetBuffer(c_cbBuffSize);
			dlg.GetOFN().nMaxFile = c_cbBuffSize;

			if(dlg.DoModal()==IDOK)
			{
				CString strTargetDir = pApp->GetProfileString(_T("DIRECTORY"), _T("COPYDIR"),_T("A:\\"));
				POSITION pos = dlg.GetStartPosition();
				while( NULL != pos )
				{
						CString path = dlg.GetNextPathName( pos );
						int i = path.ReverseFind('\\');
						CString strOut = path.Mid(i+1);
						CString strSrc = strTargetDir + strOut;
						::CopyFile(path,strSrc,false); 
				}
			}
#endif
}

/*
void CMyCAM2View::OnToolLaser(UINT nID)
{
		m_glView->ToolLaser(nID);
}
void CMyCAM2View::OnToolLaser_Misc(UINT nID)
{
		m_glView->ToolLaser_Misc(nID);
}
*/

void CMyCAM2View::OnToolWire(UINT nID)
{
		m_glView->ToolWire(nID);
}

void CMyCAM2View::OnToolTrace(UINT nID)
{
		m_glView->ToolTrace(nID);
}

void CMyCAM2View::OnToolWireEdit(UINT nID)
{
	m_noCreateno = nID;
	m_glView->ToolWireEdit(nID);
}

void CMyCAM2View::OnToolWireInsert(UINT nID)
{
	m_noCreateno = nID;
	m_glView->ToolWireInsert(nID);
}

void CMyCAM2View::OnToolWireModify(UINT nID)
{
	m_noCreateno = nID;
	m_glView->ToolWireModify(nID);
}

void CMyCAM2View::OnToolTrim(UINT nID)
{
	m_noCreateno = nID;
	m_glView->ToolTrim(nID);
}

void CMyCAM2View::OnToolDim(UINT nID)
{
	m_noCreateno = nID;
	m_glView->ToolDim(nID);
}

BOOL CMyCAM2View::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class.
    if (pMsg->message == WM_SYSKEYDOWN &&
        pMsg->wParam == 'Q' &&
        GetKeyState(VK_MENU) < 0)
    {
        m_glView->ZoomPrevious();
        return TRUE;
    }
	if(pMsg->message == WM_CHAR) 
	{
// 		HWND hwnd = m_pFrame->m_wndMyBarView.m_ctrlMyBar.m_input.GetSafeHwnd();
  		::SendMessage(m_hWndInput, WM_CHAR, pMsg->wParam, pMsg->lParam);
		return TRUE;
	}
	else  if (pMsg->message == WM_KEYDOWN)
	{
//		HWND hwnd = m_pFrame->m_wndMyBarView.m_ctrlMyBar.m_input.GetSafeHwnd();
		if (pMsg->hwnd != m_hWndInput)
		{
      if (pMsg->wParam == 'Z' && GetKeyState(VK_CONTROL) < 0)
      {
          OnEditUndo();
          return TRUE;
      }
      // Ctrl+Y -> Redo Ï≤òÎ¶¨ Ï∂îÍ?
      if (pMsg->wParam == 'Y' && GetKeyState(VK_CONTROL) < 0)
      {
          OnEditRedo();
          return TRUE;
      }
      // Ctrl+O -> File Open
      if (pMsg->wParam == 'O' && GetKeyState(VK_CONTROL) < 0)
      {
          AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_FILE_OPEN);
          return TRUE;
      }
      // Ctrl+O -> File New
      if (pMsg->wParam == 'N' && GetKeyState(VK_CONTROL) < 0)
      {
          AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_FILE_NEW);
          return TRUE;
      }
      // Ctrl+O -> File save
      if (pMsg->wParam == 'S' && GetKeyState(VK_CONTROL) < 0)
      {
          AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_FILE_SAVE);
          return TRUE;
      }
			switch(pMsg->wParam)
			{
				case VK_TAB:
				{
					m_glView->ProcessInputs(VK_TAB,(LPCTSTR)(LPARAM)pMsg->lParam);
				}break;
				case VK_ESCAPE:
				case VK_RETURN:
				{
					::SendMessage(m_hWndInput, WM_CHAR, pMsg->wParam, pMsg->lParam);
				}break;
				case VK_CONTROL:
				{
//					::PostMessage(m_hWndInput, WM_KEYDOWN, pMsg->wParam, pMsg->lParam);
//					m_glView->OnKeyDown((UINT)pMsg->wParam);
				}break;
				case VK_F1:
				case VK_F2:
				case VK_F3:
				case VK_F4:
				case VK_F5:
				case VK_F6:
				case VK_F7:
				case VK_F8:
				case VK_F9:
				case VK_F10:
				case VK_F11:
				case VK_F12:
				case VK_PRIOR: // pgUp
				case VK_RIGHT:// pgUp
				case VK_NEXT: // pgDn
				case VK_LEFT:// pgDn
				case VK_UP:
				case VK_DOWN:
				case VK_HOME:
				case VK_END:
					m_glView->OnKeyDown((UINT)pMsg->wParam);
				break;
				default: 
					::PostMessage(m_hWndInput, WM_KEYDOWN, pMsg->wParam, pMsg->lParam);
				break;
			}

			//get the message handle
//				m_hWndDllProcess = g_GetMessageHandle();
//				::PostMessage(m_hWndDllProcess, pMsg->message, pMsg->wParam, pMsg->lParam);
//			::SetFocus(GetSafeHwnd());
			return TRUE;
		}
		TRACE0("BOOL CMyCAM2View::PreTranslateMessage(MSG* pMsg)\n");
	}	 
	return CView::PreTranslateMessage(pMsg);
}

void CMyCAM2View::OnUserCtrl(WPARAM wParam, LPARAM lParam) 
{
	GetglView()->RemoveCreateDraw();
}

void CMyCAM2View::OnRuler(WPARAM wParam, LPARAM lParam) 
{
	switch((int)wParam)
	{
		case SEND_COMMAND:
			m_noCreateno = *(int*)lParam;
			break;
		case BOOL_RULER_ON:
		{
			int bno;
			bno = *(int*)lParam;
			if(bno == 0)
				m_glView->m_bIsRuler = false;
			else
				m_glView->m_bIsRuler = true;
		}break;
		case RULER_ON:
		{
			if(m_glView->m_bIsRuler == false)
			{
				m_glView->m_bIsRuler = true;
TRACE(_T("CMyCAM2View::RULER_ON(%d,%d)\n"),m_glView->m_ptLastCursor.x,m_glView->m_ptLastCursor.y);
				m_glView->DrawRuler(m_glView->m_ptCurrentCursor,true);
			}
		}break;
		case RULER_OFF:
		{
			if(m_glView->m_bIsRuler == true)
			{
TRACE(_T("CMyCAM2View::RULER_OFF(%d,%d)\n"),m_glView->m_ptLastCursor.x,m_glView->m_ptLastCursor.y);
				m_glView->DrawRuler(m_glView->m_ptCurrentCursor,true);
			}
			m_glView->m_bIsRuler = false;
		}break;
		case EMT_TOP_VIEW:
			m_glView->TopView();
			break;
		case EMT_AXON_ROTATE:
		{
			CPoint * pd = (CPoint*)lParam;
			m_glView->RotateViewStep(pd->x, pd->y);
		}break;
		case EMT_NC_LIST_CLEAR:
			m_pFrame->m_wndNcListBar.ClearList();	break;
		case EMT_NC_LIST_FILL:
		{
			m_pFrame->m_wndNcListBar.FillFromHead((CCl_Ele*)lParam);
		}break;
		case EMT_NC_LIST_TITLE:
		{
			m_pFrame->m_wndNcListBar.SetTitle((LPTSTR)lParam);
		}break;
		case EMT_NC_LIST_SELECT:
			m_pFrame->m_wndNcListBar.SelectByEle((CCl_Ele*)lParam);break;
		case EMT_TRACE_GOTO:
			m_glView->TraceGoto((CCl_Ele*)lParam);
			break;
		case EMT_TRACE_STEP:
			m_glView->TraceStep();
			break;
		case EMT_REDRAW:
		{
			m_glView->Draw(EMT_REDRAW);
//			m_glView->m_bIsRuler = true;
//			m_glView->DrawRuler(m_glView->m_ptLastCursor,true); // ruler display test......
		}break;
		case EMT_SNAP:
		{
			int snap =(int)(INT_PTR)lParam;
			m_glView->ToolSnapHotKey(snap);
		}break;
		case EMT_ZOOM_EXT:
		{
			m_glView->ZoomExtend();
			m_glView->m_bIsRuler = true;
//			m_glView->DrawRuler(m_glView->m_ptLastCursor,true);  ruler display test......
		}break;
		case EMT_ZOOM_WINDOW_CEN:
		{
			CDPoint * pt = (CDPoint*)(lParam);
			CDPoint pt1,pt2;
			pt1 = *pt;
			pt2 = *pt;
			pt1 -= 0.2;
			pt2 += 0.2;
			m_glView->ZoomWindow(pt1,pt2);
			m_glView->m_bIsRuler = true;
		}break;
		case EMT_DONE_BREAK: // createdraw related
		{
			m_glView->RemoveCreateDraw();
		}break;
		case WIRE_DONE_BREAK: // createdraw related
		{
			m_glView->RemoveCreateWire();
		}break;
		case EXEC_CUT_INFO:
		{	
			m_glView->RemoveCreateWire();
			m_glView->ExecCutSummary();
		}break;

		case EMT_ZOOM_WINDOW_PRE:
		{
			m_glView->ZoomPrevious();
		}break;
		case EMT_ZOOM_WINDOW_RECT:
		{
			CDPoint pt1,pt2;
			REALRECT * rect;
			rect = (REALRECT*)(lParam);
			pt1.x = rect->left;
			pt1.y = rect->bottom;
			pt2.x = rect->right;
			pt2.y = rect->top;

			m_glView->ZoomWindow(pt1,pt2);
			m_glView->m_bIsRuler = true;
//			m_glView->DrawRuler(m_glView->m_ptLastCursor,true);  ruler display test......
		}break;
		case ITEM_MASK:
		{
			BOOL rt =(int)(INT_PTR)lParam;
			m_pFrame->SetItemMaskUI(rt);
		}break;
		case RE_COMMAND:
		{
			if(g_isRButton_Enter() == TRUE)
			{
				HWND hwnd = m_pFrame->m_wndMyBarView.m_ctrlMyBar.m_input.GetSafeHwnd();
				::SendMessage(hwnd, WM_CHAR, VK_RETURN, NULL);
			}
		}break;
	}
}


void CMyCAM2View::SetPrintRect(double x1,double y1,double x2,double y2) 
{
	double dx,dy;
	if(x1 < x2)
	{
		m_prtRect.left = x1;
		m_prtRect.right = x2;
	}
	else
	{
		m_prtRect.left = x2;
		m_prtRect.right = x1;
	}
	if(y1 < y2)
	{
		m_prtRect.bottom = y1;
		m_prtRect.top = y2;
	}
	else
	{
		m_prtRect.bottom = y2;
		m_prtRect.top = y1;
	}
	m_ptPrintCenter.x = (x2+x1) / 2;
	m_ptPrintCenter.y = (y2+y1) / 2;
	dx = fabs(x2-x1);
	dy = fabs(y2-y1);
	dx = m_dPrtSizeW / dx;
	dy = m_dPrtSizeH / dy;
	m_dPrtScale = __min(dx,dy);
	m_ptPrintCenter.z = m_dPrtScale;
}
void CMyCAM2View::OnSendMessageBox(WPARAM wParam, LPARAM lParam) 
{
	::SendMessage(m_hMsgDlg,0,0,0);
}
void CMyCAM2View::OnRunCommand(WPARAM wParam, LPARAM lParam) 
{
  TRACE("CMyCAM2View::OnRunCommand(wParam=%d, lParam=%d, pResult=xx\n", wParam, lParam);
	UINT nChar = wParam;
	bool rt = HideFloatToolBar();
	if(rt == true) return;
	if(m_glView->GetCreateDraw() == NULL)
	{
		switch((int)wParam)
		{
			case -1:
			{
				if(lParam == NULL) return;  // ??Ï∂îÍ?
				REALRECT * rect = (REALRECT*)lParam;
				m_ptPrintCenter.x = rect->right;
				m_ptPrintCenter.y = rect->top;
				m_ptPrintCenter.z = m_dPrtScale;
				m_prtRect.left = m_ptPrintCenter.x - (m_dPrtSizeW/2*m_dPrtScale);
				m_prtRect.right = m_ptPrintCenter.x + (m_dPrtSizeW/2*m_dPrtScale);
				m_prtRect.bottom = m_ptPrintCenter.y - (m_dPrtSizeH/2*m_dPrtScale);
				m_prtRect.top = m_ptPrintCenter.y + (m_dPrtSizeH/2*m_dPrtScale);
				OnPrint(NULL,NULL); 
//				DoFilePrint(); 
			}break;
			case -2:
			{
				if(lParam == NULL) return;  // ??Ï∂îÍ?
				REALRECT rect = *(REALRECT*)lParam;
				SetPrintRect(rect.left,rect.bottom,rect.right,rect.top);
				OnPrint(NULL,NULL); 
//				DoFilePrint(); 
			}break;
			case VK_ESCAPE:
					MessageBeep((WORD)-1);
			break;	
		}
	}
	CString  str;
	str = (LPCTSTR)(LPARAM)lParam;
	str.MakeUpper();
	int id = m_mapCommand[str];
	if(m_glView->GetCreateDraw() != NULL)
	{
		switch(m_mapCommand[str])
		{
			case ID_SEL_CLICK:
			case ID_SEL_COLOR:
			case ID_SEL_CHAIN:
			case ID_SEL_POLY:
			case ID_SEL_WINDOW:
			case ID_SEL_OVERLAP:
				OnToolSelect(m_mapCommand[str]);break;
			case ID_SNAP_END:
			case ID_SNAP_MID:
			case ID_SNAP_CEN:
			case ID_SNAP_TAN:
			case ID_SNAP_INT:
			case ID_SNAP_PER:
			case ID_SNAP_QRT:
			case ID_SNAP_NEAR:
				OnToolSnap(m_mapCommand[str]);break;
			case ID_MASK_LINE:
			case ID_MASK_CIRCLE:
			case ID_MASK_ARC:
			case ID_MASK_POINT:
			case ID_MASK_PLOYLINE:
			case ID_MASK_TEXT:
			case ID_MASK_DIM:
			case ID_MASK_SPLINE:
				OnItemMask(m_mapCommand[str]);break;
			default:
				m_glView->OnKeyDown(nChar);
				m_glView->ProcessInputs(nChar,(LPCTSTR)(LPARAM)lParam);
			break;
		}
	}
	else
	{
		if(str == "FINDLOCK")
		{
			CLockCheckDlg dlg;
			if(dlg.DoModal() == IDOK)
			{
				if(dlg.m_bok == TRUE)
					get_approve_Mycam2();
			}
		}
		else if(str == 'U')
			OnEditUndo();
		else if(str == 'R')
			OnEditRedo();
		else if((m_mapCommand[str] >= ID_DRAW_POINT) && (m_mapCommand[str] <= ID_SUPER_GEAR))
				OnToolCreateEntities(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_EDIT_FILLET) && (m_mapCommand[str] <= ID_EDIT_JOIN))
				OnToolTrim(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_EDIT_DUPLICATE) && (m_mapCommand[str] <= ID_DIVIDE_N))
				OnToolEdit(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_MISC_ORG) && (m_mapCommand[str] <= ID_DNC))
				OnToolMisc(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_W_LINK_START) && (m_mapCommand[str] <= ID_ELE_PROPERTY_CHANGE))
				OnToolWire(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_WIRE_CLEARALL) && (m_mapCommand[str] <= ID_DELETE_CL_ZOOM))
				OnToolWireEdit(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_SEL_CLICK) && (m_mapCommand[str] <= ID_SEL_OVERLAP))
				OnToolSelect(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_SNAP_END) && (m_mapCommand[str] <= ID_SNAP_NEAR))
				OnToolSnap(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_MASK_LINE) && (m_mapCommand[str] <= ID_MASK_SPLINE))
				OnItemMask(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_DIM_LINER) && (m_mapCommand[str] <= ID_DIM_UPDATE))
				OnToolDim(m_mapCommand[str]);
		else if((m_mapCommand[str] >= ID_INI_SET) && (m_mapCommand[str] <= ID_HIDE_EMT))
				On_Ini_Hide(m_mapCommand[str]);
		else
		{
			m_glView->OnKeyDown(nChar);
			m_glView->ProcessInputs(nChar,(LPCTSTR)(LPARAM)lParam);
		}
	}
	if(m_glView->GetCreateDraw() == NULL)
		m_noCreateno = 0;
}

void CMyCAM2View::OnSetZoomWindow(WPARAM wParam, LPARAM lParam) 
{
	CPoint *pt1,*pt2;
	pt1 = (CPoint*)wParam;
	pt2 = (CPoint*)lParam;
	GetDocument()->GetEntityArray()->DefCenterPt(NULL,(CPoint*)wParam,(CPoint*)lParam);
//	RedrawWindow();
	Invalidate();
}
void CMyCAM2View::OnSetColor()
{
	m_view.color = m_pFrame->GetColorButton()->GetColour();
/*	CString str;
	str.Format(_T("%d"),m_view.color);
	 m_pFrame->GetColorButton()->SetWindowText(str);
*/
}

void CMyCAM2View::OnExplode()
{
		WinExec("C:\\Program Files\\Internet Explorer\\IEXPLORE.EXE http://worldtek.co.kr",SW_SHOW);
}
void CMyCAM2View::OnRemoteSupport()
{
#ifndef _DEBUG
		WinExec("C:\\Program Files\\Internet Explorer\\IEXPLORE.EXE\
					http://367.co.kr/worldtek",SW_SHOW);
#else
	// Launch the built-in remote support popup (ngrok TCP screen share + files).
	if (g_pRemoteDlg && ::IsWindow(g_pRemoteDlg->GetSafeHwnd())) {
		g_pRemoteDlg->SetForegroundWindow();
		return;
	}
	g_pRemoteDlg = new CRemoteSupportDlg(this);
	if (g_pRemoteDlg->Create(CRemoteSupportDlg::IDD, this)) {
		g_pRemoteDlg->SetOwnerSlot(&g_pRemoteDlg);
		g_pRemoteDlg->ShowWindow(SW_SHOW);
	} else {
		delete g_pRemoteDlg;
		g_pRemoteDlg = NULL;
	}
#endif
}
void CMyCAM2View::OnDllUpdate()
{
	CDllUpdater::Run(this);
}

void CMyCAM2View::OnFileOpen_DXF()
{
//	wglMakeCurrent(GetGL_View()->m_hDC, GetGL_View()->m_hRC);
	GetDocument()->OnFileOpen_DXF();
//	::wglMakeCurrent(GetGL_View()->m_hDC,NULL);
}

void CMyCAM2View::OnEditRedo()
{
	// TODO: Add your command handler code here.
/*
	CDC * pDC;
	pDC = GetDC();
	GetDocument()->GetEntityArray()->m_pUndo->Redo(pDC,&m_view,GetDocument()->GetEntityArray());
	ReleaseDC(pDC);
*/
	m_glView->Redo();
}


void CMyCAM2View::OnEditUndo()
{
	// TODO: Add your command handler code here.
/*
	CDC * pDC;
	pDC = GetDC();
	GetDocument()->GetEntityArray()->m_pUndo->Undo(pDC,&m_view,GetDocument()->GetEntityArray());
	ReleaseDC(pDC);
*/
	m_glView->Undo();
}

void CMyCAM2View::OnUpdateEditUndo(CCmdUI *pCmdUI)
{
	// TODO: Add command update UI handler code here.
	GetDocument()->GetEntityArray()->m_pUndo->UpdateUndo(pCmdUI);
}


void CMyCAM2View::OnUpdateEditRedo(CCmdUI *pCmdUI)
{
	// TODO: Add command update UI handler code here.
	GetDocument()->GetEntityArray()->m_pUndo->UpdateRedo(pCmdUI);
}

/*
void CMyCAM2View::OnZoomWindow()
{
	// TODO: Add your command handler code here.
	m_pMyView->ToolMisc(ID_ZOOM_WINDOW);
}
void CMyCAM2View::OnZoomExt()
{
	// TODO: Add your command handler code here.
	m_pMyView->ZoomExtend();
}
*/

int CMyCAM2View::GetLayer()
{
	return GetDocument()->GetEntityArray()->GetLayer();
}

int CMyCAM2View::GetColor()
{
	return GetDocument()->GetEntityArray()->GetColor();
}

int CMyCAM2View::GetLineType()
{
	return GetDocument()->GetEntityArray()->GetLineType();
}

int CMyCAM2View::GetLineWidth()
{
	return (int)GetDocument()->GetEntityArray()->GetLineWidth();
}


LRESULT CMyCAM2View::OnGetLayerContents(WPARAM wParam, LPARAM lParam)
{
	SetDrawParam();
	SetEMTParam();
	switch((int)wParam)
	{
		case VIEW_MSG::SET_LAYERNAME:
		{
			 CStringArray* psaContents = (CStringArray*)lParam;
			 if (psaContents != NULL)
			 {
				 GetDocument()->GetLayerNameArray(psaContents);
			 }
		}break;
		case VIEW_MSG::GET_LAYER_NO:
		{
			 CWordArray* pNolay = (CWordArray*)lParam;
			 if (pNolay != NULL)
			 {
//				 int zz;
//				 zz = GetLineType();
				 pNolay->Add(GetLineType());
//				 zz = GetLineWidth();
				 pNolay->Add(GetLineWidth());
//				 zz = GetLayer();
				 pNolay->Add(GetLayer());
//				 zz = GetColor();
				 pNolay->Add(GetColor());
//				 SetLineType
			 }
		}break;
		case VIEW_MSG::SET_LINE_TYPE:
		{
			m_view.linetype = (int&)lParam;
//			GetDocument()->GetEntityArray()->SetLineTypeNo((int&)lParam);
		}break;
		case VIEW_MSG::SET_LINE_WIDTH:
		{
			m_view.linewidth = (int&)lParam;
//			GetDocument()->GetEntityArray()->SetLineWidthNo((int&)lParam);
		}break;
		case VIEW_MSG::SET_LAYER_NO:
		{
			m_view.layer = (int&)lParam;
			CDPoint ptOrg;
			ptOrg = GetDocument()->GetEntityArray()->GetAt(m_view.layer)->GetOriginPoint();
			m_view.Origin_X = ptOrg.x;
			m_view.Origin_Y = ptOrg.y;
			OnRuler(EMT_REDRAW,NULL);
		}break;
		case VIEW_MSG::CREATE_LAYER:
		{
//			HINSTANCE hInst =  AfxGetInstanceHandle();
		CImageSelBar& bar = ((CMyCAM2App*)AfxGetApp())->GetImageSelBar();

		GetDocument()->GetEntityArray()->LoadLayerDlg(&bar);
		::SendMessage(m_hWndView, WM_USER_RULER, EMT_REDRAW, NULL);
/*			CLayerDialog dlg(GetDocument()->GetEntityArray());
			if(dlg.DoModal() == IDOK)
			{
				int no = dlg.GetLayer();
				GetDocument()->GetEntityArray()->SetLayerNo(no);
			}
			Invalidate();
*/
		}break;
	}
 return 0;
}


void CMyCAM2View::WritePreviewBitmap(CFile *file)
{
	CMyCAM2Doc* pDoc = GetDocument();

	double ratio = 4;
	CDC *pDC = GetDC();
	CRect rect;
	GetClientRect(rect);
	
	CBitmap bitmap, *old;
	bitmap.CreateCompatibleBitmap(pDC, rect.right/(int)ratio, rect.bottom/(int)ratio);
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	old = memDC.SelectObject(&bitmap);
//	pDC->PatBlt(0, 0, rect.Width(), rect.Height(), BLACKNESS); clear screen
	memDC.PatBlt(0, 0, rect.right/(int)ratio, rect.bottom/(int)ratio, BLACKNESS);

	pDoc->GetEntityArray()->CreateEletoBMP(&memDC);
}


/*
1. ChildFrame access method
CMainFrame * pMainFrm = (CMainFrame*)AfxGetMainWnd();
CChildFrame * pChildFrm = (CChildFrame*)pMainFrm->GetActiveFrame();
 
CChildFrame * pChildFrm = ((CMainFrame*)AfxGetMainWnd())->GetActiveFrame();
 
2. Document access method
 
CMainFrame * pMainFrm = (CMainFrame*) AfxGetMainWnd();
CChildFrame * pChildFrm = (CChildFrame*)pMainFrm->GetActiveFrame();
CDoc * pDoc = (CDoc*) pChildFrm->GetActiveDocument();
 
CDoc * pDoc = (((CMainFrame*)AfxGetMainWnd())->GetActiveFrame())->GetActiveDocument();
 
3. View access method
 
CMainFrame * pMainFrm = (CMainFrame*) AfxGetMainWnd();
CChildFrame * pChildFrm = (CChildFrame*)pMainFrm->GetActiveFrame();
CView * pView = (CView*) pChildFrm->GetActiveView();
 
CView * pView = (((CMainFrame*)AfxGetMainWnd())->GetActiveFrame())->GetActiveView();
 
[Reference] how to use the MFC-MVC pattern
*/

void CMyCAM2View::OnIniSet()
{
	// TODO: Add your command handler code here.
	TCHAR ** pArr;
	pArr = g_GetStr_Array();
	CInitSetDlg dlg(g_GetWireSetInfor(),g_GetIniArray(),pArr);
	if(dlg.DoModal() == IDOK)
	{
		if(dlg.m_bSave)
		{
			g_SaveIni();
			ReplaceCommand(dlg.GetHotkeyGridCtrl());
			UINT rt = dlg.GetRegularSnapNo();
			GetViewProperty()->snap = rt << 16;
//			emtio_gSave();
		}
	}
}


void CMyCAM2View::OnUpdateIndicatorSnap(CCmdUI *pCmdUI)
{
	// TODO: Add command update UI handler code here.
	CString str;
	switch(m_view.snap)
	{
		case FIND_END:str.LoadString(ID_SNAP_END);break;
		case FIND_MID:str.LoadString(ID_SNAP_MID);break;
		case FIND_CEN:str.LoadString(ID_SNAP_CEN);break;
		case FIND_TAN:str.LoadString(ID_SNAP_TAN);break;
		case FIND_INT:str.LoadString(ID_SNAP_INT);break;
		case FIND_PER:str.LoadString(ID_SNAP_PER);break;
		case FIND_QRT:str.LoadString(ID_SNAP_QRT);break;
//		default:str.LoadString(ID_SNAP_FREE);break;
	}
	int i;
	i=str.Find(_T("\n"));
	str = str.Right(str.GetLength()-i);
	pCmdUI->SetText((LPCTSTR)str);
	pCmdUI->Enable(TRUE);
}


void CMyCAM2View::OnPrepareDC(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class.
	ASSERT_VALID(pDC);
	pDC->SetMapMode(MM_LOMETRIC);
	UNUSED(pDC); // unused in release builds

	// Default to one page printing if doc length not known
	if (pInfo != NULL)
		pInfo->m_bContinuePrinting =
			(pInfo->GetMaxPage() != 0xffff || (pInfo->m_nCurPage == 1));
	CView::OnPrepareDC(pDC, pInfo);
}

CRect CMyCAM2View::UserPage(CDC * pDC, float margin)
{
    // This function returns the area in device units to be used to
    // prints a page with a true boarder of "margin".
    //
    // You could use individual margins for each edge
    // and apply below as needed.
    //
    // Set Map Mode - We do not want device units
    // due to lack of consistency.
    // If you do not use TWIPS you will have to change
    // the scaling factor below.
    int OriginalMapMode = pDC->SetMapMode(MM_LOMETRIC);

    // Variable needed to store printer info.
    CSize PrintOffset,Physical,Printable;

    // This gets the Physical size of the page in Device Units
    Physical.cx = pDC->GetDeviceCaps(PHYSICALWIDTH);
    Physical.cy = pDC->GetDeviceCaps(PHYSICALHEIGHT);
    // convert to logical
    pDC->DPtoLP(&Physical);

    // This gets the offset of the printable area from the
    // top corner of the page in Device Units
    PrintOffset.cx = pDC->GetDeviceCaps(PHYSICALOFFSETX);
    PrintOffset.cy = pDC->GetDeviceCaps(PHYSICALOFFSETY);
    // convert to logical
    pDC->DPtoLP(&PrintOffset);

    // Set Page scale to TWIPS, Which is 1440 per inch,
    // Zero/Zero is the upper left corner
    // Get Printable Page Size (This is in MM!) so convert to twips.
    Printable.cx =  (int)((float)pDC->GetDeviceCaps(HORZSIZE));
    Printable.cy = (int)((float)pDC->GetDeviceCaps(VERTSIZE));

    // Positive X -> RIGHT
    // Positive Y -> UP
    // Ref Zero is upper left corner
    int inch = 1; // Scaling Factor Inches to TWIPS
    int Dx1, Dx2, Dy1, Dy2; // Distance printable area is from edge of paper
    Dx1 = PrintOffset.cx;
    Dy1 = PrintOffset.cy;
    // calculate remaining borders
    Dy2 = Physical.cy-Printable.cy-Dy1;
    Dx2 = Physical.cx-Printable.cx-Dx1;
    //
    // Define the User Area's location
    CRect PageArea;
    PageArea.left = (long)(margin*inch-Dx1);
    PageArea.right = (long)(Printable.cx-margin*inch+Dx2);
    PageArea.top = (int)-(margin*inch-Dy1); // My scale is inverted for y
    PageArea.bottom = (int)-(Printable.cy-margin*inch+Dy2);
    // now put back to device units to return to the program.
    pDC->LPtoDP(&PageArea);
    //
    // return
    return PageArea;
}

void CMyCAM2View::OnBeginPrinting(CDC *pDC, CPrintInfo* pInfo)
{
	// TODO: Add extra initialization before printing.
//    m_pPrintDC = GetDC();        // will have dimensions of the client area
	int th = (int)fabs(g_GetValueArr(g_ini_HT_TEXT_PRT));
	th *= 10;
	CString strFontName = _T("MS Sans Serif");
	m_PrinterFont.CreateFont(-th, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
															OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
															DEFAULT_PITCH | FF_DONTCARE, strFontName);

    m_pPrinterFontOld = pDC->SelectObject(&m_PrinterFont);
    m_CharSize = pDC->GetTextExtent(_T("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSATUVWXYZ"),52);
    m_CharSize.cx /= 52;

//		GetDocument()->GetEntityArray()->OnPrint(pDCPrt,&m_printInfo,&m_view,m_ptPrintCenter,m_prtRect);

    pInfo->SetMaxPage(1);
    pInfo->m_nCurPage = 1;                        // start printing at page# 1

}

void CMyCAM2View::OnEndPrinting(CDC * pDC, CPrintInfo *pInfo)
{
	// TODO: Add cleanup after printing.
		m_bIsMyPrinting = FALSE;
    pDC->SelectObject(m_pPrinterFontOld);
    DeleteObject(pDC);
    m_PrinterFont.DeleteObject();
//		m_glView->EndSetPrint();
		RemovePrinterDevice();
}


void CMyCAM2View::OnPrint(CDC* pDC, CPrintInfo* pInfo)
{
	// TODO: Add your specialized code here and/or call the base class.
	//m_ptPrintCenter,
	CDC * pDCPrt;
	pDCPrt = CDC::FromHandle(m_hPrinterDC);
	m_printInfo.m_bDirect = TRUE;


//	pDCPrt->SetMapMode(MM_LOMETRIC);
	pDCPrt->m_bPrinting = TRUE;
	OnPrepareDC(pDCPrt,&m_printInfo);
	pDCPrt->SetROP2(R2_COPYPEN);
//	pDCPrt->SetTextJustification(

	int nResult;
	nResult = StartDoc(m_hPrinterDC, &m_docinfo);

  int cx = pDCPrt->GetDeviceCaps(HORZRES);
  int cy = pDCPrt->GetDeviceCaps(VERTRES);
	m_printInfo.m_rectDraw.SetRect(0, 0, cx,cy);

   OnBeginPrinting(pDCPrt, &m_printInfo);                // Initialise printing

	if(m_pDevmodeWork->dmOrientation == DMORIENT_PORTRAIT)
	{
//    pDCPrt->SetViewportExt(2100,2970);
		pDCPrt->SetWindowOrg(0,m_pDevmodeWork->dmPaperLength);
	}
	else
	{
//    pDCPrt->SetViewportExt(2970,2100);
		pDCPrt->SetWindowOrg(0,m_pDevmodeWork->dmPaperWidth);
	}


//	CRect rect;
//	rect = UserPage(pDCPrt,0);
//	m_printInfo.m_rectDraw = rect;
//	m_printInfo.m_rectDraw.SetRect(rect.left, 
//												rect.top,rect.right,rect.bottom);
//	pDCPrt->DPtoLP(&m_printInfo.m_rectDraw);

	pDCPrt->DPtoLP(&m_printInfo.m_rectDraw);

	nResult = StartPage(m_hPrinterDC);
	if(nResult <= 0)
	{
		DeleteDC(m_hPrinterDC);
	  OnEndPrinting(pDCPrt, &m_printInfo);                // Initialise printing
		return;
	}
	GetDocument()->GetEntityArray()->OnPrint(pDCPrt,&m_printInfo,&m_view,m_ptPrintCenter,m_prtRect);
	nResult = EndPage(m_hPrinterDC);
	if(nResult <= 0)
	{
		DeleteDC(m_hPrinterDC);
	  OnEndPrinting(pDCPrt, &m_printInfo);      
		return;
	}

#if 0
	CClLinkList * pCL;
	pCL = GetDocument()->GetEntityArray()->GetAt(m_view.layer)->GetHeadCL();
	int size = pCL->GetSize();
	if(m_bNextPage || (size >= NO_MAX_PRINT_LINE))
	{
/*
		DEVMODE devmodeIn = {0};
		m_pDevmodeWork = NULL;
		m_pDevmodeWork = PrinterUtils::ChangePrinterProperties(m_strPrinterName, &devmodeIn, NULL);
		m_pDevmodeWork->dmOrientation = DMORIENT_PORTRAIT;
		pDCPrt->SetWindowOrg(0,m_pDevmodeWork->dmPaperLength);
		if( !PrinterUtils::SetPrinterSetting(m_strPrinterName, *m_pDevmodeWork) )
		{
			PRINT(_T("Can't set printer settings"));
		}
		else
		{
			PRINT(_T("SetPrinterSetting Ok"));
		}
*/
	m_pDevmodeWork->dmOrientation = DMORIENT_PORTRAIT;
		if( !PrinterUtils::SetPrinterSetting(m_strPrinterName, *m_pDevmodeWork) )
		{
			PRINT(_T("Can't set printer settings"));
		}
		else
		{
			PRINT(_T("SetPrinterSetting Ok"));
		}

	if(m_pDevmodeWork->dmOrientation == DMORIENT_PORTRAIT)
	{
		pDCPrt->SetWindowOrg(0,m_pDevmodeWork->dmPaperLength);
	}
	else
	{
		pDCPrt->SetWindowOrg(0,m_pDevmodeWork->dmPaperWidth);
	}

	m_printInfo.m_rectDraw.SetRect(0, 0, 
		pDCPrt->GetDeviceCaps(HORZRES), 	pDCPrt->GetDeviceCaps(VERTRES)) ;


	pDCPrt->DPtoLP(&m_printInfo.m_rectDraw);
	nResult = StartPage(m_hPrinterDC);
		if(nResult <= 0)
		{
			DeleteDC(m_hPrinterDC);
		  OnEndPrinting(pDCPrt, &m_printInfo);      
			return;
		}
		m_printInfo.m_nCurPage = 2;
		GetDocument()->GetEntityArray()->OnPrintStartPosition(pDCPrt,&m_printInfo,&m_view,m_ptPrintCenter,m_prtRect);

		nResult = EndPage(m_hPrinterDC);
		if(nResult <= 0)
		{
			DeleteDC(m_hPrinterDC);
		  OnEndPrinting(pDCPrt, &m_printInfo);      
			return;
		}
	}
#endif
	if( !PrinterUtils::SetPrinterSetting(m_strPrinterName, m_DevmodeOld) )
	{
		PRINT(_T("Can't set printer settings"));
	}
	else
	{
		PRINT(_T("SetPrinterSetting Ok"));
	}

	nResult = EndDoc(m_hPrinterDC);
	if(nResult <= 0)
	{
		DeleteDC(m_hPrinterDC);
	  OnEndPrinting(pDCPrt, &m_printInfo);      
		return;
	}
  OnEndPrinting(pDCPrt, &m_printInfo);      
//	CView::OnPrint(pDC, pInfo);
}

BOOL CMyCAM2View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default value
	//pInfo->m_bDirect = TRUE;

	ReloadPrintColor();
	return DoPreparePrinting(pInfo);
}

bool CMyCAM2View::DoPreparePrinting(CPrintInfo * pInfo)
{
	CWinApp *pApp = AfxGetApp();
	ASSERT(pInfo != NULL);
	ASSERT(pInfo->m_pPD != NULL);
	if (pInfo->m_pPD->m_pd.nMinPage > pInfo->m_pPD->m_pd.nMaxPage)
		pInfo->m_pPD->m_pd.nMaxPage = pInfo->m_pPD->m_pd.nMinPage;
	pInfo->m_pPD->m_pd.nFromPage = (WORD)pInfo->GetMinPage();
	pInfo->m_pPD->m_pd.nToPage = (WORD)pInfo->GetMaxPage();
	if (AfxGetApp()->DoPrintDialog(pInfo->m_pPD) != IDOK) return FALSE;
/*
PRINTDLG pd;
		pd = m_printInfo.m_pPD->m_pd;
    AfxGetApp()->GetPrinterDeviceDefaults(&pd);

    DEVMODE* devmode = (DEVMODE*)::GlobalLock(pd.hDevMode);
//		int zzz = devmode->dmOrientation;
//    devmode->dmOrientation = DMORIENT_LANDSCAPE;
//		m_printInfo.m_pPD->GetDevMode()->dmOrientation = DMORIENT_LANDSCAPE;


//		::ResetDC(m_hPrtdc, devmode);
//    ::GlobalUnlock(pd.hDevMode);

//		hMode = printInfo.m_pPD->m_pd.hDevMode;
		CDC dcPrint;
		dcPrint.Attach(m_printInfo.m_pPD->m_pd.hDC);  // attach printer dc
		::ResetDC(dcPrint, devmode);
//    ::GlobalUnlock(pd.hDevMode);
		dcPrint.m_bPrinting = TRUE;
		m_printInfo.m_rectDraw.SetRect(0, 0, dcPrint.GetDeviceCaps(HORZRES), dcPrint.GetDeviceCaps(VERTRES));
		dcPrint.DPtoLP(&m_printInfo.m_rectDraw);

		dcPrint.EndDoc();
		AfxGetMainWnd()->EnableWindow();    // enable main window
		OnEndPrinting(&dcPrint, &m_printInfo);    // clean up after printing
		dcPrint.Detach();   // will be cleaned up by CPrintInfo destructor
*/
   LPDEVMODE devmode = (DEVMODE*)::GlobalLock(pInfo->m_pPD->m_pd.hDevMode);
	CMyPrintSetDlg dlg(NULL,&m_printInfo,&devmode);
	if(dlg.DoModal() == IDOK)
	{
//		m_strlessRad = pApp->GetProfileString("PRINT", "LESSRAD", "2");
//		CWinApp *pApp = AfxGetApp();
//		CString str = theApp.GetDefaultPrinter();
		m_strlessRad = dlg.m_strlessRad;
		m_bIsPrtSmallrad = dlg.m_bDiaNo;
		m_nPrintArea = dlg.m_iArea;
		m_nEntity = dlg.m_iEntity;
		m_bPrtStart = dlg.m_bStart;
		m_bPrtCmt = dlg.m_bCmt;
		m_bPrtCutLng = dlg.m_bCutLng;
		m_bPrtRapidPath = dlg.m_bRapidDraw;
		m_bPrtRapidNumber = dlg.m_bRapirNumber;
		m_bNextPage = dlg.m_bNextPage;
		m_nPrtColor = dlg.m_iColor;
		m_nGroupInfo = dlg.m_nGroupInfo;
		m_nOrient = dlg.m_iOrient;
		m_bPrtArrow = dlg.m_bPrtArrow;
		m_dPrtScale = dlg.m_dPrtScale;

	}
	else
		return false;

		m_glView->BeginSetPrint(m_nPrintArea);
		m_glView->SetPrintPaperSize(m_prtRect.right,m_prtRect.top,m_dPrtScale);
		m_prtRect.left =0;
		m_prtRect.bottom = 0;
//		::SendMessage(m_hWndView,WM_USER_WINDOW,(WPARAM)0,(LPARAM)m_bIsMyPrinting);
	return true;
}



void CMyCAM2View::DoFilePrint() 
{
		// hDC must be set (did you remember to call DoPreparePrinting?)
		PRINTDLG pd;
		pd = m_printInfo.m_pPD->m_pd;
    AfxGetApp()->GetPrinterDeviceDefaults(&pd);

		ASSERT(m_printInfo.m_pPD->m_pd.hDC != NULL);

		// gather file to print to if print-to-file selected
		CString strOutput;
		if (m_printInfo.m_pPD->m_pd.Flags & PD_PRINTTOFILE)
		{
			// construct CFileDialog for browsing
			CString strDef(MAKEINTRESOURCE(AFX_IDS_PRINTDEFAULTEXT));
			CString strPrintDef(MAKEINTRESOURCE(AFX_IDS_PRINTDEFAULT));
			CString strFilter(MAKEINTRESOURCE(AFX_IDS_PRINTFILTER));
			CString strCaption(MAKEINTRESOURCE(AFX_IDS_PRINTCAPTION));
			CFileDialog dlg(FALSE, strDef, strPrintDef,	OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, strFilter);
			dlg.m_ofn.lpstrTitle = strCaption;
			if (dlg.DoModal() != IDOK) return;
			// set output device to resulting path name
			strOutput = dlg.GetPathName();
		}

		DOCINFO docInfo;
		memset(&docInfo, 0, sizeof(DOCINFO));
		docInfo.cbSize = sizeof(DOCINFO);
		docInfo.lpszDocName = _T("MyCAM2");
		CString strPortName;
		int nFormatID;
		if (strOutput.IsEmpty())
		{
			docInfo.lpszOutput = NULL;
//			strPortName = m_printInfo.m_pPD->GetPortName();
			nFormatID = AFX_IDS_PRINTONPORT;
		}
		else
		{
			docInfo.lpszOutput = strOutput;
			nFormatID = AFX_IDS_PRINTTOFILE;
		}
		// setup the printing DC
		// CPrintDialog
//		PRINTDLG pd;
		pd = m_printInfo.m_pPD->m_pd;
    AfxGetApp()->GetPrinterDeviceDefaults(&pd);

    DEVMODE* devmode = (DEVMODE*)::GlobalLock(pd.hDevMode);
//		int zzz = devmode->dmOrientation;
//    devmode->dmOrientation = DMORIENT_LANDSCAPE;
//		m_printInfo.m_pPD->GetDevMode()->dmOrientation = DMORIENT_LANDSCAPE;


//		::ResetDC(m_hPrtdc, devmode);
//    ::GlobalUnlock(pd.hDevMode);

//		hMode = printInfo.m_pPD->m_pd.hDevMode;
		CDC dcPrint;
		dcPrint.Attach(m_printInfo.m_pPD->m_pd.hDC);  // attach printer dc
		::ResetDC(dcPrint, devmode);
//    ::GlobalUnlock(pd.hDevMode);
		dcPrint.m_bPrinting = TRUE;
		m_printInfo.m_rectDraw.SetRect(0, 0, dcPrint.GetDeviceCaps(HORZRES), dcPrint.GetDeviceCaps(VERTRES));
		dcPrint.DPtoLP(&m_printInfo.m_rectDraw);
		
		OnBeginPrinting(&dcPrint, &m_printInfo);
		dcPrint.SetAbortProc(_GfxAbortProc);

		// disable main window while printing & init printing status dialog
		CString csFormat, cs, strTemp;
		AfxGetMainWnd()->EnableWindow(FALSE);

		// start document printing process
		if (dcPrint.StartDoc(&docInfo) == SP_ERROR)
		{
			// enable main window before proceeding
			AfxGetMainWnd()->EnableWindow(TRUE);

			// cleanup and show error message
			OnEndPrinting(&dcPrint, &m_printInfo);
			dcPrint.Detach();   // will be cleaned up by CPrintInfo destructor
			AfxMessageBox(AFX_IDP_FAILED_TO_START_PRINT);
			return;
		}

		// Guarantee values are in the valid range
		UINT nEndPage = m_printInfo.GetToPage();
		UINT nStartPage = m_printInfo.GetFromPage();

		if (nEndPage < m_printInfo.GetMinPage()) nEndPage = m_printInfo.GetMinPage();
		if (nEndPage > m_printInfo.GetMaxPage()) nEndPage = m_printInfo.GetMaxPage();
		if (nStartPage < m_printInfo.GetMinPage()) nStartPage = m_printInfo.GetMinPage();
		if (nStartPage > m_printInfo.GetMaxPage()) nStartPage = m_printInfo.GetMaxPage();
		int nStep = (nEndPage >= nStartPage) ? 1 : -1;
		nEndPage = (nEndPage == 0xffff) ? 0xffff : nEndPage + nStep;
		int iPageTot = abs(abs((long)nEndPage) - abs((long)nStartPage)), iPrintedPages = 0;

		// begin page printing loop
		DWORD dwStart = GetTickCount(), dTickPerPage = 0;

		bool bRectSet = false;
		BOOL bError = FALSE;
		for (m_printInfo.m_nCurPage = nStartPage; m_printInfo.m_nCurPage != nEndPage; m_printInfo.m_nCurPage += nStep)
		{

			OnPrepareDC(&dcPrint, &m_printInfo);
			
			// check for end of print
			if (!m_printInfo.m_bContinuePrinting) break;
			// write current page

			m_printInfo.m_rectDraw.SetRect(0, 0, dcPrint.GetDeviceCaps(HORZRES), dcPrint.GetDeviceCaps(VERTRES));
			dcPrint.DPtoLP(&m_printInfo.m_rectDraw);

			// attempt to start the current page
			if (dcPrint.StartPage() < 0)
			{
				bError = TRUE;
				break;
			}
			OnPrepareDC(&dcPrint, &m_printInfo);
			ASSERT(m_printInfo.m_bContinuePrinting);
			// page successfully started, so now render the page
			int is = dcPrint.SaveDC();
			OnPrint(&dcPrint, &m_printInfo);
			if (dcPrint.EndPage() < 0 || !_GfxAbortProc(dcPrint.m_hDC, 0))
			{
				bError = TRUE;
				break;
			}
			dcPrint.RestoreDC(is);
		}

		// cleanup document printing process
		if (!bError) dcPrint.EndDoc();
		else dcPrint.AbortDoc();
		AfxGetMainWnd()->EnableWindow();    // enable main window
		OnEndPrinting(&dcPrint, &m_printInfo);    // clean up after printing
		dcPrint.Detach();   // will be cleaned up by CPrintInfo destructor
//		m_bIsMyPrinting = FALSE;m_bIsRuler = TRUE;
//		IsPrintingEnd();
}
#include <winspool.h>
BOOL CMyCAM2View::GetPrinterDevice(LPTSTR pszPrinterName, HGLOBAL* phDevNames, HGLOBAL* phDevMode)
{
    // if NULL is passed, then assume we are setting app object's
    // devmode and devnames
    if (phDevMode == NULL || phDevNames == NULL)
        return FALSE;

    // Open printer
    HANDLE hPrinter;
    if (OpenPrinter(pszPrinterName, &hPrinter, NULL) == FALSE)
        return FALSE;

    // obtain PRINTER_INFO_2 structure and close printer
    DWORD dwBytesReturned, dwBytesNeeded;
		PRINTER_INFO_2* p2 ;
    GetPrinter(hPrinter, 2, NULL, 0, &dwBytesNeeded);
    p2 = (PRINTER_INFO_2*)GlobalAlloc(GPTR,
        dwBytesNeeded);
    if (GetPrinter(hPrinter, 2, (LPBYTE)p2, dwBytesNeeded,
       &dwBytesReturned) == 0) {
       GlobalFree(p2);
       ClosePrinter(hPrinter);
       return FALSE;
    }
    ClosePrinter(hPrinter);

    // Allocate a global handle for DEVMODE
    HGLOBAL  hDevMode = GlobalAlloc(GHND, sizeof(*p2->pDevMode) +
       p2->pDevMode->dmDriverExtra);
    ASSERT(hDevMode);
    DEVMODE* pDevMode = (DEVMODE*)GlobalLock(hDevMode);
    ASSERT(pDevMode);

    // copy DEVMODE data from PRINTER_INFO_2::pDevMode
    memcpy(pDevMode, p2->pDevMode, sizeof(*p2->pDevMode) +
       p2->pDevMode->dmDriverExtra);
    GlobalUnlock(hDevMode);

    // Compute size of DEVNAMES structure from PRINTER_INFO_2's data
    DWORD drvNameLen = lstrlen(p2->pDriverName)+1;  // driver name
    DWORD ptrNameLen = lstrlen(p2->pPrinterName)+1; // printer name
    DWORD porNameLen = lstrlen(p2->pPortName)+1;    // port name

    // Allocate a global handle big enough to hold DEVNAMES.
    HGLOBAL hDevNames = GlobalAlloc(GHND,
        sizeof(DEVNAMES) +
        (drvNameLen + ptrNameLen + porNameLen)*sizeof(TCHAR));
    ASSERT(hDevNames);
    DEVNAMES* pDevNames = (DEVNAMES*)GlobalLock(hDevNames);
    ASSERT(pDevNames);

    // Copy the DEVNAMES information from PRINTER_INFO_2
    // tcOffset = TCHAR Offset into structure
    int tcOffset = sizeof(DEVNAMES)/sizeof(TCHAR);
    ASSERT(sizeof(DEVNAMES) == tcOffset*sizeof(TCHAR));

    pDevNames->wDriverOffset = tcOffset;
    memcpy((LPTSTR)pDevNames + tcOffset, p2->pDriverName,
        drvNameLen*sizeof(TCHAR));
    tcOffset += drvNameLen;

    pDevNames->wDeviceOffset = tcOffset;
    memcpy((LPTSTR)pDevNames + tcOffset, p2->pPrinterName,
        ptrNameLen*sizeof(TCHAR));
    tcOffset += ptrNameLen;

    pDevNames->wOutputOffset = tcOffset;
    memcpy((LPTSTR)pDevNames + tcOffset, p2->pPortName,
        porNameLen*sizeof(TCHAR));
    pDevNames->wDefault = 0;

    GlobalUnlock(hDevNames);
    GlobalFree(p2);   // free PRINTER_INFO_2

    // set the new hDevMode and hDevNames
    *phDevMode = hDevMode;
    *phDevNames = hDevNames;
    return TRUE;
}


void CMyCAM2View::OnFilePrint()
{
	// TODO: Add your command handler code here.
	// FromHadle 

/*

	ASSERT(m_printInfo.m_pPD != NULL);    // must be set
	m_glView->RemoveCreateDraw();
	if (OnPreparePrinting(&m_printInfo))
		m_bIsMyPrinting = TRUE;
	else
		m_bIsMyPrinting = FALSE;
*/
//	m_glView->m_bIsMyPrinting = m_bIsMyPrinting;
	if(m_glView->GetCreateDraw() != NULL)
	{
			m_glView->RemoveCreateDraw();
	}

	CMyPrintSetDlg dlg(g_GetPrintColorData(),NULL,NULL);
	if(dlg.DoModal() == IDOK)
	{
		m_strlessRad = dlg.m_strlessRad;
		m_bIsPrtSmallrad = dlg.m_bDiaNo;
		m_nPrintArea = dlg.m_iArea;
		m_nEntity = dlg.m_iEntity;
		m_bPrtStart = dlg.m_bStart;
		m_bPrtCmt = dlg.m_bCmt;
		m_bPrtCutLng = dlg.m_bCutLng;
		m_bPrtRapidPath = dlg.m_bRapidDraw;
		m_bPrtRapidNumber = dlg.m_bRapirNumber;
		m_bNextPage = dlg.m_bNextPage;
		m_nGroupInfo = dlg.m_nGroupInfo;
		m_nPrtColor = dlg.m_iColor;
		m_nOrient = dlg.m_iOrient;
		m_bPrtArrow = dlg.m_bPrtArrow;
		m_bOutLine = dlg.m_bOutLine;
		m_dPrtScale = dlg.m_dPrtScale;

		DEVMODE devmodeIn = {0};
		m_pDevmodeWork = NULL;
		m_bIsMyPrinting = TRUE;
		m_strPrinterName = dlg.m_strPrinterName;
		m_pDevmodeWork = PrinterUtils::ChangePrinterProperties(m_strPrinterName, &devmodeIn, NULL);
		PrinterUtils::DevmodeCopy(*m_pDevmodeWork,m_DevmodeOld);

	
		if( !m_pDevmodeWork )
		{
			PRINT(_T("Can't get printer settings"));
			return;
		}


		if( m_pDevmodeWork->dmFields & DM_ORIENTATION )
		{
			if(dlg.m_iOrient == 0)
			{
				m_pDevmodeWork->dmOrientation = DMORIENT_PORTRAIT;
				m_dPrtSizeH = m_pDevmodeWork->dmPaperLength * SCALE_PRINT;
				m_dPrtSizeW =m_pDevmodeWork->dmPaperWidth * SCALE_PRINT;
			}
			else
			{
				m_pDevmodeWork->dmOrientation = DMORIENT_LANDSCAPE;
				m_dPrtSizeH = m_pDevmodeWork->dmPaperWidth * SCALE_PRINT;
				m_dPrtSizeW =m_pDevmodeWork->dmPaperLength * SCALE_PRINT;
			}

			m_glView->BeginSetPrint(m_nPrintArea);
			m_glView->SetPrintPaperSize(m_dPrtSizeW,m_dPrtSizeH,m_dPrtScale);
			memset(&m_prtRect,0,sizeof(m_prtRect));
			m_pDevmodeWork->dmFields |= DM_ORIENTATION;
		}
		if( m_pDevmodeWork->dmFields & DM_COLOR )
		{
			if(dlg.m_iColor == 0)
				m_pDevmodeWork->dmColor = DMCOLOR_COLOR;
			else
				m_pDevmodeWork->dmColor = DMCOLOR_MONOCHROME;

			m_pDevmodeWork->dmFields |= DM_COLOR;
		}

		if( !PrinterUtils::SetPrinterSetting(m_strPrinterName, *m_pDevmodeWork) )
		{
			PRINT(_T("Can't set printer settings"));
		}
		else
		{
			PRINT(_T("SetPrinterSetting Ok"));
		}



		/*
		HANDLE hPrinter;
		LPDEVMODE pDevMode;
		DWORD dwNeeded, dwRet;

		if(!OpenPrinter(dlg.m_strPrinterName.GetBuffer(), &hPrinter, NULL))
			return;

		dwNeeded = DocumentProperties(NULL,
			hPrinter,
			dlg.m_strPrinterName.GetBuffer(),
			NULL,
			NULL,
			0);
		pDevMode = (LPDEVMODE)malloc(dwNeeded);

		dwRet = DocumentProperties(NULL,
			hPrinter,
			dlg.m_strPrinterName.GetBuffer(),
			pDevMode,
			NULL,
			DM_OUT_BUFFER);

		if(dwRet != IDOK)
		{
			free(pDevMode);
			ClosePrinter(hPrinter);
			return;
		}

		if(pDevMode->dmFields & DM_ORIENTATION)
		{
			if(dlg.m_nDirection == 0)
				pDevMode->dmOrientation = DMORIENT_PORTRAIT;
			else
				pDevMode->dmOrientation = DMORIENT_LANDSCAPE;

			pDevMode->dmFields |= DM_ORIENTATION;
		}

		if(pDevMode->dmFields & DM_COLOR)
		{
			if(dlg.m_nColor == 0)
				pDevMode->dmColor = DMCOLOR_COLOR;
			else
				pDevMode->dmColor = DMCOLOR_MONOCHROME;

			pDevMode->dmFields |= DM_COLOR;
		}

		dwRet = DocumentProperties(NULL,
			hPrinter,
			dlg.m_strPrinterName.GetBuffer(),
			pDevMode,
			pDevMode,
			DM_IN_BUFFER | DM_OUT_BUFFER);

		ClosePrinter(hPrinter);

		if(dwRet != IDOK)
		{
			free(pDevMode);
			return;
		}

		free(pDevMode);
		*/

		m_hPrinterDC = CreateDC(_T("WINSPOOL"), dlg.m_strPrinterName.GetBuffer(), NULL, NULL);

		if(m_hPrinterDC)
		{
//			int nResult;
//			int nXPage, nYPage;

			m_docinfo.cbSize = sizeof(DOCINFO);
			m_docinfo.lpszDocName = _T("MyCAM");
			m_docinfo.lpszOutput = NULL;
			m_docinfo.lpszDatatype = NULL;
			m_docinfo.fwType = 0;
#if 0
			m_pPrintDC = CDC::FromHandle(m_hPrinterDC);
			CPoint pt;
			pt = m_pPrintDC->GetWindowOrg();
			if(m_pDevmodeWork->dmOrientation == DMORIENT_PORTRAIT)
				m_pPrintDC->SetWindowOrg(0,m_pDevmodeWork->dmPaperLength);
			else
				m_pPrintDC->SetWindowOrg(0,m_pDevmodeWork->dmPaperWidth);
			pt = m_pPrintDC->GetWindowOrg();

			nResult = StartDoc(hPrinterDC, &doc);
			if(nResult <= 0)
			{
				DeleteDC(hPrinterDC);
				return;
			}

			nResult = StartPage(hPrinterDC);
			if(nResult <= 0)
			{
				DeleteDC(hPrinterDC);
				return;
			}

			nXPage = GetDeviceCaps(hPrinterDC, HORZRES);
			nYPage = GetDeviceCaps(hPrinterDC, VERTRES);

			nXPage /= 2;
			nYPage /= 2;

			HFONT hFont, hOldFont;

			int nHeight = -MulDiv(50, GetDeviceCaps(hPrinterDC, LOGPIXELSY), 72);

			hFont = CreateFont(nHeight, 0, 0, 0, 0, 0, 0, 0, DEFAULT_CHARSET, 0,
                0, 0, VARIABLE_PITCH | FF_ROMAN, _T("ÔøΩÔøΩÔøΩÔøΩ"));
            hOldFont = (HFONT)SelectObject(hPrinterDC, hFont);

			DrawText(hPrinterDC, _T("ÔøΩÔøΩÔøΩÔøΩ"), -1, CRect(nXPage - 50, nYPage - 50, 100, 100), DT_CENTER | DT_VCENTER | DT_SINGLELINE);

			nResult = EndPage(hPrinterDC);
			if(nResult <= 0)
			{
				SelectObject(hPrinterDC, hOldFont);
				DeleteObject(hFont);

				DeleteDC(hPrinterDC);
				return;
			}

			nResult = StartPage(hPrinterDC);
			if(nResult <= 0)
			{
				SelectObject(hPrinterDC, hOldFont);
				DeleteObject(hFont);

				DeleteDC(hPrinterDC);
				return;
			}

			DrawText(hPrinterDC, _T("TEST"), -1, CRect(nXPage - 50, nYPage - 50, 100, 100), DT_CENTER | DT_VCENTER | DT_SINGLELINE);

			SelectObject(hPrinterDC, hOldFont);
			DeleteObject(hFont);

			nResult = EndPage(hPrinterDC);
			if(nResult <= 0)
			{
				DeleteDC(hPrinterDC);
				return;
			}

			nResult = EndDoc(hPrinterDC);
			if(nResult <= 0)
			{
				DeleteDC(hPrinterDC);
				return;
			}
#endif
		}
	}
}


void CMyCAM2View::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call the base class.

	CView::OnLButtonUp(nFlags, point);
}


void CMyCAM2View::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{
	// TODO: Add your specialized code here and/or call the base class.
/*
	POSITION pos = GetDocument()->GetFirstViewPosition();
	while(pos != NULL)
	{
		CMyCAM2View* view = (CMyCAM2View*) GetDocument()->GetNextView(pos);
		view->GetglView()->Refresh();
	}
*/
	CView::OnUpdate(pSender, lHint, pHint);
}


void CMyCAM2View::OnViewIso()
{
	// TODO: Add your command handler code here.
	m_glView->AxonView();
}


void CMyCAM2View::OnViewTop()
{
	// TODO: Add your command handler code here.
	m_glView->TopView();
}


void CMyCAM2View::OnViewFront()
{
	// TODO: Add your command handler code here.
	m_glView->FrontView();
}


void CMyCAM2View::OnViewLeft()
{
	// TODO: Add your command handler code here.
	m_glView->LeftView();
}


void CMyCAM2View::OnViewRight()
{
	// TODO: Add your command handler code here.
	m_glView->RightView();
}


void CMyCAM2View::OnViewBottom()
{
	// TODO: Add your command handler code here.
	m_glView->BottomView();
}

void CMyCAM2View::OnAutosaveTimer(WPARAM wParam, LPARAM lParam)
{
 /*
		CFileFind CFF;
    if(CFF.FindFile(gm_autosaveDirectory.GetBuffer(1))==FALSE) 
    {
        if(CreateDirectory(gm_autosaveDirectory.GetBuffer(1), 
                                 NULL) ==0) //create directory
        {
            //an error has occured, process the error here
        }

    }

    // document name and your autosave extension
    CString  fname = (gm_autosaveDirectory + 
          "\\"+GetDocument()->GetTitle()+".MBK"); 
    if(m_autosave_names.size() > 0)  //delete old file
    {
        if(CFF.FindFile((*m_autosave_names.begin()))==TRUE)
        {
            if(::DeleteFile(((*m_autosave_names.begin()))) == 0)
            {
                //an error has occured, process the error here if you want
                //however, if the file simply does not exist, 
                //that is fine, ignore the error and continue
            }
        }
        // remove the old filename from the vector
        m_autosave_names.erase(m_autosave_names.begin());
    }
    m_autosave_names.push_back(fname); //add the new filename to the vector

    //call store function
    GetDocument()->StoreAutoRecoveryInformation(fname);
*/
}

