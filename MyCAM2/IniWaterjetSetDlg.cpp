// IniWaterjetSetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "IniWaterjetSetDlg.h"
#include "afxdialogex.h"

#include "..\Interface\VC\globalArr.h"

// CIniWaterjetSetDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CIniWaterjetSetDlg, CDialogEx)

CIniWaterjetSetDlg::CIniWaterjetSetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CIniWaterjetSetDlg::IDD, pParent)
{
	m_dHighPress = 0;
	m_dLowPress = 0;
	m_dMarking = 0;
	m_dHigtCancel = 0;
	m_dLowerCancel = 0;
	m_Mark_Tail = 0;
	m_Ultra_Head = 0;
	m_Ultra_Tail = 0;
	m_sMat_X = 0.;
	m_sMat_Y = 0.;
	m_sMagnet = 0.;
}

CIniWaterjetSetDlg::~CIniWaterjetSetDlg()
{
}

void CIniWaterjetSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_INI_ANGLE_WIREAPP, m_angCircleApp);
	DDX_Text(pDX, IDC_INI_LNG_CHAIN, m_lngChain);
	DDX_Text(pDX, IDC_INI_ACUTE_MAX, m_angAcuteMax);
	DDX_Text(pDX, IDC_INI_ACUTE_MIN, m_angAcuteMin);
	DDX_Text(pDX, IDC_INI_OBTUSE_MAX, m_angObtuseMax);
	DDX_Text(pDX, IDC_INI_OBTUSE_MIN, m_angObtuseMin);
	DDX_Text(pDX, IDC_INI_RAD_CORNER, m_radCornerRound);
	DDX_Text(pDX, IDC_INI_RATE_APP_PULL, m_rateAppHole);
	DDX_Text(pDX, IDC_INI_RATE_ACUTE, m_rateAcuteHole);
	DDX_Text(pDX, IDC_INI_RATE_OBTUSE, m_rateObtuseHole);
	DDX_Text(pDX, IDC_INI_LNG_ABS, m_dLngJoin);
	//  DDX_Control(pDX, IDC_INT_WIRE_ARROW, m_ctrArrow);
	DDX_Check(pDX, IDC_INT_WIRE_ARROW, m_bArrow);
	//	DDX_Check(pDX, IDC_INT_WIRE_DEFAULT_LOAD, m_bDefaultLoad);
	DDX_Check(pDX, IDC_CIRCLE_ONEBLOCK, m_bCircleOneBlock);
	DDX_Check(pDX, IDC_DRAW_OFFSET_CL, m_bDrawOffsetCl);

	DDX_Text(pDX, IDC_INI_HT_PDT, m_dHighPress);
	DDX_Text(pDX, IDC_INI_HT_TAPER, m_dLowPress);
	DDX_Text(pDX, IDC_INI_HT_MIN, m_dMarking);
	DDX_Text(pDX, IDC_ANG_JOIN_APP, m_dHigtCancel);
	DDX_Check(pDX, IDC_AUTO_CHG_ORG, m_bOrigin);
	DDX_Text(pDX, IDC_END_LOWER_PRESSURE, m_dLowerCancel);
	DDX_Text(pDX, IDC_INI_MARKING_TAIL, m_Mark_Tail);
	DDX_Text(pDX, IDC_INI_MIDDLE_HEAD, m_Ultra_Head);
	DDX_Text(pDX, IDC_INI_MIDDLE_TAIL, m_Ultra_Tail);
	DDX_Text(pDX, IDC_INI_MATRIL_X, m_sMat_X);
	DDX_Text(pDX, IDC_INI_MATRIL_Y, m_sMat_Y);
	DDX_Text(pDX, IDC_INI_MAGNET, m_sMagnet);
}


BEGIN_MESSAGE_MAP(CIniWaterjetSetDlg, CDialogEx)
END_MESSAGE_MAP()


// CIniWaterjetSetDlg 메시지 처리기입니다.

