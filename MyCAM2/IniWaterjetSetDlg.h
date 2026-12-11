#pragma once


// CIniWaterjetSetDlg 대화 상자입니다.

class CWireSetInfor;
class CIniWaterjetSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CIniWaterjetSetDlg)

public:
	CIniWaterjetSetDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CIniWaterjetSetDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_INISET_WATERJET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	int m_dHighPress,m_dLowPress,m_dMarking;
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
	double m_dLngJoin;
	BOOL m_bArrow,m_bCircleOneBlock,m_bOrigin,m_bDrawOffsetCl;
	BOOL m_bDefaultLoad;
	int m_dLowerCancel,m_dHigtCancel;

public:
	void UpDate(double * pdoubleArr ,TCHAR ** pArr ,BOOL bSave = FALSE);

	virtual BOOL OnInitDialog();
	int m_Mark_Tail;
	int m_Ultra_Head;
	int m_Ultra_Tail;
	double m_sMat_X;
	double m_sMat_Y;
	double m_sMagnet;
};
