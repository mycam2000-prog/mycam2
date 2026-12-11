#pragma once

#include "resource.h"
#include "../interface/customradio/CRadioGroup.h"
#include "../interface/customradio/CCustomIconButton.h"

// CKMDGeneralDlg 대화 상자입니다.

class CKMDGeneralDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CKMDGeneralDlg)

public:
	CKMDGeneralDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CKMDGeneralDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_KMD_SUB_0 };
	CRadioGroup m_Group_0;
	int m_type;
	CCustomIconButton m_Radio_1;
	CCustomIconButton m_Radio_2;
	CCustomIconButton m_Radio_3;
	CCustomIconButton m_Radio_4;
	CCustomIconButton m_Radio_5;
	double m_t3_0,m_t3_1,m_t3_2,m_t3_3,m_t3_4
		,m_t3_5,m_t3_6,m_t3_7,m_t3_8,m_t3_9,m_t3_10,m_t3_11,m_t3_12;//,m_t3_13,m_t3_14;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	void Update(BOOL bSave = TRUE);
	afx_msg void OnGroup_2();
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
