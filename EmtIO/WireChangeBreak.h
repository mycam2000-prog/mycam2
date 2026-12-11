#pragma once
#include "Resource.h"


// CWireChangeBreak 대화 상자입니다.

class CWireChangeBreak : public CDialogEx
{
	DECLARE_DYNAMIC(CWireChangeBreak)

public:
	CWireChangeBreak(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWireChangeBreak();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WIRE_CHANGE_BREAK };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	BOOL m_nType;
	BOOL m_bAll;
};
