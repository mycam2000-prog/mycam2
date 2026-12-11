// AddCompanyDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "AddCompanyDlg.h"
#include "afxdialogex.h"
#include "../interface/vc/messagedef.h"


// CAddCompanyDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAddCompanyDlg, CDialogEx)

CAddCompanyDlg::CAddCompanyDlg(HWND hwnd,COMPANYHEADER  * data,CWnd* pParent /*=NULL*/)
	: CDialogEx(CAddCompanyDlg::IDD,pParent),m_hwdCount(hwnd),m_pCpy(data)
{
	m_szAddress = _T("");
	m_szBusiStatus = _T("");
	for(int i=0;i<10;i++)
		m_unit[i] = 0.0f;
	m_szEmail = _T("");
	m_szEvent = _T("");
	m_szNameCpy = _T("");
	m_szMobile = _T("");
	m_szNameReg = _T("");
	m_szNamePst = _T("");
	m_noTax = 0;
	m_szTel = _T("");
	m_dHole = 0.0f;
	m_dHoleDia = 0.0f;
	m_dSuper = 0.0f;
	m_dTaper = 0.0f;
	m_dSet = 0.0f;
	m_dEtc = 0.0f;
	m_dThread = 0.0f;
	m_noTax_2 = 0;
	m_noTax_5 = 0;
}

CAddCompanyDlg::~CAddCompanyDlg()
{
}

void CAddCompanyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_CPY_ADDRESS, m_szAddress);
	DDX_Text(pDX, IDC_CPY_BNSTATUS, m_szBusiStatus);
	DDX_Text(pDX, IDC_CPY_UNIT_1, m_unit[0]);
	DDX_Text(pDX, IDC_CPY_UNIT_2, m_unit[1]);
	DDX_Text(pDX, IDC_CPY_UNIT_3, m_unit[2]);
	DDX_Text(pDX, IDC_CPY_UNIT_4, m_unit[3]);
	DDX_Text(pDX, IDC_CPY_UNIT_5, m_unit[4]);
	DDX_Text(pDX, IDC_CPY_UNIT_6, m_unit[5]);
	DDX_Text(pDX, IDC_CPY_UNIT_7, m_unit[6]);
	DDX_Text(pDX, IDC_CPY_UNIT_8, m_unit[7]);
	DDX_Text(pDX, IDC_CPY_UNIT_9, m_unit[8]);
	DDX_Text(pDX, IDC_CPY_UNIT_10, m_unit[9]);
	DDX_Text(pDX, IDC_CPY_EMAIL, m_szEmail);
	DDX_Text(pDX, IDC_CPY_EVENT, m_szEvent);
	DDX_Text(pDX, IDC_CPY_NAME, m_szNameCpy);
	DDX_Text(pDX, IDC_CPY_NOMOBILE, m_szMobile);
	DDX_Text(pDX, IDC_CPY_NOMOBILE2, m_szMobile2);
	DDX_Text(pDX, IDC_CPY_NAME_REG, m_szNameReg);
	DDX_Text(pDX, IDC_CPY_NAME_PST, m_szNamePst);
	DDX_Text(pDX, IDC_CPY_NOTAX, m_noTax);
	DDX_Text(pDX, IDC_CPY_NOTEL, m_szTel);
	DDX_Text(pDX, IDC_CPY_UNIT_HOLE, m_dHole);
	DDX_Text(pDX, IDC_CPY_UNIT_HOLEDIA, m_dHoleDia);
	DDX_Text(pDX, IDC_CPY_UNIT_SUPER, m_dSuper);
	DDX_Text(pDX, IDC_CPY_UNIT_TAPER, m_dTaper);
	DDX_Text(pDX, IDC_CPY_UNIT_11, m_dSet);
	DDX_Text(pDX, IDC_CPY_UNIT_12, m_dEtc);
	DDX_Text(pDX, IDC_CPY_UNIT_13, m_dThread);
	DDX_Text(pDX, IDC_CPY_NOTAX2, m_noTax_2);
	DDX_Text(pDX, IDC_CPY_NOTAX3, m_noTax_5);
}


BEGIN_MESSAGE_MAP(CAddCompanyDlg, CDialogEx)
	ON_WM_CLOSE()
END_MESSAGE_MAP()


// CAddCompanyDlg 메시지 처리기입니다.


