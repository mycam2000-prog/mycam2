// WireSetDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Mycam2.h"
#include "WireSetDlg.h"

//#include "ToolTipExDlg.h"
#include "..\Interface\vc\drawingdef.h"
#include "..\Interface\vc\colors.h"
#include "LangApply.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWireSetDlg dialog


CWireSetDlg::CWireSetDlg(CWireSetInfor * pInfor,CString sName, int iMode, BOOL bSave, int nClose,CWnd* pParent/*=NULL*/)
	: CDialogEx(CWireSetDlg::IDD, pParent), m_pWireSetInfor(pInfor),m_sName(sName),m_iMode(iMode),m_bSave(bSave),m_nClose(nClose)
{
	//{{AFX_DATA_INIT(CWireSetDlg)
	m_dPause = 0.0;
	m_Path = 1;
	m_bSaveAs = FALSE;
	m_bCoreless = FALSE;
	m_dCoreStep = 0.3;
	m_dCoreTotal = 0.0;
	m_dCoreTol = 0.0;
	m_bAppRotate = FALSE;
	m_dLand = 0.0;
	m_Offset = -1;
	m_strPrint = _T("");
	m_nRad_InOut_Method = -1;
	m_s2ndEle = _T("");
	m_s3rdEle = _T("");
	m_bReturnHome = FALSE;
	m_nSqcType = -1;
	m_bSplit = FALSE;
	m_bCutoffApp = FALSE;
	m_bApp2nd = FALSE;
	m_bCutoffStop = FALSE;
	m_bUnderCut = FALSE;
	m_bCutoffLast = FALSE;
	m_bAppAngle = FALSE;
	//}}AFX_DATA_INIT
//	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
//	CRect rect;
//	m_grid.Create(rect,this,IDR_WIREAPP);
	m_grid.RegisterWindowClass(get_my_module_handle());
}


void CWireSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWireSetDlg)
	DDX_Control(pDX, IDC_COMBO_CUTNO, m_nComboCutNo);
	DDX_Control(pDX, IDC_COMBO_WIREINFO_THICK, m_nComboThick);
	DDX_Control(pDX, IDC_COMBO_WIREINFO_MACH, m_nComboMach);
	DDX_Text(pDX, IDC_PAUSE, m_dPause);
	DDV_MinMaxDouble(pDX, m_dPause, 0., 1000.);
	DDX_Radio(pDX, IDC_R_ONEWAY, m_Path);
	DDX_Check(pDX, IDC_SAVEAS, m_bSaveAs);
	DDX_Check(pDX, IDC_CHK_CORELESS, m_bCoreless);
	DDX_Text(pDX, IDC_EDT_STEP, m_dCoreStep);
	DDX_Text(pDX, IDC_EDT_TOTALOFF, m_dCoreTotal);
	DDX_Text(pDX, IDC_EDT_TOL, m_dCoreTol);
	DDX_Text(pDX, IDC_LNAD_HGT, m_dLand);
	DDX_Radio(pDX, IDC_AP_LEFT, m_Offset);
	DDX_Text(pDX, IDC_PRINT_CMT, m_strPrint);
	DDX_Radio(pDX, IDC_RAD_APP_PER, m_nRad_InOut_Method);
	DDX_Text(pDX, IDC_EDT_APP_ELE2, m_s2ndEle);
	DDX_Text(pDX, IDC_EDT_APP_ELE3, m_s3rdEle);
	DDX_Check(pDX, IDC_CHK_RTN_HOME, m_bReturnHome);
	DDX_Radio(pDX, IDC_RAD_SQCALL, m_nSqcType);
	DDX_Check(pDX, IDC_CHK_SPLIT, m_bSplit);
	DDX_Check(pDX, IDC_CHK_CUTOFF, m_bCutoffApp);
	DDX_Check(pDX, IDC_APP_2ND, m_bApp2nd);
	DDX_Check(pDX, IDC_CHK_CUTOFFSTOP, m_bCutoffStop);
	DDX_Check(pDX, IDC_CHK_UNDERCUT, m_bUnderCut);
	DDX_Check(pDX, IDC_CHK_CUTOFF_LAST, m_bCutoffLast);
	DDX_Check(pDX, IDC_APP_ANGLE, m_bAppAngle);
	//}}AFX_DATA_MAP
	DDX_GridControl(pDX, IDC_WIRE_GRID, m_grid);
}


