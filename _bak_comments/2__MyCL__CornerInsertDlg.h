#pragma once

#define DIG_ROUND  1
#define DIG_RECT  2
#define DIG_RECT45  3
#define DIG_TRY  4
#define DIG_TEXT  5
#define DIG_FILLET 6
#define DIG_OFFSET 7
#define DIG_PERPENDI 8
#define DIG_STRIP 9

#define NO_MAX_ARR 10
#include "resource.h"
#include "LangManager.h"
// CCornerInsertDlg ��ȭ �����Դϴ�.
#include "../interface/customradio/CRadioGroup.h"
#include "../interface/customradio/CCustomIconButton.h"

class CCornerInsertDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCornerInsertDlg)

public:
	CCornerInsertDlg(int no,CWnd* pParent = NULL);   // ǥ�� �������Դϴ�.
	CToolTipCtrl m_Tooltips;
	virtual ~CCornerInsertDlg();

// ��ȭ ���� �������Դϴ�.
	enum { IDD = IDD_CORNER_CTRL };

	CRadioGroup m_Group;
	CCustomIconButton m_Radio1;
	CCustomIconButton m_Radio2;
	CCustomIconButton m_Radio3;
	CCustomIconButton m_Radio4;
	CCustomIconButton m_Radio5;
	CCustomIconButton m_Radio6;
	CCustomIconButton m_Radio7;
	CCustomIconButton m_Radio8;
	CCustomIconButton m_Radio9;
	short int m_noType;
	BOOL m_bSplit;
	int m_no;
	CString m_strArr[NO_MAX_ARR];
protected:
	HICON m_hIcon;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV �����Դϴ�.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnGroup();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedAllOff();
	afx_msg void OnDestroy();
};
