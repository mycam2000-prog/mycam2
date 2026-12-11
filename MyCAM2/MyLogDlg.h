#pragma once
#include "Loglistbox.h"
#include "InputEdit.h"
// CMyBarCtrl 대화 상자입니다.

class CMyLogDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CMyLogDlg)

public:
	CMyLogDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMyLogDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MY_LOG };

private:
	CWnd* m_pParent;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

public:
	void SetPrompt(LPCTSTR lpszPrompt,LPCTSTR lpszDefault = NULL);
	void SetPrompt(int no);
	void SetPromptDefault(int no,CString str);
	void PrintErrorMessage(int no);
public:
	CInputEdit m_input;
protected:
	CString m_strMsg;
	CString m_stInput;
	CStatic m_Prompt;
	CLogListBox m_message;

//	CLogEdit m_log;
//	CListBox m_message;

	HWND m_hPromptWnd,m_hlogWnd,m_hinputWnd;
	HWND m_hMessageBoxDlg;
public:
	void SetMessageBoxDlg(HWND hwnd);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMessageCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMessageInputCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMessagePromptCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMessageLogCommand(WPARAM wParam, LPARAM lParam);
	afx_msg void OnMessageInfo(WPARAM wParam, LPARAM lParam);
	virtual BOOL OnInitDialog();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
};
