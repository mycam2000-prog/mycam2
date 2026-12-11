#pragma once


// CArrangDlg 대화 상자입니다.
#include "resource.h"
#include "watergrid.h"
//#include "../mydraw/drawlinkarray.h"
class CDrawLinkArray;
class CArrangDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CArrangDlg)

public:
	CArrangDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	CArrangDlg(CDrawLinkArray * pLink,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CArrangDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ARRANG_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	afx_msg LRESULT OnCell_ID(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCell_ID_ARR(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
public:
	int m_selGrp,m_selArg;
	CDrawLinkArray * m_pLink;
	CClLinkList * m_pLinkGroup;
	CDrawLinkProperty * m_pLinkArrange;
	CWaterGrid m_grid;
	CWaterArrangeGrid m_gridArrange;
	CStatic m_Picture,m_PictureProduct;
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	void SetDrawLinkArray(CDrawLinkArray * pArr);
	void DrawImage(CClLinkList * pList);
	void DrawImageProperty(CDrawLinkProperty * pList);
	CString IncreaseFileName(CString strFile);
	CString m_name;
	double m_x,m_y;
	double m_dmargin;
	afx_msg void OnBnClickedAddArrange();
};
