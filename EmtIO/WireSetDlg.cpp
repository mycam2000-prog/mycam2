// WireSetDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WireSetDlg.h"

#include "global.h"
#include "..\Interface\vc\drawingdef.h"
#include "..\Interface\vc\colors.h"
#include "EjectpinDlg.h"
#include "../mydraw/OffsetDataDlg.h"
#include "WireColorCnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWireSetDlg dialog


CWireSetDlg::CWireSetDlg(CWireSetInfor * pOrigin,CWireData * pData,CString sName, int iMode, int nClose,CWnd* pParent/*=NULL*/)
	: CDialogEx(CWireSetDlg::IDD, pParent),m_pInforOrg(pOrigin), m_pWireData(pData),m_sName(sName),m_iMode(iMode),m_nClose(nClose)
{
	//{{AFX_DATA_INIT(CWireSetDlg)
	m_dPause = 0.0;
	m_Path = m_nThread = 1;
	m_bCoreless = FALSE;
	m_dCoreStep = 0.3f;
	m_dCoreTotal = 0.0;
	m_dCoreTol = 0.0;
	m_bAppRotate = FALSE;
	m_Offset = -1;
	m_szPauseCode = _T("");
	m_nRad_InOut_Method = -1;
	m_s2ndEle = _T("");
	m_s3rdEle = _T("");
	m_bReturnHome = FALSE;
	m_nSqcType = -1;
	m_bSplit = FALSE;
	m_nCutoffApp = 0;
	m_bApp2nd = FALSE;
	m_bUnderCut = FALSE;
	//}}AFX_DATA_INIT
	//	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	//	CRect rect;
	//	m_grid.Create(rect,this,IDR_WIREAPP);
	m_grid.RegisterWindowClass(g_hInstanceEmt);
	m_dDist_Off = 0.0;
	m_dDist_Join = 0.0;
	m_Ht_Z1 = 0.0;
	m_Ht_Z2 = 0.0;
	m_Ht_Z5 = 0.0;
	m_nCodeBefor_Rct = 0;
	m_nThread = 0;
	m_bPause = 0;
	m_bMouse = m_bApply = TRUE;
	m_pChild = NULL;

	g_GetWireSetInfor()->Copy_Condition(m_pInforOrg);

	m_dHt_PD = 0.0;
	m_dLngBrg = 0.0;
	//  m_Ht_Land = 0.0;
	memset(&m_noCutData,0,sizeof(NO_CUT));
	m_stLand = _T("");
	m_stClearance = _T("");
	m_szComment = _T("");
}

//CWireSetDlg::~CWireSetDlg()
//{
//}

void CWireSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWireSetDlg)
	DDX_Control(pDX, IDC_COMBO_CUTNO, m_nComboCutNo);
	DDX_Control(pDX, IDC_COMBO_WIREINFO_THICK, m_nComboThick);
	DDX_Control(pDX, IDC_COMBO_WIREINFO_MACH, m_nComboMach);
	DDX_Control(pDX, IDC_COMBO_WIREINFO_MATRIAL, m_nComboMatrial);
	DDX_Text(pDX, IDC_PAUSE, m_dPause);
	DDV_MinMaxDouble(pDX, m_dPause, 0., 1000.);
	DDX_Radio(pDX, IDC_R_ONEWAY0, m_Path);
	DDX_Radio(pDX, IDC_CODE_BEFORE, m_nCodeBefor_Rct);
	DDX_Check(pDX, IDC_CHK_CORELESS, m_bCoreless);
	DDX_Text(pDX, IDC_EDT_STEP, m_dCoreStep);
	DDX_Text(pDX, IDC_EDT_TOTALOFF, m_dCoreTotal);
	DDX_Text(pDX, IDC_EDT_TOL, m_dCoreTol);
	DDX_Radio(pDX, IDC_AP_LEFT, m_Offset);
	DDX_Text(pDX, IDC_PRINT_CMT, m_szPauseCode);
	DDX_Radio(pDX, IDC_RAD_APP_PER0, m_nRad_InOut_Method);
	DDX_Text(pDX, IDC_EDT_APP_ELE2, m_s2ndEle);
	DDX_Text(pDX, IDC_EDT_APP_ELE3, m_s3rdEle);
	DDX_Text(pDX, IDC_LNG_2ND, m_slng2ndEle);
	DDX_Text(pDX, IDC_LNG_3RD, m_slng3rdEle);
	DDX_Check(pDX, IDC_CHK_RTN_HOME, m_bReturnHome);
	DDX_Radio(pDX, IDC_RAD_SQCALL_0, m_nSqcType);
	DDX_Check(pDX, IDC_CHK_SPLIT, m_bSplit);
	DDX_Radio(pDX, IDC_CHK_CUTOFF, m_nCutoffApp);
	DDX_Check(pDX, IDC_APP_2ND, m_bApp2nd);
	DDX_Check(pDX, IDC_CHK_UNDERCUT, m_bUnderCut);
	//	DDX_Check(pDX, IDC_APP_ANGLE, m_bAppAngle);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CHK_PUNCH_START, m_bPunchStart);
	DDX_Check(pDX, IDC_CHK_BRIDGE, m_bBridgeEnd);
	DDX_Check(pDX, IDC_CHK_PUNCH_OFFSET, m_bApplyOff);
	DDX_Text(pDX, IDC_PN_JOINDIST, m_dDist_Join);
	DDX_Text(pDX, IDC_PN_OFFSET, m_dDist_Off);
	DDX_Text(pDX, IDC_HEIGHT_Z1, m_Ht_Z1);
	DDX_Text(pDX, IDC_HEIGHT_Z2, m_Ht_Z2);
	DDX_Text(pDX, IDC_HEIGHT_Z5, m_Ht_Z5);
	DDX_Radio(pDX, IDC_THREAD_0, m_nThread);
	DDX_Check(pDX, IDC_WIRESET_SAVE, m_bSave);
	DDX_Check(pDX, IDC_APP_PAUSE, m_bPause);
	DDX_Check(pDX, IDC_CHK_PUNCH_ZERO, m_bReturn_Zero);
	//	DDX_Text(pDX, IDC_HEIGHT_Z3, m_dHt_PD);
	DDX_Text(pDX, IDC_LNG_M_BRG, m_dLngBrg);
	//  DDX_Text(pDX, IDC_HEIGHT_LAND, m_Ht_Land);
	DDX_Text(pDX, IDC_HEIGHT_LAND, m_stLand);
	DDX_Text(pDX, IDC_WIRE_CLEARANCE, m_stClearance);
	DDX_Text(pDX, IDC_WIRE_COMMENT, m_szComment);

	DDX_GridControl(pDX, IDC_WIRE_GRID, m_grid);

}


BEGIN_MESSAGE_MAP(CWireSetDlg, CDialogEx)
	//{{AFX_MSG_MAP(CWireSetDlg)
	ON_WM_KILLFOCUS()
	ON_BN_CLICKED(IDC_APP_PAUSE, OnSetPause)
	ON_BN_CLICKED(IDC_CHK_PUNCH_START, OnPunchStart)
	ON_BN_CLICKED(IDC_CHK_PUNCH_OFFSET, OnPunchOffset)
	ON_BN_CLICKED(IDC_CHK_PUNCH_ZERO, OnPunchNormalZero)
	ON_BN_CLICKED(IDC_CHK_CORELESS, OnChkCoreless)
	ON_BN_CLICKED(IDC_CHK_RTN_HOME, OnReturnHome)
	ON_BN_CLICKED(IDC_CHK_UNDERCUT, OnUnderCut)
	ON_BN_CLICKED(IDC_CHK_RVS_OFF, OnBtnOffsetRevsers)

	ON_BN_CLICKED(IDC_CHK_SPLIT, OnSplitPunch)
	ON_WM_PAINT()
	ON_CBN_SELCHANGE(IDC_COLOR_BTN, OnSetColor)
	ON_CBN_SELCHANGE(IDC_COMBO_WIREINFO_MACH, OnSelchangeComboWireinfoMach)
	ON_CBN_SELCHANGE(IDC_COMBO_WIREINFO_THICK, OnSelchangeComboWireinfoThick)
	ON_CBN_SELCHANGE(IDC_COMBO_WIREINFO_MATRIAL, &CWireSetDlg::OnSelchangeComboWireinfoMatrial)
	ON_CBN_SELCHANGE(IDC_COMBO_CUTNO, OnSelchangeComboCutno)
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_BTN_APPRYCND, OnBtnApprycnd)
	ON_BN_CLICKED(IDC_EJECTPIN_LOAD, OnBtnLoadEjectPinDlg)
	ON_BN_CLICKED(IDC_APP_2ND, OnApp2nd)
	ON_BN_CLICKED(IDC_BTN_LOAD1ST, OnBtnLoad1st)

	ON_CONTROL_RANGE(BN_CLICKED, IDC_AP_LEFT, IDC_AP_RIGHT, OnAppLeft)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_CODE_BEFORE, IDC_CODE_BEFORE3, OnReturn_BeforeHome)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_THREAD_0, IDC_THREAD_3, OnThreadType)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RAD_SQCALL_0, IDC_RAD_SQCALL_3, OnClickedRadSqcall)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RAD_APP_PER0, IDC_RAD_APP_PER1, OnEdge_Per)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_R_ONEWAY0, IDC_R_ONEWAY5, OnPath)
	ON_WM_WINDOWPOSCHANGING()
	ON_MESSAGE(WM_APP_SET_CUT_MODE, OnSetMode)
	ON_WM_WINDOWPOSCHANGED()
	//}}AFX_MSG_MAP
	ON_EN_KILLFOCUS(IDC_HEIGHT_Z1, &CWireSetDlg::OnKillfocusHeightZ1)
	ON_EN_KILLFOCUS(IDC_LNG_M_BRG, &CWireSetDlg::OnKillfocusLngMBrg)
	ON_BN_CLICKED(IDC_CHK_RVS_OFF2, &CWireSetDlg::OnClickedApplyOffset)
	ON_BN_CLICKED(IDC_CHK_RVS_OFF3, &CWireSetDlg::OnClickedLoadOffset)
	ON_BN_CLICKED(IDC_CHG_COLOR_BNT, &CWireSetDlg::OnClickedChgColorBnt)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWireSetDlg message handlers

