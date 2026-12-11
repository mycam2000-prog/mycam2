// PostProcessWaterjet.cpp : ���� �����Դϴ�.
//

#include "stdafx.h"
#include "PostProcessWaterjet.h"
#include "afxdialogex.h"
#include "LangApply.h"


// CPostProcessWaterjet ��ȭ �����Դϴ�.

IMPLEMENT_DYNAMIC(CPostProcessWaterjet, CDialogEx)

CPostProcessWaterjet::CPostProcessWaterjet(CString strFile,CWnd* pParent /*=NULL*/)
	: CDialogEx(CPostProcessWaterjet::IDD, pParent),m_strFile(strFile)
{

	m_iAbs = 0;
}

CPostProcessWaterjet::~CPostProcessWaterjet()
{
}

void CPostProcessWaterjet::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_ABS, m_iAbs);
	DDX_Text(pDX, IDC_MANUAL_CUT, m_strManualCut);
	DDX_Text(pDX, IDC_MANUAL_THREAD, m_strManualThread);
	DDX_Text(pDX, IDC_CUT_CODE, m_sInitCode);
	DDX_Text(pDX, IDC_MOLD_HGT, m_dMoldHgt);
	DDX_Text(pDX, IDC_RELIFE_HGT, m_sRpdHgt);
	DDX_Text(pDX, IDC_PGM_HGT, m_dPgmHgt);
	DDX_Text(pDX, IDC_CUT_HGT, m_sCutHgt);
	DDX_Text(pDX, IDC_COMMENT, m_strCmt);
	DDX_Check(pDX, IDC_CUTLENGTH, m_bCutLength);
	DDX_Check(pDX, IDC_MODAL, m_bModal);
	DDX_Check(pDX, IDC_CHK_HOMERETURN, m_bHomeReturn);
	DDX_Text(pDX, IDC_PRGNO, m_iPrgNo);
	DDX_Text(pDX, IDC_NO_PERIOD, m_iNoPeriod);
}


BEGIN_MESSAGE_MAP(CPostProcessWaterjet, CDialogEx)
END_MESSAGE_MAP()


// CPostProcessWaterjet �޽��� ó�����Դϴ�.


BOOL CPostProcessWaterjet::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  ���⿡ �߰� �ʱ�ȭ �۾��� �߰��մϴ�.

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// ����: OCX �Ӽ� �������� FALSE�� ��ȯ�ؾ� �մϴ�.
}

BOOL CPostProcessWaterjet::IsRemoveBlank()
{
	BOOL rt;
	rt = _tstoi(m_strcmt[22][8][0]);
	rt &= 3;
	rt = rt >> 1;
	return rt;
}

CString CPostProcessWaterjet::GetUnitAbsIncr()
{
	return m_iAbs == 1 ? m_strcmt[20][0][0] : m_strcmt[20][1][0];
}

