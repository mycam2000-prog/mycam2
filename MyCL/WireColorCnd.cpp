// WireColorCnd.cpp : implementation file.
//

#include "stdafx.h"
#include "WireColorCnd.h"
#include "afxdialogex.h"
#include "Global_wire.h"

// CWireColorCnd dialog.

IMPLEMENT_DYNAMIC(CWireColorCnd, CDialog)

CWireColorCnd::CWireColorCnd(WIRE_COLOR_DATA * pData,double * pArr,CWnd* pParent /*=NULL*/)
	: CDialog(CWireColorCnd::IDD, pParent),m_pCndData(pData),m_pIni(pArr)
{
	m_gridCnd.RegisterWindowClass(g_hInstanceWire);

	m_nocol[0] = (int)m_pIni[g_CUT_COLOT_0];
	if(m_nocol[0] == 0)
		m_nocol[0] = 15;
	m_nocol[1] = (int)m_pIni[g_CUT_COLOT_1];
	if(m_nocol[1] == 0)
		m_nocol[1] = 20;
	m_nocol[2] = (int)m_pIni[g_CUT_COLOT_2];
	if(m_nocol[2] == 0)
		m_nocol[2] = 40;
	m_nocol[3] = (int)m_pIni[g_CUT_COLOT_3];
	if(m_nocol[3] == 0)
		m_nocol[3] = 53;
	m_nocol[4] = (int)m_pIni[g_CUT_COLOT_4];
	if(m_nocol[4] == 0)
		m_nocol[4] = 63;
	m_nocol[5] = (int)m_pIni[g_CUT_COLOT_5];
	if(m_nocol[5] == 0)
		m_nocol[5] = 100;
	m_nocol[6] = (int)m_pIni[g_CUT_COLOT_6];
	if(m_nocol[6] == 0)
		m_nocol[6] = 130;
	m_nocol[7] = (int)m_pIni[g_CUT_COLOT_7];
	if(m_nocol[7] == 0)
		m_nocol[7] = 137;
	m_nocol[8] = (int)m_pIni[g_CUT_COLOT_8];
	if(m_nocol[8] == 0)
		m_nocol[8] = 150;
	m_nocol[9] = (int)m_pIni[g_CUT_COLOT_9];
	if(m_nocol[9] == 0)
		m_nocol[9] = 201;
	m_color = m_Col = m_nocol[0];

	m_bSave = TRUE;
	m_noMach = 0;
}

CWireColorCnd::~CWireColorCnd()
{
}

void CWireColorCnd::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_GridControl(pDX, IDC_COLOR_GRID, m_gridCnd);
	DDX_Control(pDX, IDC_COMBO_WIREINFO_MACH, m_nComboMach);
	//  DDX_Text(pDX, IDC_COLOR_EDT, m_col);
	//  DDX_Control(pDX, IDC_COLOR_EDT, m_CtrCol);
	//  DDX_Text(pDX, IDC_COLOR_EDT, m_Col);
	DDX_Text(pDX, IDC_COLOR_EDT, m_Col);
	DDV_MinMaxUInt(pDX, m_Col, 1, 255);
	DDX_Check(pDX, IDC_SAVE, m_bSave);
}


BEGIN_MESSAGE_MAP(CWireColorCnd, CDialog)
	ON_CBN_SELCHANGE(IDC_COLOR_CHK_BTN, OnSetColor)
	ON_EN_CHANGE(IDC_COLOR_EDT, &CWireColorCnd::OnChangeColorEdt)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_COLOR_DEF_0, IDC_COLOR_DEF_9, OnClickedColorDef)
	ON_CBN_SELCHANGE(IDC_COMBO_WIREINFO_MACH, OnSelchangeComboWireinfoMach)
	ON_BN_CLICKED(IDOK, &CWireColorCnd::OnBnClickedOk)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CWireColorCnd message handlers.


BOOL CWireColorCnd::OnInitDialog()
{
	ASSERT(m_pCndData);
	CDialog::OnInitDialog();
	CString str;

	SetComboMachineData();
	m_nComboMach.SetCurSel(m_noMach);
	for(int i =0; i < NO_CUT_COLORS; i++)
	{
		VERIFY(m_ArrColor[i].Attach(IDC_COLOR_DEF_0+i, this, CadColor[m_nocol[i]], RGB(0,0,0), RGB(0,128,0)));
		str.Format(_T("%d"),m_nocol[i]);
		m_ArrColor[i].SetWindowText(str.GetBuffer());
	}

	m_ColorButton.SubclassDlgItem (IDC_COLOR_CHK_BTN, this);
	GetColorButton()->SetColour(m_nocol[0]);
	m_gridCnd.SetCndData(m_pCndData);
	m_gridCnd.Initial(m_noMach);
	OnSetColor();
	// TODO:  Add extra initialization here.

	ApplyDialogLabels(this);

	return TRUE;  // return TRUE unless you set the focus to a control
}

CString  CWireColorCnd::FilterMachineName(int no,CString str)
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


void CWireColorCnd::SetComboMachineData()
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
}

void CWireColorCnd::OnSelchangeComboWireinfoMach() 
{
	// TODO: Add your control notification handler code here
	m_noMach = m_nComboMach.GetCurSel();
	m_gridCnd.DrawGridData(m_noMach);
}


void CWireColorCnd::OnSetColor()
{
	m_color = GetColorButton()->GetColour();
	CString str;
	str.Format(_T("%d"),m_color);
	GetColorButton()->SetWindowText(str);
	m_gridCnd.SetColor(m_color);
	m_Col = m_color;
	UpdateData(FALSE);
}


//void CWireColorCnd::OnClickedSave()
//{
	// TODO: Add your control notification handler code here.
//	g_WriteColorCndData();
//}


void CWireColorCnd::OnChangeColorEdt()
{
	// TODO:  RICHEDIT If the control is a rich edit control, the owner
	// CDialog::OnInitDialog() in the function 
	//call CRichEditCtrl().SetEventMask() with the ENM_CHANGE notification mask you want, then
	// delete this example to ignore it.

	// TODO:  Add your control notification handler code here.
	UpdateData(TRUE);
	m_color = m_Col ;
	GetColorButton()->SetColour(m_color);
	OnSetColor();
}


void CWireColorCnd::OnClickedColorDef(UINT ID)
{
	// TODO: Add your control notification handler code here.
	int no = ID - IDC_COLOR_DEF_0;
	m_color = m_nocol[no];
	GetColorButton()->SetColour(m_color);
	OnSetColor();
}


void CWireColorCnd::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here.
	UpdateData();
	if(m_bSave == TRUE)
		g_WriteColorCndData();
	CDialog::OnOK();
}

void CWireColorCnd::OnDestroy()
{
	CDialog::OnDestroy();
	CLangManager::DestroyInstance();
}
