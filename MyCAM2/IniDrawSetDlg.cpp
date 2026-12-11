// IniDrawSetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "IniDrawSetDlg.h"
#include "afxdialogex.h"

#include "..\\Interface\\VC\\messagedef.h"
#include "..\Interface\VC\globalArr.h"
#include "LangApply.h"

// CIniDrawSetDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CIniDrawSetDlg, CDialogEx)

CIniDrawSetDlg::CIniDrawSetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CIniDrawSetDlg::IDD, pParent)
{

	m_dCircle_tol = 0.0f;
	m_fPoint_size = 0.0f;
	m_fSpline_Step = 0.0f;
	m_dHt_Text = 0.0;
	m_nPixelSel = 0;
	m_bLngMinEnt = 0.0;
	m_dHt_Prt = 0.0;
	m_dHt_Dim = 0.0;
	m_DimAsize = 0.25;
	m_DimGap = 0.25;
	m_bItemMask = FALSE;
	m_dSaveTime = 0.0;
	m_nSnap = 0;
}

CIniDrawSetDlg::~CIniDrawSetDlg()
{
}

void CIniDrawSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_INI_DRAW_ARC, m_dCircle_tol);
	DDX_Text(pDX, IDC_INI_POINT_SIZE, m_fPoint_size);
	DDX_Text(pDX, IDC_INI_SPLINE_STEP, m_fSpline_Step);
	DDX_Text(pDX, IDC_INI_HT_TEXT, m_dHt_Text);
	DDX_Check(pDX, IDC_INI_DRAW_RBTN, m_bRbtn);
	DDX_Check(pDX, IDC_INI_SHOW_MSGBOX, m_bShowMsg);
	DDX_Text(pDX, IDC_INI_SEL_PIXEL, m_nPixelSel);
	DDX_Text(pDX, IDC_INI_DRAW_MIN_LNG, m_bLngMinEnt);
	DDX_Check(pDX, IDC_INI_RECT_POLYGON, m_bRectPolygon);
	DDX_Text(pDX, IDC_INI_HT_TEXT_PRT, m_dHt_Prt);
	DDX_Text(pDX, IDC_INI_HT_TEXT_DIM, m_dHt_Dim);
	DDX_Text(pDX, IDC_INI_DIM_ASIZE, m_DimAsize);
	DDX_Text(pDX, IDC_INI_DIM_GAP, m_DimGap);
	
	
	DDX_Check(pDX, IDC_MASK_RVS, m_bItemMask);
	DDX_Text(pDX, IDC_CUT_COLOR_0, m_color[0]);
	DDX_Text(pDX, IDC_CUT_COLOR_1, m_color[1]);
	DDX_Text(pDX, IDC_CUT_COLOR_2, m_color[2]);
	DDX_Text(pDX, IDC_CUT_COLOR_3, m_color[3]);
	DDX_Text(pDX, IDC_CUT_COLOR_4, m_color[4]);
	DDX_Text(pDX, IDC_CUT_COLOR_5, m_color[5]);
	DDX_Text(pDX, IDC_CUT_COLOR_6, m_color[6]);
	DDX_Text(pDX, IDC_CUT_COLOR_7, m_color[7]);
	DDX_Text(pDX, IDC_CUT_COLOR_8, m_color[8]);
	DDX_Text(pDX, IDC_CUT_COLOR_9, m_color[9]);
	DDX_Text(pDX, IDC_CUT_COLOR_10, m_color[10]);
	DDX_Text(pDX, IDC_INI_SAVE_TIME, m_dSaveTime);
}



BEGIN_MESSAGE_MAP(CIniDrawSetDlg, CDialogEx)
	ON_COMMAND_RANGE(IDC_CUT_COLOR_0,IDC_CUT_COLOR_9, OnSetColorNumber)
	ON_COMMAND_RANGE(IDC_CHK_SNAP_0,IDC_CHK_SNAP_7, OnSetSnapNumber)
	ON_BN_CLICKED(IDC_INI_SEL_FONT, &CIniDrawSetDlg::OnBnClickedSelFont)