BOOL CWireSetDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE )
		{
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return TRUE;
		}
/*		else if((pMsg->wParam >= 0x31) || (pMsg->wParam <= 0x39))
		{
			int no = pMsg->wParam-0x31;
			m_nComboCutNo.SetCurSel(no);
			OnSelchangeComboCutno();
			return TRUE;
		}
*/
	}
	return CDialog::PreTranslateMessage(pMsg);
}


void CWireSetDlg::SetGridData() 
{
	UpdateData(FALSE);
}


/*
void CWireSetDlg::OnInitDialogButton() 
{
  CWnd* pWnd;
	m_grid.m_iMode = m_iMode;
	if(m_iMode == 2)
	{
		GetDlgItem(IDC_AP_LEFT)->EnableWindow(FALSE);
		GetDlgItem(IDC_AP_RIGHT)->EnableWindow(FALSE);
//	  pWnd = GetDlgItem(IDC_BTN_APPRYCND);
//		pWnd->EnableWindow(FALSE);
		
	}

	if(m_bCoreless)
	{
		pWnd = GetDlgItem(IDC_EDT_TOTALOFF);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_EDT_STEP);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_EDT_TOL);
		pWnd->EnableWindow(TRUE);

		if((m_Path == PATH_PUNCH) || (m_Path == PATH_AUTO_ONE) || (m_Path == PATH_AUTO_ZIGZAG))
		{
			m_Path = 0;
			UpdateData(FALSE);
		}
		m_pInforOrg->SetCorelessCut(TRUE);
		m_pInforOrg->SetPathType(m_Path);
	}
	else
	{
		pWnd = GetDlgItem(IDC_EDT_TOTALOFF);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_STEP);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_TOL);
		pWnd->EnableWindow(FALSE);
		m_pInforOrg->SetCorelessCut(FALSE);
	}
	if(!m_bApp2nd)
	{
		GetDlgItem(IDC_EDT_APP_ELE2)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDT_APP_ELE3)->EnableWindow(FALSE);
		GetDlgItem(IDC_LNG_2ND)->EnableWindow(FALSE);
		GetDlgItem(IDC_LNG_3RD)->EnableWindow(FALSE);
	}
}
*/
/*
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

const UINT uiImageSelBarId		= AFX_IDW_CONTROLBAR_FIRST + 50;


BOOL CWireSetDlg::CreateImageSelBar()
{
	CImageSelBar& bar = GetImageSelBar();

	// create image selection bar
	if (!bar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | CBRS_NOALIGN | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_FIXED, CRect(0,0,0,0), uiImageSelBarId) ||
		!bar.LoadBitmap(IDB_IMAGESEL) ||
		!bar.SetButtons(imageSel, sizeof(imageSel)/sizeof(UINT)))
	{
		TRACE0("Failed to create image selection bar\n");
		return FALSE;
	}

	bar.SetWindowText(_T("Select"));
	bar.EnableDocking(0);
	bar.SetColumns(4);

	return TRUE;
}
*/
BOOL CWireSetDlg::InitGridSet()
{
	CString str;
	if(m_pWireData)
	{
		double ang;
		ang = m_pWireData->GetTaperAngle(0,TRUE);
		ang = m_pInforOrg->GetTaperAngle(0,TRUE);
		m_noOldMach = m_pWireData->GetMachineNo();
		m_noOldCut = m_pWireData->GetCutNo();
		m_noOldCut++;
		m_noOldMatrial = m_pWireData->GetMatrialNo();
		m_nOldThick = m_pWireData->GetThickNo();

		m_noMach = m_noOldMach;
		m_noMatrial = m_noOldMatrial;
		m_noThick = m_nOldThick;
		m_noCut = m_noOldCut;

		m_pInforOrg->SetMachineNo(m_noOldMach);
		m_pInforOrg->SetMatrialNo(m_noOldMatrial);
		m_pInforOrg->SetThickNo(m_nOldThick);
		m_pInforOrg->SetCuttingNo(m_noOldCut);
//		m_pBackup = new CWireData();
//		m_pBackup->SetData(NULL);
		m_pWireData->ReleaceData(m_pInforOrg);
		ang = m_pInforOrg->GetTaperAngle(0,TRUE);

		m_Ht_Z1 = m_pInforOrg->GetTaperHt();
		m_Ht_Z2 = m_pInforOrg->GetEDMHt();
		m_Ht_Z5 = m_pInforOrg->GetTaperEndHt();
		m_dHt_PD = m_pInforOrg->GetHtProduct();
		m_stLand = m_pInforOrg->GetLandHeight_Str();
		m_stClearance = m_pInforOrg->GetClearance_Str();
		m_szComment = m_pInforOrg->GetComment();
		m_inwFileName = m_pWireData->GetMachineName();
	}
	else
	{
		m_inwFileName = g_GetArrCharName(NO_INW_FILENAME);
		m_noMach = m_pInforOrg->GetMachineNo(WIRE_LOAD_MACH);
		m_noMatrial = m_pInforOrg->GetMatrialNo();
		m_noThick = m_pInforOrg->GetThickNo();
		m_dHt_PD = g_GetIniHT_Product();
		m_Ht_Z1 = g_GetIniHT_Taper_Z1();
		m_Ht_Z2 = g_GetIniHT_Taper_Z2();
		m_Ht_Z5 = g_GetIniHt_Taper_Z5();
		if(g_isLandGlobal() == TRUE)
		{
			m_stLand = *g_Get_Height_Land();
//			g_DoubleToStr(2,(),&m_stLand);
			m_stClearance = m_pInforOrg->GetClearance_Str();
		}
		else
		{
			m_stLand = m_pInforOrg->GetLandHeight_Str();
			m_stClearance = m_pInforOrg->GetClearance_Str();
		}
		m_szComment = m_pInforOrg->GetComment();
	}
	m_grid.m_pWireInfor = m_pInforOrg;
	SetHeaderData();
	if((m_color < 0) || (m_color > MAX_COLOR))
	{
		m_color = ResetColor(m_color);
	}
//	strMach = pApp->GetProfileString("WIRE_PARAM_SET", "MACH_NAME",

	CWinApp *pApp = AfxGetApp();
	CString strMach,sName;

	int nPos = 0;
// 기계명을 등록 한다

	SetComboThickData();
	SetComboMachineData();
	SetComboMatrialData();

	m_nComboMatrial.SetCurSel(m_noMatrial);
	m_nComboThick.SetCurSel(m_noThick);
	m_nComboMach.SetCurSel(m_noMach);
	m_nComboCutNo.SetCurSel(m_Repeat-1);

	CString strnew,sztype;
	if(m_nClose == CLOSE_CUT)
		sztype = _T("Close Type");
	else
		sztype = _T("Open Type");
	strnew.Format(_T("%s-%s-(%s)"),sztype,m_nameTitle,m_inwFileName);
	SetWindowText(strnew);
	// TODO: Add extra initialization here
//	CDialog::OnInitDialog();
/*
	CBitmap bm;
	bm.LoadBitmap(MAKEINTRESOURCE(IDB_SYMBOL));
	m_ImageList.Add(&bm, (COLORREF)0xFFFFFF);
	m_grid.SetImageList(&m_ImageList);
	m_combo.SetImageList(&m_ImageList);
*/

//	m_grid.m_pWireInfor = m_pInforOrg;
	m_grid.SetEditable(TRUE);
	m_grid.SetListMode(FALSE);
	m_grid.EnableDragAndDrop(TRUE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid.SetFont(&font);
//	m_grid.SetTextBkColor(G_arrRGB[15]);
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	try {
		m_grid.SetRowCount(MAX_ROW_GRID+MAX_ROW_GRID_2-GRID_NOT_USED+1);
		m_grid.SetColumnCount(MAX_COLUMN_GRID+1);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

//  DWORD dwTextStyle = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

	// fill rows/cols with text
	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
	item.strText.Format(_T("No"));
	m_grid.SetColumnWidth(0,90);
	m_grid.SetItem(&item);
	//
  CString strarr;
	strarr.LoadString(IDS_MESSAGE_188);
	CString stri;

//	const char *headers[MAX_ROW_GRID-1] = strarr;
	int i,j;
	for(i = 0; i < MAX_ROW_GRID+MAX_ROW_GRID_2-GRID_NOT_USED+1; i++)
	{
		item.col = 0;
		item.row = i+1;
		j = strarr.Find(_T(","));
		if(j < 0)
		{
			stri = strarr;
			strarr.Empty();
		}
		else
		{
			stri = strarr.Left(j);
			strarr = strarr.Mid(j+1);
		}
//		item.strText.Format(_T("%s"), stri);
		item.strText.Format(_T("%s"), stri);
		m_grid.SetItem(&item);
	}

//	m_grid.Redraw();
	for(int no = 0; no < m_pInforOrg->GetCutNoGrid(); no++)
	{
		item.col = no+1;
		item.row = 0;
		item.crBkClr = RGB(0,255,0);
//		item.strText.Format(_T("%d"), no+1);
		item.strText.Format(_T("%d"), no+1);
		m_grid.SetColumnWidth(no+1,45);
		m_grid.SetItem(&item);
	}

	m_grid.SetRowHeight(3,20);
	m_strRepeat.Format(_T("%d"),m_Repeat);
//	m_grid.SetDisableColor(m_pInforOrg->GetCutNoGrid());
	return TRUE;
}
BOOL CWireSetDlg::OnInitDialog() 
{
	CDialogEx::OnInitDialog();

	// initialize the tooltip
	m_ColorButton.SubclassDlgItem (IDC_COLOR_BTN, this);
	CString str;
	m_ImageList.Create(MAKEINTRESOURCE(IDB_WIRE_APP), 32, 1, (COLORREF)0xFFFFFF);
	m_grid.SetImageList(&m_ImageList);

	GetWindowText(m_nameTitle);
	if(InitGridSet() == FALSE)
		return FALSE;

	Reset_GUI();
	m_grid.Redraw();
//	BOOL rt;
//	rt = m_ColorButton.Create(_T("xxx"),WS_CHILD|WS_VISIBLE,itemRect,this,IDC_COLOR_BTN);
	if(!InitChildWnd())
	{
		return FALSE;
	}
	if(m_pWireData != NULL)
	{
		CString str;
		str = m_pWireData->GetMachineName();
		m_pChild->SetCchangeList(str);
//		OnSetMode(OVERWRITE_CND,(LPARAM)&str);
//			g_SetArrCharName(NO_INW_FILENAME,NULL);
//			g_SetArrCharName
	}


  UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWireSetDlg::InitChildWnd()
{
	if (m_pChild != NULL)
	{
		m_pChild->DestroyWindow();
		m_pChild = NULL;
	}

	m_pChild = new CWireChildDlg;
	if(!m_pChild->Create(CWireChildDlg::IDD, this))
	{
		delete m_pChild;
		m_pChild = NULL;
		return FALSE;
	}
	m_pChild->m_pCutName = m_pInforOrg->m_pCutName;
	m_pChild->SetListBox(m_Repeat);
	m_pChild->SetSelectItem(m_Repeat,m_noMatrial,m_noThick);

	AdjustChildWndPos();

// 	m_pChild->ShowWindow(SW_SHOW);
	return TRUE;
}

CString  CWireSetDlg::FilterMachineName(int no,CString str)
{
	int ii;
	CString szTemp;
	if(str.IsEmpty() == true)
		szTemp.Format(_T("None-%d"),no);
	else
	{
		ii = str.ReverseFind('\\');
		str = str.Mid(ii+1);
		ii = str.ReverseFind('.');
		szTemp = str.Left(ii);
	}
	return szTemp;
}

void CWireSetDlg::SetComboMatrialData()
{
	CWinApp *pApp = AfxGetApp();
	CString sMode;
	CString strMach,sName;
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MATRIAL_NAME"),
		 _T("Matr-0,Matr-1,Matr-2,Matr-3,Matr-4,"));

	int i,nPos,nIndex;
	m_nComboMatrial.ResetContent();
	for(i = 0; i < MAX_SUB_MATRIAL_NO; i++)
	{
		nPos = strMach.Find(',',0);
		if(nPos < 0) break;
		sName = strMach.Left(nPos);
		nIndex = m_nComboMatrial.AddString(strMach.Left(nPos));
		strMach.Delete(0,nPos+1);
	}
}

void CWireSetDlg::SetComboMachineData()
{
	CString sMode;
	CString strMach;

	m_nComboMach.ResetContent();
	for(int i=0; i < NO_MACHINE_NO; i++)
	{
		strMach = g_GetName_Post(i);
		strMach = FilterMachineName(i+1,strMach);
		m_nComboMach.AddString(strMach);
	}

/*
	CWinApp *pApp = AfxGetApp();
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_1"),_T("None"));
	strMach = FilterMachineName(1,strMach);
	m_nComboMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_2"),_T("None"));
	strMach = FilterMachineName(2,strMach);
	m_nComboMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_3"),_T("None"));
	strMach = FilterMachineName(3,strMach);
	m_nComboMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_4"),_T("None"));
	strMach = FilterMachineName(4,strMach);
	m_nComboMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_5"),_T("None"));
	strMach = FilterMachineName(5,strMach);
	m_nComboMach.AddString(strMach);
*/
}

void CWireSetDlg::SetComboThickData()
{
// 두께명을 입력한다
	CString sMode;
	CString strMach,sName;

	CWinApp *pApp = AfxGetApp();
	sMode.Format(_T("%d"),m_pInforOrg->GetMatrialNo());
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), sMode,
		 _T("T-0,T-1,T-2,T-3,T-4,T-5,T-6,T-7,T-8,T-9,"));

	m_nComboThick.ResetContent();
	int i,nPos,nIndex;
	for(i = 0; i < MAX_SUB_THICKE_NO; i++)
	{
		nPos = strMach.Find(',',0);
		if(nPos < 0) break;
		sName = strMach.Left(nPos);
		nIndex = m_nComboThick.AddString(strMach.Left(nPos));
		strMach.Delete(0,nPos+1);
	}
}


