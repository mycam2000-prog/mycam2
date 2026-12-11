#pragma once

#include "resource.h"
// CJoaBase 대화 상자입니다.
#include "createdraw.h"
#include "joamemberdlg.h"
#include "joagamedlg.h"
#include "JoaList.h"

class CJoaList;
class CJoaBase : public CDialogEx
{
	DECLARE_DYNAMIC(CJoaBase)

public:
	CJoaBase(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CJoaBase();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_JOABASE };
	CWnd * m_pwndShow;

protected:
	CJoaList m_List;
	CJoaMemberDlg m_Dlg_Member;
	CJoaGameDlg m_Dlg_GameBase;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CTabCtrl m_Tab;
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabJoa(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
};
