// WirePostListSetup.cpp : implementation file
//

#include "stdafx.h"
#include "afxdialogex.h"

#include "WirePostListSetup.h"

#include "../interface/vc/messagedef.h"
#include "../mydraw/global_draw.h"

#include "global_wire.h"
#include "LangManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWirePostListSetup dialog
	CString strInit[NOPRECMT+1] = {_T("HEAD"),_T("TAIL"),_T("SET"),_T("RAPID"),_T("RAPIDINC"),_T("LINE"),_T("LINEINC"),
	  _T("ARCCCW"),_T("ARCCCWINC"),_T("ARCCW"),_T("ARCCWINC"),_T("DIACOM"),_T("DIACOMINC"),_T("DIAOFF"),_T("DIAOFFINC"),_T("DIACOMFST"),
		_T("DIACOMINCFST"),_T("TAPCOMRGT"),_T("TAPCOMNO"),_T("TOOLCHG"),_T("UNITABSINC"),_T("PAUSE"),_T("SEQUENCE"),
		_T("WIREBREAK"),_T("WIREAPPEND"),_T("EOBCLOSE"),_T("CYCLE"),_T("CYCLEINC"),_T("CYCLEFST"),_T("CYCLEINCFST"),
		_T("RAPID4"),_T("RAPIDINC4"),_T("LINE4"),_T("LINEINC4"),_T("ARCCCW4"),_T("ARCCCWINC4"),_T("ARCCW4"),_T("ARCCWINC4"),
		_T("DIACOM4"),_T("DIACOMINC4"),_T("DIAOFF4"),_T("DIAOFFINC4"),_T("DIACOMFST4"),_T("DIACOMINCFST4")};



CWirePostListSetup::CWirePostListSetup(int mode,CString strFile,CWnd* pParent /*=NULL*/)
	: CDialogEx(CWirePostListSetup::IDD, pParent),m_nMode(mode),m_strFile(strFile)
{
	//{{AFX_DATA_INIT(CWirePostListSetup)
	m_bEdit = FALSE;
	//}}AFX_DATA_INIT
	m_strFile = strFile;
}


void CWirePostListSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWirePostListSetup)
	DDX_Control(pDX, IDC_TAB_POST, m_wndTab);
	DDX_Check(pDX, IDC_LOAD_EDIT, m_bEdit);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_LOAD_DB, m_bDBLoad);
}


BEGIN_MESSAGE_MAP(CWirePostListSetup, CDialog)
	//{{AFX_MSG_MAP(CWirePostListSetup)
	ON_MESSAGE(WM_RESET_POST, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnResetFile)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_POST, OnSelchangeTab1)
	ON_BN_CLICKED(IDC_POSTSAVE, OnPostsave)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWirePostListSetup message handlers

void CWirePostListSetup::OnUpdateDialog(BOOL bSave)
{
	m_dlgGeneral.UpDate(bSave);
	m_dlgMCode.UpDate(bSave);
	m_dlgParamSheet.UpDate(bSave);
}

void CWirePostListSetup::OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here

	int idx = m_wndTab.GetCurSel();
	GfxSwitchTabDialog(idx, iNumDialog);
	*pResult = 0;

	if(idx == 0)
	{
		m_dlgParamSheet.UpDate(TRUE);

		m_dlgGeneral.m_iMachType = m_dlgParamSheet.m_iMachType;
		m_dlgGeneral.OnEnableWindowMachType();
		m_dlgGeneral.OnUpdateDialog();
	}
}

void CWirePostListSetup::OnResetFile(WPARAM wParam, LPARAM lParam) 
{
	switch(wParam)
	{
		case 0:
			m_strFile =  (LPTSTR)lParam;
			ReadParameterFile(m_strFile);
			SetWindowText(m_strFile);

			AfxGetApp()->WriteProfileString(_T("POST"), _T("MachName"),m_strFile);
			OnUpdateDialog(FALSE);
			UpdateData(FALSE);
		break;
	}
}

CString CWirePostListSetup::GetPostFileName(int no)
{
	ASSERT(no < 5);
	return m_List.List_Mach[no];
}

