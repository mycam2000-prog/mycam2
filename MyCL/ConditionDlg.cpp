// ConditionDlg.cpp : implementation file
//

#include "stdafx.h"

#include "..\mydraw\draw.h"
//#include "linklist.h"

#include "ConditionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CConditionDlg dialog


CConditionDlg::CConditionDlg(CWnd* pParent,CCl_Group * pGrp,int mode/*=NULL*/)
	: CDialog(CConditionDlg::IDD, pParent),m_pGrp(pGrp),m_no(mode) 
{
	//{{AFX_DATA_INIT(CConditionDlg)
	m_nMode = 0;
	for (int i=0; i < NO_MAX_STR; i++)
		m_str[i] = _T("");
/*
	m_s1 = _T("");
	m_s10 = _T("");
	m_s2 = _T("");
	m_s3 = _T("");
	m_s4 = _T("");
	m_s5 = _T("");
	m_s6 = _T("");
	m_s7 = _T("");
	m_s8 = _T("");
	m_s9 = _T("");
*/
	//}}AFX_DATA_INIT
	//	m_nMode = 0;
	m_dZ5 = 0.0;
	m_dZ2 = 0.0;
	m_dZ1 = 0.0;
	m_dHt = 0.0;
	m_dLand = 0.0;
	m_noCol = 1;
}


void CConditionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CConditionDlg)
	DDX_Radio(pDX, IDC_CON_TAP, m_nMode);
	DDX_Text(pDX, IDC_INS_0, m_str[0]);
	DDX_Text(pDX, IDC_INS_1, m_str[1]);
	DDX_Text(pDX, IDC_INS_2, m_str[2]);
	DDX_Text(pDX, IDC_INS_3, m_str[3]);
	DDX_Text(pDX, IDC_INS_4, m_str[4]);
	DDX_Text(pDX, IDC_INS_5, m_str[5]);
	DDX_Text(pDX, IDC_INS_6, m_str[6]);
	DDX_Text(pDX, IDC_INS_7, m_str[7]);
	DDX_Text(pDX, IDC_INS_8, m_str[8]);
	DDX_Text(pDX, IDC_INS_9, m_str[9]);
	//}}AFX_DATA_MAP
	DDX_Text(pDX, IDC_MODI_3, m_dZ5);
	DDX_Text(pDX, IDC_MODI_2, m_dZ2);
	DDX_Text(pDX, IDC_MODI_1, m_dZ1);
	DDX_Text(pDX, IDC_MODI_0, m_dHt);
	DDX_Text(pDX, IDC_MODI_4, m_dLand);
}


BEGIN_MESSAGE_MAP(CConditionDlg, CDialog)
	//{{AFX_MSG_MAP(CConditionDlg)
	ON_BN_CLICKED(IDC_CON_ELE, OnConEle)
	ON_BN_CLICKED(IDC_CON_OFF, OnConOff)
	ON_BN_CLICKED(IDC_CON_TAP, OnConTap)
	ON_BN_CLICKED(IDC_CON_FEED, OnConFeed)
	ON_BN_CLICKED(IDC_CON_BREAK, OnConBreak)

	ON_COMMAND_RANGE(IDC_COLOR_DEF_0, IDC_COLOR_DEF_3, OnChangeColor)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_SAM_ANG, &CConditionDlg::OnClickedSamAng)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CConditionDlg message handlers

void CConditionDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
//	if(m_nMode != 4)
//	{
		m_pGrp->GetCondition()->SetTaperHt(m_dZ1);
		m_pGrp->GetCondition()->SetEDMHt(m_dZ2);
		m_pGrp->GetCondition()->SetTaperEndHt(m_dZ5);
		m_pGrp->GetCondition()->SetHtProduct(m_dHt);
		m_pGrp->GetCondition()->SetHtLand(m_dLand);
//	}
	CDialog::OnOK();
}

