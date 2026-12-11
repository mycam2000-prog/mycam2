// WaterJetCondDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "WaterJetCondDlg.h"
#include "afxdialogex.h"

#include "global_draw.h"

// CWaterJetCondDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CWaterJetCondDlg, CDialogEx)

CWaterJetCondDlg::CWaterJetCondDlg(CWireSetInfor * pOrigin,CWireData * pData,CString sName, int iMode, int nClose,CWnd* pParent/*=NULL*/)
	: CDialogEx(CWaterJetCondDlg::IDD, pParent),m_pInforOrg(pOrigin), m_pWireData(pData),m_sName(sName),m_iMode(iMode),m_nClose(nClose)
{
	m_noCut = 0;
	m_nCom = 0;
	m_nTurn = 0;
	m_dFeed = 0.0;
	memset(&m_noCutData,0,sizeof(NO_CUT_DATA));
	g_pWireSetInfor->Copy_Condition(m_pInforOrg);
	m_costom_ele = 0.0;
	ASSERT(m_pInforOrg);
	if(m_pWireData)
	{
		m_noMode = m_pWireData->GetWaterMethod();
		m_noMatrial = m_pWireData->GetMatrialNo();
		m_noThick = m_pWireData->GetThickNo();

		m_pInforOrg->SetCuttingNo(1);
		m_pInforOrg->SetMachineNo(0);
		m_pInforOrg->SetWaterMethod(m_noCut,m_noMode);
		m_pInforOrg->SetMatrialNo(m_noMatrial);
		m_pInforOrg->SetThickNo(m_noThick);
	}
	else
	{
		m_pInforOrg->SetCuttingNo(1);
	}
	m_pInforOrg->SetMachineNo(0);
}

CWaterJetCondDlg::~CWaterJetCondDlg()
{
}

void CWaterJetCondDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_NAME, m_ListEditable);
	DDX_Radio(pDX, IDC_COM_0, m_nCom);
	DDX_Radio(pDX, IDC_AP_LEFT, m_nTurn);
	DDX_Radio(pDX, IDC_MATIRIAL_0, m_noMatrial);
	DDX_Radio(pDX, IDC_WATER_MODE_0, m_noMode);
	DDX_Text(pDX, IDC_WATER_FEED, m_dFeed);
	DDX_Text(pDX, IDC_WATER_EXTEND_START, m_dExt_Start);
	DDX_Text(pDX, IDC_WATER_EXTEND_END, m_dExt_End);
	DDX_Text(pDX, IDC_WATER_NORMAL_START, m_dNor_Start);
	DDX_Text(pDX, IDC_WATER_NORMAL_END, m_dNor_End);
	DDX_Text(pDX, IDC_WATER_ELEC, m_costom_ele);
}


BEGIN_MESSAGE_MAP(CWaterJetCondDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COLOR_BTN, OnSetColor)
	ON_MESSAGE(WM_APP_CHANGE_ITEM, OnChangeItem)
	ON_MESSAGE(WM_APP_LB_ITEM_EDITED, OnListBoxItemEdited)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_AP_LEFT, IDC_AP_RIGHT, OnPath)
	ON_BN_CLICKED(IDOK, &CWaterJetCondDlg::OnBnClickedOk)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_MATIRIAL_0, IDC_MATIRIAL_4, OnMatrial)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_WATER_MODE_0, IDC_WATER_MODE_4, OnMode)
END_MESSAGE_MAP()


// CWaterJetCondDlg 메시지 처리기입니다.
CString  CWaterJetCondDlg::FilterMachineName(int no,CString str)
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


#if 0
void CWaterJetCondDlg::SetComboMatrialData()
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

void CWaterJetCondDlg::SetComboMachineData()
{
	CWinApp *pApp = AfxGetApp();
	CString sMode;
	CString strMach;

	m_nComboMach.ResetContent();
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
}

void CWaterJetCondDlg::SetComboThickData()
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
#endif

void CWaterJetCondDlg::OnSetColor()
{
	m_color = GetColorButton()->GetColour();
	CString str;
	str.Format(_T("%d"),m_color);
	GetColorButton()->SetWindowText(str);
	m_pInforOrg->SetColor(m_color);
}


