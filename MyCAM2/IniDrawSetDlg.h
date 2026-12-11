#pragma once

#include "../Interface/VC/globalarr.h"
// CIniDrawSetDlg 대화 상자입니다.

class CIniDrawSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CIniDrawSetDlg)

public:
	CIniDrawSetDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CIniDrawSetDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_INI_DRAW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
protected:
	afx_msg void OnSetColorNumber(UINT nID);
	afx_msg void OnSetSnapNumber(UINT nID);
	afx_msg void OnBnClickedSelFont();
	DECLARE_MESSAGE_MAP()
	void SetSnapNumber();
public:
	double m_dCircle_tol;
	double m_fPoint_size;
	double m_fSpline_Step;
	double m_dHt_Text;
	double m_dHt_Prt;
	BOOL m_bRbtn;
	BOOL m_bShowMsg;
	UINT m_nPixelSel;
	double m_bLngMinEnt;
	BOOL m_bRectPolygon;
	double m_dHt_Dim,m_DimAsize,m_DimGap;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	BOOL m_bItemMask;
	int m_color[NO_INI_DRAW_COLORS];
	UINT m_nSnap;
public:
	void UpDate(double * pdoubleArr ,BOOL bSave = FALSE);
	double m_dSaveTime;
};
