// WirePostPage1.cpp : implementation file
//

#include "stdafx.h"
#include "PostHeaderDlg.h"
#include "afxdialogex.h"

#include "..\mydraw\WireSetInfor.h"
#include "WirePostPage1.h"
#include "LangManager.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWirePostPage1 dialog


CWirePostPage1::CWirePostPage1(CWnd* pParent /*=NULL*/)
	: CDialogEx(CWirePostPage1::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWirePostPage1)
	m_iAbs = 0;
	m_iSqc = -1;
	m_nThread = 0;
	m_iHeader = -1;
	m_strCmt = _T("");
	m_sCutHgt = _T("");
	m_bCutLength = FALSE;
	m_bModal = FALSE;
	m_dMoldHgt = 0.0;
	m_bOptStop = FALSE;
	m_dPgmHgt = 0.0;
	m_bOneAxis = FALSE;
	m_iPrgNo = 0;
	m_sRpdHgt = _T("");
	m_bSplit = FALSE;
	m_iSqcInc = 0;
	m_iSqcNo = 0;
	m_nMode = 0;
	m_bChkCompansation = FALSE;
	m_bPrint_ZHeight = m_b1stcut = FALSE;
	//}}AFX_DATA_INIT
	m_psHeaderArr = new CStringArray;
	CString str;
	for(int i = 0; i < 50; i++)
	{
		str.Empty();
		m_psHeaderArr->Add(str);
	}
}


void CWirePostPage1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWirePostPage1)
	DDX_Radio(pDX, IDC_ABS, m_iAbs);
	DDX_Radio(pDX, IDC_SQC, m_iSqc);
	DDX_CBIndex(pDX, IDC_COMBO_HEADER, m_iHeader);
	DDX_Text(pDX, IDC_COMMENT, m_strCmt);
	DDX_Text(pDX, IDC_CUT_HGT, m_sCutHgt);
	DDX_Check(pDX, IDC_CUTLENGTH, m_bCutLength);
	DDX_Check(pDX, IDC_MODAL, m_bModal);
	DDX_Text(pDX, IDC_MOLD_HGT, m_dMoldHgt);
	DDX_Check(pDX, IDC_OPTSTOP, m_bOptStop);
	DDX_Text(pDX, IDC_PGM_HGT, m_dPgmHgt);
	DDX_Check(pDX, IDC_POST_ONEAXIS, m_bOneAxis);
	DDX_Text(pDX, IDC_PRGNO, m_iPrgNo);
	DDX_Text(pDX, IDC_RELIFE_HGT, m_sRpdHgt);
	DDX_Check(pDX, IDC_SPLIT, m_bSplit);
	DDX_Text(pDX, IDC_SQCINC, m_iSqcInc);
	DDX_Text(pDX, IDC_SQCNO, m_iSqcNo);
	DDX_Check(pDX, IDC_CHK_COMPAN, m_bChkCompansation);
	DDX_Check(pDX, IDC_CHK_ORG_BRK, m_b1stcut);
	//}}AFX_DATA_MAP
	DDX_Radio(pDX, IDC_WIRE_THREAD_0, m_nThread);
	DDX_Check(pDX, IDC_CHK_PRINT_Z, m_bPrint_ZHeight);
	DDX_Check(pDX, IDC_CHK_PRINT_Z2, m_bCutpnh);
	DDX_Check(pDX, IDC_WINDOW_ONLY, m_bWindow_Only);
}


BEGIN_MESSAGE_MAP(CWirePostPage1, CDialog)
	//{{AFX_MSG_MAP(CWirePostPage1)
	ON_CBN_SELCHANGE(IDC_COMBO_HEADER, OnSelchangeComboHeader)
	ON_EN_KILLFOCUS(IDC_CUT_HGT, OnKillfocusCutHgt)
	ON_EN_CHANGE(IDC_CUT_HGT, OnChangeCutHgt)
	ON_COMMAND_RANGE(IDC_FILE_0,IDC_FILE_4, OnMachSel)
	//}}AFX_MSG_MAP
	ON_WM_DESTROY()
	ON_WM_CLOSE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWirePostPage1 message handlers