void CWirePostListSetup::LoadPostFiles()
{
	CWinApp *pApp = AfxGetApp();
	ZeroMemory(&m_List,sizeof(MACH_LIST));
	for(int i=0; i < NO_MACHINE_NO; i++)
	{
		_tcscpy(m_List.List_Mach[i],g_GetName_Post(i));
	}
	m_List.Select = pApp->GetProfileInt(_T("WIRE_PARAM_SET"), _T("SELECT"),1);
/*	CString strMach;
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_1"),_T("None"));
	_tcscpy(m_List.List_Mach[0],strMach.GetBuffer());
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_2"),_T("None"));
	_tcscpy(m_List.List_Mach[1],strMach.GetBuffer());
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_3"),_T("None"));
	_tcscpy(m_List.List_Mach[2],strMach.GetBuffer());
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_4"),_T("None"));
	_tcscpy(m_List.List_Mach[3],strMach.GetBuffer());
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_5"),_T("None"));
	_tcscpy(m_List.List_Mach[4],strMach.GetBuffer());
	m_List.Select = pApp->GetProfileInt(_T("WIRE_PARAM_SET"), _T("SELECT"),1);
*/
}

BOOL CWirePostListSetup::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here
	LoadPostFiles();

	CString str;
	GetWindowText(str);
	CString strnew;
	strnew.Format(_T("%s-(%s)"),str,m_strFile);
	SetWindowText(strnew);

	ReadParameterFile(m_strFile);

	CRect rc, drc;
	m_wndTab.GetClientRect(rc);
	SetParameter(&m_List);

	switch(m_nMode)
	{
		case WIRE_SAVE:
		{
			m_dlgGeneral.Create(CWirePostPage1::IDD, &m_wndTab);
			m_dlgGeneral.GetClientRect(drc);
			m_dlgGeneral.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

			m_dlgMCode.Create(CWirePostMCodePage::IDD, &m_wndTab);
			m_dlgMCode.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

			m_dlgParamSheet.Create(CWirePostParamPage::IDD, &m_wndTab);
			m_dlgParamSheet.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);
			m_dlgParamSheet.SetHWNDParent(GetSafeHwnd());

			GfxAddTabItem(m_wndTab, 0, _T("Usual"));
			GfxAddTabItem(m_wndTab, 1, _T("Set"));
			GfxAddTabItem(m_wndTab, 2, _T("M Code"));

			m_dlgGeneral.ShowWindow(SW_SHOW);

			GfxSetTabDialog(0, &m_dlgGeneral);
			GfxSetTabDialog(1, &m_dlgParamSheet);
			GfxSetTabDialog(2, &m_dlgMCode);
			m_dlgGeneral.UpdateData(FALSE);
			m_dlgMCode.UpdateData(FALSE);

			m_bDBLoad = AfxGetApp()->GetProfileInt(_T("POST"),_T("DATABASE"),1);
			m_bEdit = AfxGetApp()->GetProfileInt(_T("POST"),_T("BEDIT"),0);
		}break;
	}
	m_List.Select = AfxGetApp()->GetProfileInt(_T("WIRE_PARAM_SET"), _T("SELECT"),0);

	ApplyDialogLabels(this);
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CWirePostListSetup::ReadParameterFile(CString sFineName) 
{
/*	CString strInit[NOPRECMT+1] = {_T("HEAD"),_T("TAIL"),_T("SET"),_T("RAPID"),_T("RAPIDINC"),_T("LINE"),_T("LINEINC"),
	  _T("ARCCCW"),_T("ARCCCWINC"),_T("ARCCW"),_T("ARCCWINC"),_T("DIACOM"),_T("DIACOMINC"),_T("DIAOFF"),_T("DIAOFFINC"),_T("DIACOMFST"),
		_T("DIACOMINCFST"),_T("TAPCOMRGT"),_T("TAPCOMNO"),_T("TOOLCHG"),_T("UNITABSINC"),_T("PAUSE"),_T("SEQUENCE"),
		_T("WIREBREAK"),_T("WIREAPPEND"),_T("EOBCLOSE"),_T("CYCLE"),_T("CYCLEINC"),_T("CYCLEFST"),_T("CYCLEINCFST"),
		_T("RAPID4"),_T("RAPIDINC4"),_T("LINE4"),_T("LINEINC4"),_T("ARCCCW4"),_T("ARCCCWINC4"),_T("ARCCW4"),_T("ARCCWINC4"),
		_T("DIACOM4"),_T("DIACOMINC4"),_T("DIAOFF4"),_T("DIAOFFINC4"),_T("DIACOMFST4"),_T("DIACOMINCFST4")};
*/
	CFile file(sFineName, CFile::modeRead);
	
	UINT len = file.GetLength();
	char *buf = new char[(UINT)len+1];
	file.Read(buf, len);
	CString strbuf(buf, (UINT)len);
	CString strtmp = strbuf;
	CString strsub;
	strsub.Empty();
	file.Close();
	delete [] buf;

	CString strNULL;
	strNULL.Empty();
  int i,j,k,idx;
  for(i = 0; i < NOPRECMT; i++)
	  for(j = 0; j < NO_ARR_2; j++)
		  for(k = 0; k < 3; k++)
				m_strcmt[i][j][k].Empty();


	while(strbuf != strNULL)
	{
		idx = strbuf.Find('\r');
		strtmp = strbuf.Left(idx);
		strbuf = strbuf.Mid(idx+2);

//// find item.

		idx = strtmp.Find(' ');
		strsub = strtmp.Left(idx);
		strtmp = strtmp.Mid(idx+1);
		int nkeyword;
		for(nkeyword = 0; nkeyword < NOPRECMT-1; nkeyword++)
		{
			if(strsub == strInit[nkeyword])
				break;
			else if(nkeyword == NOPRECMT)
			{
				CString str = MAKEINTRESOURCE(IDS_MESSAGE_CL_147);
				AfxMessageBox(str);
				return FALSE;
			}
		}
/////////// %find the % token and replace it.
/*
		idx = strtmp.Find('%');
		if(idx > -1)
			strtmp = '%' + strtmp;
*/
/////////// find the next value.
		j = 0;
		do
		{
			idx = strtmp.Find('(');
			if(idx < 0)
			{
				m_strcmt[nkeyword][j][0] = strtmp;
				break;
			}
			else
			{
				strsub = strtmp.Left(idx);
				strtmp = strtmp.Mid(idx+1);
				m_strcmt[nkeyword][j][0] = strsub;

				idx = strtmp.Find('|');
				strsub = strtmp.Left(idx);
				strtmp = strtmp.Mid(idx+1);
				m_strcmt[nkeyword][j][1] = strsub;

				idx = strtmp.Find(')');
				strsub = strtmp.Left(idx);
				strtmp = strtmp.Mid(idx+1);
				m_strcmt[nkeyword][j][2] = strsub;
			}
			j++;
		} while(strtmp != strNULL);
	}

	SetParameterGeneral();
	SetParameterMCode();
	SetPostParamter();
	return TRUE;
}

