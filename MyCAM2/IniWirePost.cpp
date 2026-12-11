// IniWirePost.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "IniWirePost.h"
#include "afxdialogex.h"

#include "../mycl/global_wire.h"
#include "../mydraw/global_draw.h"
#include "LangApply.h"

// CIniWirePost 대화 상자입니다.

IMPLEMENT_DYNAMIC(CIniWirePost, CDialogEx)

CIniWirePost::CIniWirePost(CWnd* pParent /*=NULL*/)
	: CDialogEx(CIniWirePost::IDD, pParent)
{
	m_iExt = 0;
	m_name_5 = _T("");
	m_dWireDia = 0.25;
	m_lngshort = 0.0;
}

CIniWirePost::~CIniWirePost()
{
}

void CIniWirePost::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_INI_EXT_0, m_iExt);
	DDX_Text(pDX, IDC_NAME_POST_0, m_name[0]);
	DDX_Text(pDX, IDC_NAME_POST_1, m_name[1]);
	DDX_Text(pDX, IDC_NAME_POST_2, m_name[2]);
	DDX_Text(pDX, IDC_NAME_POST_3, m_name[3]);
	DDX_Text(pDX, IDC_NAME_POST_4, m_name[4]);
	DDX_Text(pDX, IDC_NAME_POST_5, m_name_5);
	DDX_Text(pDX, IDC_NAME_POST_6, m_dWireDia);
	DDX_Text(pDX, IDC_NAME_POST_7, m_lngshort);
	DDX_Text(pDX, IDC_NAME_POST_8, m_szconcaveTxt);
	DDX_Text(pDX, IDC_NAME_POST_9, m_szconcaveRad);
	DDX_Text(pDX, IDC_NAME_POST_10, m_szconvexTxt);
	DDX_Text(pDX, IDC_NAME_POST_11, m_szconvexRad);
}


BEGIN_MESSAGE_MAP(CIniWirePost, CDialogEx)
	ON_WM_DESTROY()
	ON_COMMAND_RANGE(IDC_LOAD_POST_0,IDC_LOAD_POST_5, OnLoadPostName)
END_MESSAGE_MAP()


// CIniWirePost 메시지 처리기입니다.


BOOL CIniWirePost::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
//	m_iExt = g_GetPostType();
	m_iExt = g_GetPostType();
	for(int i=0; i < NO_MACHINE_NO; i++)
	{
		m_name[i] = g_GetName_Post(i);
	}
	m_name_5 = g_GetName_USBFolder();
	UpdateData(FALSE);
	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CIniWirePost::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
//	g_SetPostType(m_iExt);
}

void CIniWirePost::UpDate(double * pdoubleArr,BOOL bSave)
{
	if(bSave == TRUE)
	{
		UpdateData(TRUE);
		g_SetPostType(m_iExt);
		for(int i=0; i < NO_MACHINE_NO; i++)
		{
			g_SetName_Post(i,m_name[i].GetBuffer());
			m_name[i].ReleaseBuffer();
		}
		g_SetName_USBFolder(m_name_5.GetBuffer());
		m_name_5.ReleaseBuffer();
		pdoubleArr[LNG_WIRE_DIAMETER] = m_dWireDia;
		pdoubleArr[LNG_WIRE_SHORT] = m_lngshort;
		g_SetConcaveText(m_szconcaveTxt.GetBuffer());
		m_szconcaveTxt.ReleaseBuffer();
		g_SetConcaveRadius(m_szconcaveRad.GetBuffer());
		m_szconcaveRad.ReleaseBuffer();
		g_SetConvexText(m_szconvexTxt.GetBuffer());
		m_szconvexTxt.ReleaseBuffer();
		g_SetConvexRadius(m_szconvexRad.GetBuffer());
		m_szconvexTxt.ReleaseBuffer();
	}
	else
	{
		m_dWireDia = pdoubleArr[LNG_WIRE_DIAMETER];
		m_lngshort = pdoubleArr[LNG_WIRE_SHORT];
		m_szconcaveTxt = g_GetConcaveText();
		m_szconcaveRad = g_GetConcaveRadius();
		m_szconvexTxt = g_GetConvexText();
		m_szconvexRad = g_GetConvexRadius();
		UpdateData(FALSE);
	}
}

void CIniWirePost::SaveDirectory(UINT id,CString strFile)
{
	BROWSEINFO BrInfo;
	TCHAR szBuffer[512];                                      // 경로저장 버퍼 

	::ZeroMemory(&BrInfo, sizeof(BROWSEINFO));
	::ZeroMemory(szBuffer, 512);
//	_tcscpy(szBuffer,strFile.GetBuffer());

	BrInfo.hwndOwner = GetSafeHwnd();
	BrInfo.lpszTitle = _T("파일이 저장될 폴더를 선택하세요");
	BrInfo.ulFlags = BIF_NEWDIALOGSTYLE | BIF_EDITBOX | BIF_RETURNONLYFSDIRS;
	LPITEMIDLIST pItemIdList = ::SHBrowseForFolder(&BrInfo);
	::SHGetPathFromIDList(pItemIdList, szBuffer);               // 파일경로 읽어오기

        // 경로를 가져와 사용할 경우, Edit Control 에 값 저장
	SetDlgItemText(id+IDC_NAME_POST_0,szBuffer);
	AfxGetApp()->WriteProfileString(_T("DIRECTORY"), _T("COPYDIR"),szBuffer);
	m_name_5 = szBuffer;
	UpdateData(FALSE);
}

void CIniWirePost::SavePostName(UINT id,CString strFile)
{
	CString str =_T("Post files(*.pst)|*.pst||");
	CString ext = _T(".pst");
	CFileDialog dlg(TRUE,ext,strFile,OFN_OVERWRITEPROMPT ,str, NULL);
	dlg.m_ofn.lpstrTitle = TEXT("Post file Open");	
	if (dlg.DoModal() == IDOK)
	{
//		_tcscpy(m_pList->List_Mach[id],dlg.GetPathName());
		SetDlgItemText(id+IDC_NAME_POST_0,dlg.GetPathName());
		g_SetName_Post(id,dlg.GetPathName().GetBuffer());
		dlg.GetPathName().ReleaseBuffer();
		UpdateData(TRUE);
	}
}

void CIniWirePost::OnLoadPostName(UINT nID)
{
	UINT id = nID - IDC_LOAD_POST_0;
	CString strFile;// = m_pList->List_Mach[id];
	strFile = g_GetName_Post(id);
	if((id >= 0) && (id < 5))
			SavePostName(id,strFile);
	else
			SaveDirectory(id,strFile);
//		::SendMessage(m_hwndParent,WM_RESET_POST,0,(LPARAM)dlg.GetPathName().GetBuffer());
}