void CWireSetDlg::SetColumn(int nRow)
{
	int i;
	double val;
	for(i = 0; i < m_pInforOrg->GetCutNoGrid(); i++)
	{
		val = m_pInforOrg->GetGridData(i,nRow);
		m_grid.SetCell(i+1,nRow+1,val);
	}
}


/*
void CWireSetDlg::OnUpdateRepeat() 
{
	UpdateData(TRUE);
	int i = atoi(m_strRepeat);
	if((i > 0) && (i < 10))
		m_Repeat = i;
	else if( i == 10)
	{
		if(m_bCoreless || (m_Path == PATH_PUNCH))
			m_Repeat = 9;
		else 
			m_Repeat = 10;
	}

//	CreateRow(m_Repeat);
	if(m_Offset == TURN_LEFT)
		OnAppLeft();
	else
		OnAppRight();
	Reset();
}
*/


void CWireSetDlg::Reset_GUI(BOOL bRedraw) 
{
	UpdateData(TRUE);
//	int noff,nmode;
	OnSetPause();
	AutoCutBotton();
	CorelessBotton(m_bCoreless);
	OnApp2nd();

	GetDlgItem(IDC_PN_OFFSET)->EnableWindow(m_bApplyOff);
	GetDlgItem(IDC_PN_JOINDIST)->EnableWindow(m_bApplyOff);

	m_color = m_pInforOrg->GetColor();
	GetColorButton()->SetColour(m_color);
	CString str;
	str.Format(_T("%d"),m_color);
	GetColorButton()->SetWindowText(str);
//	if(bRedraw == TRUE)
	return;
}

void CWireSetDlg::OnPathAutoZigzag() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	m_Repeat = m_pInforOrg->GetCuttingNo();
	if(m_bCoreless)
	{
		m_bCoreless = FALSE;
		UpdateData(FALSE);
		OnChkCoreless();
	}

