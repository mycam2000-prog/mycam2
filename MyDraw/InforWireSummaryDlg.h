#pragma once

#include "resource.h"
#include "draw.h"
#include "InforsumGrid.h"
// CInforWireSummaryDlg 대화 상자입니다.

////////////////////////////////////////////////////
// 
///////////////////////////////////////////////////
class CDrawLinkArray;
class CClLinkList;
class DRAW_EXPORT CInforWireSummaryDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CInforWireSummaryDlg)

public:
	CInforWireSummaryDlg(CDrawLinkArray * pArr,int no,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CInforWireSummaryDlg();

// 대화 상자 데이터입니다.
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
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	void SetGrid();
	void ShowGrid_Indi();
	void ShowGrid_Group();

	afx_msg void OnBnClickedOk();
	afx_msg void OnLoadData(UINT nID);
};

