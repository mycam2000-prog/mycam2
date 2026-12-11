// PostWaterjetDlg.cpp : ���� �����Դϴ�.
//

#include "stdafx.h"
#include "PostWaterjetDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"

#include "../mydraw/global_draw.h"

// CPostWaterjetDlg ��ȭ �����Դϴ�.

IMPLEMENT_DYNAMIC(CPostWaterjetDlg, CDialogEx)

CPostWaterjetDlg::CPostWaterjetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CPostWaterjetDlg::IDD, pParent)
{
	m_bModifiled = FALSE;
	m_iAbs = 0;
	m_dStart_X = "";
	m_dStart_Y = "";
}

CPostWaterjetDlg::~CPostWaterjetDlg()
{
}

void CPostWaterjetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_ABS, m_iAbs);
	DDX_Text(pDX, IDC_ORIGIN_OFF, m_strOrigin_Off);
	DDX_Text(pDX, IDC_MANUAL_CUT, m_strManualCut);
	DDX_Text(pDX, IDC_COMMENT, m_strCmt);
	DDX_Text(pDX, IDC_MANUAL_THREAD, m_strManualThread);
	DDX_Text(pDX, IDC_MOLD_HGT, m_dMoldHgt);
	DDX_Text(pDX, IDC_RELIFE_HGT, m_sRpdHgt);
	DDX_Text(pDX, IDC_PGM_HGT, m_dPgmHgt);
	DDX_Check(pDX, IDC_CUTLENGTH, m_bCutLength);
	DDX_Check(pDX, IDC_MODAL, m_bModal);
	DDX_Check(pDX, IDC_CHK_HOMERETURN, m_bHomeReturn);
	DDX_Text(pDX, IDC_PRGNO, m_iPrgNo);
	DDX_Check(pDX, IDC_CHK_COMPAN, m_bUsedSpeed);
	DDX_Check(pDX, IDC_POST_ONEAXIS, m_bApplyRate);
	DDX_Check(pDX, IDC_APPLY_START, m_bApplySt);
	DDX_Text(pDX, IDC_POST_X, m_dStart_X);
	DDX_Text(pDX, IDC_POST_Y, m_dStart_Y);
	DDX_Check(pDX, IDC_ORIGIN_PLATE, m_bOriginPlate);
	DDX_Check(pDX, IDC_WATER_SAVE, m_bSave);
	DDX_Control(pDX, IDC_LIST_NAME, m_ListCondition);
	DDX_Control(pDX, IDC_LIST_MATRIAL, m_ListMatrial);
}


BEGIN_MESSAGE_MAP(CPostWaterjetDlg, CDialogEx)
	ON_BN_CLICKED(IDC_CHK_COMPAN, OnAppSpeed)
	ON_BN_CLICKED(IDC_APPLY_START, OnAppStartPosition)
	ON_MESSAGE(WM_APP_LB_ITEM_EDITED, OnListBoxItemEdited)
	ON_MESSAGE(WM_APP_CHANGE_ITEM, OnChangeItem)
	ON_CBN_SELCHANGE(IDC_LIST_MATRIAL, &CPostWaterjetDlg::OnSelchangeListMatrial)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CPostWaterjetDlg �޽��� ó�����Դϴ�.


void CPostWaterjetDlg::ChangeList(int no)
{
	CWireSetInfor * pInfor;
	CString cs;
	int cnt;
	m_OldCombo = no;
	cnt = no * MAX_SUB_THICKE_NO;
	pInfor = g_GetWireCondition();
	m_ListCondition.ResetContent();
	for(int i = cnt; i < (cnt + MAX_SUB_THICKE_NO); i++ )
	{
		cs.Format(_T("%s"),pInfor->m_pCutName[NO_WATER_CUT_CND][i]);
		m_ListCondition.Add( cs );
	}
	m_ListCondition.SetCurSel(pInfor->GetThickNo());
}

void CPostWaterjetDlg::AddList()
{
//	GetWindowRect(&m_rect);	
	CWireSetInfor * pInfor;
	CFont* font;
	CString cs;
	HFONT hNewFont,hComboFont;
	hNewFont = CreateFont( 16,0,0,0,0,0,0,0,HANGEUL_CHARSET,3,2,1,
																	 VARIABLE_PITCH | FF_MODERN,_T("����"));
	hComboFont = CreateFont( 12,0,0,0,0,0,0,0,HANGEUL_CHARSET,3,2,1,
																	 VARIABLE_PITCH | FF_MODERN,_T("����"));
	font = CFont::FromHandle(hNewFont);
	font = CFont::FromHandle(hComboFont);
	m_ListCondition.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);
	m_ListMatrial.SendMessage( WM_SETFONT, (WPARAM)hComboFont, (LPARAM)TRUE);
	pInfor = g_GetWireCondition();
	ChangeList(pInfor->GetMatrialNo());
	OnChangeItem(0,NULL);
	m_ListMatrial.ResetContent();
	for(int i = 0; i < MAX_MACHINE_NO; i++ )
	{
		cs.Format(_T("%s"),pInfor->m_pCutName[NO_WATER_MATRIAL_NAME][i]);
		m_ListMatrial.AddString( cs );
	}
	m_ListMatrial.SetCurSel(pInfor->GetMatrialNo());
	
	return;
}