BOOL CConditionDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
  CWnd* pWnd;
	CWinApp *pApp = AfxGetApp();
	UpdateData(FALSE);
	CString str;
	int size = m_pGrp->GetCutSizeReal();
	unsigned int no_edit_id = IDC_INS_0;
	for(int i=0;i<NO_MAX_STR;i++)
	{
		pWnd = GetDlgItem(no_edit_id+i);
		pWnd->EnableWindow(FALSE);
	}
	int bit = 1;
	for(int i=0;i<size;i++)
	{
		pWnd = GetDlgItem(no_edit_id+i);
		if(bit & m_no)
		{
			pWnd->EnableWindow(TRUE);
			switch(m_nMode)
			{
				case 0:	
					str.Format(_T("%0.3f"),m_pGrp->GetCondition()->GetTaperAngle(i,TRUE));
					break;
				case 1:
				{
					double ele = m_pGrp->GetCondition()->GetElectronic(i,TRUE); 
					str.Format(_T("%0.3f"),ele);
				}break;
				case 2:
				{
					double ele = m_pGrp->GetCondition()->GetOffsetAddress(i,TRUE); 
					str.Format(_T("%0.3f"),ele);
				}break;
				case 3:	str.Format(_T("%0.3f"),m_pGrp->GetCondition()->GetFeedrate(i,TRUE));break;
			}
			m_str[i] = str;
		}
		else
			pWnd->EnableWindow(FALSE);
		bit <<= 1;
	}

	for(int i =0; i < NO_MAX_COL; i++)
	{
		VERIFY(m_ArrColor[i].Attach(IDC_COLOR_DEF_0+i, this, CadColor[i+1], RGB(0,0,0), RGB(0,128,0)));
		str.Format(_T("%d"),i+1);
		m_ArrColor[i].SetWindowText(str.GetBuffer());
	}

	m_dZ1 = m_pGrp->GetCondition()->GetTaperHt();
	m_dZ2 = m_pGrp->GetCondition()->GetEDMHt();
	m_dZ5 = m_pGrp->GetCondition()->GetTaperEndHt();
	m_dHt = m_pGrp->GetCondition()->GetHtProduct();
	UpdateData(FALSE);

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CConditionDlg::OnChangeColor(UINT nID)
{
	m_noCol = nID - IDC_COLOR_DEF_0 + 1;
}

void CConditionDlg::OnConBreak() 
{
	// TODO: Add your control notification handler code here
	m_nMode = 4;	
	UpdateData(FALSE);
}
void CConditionDlg::OnConEle() 
{
	// TODO: Add your control notification handler code here
	m_nMode = 1;	
	UpdateData(FALSE);
//	OnInitDialog();
}

void CConditionDlg::OnConOff() 
{
	// TODO: Add your control notification handler code here
	m_nMode = 2;	
	UpdateData(FALSE);
//	OnInitDialog();
}

void CConditionDlg::OnConTap() 
{
	// TODO: Add your control notification handler code here
	m_nMode = 0;	
	UpdateData(FALSE);
//	OnInitDialog();
}

void CConditionDlg::OnConFeed() 
{
	// TODO: Add your control notification handler code here
	m_nMode = 3;	
	UpdateData(FALSE);
//	OnInitDialog();
}


BOOL CConditionDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class.
	if(pMsg->message == WM_KEYDOWN	&& pMsg->wParam == VK_RETURN)
	{
		pMsg->wParam = VK_TAB;
	}

	return CDialog::PreTranslateMessage(pMsg);
}


void CConditionDlg::OnClickedSamAng()
{
	// TODO: Add your control notification handler code here.
	UpdateData(TRUE);
//	if(m_nMode != 0) return;
	CString sAng;
	sAng = m_str[0];
	int bit = 1;
	int size = m_pGrp->GetCutSizeReal();
	for(int i=0;i<size; i++)
	{
		if(bit & m_no)
		{
			switch(m_nMode)
			{
				case 0:
				{
					if(m_pGrp->GetCondition()->GetCutPathMode(i) == 1)
						m_str[i] = _T("-") + sAng;
					else
						m_str[i] = sAng;
				}break;
				default:
				{
					m_str[i] = sAng;
				}
			}
		}
		bit <<= 1;
	}
	UpdateData(FALSE);
//	 m_pGrp->GetCondition();
}


void CConditionDlg::OnDestroy()
{
	CDialog::OnDestroy();

	// TODO: ?�기??메시지 처리�?코드�?추�??�니??
	CLangManager::DestroyInstance();
}
