#pragma once
#include "resource.h"
#include "../interface/customradio/CRadioGroup.h"
#include "../interface/customradio/CCustomIconButton.h"


// CKMDSpecial_2 대화 상자입니다.

class CKMDSpecial_2 : public CDialogEx
{
	DECLARE_DYNAMIC(CKMDSpecial_2)

public:
	CKMDSpecial_2(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CKMDSpecial_2();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_KMD_SUB_SPC1 };
	CRadioGroup m_Group_2;
	int m_type;
	CCustomIconButton m_Radio_1;
	CCustomIconButton m_Radio_2;
	CCustomIconButton m_Radio_3;
	CCustomIconButton m_Radio_4;
	CCustomIconButton m_Radio_5;
	CCustomIconButton m_Radio_6;
	CCustomIconButton m_Radio_7;

	double m_t3_0,m_t3_1,m_t3_2;
	double m_t3_10,m_t3_11,m_t3_12,m_t3_13,m_t3_14;
	double m_t3_20,m_t3_21,m_t3_22,m_t3_23,m_t3_24;
	double m_t3_30,m_t3_31,m_t3_32;
	double m_t3_40,m_t3_41,m_t3_42,m_t3_43,m_t3_44;
	double m_t3_50,m_t3_51,m_t3_52,m_t3_53,m_t3_54;
	double m_t3_70,m_t3_71,m_t3_72,m_t3_73,m_t3_74,m_t3_75,m_t3_76,m_t3_77,m_t3_78;
	CString m_str;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	void Update(BOOL bSave = TRUE);
	afx_msg void OnGroup_2();

};
