#pragma once

#include "../interface/vc/mydrawdef.h"
#include "resource.h"
// CWaterJetArray 대화 상자입니다.

class CWaterJetArray : public CDialogEx
{
	DECLARE_DYNAMIC(CWaterJetArray)

public:
	CWaterJetArray(CPtrList * pList,CPtrList * pListDraw,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWaterJetArray();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WATER_ARRAY };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	double m_Size_x,m_Size_y,m_Addmargin_x,m_Addmargin_y;
	double m_margin_right,m_margin_upper,m_margin_left,m_margin_bottom,m_width,m_height,m_Block_x,m_Block_y;
	int m_noArr_x,m_noArr_y;
	CPtrList * m_pList,* m_pListDraw;
	REALRECT m_rect;
	CBrush m_brush;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnClickedRecal();
	void CalCount();
	void CalRect();
	void CalMargin();
	afx_msg void OnClickedCalMargin();
};