void CWirePostListSetup::SetParameter(MACH_LIST *_mList) 
{
	m_dlgGeneral.m_pList = _mList;
	m_dlgParamSheet.m_pList = _mList;
}

BOOL CWirePostListSetup::IsWriteCurLayer()
{
	BOOL rt;
	rt = _tstoi(m_strcmt[SEQUENCE_PAM][8][0]);
	rt &= 1;
	return rt;
}

BOOL CWirePostListSetup::IsRemoveBlank()
{
	BOOL rt;
	rt = _tstoi(m_strcmt[SEQUENCE_PAM][8][0]);
	rt &= 3;
	rt = rt >> 1;
	return rt;
}

int CWirePostListSetup::GetControlID()
{
	int mode = -1;
	return mode;
}

CString CWirePostListSetup::GetAppendHeadBlock()
{
	return m_strcmt[SEQUENCE_PAM][7][1];
}

void CWirePostListSetup::SetPostParamter() 
{
	int nBit;
	m_dlgParamSheet.m_bParamPoint = _tstoi(m_strcmt[PAUSE_PAM][4][1]);
	m_dlgParamSheet.m_b4AxisSplit = _tstoi(m_strcmt[SEQUENCE_PAM][4][1]);
//	m_dlgParamSheet.m_bModeFixed = _tstoi(m_strcmt[PAUSE_PAM][6][2]);
	m_dlgParamSheet.m_iParamPointNo = _tstoi(m_strcmt[SEQUENCE_PAM][5][1]);
	m_dlgParamSheet.m_iParamSqcNo = _tstoi(m_strcmt[SEQUENCE_PAM][0][0]);
	m_dlgParamSheet.m_bToolagre = _tstoi(m_strcmt[SEQUENCE_PAM][1][1]);
	m_dlgParamSheet.m_dMaxRad = _tstof(m_strcmt[SEQUENCE_PAM][1][2]);
	m_dlgParamSheet.m_iParamPgmNo = _tstoi(m_strcmt[SEQUENCE_PAM][12][0]);
	m_dlgParamSheet.m_iParamOffNo = _tstoi(m_strcmt[SEQUENCE_PAM][12][1]);
	m_dlgParamSheet.m_iParamEleNo = _tstoi(m_strcmt[SEQUENCE_PAM][12][2]);
	m_dlgParamSheet.m_bParamOrigin = _tstoi(m_strcmt[SEQUENCE_PAM][6][2]);
	m_dlgParamSheet.m_bPunchCutoff = _tstoi(m_strcmt[PAUSE_PAM][7][0]);
	m_dlgParamSheet.m_bHomeReturn = _tstoi(m_strcmt[PAUSE_PAM][7][2]);
	nBit = _tstoi(m_strcmt[SEQUENCE_PAM][8][0]);
	m_dlgParamSheet.m_bWriteCurLayer = (nBit & 1);
	m_dlgParamSheet.m_bRemoveBlank = ((nBit & 2) >> 1);
	m_dlgParamSheet.m_iMachType = _tstoi(m_strcmt[SEQUENCE_PAM][18][1]);
	m_dlgParamSheet.m_bRapidSqcOutput = _tstoi(m_strcmt[PAUSE_PAM][8][2]);
	m_dlgParamSheet.m_bParamSamePosi = _tstoi(m_strcmt[PAUSE_PAM][5][2]);
	m_dlgParamSheet.m_bWriteCircleInfo  = _tstoi(m_strcmt[UNIT_ABSINC][5][2]) ^ 1;
	m_dlgParamSheet.m_bSplitNumber  = _tstoi(m_strcmt[UNIT_ABSINC][5][0]) ^ 1;

	m_dlgParamSheet.m_sRapid_code = m_strcmt[WIRE_BREAK][7][1];
	m_dlgParamSheet.m_sRapid_code_rct = m_strcmt[WIRE_BREAK][7][2];
}