BEGIN_MESSAGE_MAP(CWireSetDlg, CDialogEx)
	//{{AFX_MSG_MAP(CWireSetDlg)
	ON_WM_KILLFOCUS()
	ON_BN_CLICKED(IDC_R_ONEWAY, OnPathOneway)
	ON_BN_CLICKED(IDC_R_ZIGZAG, OnPathZigzag)
	ON_BN_CLICKED(IDC_R_ZIGZAGREST, OnRZigzagrest)
	ON_BN_CLICKED(IDC_CHK_CORELESS, OnChkCoreless)
	ON_BN_CLICKED(IDC_AP_LEFT, OnAppLeft)
	ON_BN_CLICKED(IDC_AP_RIGHT, OnAppRight)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_COLOR_BTN, OnColorBtn)
	ON_BN_CLICKED(IDC_PATH_AUTO_ZIGZAG, OnPathAutoZigzag)
	ON_BN_CLICKED(IDC_PATH_AUTO_ONEWAY, OnPathAutoOneway)
	ON_CBN_SELCHANGE(IDC_COMBO_WIREINFO_MACH, OnSelchangeComboWireinfoMach)
	ON_CBN_SELCHANGE(IDC_COMBO_WIREINFO_THICK, OnSelchangeComboWireinfoThick)
	ON_CBN_SELCHANGE(IDC_COMBO_CUTNO, OnSelchangeComboCutno)
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_BTN_APPRYCND, OnBtnApprycnd)
	ON_BN_CLICKED(IDC_APP_2ND, OnApp2nd)
	ON_BN_CLICKED(IDC_BTN_LOAD1ST, OnBtnLoad1st)
	//}}AFX_MSG_MAP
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
	}
	return CDialog::PreTranslateMessage(pMsg);
}


void CWireSetDlg::SetHeaderData() 
{
	m_dCoreTotal =m_pWireSetInfor->GetCoreTotalLength();	
	m_Path = m_pWireSetInfor->GetPathType();	
	m_Offset =m_pWireSetInfor->GetTurnType();
//	if(m_Offset == 2)
//		m_Offset = 1;
	m_dCoreStep =m_pWireSetInfor->GetCoreStepLength();	
	m_bCoreless = m_pWireSetInfor->IsCorelessCut();	
	m_Repeat = m_pWireSetInfor->GetCuttingNo(TRUE);	

////펀치 이상이때 횟수 1로한다.
//	if(m_Path >= PATH_PUNCH)
//		m_Repeat--;

	m_bApp2nd = m_pWireSetInfor->IsApp2nd();
	m_dPause = m_pWireSetInfor->GetPauseLength();	
	m_bUnderCut = m_pWireSetInfor->IsUnderCutRecover();	
	m_color = m_pWireSetInfor->GetColor();	
	m_dCoreTol = m_pWireSetInfor->GetCoreTolerance();	
	m_dRadPlus = m_pWireSetInfor->GetCirclePlusRad();	
	m_bCutoffStop = m_pWireSetInfor->IsCutoffStop();	
	m_bCutoffLast = m_pWireSetInfor->IsCutoffLast();	
//	m_bAppRotate = m_pWireSetInfor->IsCircleAngle();	
//	m_bSpChg = m_pWireSetInfor->IsStriperCut();	
//	m_dSpMaxRad = m_pWireSetInfor->GetStripMaxRad();	
//	m_dSpIncRad = m_pWireSetInfor->GetStripIncRad();	
	m_bReturnHome = (int)m_pWireSetInfor->IsReturnHome();	
	m_bCutoffApp = (int)m_pWireSetInfor->IsCutoffApp();	
	m_bAppAngle = m_pWireSetInfor->IsApproachAngle();	
//	m_bCornerCtr = m_pWireSetInfor->IsCornerBreak();	
	m_dLand = m_pWireSetInfor->GetLandHeight();
//	m_dRemoveRad = m_pWireSetInfor->GetRemoveCornerSmallRadiusOmok();
//	m_dRemoveRadBolok = m_pWireSetInfor->GetRemoveCornerSmallRadiusBolok();
//	m_dInMaxAng = m_pWireSetInfor->GetInMaxBetweenAngle();
//	m_dOutMaxAng = m_pWireSetInfor->GetOutMaxBetweenAngle();
	m_nRad_InOut_Method = m_pWireSetInfor->GetAppEdgeType();
	m_nSqcType = m_pWireSetInfor->GetFinishandNextGroup();
	m_bSplit = m_pWireSetInfor->IsSplitLayer();

	m_strPrint = m_pWireSetInfor->GetComment();
	m_nComboMach.SetCurSel(m_pWireSetInfor->GetMachineID());
	m_s2ndEle = m_pWireSetInfor->GetAppElecSecond();
	m_s3rdEle = m_pWireSetInfor->GetAppElecThird();
//	m_s2ndEle = m_pWireSetInfor->GetElec2ndCondition();
//	m_s3rdEle = m_pWireSetInfor->GetElec3rdCondition();
	UpdateData(FALSE);
}

