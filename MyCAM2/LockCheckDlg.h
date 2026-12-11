#pragma once


// CLockCheck 대화 상자입니다.

class CLockCheckDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLockCheckDlg)

public:
	CLockCheckDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLockCheckDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LOCK_CHECK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CString m_sPassword;
	BOOL m_bok;
	virtual void OnOK();
	virtual BOOL OnInitDialog();
};