void CIniWaterjetSetDlg::UpDate(double * pdoubleArr ,TCHAR ** pArr ,BOOL bSave)
{
	if(bSave)
	{
		UpdateData(bSave);
		pdoubleArr[ANGLE_CIRCLE] = m_angCircleApp;
		pdoubleArr[LNG_APP_WIRE_CHAIN] = m_lngChain;
		pdoubleArr[ANG_ACUTE_MAX] = m_angAcuteMax;
		pdoubleArr[ANG_ACUTE_MIN] = m_angAcuteMin;
		pdoubleArr[ANG_OBTUSE_MAX] = m_angObtuseMax;
		pdoubleArr[ANG_OBTUSE_MIN] = m_angObtuseMin;
	  pdoubleArr[RAD_CORNER_ROUND] = m_radCornerRound; 
		pdoubleArr[LNG_APP_WIRE_JOIN] = m_dLngJoin;

		pdoubleArr[RATE_APP_WIRE_APP_HOLE] = m_rateAppHole;
		pdoubleArr[RATE_APP_WIRE_ACUTE_HOLE] = m_rateAcuteHole;
		pdoubleArr[RATE_APP_WIRE_OBTUSE_HOLE] = m_rateObtuseHole;

		pdoubleArr[LNG_MAT_X] = m_sMat_X;
		pdoubleArr[LNG_MAT_Y] = m_sMat_Y;
		pdoubleArr[LNG_MAGNET] = m_sMagnet;

		int sum = m_dHighPress;
		sum = sum << 16;
		sum |= m_dHigtCancel;
//		pdoubleArr[ANG_JOIN_APP] = m_dHigtCancel;
		pdoubleArr[LNG_HT_TAPER_Z5] = sum;

		sum = m_dLowPress;
		sum = sum << 16;
		sum |= m_dLowerCancel;
		pdoubleArr[LNG_HT_TAPER_Z1] = sum;

		sum = m_dMarking;
		sum = sum << 16;
		sum |= m_Mark_Tail;
		pdoubleArr[LNG_ANG_TP_MIN] = sum;
		
		sum = m_Ultra_Head;
		sum = sum << 16;
		sum |= m_Ultra_Tail;
		pdoubleArr[LNG_HT_TAPER_Z2] = sum;
		
		/*
		bBit;
		0   m_bArrow;
		1   m_bDefaultLoad; 
		2   m_bDrawTaper
*/
		UINT bBit;
		bBit = 0;
		bBit |= m_bArrow;
		bBit |= m_bDefaultLoad << G_DRAW_ARROW;
		bBit |= m_bOrigin << G_CHANGE_AUTO_ORIGIN;
		bBit |= m_bCircleOneBlock << G_CIRCLE_ONEBLOCK;
		bBit |= m_bDrawOffsetCl << G_DRAW_CL_OFFSET;
		pdoubleArr[CHECK_ARROW] = (double)bBit;
//		_tcscpy_s(pArr[NO_INW_FILENAME], m_szDefaultName.GetLength()+1,m_szDefaultName);

	}
	else
	{ // load
		UINT bBit;
		bBit = (UINT)pdoubleArr[CHECK_ARROW];
		m_bArrow = bBit & 1;
		m_bDefaultLoad =  bBit & 2;
		m_bDefaultLoad >>= G_DRAW_ARROW;
		m_bOrigin = bBit & 0x2000;
		m_bOrigin >>=G_CHANGE_AUTO_ORIGIN;
		m_bCircleOneBlock = bBit & 0x80000;
		m_bCircleOneBlock >>= G_CIRCLE_ONEBLOCK;
		m_bDrawOffsetCl = bBit & 0x200000;
		m_bDrawOffsetCl >>= G_DRAW_CL_OFFSET;


//		m_szDefaultName = pArr[NO_INW_FILENAME];

		m_angCircleApp = pdoubleArr[ANGLE_CIRCLE];
		m_lngChain = pdoubleArr[LNG_APP_WIRE_CHAIN];
		m_angAcuteMax = pdoubleArr[ANG_ACUTE_MAX];
		m_angAcuteMin = pdoubleArr[ANG_ACUTE_MIN];
		m_angObtuseMax = pdoubleArr[ANG_OBTUSE_MAX];
		m_angObtuseMin = pdoubleArr[ANG_OBTUSE_MIN];
		m_radCornerRound  = pdoubleArr[RAD_CORNER_ROUND];
		m_dLngJoin = pdoubleArr[LNG_APP_WIRE_JOIN];

		int sum = (int)pdoubleArr[LNG_HT_TAPER_Z5];
		m_dHighPress = sum & 0xffff0000;
		m_dHighPress = m_dHighPress >> 16;
		m_dHigtCancel = sum & 0xffff;

		sum = (int)pdoubleArr[LNG_HT_TAPER_Z1];
		m_dLowPress = sum & 0xffff0000;
		m_dLowPress = m_dLowPress >> 16;
		m_dLowerCancel = sum & 0xffff;

		sum = (int)pdoubleArr[LNG_ANG_TP_MIN];
		m_dMarking = sum & 0xffff0000;
		m_dMarking = m_dMarking >> 16;
		m_Mark_Tail = sum & 0xffff;

		sum = (int)pdoubleArr[LNG_HT_TAPER_Z2];
		m_Ultra_Head = sum & 0xffff0000;
		m_Ultra_Head = m_Ultra_Head >> 16;
		m_Ultra_Tail = sum & 0xffff;

		m_rateAppHole  = pdoubleArr[RATE_APP_WIRE_APP_HOLE];
		m_rateAcuteHole  = pdoubleArr[RATE_APP_WIRE_ACUTE_HOLE];
		m_rateObtuseHole  = pdoubleArr[RATE_APP_WIRE_OBTUSE_HOLE];

		m_sMat_X = pdoubleArr[LNG_MAT_X];
		m_sMat_Y = pdoubleArr[LNG_MAT_Y];
		m_sMagnet = pdoubleArr[LNG_MAGNET];
		UpdateData(bSave);
	}
}



BOOL CIniWaterjetSetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