void CWireSetDlg::SetGridData() 
{
	UpdateData(FALSE);
}


void CWireSetDlg::OnInitDialogButton() 
{
  CWnd* pWnd;
	if(m_bSave == FALSE)
	{
		pWnd = GetDlgItem(IDC_SAVEAS);
		pWnd->EnableWindow(FALSE);
	}
	else if(m_bSave == TRUE)
	{
		pWnd = GetDlgItem(IDC_SAVEAS);
		pWnd->EnableWindow(TRUE);
	}

	m_grid.m_iMode = m_iMode;
	if(m_iMode == 2)
	{
		pWnd = GetDlgItem(IDC_SAVEAS);
		pWnd->EnableWindow(FALSE);
	  pWnd = GetDlgItem(IDC_AP_LEFT);
		pWnd->EnableWindow(FALSE);
	  pWnd = GetDlgItem(IDC_AP_RIGHT);
		pWnd->EnableWindow(FALSE);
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

		if(m_Path >= PATH_PUNCH)
		{
			m_Path = 0;
			UpdateData(FALSE);
		}
		m_pWireSetInfor->SetCorelessCut(TRUE);
		m_pWireSetInfor->SetPathType(m_Path);
	}
	else
	{
		pWnd = GetDlgItem(IDC_EDT_TOTALOFF);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_STEP);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_TOL);
		pWnd->EnableWindow(FALSE);
		m_pWireSetInfor->SetCorelessCut(FALSE);
	}
	if(!m_bApp2nd)
	{
		pWnd = GetDlgItem(IDC_EDT_APP_ELE2);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_APP_ELE3);
		pWnd->EnableWindow(FALSE);
		
	}

}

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

