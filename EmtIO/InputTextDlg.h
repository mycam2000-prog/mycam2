#pragma once

#include "resource.h"

#include "../mydraw/mymtext.h"

// CInputTextDlg 대화 상자입니다.

class CInputTextDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CInputTextDlg)

public:
	CInputTextDlg(CMyText * ptext,double ht,double ang,CPoint pt,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CInputTextDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TEXT_INPUT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	HWND m_hWnd;
	CWnd * m_pView;
	CString m_szText;
	CPoint m_ptPos;
	CEdit m_ctrText;
	double m_ang,m_ht;
	CMyText * m_pText;

	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnChangeTextInput();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedOk();
	int m_Align;
};