void CWirePostListSetup::SetParameterGeneral() 
{
	m_dlgGeneral.m_nThread = _tstoi(m_strcmt[PAUSE_PAM][5][1]);
	m_dlgGeneral.m_bCutLength = _tstoi(m_strcmt[PAUSE_PAM][6][1]);
	m_dlgGeneral.m_bModal = _tstoi(m_strcmt[PAUSE_PAM][7][1]);
	m_dlgGeneral.m_bOptStop = _tstoi(m_strcmt[PAUSE_PAM][8][1]);
//	m_dlgGeneral.m_bPauseGrp = _tstoi(m_strcmt[PAUSE_PAM][9][1]);
//	m_dlgGeneral.m_bPauseLast = _tstoi(m_strcmt[PAUSE_PAM][10][1]);
	m_dlgGeneral.m_iAbs = _tstoi(m_strcmt[PAUSE_PAM][11][1]);
	m_dlgGeneral.m_iHeader = _tstoi(m_strcmt[PAUSE_PAM][12][1]);
	m_dlgGeneral.m_iPrgNo = _tstoi(m_strcmt[PAUSE_PAM][13][1]);
	m_dlgGeneral.m_iSqc = _tstoi(m_strcmt[PAUSE_PAM][14][1]);
	m_dlgGeneral.m_iSqcInc = _tstoi(m_strcmt[PAUSE_PAM][15][1]);
	m_dlgGeneral.m_bSplit = _tstoi(m_strcmt[PAUSE_PAM][15][2]);
	m_dlgGeneral.m_bChkCompansation = _tstoi(m_strcmt[PAUSE_PAM][16][1]);
	m_dlgGeneral.m_iSqcNo = _tstoi(m_strcmt[PAUSE_PAM][17][1]);
	m_dlgGeneral.m_bOneAxis = _tstoi(m_strcmt[SEQUENCE_PAM][13][1]);
	m_dlgGeneral.m_iMachType = _tstoi(m_strcmt[SEQUENCE_PAM][18][1]);
	m_dlgGeneral.m_strHead = m_strcmt[SEQUENCE_PAM][9][1];
	m_dlgGeneral.m_nMode = _tstoi(m_strcmt[PAUSE_PAM][18][2]);

	int cnt = _tstoi(m_strcmt[UNIT_ABSINC][5][1]);
	m_dlgGeneral.m_b1stcut = cnt & 1;
	cnt = cnt >> 1;
	m_dlgGeneral.m_bPrint_ZHeight =  cnt & 1;
	cnt = cnt >> 1;
	m_dlgGeneral.m_bCutpnh =  cnt & 1;

	m_noPgm = m_dlgGeneral.m_iPrgNo = AfxGetApp()->GetProfileInt(_T("POST"),_T("PGM_NO"),1);
}