BOOL CWireSetDlg::OnInitDialog() 
{
	CDialogEx::OnInitDialog();

	// initialize the tooltip
	CString str;
	m_ImageList.Create(MAKEINTRESOURCE(IDB_WIRE_APP), 32, 1, (COLORREF)0xFFFFFF);
	m_grid.SetImageList(&m_ImageList);

	m_grid.m_pWireInfor = m_pWireSetInfor;
	SetHeaderData();
//	strMach = pApp->GetProfileString("WIRE_PARAM_SET", "MACH_NAME",

	CWinApp *pApp = AfxGetApp();
	CString strMach,sName;

	int ii,nIndex;
	int nPos = 0;
// 기계명을 등록 한다

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME"),
		 _T("Mach-1,Mach-2,Mach-3,Mach-4,Mach-5,"));

	m_nComboMach.ResetContent();
	for(ii = 0; ii < MAX_SUB_MACHINE_NO; ii++)
	{
		nPos = strMach.Find(',',0);
		if(nPos < 0) break;
		sName = strMach.Left(nPos);
		nIndex = m_nComboMach.AddString(strMach.Left(nPos));
		strMach.Delete(0,nPos+1);
	}
	m_nComboMach.SetCurSel(m_pWireSetInfor->GetComboMachineNo());
	m_nComboCutNo.SetCurSel(m_Repeat-1);
	GetWindowText(str);
	CString strnew;
	strnew.Format(_T("%s-(%s)"),str,m_sName);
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

//	m_grid.m_pWireInfor = m_pWireSetInfor;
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
	item.szText.Format(_T("No"));
	m_grid.SetColumnWidth(0,90);
	m_grid.SetItem(&item);
	//
  CString strarr;
	strarr.LoadString(IDS_MESSAGE_DLG_2);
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
		item.szText.Format(_T("%s"), stri);
		m_grid.SetItem(&item);
	}

	m_grid.Redraw();
	for(int no = 0; no < MAX_COLUMN_GRID; no++)
	{
		item.col = no+1;
		item.row = 0;
		item.crBkClr = RGB(0,255,0);
//		item.strText.Format(_T("%d"), no+1);
		item.szText.Format(_T("%d"), no+1);
		m_grid.SetColumnWidth(no+1,45);
		m_grid.SetItem(&item);
	}
/*
	if(m_Path == PATH_PUNCH)
	{
		m_grid.SetItemText(0,m_Repeat+1,"Cut");
		int off = m_pWireSetInfor->GetOffsetDir(m_Repeat-1);
		m_grid.SetCell(0,WIRE_GRID_OFFSET,off);
		m_pWireSetInfor->SetOffsetDir(m_Repeat,off);
	}	
	if(m_bCoreless)
	{
			m_grid.SetItemText(0,m_Repeat+1,"C/L");
	}
*/

	VERIFY(m_ColorBtn.Attach(IDC_COLOR_BTN, this, CadColor[m_color]/*CadColor[m_pWireSetInfor->GetColor()]*/, RGB(0,0,0), RGB(0,128,0)));
	m_strRepeat.Format(_T("%d"),m_Repeat);
	OnInitDialogButton();
	SetComboThickData();
	m_nComboThick.SetCurSel(m_pWireSetInfor->GetComboThickNo());

	m_grid.SetDisableColor(m_pWireSetInfor->GetCuttingNo());

