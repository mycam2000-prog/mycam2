#pragma once


// CStAccount 대화 상자입니다.

#include "resource.h"
#include "GridCompany.h"
#include "drawlinkarray.h"

class CDrawLinkArray;

class CStAccount : public CDialogEx
{
	DECLARE_DYNAMIC(CStAccount)

public:
	CStAccount(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CStAccount();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_STACCOUNT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CGridStAccount m_grid;
	CCompanyList * m_pList;
	HWND m_hwndCompany;
	CGridCtrl m_grid_unit;
protected:
	CComboBox m_NameList;
	CComboBox m_szItemList;
	CString m_noTax;
	double m_hg;
	CDrawLinkArray * m_pElement;
	double m_dlngShort;
	COleDateTime m_Date;
	CDateTimeCtrl m_CtDate;
	int m_nMaxRow,m_nID_Cpy,m_nItem;

public:
	CString ChangeNumber2Money(CString & str);
	void SetLoadData(HEADER_UNIT & data,bool bunit);
	void DrawLength(HEADER_UNIT arrlng);
	void Apply();
	BOOL DrawUnitList(COMPANYHEADER * pCpy);
	BOOL DrawUnitBase();
	void SetBaseInfo(COMPANYHEADER  * data);
	void SetList(CCompanyList * pList,CDrawLinkArray * pEle);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeCpyList();
	afx_msg void OnAddCompany(WPARAM wParam, LPARAM lParam);
	afx_msg void OnRepelaceItem(WPARAM wParam, LPARAM lParam);
	afx_msg void OnClickedLoadCl();
	afx_msg void OnClickedRecalcu();
	afx_msg void OnClickedSenddata();
	afx_msg void OnDatetimechangeDatetimepicker1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnClickedGridPrint();
	afx_msg void OnSelchangeCutItemlist();
	afx_msg void OnClickedExcelSend();
};
