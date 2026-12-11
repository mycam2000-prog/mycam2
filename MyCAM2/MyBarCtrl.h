#pragma once
#include "LogEdit.h"
#include "InputEdit.h"
// CMyBarCtrl 대화 상자입니다.

class CMyBarCtrl : public CDialogEx
{
	DECLARE_DYNAMIC(CMyBarCtrl)

public:
	CMyBarCtrl(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMyBarCtrl();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MY_BAR };

private:
	CWnd* m_pParent;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

protected:
	CString m_strMsg;
	CInputEdit m_input;
	CLogEdit m_log;
	CString m_stInput;
	CStatic m_Prompt;

public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMessageCommand(WPARAM wParam, LPARAM lParam);
};
