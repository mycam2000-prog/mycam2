#pragma once
#include "resource.h"

#include "../GridCtrl_src/GridCtrl.h"
#include "CompanyList.h"

// CSalesDlg 대화 상자입니다.

class CSalesDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSalesDlg)

public:
	CSalesDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSalesDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SALES };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	DECLARE_MESSAGE_MAP()

public:
protected:
	int m_nMaxCol,m_nCpy;
	CCompanyList * m_pList;
	CGridCtrl m_grid;

public:
	void SetList(CCompanyList * pList){m_pList = pList;}
	void ReCalcu();
	void DrawColumn();
	void DrawRow();
	CString ChangeNumber2Money(CString & str);

	virtual BOOL OnInitDialog();

	afx_msg void OnPaint();
};