//	OnPathOneway();

//	m_Repeat = m_pInforOrg->GetCuttingNo();
	m_pInforOrg->AdjustAutoZigZagType(TRUE,TRUE);
	m_grid.Redraw();
	return;
}

void CWireSetDlg::OnPathAutoOneway() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	m_Repeat = m_pInforOrg->GetCuttingNo();
//	OnPathOneway();
//	m_pInforOrg->AdjustOnewayType(m_nClose,FALSE);
	m_pInforOrg->AdjustAutoOnewayType(m_nClose,FALSE);
	m_grid.Redraw();
//	Reset_GUI();
//	m_nSqcType = 1;
	return;
}

void CWireSetDlg::OnPathOneway() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_pInforOrg->AdjustOnewayType(-1,-1);
	m_grid.Redraw();
	m_Repeat = m_pInforOrg->GetCuttingNo();

	return;
}

void CWireSetDlg::OnPathZigzag() 
{
	// TODO: Add your control notification handler code here
//	OnPathOneway();
	UpdateData(TRUE);
	m_pInforOrg->AdjustZigZagType(m_nClose,FALSE);
	m_grid.Redraw();
//	SetRow();
//	m_grid.RedrawRow(WIRE_GRID_OFFSET);
	return;
}

void CWireSetDlg::OnRZigzagrest() 
{
	// TODO: Add your control notification handler code here
 	UpdateData(TRUE);
	if(m_bCoreless)
	{
		m_bCoreless = FALSE;
		UpdateData(FALSE);
		OnChkCoreless();
	}
//	m_pInforOrg->SetCorelessCut(FALSE);
//	OnChkCoreless();
	m_Repeat = m_pInforOrg->GetCutNoGrid();
//	OnPathZigzag();

	m_pInforOrg->SetLengthBridge(m_dLngBrg);
	m_pInforOrg->AdjustPunchType(m_nClose,TRUE);
//	SetRow();
	m_grid.Redraw();
	UpdateData(FALSE);
}

void CWireSetDlg::AutoCutBotton() 
{
	BOOL bOn;
	BOOL bPun = FALSE;
	switch(m_Path)
	{
		case PATH_ONE_WAY:
		case PATH_ZIGZAG:
			bOn = TRUE;
			break;
		case PATH_PUNCH:
			bOn = FALSE;
			bPun = TRUE;
			break;
		case PATH_PUNCH_JOIN:
		case PATH_AUTO_ONE:
		case PATH_AUTO_ZIGZAG:
		{
			bOn = FALSE;
		}break;
	}

	GetDlgItem(IDC_CHK_PUNCH_START)->EnableWindow(bPun);
	GetDlgItem(IDC_CHK_BRIDGE)->EnableWindow(bPun);
	GetDlgItem(IDC_CHK_PUNCH_ZERO)->EnableWindow(bPun);
	GetDlgItem(IDC_CHK_PUNCH_OFFSET)->EnableWindow(bPun);
	GetDlgItem(IDC_PN_OFFSET)->EnableWindow(bPun);
	GetDlgItem(IDC_PN_JOINDIST)->EnableWindow(bPun);

	GetDlgItem(IDC_EDT_TOTALOFF)->EnableWindow(bOn);
	GetDlgItem(IDC_EDT_STEP)->EnableWindow(bOn);
	GetDlgItem(IDC_EDT_TOL)->EnableWindow(bOn);
	GetDlgItem(IDC_CHK_CORELESS)->EnableWindow(bOn);
}

void CWireSetDlg::CorelessBotton(BOOL bOn) 
{
	BOOL bOff;
	bOff = bOn ^ 1;
	if(bOn)
	{
		if(m_Path > PATH_ZIGZAG)
		{
			m_Path = 0;
			UpdateData(FALSE);
			m_pInforOrg->SetPathType(m_Path);
		}
	}

	GetDlgItem(IDC_R_ONEWAY2)->EnableWindow(bOff);
	GetDlgItem(IDC_R_ONEWAY3)->EnableWindow(bOff);
	GetDlgItem(IDC_R_ONEWAY4)->EnableWindow(bOff);
	GetDlgItem(IDC_R_ONEWAY5)->EnableWindow(bOff);

	GetDlgItem(IDC_EDT_TOTALOFF)->EnableWindow(bOn);
	GetDlgItem(IDC_EDT_STEP)->EnableWindow(bOn);
	GetDlgItem(IDC_EDT_TOL)->EnableWindow(bOn);
}

void CWireSetDlg::OnChkCoreless() 
{
	// TODO: Add your control notification handler code here
	if(m_bCoreless == TRUE)
			m_pInforOrg->PullGridData(1);
	UpdateData(TRUE);

	CorelessBotton(m_bCoreless);

	m_pInforOrg->SetCorelessCut(m_bCoreless);
	m_pInforOrg->AdjustCoreless(m_nClose,TRUE);
	m_grid.Redraw();
//	m_grid.AutoSize();
//	m_grid.Invalidate();
}


void CWireSetDlg::OnKillfocusRestDist2() 
{
	// TODO: Add your control notification handler code here
/*		UpdateData(TRUE);
		if((m_Path != 0) && (m_dRest_Dist_2 == 0.))
		{
			CString str = MAKEINTRESOURCE(IDS_MESSAGE_146);
			AfxMessageBox(str);
	    m_dRest_Dist_2 = 1;
			UpdateData(FALSE);
			CWnd* pWnd = GetDlgItem(IDC_REST_DIST_2);
			pWnd->SetFocus();
		}
*/
}



void CWireSetDlg::Reset() 
{
	UpdateData(TRUE);
	if(m_bCoreless)
	{
		OnChkCoreless();
		return;
	}

	switch(m_Path)
	{
		case PATH_ONE_WAY:
			OnPathOneway();break;
		case PATH_ZIGZAG:
			OnPathZigzag();break;
		case PATH_PUNCH:
			OnRZigzagrest();break;
		case PATH_AUTO_ONE:
			OnPathAutoOneway();break;
		case PATH_AUTO_ZIGZAG:
		{
			OnPathZigzag();
			OnPathAutoZigzag();
		}break;
	}
	UpdateData(FALSE);
}

void CWireSetDlg::OnAppLeft(UINT nID) 
{
	// TODO: Add your control notification handler code here
	int oldoff = nID - IDC_AP_LEFT;
	if(m_Offset == oldoff)
	{
		return;
	}
	m_Offset = oldoff;
	UpdateData(TRUE);
	m_pInforOrg->SetTurnType(m_Offset);
	switch(m_Path)
	{
		case PATH_ONE_WAY:
		{
			m_pInforOrg->AdjustOnewayType(TRUE,0);
		}break;
//			m_pInforOrg->ResetOnewayType();break;
		case PATH_ZIGZAG:
			m_pInforOrg->AdjustZigZagType(TRUE,0);break;
		case PATH_PUNCH_JOIN:
			m_pInforOrg->AdjustZigZagType(m_nClose,FALSE);break;
		case PATH_PUNCH:
			m_pInforOrg->AdjustPunchType(TRUE,FALSE);break;
		case PATH_AUTO_ONE:
			m_pInforOrg->AdjustAutoOnewayType(TRUE,FALSE);break;
		case PATH_AUTO_ZIGZAG:
			m_pInforOrg->AdjustAutoZigZagType(TRUE,FALSE);break;
	}
	m_pInforOrg->ReverseTaperAngle();
	m_grid.Redraw();
}

void CWireSetDlg::OnBtnOffsetRevsers() 
{
	m_pInforOrg->ReverseOffset();
	m_grid.Redraw();
}

void CWireSetDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	// TODO: Add your message handler code here
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
	
	// Do not call CDialog::OnPaint() for painting messages
}

int CWireSetDlg::ResetColor(COLORREF color)
{
	return g_RGB2ColorNo(color);
}

