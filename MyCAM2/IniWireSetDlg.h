#pragma once


// CIniWireSetDlg 대화 상자입니다.
class CWireSetInfor;
class CIniWireSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CIniWireSetDlg)

public:
	CIniWireSetDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CIniWireSetDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_INITSET_WIRE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
public:
	void UpDate(double * pdoubleArr ,TCHAR ** pArr ,BOOL bSave = FALSE);

public:
	CWireSetInfor * m_pWireInfor;
	double m_angCircleApp;
	double m_lngChain;
	double m_lngAppPull;
	double m_angAcuteMax;
	double m_angAcuteMin;
	double m_angObtuseMax;
	double m_angObtuseMin;
	double m_radCornerRound;
	double m_rateAppHole;
	double m_rateAcuteHole;
	double m_rateObtuseHole;
	BOOL m_bArrow;
	BOOL m_bDefaultLoad;
	CString m_szDefaultName;
	double m_dLngJoin;
	BOOL m_bDrawTaper;
	double m_dHtPdt,m_dNumHt;
	double m_dHtTaper;
	BOOL m_bAutoChgMach;
	BOOL m_bAutoChgThread;
	double m_dTaperMin;
	BOOL m_bOrigin;
	BOOL m_bShowInfor;
	BOOL m_bLandGlobal;
	double m_dAng_JoinApp;
	BOOL m_bUseAngleVal;
	double m_angUnderCut;

	afx_msg void OnEnChangeIniObtuseMax2();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
	BOOL m_bCylinder4Axis;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	BOOL m_bCircleOneBlock,m_bDrawOffsetCl,m_bOpenComAuto;
	void SaveWireInfor(CString filename,int *pIndi);
	int GetMachineID(double dno);
	CString GetFolderPath(CString path);
//	afx_msg void OnClickedLoadWireOld();
	double m_dRadCornerLng;
	BOOL m_bIsDrawTxt;
	BOOL m_bMoveOriginOnly;
};