void CWirePostListSetup::SetParameterMCode() 
{
	m_dlgMCode.m_strPause_1 = m_strcmt[PAUSE_PAM][0][0];
	m_dlgMCode.m_strPause_2 = m_strcmt[PAUSE_PAM][1][0];
	m_dlgMCode.m_strPause_3 = m_strcmt[PAUSE_PAM][2][0];

	m_dlgMCode.m_strBlockHead = m_strcmt[SEQUENCE_PAM][7][1];
	m_dlgMCode.m_strBlockTail = m_strcmt[SEQUENCE_PAM][7][2];

	m_dlgMCode.m_strAutoCut = m_strcmt[WIRE_BREAK][1][0];
	m_dlgMCode.m_strAutoThread = m_strcmt[WIRE_APPEND][1][0];

	m_dlgMCode.m_strAutoCut_2 = m_strcmt[WIRE_BREAK][1][1];
	m_dlgMCode.m_strAutoThread_2 = m_strcmt[WIRE_APPEND][1][1];

	m_dlgMCode.m_strAuto1st = m_strcmt[WIRE_BREAK][1][2];
	m_dlgMCode.m_strPunchCut = m_strcmt[PAUSE_PAM][0][2];

	m_dlgMCode.m_strManualCut = m_strcmt[WIRE_BREAK][0][0];
	m_dlgMCode.m_strManualThread = m_strcmt[WIRE_APPEND][0][0];

	m_dlgMCode.m_strWaterJetApply = m_strcmt[WIRE_BREAK][5][1];
	m_dlgMCode.m_strWaterJetRemove = m_strcmt[WIRE_APPEND][5][1];

	m_dlgMCode.m_str4AxisApply = m_strcmt[WIRE_BREAK][6][1];
	m_dlgMCode.m_str4AxisRemove = m_strcmt[WIRE_APPEND][6][1];

	m_dlgMCode.m_strAgieSShead = m_strcmt[SEQUENCE_PAM][0][1];
	m_dlgMCode.m_strAgieSSTail = m_strcmt[SEQUENCE_PAM][0][2];
	m_dlgMCode.m_strAgieSwap = m_strcmt[WIRE_BREAK][3][1];

	m_dlgMCode.m_strMCodeDefHead = m_strcmt[PAUSE_PAM][19][0];
	m_dlgMCode.m_strMCodeDefMid = m_strcmt[PAUSE_PAM][19][1];
	m_dlgMCode.m_strMCodeDefTail = m_strcmt[PAUSE_PAM][19][2];

	m_dlgMCode.m_sNameNC = m_strcmt[SEQUENCE_PAM][9][2];
	m_dlgMCode.m_sNameDrill = m_strcmt[SEQUENCE_PAM][11][2];

	m_dlgMCode.m_iAngPosi = _tstoi(m_strcmt[UNIT_ABSINC][3][0]);
	m_dlgMCode.m_sAngleHead = m_strcmt[UNIT_ABSINC][3][1];
	m_dlgMCode.m_sAngleTail = m_strcmt[UNIT_ABSINC][3][2];

	m_dlgMCode.m_sInitCode = m_strcmt[UNIT_ABSINC][4][1];
	m_dlgMCode.m_sInitCode2nd = m_strcmt[UNIT_ABSINC][4][2];
}

void CWirePostListSetup::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
	OnUpdateDialog(TRUE);
	OnUpDateDlg2Data();
	AfxGetApp()->WriteProfileInt(_T("POST"),_T("BEDIT"),m_bEdit);
	AfxGetApp()->WriteProfileInt(_T("POST"),_T("DATABASE"),m_bDBLoad);
	for(int i=0; i < NO_MACHINE_NO; i++)
	{
		g_SetName_Post(i,m_List.List_Mach[i]);
	}
	AfxGetApp()->WriteProfileInt(_T("POST"),_T("PGM_NO"),m_dlgGeneral.m_iPrgNo);
	AfxGetApp()->WriteProfileInt(_T("WIRE_PARAM_SET"), _T("SELECT"),m_List.Select);
/*
	AfxGetApp()->WriteProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_1"),m_List.List_Mach[0]);
	AfxGetApp()->WriteProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_2"),m_List.List_Mach[1]);
	AfxGetApp()->WriteProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_3"),m_List.List_Mach[2]);
	AfxGetApp()->WriteProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_4"),m_List.List_Mach[3]);
	AfxGetApp()->WriteProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_5"),m_List.List_Mach[4]);
	AfxGetApp()->WriteProfileInt(_T("WIRE_PARAM_SET"), _T("SELECT"),m_List.Select);
*/
	CDialog::OnOK();
}

void CWirePostListSetup::OnCancel() 
{
	// TODO: Add extra cleanup here
	
	CDialog::OnCancel();
}

