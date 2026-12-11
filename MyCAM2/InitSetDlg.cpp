// InitSetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "InitSetDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"
#include "MyCAM2Doc.h"
#include "MyCAM2View.h"


#include "..\Interface\VC\globalArr.h"
#include "../mydraw/global_draw.h"

// CInitSetDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CInitSetDlg, CDialogEx)

CInitSetDlg::CInitSetDlg(CWireSetInfor * pWInfor,double * pArr,TCHAR ** pChar,CWnd* pParent /*=NULL*/)
	: CDialogEx(CInitSetDlg::IDD, pParent),m_pIniArr(pArr),m_pIni_chArr(pChar),m_pWInfor(pWInfor)
{

}

CInitSetDlg::~CInitSetDlg()
{
}

void CInitSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_INI_TAB, m_wndTab);
	DDX_Check(pDX, IDC_INI_SAVE, m_bSave);
}


BEGIN_MESSAGE_MAP(CInitSetDlg, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_INI_TAB, &CInitSetDlg::OnSelchangeIniTab)
//	ON_NOTIFY(TCN_SELCHANGING, IDC_INI_TAB, &CInitSetDlg::OnSelchangingIniTab)
	ON_BN_CLICKED(IDOK, &CInitSetDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CInitSetDlg 메시지 처리기입니다.


void CInitSetDlg::OnSelchangeIniTab(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTab = m_wndTab.GetCurSel();
	switch(nTab)
	{
	case 0:
			m_dlgWire.ShowWindow(SW_HIDE);
			m_dlgPost.ShowWindow(SW_HIDE);
			m_dlgHotkey.ShowWindow(SW_HIDE);
			m_dlgDraw.ShowWindow(SW_SHOW);
		break;
	case 1:
			m_dlgDraw.ShowWindow(SW_HIDE);
			m_dlgPost.ShowWindow(SW_HIDE);
			m_dlgHotkey.ShowWindow(SW_HIDE);
			m_dlgWire.ShowWindow(SW_SHOW);
		break;
	case 2:
			m_dlgDraw.ShowWindow(SW_HIDE);
			m_dlgWire.ShowWindow(SW_HIDE);
			m_dlgHotkey.ShowWindow(SW_HIDE);
			m_dlgPost.ShowWindow(SW_SHOW);
		break;
	case 3:
			m_dlgDraw.ShowWindow(SW_HIDE);
			m_dlgWire.ShowWindow(SW_HIDE);
			m_dlgPost.ShowWindow(SW_HIDE);
			m_dlgHotkey.ShowWindow(SW_SHOW);
	}
	*pResult = 0;
}

/*
void CInitSetDlg::OnSelchangingIniTab(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTab = m_wndTab.GetCurSel();
	switch(nTab)
	{
	case 0:
			m_dlgDraw.ShowWindow(SW_HIDE);break;
	case 1:
			m_dlgWire.ShowWindow(SW_HIDE);break;
	}
	*pResult = 0;
}
*/

BOOL CInitSetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CRect rc, drc;
	m_wndTab.GetClientRect(rc);

	m_dlgDraw.Create(CIniDrawSetDlg::IDD, &m_wndTab);
	m_dlgDraw.GetClientRect(drc);
	m_dlgDraw.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

	m_dlgWire.Create(CIniWireSetDlg::IDD, &m_wndTab);
	m_dlgWire.GetClientRect(drc);
	m_dlgWire.m_pWireInfor = m_pWInfor;
	m_dlgWire.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

	m_dlgPost.Create(CIniWirePost::IDD, &m_wndTab);
	m_dlgPost.GetClientRect(drc);
	m_dlgPost.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);

	m_dlgHotkey.Create(CHotkeyDlg::IDD, &m_wndTab);
	m_dlgHotkey.GetClientRect(drc);
	m_dlgHotkey.SetWindowPos(0,4,27,drc.Width(),rc.Height()-30,SWP_NOZORDER);
	
	TCITEM item;
	item.mask = TCIF_TEXT;
	CString tabs[4] = { LS(LID_DLG_INISET_TAB_DRAW), LS(LID_DLG_INISET_TAB_WIRE), LS(LID_DLG_INISET_TAB_POST), LS(LID_DLG_INISET_TAB_HOTKEY) };
	for (int i = 0; i < 4; i++) { item.pszText = const_cast<LPTSTR>((LPCTSTR)tabs[i]); m_wndTab.InsertItem(i, &item); }
	m_dlgDraw.ShowWindow(SW_SHOW);
	OnUpdateDialog(FALSE);