//	OnInitCondition(FALSE);
	UpdateData(FALSE);

	ApplyCommonButtons(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWireSetDlg::SetComboThickData()
{
// 두께명을 입력한다
	CString sMode;
	CString strMach,sName;

	CWinApp *pApp = AfxGetApp();
	sMode.Format(_T("%d"),m_pWireSetInfor->GetComboMachineNo());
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
	m_nComboThick.SetCurSel(m_pWireSetInfor->GetComboThickNo());

}


void CWireSetDlg::SetColumn(int nRow)
{
	int i;
	int zz = m_pWireSetInfor->GetMachineID();
	double val;
	for(i = 0; i < MAX_COLUMN_GRID; i++)
	{
		val = m_pWireSetInfor->GetGridValue(nRow,i);
		m_grid.SetCell(i+1,nRow+1,val);
	}
}


void CWireSetDlg::HeadUpdate()
{
	UpdateData(TRUE);
	m_pWireSetInfor->SetCutCondition(0,m_dCoreTotal);
	m_pWireSetInfor->SetCutCondition(1,m_Path);	
	m_pWireSetInfor->SetCutCondition(2,m_Offset);	
	m_pWireSetInfor->SetCutCondition(3,m_dCoreStep);
	m_pWireSetInfor->SetCutCondition(4,m_bCutoffLast);	
	m_pWireSetInfor->SetCutCondition(5,m_bCoreless);	
//	m_pWireSetInfor->SetCutCondition(6,m_Repeat);	
	m_pWireSetInfor->SetCutNoMachID(m_pWireSetInfor->GetCuttingNo(TRUE),	(m_nComboMach.GetCurSel()*10)+m_nComboThick.GetCurSel());
	m_pWireSetInfor->SetCutCondition(7,m_dPause);	
	m_pWireSetInfor->SetCutCondition(8,m_nSqcType);	
	m_pWireSetInfor->SetCutCondition(9,m_nRad_InOut_Method);	
	m_pWireSetInfor->SetCutCondition(10,m_bCutoffStop);	
	m_pWireSetInfor->SetCutCondition(11,m_bReturnHome);

	m_pWireSetInfor->SetCutCondition(12,m_bUnderCut);
	m_pWireSetInfor->SetCutCondition(13,m_bSplit);
	m_pWireSetInfor->SetCutCondition(14, m_color);	
	m_pWireSetInfor->SetCutCondition(15,m_dCoreTol);	

	m_pWireSetInfor->SetCutCondition(16,m_dRadPlus);	
	m_pWireSetInfor->SetCutCondition(17,m_bCutoffApp);	

	m_pWireSetInfor->SetCutCondition(19,m_bApp2nd);	
//	m_pWireSetInfor->SetCutCondition(20,m_dSpMaxRad);	
//	m_pWireSetInfor->SetCutCondition(21,m_dSpIncRad);	

	//// 코너삽입체크버튼
//	m_pWireSetInfor->SetCutCondition(22,m_bCornerCtr);	
	m_pWireSetInfor->SetCutCondition(23,m_dLand);	
	m_pWireSetInfor->SetCutCondition(24,m_bAppAngle);
//	m_pWireSetInfor->SetCutCondition(24,m_dRemoveRadOmok);	
//	m_pWireSetInfor->SetCutCondition(25,m_dRemoveRadBolok);	
	m_pWireSetInfor->SetCutCondition(26,m_dAutoOverCut);	
	//// 코너R제거
	m_pWireSetInfor->SetSetString(0,m_strCornerIn);
	m_pWireSetInfor->SetSetString(1,m_strCornerOut);

	m_pWireSetInfor->SetAppElecSecond(m_s2ndEle);
	m_pWireSetInfor->SetAppElecThird(m_s3rdEle);
	m_pWireSetInfor->SetElec2ndCondition(m_s2ndEle);
	m_pWireSetInfor->SetElec3rdCondition(m_s3rdEle);


	m_pWireSetInfor->SetComment(m_strPrint);
}

void CWireSetDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);		
	HeadUpdate();
	if(m_bSaveAs)
	{
		CString ext;
		ext = m_sName.Mid(m_sName.ReverseFind('.')+1);
		ext.MakeLower();
		if(ext == "inw")
		{
			CString str =_T("wire file (*.inw)|*.inw|color file (*.cnd)|*.cnd||");
			CFileDialog dlg(FALSE, _T(".inw"), m_sName , OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );	
			if(dlg.DoModal()==IDOK)
				m_pWireSetInfor->FileSave(dlg.GetPathName());	
		}
		else
			m_pWireSetInfor->FileSave(m_sName);	
	}
	CDialogEx::OnOK();
}