void CWirePostListSetup::OnUpDateDlg2Data() 
{
	m_strcmt[PAUSE_PAM][4][1].Format(_T("%d"),m_dlgParamSheet.m_bParamPoint);
	m_strcmt[SEQUENCE_PAM][4][1].Format(_T("%d"),m_dlgParamSheet.m_b4AxisSplit);
	m_strcmt[PAUSE_PAM][5][1].Format(_T("%d"),m_dlgGeneral.m_nThread);
	m_strcmt[PAUSE_PAM][5][2].Format(_T("%d"),m_dlgParamSheet.m_bParamSamePosi);
	m_strcmt[PAUSE_PAM][6][1].Format(_T("%d"),m_dlgGeneral.m_bCutLength);
//		m_strcmt[PAUSE_PAM][6][2].Format(_T("%d"),m_dlgParamSheet.m_bModeFixed);
	m_strcmt[PAUSE_PAM][7][1].Format(_T("%d"),m_dlgGeneral.m_bModal);
	m_strcmt[PAUSE_PAM][8][1].Format(_T("%d"),m_dlgGeneral.m_bOptStop);
	m_strcmt[PAUSE_PAM][8][2].Format(_T("%d"),m_dlgParamSheet.m_bRapidSqcOutput);
//		m_strcmt[PAUSE_PAM][9][1].Format(_T("%d"),m_dlgGeneral.m_bPauseGrp);
//		m_strcmt[PAUSE_PAM][10][1].Format(_T("%d"),m_dlgGeneral.m_bPauseLast);
//		m_strcmt[PAUSE_PAM][11][1].Format(_T("%d"),(m_dlgGeneral.m_iAbs == 0) ? TRUE : FALSE);
	m_strcmt[PAUSE_PAM][11][1].Format(_T("%d"),m_dlgGeneral.m_iAbs);
	m_strcmt[PAUSE_PAM][12][1].Format(_T("%d"),m_dlgGeneral.m_iHeader);
	m_strcmt[PAUSE_PAM][13][1].Format(_T("%d"),m_dlgGeneral.m_iPrgNo);
	m_strcmt[PAUSE_PAM][14][1].Format(_T("%d"),m_dlgGeneral.m_iSqc);
	m_strcmt[PAUSE_PAM][15][1].Format(_T("%d"),m_dlgGeneral.m_iSqcInc);
	m_strcmt[PAUSE_PAM][15][2].Format(_T("%d"),m_dlgGeneral.m_bSplit);
	m_strcmt[PAUSE_PAM][16][1].Format(_T("%d"),m_dlgGeneral.m_bChkCompansation);
	m_strcmt[PAUSE_PAM][17][1].Format(_T("%d"),m_dlgGeneral.m_iSqcNo);
	m_strcmt[SEQUENCE_PAM][13][1].Format(_T("%d"),m_dlgGeneral.m_bOneAxis);
//			m_pWireSetInfor->FileSave(dlg.GetPathName());	

m_strcmt[PAUSE_PAM][18][2].Format(_T("%d"),m_dlgGeneral.m_nMode);
m_strcmt[SEQUENCE_PAM][6][2].Format(_T("%d"),m_dlgParamSheet.m_bParamOrigin);
m_strcmt[PAUSE_PAM][7][0].Format(_T("%d"),m_dlgParamSheet.m_bPunchCutoff);
int nBit;
nBit = m_dlgParamSheet.m_bRemoveBlank << 1;
nBit += m_dlgParamSheet.m_bWriteCurLayer;
m_strcmt[SEQUENCE_PAM][8][0].Format(_T("%d"),nBit);
m_strcmt[PAUSE_PAM][7][2].Format(_T("%d"),m_dlgParamSheet.m_bHomeReturn);
m_strcmt[SEQUENCE_PAM][0][0].Format(_T("%d"),m_dlgParamSheet.m_iParamSqcNo);
m_strcmt[SEQUENCE_PAM][1][1].Format(_T("%d"),m_dlgParamSheet.m_bToolagre);
m_strcmt[SEQUENCE_PAM][1][2].Format(_T("%f"),m_dlgParamSheet.m_dMaxRad);
m_strcmt[SEQUENCE_PAM][12][0].Format(_T("%d"),m_dlgParamSheet.m_iParamPgmNo);
m_strcmt[SEQUENCE_PAM][12][1].Format(_T("%d"),m_dlgParamSheet.m_iParamOffNo);
m_strcmt[SEQUENCE_PAM][12][2].Format(_T("%d"),m_dlgParamSheet.m_iParamEleNo);
m_strcmt[SEQUENCE_PAM][18][1].Format(_T("%d"),m_dlgParamSheet.m_iMachType);
m_strcmt[SEQUENCE_PAM][5][1].Format(_T("%d"),m_dlgParamSheet.m_iParamPointNo);
m_strcmt[WIRE_BREAK][7][1] = 	m_dlgParamSheet.m_sRapid_code;
m_strcmt[WIRE_BREAK][7][2]	= m_dlgParamSheet.m_sRapid_code_rct;

/// M Code

	m_strcmt[PAUSE_PAM][19][0] = m_dlgMCode.m_strMCodeDefHead;
	m_strcmt[PAUSE_PAM][19][1] = m_dlgMCode.m_strMCodeDefMid;
	m_strcmt[PAUSE_PAM][19][2] = m_dlgMCode.m_strMCodeDefTail;

	m_strcmt[PAUSE_PAM][0][0] = m_dlgMCode.m_strPause_1;
	m_strcmt[PAUSE_PAM][1][0] = m_dlgMCode.m_strPause_2;
	m_strcmt[PAUSE_PAM][2][0] = m_dlgMCode.m_strPause_3;

	m_strcmt[WIRE_BREAK][1][0] = m_dlgMCode.m_strAutoCut;
	m_strcmt[WIRE_APPEND][1][0] = m_dlgMCode.m_strAutoThread;

	m_strcmt[WIRE_BREAK][1][1] = m_dlgMCode.m_strAutoCut_2;
	m_strcmt[WIRE_APPEND][1][1] = m_dlgMCode.m_strAutoThread_2;

	m_strcmt[WIRE_BREAK][1][2] = m_dlgMCode.m_strAuto1st;
	m_strcmt[PAUSE_PAM][0][2] = m_dlgMCode.m_strPunchCut;

	m_strcmt[WIRE_BREAK][0][0] = m_dlgMCode.m_strManualCut;
	m_strcmt[WIRE_APPEND][0][0] = m_dlgMCode.m_strManualThread;
			
	m_strcmt[WIRE_BREAK][5][1] = m_dlgMCode.m_strWaterJetApply;
	m_strcmt[WIRE_APPEND][5][1] = m_dlgMCode.m_strWaterJetRemove;

	m_strcmt[WIRE_BREAK][6][1] = m_dlgMCode.m_str4AxisApply;
	m_strcmt[WIRE_APPEND][6][1] = m_dlgMCode.m_str4AxisRemove;

	m_strcmt[SEQUENCE_PAM][0][1] = m_dlgMCode.m_strAgieSShead;
	m_strcmt[SEQUENCE_PAM][0][2] = m_dlgMCode.m_strAgieSSTail;
	m_strcmt[WIRE_BREAK][3][1] = m_dlgMCode.m_strAgieSwap;

	m_strcmt[SEQUENCE_PAM][7][1] = m_dlgMCode.m_strBlockHead;
	m_strcmt[SEQUENCE_PAM][7][2] = m_dlgMCode.m_strBlockTail;

	m_strcmt[SEQUENCE_PAM][9][2] = m_dlgMCode.m_sNameNC;
	m_strcmt[SEQUENCE_PAM][11][2] = m_dlgMCode.m_sNameDrill;

	m_strcmt[UNIT_ABSINC][3][0].Format(_T("%d"),m_dlgMCode.m_iAngPosi);
	m_strcmt[UNIT_ABSINC][3][1] = m_dlgMCode.m_sAngleHead;
	m_strcmt[UNIT_ABSINC][3][2] = m_dlgMCode.m_sAngleTail;

	m_strcmt[UNIT_ABSINC][4][1] = m_dlgMCode.m_sInitCode;
	m_strcmt[UNIT_ABSINC][4][2] = m_dlgMCode.m_sInitCode2nd;

	m_strcmt[UNIT_ABSINC][5][0].Format(_T("%d"),m_dlgParamSheet.m_bSplitNumber ^ 1);
	m_strcmt[UNIT_ABSINC][5][2].Format(_T("%d"),m_dlgParamSheet.m_bWriteCircleInfo ^ 1);
	int cnt;
	cnt = m_dlgGeneral.m_b1stcut;
	cnt += (m_dlgGeneral.m_bPrint_ZHeight * 2) 
					+ (m_dlgGeneral.m_bCutpnh * 4);
	m_strcmt[UNIT_ABSINC][5][1].Format(_T("%d"),cnt);
}