void CWireSetDlg::HeadUpdate()
{
	UpdateData(TRUE);

	m_pInforOrg->SetPathType(m_Path);	
	m_pInforOrg->SetThreadType(m_noMach,m_nThread);	
	m_pInforOrg->SetTurnType(m_Offset);	

	m_pInforOrg->SetElec2ndCondition(m_s2ndEle);
	m_pInforOrg->SetElec3rdCondition(m_s3rdEle);
	m_pInforOrg->SetLength2ndCondition(m_slng2ndEle);
	m_pInforOrg->SetLength3rdCondition(m_slng3rdEle);

	m_pInforOrg->SetElePauseCondition(m_szPauseCode);
//	m_pInforOrg->SetCodeBefor_Rct(m_nCodeBefor_Rct);
	m_pInforOrg->SetTaperHt(m_Ht_Z1);
	m_pInforOrg->SetEDMHt(m_Ht_Z2);
	m_pInforOrg->SetTaperEndHt(m_Ht_Z5);
	m_pInforOrg->SetLandHeight_Str(m_stLand);
	m_pInforOrg->SetClearance_Str(m_stClearance);
	m_pInforOrg->SetComment(m_szComment);
	m_pInforOrg->SetHtProduct(m_dHt_PD);
	m_pInforOrg->SetLengthBridge(m_dLngBrg);

	g_Set_Taper_Z1(m_Ht_Z1);
	g_Set_Taper_Z2(m_Ht_Z2);
	g_Set_Taper_Z5(m_Ht_Z5);
	g_Set_HT_Product(m_dHt_PD);

	if(g_isLandGlobal() == TRUE)
		g_Set_Height_Land(&m_stLand);

	m_pInforOrg->SetPauseLength(m_dPause);
	m_pInforOrg->SetCoreTotalLength(m_dCoreTotal);
	m_pInforOrg->SetCoreTolerance(m_dCoreTol);
	m_pInforOrg->SetCoreStepLength(m_dCoreStep);

	m_pInforOrg->SetPunchNormal_Zero(m_bReturn_Zero);
	m_pInforOrg->SetPause(m_bPause);
	m_pInforOrg->SetCorelessCut(m_bCoreless);
	m_pInforOrg->SetApp2nd(m_bApp2nd);
	m_pInforOrg->SetUnderCutRecover(m_bUnderCut);	
	m_pInforOrg->SetColor(m_color);	
	m_pInforOrg->SetCoreTolerance(m_dCoreTol);	
//	m_pInforOrg->SetCirclePlusRad(m_dRadPlus);	
	m_pInforOrg->SetReturnHome(m_bReturnHome);	
	m_pInforOrg->SetCutoffApp(m_nCutoffApp);	
	m_pInforOrg->SetApp2nd(m_bApp2nd);	
	m_pInforOrg->SetPunchStartPoint(m_bPunchStart);	
	m_pInforOrg->SetPunchBrideEnd(m_bBridgeEnd);	
	m_pInforOrg->SetPunchApplyOffset(m_bApplyOff);	
	m_pInforOrg->SetLengthPunchOffsetDist(m_dDist_Off);
	m_pInforOrg->SetLengthPunchJoinDist(m_dDist_Join);
//	m_pInforOrg->ISetApproachAngle(m_bAppAngle);	
	m_pInforOrg->SetAppEdgeType(m_nRad_InOut_Method);
	m_pInforOrg->SetSequenceMode(m_nSqcType);
	m_pInforOrg->SetSplitLayer(m_bSplit);
	m_pInforOrg->SetCoreTotalLength(m_dCoreTotal);
//	m_pInforOrg->SetCoreStepLength(m_dCoreStep);
	g_GetWireSetInfor()->SetMachineNo(m_nComboMach.GetCurSel());
	g_GetWireSetInfor()->SetThickNo(m_nComboThick.GetCurSel());
	g_GetWireSetInfor()->SetMatrialNo(m_nComboMatrial.GetCurSel());
	g_GetWireSetInfor()->SetCuttingNo(m_nComboCutNo.GetCurSel()+1);
}

void CWireSetDlg::SetHeaderData() 
{

////펀치 이상이때 횟수 1로한다.
//	if(m_Path >= PATH_PUNCH)
//		m_Repeat--;
	m_Path = m_pInforOrg->GetPathType();	
	m_nThread = m_pInforOrg->GetThreadType(m_noMach);	
	m_Offset = m_pInforOrg->GetTurnType();	
	m_bApp2nd = m_pInforOrg->IsApp2nd();
	m_bCoreless = m_pInforOrg->IsCorelessCut();
	m_Repeat = m_pInforOrg->GetCuttingNo(TRUE);	
	m_bApp2nd = m_pInforOrg->IsApp2nd();
	m_dPause = m_pInforOrg->GetPauseLength();	
	m_bUnderCut = m_pInforOrg->IsUnderCutRecover();	
	m_color = m_pInforOrg->GetColor();	
	m_dCoreTol = m_pInforOrg->GetCoreTolerance();	
	m_dRadPlus = m_pInforOrg->GetCirclePlusRad();	
	m_bReturnHome = m_pInforOrg->IsReturnHome();	
	m_nCutoffApp = m_pInforOrg->IsCutoffApp();	
	m_bApp2nd = m_pInforOrg->IsApp2nd();	
	m_bPause = m_pInforOrg->IsPause();	
	m_bPunchStart = m_pInforOrg->IsPunchStartPoint();	
	m_bBridgeEnd = m_pInforOrg->IsPunchBrideEnd();	
	
	m_bApplyOff = m_pInforOrg->IsPunchApplyOffset();	
	m_dDist_Off = m_pInforOrg->GetLengthPunchOffsetDist();
	m_dDist_Join = m_pInforOrg->GetLengthPunchJoinDist();
	m_bReturn_Zero = m_pInforOrg->IsPunchNormal_Zero();
	m_nRad_InOut_Method = m_pInforOrg->GetAppEdgeType();
	m_nSqcType = m_pInforOrg->GetSequenceMode();
	m_bSplit = m_pInforOrg->IsSplitLayer();
	m_szPauseCode = m_pInforOrg->GetElePauseCondition();
	m_nCodeBefor_Rct = m_pInforOrg->GetCodeBefor_Rct();
	m_dCoreTotal = m_pInforOrg->GetCoreTotalLength();
	m_dCoreStep = m_pInforOrg->GetCoreStepLength();

	if(g_isLandGlobal() == FALSE)
	{
		m_stLand = m_pInforOrg->GetLandHeight_Str();
	}

	m_stClearance = m_pInforOrg->GetClearance_Str();
	m_szComment = m_pInforOrg->GetComment();
	m_s2ndEle = m_pInforOrg->GetElec2ndCondition();
	m_s3rdEle = m_pInforOrg->GetElec3rdCondition();
	m_slng2ndEle = m_pInforOrg->GetLength2ndCondition();
	m_slng3rdEle = m_pInforOrg->GetLength3rdCondition();

	m_dLngBrg = m_pInforOrg->GetLengthBridge();
	UpdateData(FALSE);
}


void CWireSetDlg::SelchangeMachineGrid(int nRow)
{
	SetHeaderData();
	m_pChild->SetSelectItem(m_Repeat,m_noMatrial,m_noThick);
	Reset_GUI(FALSE);
	OnSetColor();
	m_grid.Redraw();
}

void CWireSetDlg::OnSelchangeComboCutno() 
{
	// TODO: Add your control notification handler code here
	m_pInforOrg->SetListNumber(m_Repeat-1,m_noMatrial,m_noThick);
	HeadUpdate();
	m_Repeat = m_nComboCutNo.GetCurSel();

	m_Repeat++;
	m_pInforOrg->GetListNumber(m_Repeat-1,m_noMatrial,m_noThick);
	m_pInforOrg->SetCuttingNo(m_Repeat);
	m_pInforOrg->SetMatrialNo(m_noMatrial);
	m_pInforOrg->SetThickNo(m_noThick);
	SelchangeMachineGrid(m_Repeat);


	UpdateData(FALSE);
}

void CWireSetDlg::OnSelchangeComboWireinfoMach() 
{
	// TODO: Add your control notification handler code here
	HeadUpdate();
	m_noMach = m_nComboMach.GetCurSel();
	m_pInforOrg->SetMachineNo(m_noMach);
	SelchangeMachineGrid(m_Repeat);
}

void CWireSetDlg::OnSelchangeComboWireinfoMatrial()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	HeadUpdate();
	m_noMatrial = m_nComboMatrial.GetCurSel();
	m_pInforOrg->SetMatrialNo(m_noMatrial);
	SelchangeMachineGrid(m_Repeat);
}


void CWireSetDlg::OnSelchangeComboWireinfoThick() 
{
	// TODO: Add your control notification handler code here
	m_noThick = m_nComboThick.GetCurSel();
	HeadUpdate();
	m_noThick = m_nComboThick.GetCurSel();
	m_pInforOrg->SetThickNo(m_noThick);
	SelchangeMachineGrid(m_Repeat);
}

void CWireSetDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CWireSetDlg::OnChkApprotate() 
{
	// TODO: Add your control notification handler code here
	for(int i = 0; i < m_pInforOrg->GetCutNoGrid(); i++)
	{
	}
	return;
}

