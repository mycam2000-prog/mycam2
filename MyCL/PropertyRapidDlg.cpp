// PropertyRapid.cpp : implementation file.
//

#include "stdafx.h"
#include "PropertyRapidDlg.h"
#include "afxdialogex.h"


#include "..\mydraw\cl_ele.h"
// CPropertyRapid dialog.

IMPLEMENT_DYNAMIC(CPropertyRapidDlg, CDialogEx)

CPropertyRapidDlg::CPropertyRapidDlg(int mode,CCl_Ele ** pEle,CWnd* pParent /*=NULL*/)
	: CDialogEx(CPropertyRapidDlg::IDD, pParent),m_mode(mode),m_pEle(pEle)
{

	m_nBreak = 4;
	m_nGCode = m_mode ^ 1;
	m_szMisc = _T("");
	m_nPauseCode = 0;
}

CPropertyRapidDlg::~CPropertyRapidDlg()
{
}

void CPropertyRapidDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_BREAK_MODE_1, m_nBreak);
	DDX_Radio(pDX, IDC_G01_G00_0, m_nGCode);
	DDX_Text(pDX, IDC_RAPIDCODE, m_szMisc);
}


BEGIN_MESSAGE_MAP(CPropertyRapidDlg, CDialogEx)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CPropertyRapid message handlers.


BOOL CPropertyRapidDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	if(m_mode == 0)
	{
		if(m_pEle[0])
		{
			m_nGCode = m_pEle[0]->GetMoveType();
			if(m_pEle[0]->IsPause() == STR_STOP_PAUSE)
				m_nBreak = 0;
			else if(m_pEle[0]->IsPause() == STR_WIRE_BREAK)
				m_nBreak = 1;
			else if(m_pEle[0]->IsPause() == STR_WIRE_THREAD)
				m_nBreak = 2;
			else
			{
				m_nBreak = 3;
			}
			m_szMisc = m_pEle[0]->GetMiscString();
		}
	}
	UpdateData(FALSE);

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}


void CPropertyRapidDlg::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class.
	UpdateData(TRUE);
	if(m_mode == 0)
	{
		m_pEle[0]->SetMoveCode(m_nGCode);
/*
		if(m_nGCode == 0)
		{
			m_pEle[0]->SetMoveType(MOVE_LINE_RAPID);
			m_pEle[0]->GetElement()->SetLineType(LINETYPE_HIDDEN);
		}
		else
		{
			m_pEle[0]->SetMoveType(MOVE_LINE);
			m_pEle[0]->GetElement()->SetLineType(LINETYPE_CONTINUOS);
		}
*/
		switch(m_nBreak)
		{
			case 0:
				m_nPauseCode = STR_STOP_PAUSE;
				m_pEle[0]->SetPause(m_nPauseCode);
			break;
			case 1:
				m_nPauseCode = STR_WIRE_BREAK;
				m_pEle[0]->SetPause(m_nPauseCode);
			break;
			case 2:
				m_nPauseCode = STR_WIRE_THREAD;
				m_pEle[0]->SetPause(m_nPauseCode);
			break;
			case 3:
				m_pEle[0]->SetMiscString(&m_szMisc);
			break;
		}
	}
	else
	{
		for(int i=0; i < NO_CUT_GRID; i++)
		{
			if((m_pEle[i] != NULL) && (m_pEle[i]->GetMoveType() < MOVE_ARC_CW))
			{
				m_pEle[i]->SetMoveCode(m_nGCode);
				switch(m_nBreak)
				{
					case 0:
						m_nPauseCode = STR_STOP_PAUSE;
						m_pEle[i]->SetPause(m_nPauseCode);
					break;
					case 1:
						m_nPauseCode = STR_WIRE_BREAK;
						m_pEle[i]->SetPause(m_nPauseCode);
					break;
					case 2:
						m_nPauseCode = STR_WIRE_THREAD;
						m_pEle[i]->SetPause(m_nPauseCode);
					break;
					case 3:
						m_pEle[i]->SetMiscString(&m_szMisc);
					break;
				}
			}
		}
	}
	CDialogEx::OnOK();
}


void CPropertyRapidDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: ?�기??메시지 처리�?코드�?추�??�니??
	CLangManager::DestroyInstance();
}
