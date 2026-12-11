#pragma once
#include "resource.h"
#include "LangManager.h"
#include "../mydraw/wiredata.h"

// CEjectPinDlg ��ȭ �����Դϴ�.
class CWireSetInfor;
class DRAW_EXPORT CEjectPinDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CEjectPinDlg)

public:
	CEjectPinDlg(CWireData * pInfor,CWireSetInfor * pInforOrg,CWnd* pParent = NULL);   // ǥ�� �������Դϴ�.
	virtual ~CEjectPinDlg();

// ��ȭ ���� �������Դϴ�.
	enum { IDD = IDD_EJECTPINDLG};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV �����Դϴ�.
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	CWireData * m_pInfo;
	CWireSetInfor * m_pInfoOrg;

	afx_msg void OnBnClickedOk();
	afx_msg void OnClickedEjt1(UINT ID);
	double m_dButtom;
	double m_dLeft;
	double m_dDist_st;
	double m_dAngle;
	double m_dAngle_ht;
	int m_nMode;
	double m_dDist_land;
	double m_dApp;
	BOOL m_bApply;
	BOOL m_bMouse;
	double m_dLandCle;
	afx_msg void OnDestroy();
};