void CWireSetDlg::OnBtnApprycnd() 
{
	// TODO: Add your control notification handler code here
	OnPath(m_Path);
	return;
	UpdateData(TRUE);
	if(m_Path == PATH_ONE_WAY)
	{
		OnPathOneway();
		m_pInforOrg->AdjustOnewayType(m_nClose,TRUE);
//		m_pInforOrg->Set_Zero_OverCut();
	}
	else if(m_Path == PATH_ZIGZAG)
	{
		OnPathZigzag();
//		m_pInforOrg->Set_Zero_OverCut();
//		m_pInforOrg->AdjustZigZagType(m_nClose,TRUE);
	}
	else if(m_Path == PATH_PUNCH)
	{
		OnRZigzagrest();
//		m_pInforOrg->AdjustPunchType(m_nClose,TRUE);
	}
	else if((m_Path == PATH_AUTO_ONE) || (m_Path == PATH_AUTO_ZIGZAG))
	{
		m_pInforOrg->AdjustAutoOnewayType(m_nClose,TRUE);
		if(m_pInforOrg->GetApproachType(0) >= APPROACH_TYPE_HALF)
			m_pInforOrg->AdjustAutoHalfType(m_nClose,FALSE);
//		m_pInforOrg->Set_Zero_OverCut();
	}

	if(m_bCoreless)
		m_pInforOrg->AdjustCoreless(m_nClose,FALSE);

	for(int i = 1; i < m_pInforOrg->GetCutNoGrid(); i++)
	{
			m_grid.SetCell(WIRE_GRID_APP_EXT_LNG,i,m_pInforOrg->GetAppExtLength(i-1));
			m_grid.SetCell(WIRE_GRID_RCT_EXT_LNG,i,m_pInforOrg->GetRctExtLengthtext(i-1));

			m_grid.SetCell(WIRE_GRID_APP_EXT_LNG+1,i,m_pInforOrg->GetAppNorLength(i-1));
			m_grid.SetCell(WIRE_GRID_RCT_EXT_LNG+1,i,m_pInforOrg->GetRctNorLength(i-1));
	}
//	m_grid.SetDisableColor(m_pInforOrg->GetCuttingNo());
	m_grid.Redraw();

//	Reset_GUI(TRUE);
//	Reset();
	UpdateData(FALSE);
	
}

void CWireSetDlg::OnApp2nd() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	GetDlgItem(IDC_EDT_APP_ELE2)->EnableWindow(m_bApp2nd);
	GetDlgItem(IDC_EDT_APP_ELE3)->EnableWindow(m_bApp2nd);
	GetDlgItem(IDC_LNG_2ND)->EnableWindow(m_bApp2nd);
	GetDlgItem(IDC_LNG_3RD)->EnableWindow(m_bApp2nd);
	m_pInforOrg->SetApp2nd(m_bApp2nd);
}


void CWireSetDlg::OnBtnLoadEjectPinDlg() 
{
	UpdateData(TRUE);
	if(m_pInforOrg->IsEjectPin_CutMode() != NO_EJECT_NO)
	{
		m_pInforOrg->SetTaperHt(m_Ht_Z1);
		m_pInforOrg->SetTaperEndHt(m_Ht_Z5);
		CEjectPinDlg dlg(m_pWireData,m_pInforOrg);
		if(dlg.DoModal() == IDOK)
		{
			m_bMouse = dlg.m_bMouse;
			m_bApply = dlg.m_bApply;
			m_Ht_Z1 = m_Ht_Z2 = dlg.m_dAngle_ht;
			m_Ht_Z5 = dlg.m_dAngle;
			if(m_pWireData)
			{
				m_pInforOrg->SetEjectAngle_0(m_pWireData->GetEjectAngle_0());
				m_pInforOrg->SetEjectAppClearance(m_pWireData->GetEjectAppClearance());
				m_pInforOrg->SetEjectSideClearance(m_pWireData->GetEjectSideClearance());
				m_pInforOrg->SetEjectLandClearance(m_pWireData->GetEjectLandClearance());
				m_pInforOrg->SetEject_lng_Pause(m_pWireData->GetEject_lng_Pause());
				m_pInforOrg->SetEjectLength_Land(m_pWireData->GetEjectLength_Land());
				m_pInforOrg->SetTaperHt(m_pWireData->GetTaperHt());
				m_pInforOrg->SetTaperEndHt(m_pWireData->GetTaperEndHt());
				m_pInforOrg->SetEjectMode(m_pWireData->GetEjectMode());
				m_pInforOrg->SetEjectPin_LandApp(m_pWireData->GetEjectPin_LandApp());
			}
	//		BOOL bAppRvs = dlg.m_bAppRvs;
	/*		int cnt = m_pInforOrg->GetCuttingNo();
			for(int i=0;i < cnt; i++)
			{
				if(m_pInforOrg->GetEjectCut_Mode(i) != 0)
				{
					m_pInforOrg->SetAppExtLength(i,_T("0"));
					m_pInforOrg->SetRctExtLength(i,_T("0.2"));
				}
				else
				{
					m_pInforOrg->SetAppExtLength(i,_T("0"));
					m_pInforOrg->SetRctExtLength(i,_T("0"));
				}
			}
	*/
		}
		m_grid.Redraw();
		UpdateData(FALSE);
	}
}


void CWireSetDlg::OnThreadType(UINT ID)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	m_nThread = ID - IDC_THREAD_0;
	if(g_isAutoChangeThreadRetract() == TRUE)
	{
		for(int i=0; i < MAX_MACHINE_NO; i++)
			m_pInforOrg->SetThreadType(i,m_nThread);
	}
	else
		m_pInforOrg->SetThreadType(m_noMach,m_nThread);
}

void CWireSetDlg::OnReturn_BeforeHome(UINT ID)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	m_nCodeBefor_Rct = ID - IDC_CODE_BEFORE;
	if(g_isAutoChangeThreadRetract() == TRUE)
	{
		for(int i=0; i < MAX_MACHINE_NO; i++)
			m_pInforOrg->SetCodeBefor_Rct(i,(double)m_nCodeBefor_Rct);
	}
	else
		m_pInforOrg->SetCodeBefor_Rct(m_noMach,(double)m_nCodeBefor_Rct);
}


void CWireSetDlg::OnClickedRadSqcall(UINT ID)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	m_nSqcType = ID - IDC_RAD_SQCALL_0;
	UpdateData(FALSE);
	m_pInforOrg->SetSequenceMode(m_nSqcType);
}

void CWireSetDlg::OnEdge_Per(UINT ID)
{
	UpdateData(TRUE);
	m_nRad_InOut_Method = ID - IDC_RAD_APP_PER0;
	m_pInforOrg->SetAppEdgeType(m_nRad_InOut_Method);
}

/*
void CWireSetDlg::OnApplyAngle()
{
	m_bAppAngle ^= 1;
	m_pInforOrg->SetApproachAngle(m_bAppAngle);
//	if(m_bAppAngle)
//		m_grid.SetItemBkColour(12,1,APP_COLOR_ANGLE);
//	else
//		m_grid.SetItemBkColour(12,1,APP_COLOR);
//	CCellID cell ;
//	cell.col = 1; cell.row = 12;
//	m_grid.RedrawCell(cell);
}
*/

void CWireSetDlg::OnSplitPunch()
{
	m_bSplit ^= 1;
	m_pInforOrg->SetSplitPunch(m_bSplit);
}

void CWireSetDlg::OnUnderCut()
{
	m_bUnderCut ^= 1;
	m_pInforOrg->SetUnderCutRecover(m_bUnderCut);
}

void CWireSetDlg::OnReturnHome()
{
	m_bReturnHome ^= 1;
	m_pInforOrg->SetReturnHome(m_bReturnHome);
}

void CWireSetDlg::OnSetPause()
{
	UpdateData(TRUE);
	GetDlgItem(IDC_PAUSE)->EnableWindow(m_bPause);
	GetDlgItem(IDC_PRINT_CMT)->EnableWindow(m_bPause);
}

void CWireSetDlg::OnPunchStart()
{
	m_bPunchStart ^= 1;
	m_pInforOrg->SetPunchStartPoint(m_bPunchStart);
	m_pInforOrg->SetPunchExtLength(0,_T(""));
	m_grid.Redraw();
}


void CWireSetDlg::OnPunchNormalZero()
{
	m_bReturn_Zero ^= 1;
//	m_pInforOrg->SetPunchNormal_Zero(m_bReturn_Zero);
}
void CWireSetDlg::OnPunchOffset()
{
	m_bApplyOff ^= 1;
	m_pInforOrg->SetPunchApplyOffset(m_bApplyOff);
	GetDlgItem(IDC_PN_OFFSET)->EnableWindow(m_bApplyOff);
	GetDlgItem(IDC_PN_JOINDIST)->EnableWindow(m_bApplyOff);
}

