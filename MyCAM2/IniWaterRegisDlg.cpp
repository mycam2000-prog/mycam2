// IniWaterRegisDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "IniWaterRegisDlg.h"
#include "afxdialogex.h"


// CIniWaterRegisDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CIniWaterRegisDlg, CDialogEx)

CIniWaterRegisDlg::CIniWaterRegisDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CIniWaterRegisDlg::IDD, pParent)
{

	m_0 = _T("");
}

CIniWaterRegisDlg::~CIniWaterRegisDlg()
{
}

void CIniWaterRegisDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_WATERREGRI_0, m_0);
	DDX_Text(pDX, IDC_WATERREGRI_1, m_1);
	DDX_Text(pDX, IDC_WATERREGRI_2, m_2);
	DDX_Text(pDX, IDC_WATERREGRI_3, m_3);
	DDX_Text(pDX, IDC_WATERREGRI_4, m_4);
	DDX_Text(pDX, IDC_WATERREGRI_5, m_5);
	DDX_Text(pDX, IDC_WATERREGRI_6, m_6);
	DDX_Text(pDX, IDC_WATERREGRI_7, m_7);
	DDX_Text(pDX, IDC_WATERREGRI_8, m_8);
	DDX_Text(pDX, IDC_WATERREGRI_9, m_9);
}


BEGIN_MESSAGE_MAP(CIniWaterRegisDlg, CDialogEx)
END_MESSAGE_MAP()


// CIniWaterRegisDlg 메시지 처리기입니다.

void CIniWaterRegisDlg::UpDate(BOOL bSave)
{
	CString cs;
	int len;
	int norad = IDC_WATERREGRI_0;
	if(bSave)
	{
		UpdateData(TRUE);
		for(int i = 0; i < 10; i++ )
		{
			GetDlgItem(norad++)->GetWindowText(cs);
			len = sizeof(TCHAR[SIZE_DOUBLE_CHAR]);
			ZeroMemory(m_pWInfor->m_pCutName[NO_WATER_MATRIAL_NAME][i],len);
			_tcscpy(m_pWInfor->m_pCutName[NO_WATER_MATRIAL_NAME][i], cs.GetBuffer());

//			m_pWInfor->m_pCutName[NO_WATER_MATRIAL_NAME][i] = cs;
		}
		cs = "mycam2";
		m_pWInfor->SaveWireConditionData(&cs,m_pWInfor);
	}
	else
	{
		for(int i = 0; i < 10; i++ )
		{
			cs.Format(_T("%s"),m_pWInfor->m_pCutName[NO_WATER_MATRIAL_NAME][i]);
			GetDlgItem(norad++)->SetWindowText(cs.GetBuffer());
		}

		UpdateData(TRUE);
	}
}


	BOOL CIniWaterRegisDlg::OnInitDialog()
	{
		CDialogEx::OnInitDialog();

		// TODO:  여기에 추가 초기화 작업을 추가합니다.
		return TRUE;  // return TRUE unless you set the focus to a control
		// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
	}
