#pragma once

#include "Loglistbox.h"
#include "InputEdit.h"

// CMessageBoxDlg 대화 상자입니다.

class CMessageBoxDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CMessageBoxDlg)

public:
	CMessageBoxDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMessageBoxDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MESSAGEBOX };

public:
	CInputEdit m_input;
	CString m_strMsg;
	CString m_stInput;
	CStatic m_Prompt;
	CLogListBox m_message;

//	CLogEdit m_log;
//	CListBox m_message;

	HWND m_hPromptWnd,m_hlogWnd,m_hinputWnd;

public:
	void SetPrompt(LPCTSTR lpszPrompt,LPCTSTR lpszDefault = NULL);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	virtual void PostNcDestroy();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);

//	afx_msg void OnMessageInputCommand(WPARAM wParam, LPARAM lParam);
//	afx_msg void OnMessagePromptCommand(WPARAM wParam, LPARAM lParam);
//	afx_msg void OnMessageLogCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMessageInfo(WPARAM wParam, LPARAM lParam);

	virtual BOOL OnInitDialog();
};