void CWireSetDlg::OnPath(UINT ID)
{
	UINT path = m_Path;
	UpdateData(TRUE);

	switch(path)
	{
		case PATH_AUTO_ONE:
		case PATH_AUTO_ZIGZAG:
			m_pInforOrg->RemoveAutoCutData(1);break;
//		case PATH_PUNCH:m_pInforOrg->ResetPunchType();break;
	}
	m_pInforOrg->SetPathType(m_Path);
	switch(m_Path)
	{
		case PATH_ONE_WAY:
			OnPathOneway();break;
		case PATH_ZIGZAG:
			OnPathZigzag();break;
		case PATH_PUNCH_JOIN:
			OnPathZigzag();
			m_pInforOrg->SetPathType(PATH_PUNCH_JOIN);
			break;
		case PATH_PUNCH:OnRZigzagrest();break;
		case PATH_AUTO_ONE:OnPathAutoOneway();break;
		case PATH_AUTO_ZIGZAG:OnPathAutoZigzag();break;
	}
	Reset_GUI();
}

void CWireSetDlg::OnSetColor()
{
	m_color = GetColorButton()->GetColour();
	CString str;
	str.Format(_T("%d"),m_color);
	GetColorButton()->SetWindowText(str);
	m_pInforOrg->SetColor(m_color);
}


void CWireSetDlg::AdjustChildWndPos()
{
	CRect		rcWindow;
	UINT		nFlags = SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW;


	if (m_pChild == NULL || m_pChild->GetSafeHwnd() == NULL)
		return;

	GetWindowRect(&rcWindow);

	m_pChild->SetWindowPos(this, rcWindow.right + 7, rcWindow.top + 5, 0, 0, nFlags);

}

void CWireSetDlg::OnWindowPosChanged(WINDOWPOS* lpwndpos)
{
	CDialogEx::OnWindowPosChanged(lpwndpos);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	AdjustChildWndPos();
}

#if 0	//변경된 좌표 영역을 구한다
void CWireSetDlg::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CDialogEx::OnWindowPosChanging(lpwndpos);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CPoint def = CPoint(lpwndpos->x - m_ptOld.x, lpwndpos->y - m_ptOld.y);
//	TRACE("MAINed x:%d  y:%d  cx:%d  cy:%d  def.x:%d  def.y:%d\n", lpwndpos->x, lpwndpos->y, lpwndpos->cx, lpwndpos->cy, def.x, def.y);

	//자식 모달리스 자석효과 구현....
	if(m_pChild != NULL) {
		switch(m_pChild->m_nMagnetType) {
		case MAIN_TOP : 
			{	CRect rect;
				m_pChild->GetWindowRect(&rect);
				m_pChild->MoveWindow(rect.left + def.x, lpwndpos->y - rect.Height(), rect.Width(), rect.Height());
			} break;
		case MAIN_RIGHT :
			{ 	CRect rect;
				m_pChild->GetWindowRect(&rect);
				//TRACE("X:%d  Y:%d  Width:%d\n", lpwndpos->x, lpwndpos->y, m_rect.Width());
				m_pChild->MoveWindow(lpwndpos->x + m_rect.Width(), lpwndpos->y, rect.Width(), rect.Height());
			} break;
		case MAIN_LEFT : 
			{	CRect rect;
				m_pChild->GetWindowRect(&rect);
				m_pChild->MoveWindow(lpwndpos->x - rect.Width(), rect.top + def.y, rect.Width(), rect.Height());
			} break;
		case MAIN_BOTTOM :  
			{
				CRect rect;
				m_pChild->GetWindowRect(&rect);

				//자식 다이얼로그 WM_WINDOWPOSCHANGING 호출
				//m_pChild1->SetWindowPos(NULL, rect.left + def.x, lpwndpos->y + lpwndpos->cy, 0, 0, SWP_NOZORDER|SWP_NOSIZE);
				//m_pChild1->MoveWindow(rect.left + def.x, lpwndpos->y + lpwndpos->cy, m_pChild1->m_rect.Width(), m_pChild1->m_rect.Height());
				//m_pChild1->MoveWindow(rect.left + def.x, lpwndpos->y + lpwndpos->cy, rect.Width(), rect.Height());
				m_pChild->MoveWindow(rect.left + def.x, lpwndpos->y + m_rect.Height(), rect.Width(), rect.Height());
			} break;
		}
	}

	m_ptOld = CPoint(lpwndpos->x, lpwndpos->y);
/*
	const int nMargin = 50;
      int sx = GetSystemMetrics(SM_CXSCREEN); //화면전체해상도의너비
        int sy = GetSystemMetrics(SM_CYSCREEN); //화면전체해상도의높이
        LPWINDOWPOS wp = lpwndpos;              //윈도우위치
 
        int temp;
       
        temp=wp->x;
        //왼쪽화면끝으로접근했을때
        if(temp<nMargin && temp>-nMargin) temp=0;
        //오른쪽화면끝으로접근했을때
        if(temp+wp->cx>sx-nMargin && temp+wp->cx<sx+nMargin) 
					temp = sx-wp->cx;
        wp->x = temp;
 
        temp=wp->y;
        //위쪽화면끝으로접근했을때
        if(temp<nMargin && temp>-nMargin) temp=0;
        //아래쪽화면끝으로접근했을때
        if(temp+wp->cy>sy-nMargin && temp+wp->cy<sy+nMargin)  
					temp = sy-wp->cy;
        wp->y = temp;
*/
}
#endif

void CWireSetDlg::OnBtnLoad1st() 
{
	// TODO: Add your control notification handler code here
	int noMach = m_pInforOrg->GetMachineNo(0);
	int noCut = m_pInforOrg->GetCutNo();
	int noMat = m_pInforOrg->GetMatrialNo();
	int noTh = m_pInforOrg->GetThickNo();
//	m_pInforOrg->CopyProperty(noMach);
	m_grid.Load1stData(m_pInforOrg->GetCutNoGrid(),
											m_pInforOrg->GetCutNo(),
											m_pInforOrg->GetMatrialNo(),
											m_pInforOrg->GetThickNo(),
											m_pInforOrg->GetMachineNo(WIRE_LOAD_MACH));
	SetHeaderData();
	GetColorButton()->SetColour(m_color);
	CString str;
	str.Format(_T("%d"),m_color);
	GetColorButton()->SetWindowText(str);

	Reset_GUI();
//	BOOL rt;
//	rt = m_ColorButton.Create(_T("xxx"),WS_CHILD|WS_VISIBLE,itemRect,this,IDC_COLOR_BTN);
	if(!InitChildWnd())

	UpdateData(FALSE);

}

void CWireSetDlg::RepleaceData(NO_CUT source,NO_CUT target)
{
	if(source.noCut == target.noCut)
	{
		m_grid.RepleaceData(source,target);
		SetHeaderData();
		GetColorButton()->SetColour(m_color);
		CString str;
		str.Format(_T("%d"),m_color);
		GetColorButton()->SetWindowText(str);
		Reset_GUI();
	}
	else
	{
		CString str;
		str.LoadString(IDS_MESSAGE_1011);
		AfxMessageBox(str);
	}
	UpdateData(FALSE);
}

