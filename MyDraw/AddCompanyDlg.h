#pragma once

#include "resource.h"
#include "CompanyList.h"


// CAddCompanyDlg 대화 상자입니다.
class CAddCompanyDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAddCompanyDlg)

public:
	CAddCompanyDlg(HWND hwnd,COMPANYHEADER  * data = NULL,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAddCompanyDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ADD_COMPANY };

protected:
	CCompanyList * m_pList;
	bool m_bcmp;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	HWND m_hwdCount;
	COMPANYHEADER *  m_pCpy;
public:
	void SetData(CCompanyList * plist,bool bcmp=true){m_pList = plist;m_bcmp = bcmp;}
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnClose();
	double m_unit[NO_MAX_RATE];

	CString m_szAddress;
	CString m_szBusiStatus;
	CString m_szEmail;
	CString m_szEvent;
	CString m_szNameCpy;
	CString m_szMobile;
	CString m_szMobile2;
	CString m_szNameReg;
	CString m_szNamePst;
	CString m_szTel;
	unsigned int m_noTax;
	double m_dHole;
	double m_dHoleDia;
	double m_dSuper;
	double m_dTaper;
	double m_dSet;
	double m_dEtc;
	double m_dThread;
	unsigned int m_noTax_2;
	unsigned int m_noTax_5;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
