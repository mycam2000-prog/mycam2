// WaterNameDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "WaterNameDlg.h"
#include "afxdialogex.h"
#include "LangApply.h"


// CWaterNameDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CWaterNameDlg, CDialogEx)

CWaterNameDlg::CWaterNameDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CWaterNameDlg::IDD, pParent)
{
}

CWaterNameDlg::~CWaterNameDlg()
{
}

void CWaterNameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_GridControl(pDX, IDC_WATER_NAME, m_grid);
}


BEGIN_MESSAGE_MAP(CWaterNameDlg, CDialogEx)
END_MESSAGE_MAP()


// CWaterNameDlg 메시지 처리기입니다.


BOOL CWaterNameDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	ApplyCommonButtons(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