/*	m_dlgWire.m_angCircleApp = m_pIniArr[ANGLE_CIRCLE];
	m_dlgWire.m_lngChain = m_pIniArr[LNG_APP_WIRE_CHAIN];
	m_dlgWire.m_lngChain = m_pIniArr[LNG_APP_WIRE_CHAIN];
	m_dlgWire.m_angAcuteMax = m_pIniArr[ANG_ACUTE_MAX];
	m_dlgWire.m_angAcuteMin = m_pIniArr[ANG_ACUTE_MIN];
	m_dlgWire.m_angObtuseMax = m_pIniArr[ANG_OBTUSE_MAX];
	m_dlgWire.m_angObtuseMin = m_pIniArr[ANG_OBTUSE_MIN];
	m_dlgWire.m_radCornerRound  = m_pIniArr[RAD_CORNER_ROUND];

	m_dlgWire.m_rateAppHole  = m_pIniArr[RATE_APP_WIRE_APP_HOLE];
	m_dlgWire.m_rateAcuteHole  = m_pIniArr[RATE_APP_WIRE_ACUTE_HOLE];
	m_dlgWire.m_rateObtuseHole  = m_pIniArr[RATE_APP_WIRE_OBTUSE_HOLE];
	m_dlgWire.UpdateData(FALSE);
*/
	ApplyCommonButtons(this);
	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CInitSetDlg::OnUpdateDialog(BOOL bSave)
{
	m_dlgWire.UpDate(m_pIniArr,m_pIni_chArr,bSave);
	m_dlgDraw.UpDate(m_pIniArr,bSave);
	m_dlgPost.UpDate(m_pIniArr,bSave);
	m_dlgHotkey.UpDate(bSave);
}

void CInitSetDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	OnUpdateDialog(m_bSave);
	if(m_bSave == TRUE)
	{
    // 단축키 즉시 적용
/*    CMyCAM2View* pView = (CMyCAM2View*)((CFrameWnd*)AfxGetMainWnd())->GetActiveView();
    if (pView != NULL)
        pView->SetCommandMap(m_dlgHotkey.m_mapCommand);
*/
		POSITION posTmpl = AfxGetApp()->GetFirstDocTemplatePosition();
		while (posTmpl != NULL)
		{
				CDocTemplate* pTmpl = AfxGetApp()->GetNextDocTemplate(posTmpl);
				POSITION posDoc = pTmpl->GetFirstDocPosition();
				while (posDoc != NULL)
				{
						CDocument* pDoc = pTmpl->GetNextDoc(posDoc);
						POSITION posView = pDoc->GetFirstViewPosition();
						while (posView != NULL)
						{
								CMyCAM2View* pV = DYNAMIC_DOWNCAST(CMyCAM2View, pDoc->GetNextView(posView));
								if (pV != NULL)
										pV->SetCommandMap(m_dlgHotkey.m_mapCommand);
						}
				}
		}
    UpdateData(TRUE);

		g_SaveIni();
		double tm = g_GetAutoSaveTime();
		int AutosaveInterval = (int)(tm * 1000 * 60);
//		AfxGetApp()->GetDataRecoveryHandler()->SetAutosaveInterval(AutosaveInterval);
	}
//	m_dlgPost.UpDate(m_pIniArr,m_bSave);
//	m_dlgWire.Update(m_pIniArr,TRUE);
//	m_dlgDraw.Update(m_pIniArr,TRUE);

	CDialogEx::OnOK();
}