BOOL CWirePostPage1::OnInitDialog() 
{
	CDialog::OnInitDialog();
	ApplyDialogLabels(this);
	
	// TODO: Add extra initialization here
	CWinApp *pApp = AfxGetApp();
	CString str;
	
	OnUpdateDialog();

	GetWindowText(str);
	CString strnew;
	strnew.Format(_T("%s-(%s)"),str,pApp->GetProfileString(_T("POST"), _T("Name")));
	SetWindowText(strnew);

	str = pApp->GetProfileString(_T("POST_INI"), _T("HEIGHT"),_T("50,0,10,10"));
	strnew = str.Left(str.Find(',')-1);
	m_dMoldHgt = _tstof(strnew);
	str = str.Mid(str.Find(',')+1);

	strnew = str.Left(str.Find(',')-1);
	m_dPgmHgt = _tstof(strnew);
	str = str.Mid(str.Find(',')+1);

	m_sRpdHgt = str.Left(str.Find(','));
	m_sCutHgt = str.Mid(str.Find(',')+1);
  m_iPrgNo = pApp->GetProfileInt(_T("POST"), _T("PGM_NO"),1);
//  m_iPrgNo = pApp->GetProfileInt(_T("POST"), _T("PGNO"),1);
	m_iPrgNo++;
	if(m_iPrgNo >= 9999)
		m_iPrgNo = 1;

	UpdateData(FALSE);
///////////////////////////////////////
	// read the file.
  CFile file;
	CString strPath;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	if(m_strHead.GetLength() <= 0)
		m_strHead = _T("post\\preset");
	else
		m_strHead = _T("post\\") + m_strHead;
	m_strFile = strPath + m_strHead + _T(".hed");

	if(file.Open(m_strFile, CFile::modeReadWrite))
	{
		ULONGLONG len = file.GetLength();
		char *buf = new char[len+1];
		file.Read(buf, len);
		CString strbuf(buf, len);
		file.Close();
		delete [] buf;
		CString strtmp;

		int j = 0;
		int idx;
		while((strbuf != "") && (j < 50))
		{
			idx = strbuf.Find('\r');
			strtmp = strbuf.Left(idx);
			strbuf = strbuf.Mid(idx+2);
			m_psHeaderArr->SetAt(j++,strtmp);
		}
	}
	else
		AfxMessageBox(_T("File not found ") + m_strFile);

	int nPos = 0;

//	SetMachineName();
	SetParameter();
	m_bWindow_Only = FALSE;
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CWirePostPage1::SetParameter()
{
/*	m_nThread = _tstoi(m_strcmt[21][5][1]);
	m_bCutLength = _tstoi(m_strcmt[21][6][1]);
	m_bModal = _tstoi(m_strcmt[21][7][1]);
	m_bOptStop = _tstoi(m_strcmt[21][8][1]);
//	m_bPauseGrp = _tstoi(m_strcmt[21][9][1]);
//	m_bPauseLast = _tstoi(m_strcmt[21][10][1]);
	m_iAbs = _tstoi(m_strcmt[21][11][1]);
	m_iHeader = _tstoi(m_strcmt[21][12][1]);
	m_iPrgNo = _tstoi(m_strcmt[21][13][1]);
	m_iSqc = _tstoi(m_strcmt[21][14][1]);
	m_iSqcInc = _tstoi(m_strcmt[21][15][1]);
	m_bSplit = _tstoi(m_strcmt[21][15][2]);
	m_bChkCompansation = _tstoi(m_strcmt[21][16][1]);
	m_iSqcNo = _tstoi(m_strcmt[21][17][1]);
	m_bOneAxis = _tstoi(m_strcmt[22][13][1]);
	m_iMachType = _tstoi(m_strcmt[22][18][1]);
	m_strHead = m_strcmt[22][9][1];
	m_nMode = _tstoi(m_strcmt[21][18][2]);

	int cnt = _tstoi(m_strcmt[20][5][1]);
	m_b1stcut = cnt & 1;
	cnt = cnt >> 1;
	m_bPrint_ZHeight =  cnt & 1;

	m_noPgm = m_iPrgNo = AfxGetApp()->GetProfileInt(_T("POST"),_T("PGM_NO"),1);
*/
}

void CWirePostPage1::SetMachineName()
{
	int ii,noMach;
	CString str;
	noMach = 0;
	for(UINT i=0; i < NO_MACHINE_NO; i++)
	{
		str = m_pList->List_Mach[i];
		ii = str.ReverseFind('\\');
		str = str.Mid(ii+1);
		ii = str.ReverseFind('.');
		str = str.Left(ii);
		if(str.IsEmpty())
			str.LoadString(IDS_MESSAGE_CL_183);
		else
			noMach |= 1 << i;
		SetDlgItemText(i+IDC_FILE_0,str);
	}

	CheckDlgButton(IDC_FILE_0,m_pList->Select & 1);
	CheckDlgButton(IDC_FILE_1,m_pList->Select & 2);
	CheckDlgButton(IDC_FILE_2,m_pList->Select & 4);
	CheckDlgButton(IDC_FILE_3,m_pList->Select & 8);
	CheckDlgButton(IDC_FILE_4,m_pList->Select & 0x10);
	GetDlgItem(IDC_FILE_0)->EnableWindow(((noMach & 1) > 0) ? TRUE : FALSE);
	GetDlgItem(IDC_FILE_1)->EnableWindow(((noMach & 2) > 0) ? TRUE : FALSE);
	GetDlgItem(IDC_FILE_2)->EnableWindow(((noMach & 4) > 0) ? TRUE : FALSE);
	GetDlgItem(IDC_FILE_3)->EnableWindow(((noMach & 8) > 0) ? TRUE : FALSE);
	GetDlgItem(IDC_FILE_4)->EnableWindow(((noMach & 0x10) > 0) ? TRUE : FALSE);
}

double CWirePostPage1::GetDecreaseLength()
{
	return fabs(_tstof(m_sRpdHgt));
}
void CWirePostPage1::OnEnableWindowMachType()
{
	switch (m_iMachType)
	{
		case MACH_NORMAL:
		{
			GetDlgItem(IDC_POST_CORNER)->EnableWindow(FALSE);
			GetDlgItem(IDC_POST_PRODUCT_HT)->EnableWindow(FALSE);
			GetDlgItem(IDC_POST_MOVE_HT)->EnableWindow(FALSE);
			GetDlgItem(IDC_POST_CUT_HT)->EnableWindow(FALSE);
			GetDlgItem(IDC_POST_PGM_HT)->EnableWindow(FALSE);
			GetDlgItem(IDC_MOLD_HGT)->EnableWindow(FALSE);
			GetDlgItem(IDC_RELIFE_HGT)->EnableWindow(FALSE);
			GetDlgItem(IDC_PGM_HGT)->EnableWindow(FALSE);
			GetDlgItem(IDC_CUT_HGT)->EnableWindow(FALSE);
		}break;
		default:
		{
			GetDlgItem(IDC_POST_CORNER)->EnableWindow(TRUE);
			GetDlgItem(IDC_POST_PRODUCT_HT)->EnableWindow(TRUE);
			GetDlgItem(IDC_POST_MOVE_HT)->EnableWindow(TRUE);
			GetDlgItem(IDC_POST_CUT_HT)->EnableWindow(TRUE);
			GetDlgItem(IDC_POST_PGM_HT)->EnableWindow(TRUE);
			GetDlgItem(IDC_MOLD_HGT)->EnableWindow(TRUE);
			GetDlgItem(IDC_RELIFE_HGT)->EnableWindow(TRUE);
			GetDlgItem(IDC_PGM_HGT)->EnableWindow(TRUE);
			GetDlgItem(IDC_CUT_HGT)->EnableWindow(TRUE);
		}break;
	}
}

void CWirePostPage1::OnUpdateDialog()
{
	CString str;
//	int iMachType = 3;
	switch (m_iMachType)
	{
		case MACH_NORMAL:
			{  // not used
				GetDlgItem(IDC_POST_PRODUCT_HT)->EnableWindow(FALSE);
				GetDlgItem(IDC_POST_MOVE_HT)->EnableWindow(FALSE);
				GetDlgItem(IDC_POST_CUT_HT)->EnableWindow(FALSE);
				GetDlgItem(IDC_POST_PGM_HT)->EnableWindow(FALSE);
				GetDlgItem(IDC_MOLD_HGT)->EnableWindow(FALSE);
				GetDlgItem(IDC_RELIFE_HGT)->EnableWindow(FALSE);
				GetDlgItem(IDC_PGM_HGT)->EnableWindow(FALSE);
				GetDlgItem(IDC_CUT_HGT)->EnableWindow(FALSE);
				GetDlgItem(IDC_POST_CORNER)->EnableWindow(FALSE);
			}
			break;
/*		case 1:
			{  // waterjet
				str.LoadString(IDS_MESSAGE_CL_198);
				SetDlgItemText(IDC_POST_CORNER,str);

				str.LoadString(IDS_MESSAGE_CL_191);
				SetDlgItemText(IDC_POST_MOVE_HT,str);

				str.LoadString(IDS_MESSAGE_CL_192);
				SetDlgItemText(IDC_POST_CUT_HT,str);

				str.LoadString(IDS_MESSAGE_CL_193);
				SetDlgItemText(IDC_POST_PRODUCT_HT,str);

				str.LoadString(IDS_MESSAGE_CL_194);
				SetDlgItemText(IDC_POST_PGM_HT,str);

				str.LoadString(IDS_MESSAGE_CL_195);
				SetDlgItemText(IDC_POST_FEED_RATE,str);
			}
			break;
		case 2:
			{  // machine type
				str.LoadString(IDS_MESSAGE_CL_204);
				SetDlgItemText(IDC_POST_CORNER,str);

				str.LoadString(IDS_MESSAGE_CL_199);
				SetDlgItemText(IDC_POST_PRODUCT_HT,str);

				str.LoadString(IDS_MESSAGE_CL_200);
				SetDlgItemText(IDC_POST_MOVE_HT,str);

				str.LoadString(IDS_MESSAGE_CL_201);
				SetDlgItemText(IDC_POST_CUT_HT,str);

				str.LoadString(IDS_MESSAGE_CL_202);
				SetDlgItemText(IDC_POST_PGM_HT,str);

				GetDlgItem(IDC_PGM_HGT)->EnableWindow(FALSE);
				GetDlgItem(IDC_POST_PGM_HT)->EnableWindow(FALSE);
			}
			break;
*/
		case MACH_CHARMILL_CMD:
		{  // charmill
			str.LoadString(IDS_MESSAGE_CL_203);
			SetDlgItemText(IDC_POST_CORNER,str);

			str.LoadString(IDS_MESSAGE_CL_205);
			SetDlgItemText(IDC_POST_PRODUCT_HT,str);

			str.LoadString(IDS_MESSAGE_CL_207);
			SetDlgItemText(IDC_POST_MOVE_HT,str);

			str.LoadString(IDS_MESSAGE_CL_208);
			SetDlgItemText(IDC_POST_CUT_HT,str);

			str.LoadString(IDS_MESSAGE_CL_206);
			SetDlgItemText(IDC_POST_PGM_HT,str);

		}	break;
	}
	SetMachineName();
	UpdateData(FALSE);
}

void CWirePostPage1::UpDate(BOOL bSave)
{
	UpdateData(bSave);
	int chk;
	BOOL rt;
	chk = 1;
	for(int i=0; i < NO_MAX_MACHINE; i++)
	{
	  rt = GetDlgItem(IDC_FILE_0+i)->IsWindowEnabled();
		if(rt == FALSE)
		{
			if((m_pList->Select & chk) > 0)
				m_pList->Select -= chk;
		}
		chk <<= 1;
	}

	CString str;
	str.Format(_T("%0.3f,%0.3f,%s,%s"),m_dMoldHgt,m_dPgmHgt,m_sRpdHgt,m_sCutHgt);
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("POST_INI"), _T("HEIGHT"),str);
  pApp->WriteProfileInt(_T("POST"), _T("PGNO"),m_iPrgNo);
}

