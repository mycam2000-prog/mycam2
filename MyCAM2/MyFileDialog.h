#pragma once


// CMyFileDialog

class CMyFileDialog : public CFileDialog
{
    DECLARE_DYNAMIC(CMyFileDialog)
 
public:
    // bOpenFileDialog : TRUE = 열기, FALSE = 저장
    // bVistaStyle = FALSE 필수 (TRUE면 커스텀 템플릿 무시됨)
    CMyFileDialog(
        BOOL    bOpenFileDialog,
        LPCTSTR lpszDefExt    = NULL,
        LPCTSTR lpszFileName  = NULL,
        DWORD   dwFlags       = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        LPCTSTR lpszFilter    = NULL,
        CWnd*   pParentWnd    = NULL,
        DWORD   nSize         = 0,
        BOOL    bVistaStyle   = FALSE   // FALSE = 커스텀 템플릿 활성화
    );
 
    virtual ~CMyFileDialog();
 
    // ── 결과값 (DoModal() == IDOK 후 참조) ──────────────────────────
    BOOL    m_bOptionChecked;   // 체크박스 상태
    CString m_strDesc;          // 에디트 입력값
 
protected:
    virtual BOOL OnInitDialog();
    virtual BOOL OnFileNameOK();
 
    afx_msg void OnCheckOption();
 
    DECLARE_MESSAGE_MAP()
};
 