void CWirePostListSetup::DefaultSave(CString fname)
{
		CString str,sTemp;
		FILE * file;
		file = NULL;
		_wfopen_s(&file,fname,_T("wt"));
		if(file == NULL)
		{
			CString sTemp;
			sTemp.Format(_T("The file not opend(%s)"),fname);
			AfxMessageBox(sTemp);
			return;
		}
		int nn;
		for(int i = 0; i < NOPRECMT; i++)
		{
			str = strInit[i]+_T(" ");
			for(int j = 0; j < NO_ARR_2; j++)
			{
				sTemp.Empty();
				sTemp += m_strcmt[i][j][0];
				sTemp += '(';
				sTemp += m_strcmt[i][j][1];
				sTemp += '|';
				sTemp += m_strcmt[i][j][2];
				sTemp += ')';

				nn = sTemp.Find('%');
				if(nn >= 0)
				{
					sTemp.Insert(nn,_T("%%"));
				}
				str += sTemp;
			}
			fprintf(file,str+"\n");
		}
		fclose(file);
}
void CWirePostListSetup::OnPostsave() 
{
	// TODO: Add your control notification handler code here
/*	CString strInit[NOPRECMT+1] = {_T("HEAD"),_T("TAIL"),_T("SET"),_T("RAPID"),_T("RAPIDINC"),_T("LINE"),_T("LINEINC"),
	  _T("ARCCCW"),_T("ARCCCWINC"),_T("ARCCW"),_T("ARCCWINC"),_T("DIACOM"),_T("DIACOMINC"),_T("DIAOFF"),_T("DIAOFFINC"),_T("DIACOMFST"),
		_T("DIACOMINCFST"),_T("TAPCOMRGT"),_T("TAPCOMNO"),_T("TOOLCHG"),_T("UNITABSINC"),_T("PAUSE"),_T("SEQUENCE"),
		_T("WIREBREAK"),_T("WIREAPPEND"),_T("EOBCLOSE"),_T("CYCLE"),_T("CYCLEINC"),_T("CYCLEFST"),_T("CYCLEINCFST"),
		_T("RAPID4"),_T("RAPIDINC4"),_T("LINE4"),_T("LINEINC4"),_T("ARCCCW4"),_T("ARCCCWINC4"),_T("ARCCW4"),_T("ARCCWINC4"),
		_T("DIACOM4"),_T("DIACOMINC4"),_T("DIAOFF4"),_T("DIAOFFINC4"),_T("DIACOMFST4"),_T("DIACOMINCFST4")};
*/
	CString strt;
	CString str =_T("post file (*.pst)|*.pst||");
	CFileDialog dlg(FALSE, _T(".pst"), m_strFile , OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );	
	if(dlg.DoModal()==IDOK)
	{
		OnUpdateDialog(TRUE);		
		OnUpDateDlg2Data();
		DefaultSave(dlg.GetPathName());
	}
}