END_MESSAGE_MAP()


// CIniDrawSetDlg 메시지 처리기입니다.

void CIniDrawSetDlg::OnSetColorNumber(UINT nID)
{
	int no = nID - IDC_CUT_COLOR_0;
	CString str;
	int val;
	GetDlgItemText(nID,str);
	val = _ttoi(str);
	m_color[no] = val;
}

void CIniDrawSetDlg::OnSetSnapNumber(UINT nID)
{
	UINT bt = 0;
	int no = nID - IDC_CHK_SNAP_0;
	bt = 1 << no;
	m_nSnap ^= bt;
//	BOOL chk;
//	chk = ((CButton*)GetDlgItem(nID))->GetCheck();
//	((CButton*)GetDlgItem(nID+1))->SetCheck(TRUE);
//UpdateData(FALSE);
}

void CIniDrawSetDlg::SetSnapNumber()
{
	UINT bt,nID;
	nID = IDC_CHK_SNAP_0;
	BOOL chk;
	for(int i=0; i < 8; i++)
	{
		bt = 1 << i;
		if((m_nSnap & bt) > 0)
			((CButton*)GetDlgItem(nID))->SetCheck(BST_CHECKED);
		nID++;
	}
}

void CIniDrawSetDlg::UpDate(double * pdoubleArr ,BOOL bSave)
{
	if(bSave)
	{
		UpdateData(bSave);

		UINT bBit;
		bBit = (UINT)pdoubleArr[CHECK_ARROW];
		bBit |= m_bRbtn << G_CHK_RBUTTON;
		bBit |= m_bShowMsg << G_SHOW_MESSAGEBOX;
		bBit |= m_bRectPolygon << G_RECT_POLYGON;
		bBit |= m_bItemMask << G_MAST_RVS;

		pdoubleArr[CHECK_ARROW] = (double)bBit;
		pdoubleArr[g_ini_CIRCLE_TOL] = m_dCircle_tol;
		pdoubleArr[g_ini_SPLINE_STEP] = m_fSpline_Step;
		pdoubleArr[g_ini_POINT_SIZE] = m_fPoint_size;
		pdoubleArr[g_ini_HT_TEXT] = m_dHt_Text;
		pdoubleArr[g_ini_HT_TEXT_PRT] = m_dHt_Prt;
		pdoubleArr[g_ini_SEL_PIXEL] = m_nPixelSel;
		pdoubleArr[g_ini_INGORE_ENT_LENGTH] = m_bLngMinEnt;
		pdoubleArr[g_ini_HT_DIM] = m_dHt_Dim;
		pdoubleArr[g_ini_DIM_ASIZE] = m_DimAsize;
		pdoubleArr[g_ini_DIM_GAP] = m_DimGap;
		pdoubleArr[g_ini_SAVETIME] = m_dSaveTime;

		pdoubleArr[g_CUT_COLOT_0] = m_color[0];
		pdoubleArr[g_CUT_COLOT_1] = m_color[1];
		pdoubleArr[g_CUT_COLOT_2] = m_color[2];
		pdoubleArr[g_CUT_COLOT_3] = m_color[3];
		pdoubleArr[g_CUT_COLOT_4] = m_color[4];
		pdoubleArr[g_CUT_COLOT_5] = m_color[5];
		pdoubleArr[g_CUT_COLOT_6] = m_color[6];
		pdoubleArr[g_CUT_COLOT_7] = m_color[7];
		pdoubleArr[g_CUT_COLOT_8] = m_color[8];
		pdoubleArr[g_CUT_COLOT_9] = m_color[9];
		pdoubleArr[g_CUT_COLOT_10] = m_color[10];
		pdoubleArr[BIT_SNAP_MODE] = (double)m_nSnap;
	}
	else
	{
		UINT bBit;
		bBit = (UINT)pdoubleArr[CHECK_ARROW];
		m_dCircle_tol = pdoubleArr[g_ini_CIRCLE_TOL];
		m_fSpline_Step = pdoubleArr[g_ini_SPLINE_STEP];
		m_fPoint_size = pdoubleArr[g_ini_POINT_SIZE];
		m_dHt_Text = pdoubleArr[g_ini_HT_TEXT];
		m_dHt_Prt = pdoubleArr[g_ini_HT_TEXT_PRT];
		m_bLngMinEnt = pdoubleArr[g_ini_INGORE_ENT_LENGTH];
		m_dSaveTime = pdoubleArr[g_ini_SAVETIME];
		m_dHt_Dim = pdoubleArr[g_ini_HT_DIM];
		m_DimAsize = pdoubleArr[g_ini_DIM_ASIZE];
		m_DimGap = pdoubleArr[g_ini_DIM_GAP];

		m_color[0] = (int)pdoubleArr[g_CUT_COLOT_0];
		m_color[1] = (int)pdoubleArr[g_CUT_COLOT_1];
		m_color[2] = (int)pdoubleArr[g_CUT_COLOT_2];
		m_color[3] = (int)pdoubleArr[g_CUT_COLOT_3];
		m_color[4] = (int)pdoubleArr[g_CUT_COLOT_4];
		m_color[5] = (int)pdoubleArr[g_CUT_COLOT_5];
		m_color[6] = (int)pdoubleArr[g_CUT_COLOT_6];
		m_color[7] = (int)pdoubleArr[g_CUT_COLOT_7];
		m_color[8] = (int)pdoubleArr[g_CUT_COLOT_8];
		m_color[9] = (int)pdoubleArr[g_CUT_COLOT_9];
		m_color[10] = (int)pdoubleArr[g_CUT_COLOT_10];
		if(m_color[10] == 0)
			m_color[10] = 251;
		m_nSnap = (UINT)pdoubleArr[BIT_SNAP_MODE];
		m_bRbtn = bBit & 0x20;
		m_bRbtn >>= G_CHK_RBUTTON;
		m_bShowMsg = bBit & 0x1000;
		m_bShowMsg >>= G_SHOW_MESSAGEBOX;
		m_bRectPolygon = bBit & 0x4000;
		m_bRectPolygon >>= G_RECT_POLYGON;

		m_bItemMask = bBit & 0x1000000;
		m_bItemMask >>= G_MAST_RVS;

		m_nPixelSel = (int)pdoubleArr[g_ini_SEL_PIXEL];
		SetSnapNumber();
		UpdateData(bSave);
	}
}



