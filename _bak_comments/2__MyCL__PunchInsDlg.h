#pragma once

#include "resource.h"
#include "LangManager.h"
#include "../mydraw/Wiredata.h"

// CPunchIns ��ȭ �����Դϴ�.

class CPunchInsDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPunchInsDlg)

public:
	CPunchInsDlg(CWireData * pInfor,CWnd* pParent = NULL);   // ǥ�� �������Դϴ�.
	virtual ~CPunchInsDlg();

// ��ȭ ���� �������Դϴ�.
	enum { IDD = IDD_PUNCH_INS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV �����Դϴ�.

	DECLARE_MESSAGE_MAP()
public:
	BOOL m_bApply,m_b2ndCnd;
	BOOL m_bClickMouse;
	double m_dJoinLng;
	double m_dOffLng;
	CWireData * m_pInfor;
	int m_nSqcNo;
//	CButton m_bApp;
	double m_dPauselng;
	CString m_sUserSqr;
	int m_bRetract;
	double m_dlng_bridge,m_dlng_remain,m_dlng_remainNor;
	CString m_slngNormal;
	double m_lngNormal,m_RadHole;
	BOOL m_bLeave;
	BOOL m_bSameApp;
	BOOL m_bStartPoint;

	virtual BOOL OnInitDialog();
	afx_msg void OnRadSqcone();
	afx_msg void OnClickedRadSqcall();
	afx_msg void OnRadSqcone2();
	afx_msg void OnRadSqcUser();
	afx_msg void OnClickedApply();
	afx_msg void OnClickedApp2nd();
	CString m_sApp2nd,m_sApp3rd;
	CString m_App2Lng,m_App3Lng;
//	CButton m_btApp2nd;
	afx_msg void OnBnClickedOk();
	afx_msg void OnClickedClick();
	afx_msg void OnDestroy();
};