void CWireSetDlg::OnKillFocus(CWnd* pNewWnd) 
{
	UpdateData(TRUE);		

	// TODO: Add your message handler code here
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


void CWireSetDlg::OnInitCondition(BOOL bAll) 
{
	m_grid.Redraw();
//	int noff,nmode;

/*
	for(int i = 1; i < MAX_COLUMN_GRID; i++)
	{
		noff = m_pWireSetInfor->GetOffsetDir(i-1);
		nmode = m_pWireSetInfor->GetGridCutModeDir(i-1);
		m_grid.SetCell(WIRE_GRID_OFFSET,i,m_pWireSetInfor->GetOffsetDir(i-1));
		m_grid.SetCell(WIRE_GRID_CUTMODE,i,m_pWireSetInfor->GetGridCutModeDir(i-1)); 
	}
	m_grid.SetDisableColor(m_pWireSetInfor->GetCuttingNo());
//	UpdateData(FALSE);
*/
	return;
}

void CWireSetDlg::OnPathOneway() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if(m_bCoreless)
	{
		OnChkCoreless();
	}
	else
	{
		m_pWireSetInfor->AdjustOnewayType(m_nClose,FALSE);
		m_grid.Redraw();
//		OnInitCondition();
	//	m_grid.RedrawRow(WIRE_GRID_OFFSET);
	//	m_pWireSetInfor->SetPathType(m_Path);
//		m_Repeat = m_pWireSetInfor->GetCuttingNo();
		m_grid.SetDisableColor(m_Repeat);
	}
	return;
}

void CWireSetDlg::OnPathZigzag() 
{
	// TODO: Add your control notification handler code here
//	OnPathOneway();
	UpdateData(TRUE);
	if(m_bCoreless)
	{
		OnChkCoreless();
	}
	else
	{
//		m_Repeat = m_pWireSetInfor->GetCuttingNo();
		m_grid.SetDisableColor(m_Repeat);
		m_pWireSetInfor->AdjustZigZagType(m_nClose,FALSE);
		OnInitCondition();
	}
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
//	m_pWireSetInfor->SetCorelessCut(FALSE);
//	OnChkCoreless();

	OnPathZigzag();

	m_pWireSetInfor->AdjustPunchType(m_nClose,FALSE);
	OnInitCondition();
//	SetRow();
	UpdateData(FALSE);
}


void CWireSetDlg::OnChkCoreless() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
  CWnd* pWnd;

	if(m_bCoreless)
	{
		pWnd = GetDlgItem(IDC_EDT_TOTALOFF);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_EDT_STEP);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_EDT_TOL);
		pWnd->EnableWindow(TRUE);

		if(m_Path >= PATH_PUNCH)
		{
			m_Path = 0;
			UpdateData(FALSE);
		}
		m_pWireSetInfor->SetCorelessCut(TRUE);
		m_pWireSetInfor->SetPathType(m_Path);
	}
	else
	{
		pWnd = GetDlgItem(IDC_EDT_TOTALOFF);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_STEP);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_TOL);
		pWnd->EnableWindow(FALSE);
		m_pWireSetInfor->SetCorelessCut(FALSE);
	}
	m_pWireSetInfor->AdjustCoreless(m_nClose,TRUE);

	OnInitCondition(TRUE);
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

void CWireSetDlg::OnAppLeft() 
{
	// TODO: Add your control notification handler code here
/*
	for(int i = 0; i < MAX_COLUMN_GRID; i++)
	{
		m_pWireSetInfor->SetOffsetDir(i,1);
		m_grid.SetCell(WIRE_GRID_OFFSET,i+1,1);
	}
	m_grid.RedrawRow(WIRE_GRID_OFFSET);
*/
	if(m_pWireSetInfor->GetTurnType() == TURN_RIGHT)
	{
		m_pWireSetInfor->SetTurnType(TURN_LEFT);
		m_pWireSetInfor->SetReverseTaper();
		Reset();
	}
}

