#pragma once


// CDataBaseDlg 대화 상자입니다.
#include "staccount.h"
#include "company.h"
#include "salesdlg.h"
#include "afxcmn.h"
#include "../mydraw/drawlinkarray.h"

class CDrawLinkArray;
class DRAW_EXPORT CDataBaseDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDataBaseDlg)

public:
	CDataBaseDlg(CDrawLinkArray * pEle = NULL ,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDataBaseDlg();

	virtual void OnFinalRelease();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DATABASE };
	CTabCtrl m_Tab;
	CCompany m_CompanyDlg;
	CStAccount m_StAccountDlg;
	CSalesDlg m_SalesDlg;
	CWnd * m_pwndShow;
	CDrawLinkArray * m_pElement;
protected:
	CCompanyList * m_pList;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeTabBase(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedOk();
	afx_msg void OnClickedDbSave();
};
