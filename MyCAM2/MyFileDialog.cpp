// MyFileDialog.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "MyFileDialog.h"
#include "resource.h"


// CMyFileDialog

IMPLEMENT_DYNAMIC(CMyFileDialog, CFileDialog)

CMyFileDialog::CMyFileDialog(
    BOOL    bOpenFileDialog,
    LPCTSTR lpszDefExt,
    LPCTSTR lpszFileName,
    DWORD   dwFlags,
    LPCTSTR lpszFilter,
    CWnd*   pParentWnd,
    DWORD   nSize,
    BOOL    bVistaStyle)
    : CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName,
                  dwFlags, lpszFilter, pParentWnd,
                  nSize,
                  FALSE)      // bVistaStyle 강제 FALSE (커스텀 템플릿 필수)
    , m_bOptionChecked(FALSE)
{
    // 커스텀 템플릿 연결
    m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_FILEOPEN_CUSTOM);
    m_ofn.hInstance      = AfxGetInstanceHandle();
    m_ofn.Flags         |= OFN_ENABLETEMPLATE;
}
 
CMyFileDialog::~CMyFileDialog()
{
}


BEGIN_MESSAGE_MAP(CMyFileDialog, CFileDialog)
	ON_COMMAND(IDC_CHK_OPTION, &CMyFileDialog::OnCheckOption)
END_MESSAGE_MAP()



// CMyFileDialog 메시지 처리기입니다.




BOOL CMyFileDialog::OnInitDialog()
{
	CFileDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	    CheckDlgButton(IDC_CHK_OPTION, BST_UNCHECKED);
 
    // 에디트 초기값 및 비활성화 (체크 후 활성화)
    SetDlgItemText(IDC_EDIT_DESC, _T(""));
    GetDlgItem(IDC_EDIT_DESC)->EnableWindow(FALSE);
 
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CMyFileDialog::OnCheckOption()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
    // BS_AUTOCHECKBOX 가 이미 토글 완료한 상태를 읽음
    BOOL bChecked = (IsDlgButtonChecked(IDC_CHK_OPTION) == BST_CHECKED);
 
    CWnd* pEdit = GetDlgItem(IDC_EDIT_DESC);
    if (pEdit)
    {
        pEdit->EnableWindow(bChecked);
        if (bChecked)
            pEdit->SetFocus();
        else
            pEdit->SetWindowText(_T(""));
    }
 }

BOOL CMyFileDialog::OnFileNameOK()
{
    // 컨트롤 값 저장
    m_bOptionChecked = (IsDlgButtonChecked(IDC_CHK_OPTION) == BST_CHECKED);
    GetDlgItemText(IDC_EDIT_DESC, m_strDesc);
    m_strDesc.Trim();
 
    // 유효성 검사: 체크했는데 설명이 비어 있으면 막음
    if (m_bOptionChecked && m_strDesc.IsEmpty())
    {
        AfxMessageBox(_T("설명을 입력해 주세요."), MB_OK | MB_ICONWARNING);
        CWnd* pEdit = GetDlgItem(IDC_EDIT_DESC);
        if (pEdit) pEdit->SetFocus();
        return TRUE; // 기본 클래스 호출 생략 -> 닫히지 않음
    }
 
    // 정상 처리
    CFileDialog::OnFileNameOK();
		return TRUE;
}
 
 