void CWireSetDlg::OnAppRight() 
{
	// TODO: Add your control notification handler code here
/*
	for(int i = 0; i < MAX_COLUMN_GRID; i++)
	{
		m_pWireSetInfor->SetOffsetDir(i,2);
		m_grid.SetCell(WIRE_GRID_OFFSET,i+1,2);
	}
	m_grid.RedrawRow(WIRE_GRID_OFFSET);
*/
	if(m_pWireSetInfor->GetTurnType() == TURN_LEFT)
	{
		m_pWireSetInfor->SetTurnType(TURN_RIGHT);
		m_pWireSetInfor->SetReverseTaper();
	}
	Reset();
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

void CWireSetDlg::OnColorBtn() 
{
	// TODO: Add your control notification handler code here
		COLORREF color;
		CColorDialog dlg;
		dlg.m_cc.Flags |= CC_PREVENTFULLOPEN;// | CC_FULLOPEN;
		COLORREF user_color_list[16] = {
							CadColor[174],CadColor[116],CadColor[134],CadColor[16],
							CadColor[224],CadColor[54],CadColor[8],CadColor[9],
							CadColor[5],CadColor[3],CadColor[130],CadColor[1],
							CadColor[210],CadColor[2],CadColor[133],CadColor[7]};
		dlg.m_cc.lpCustColors = user_color_list;
		if (dlg.DoModal() == IDOK)
		{
			color = dlg.GetColor();
			int r,g,b;
			int br,bg,bb;
      r = GetRValue(color);
      g = GetGValue(color); 
      b = GetBValue(color);
			int no_min=int(MAX_COLOR*3);
			int no;
			for(int i = 1; i< MAX_COLOR ; i++)
			{
				br = GetRValue(CadColor[i]);
				no = abs(r-br);
				bg = GetGValue(CadColor[i]); 
				no += abs(g-bg);
				bb = GetBValue(CadColor[i]);
				no += abs(b-bb);
				if(no < no_min)
				{
					no_min = no;
					m_color = i;
				}
			}

			m_ColorBtn.OnSetBGColor(color);
			m_ColorBtn.Invalidate();
		}
}

void CWireSetDlg::OnPathAutoZigzag() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if(m_bCoreless)
	{
		m_bCoreless = FALSE;
		UpdateData(FALSE);
		OnChkCoreless();
	}

//	OnPathOneway();

//	m_Repeat = m_pWireSetInfor->GetCuttingNo();
	m_pWireSetInfor->AdjustAutoZigZagType(m_nClose,FALSE);
	OnInitCondition();
	m_nSqcType = 1;
//	UpdateData(FALSE);
	return;
}

void CWireSetDlg::OnPathAutoOneway() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if(m_bCoreless)
	{
		m_bCoreless = FALSE;
		UpdateData(FALSE);
		OnChkCoreless();
	}
	OnPathOneway();
//	m_Repeat = m_pWireSetInfor->GetCuttingNo();
	m_pWireSetInfor->AdjustAutoOnewayType(m_nClose,FALSE);
	m_grid.Redraw();
//	OnInitCondition();
	m_nSqcType = 1;
	return;
}

void CWireSetDlg::SelchangeMachineGrid(int nRow)
{
	m_grid.Redraw();
}

void CWireSetDlg::OnSelchangeComboWireinfoMach() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	int zzz = m_pWireSetInfor->GetMachineID();
	m_pWireSetInfor->SetElec2ndCondition(m_s2ndEle);
	m_pWireSetInfor->SetElec3rdCondition(m_s3rdEle);
	m_pWireSetInfor->SetMachineID(m_nComboMach.GetCurSel(),m_nComboThick.GetCurSel());
	zzz = m_pWireSetInfor->GetMachineID();
	SetComboThickData();
	SelchangeMachineGrid(m_Repeat);
//	OnInitCondition(TRUE);
	m_s2ndEle = m_pWireSetInfor->GetElec2ndCondition();
	m_s3rdEle = m_pWireSetInfor->GetElec3rdCondition();
	UpdateData(FALSE);
}

