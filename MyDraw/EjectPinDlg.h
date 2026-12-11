#pragma once
#include "resource.h"
#include "wiredata.h"

// CEjectPinDlg 대화 상자입니다.
class CWireSetInfor;
class DRAW_EXPORT CEjectPinDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CEjectPinDlg)

public:
	CEjectPinDlg(CWireData * pInfor=NULL,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CEjectPinDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_EJECTPINDLG};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	CWireData * m_pInfo;

	afx_msg void OnBnClickedOk();
	afx_msg void OnClickedEjt1(UINT ID);
	double m_dButtom;
	double m_dLeft;
	double m_dRight;
	double m_dDist_st;
	double m_dAngle;
	double m_dAngle_ht;
	int m_nMode;
	double m_dDist_land;
	BOOL m_bAppRvs;
	double m_dApp;
	afx_msg void OnKillfocusEjectApp();
	afx_msg void OnKillfocusEjectLeft();
};