BOOL CWaterJetCondDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	m_noMatrial = m_pInforOrg->GetMatrialNo();
	m_noThick = m_pInforOrg->GetThickNo();

	CString cs;
	int norad = IDC_MATIRIAL_0;
	for(int i = 0; i < MAX_MACHINE_NO; i++ )
	{
		cs.Format(_T("%s"),m_pInforOrg->m_pCutName[NO_WATER_MATRIAL_NAME][i]);
		GetDlgItem(norad++)->SetWindowText(cs.GetBuffer());
	}
	norad = IDC_WATER_MODE_0;
	for(int i = MAX_MACHINE_NO; i < (MAX_MACHINE_NO+MAX_MACHINE_NO); i++ )
	{
		cs.Format(_T("%s"),m_pInforOrg->m_pCutName[NO_WATER_MATRIAL_NAME][i]);
		GetDlgItem(norad++)->SetWindowText(cs.GetBuffer());
	}
	m_ColorButton.SubclassDlgItem (IDC_COLOR_BTN, this);
	InitSet();
	AddList();
	m_ListEditable.SetCurSel(m_noThick);
	UpdateData(FALSE);
	OnElectronic();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CWaterJetCondDlg::HeadUpdate()
{
	m_pInforOrg->SetCuttingNo(1);
	m_pInforOrg->SetWaterFeedrate(m_noCut,m_dFeed);
	m_pInforOrg->SetWaterAppExtLength(m_noCut,m_dExt_Start);
	m_pInforOrg->SetWaterRctExtLength(m_noCut,m_dExt_End);
	m_pInforOrg->SetWaterAppNorLength(m_noCut,m_dNor_Start);
	m_pInforOrg->SetWaterRctNorLength(m_noCut,m_dNor_End);
	m_pInforOrg->SetTurnType(m_nTurn);	
	m_pInforOrg->SetOffsetDir(m_noCut,m_nCom);
	m_pInforOrg->SetWaterMethod(m_noCut,(double)m_noMode);
	int ic,icode;
	CString str;
	str.Empty();
	switch(m_noMode)
	{
		case PRECISION_PRESS:	
			ic = g_Get_Water_HighPressCode(); 
			icode = g_Get_Water_HighPressCancel();
			str.Format(_T("%d"),icode);
			m_pInforOrg->SetInitial_RctCode(m_noCut,str);
		break;
		case MIDDLE_PRESS:
			ic = g_Get_Water_LowPressCode(); 
			icode = g_Get_Water_LowerPressCancel();
			str.Format(_T("%d"),icode);
			m_pInforOrg->SetInitial_RctCode(m_noCut,str);
			break;
		case MARKING_PRESS:
		{
			ic = g_Get_Water_MarkingCode(); 
			icode = g_Get_Water_MarkingCancel();
			str.Format(_T("%d"),icode);
			m_pInforOrg->SetInitial_RctCode(m_noCut,str);
		}break;
		case HIGH_PRESS:
		{
			ic = g_Get_Water_UltraCode(); 
			icode = g_Get_Water_UltraCancel();
			str.Format(_T("%d"),icode);
			m_pInforOrg->SetInitial_RctCode(m_noCut,str);
		}break;
		case COSTOM_PRESS:
		{
			ic = (int)m_costom_ele;
		}break;
	}
	m_pInforOrg->SetElectronic(m_noCut,ic);
	m_pInforOrg->SetColor(m_color);
}

void CWaterJetCondDlg::SetSelectItem(int noMach,int noMat)
{
	int cnt = (noMat * MAX_SUB_THICKE_NO);
	m_ListEditable.ResetContent();
	CString cs;
	for(int i = cnt; i < (cnt+MAX_SUB_THICKE_NO); i++ )
	{
		cs.Format(_T("%s"),m_pInforOrg->m_pCutName[NO_MACH_WATER][i]);
		m_ListEditable.Add( cs );
	}
	m_ListEditable.SetColumnLng();
	m_ListEditable.SetCurSel(m_noThick);
}


BOOL CWaterJetCondDlg::AddList()
{
//	GetWindowRect(&m_rect);	

	CFont* font;
	HFONT hNewFont;
	hNewFont = CreateFont( 16,0,0,0,0,0,0,0,HANGEUL_CHARSET,3,2,1,
																	 VARIABLE_PITCH | FF_MODERN,_T("돋움"));
	font = CFont::FromHandle(hNewFont);
	m_ListEditable.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);
	int cnt;
	cnt = m_noMatrial * MAX_SUB_THICKE_NO;
	CString cs;
	for(int i = cnt; i < (cnt + MAX_SUB_THICKE_NO); i++ )
	{
		cs.Format(_T("%s"),m_pInforOrg->m_pCutName[NO_MACH_WATER][i]);
		m_ListEditable.Add( cs );
	}
	return TRUE;
}

