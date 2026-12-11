#pragma once

#include "resource.h"
#include "InvGearBuilder.h"
// CGearDlg 대화 상자입니다.
//  http://tro.kr/11 계산참조
class CPolyLine;
class CDPoint;
#define Center_X 0
#define Center_Y 0
class EMTIO_EXPORT CGearDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CGearDlg)

public:
	CGearDlg(CPolyLine & pLine,int col,int lay,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CGearDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_GEARDLG };
	InvGearSpec m_spec;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	//{{AFX_DATA(CGearDlg)

//	protected:
public:
	CPolyLine & m_pLine;
	int m_col,m_lay;
	double	m_dSm;   //걸치기 이두께
	int	m_dZm;       // 걸치기 잇수
	double	m_dAdd;   // 어덴덤
	double	m_dck;    // 크리어런스
	double	m_dDen;   //  디덴덤
	int		m_iExtGear;  // 기어종류
	double	m_dModi;   //  전위계수
	double	m_dModule;  // 모듈
	double	m_dOverPinDia;  // 오버핀 지름
	double	m_dOverPinDist;  // 오버핀 거리
	double	m_dPCD;      // 피치원 지름
	double	m_dAngle;    // 압력각
	double	m_dFr;       // 이뿌리 코너 반지름
	int		m_nToothNo;    // 잇수
	int		m_nIncStep;
	int		m_iFactorType;
	double	m_dg;  // 기초원 지름
		//}}AFX_DATA


	double m_dHelix_d;   // 비틀림  각 Degree
	double m_dHelix_g;   // 기초원통상의 나선각
	double m_dHelix;    // 비틀림  각 Radian
	double m_dalpha;  // 압력각 Radian
	double m_dAlpha_s;   // 정면 압력각 
	double m_dModi_Factor;  // 기어공차 고려한 전위계수
	double m_drk;  // 이끝원 반지름
	double m_drr;   // 이뿌리원 반지름
	double m_dChi;    // 이끝 틈새각 
	double m_dthetag;  //  이끝 틈새각 (내기어)
	double m_dsigma;   //  이끝 폭각의 반
	double m_dtooth_half;  //이가 이루는 각의 반
	double m_dS_thetag;  //기초원상의 원호 이두께의 반
	double m_rg;   // 기초원 반지름
	double m_Ze;         // 상당 평기어 잇수

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnKillfocusToothNo();
	afx_msg void OnGearBase();
	afx_msg void OnGearOver();
	afx_msg void OnGearDir();
	afx_msg void OnGearCalcu();

	double inv(double x);  // Involute Function
	double invr(double x);  // Polar Involute Function
	void OnFirstCalculator();
	void root_cir();
	void Input_Modi_Factor();
	void Over_pin();
	void Base_Tangent();
	void tooth_angle();   // 기어이가 이루는 각 계산 , 이끝 각, 이뿌리 틈새각, 치형 각

	void AddMirror();
	void AddRotate();
	BOOL external_gear_pf();
	void internal_gear_pf();
	CDPoint involute_line(double inv_end_radius, double tip_radius, double base_circle_radius,
					   double half_tooth_tip_angle,int inc_step, double startx, double starty);
	CDPoint involute_line_internal(double inv_end_radius, double tip_radius, double base_circle_radius,
					  double base_half_tooth_tip_angle, int inc_step, double startx, double starty);

	virtual void OnOK();
};
