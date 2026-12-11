// InsertCommand.cpp : implementation file.
//

#include "stdafx.h"
#include "InsertCommand.h"
#include "LangManager.h"
#include "afxdialogex.h"

#include "../MyDraw/Global_draw.h"
// CInsertCommand dialog.

IMPLEMENT_DYNAMIC(CInsertCommand, CDialogEx)

CInsertCommand::CInsertCommand(CCl_Ele ** pEle,CWnd* pParent /*=NULL*/)
	: CDialogEx(CInsertCommand::IDD, pParent),m_pEle(pEle)
{
	m_nCol = 0;
}

CInsertCommand::~CInsertCommand()
{
}

void CInsertCommand::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_MACH, m_ListMach);
	DDX_Text(pDX, IDC_INS_0, m_sz[0]);
	DDX_Text(pDX, IDC_INS_1, m_sz[1]);
	DDX_Text(pDX, IDC_INS_2, m_sz[2]);
	DDX_Text(pDX, IDC_INS_3, m_sz[3]);
	DDX_Text(pDX, IDC_INS_4, m_sz[4]);
	DDX_Text(pDX, IDC_INS_5, m_sz[5]);
	DDX_Text(pDX, IDC_INS_6, m_sz[6]);
	DDX_Text(pDX, IDC_INS_7, m_sz[7]);
	DDX_Text(pDX, IDC_INS_8, m_sz[8]);
	DDX_Text(pDX, IDC_INS_9, m_sz[9]);
	DDX_Check(pDX, IDC_CMD_ALL_WRITE, m_bWriteAll);
	DDX_Radio(pDX, IDC_COL_0, m_nCol);
}


BEGIN_MESSAGE_MAP(CInsertCommand, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_MACH, &CInsertCommand::OnSelchangeComboMach)
END_MESSAGE_MAP()


// CInsertCommand message handlers.
CString  CInsertCommand::FilterMachineName(int no,CString str)
{
	int ii;
	CString szTemp;
	ii = str.ReverseFind('\\');
	str = str.Mid(ii+1);
	ii = str.ReverseFind('.');
	szTemp = str.Left(ii);
	if(szTemp.IsEmpty())
		szTemp.Format(_T("%s-%d"),str,no);
	return szTemp;
}



BOOL CInsertCommand::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	ApplyDialogLabels(this);

	// TODO:  Add extra initialization here.
	int id = IDC_INS_0;
	for(int i=0; i < 10; i++)
	{
		if(m_pEle[i] == NULL)
			GetDlgItem(id+i)->EnableWindow(FALSE);
		else
			GetDlgItem(id+i)->EnableWindow(TRUE);
	}

	for(int i=0;i<MAX_MACHINE_NO;i++)
	{
		for(int j=0; j < NO_SEL_MAX_1; j++)
		{
			m_szArr[i][j].Empty();
		}
	}

	CString strMach;
	for(int i=0; i < NO_MACHINE_NO; i++)
	{
		strMach = g_GetName_Post(i);
		strMach = FilterMachineName(i+1,strMach);
		m_ListMach.AddString(strMach);
	}
/*	CWinApp *pApp = AfxGetApp();
	CString sMode;

	m_ListMach.ResetContent();
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_1"),_T("None"));
	strMach = FilterMachineName(1,strMach);
	m_ListMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_2"),_T("None"));
	strMach = FilterMachineName(2,strMach);
	m_ListMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_3"),_T("None"));
	strMach = FilterMachineName(3,strMach);
	m_ListMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_4"),_T("None"));
	strMach = FilterMachineName(4,strMach);
	m_ListMach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_5"),_T("None"));
	strMach = FilterMachineName(5,strMach);
	m_ListMach.AddString(strMach);
*/
	m_nCombo = 0;
	m_ListMach.SetCurSel(m_nCombo);

	for(int j=0; j < NO_SEL_MAX_1; j++)
		for(int i=0; i < MAX_MACHINE_NO; i++)
		{
			if(m_pEle[j])
			{
				m_szArr[i][j] = m_pEle[j]->GetMiscString(i);
			}
		}

		for(int i=0; i < NO_SEL_MAX_1; i++)
		{
			if(m_pEle[i])
			{
				m_sz[i] = m_pEle[i]->GetMiscString(m_nCombo);
			}
		}
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CInsertCommand::OnSelchangeComboMach()
{
	// TODO: Add your control notification handler code here.
	UpdateData(TRUE);
	if(m_bWriteAll == TRUE)
	{
		for(int i=0; i < NO_SEL_MAX_1; i++)
			for(int j=0; j < MAX_MACHINE_NO; j++)
			{
				m_szArr[j][i] = m_sz[i];
			}
	}
	else
	{
		for(int i=0; i < NO_SEL_MAX_1; i++)
		{
			m_szArr[m_nCombo][i] = m_sz[i];
			m_sz[i].Empty();
		}
	}
	m_nCombo = m_ListMach.GetCurSel();
	for(int i=0; i < NO_SEL_MAX_1; i++)
	{
		m_sz[i] = m_szArr[m_nCombo][i];
	}
	UpdateData(FALSE);
}


BOOL CInsertCommand::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class.

	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE )
		{
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return TRUE;
		}
/*
		else if((pMsg->wParam >= 0x31) || (pMsg->wParam <= 0x39))
		{
			int no = pMsg->wParam-0x31;
			m_nComboCutNo.SetCurSel(no);
			OnSelchangeComboCutno();
			return TRUE;
		}
*/
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CInsertCommand::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class.

	UpdateData(TRUE);
	m_nCol++;
	if(m_bWriteAll == TRUE)
	{
		for(int i=0; i < NO_SEL_MAX_1; i++)
			for(int j=0; j < MAX_MACHINE_NO; j++)
			{
				m_szArr[j][i] = m_sz[i];
			}
	}
	else
	{
		for(int i=0; i < NO_SEL_MAX_1; i++)
		{
			m_szArr[m_nCombo][i] = m_sz[i];
		}
	}

	for(int i=0; i < NO_SEL_MAX_1; i++)
	{
		if(m_pEle[i])
		{
			for(int k=0; k < MAX_MACHINE_NO; k++)
			{
				m_pEle[i]->SetColorText(m_nCol);
				m_pEle[i]->SetMiscString(&m_szArr[k][i],k);
			}
		}
	}
	CDialogEx::OnOK();
}