BOOL CPostWaterjetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	GetDlgItem(IDC_RELIFE_HGT)->EnableWindow(m_bUsedSpeed);
	GetDlgItem(IDC_MOLD_HGT)->EnableWindow(m_bUsedSpeed);
	GetDlgItem(IDC_PGM_HGT)->EnableWindow(m_bUsedSpeed);

	GetDlgItem(IDC_POST_X)->EnableWindow(m_bApplySt);
	GetDlgItem(IDC_POST_Y)->EnableWindow(m_bApplySt);

  m_iPrgNo = AfxGetApp()->GetProfileInt(_T("POST"), _T("PGNO"),1);
	m_iPrgNo++;
	if(m_iPrgNo >= 9999)
		m_iPrgNo = 1;
	AddList();
	UpdateData(FALSE);

	// TODO:  ���⿡ �߰� �ʱ�ȭ �۾��� �߰��մϴ�.
	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// ����: OCX �Ӽ� �������� FALSE�� ��ȯ�ؾ� �մϴ�.
}

void CPostWaterjetDlg::UpDate(BOOL bSave)
{
  AfxGetApp()->WriteProfileInt(_T("POST"), _T("PGNO"),m_iPrgNo);
	UpdateData(bSave);
}

void CPostWaterjetDlg::OnAppSpeed()
{
	m_bUsedSpeed ^= 1;
	GetDlgItem(IDC_RELIFE_HGT)->EnableWindow(m_bUsedSpeed);
	GetDlgItem(IDC_MOLD_HGT)->EnableWindow(m_bUsedSpeed);
	GetDlgItem(IDC_PGM_HGT)->EnableWindow(m_bUsedSpeed);
	UpdateData(FALSE);
}

void CPostWaterjetDlg::OnAppStartPosition()
{
	m_bApplySt ^= 1;
	GetDlgItem(IDC_POST_X)->EnableWindow(m_bApplySt);
	GetDlgItem(IDC_POST_Y)->EnableWindow(m_bApplySt);
	UpdateData(FALSE);
}

LRESULT CPostWaterjetDlg::OnListBoxItemEdited(WPARAM wParam, LPARAM lParam)
{
	CString cs, csNewItem;

	// Index number of edited item
	m_bModifiled = TRUE;
	CWireSetInfor * pInfor;
	pInfor = g_GetWireCondition();
	int noMach = (int)wParam;
	int noMatrial = m_ListMatrial.GetCurSel();
	m_ListCondition.GetText( m_ListCondition.GetCurSel(), csNewItem );
	int cnt = m_ListCondition.GetCurSel();
	cnt += (noMatrial * MAX_SUB_THICKE_NO);
	int lng = csNewItem.GetLength()+1;
	_tcscpy_s(pInfor->m_pCutName[NO_WATER_CUT_CND][cnt], lng, csNewItem);
//		cs.Format(_T("%s"),m_pCutName[m_noRepeat-1][cnt]);
	return FALSE;
}


LRESULT CPostWaterjetDlg::OnChangeItem(WPARAM wParam, LPARAM lParam)
{
	m_ListCondition.GetText( m_ListCondition.GetCurSel(), m_sCutName );
	return TRUE;
}
void CPostWaterjetDlg::OnSelchangeListMatrial()
{
	// TODO: ���⿡ ��Ʈ�� �˸� ó���� �ڵ带 �߰��մϴ�.
	CWireSetInfor * pInfor;
	pInfor = g_GetWireCondition();
	CString cs;
	int cnt = m_OldCombo * MAX_SUB_THICKE_NO;
	for(int i = 0; i < MAX_SUB_THICKE_NO; i++ )
	{
		m_ListCondition.GetText( i, cs );
		_tcscpy(pInfor->m_pCutName[NO_WATER_CUT_CND][cnt++],cs.GetBuffer());
	}
	int no = m_ListMatrial.GetCurSel();
	ChangeList(no);
}
BOOL CPostWaterjetDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: ���⿡ Ư��ȭ�� �ڵ带 �߰� ��/�Ǵ� �⺻ Ŭ������ ȣ���մϴ�.
   //Ű���� �޽����� ���ö� esc�̰ų� return  ���̸�
   //�� ���� �����ش�.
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



void CPostWaterjetDlg::OnDestroy()
{
	CDialogEx::OnDestroy();
	if(m_bModifiled == TRUE)
	{
		CWireSetInfor * pInfor;
		pInfor = g_GetWireCondition();
		pInfor->WaterCndNameFileSave(NULL);
	}
	// TODO: ���⿡ �޽��� ó���� �ڵ带 �߰��մϴ�.
}