BOOL CWaterJetCondDlg::InitSet()
{
	m_inwFileName = g_GetArrCharName(NO_INW_FILENAME);
	if(m_pWireData)
	{
		m_noOldCut = m_pWireData->GetThickNo();
		m_noOldCut++;
		m_pInforOrg->SetCuttingNo(1);
//		m_pInforOrg->SetMachineNo(m_noMach);


		m_pWireData->ReleaceData(m_pInforOrg);
	}
	else
	{
		m_pInforOrg->SetCuttingNo(1);
	}

	m_pInforOrg->SetMatrialNo(m_noMatrial);
	m_pInforOrg->SetThickNo(m_noThick);
//	m_noMach = m_pInforOrg->GetMachineNo(0);
	m_noMode = m_pInforOrg->GetWaterMethod(m_noCut);

	m_dFeed = m_pInforOrg->GetFeedrate(0);
	m_dExt_Start = m_pInforOrg->GetAppExtLength(0);
	m_dExt_End = m_pInforOrg->GetRctExtLength(0);
	m_dNor_Start = m_pInforOrg->GetAppNorLength(0);
	m_dNor_End = m_pInforOrg->GetRctNorLength(0);

	m_nTurn = m_pInforOrg->GetTurnType();	
	m_nCom = m_pInforOrg->GetOffsetDir(0);
	m_costom_ele = m_pInforOrg->GetElectronic(0);

	m_color = m_pInforOrg->GetColor();
	GetColorButton()->SetColour(m_color);
	CString str;
	str.Format(_T("%d"),m_color);
	GetColorButton()->SetWindowText(str);
	return TRUE;
}

void CWaterJetCondDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	HeadUpdate();
	CString str = g_GetArrCharName(NO_INW_FILENAME);
	m_pInforOrg->SaveWireConditionData(&str,g_pWireSetInfor);
	CDialogEx::OnOK();
}
BOOL CWaterJetCondDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
   //키눌린 메시지가 들어올때 esc이거나 return  값이면
   //걍 리턴 시켜준다.
   if(pMsg->message == WM_KEYDOWN)
   {
      switch(pMsg->wParam)
      {
				case VK_ESCAPE:
				case VK_RETURN:
						return TRUE;
			}
	 }
	return CDialogEx::PreTranslateMessage(pMsg);
}

LRESULT CWaterJetCondDlg::OnChangeItem(WPARAM wParam, LPARAM lParam)
{
	UpdateData(TRUE);
	HeadUpdate();
	m_noThick = (int)wParam;
	m_pInforOrg->SetThickNo(m_noThick);
	InitSet();
	UpdateData(FALSE);
	return FALSE;
}

LRESULT CWaterJetCondDlg::OnListBoxItemEdited(WPARAM wParam, LPARAM lParam)
{
	CString cs, csNewItem;

	// Index number of edited item
	cs.Format( _T("%d"), (int)wParam );
	m_ListEditable.GetText( m_ListEditable.GetCurSel(), csNewItem );
	int cnt = m_ListEditable.GetCurSel();
	cnt += (m_noMatrial * MAX_SUB_THICKE_NO);
	int lng = csNewItem.GetLength()+1;
	_tcscpy_s(m_pInforOrg->m_pCutName[NO_MACH_WATER][cnt], lng, csNewItem);
//		cs.Format(_T("%s"),m_pCutName[m_noRepeat-1][cnt]);
	return FALSE;
}

void CWaterJetCondDlg::OnPath(UINT ID)
{
	UpdateData(TRUE);
	if(m_nCom != 0)
	{
		m_nTurn = ID - IDC_AP_LEFT;
		m_nCom = m_nTurn + 1;
		UpdateData(FALSE);
	}
}

void CWaterJetCondDlg::OnMatrial(UINT ID)
{
	UpdateData(TRUE);
	HeadUpdate();
	m_pInforOrg->SetMatrialNo(m_noMatrial);
	SetSelectItem(0,m_noMatrial);
	InitSet();
	UpdateData(FALSE);
}
void CWaterJetCondDlg::OnMode(UINT ID)
{
	UpdateData(TRUE);
	OnElectronic();
	HeadUpdate();
	m_pInforOrg->SetWaterMethod(m_noCut,(double)m_noMode);
//	SetSelectItem(m_noMach,m_noMatrial);
//	InitSet();
	m_costom_ele = m_pInforOrg->GetElectronic(0);
	UpdateData(FALSE);
}

void CWaterJetCondDlg::OnElectronic()
{
	if(m_noMode == COSTOM_PRESS)
		GetDlgItem(IDC_WATER_ELEC)->EnableWindow(TRUE);
	else
		GetDlgItem(IDC_WATER_ELEC)->EnableWindow(FALSE);
//	UpdateData(FALSE);
}