int CWirePostPage1::GetDecreaseRadius(int type, double dfeed, double rad)
{
	int nfeed;
	if(type == 1)
		return (int)dfeed;
	if((m_iHeader > 0) && (m_iHeader < 11))
	{
		CString str,sRad,sPercent;
		double dRad,dPercent;
		int j;
		for(int i = 0; i < 5; i++)
		{
			str = m_psHeaderArr->GetAt(m_iHeader * 5 - 5 + i);
			str.TrimLeft();
			str.TrimRight();
			str = str.Mid(1);
			j = str.Find('=');
			sRad = str.Left(j);
			sPercent = str.Mid(j+1);
			dRad = _tstof(sRad);
			dPercent = _tstof(sPercent);
			if(rad <= dRad)
			{
				nfeed = (int)(dfeed / 100. * dPercent);
				return nfeed;
			}
		}
	}
	return (int)dfeed;
}


void CWirePostPage1::OnSelchangeComboHeader() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	if((m_iHeader > 0) && ((m_iHeader < 11)))
	{
		CPostHeaderDlg dlg(m_iHeader,m_psHeaderArr,NULL);
		if(dlg.DoModal() == IDOK)
		{
			m_psHeaderArr->SetAt((m_iHeader * 5 - 5),dlg.m_sHead1);
			m_psHeaderArr->SetAt((m_iHeader * 5 - 4),dlg.m_sHead2);
			m_psHeaderArr->SetAt((m_iHeader * 5 - 3),dlg.m_sHead3);
			m_psHeaderArr->SetAt((m_iHeader * 5 - 2),dlg.m_sHead4);
			m_psHeaderArr->SetAt((m_iHeader * 5 - 1),dlg.m_sHead5);
			if(dlg.m_bSave)
			{
				FILE * file;
				file = fopen((LPCSTR)(LPCTSTR)m_strFile,"wt");
				CString str;
				for(int i = 0; i < 50; i++)
				{
					str.Format(_T("%s\n"),m_psHeaderArr->GetAt(i));
					fprintf(file,(LPCSTR)(LPCTSTR)str);
				}
				fclose(file);
			}
		}
	}

}


void CWirePostPage1::OnKillfocusCutHgt() 
{
	// TODO: Add your control notification handler code here
}

void CWirePostPage1::OnChangeCutHgt() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
 UpdateData(TRUE);
 m_dMoldHgt = _tstof(m_sCutHgt);
 UpdateData(FALSE);
	
}

void CWirePostPage1::OnMachSel(UINT nID)
{
	UINT no = nID - IDC_FILE_0;
	int idx = 1 << no;
	m_pList->Select ^= idx;
}

void CWirePostPage1::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: Add your message handler code here.
}


void CWirePostPage1::OnClose()
{
	// TODO: Add your message handler code here and/or call the base class.
	CDialogEx::OnClose();
}
