#pragma once


// CRapid2LineDlg 대화 상자입니다.
#include "cl_ele.h"
#include "resource.h"
class DRAW_EXPORT CRapid2LineDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CRapid2LineDlg)

public:
	CRapid2LineDlg(CCl_Ele * pEle,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CRapid2LineDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_RAPDI2LINE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CString m_sz1stCode;
	CString m_szCode2nd;
	CString m_szEle,m_szFeed;
	CComboBox m_Com_Mach;
	CCl_Ele * m_pEle;
	int m_noCom;
	bool m_bFirst;
	BOOL m_bSelStart;


	afx_msg void OnSelchangeR2lMach();
	CString  FilterMachineName(int no,CString str);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
};
