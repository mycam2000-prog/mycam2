// DataBaseDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DataBaseDlg.h"
#include "afxdialogex.h"

#include "global_draw.h"

// CDataBaseDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDataBaseDlg, CDialogEx)

CDataBaseDlg::CDataBaseDlg(CDrawLinkArray * pEle,CWnd* pParent /*=NULL*/)
	: CDialogEx(CDataBaseDlg::IDD, pParent),m_pElement(pEle)
{

	EnableAutomation();
	m_pwndShow = NULL;
	m_pList = NULL;
}

CDataBaseDlg::~CDataBaseDlg()
{
}

void CDataBaseDlg::OnFinalRelease()
{
	// 자동화 개체에 대한 마지막 참조가 해제되면
	// OnFinalRelease가 호출됩니다. 기본 클래스에서 자동으로 개체를 삭제합니다.
	// 기본 클래스를 호출하기 전에 개체에 필요한 추가 정리 작업을
	// 추가하십시오.

	CDialogEx::OnFinalRelease();
}

void CDataBaseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_BASE, m_Tab);
}


BEGIN_MESSAGE_MAP(CDataBaseDlg, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_BASE, &CDataBaseDlg::OnSelchangeTabBase)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDOK, &CDataBaseDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_DB_SAVE, &CDataBaseDlg::OnClickedDbSave)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CDataBaseDlg, CDialogEx)
END_DISPATCH_MAP()

// 참고: IID_IDataBaseDlg에 대한 지원을 추가하여
//  VBA에서 형식 안전 바인딩을 지원합니다. 
//  이 IID는 .IDL 파일에 있는 dispinterface의 GUID와 일치해야 합니다.

// {7E36D994-F75C-41BF-84AA-E0CBF6CD1E1D}
static const IID IID_IDataBaseDlg =
{ 0x7E36D994, 0xF75C, 0x41BF, { 0x84, 0xAA, 0xE0, 0xCB, 0xF6, 0xCD, 0x1E, 0x1D } };

BEGIN_INTERFACE_MAP(CDataBaseDlg, CDialogEx)
	INTERFACE_PART(CDataBaseDlg, IID_IDataBaseDlg, Dispatch)
END_INTERFACE_MAP()


// CDataBaseDlg 메시지 처리기입니다.


BOOL CDataBaseDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_pList = g_pCompanyList;
//	m_pList->ReadData();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
  CString sttemp;
	sttemp.LoadString(IDS_MESSAGE_1004);
	m_Tab.InsertItem(1,sttemp);
	sttemp.LoadString(IDS_MESSAGE_1005);
	m_Tab.InsertItem(2,sttemp);
	sttemp.LoadString(IDS_MESSAGE_1006);
	m_Tab.InsertItem(3,sttemp);

	int posY = 120;
	CRect rect;
	m_Tab.GetClientRect(&rect);

	m_StAccountDlg.SetList(m_pList,m_pElement);
	m_StAccountDlg.Create(IDD_STACCOUNT,&m_Tab);
	m_StAccountDlg.SetWindowPos(NULL,2,20,rect.Width()-2,rect.Height()-20,SWP_SHOWWINDOW|SWP_NOZORDER);
	m_pwndShow = &m_StAccountDlg;

	m_CompanyDlg.SetList(m_pList);
	m_CompanyDlg.Create(IDD_COMPANY,&m_Tab);
	m_CompanyDlg.SetWindowPos(NULL,2,20,rect.Width()-2,rect.Height()-20,SWP_NOZORDER);
	m_CompanyDlg.SetWindowCompany(m_StAccountDlg.GetSafeHwnd());

	m_SalesDlg.SetList(m_pList);
	m_SalesDlg.Create(IDD_SALES,&m_Tab);
	m_SalesDlg.SetWindowPos(NULL,2,20,rect.Width()-2,rect.Height()-20,SWP_NOZORDER);

	m_StAccountDlg.m_grid_unit.SetWindowPos(NULL,2,35,rect.Width()-2,posY-20,SWP_NOZORDER);
//	m_StAccountDlg.m_grid.SetWindowPos(NULL,2,posY+45,rect.Width()-2,rect.Height()-35,SWP_NOZORDER);
//	m_StAccountDlg.m_grid.Invalidate();
	m_CompanyDlg.m_grid.SetWindowPos(NULL,2,35,rect.Width()-2,rect.Height()-35,SWP_NOZORDER);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDataBaseDlg::OnSelchangeTabBase(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
	if(m_pwndShow != NULL)
	{
		m_pwndShow->ShowWindow(SW_HIDE);
		m_pwndShow = NULL;
	}
	int nIndex = m_Tab.GetCurSel();
	switch(nIndex)
	{
		case 2:
			m_SalesDlg.ShowWindow(SW_SHOW);
			m_pwndShow = &m_SalesDlg;
			break;
		case 1:
			m_CompanyDlg.ShowWindow(SW_SHOW);
			m_pwndShow = &m_CompanyDlg;
			break;
		case 0:
			m_StAccountDlg.ShowWindow(SW_SHOW);
			m_pwndShow = &m_StAccountDlg;
			break;
	}
}


void CDataBaseDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CDataBaseDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	m_CompanyDlg.SaveData();
	CDialogEx::OnOK();
}


void CDataBaseDlg::OnClickedDbSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_pList->WriteData();
}