void CWireSetDlg::OnSelchangeComboWireinfoThick() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	m_pWireSetInfor->SetElec2ndCondition(m_s2ndEle);
	m_pWireSetInfor->SetElec3rdCondition(m_s3rdEle);
	m_pWireSetInfor->SetMachineID(m_nComboMach.GetCurSel(),m_nComboThick.GetCurSel());
	SelchangeMachineGrid(m_Repeat);
	m_s2ndEle = m_pWireSetInfor->GetElec2ndCondition();
	m_s3rdEle = m_pWireSetInfor->GetElec3rdCondition();
	UpdateData(FALSE);
}

void CWireSetDlg::OnSelchangeComboCutno() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	m_Repeat = m_nComboCutNo.GetCurSel();
	m_Repeat++;
	m_pWireSetInfor->SetCuttingNo(m_Repeat);
	SelchangeMachineGrid(m_Repeat);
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
			OnPathAutoZigzag();break;
	}
	UpdateData(FALSE);
}

void CWireSetDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CWireSetDlg::OnChkApprotate() 
{
	// TODO: Add your control notification handler code here
	for(int i = 0; i < MAX_COLUMN_GRID; i++)
	{
	}
	return;
}

void CWireSetDlg::OnBtnApprycnd() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if(m_Path == PATH_ONE_WAY)
	{
//		OnPathOneway();
		m_pWireSetInfor->AdjustOnewayType(m_nClose,TRUE);
	}
	else if(m_Path == PATH_ZIGZAG)
	{
//		OnPathZigzag();
		m_pWireSetInfor->AdjustZigZagType(m_nClose,TRUE);
	}
	else if(m_Path == PATH_PUNCH)
	{
//		OnRZigzagrest();
		m_pWireSetInfor->AdjustPunchType(m_nClose,TRUE);
	}
	else if((m_Path == PATH_AUTO_ONE) || (m_Path == PATH_AUTO_ZIGZAG))
	{
		m_pWireSetInfor->AdjustAutoOnewayType(m_nClose,TRUE);
		if(m_pWireSetInfor->GetApproachType(0) >= APPROACH_TYPE_HALF)
			m_pWireSetInfor->AdjustAutoHalfType(m_nClose,FALSE);
	}

	if(m_bCoreless)
		m_pWireSetInfor->AdjustCoreless(m_nClose,FALSE);

	for(int i = 1; i < MAX_COLUMN_GRID; i++)
	{
			m_grid.SetCell(WIRE_GRID_APP_EXT_LNG,i,m_pWireSetInfor->GetAppExtLength(i-1));
			m_grid.SetCell(WIRE_GRID_RCT_EXT_LNG,i,m_pWireSetInfor->GetRctExtLengthtext(i-1));

			m_grid.SetCell(WIRE_GRID_APP_EXT_LNG+1,i,m_pWireSetInfor->GetAppNorLength(i-1));
			m_grid.SetCell(WIRE_GRID_RCT_EXT_LNG+1,i,m_pWireSetInfor->GetRctNorLength(i-1));
	}
//	m_grid.SetDisableColor(m_pWireSetInfor->GetCuttingNo());
	m_grid.Redraw();

//	OnInitCondition(TRUE);
//	Reset();
	UpdateData(FALSE);
	
}

void CWireSetDlg::OnApp2nd() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
  CWnd* pWnd;
	if(!m_bApp2nd)
	{
		pWnd = GetDlgItem(IDC_EDT_APP_ELE2);
		pWnd->EnableWindow(FALSE);
		pWnd = GetDlgItem(IDC_EDT_APP_ELE3);
		pWnd->EnableWindow(FALSE);
		
	}
	else
	{
		pWnd = GetDlgItem(IDC_EDT_APP_ELE2);
		pWnd->EnableWindow(TRUE);
		pWnd = GetDlgItem(IDC_EDT_APP_ELE3);
		pWnd->EnableWindow(TRUE);
	}

}

void CWireSetDlg::OnBtnLoad1st() 
{
	// TODO: Add your control notification handler code here
	m_grid.Load1stData();
	UpdateData(FALSE);

}