BOOL CAddCompanyDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	if(m_pCpy)
	{
	memcpy(m_unit,m_pCpy->unit.addRate,sizeof(double)*NO_MAX_RATE);
	m_noTax = m_pCpy->notax.noTax;
	m_noTax_2 = m_pCpy->notax.noTax_2;
	m_noTax_5 = m_pCpy->notax.noTax_5;
	m_dTaper = m_pCpy->unit.addRate[UNIT_TAPER];
	m_dThread = m_pCpy->unit.addRate[UNIT_THREAD];
	m_dHole = m_pCpy->unit.addRate[UNIT_SHORT];
	m_dSuper = m_pCpy->unit.addRate[UNIT_SUPER];
	m_dSet = m_pCpy->unit.addRate[UNIT_SET];
	m_dEtc = m_pCpy->unit.addRate[UNIT_ETC];
	m_dHoleDia = m_pCpy->unit.lngsmall;
	m_szAddress = m_pCpy->address;
	m_szNameCpy = m_pCpy->name_cpm;
	m_szBusiStatus = m_pCpy->busiStatus;
	m_szEmail = m_pCpy->email;
	m_szEvent = m_pCpy->szevent;
	m_szMobile = m_pCpy->tel_mobile;
	m_szMobile2 = m_pCpy->tel_mobile_reg;
	m_szNameReg = m_pCpy->name_reg;
	m_szNamePst = m_pCpy->name_pst;
	m_szTel = m_pCpy->tel_pst;
/*
int lng;
	lng = m_szAddress.GetLength()+1;
	_tcscpy_s(pdata->address, lng, m_szAddress);
	lng = m_szBusiStatus.GetLength()+1;
	_tcscpy_s(pdata->busiStatus, lng, m_szBusiStatus);
	lng = m_szEmail.GetLength()+1;
	_tcscpy_s(pdata->email, lng, m_szEmail);
	lng = m_szEvent.GetLength()+1;
	_tcscpy_s(pdata->szevent, lng, m_szEvent);
	lng = m_szNameCpy.GetLength()+1;
	_tcscpy_s(pdata->name_cpm, lng, m_szNameCpy);
	lng = m_szMobile.GetLength()+1;
	_tcscpy_s(pdata->tel_mobile, lng, m_szMobile);
	lng = m_szMobile2.GetLength()+1;
	_tcscpy_s(pdata->tel_mobile_reg, lng, m_szMobile2);
	lng = m_szNameReg.GetLength()+1;
	_tcscpy_s(pdata->name_reg, lng, m_szNameReg);
	lng = m_szNamePst.GetLength()+1;
	_tcscpy_s(pdata->name_pst, lng, m_szNamePst);
	lng = m_szTel.GetLength()+1;
	_tcscpy_s(pdata->tel_pst, lng, m_szTel);
	}
*/
		UpdateData(FALSE);
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CAddCompanyDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	UpdateData();
	PCOMPANYHEADER pdata;

	if(m_pCpy == NULL)
		pdata = new COMPANYHEADER;
	else
		pdata = m_pCpy;

	memcpy(pdata->unit.addRate,m_unit,sizeof(double)*NO_MAX_RATE);
	pdata->notax.noTax = (unsigned short)m_noTax;
	pdata->notax.noTax_2 = (unsigned short)m_noTax_2;
	pdata->notax.noTax_5 = m_noTax_5;
	pdata->unit.addRate[UNIT_TAPER] = m_dTaper;
	pdata->unit.addRate[UNIT_THREAD] = m_dThread;
	pdata->unit.addRate[UNIT_SHORT] = m_dHole;
	pdata->unit.addRate[UNIT_SUPER] = m_dSuper;
	pdata->unit.addRate[UNIT_SET] = m_dSet;
	pdata->unit.addRate[UNIT_ETC] = m_dEtc;
	pdata->unit.lngsmall = m_dHoleDia;
	int lng;
	lng = m_szAddress.GetLength()+1;
	_tcscpy_s(pdata->address, lng, m_szAddress);
	lng = m_szBusiStatus.GetLength()+1;
	_tcscpy_s(pdata->busiStatus, lng, m_szBusiStatus);
	lng = m_szEmail.GetLength()+1;
	_tcscpy_s(pdata->email, lng, m_szEmail);
	lng = m_szEvent.GetLength()+1;
	_tcscpy_s(pdata->szevent, lng, m_szEvent);
	lng = m_szNameCpy.GetLength()+1;
	_tcscpy_s(pdata->name_cpm, lng, m_szNameCpy);
	lng = m_szMobile.GetLength()+1;
	_tcscpy_s(pdata->tel_mobile, lng, m_szMobile);
	lng = m_szMobile2.GetLength()+1;
	_tcscpy_s(pdata->tel_mobile_reg, lng, m_szMobile2);
	lng = m_szNameReg.GetLength()+1;
	_tcscpy_s(pdata->name_reg, lng, m_szNameReg);
	lng = m_szNamePst.GetLength()+1;
	_tcscpy_s(pdata->name_pst, lng, m_szNamePst);
	lng = m_szTel.GetLength()+1;
	_tcscpy_s(pdata->tel_pst, lng, m_szTel);

	if(m_pCpy == NULL)
	{
		PCOMPANYHEADER pHave;
		int size = m_pList->m_arrAdd.GetSize();
		unsigned int no_id = 0;
		int old = 0;
		for(int i =0;i < size; i++)
		{
			pHave = m_pList->GetCompanyData(i);
			if(pHave->ID >= no_id)
				no_id = pHave->ID+1;
		}
		pdata->ID = no_id;
		::SendMessage(m_hwdCount,WM_USER_STACOUNT,(WPARAM)COMPANY_ADD,(LPARAM)pdata);
	}

	CDialogEx::OnOK();
}


void CAddCompanyDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnClose();
}


BOOL CAddCompanyDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
			pMsg->wParam = VK_TAB;
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}
