#pragma once

#include "..\mydraw\cl_ele.h"
#include "resource.h"
#define NO_SEL_MAX_1 10
// CInsertCommand 대화 상자입니다.

class CInsertCommand : public CDialogEx
{
	DECLARE_DYNAMIC(CInsertCommand)

public:
	CInsertCommand(CCl_Ele ** pEle,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CInsertCommand();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_INSCOMMAND };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
protected:
	CString m_sz[NO_SEL_MAX_1];
public:
	int m_nCombo;
	CCl_Ele ** m_pEle;
	CComboBox m_ListMach;
	CString m_szArr[MAX_MACHINE_NO][NO_SEL_MAX_1];


	virtual BOOL OnInitDialog();
	CString  FilterMachineName(int no,CString str);
	afx_msg void OnSelchangeComboMach();
	BOOL m_bWriteAll;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual void OnOK();
	BOOL m_nCol;
};