LRESULT CWireSetDlg::OnSetMode(WPARAM wParam, LPARAM lParam)
{
	int mode = (int)wParam;
	switch(mode)
	{
		case COPY_CND:
		{
			int cnt = (int)lParam;
			m_noCutData.Matrial = cnt / MAX_SUB_THICKE_NO;
			m_noCutData.Thick = cnt % MAX_SUB_THICKE_NO;
			m_noCutData.Mach = m_nComboMach.GetCurSel();
			m_noCutData.noCut = m_pInforOrg->GetCutNo();
			m_noCutData.noCutGrid = m_pInforOrg->GetCutNoGrid();
			_tcscpy(m_noCutData.sName,m_pInforOrg->GetName().GetBuffer());
		}break;
		case PASTE_CND:
		{
			NO_CUT target;
			int cnt = (int)lParam;
			target.Matrial = cnt / MAX_SUB_THICKE_NO;
			target.Thick = cnt % MAX_SUB_THICKE_NO;
			target.Mach = m_nComboMach.GetCurSel();
			target.noCut = m_pInforOrg->GetCutNo();
			target.noCutGrid = m_pInforOrg->GetCutNoGrid();
			RepleaceData(m_noCutData,target);
		}break;
		case CHANGE_THICK:
		{
			HeadUpdate();
			int cnt = (int)lParam;
			m_noMatrial = cnt / MAX_SUB_THICKE_NO;
			m_noThick = cnt % MAX_SUB_THICKE_NO;
			m_nComboMatrial.SetCurSel(m_noMatrial);
			m_nComboThick.SetCurSel(m_noThick);
			m_pInforOrg->SetMatrialNo(m_noMatrial);
			m_pInforOrg->SetThickNo(m_noThick);
			m_noMach = m_nComboMach.GetCurSel();
			m_pInforOrg->SetMachineNo(m_noMach);
			SelchangeMachineGrid(m_Repeat);
			UpdateData(FALSE);
		}break;
		case OVERWRITE_CND:
		{
			int Mach = m_pInforOrg->GetMachineNo(WIRE_LOAD_MACH);
			int Matrial = m_pInforOrg->GetMatrialNo();
		  int Thick = m_pInforOrg->GetThickNo();
			CString * pFile = (CString*)lParam;


			g_GetWireSetInfor()->ReSet();
			g_GetWireSetInfor()->LoadWireConditionData(pFile);
			m_pInforOrg->ReSet();
			g_GetWireSetInfor()->Copy_Condition(m_pInforOrg);
			InitGridSet();
			Reset_GUI();
			m_grid.Redraw();

//			InitChildWnd();
			m_pChild->SetSelectItem(m_Repeat,Matrial,Thick);
			m_nComboMach.SetCurSel(Mach);
			m_nComboMatrial.SetCurSel(Matrial);
			m_nComboThick.SetCurSel(Thick);
			UpdateData(FALSE);
		}break;
		case CHANGE_CND:
		{
			CString str = g_GetArrCharName(NO_INW_FILENAME);
			m_pInforOrg->SaveWireConditionData(&str,NULL);
			int Mach = m_pInforOrg->GetMachineNo(WIRE_LOAD_MACH);
			int Matrial = m_pInforOrg->GetMatrialNo();
		  int Thick = m_pInforOrg->GetThickNo();

			CString * pFile = (CString*)lParam;
			CWinApp *pApp = AfxGetApp();
			pApp->WriteProfileString(_T("INITIAL"), _T("DEF_FNAME"),*pFile);
			g_SetArrCharName(NO_INW_FILENAME,pFile->GetBuffer());


			g_GetWireSetInfor()->ReSet();
			g_GetWireSetInfor()->LoadWireConditionData(pFile);
			m_pInforOrg->ReSet();
			g_GetWireSetInfor()->Copy_Condition(m_pInforOrg);
			InitGridSet();
			Reset_GUI();
			m_grid.Redraw();
			bool bCopy = m_pChild->m_bCopy;
//			InitChildWnd();
			m_pChild->SetSelectItem(m_Repeat,Matrial,Thick,TRUE);
			m_nComboMach.SetCurSel(Mach);
			m_nComboMatrial.SetCurSel(Matrial);
			m_nComboThick.SetCurSel(Thick);
			if(bCopy)
			{
				m_pChild->m_bCopy = true;
				m_pChild->GetDlgItem(IDC_CND_PASTE)->EnableWindow(TRUE);
			}

//			m_pChild->m_pCutName = m_pInforOrg->m_pCutName;
//			m_pChild->SetListBox(m_Repeat);
//			m_pChild->SetSelectItem(m_Repeat,m_noMatrial,m_noThick);

			UpdateData(FALSE);
		}break;
		case LBUTTON_DLCLICK:
			OnOK();
			break;
		case SAVE_CND:
		{
			CString * pFile = (CString*)lParam;
//			CString str = g_GetArrCharName(NO_INW_FILENAME);
			m_pInforOrg->SaveWireConditionData(pFile,g_GetWireSetInfor());
		}break;
		case SAVEAS_CND:
		{
			CString * pFile = (CString*)lParam;
			CString fName;
			CString strPath,strFile,strTemp;;
			TCHAR exeFolder[1024];
			GetModuleFileName(NULL,exeFolder,MAX_PATH);
			strPath.Format(_T("%s"),exeFolder);
			strPath = strPath.Left(strPath.ReverseFind('\\')+1);
			strTemp = g_GetArrCharName(NO_INW_FILENAME);
			strFile = strPath + _T("post\\") + strTemp + _T(".wi2");//g_szDefaultFileName;
			CString str =_T("wire file (*.wi2)|*.wi2||");
			CFileDialog dlg(FALSE, _T(".inw"), strFile , OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );	
			if(dlg.DoModal()==IDOK)
			{
				fName = dlg.GetFileName();
				int cnt = fName.Find('.');
				fName = fName.Left(cnt);
				CWinApp *pApp = AfxGetApp();
				pApp->WriteProfileString(_T("INITIAL"), _T("DEF_FNAME"),fName);
				g_SetArrCharName(NO_INW_FILENAME,fName.GetBuffer());
				m_pInforOrg->SaveWireConditionData(&fName,g_GetWireSetInfor());
			}
		}break;
	}
	return FALSE;
}


void CWireSetDlg::OnCancel()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if(m_pWireData)
	{
//		m_pBackup->ReleaceData();
		m_pInforOrg->SetMachineNo(m_noOldMach);
		m_pInforOrg->SetMatrialNo(m_noOldMatrial);
		m_pInforOrg->SetThickNo(m_nOldThick);
		m_pInforOrg->SetCuttingNo(m_noOldCut);
//		delete m_pBackup;
	}
	delete m_pChild;
	m_pChild = NULL;
	CDialogEx::OnCancel();
}
void CWireSetDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);		
	HeadUpdate();
	if(m_pWireData)
	{
//		double ang;
//		m_pWireData->RemoveWire_Condition();
//		ang = m_pInforOrg->GetTaperAngle(0,TRUE);
//		m_pWireData->SetData(m_pInforOrg);
//		ang = m_pWireData->GetTaperAngle(0,TRUE);

//		m_pInforOrg->SetMachineNo(m_noOldMach);
//		m_pInforOrg->SetMatrialNo(m_noOldMatrial);
//		m_pInforOrg->SetThickNo(m_nOldThick);
//		m_pInforOrg->SetCuttingNo(m_noOldCut);

//		m_pBackup->ReleaceData();
//		delete m_pBackup;
//		m_pInforOrg->SetMachineNo(m_noMach);
//		m_pInforOrg->SetMatrialNo(m_noMatrial);
//		m_pInforOrg->SetThickNo(m_noThick);
//		m_pInforOrg->SetCuttingNo(m_noCut);
	}
//	m_pInforOrg = m_pBackup;
	if(m_Ht_Z1 == m_Ht_Z5)
	{	
		CString str,str1;
		str.LoadString(IDS_MESSAGE_1007);
		str1.Format(str,m_Ht_Z1,m_Ht_Z5);
		AfxMessageBox(str1);
		return;
	}
	if((m_bCoreless == TRUE) && (m_dCoreStep == 0))
	{
		CString str;
		str.LoadString(IDS_MESSAGE_1008);
		AfxMessageBox(str);
		return;
	}
	if(m_bSave)
		OnSetMode(SAVE_CND,(LPARAM)&m_inwFileName);
	CString str;
	str = m_pChild->GetNameGroup();
	m_pInforOrg->SetMachineName(str);
	str =m_pInforOrg->GetName();
	m_pInforOrg->SetFileName(str);

	delete m_pChild;
	m_pChild = NULL;
	CDialogEx::OnOK();
}


void CWireSetDlg::OnKillfocusLngMBrg()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	CString str;
	GetDlgItem(IDC_LNG_M_BRG)->GetWindowText(str);
	if(str.IsEmpty())
	{
		m_dLngBrg = 0;
		GetDlgItem(IDC_LNG_M_BRG)->SetWindowText(_T("0"));
	}
	else
		m_dLngBrg = _ttof(str);
	m_pInforOrg->SetLengthBridge(m_dLngBrg);
//	m_pInforOrg->AdjustPunchType(TRUE,TRUE);
//	UpdateData(FALSE);
}




void CWireSetDlg::OnClickedApplyOffset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	double * pArr;
	pArr = g_GetOffsetData();
	int noadd,cnt;
	double off;
	cnt = m_pInforOrg->GetCutNoGrid();
	for(int i=0; i < cnt; i++)
	{
		noadd = (int)m_pInforOrg->GetOffsetAddress(i);
		off = pArr[noadd];
		m_pInforOrg->SetOffClearance(i,off);
//		m_grid.SetCell(WIRE_GRID_OFFVAL,i,off);
	}
		m_grid.Redraw();
}


void CWireSetDlg::OnClickedLoadOffset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
		COffsetDataDlg dlg(g_GetOffsetData(),FALSE);
		dlg.DoModal();
}


void CWireSetDlg::OnClickedChgColorBnt()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CWireColorCnd dlg(g_GetWireColorData(),g_GetIniArray());
	if(dlg.DoModal() ==  IDOK)
	{
	}
}


void CWireSetDlg::OnKillfocusHeightZ1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	m_Ht_Z2 = m_Ht_Z1;
	UpdateData(FALSE);
	UpdateData(TRUE);
}




void CWireSetDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}