CString CWirePostListSetup::GetBreakCode(int mode)
{
	CString ss;
	ss.Empty();
	if(m_bThread == FALSE)
		return ss;
	switch(m_dlgGeneral.m_nThread)
	{
		case 0:
			ss = m_dlgMCode.m_strManualCut;
			break;
		case 1:
		{
			if(mode <= 3)
				ss = m_dlgMCode.m_strAutoCut;
			else
				ss = m_dlgMCode.m_strAutoCut_2;
		}break;
		case 2:
		{
			if(mode == -1)
				ss = m_dlgMCode.m_strAutoCut;
			else if(mode == THREAD_MANUAL)
				ss = m_dlgMCode.m_strManualCut;
			else  if((mode == THREAD_AUTO) || (mode == THREAD_MANUAL_AUTO))
				ss = m_dlgMCode.m_strAutoCut;
			else
			{
				ss.Empty();
				m_bThread ^= 1;
			}
		}break;
		case 3:
			ss.Empty();
		break;
	}
	m_bThread ^= 1;
	return ss;
}

CString CWirePostListSetup::GetThreadCode(int mode)
{
	CString ss;
	ss.Empty();
	if(m_bThread == TRUE)
		return ss;
	switch(m_dlgGeneral.m_nThread)
	{
		case 0:
			ss = m_dlgMCode.m_strManualThread;
			break;
		case 1:
		{
			if(mode <= 3)
				ss = m_dlgMCode.m_strAutoThread;
			else
				ss = m_dlgMCode.m_strAutoThread_2;
		}break;
		case 2:
		{
			if(mode == -1)
				ss = m_dlgMCode.m_strAutoThread;
			else if((mode == THREAD_MANUAL) || (mode == THREAD_MANUAL_AUTO))
				ss = m_dlgMCode.m_strManualThread;
			else if(mode == THREAD_AUTO)
				ss = m_dlgMCode.m_strAutoThread;
		}break;
		case 3:
			ss.Empty();
		break;
	}
	m_bThread ^= 1;
	return ss;
}


CString CWirePostListSetup::GetUnitAbsIncr()
{
	return m_dlgGeneral.IsAbsolutMode() == 1 ? m_strcmt[UNIT_ABSINC][0][0] : m_strcmt[UNIT_ABSINC][1][0];
}

int CWirePostListSetup::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	// TODO: Add your specialized creation code here
	
	return 0;
}


void CWirePostListSetup::OnClose()
{
	// TODO: Add your message handler code here and/or call the base class.

	CDialogEx::OnClose();
}