BOOL CIniDrawSetDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN)
		{
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return TRUE;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


BOOL CIniDrawSetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	ApplyDialogLabels(this);
	SetDlgItemText(IDC_INI_DRAW_RBTN, LS(LID_INI_DRAW_RBTN));
	SetDlgItemText(IDC_INI_SEL_FONT, _T("폰트선택"));
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CIniDrawSetDlg::OnBnClickedSelFont()
{
	// text font (SHX) selection for single-line text; path saved to <exe>\font\textfont.cfg
	TCHAR szExe[MAX_PATH] = {0};
	GetModuleFileName(NULL, szExe, MAX_PATH);
	CString strDir = szExe;
	strDir = strDir.Left(strDir.ReverseFind(_T('\\')) + 1) + _T("font\\");

	CFileDialog dlg(TRUE, _T("shx"), NULL,
		OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,
		_T("SHX Font (*.shx)|*.shx|All Files (*.*)|*.*||"), this);
	dlg.m_ofn.lpstrInitialDir = strDir;
	if (dlg.DoModal() != IDOK)
		return;

	CString strPath = dlg.GetPathName();

	CString strCfg = strDir + _T("textfont.cfg");
	CFile file;
	if (file.Open(strCfg, CFile::modeCreate | CFile::modeWrite))
	{
		file.Write((LPCTSTR)strPath, strPath.GetLength() * sizeof(TCHAR));
		file.Close();
	}

	SetDlgItemText(IDC_INI_SEL_FONT, dlg.GetFileName());
}
