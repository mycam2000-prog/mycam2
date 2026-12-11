// Rapid2LineDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"

#include "Rapid2LineDlg.h"
#include "afxdialogex.h"
#include "../MyDraw/Global_draw.h"
// CRapid2LineDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CRapid2LineDlg, CDialogEx)

CRapid2LineDlg::CRapid2LineDlg(CCl_Ele * pEle,CWnd* pParent /*=NULL*/)
	: CDialogEx(CRapid2LineDlg::IDD, pParent),m_pEle(pEle)
{

	m_sz1stCode = _T("");
	m_szCode2nd = _T("");
	m_szEle = _T("");
	m_szFeed = _T("");
	m_bFirst = true;
	m_bSelStart = true;
}

CRapid2LineDlg::~CRapid2LineDlg()
{
}

void CRapid2LineDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_R2L_1ST, m_sz1stCode);
	DDX_Text(pDX, IDC_R2L_1ST2, m_szCode2nd);
	DDX_Text(pDX, IDC_R2L_ELE, m_szEle);
	DDX_Text(pDX, IDC_R2L_FEED, m_szFeed);
	DDX_Control(pDX, IDC_R2L_MACH, m_Com_Mach);
	DDX_Check(pDX, IDC_SEL_FIRST, m_bSelStart);
}


BEGIN_MESSAGE_MAP(CRapid2LineDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_R2L_MACH, &CRapid2LineDlg::OnSelchangeR2lMach)
END_MESSAGE_MAP()


// CRapid2LineDlg 메시지 처리기입니다.


void CRapid2LineDlg::OnSelchangeR2lMach()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	m_pEle->SetEDMCondition(_ttof(m_szEle));
	m_pEle->SetFeedrates(_ttof(m_szFeed));
	int size;
	size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR;
	if(m_noCom == 0)
	{
		if(m_bFirst == true)
		{
			for(int i = 0; i < MAX_MACHINE_NO; i++)
			{
				ZeroMemory(m_pEle->GetProperty()->strMisc[i],size);
				ZeroMemory(m_pEle->GetProperty()->strCommand[i],size);
				_tcscpy(m_pEle->GetProperty()->strMisc[i],m_sz1stCode.GetBuffer());
				_tcscpy(m_pEle->GetProperty()->strCommand[i],m_szCode2nd.GetBuffer());
			}
		}
		else
		{
				ZeroMemory(m_pEle->GetProperty()->strMisc[m_noCom],size);
				ZeroMemory(m_pEle->GetProperty()->strCommand[m_noCom],size);
				_tcscpy(m_pEle->GetProperty()->strMisc[m_noCom],m_sz1stCode.GetBuffer());
				_tcscpy(m_pEle->GetProperty()->strCommand[m_noCom],m_szCode2nd.GetBuffer());
		}
		m_bFirst = false;
	}
	else
	{
		ZeroMemory(m_pEle->GetProperty()->strMisc[m_noCom],size);
		ZeroMemory(m_pEle->GetProperty()->strCommand[m_noCom],size);
		_tcscpy(m_pEle->GetProperty()->strMisc[m_noCom],m_sz1stCode.GetBuffer());
		_tcscpy(m_pEle->GetProperty()->strCommand[m_noCom],m_szCode2nd.GetBuffer());
	}
	m_noCom = m_Com_Mach.GetCurSel();
	m_sz1stCode = m_pEle->GetProperty()->strMisc[m_noCom];
	m_szCode2nd = m_pEle->GetProperty()->strCommand[m_noCom];
	UpdateData(FALSE);
}

CString  CRapid2LineDlg::FilterMachineName(int no,CString str)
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


BOOL CRapid2LineDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_noCom = 0;
	CWinApp *pApp = AfxGetApp();
	CString sMode;
	CString strMach;

	m_sz1stCode = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_CODE"),_T(""));
	m_szCode2nd = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_CODE_TAIL"),_T(""));
	m_szEle = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_ELE"),_T(""));
	m_szFeed = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_FEED"),_T(""));

	m_Com_Mach.ResetContent();

	for(int i=0; i < NO_MACHINE_NO; i++)
	{
		strMach = g_GetName_Post(i);
		strMach = FilterMachineName(i+1,strMach);
		m_Com_Mach.AddString(strMach);
	}
/*
	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_1"),_T("None"));
	strMach = FilterMachineName(1,strMach);
	m_Com_Mach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_2"),_T("None"));
	strMach = FilterMachineName(2,strMach);
	m_Com_Mach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_3"),_T("None"));
	strMach = FilterMachineName(3,strMach);
	m_Com_Mach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_4"),_T("None"));
	strMach = FilterMachineName(4,strMach);
	m_Com_Mach.AddString(strMach);

	strMach = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_5"),_T("None"));
	strMach = FilterMachineName(5,strMach);
	m_Com_Mach.AddString(strMach);
*/
	m_Com_Mach.SetCurSel(m_noCom);
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CRapid2LineDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	UpdateData(TRUE);
	int size;
	size = sizeof(TCHAR)*SIZE_DOUBLE_CHAR;
	m_pEle->SetEDMCondition(_ttof(m_szEle));
	m_pEle->SetFeedrates(_ttof(m_szFeed));
	CString str;
	str = m_sz1stCode + _T("/") + m_szCode2nd;
	if(m_bFirst == true)
	{
		for(int i = 0; i < MAX_MACHINE_NO; i++)
		{
			ZeroMemory(m_pEle->GetProperty()->strMisc[i],size);
			ZeroMemory(m_pEle->GetProperty()->strCommand[i],size);
			_tcscpy(m_pEle->GetProperty()->strMisc[i],str.GetBuffer());
		}
	}
	else
	{
		ZeroMemory(m_pEle->GetProperty()->strMisc[m_noCom],size);
		ZeroMemory(m_pEle->GetProperty()->strCommand[m_noCom],size);
		_tcscpy(m_pEle->GetProperty()->strMisc[m_noCom],str.GetBuffer());
	}
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_CODE"),m_sz1stCode);
	pApp->WriteProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_CODE_TAIL"),m_szCode2nd);
	pApp->WriteProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_ELE"),m_szEle);
	pApp->WriteProfileString(_T("WIRE_PARAM_SET"), _T("WIRE_APP_FEED"),m_szFeed);
	CDialogEx::OnOK();
}
