#pragma once

#include "resource.h"
#include "LangManager.h"
#include "InforsumGrid.h"

////////////////////////////////////////////////////
// 
///////////////////////////////////////////////////
class CDrawLinkArray;
class CClLinkList;
class CInforWireSummaryDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CInforWireSummaryDlg)

public:
	CInforWireSummaryDlg(CDrawLinkArray * pArr,int no,CWnd* pParent = NULL);   // standard constructor.
	virtual ~CInforWireSummaryDlg();

	enum { IDD = IDD_INFORWIRESUMMARY };

protected:
	CInforsumGrid m_grid;
	CDrawLinkArray * m_pArray;
	CClLinkList * m_pList;
public:
	CStringArray m_arrStr;
	CPtrList m_listCnd;
	int m_nLayer,m_nCnt;
	double m_ht;
	CString  m_sOff,m_sEle;
	int m_nType;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	void SetGrid();
	void ShowGrid_Indi();
	void ShowGrid_Group();

	afx_msg void OnBnClickedOk();
	afx_msg void OnLoadData(UINT nID);
};

