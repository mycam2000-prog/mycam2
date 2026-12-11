#if !defined(AFX_WIRESETINFOR_H__61ED3625_F0C6_11D3_909E_00C026DD1A86__INCLUDED_)
#define AFX_WIRESETINFOR_H__61ED3625_F0C6_11D3_909E_00C026DD1A86__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WireSetInfor.h : header file
#include "stdafx.h"

#define SETTING_PAGE_DATA_MAX_ARRAY	 30
#define NO_CUT_GRID                  10
#define MAX_SUB_MATRIAL_NO 					 5
#define MAX_SUB_THICKE_NO  					 10
#define MAX_DOUBLE_ARR    					 20
#define SIZE_DOUBLE_CHAR    				 32
#define SIZE_CUTNAME_CHAR    				 256
#define MAX_ROW_GRID 10
#define MAX_ROW_GRID_2 20
#define MAX_COLUMN_GRID 11
//
///////////////////////////////
//  max 4bit
#define CIRCLE_CUT 0
#define CLOSE_CUT 1
#define OPEN_CUT 2
#define OPEN_CUT_NONE_START 3
#define OPEN_CUT_WATERJET 4
#define DRILL_CUT 5
#define CORNER_CUT 6
/////////////////////////////////
#define SHEARING_PIERCING 0
#define SHEARING_BLANKING 1
#define SHEARING_MARKING 2

#define CURRENT_VERSION 60


#define OFFSET_ON 0
#define OFFSET_LEFT 1
#define OFFSET_RIGHT 2

#define MAX_LINE_NO 20

//추가 진입 조건
#define NO_APP_1ST 0
#define NO_APP_2ND 1
#define NO_APP_CUTOFF 2
//테이퍼
#define NO_TAPER 0
#define RIGHT_TAPER_CONE 1
#define RIGHT_TAPER_CYLINDER 2
#define TAPER_NORMAL 3
#define TAPER_REVERSE 4
#define EJECT_TAPER 5

//한방향
#define PATH_ONE_WAY 0
#define PATH_ZIGZAG 1
#define PATH_PUNCH 2
#define PATH_AUTO_ONE 3
#define PATH_AUTO_ZIGZAG 4
#define PATH_PUNCH_JOIN 5
//진행방향
#define PATH_MODE_FOREWAD 0
#define PATH_MODE_REVERSE 1
#define PATH_MODE_CORELESS 2
#define PATH_MODE_CUTOFF 3
#define PATH_MODE_AUTO 4
#define PATH_MODE_BREAK 5

#define CORNER_CTR_TXT 1
#define CORNER_CTR_CIR 2
#define CORNER_CTR_INSERT 3
#define CORNER_CTR_OUT_RCT 3
#define CORNER_CTR_REC 4
#define CORNER_CTR_REC_45 5
#define CORNER_CTR_IN_PERPENDICULAR 6
#define CORNER_CTR_OUT_PERPENDICULAR 4

#define TURN_LEFT 0
#define TURN_RIGHT 1
#define NO_PERIOD 3

#define SQC_SHIFT 10
#define SQC_COMPLETE 0
#define SQC_ONEAFTERFINISH 1
#define SQC_ONEONLY 2
#define SQC_BRIDGE_COMPLETE 3
#define SQC_BRIDGE_ADD_ALL 10 // 브릿지 본가공 다음으로 이동
#define SQC_BRIDGE_ADD_ONEAFTERFINISH 11 //펀치 리드 추가 일차후 모두 가공
#define SQC_BRIDGE_ADD_ONEONLY 12  //펀치 리드 추가 일차씩 가공
#define SQC_BRIDGE_ADD_ONE_COMPLETE 13  //일차후 모두 가공
#define SQC_BRIDGE_USER_DEF 20

#define APPROACH_TYPE_NOMAL 0  
#define APPROACH_TYPE_ROUND 1  
#define APPROACH_TYPE_HALF 2  
#define APPROACH_TYPE_FULL 3  
#define APPROACH_TYPE_FILLET 4  
#define APPROACH_TYPE_PROTRUSION 5  

#define RETRACT_TYPE_NOMAL 0  
#define RETRACT_TYPE_ROUND 1  
#define RETRACT_TYPE_HALF 2  
#define RETRACT_TYPE_FULL 3  
#define RETRACT_TYPE_FILLET 4  
#define RETRACT_TYPE_PROTRUSION 5  

/////////////////////////////////////////////////////////////////////////////
#define GRID_PAGE_DARRAY_1           10
#define GRID_PAGE_DARRAY_2					 10
#define SETTING_PAGE_STRING					 10
#define NO_APP_CODE        3
#define NO_RETRACT_CODE        8
#define NORMAL_CUT 0
#define EDGE_CUT 1
#define NO_DIA_COM_TEMP 9


#define AXIS_2 2
#define AXIS_4 4
#define DIACOM_CANCEL_VALUE  99999

#define THREAD_MANUAL 0
#define THREAD_AUTO 1
#define THREAD_MANUAL_AUTO 2


// 0 - 1 공용 address
#define NO_COL_POS_INDI 0
#define COL_POS_INDI					0
#define COL_POS_COLOR					1

#define COL_PUNCH_CORELESS_TOTAL     1
#define COL_PUNCH_CORELESS_STEP      2
#define COL_PUNCH_CORELESS_CLEARANCE 3
#define COL_LNG_STOP_PAUSE 4
#define COL_LNG_HEIGHT_LAND 5

#define COL_PUNCH_OFF_DIST           1  
#define COL_PUNCH_JOIN_DIST          2  
#define COL_EJECT_ANGLE          0  

//CutMode 0정방향1 역방향

//m_pGridfloat array
#define WIRE_LOAD_MACH       -1  // 
#define WIRE_ARR_OFFADD				0
#define WIRE_ARR_OFFVAL				1
#define WIRE_ARR_OFFSET				2
#define WIRE_ARR_ANGLE				3
#define WIRE_ARR_TAPER				4
#define WIRE_ARR_FEED					5
#define WIRE_ARR_ELEC					6
#define WIRE_ARR_HEIGHT				7
#define WIRE_ARR_CUTMODE			8
#define WIRE_ARR_APPTYPE			9

#define POS_CODE_BEFOR_RCT 13
#define NO_LNG_BRIDGE     14
#define ROW_POS_EJECT_SECOND			15
#define WIRE_ARR_THREAD			16
#define ROW_POS_EJECT			17   
#define ROW_POS_CORELESS			18  
#define ROW_POS_SAVE					19

// 문자열
#define POS_APP_RAD 0
#define POS_APP_LNG 1
#define POS_APP_NOR_LNG 2
#define POS_APP_INI_CODE 3
#define POS_RCT_TYPE 4
#define POS_RCT_RAD 5
#define POS_RCT_LNG 6
#define POS_RCT_NOR_LNG 7
#define POS_RCT_CODE 8
#define POS_EDGE_INTYPE 9
#define POS_EDGE_INRAD 10
#define POS_EDGE_OUTTYPE 11
#define POS_EDGE_RAD 12
#define POS_CONER_RAD 13
#define POS_2ND_LNG 14
#define POS_LNG_BRIDGE 15
#define POS_PAUSE_ELE 16
#define POS_LAND_HT 17
#define POS_CLEARANCE 17
#define POS_3RD_ELE 18
#define POS_COMMENT 18
#define POS_2ND_ELE 19


/////////////////////////////////////////////////////////////////////////////
// COL_POS_INDI  bit map   ( GetShareData(COL_POS_INDI) / GetShareData() )
#define POSINDI_APP_DIR                 0x0000000F  // 0-3   접근방향
#define POSINDI_TRUETYPE                0x00000010  // 4
#define POSINDI_PATH_REVERSE            0x00000020  // 5     정방향/역방향
#define POSINDI_SQC_MODE                0x000000C0  // 6-7   가공순서
#define POSINDI_THICK                   0x000000F0  // 8-10  한방향/지그자그/펀치/오토
#define POSINDI_PATH_TYPE               0x00000700  // 8-10  한방향/지그자그/펀치/오토
#define POSINDI_PUNCH_ST_POINT          0x00000800  // 11    펀치시 시작점 출발
#define POSINDI_MATRIAL					        0x00000F00  // 11    펀치시 시작점 출발
#define POSINDI_PUNCH_APP_OFF           0x00001000  // 12    펀치시 옵셋적용
#define POSINDI_APP2ND                  0x00002000  // 13    진입조건 추가
#define POSINDI_CUTOFF_APP              0x0000C000  // 14-15 펀치시 Cutoff 적용
#define POSINDI_CORELESS                0x00010000  // 16    Coreless
#define POSINDI_HOMERETURN              0x00020000  // 17    홈 리턴
#define POSINDI_PAUSE                   0x000C0000  // 18-19 잠시멈춤
#define POSINDI_UNDERCUT_RECOVER        0x00100000  // 20    UnderCutRecover
#define POSINDI_APPROACH_ANGLE          0x00200000  // 21    ApproachAngle
#define POSINDI_SPLIT_PUNCH             0x00400000  // 22    PunchSplit
#define POSINDI_INCORNER_UNUSED         0x00800000  // 23    IncornerUnused
#define POSINDI_OUTCORNER_UNUSED        0x01000000  // 24    OutcornerUnused
#define POSINDI_STRIPER_UNUSED          0x02000000  // 25    StriperUnused
#define POSINDI_SPLIT_LAYER             0x04000000  // 26    SplitLayer
#define POSINDI_APPCODE_TO_MAINCND      0x08000000  // 27    진입조건을 메인조건으로
#define POSINDI_PUNCH_BRIDGE_END        0x10000000  // 28    펀치 브리지 끝
#define POSINDI_COLORCND                0x20000000  // 29    ※ POSINDI_PAUSE 와 중복됨 - 확인 필요

#define POSINDI_APP_DIR_SHIFT           0
#define POSINDI_SQC_MODE_SHIFT          6
#define POSINDI_PATH_TYPE_SHIFT         8
#define POSINDI_CUTOFFAPP_SHIFT         14
#define POSINDI_PAUSE_SHIFT             18

/////////////////////////////////////////////////////////////////////////////
// SetHeader[NO_CL_COLOR]  bit map
#define CLCOLOR_COLOR                   0x000000FF  // 0-7   색상 번호
#define CLCOLOR_APP_RAD_UNUSED          0x00000100  // 8     진입 반경 미사용
#define CLCOLOR_APP_EXTLNG_UNUSED       0x00000200  // 9     진입 연장길이 미사용
#define CLCOLOR_APP_NORLNG_UNUSED       0x00000400  // 10    진입 수직길이 미사용
#define CLCOLOR_APP_CODE_UNUSED         0x00000800  // 11    진입 코드 미사용
#define CLCOLOR_RCT_RAD_UNUSED          0x00001000  // 12    복귀 반경 미사용
#define CLCOLOR_RCT_EXTLNG_UNUSED       0x00002000  // 13    복귀 연장길이 미사용
#define CLCOLOR_RCT_NORLNG_UNUSED       0x00004000  // 14    복귀 수직길이 미사용
#define CLCOLOR_RCT_CODE_UNUSED         0x00008000  // 15    복귀 코드 미사용

/////////////////////////////////////////////////////////////////////////////
// SetHeader[NO_PUNCH_BRIDGE]  bit map
#define PUNCHBRIDGE_LOW_MASK            0x000000FF  // 0-7   기존 하위값 보존
#define PUNCHBRIDGE_NO_SHIFT            8           // 8-    브리지 번호
#define MACH_SHIFT                  8 
#define THICK_SHIFT                  4 
#define APP_EDGE_SHIFT                  5 
/////////////////////////////////////////////////////////////////////////////
// bit field 처리 매크로 ( VS2010 / C++03 )
//   WBIT_TEST  : 플래그 검사        -> TRUE / FALSE
//   WBIT_SET   : 플래그 켜기/끄기   ( on 이 0 이 아니면 켜짐 )
//   WFIELD_GET : 다중비트 필드 읽기 -> int
//   WFIELD_SET : 다중비트 필드 쓰기 ( 마스크 범위를 넘지 않음 )
#define WBIT_TEST(v,m)       (((((UINT)(v)) & ((UINT)(m))) != 0) ? TRUE : FALSE)
#define WBIT_SET(v,m,on)     ((v) = (UINT)((on) ? (((UINT)(v)) | ((UINT)(m))) \
                                                : (((UINT)(v)) & ~((UINT)(m)))))
#define WFIELD_GET(v,m,s)    ((int)((((UINT)(v)) & ((UINT)(m))) >> (s)))
#define WFIELD_SET(v,m,s,x)  ((v) = (UINT)((((UINT)(v)) & ~((UINT)(m))) \
                                  | ((((UINT)(x)) << (s)) & ((UINT)(m)))))

//////////////////////////////////////////////
// String array
#define COL_2ND_LNG      0
#define COL_3RD_LNG      1
#define COL_2ND_3RD_LNG      0  // mach의 0번만 사용 1-4는 주석
#define COL_COMMENT      1 

#define NO_WATER_MATRIAL_NAME 8
#define NO_WATER_CUT_CND 9
/////////////////////////////////////////////////////////////////////////////
// SetHeader
#define NO_PUNCH_JOIN_DIST          0
#define NO_EJECTPIN_LANDAPP         1
#define NO_PUNCH_BRIDGE             2
#define NO_PUNCH_OFF_DIST           3
#define NO_LNG_STOP_PAUSE           4
#define NO_PUNCH_CORELESS_TOTAL     5
#define NO_CUTTING                  6
#define NO_PUNCH_CORELESS_STEP      7
#define NO_PUNCH_CORELESS_CLEARANCE 8
#define NO_MACH                     9
#define NO_MAXCIRCLE                12
#define NO_CL_COLOR                 14
#define NO_PLUSRAD                  16
#define NO_CUT_ABLE                 18
#define NO_STRIPRAD                  21
#define NO_INCERNER                  22
#define NO_SMALLRAD                  25
#define NO_LAND_HEIGHT               23
#define NO_OVERCUTLNG                26
/////////////////////////////////////////////////////////////////////////////
// m_dMiscArray
#define NO_HT_Z1          0
#define NO_HT_Z2          1
#define NO_HT_Z5          2
#define NO_HT_WORK        3
#define NO_HT_LAND        4
/////////////////////////////////////////
// Eject
#define NO_EJECT_NO   0
#define NO_EJECT_A   1
#define NO_EJECT_B   2
#define NO_EJECT_C   3

/*
////  NO_MACH
4  GetThickNo
8  GetMatrialNo
12   GetMachineNo
*/

/*
/////////////////////////////////////////////////
// 0 -3 접근방향
// 4    가공방향  GetTurnType
// 5    정방향 역방향
// 6-7  가공순서
// 8-10   한방향,지그자그,펀치,자동오토,지그자그 오토
// 11     펀치시 시작점 출발
// 12     펀치시 옵셋적용
// 13   진입조건 추가
// 14    펀치시 Cutoff 적용
// 15     복귀전 잠시멈춤
// 16     Coreless
// 17     홈 리턴
// 18    잠시멈춤
// 20     SetUnderCutRecover
// 21    IsApproachAngle
// 22    PunchSplit
// 23    IncornerUsed
// 26    Splitlayer
// 27    수직값 제로
*/
/////////////////////////////////////////////////////////////////////////////
// CWireSetInfor dialog
class DRAW_EXPORT CWireSetInfor
{
// Construction
public:
	CWireSetInfor();   // standard constructor
	~CWireSetInfor();   // standard constructor

protected:
	double m_dTempRctExt,m_dTempRctNor;
	int m_nMach_PostDef_ID;
	double * SetHeader;
	unsigned __int64 m_bitCondition,m_bit2nd; 
	double GetHeaderData(int i){return SetHeader[i];}
	void SetHeaderData(int i,double val){SetHeader[i] = val;}
// Overrides
//private:
public:
	double * m_dMiscArray;
	double ****** m_pGridDouble;
	TCHAR  ******* m_pGrid_ch;
	TCHAR  *** m_pCutName;

// 	float GridHeader[MAX_MACHINE_NO][GRID_PAGE_DARRAY_1][GRID_PAGE_DARRAY_2];
// 	CString GridHeader_2[MAX_MACHINE_NO][GRID_PAGE_DARRAY_1][MAX_ROW_GRID_2];
//	CString m_strElec2nd,m_strElec3rd;
	CString m_sNameMhc,m_sFileName;
	CString m_sSqc_User;

private:
// Implementation
public:

//	void CopyData(CWireData * pinfo);
	int GetListNumber(int cutno,int & mat,int & thk);
	void SetListNumber(int cutno,int noList);
	void SetListNumber(int cutno,int mat, int thk);
	CString FileLoad(CString fname, BOOL bIsDlgLoad,int & nVer);
	BOOL FileSave(CString sfile);
	void CreateWire_Condition();
	void LoadWireConditionData(CString * pfilename = NULL);
	void SaveWireConditionData(CString * pFileName,CWireSetInfor * pInfor = NULL);
	void RemoveWire_Condition();
	void Copy_Condition(CWireSetInfor * pinfo);
	void CopyProperty(int no);
	int GetMachineNo(int nRow,BOOL bUpper = TRUE);
	void SetMachineNo(int cnt);
	int GetMatrialNo();
	void SetMatrialNo(int cnt);
	int GetThickNo();
	void SetThickNo(int cnt);
	int GetCutNo();
	int GetCutNoGrid();
	int GetCuttingNo(BOOL bSave = FALSE);
	void SetCuttingNo(int no);
	void RemoveAutoCutData(int nCol);

	double GetTaperHt();
	double GetEDMHt();
	double GetTaperEndHt();
	double GetHtProduct();
	double GetHtLand();

	double GetLengthBridge();
	void SetTaperHt(double val);
	void SetEDMHt(double val);
	void SetTaperEndHt(double val);
	void SetHtProduct(double val);
	void SetLengthBridge(double val);
	void SetHtLand(double val);

	double GetEjectAngle_0();
	int GetEjectMode();
	double GetEjectLength_Land();
	double GetEjectAppClearance();
	double GetEjectLandClearance();
	double GetEjectSideClearance();
	double GetEject_lng_Pause();

	void SetEjectAngle_0(double dd);
	void SetEjectAppClearance(double dd);
	void SetEjectSideClearance(double dd);
	void SetEjectLandClearance(double dd);
	void SetEject_lng_Pause(double dd);
	void SetEjectMode(double dd);
	void SetEjectLength_Land(double dd);

	double GetRctractEscapeHole(int no);

	double * GetHeader(){return SetHeader;}
  double GetCirclePlusRad(){return SetHeader[NO_PLUSRAD];}
	double GetStripIncRad(){return SetHeader[NO_STRIPRAD];}
	BOOL IsCornerBreak(){return (BOOL)((int)SetHeader[NO_INCERNER] == 1) ? TRUE : FALSE;}
	double GetLandHeight();
	void SetLandHeight(double lng);
	double GetRemoveCornerSmallRadiusBolok(){return SetHeader[NO_SMALLRAD];}
	double GetAutoOverCutLength(){return SetHeader[NO_OVERCUTLNG];}
	void SetCutCondition(int i, double dval){SetHeader[i] = dval;}
	void SetCutConditionBit(int i, int noBit, int dval);
	double GetCutCondition(int i){return SetHeader[i];}
	double GetCircleMaxRad(){return SetHeader[NO_MAXCIRCLE];}
	void All_CutterAble(){SetHeader[NO_CUT_ABLE] = 0x0;}
  int GetCuttingAble();  // 가공 횟수 마다 가공여부 저징
  void SetCuttingAble(int n){SetHeader[NO_CUT_ABLE] = (double)n;}  // 가공 횟수 마다 가공여부 저징


	void ReSet();
//  coreless
  double GetCoreTotalLength();
  void SetCoreTotalLength(double dLng);
  double GetCoreTolerance();
	void SetCoreTolerance(double dist);
  double GetCoreStepLength();
  void SetCoreStepLength(double dist);
  BOOL IsCorelessCut();
  void SetCorelessCut(BOOL rt);

	int GetPathType();  // 한방향/지그자그
	void SetPathType(int i);  // 한방향/지그자그
	int GetThreadType(int no);
	void SetThreadType(int no,int i);
	BOOL GetEjectPin_LandApp();
	void SetEjectPin_LandApp(BOOL i);
	BOOL IsPause();
  void SetPause(BOOL i);

	BOOL IsLastPause(){return (GetPathType() <= 1) ? TRUE : FALSE;}
	int GetTurnType();  // 진입방향
	void SetTurnType(int val);  // 진입방향
	void SetPunchBridgeNo(int no);
	int GetPunchBridgeNo();
	BOOL LeadTypeArc();  // 6 = cutting no


	BOOL IsPunchBrideEnd();
	void SetPunchBrideEnd(BOOL rt);
	BOOL IsPunchNormal_Zero();
	void SetPunchNormal_Zero(BOOL rt);
	void SetPauseLength(double dist);
	double GetPauseLength();  // 잠시멈춤 길이
	int GetAppEdgeType();  // 수직 or Edge 진입
	void SetAppEdgeType(int ntype);  // 수직 or Edge 진입
	BOOL IsColorCnd_Apply();
	void SetColorCnd_Apply(BOOL rt);
	BOOL IsReturnHome();
	void SetReturnHome(int bChk);
	BOOL IsUnderCutRecover();
	void SetUnderCutRecover(BOOL rt);
	BOOL IsSplitLayer();
	void SetSplitLayer(BOOL rt);
	COLORREF GetColorRGB();
  int GetColor();
  void SetColor(int col);
  int IsCutoffApp();
	void SetCutoffApp(int rt);
  int GetSquareNumber(int n);
  BOOL SetSkipCut(int no);         //SetHeader[18]
	BOOL IsSkipCut(int n);
	void PushGridDataCoreless();
	void SetReverseTaper();
  void SetPunchStartPoint(BOOL rt);
  void SetPunchApplyOffset(BOOL rt);
	void SetSequenceMode(int val);
	int GetSequenceMode();

  BOOL IsApp2nd();
  void SetApp2nd(BOOL rt);
	void SetApproachAngle(BOOL bApp);
	BOOL IsApproachAngle();
	void SetSplitPunch(BOOL bApp);
	BOOL IsSplitPunch();

  BOOL IsPunchStartPoint();
  BOOL IsPunchApplyOffset();
  double GetLengthPunchOffsetDist();
	void SetLengthPunchOffsetDist(double dist);
  double GetLengthPunchJoinDist();
	void SetLengthPunchJoinDist(double dist);


	double  StrSlash2double(CString str,double drad,double & srad);

	void ReverseOffset();
	void ResetOnewayType();
	void ResetZigZagType(int nClose);
	void ResetPunchType();
	void ResetAutoOnewayType();
	void ResetAutoZigZagType();
	void AdjustOFfsetDir_Taper(int dirOrg);
	void AdjustPath(BOOL nCnd,BOOL blng);
	void AdjustOnewayType(int nClose,BOOL bAll);
	void AdjustPunchType(int nClose,BOOL bAll);
	void AdjustZigZagType(int nClose,BOOL bAll);
	void AdjustAutoZigZagType(BOOL nCnd,BOOL blng);
	void AdjustAutoOnewayType(int nClose,BOOL bAll);
	void Set_Zero_OverCut();
	void AdjustCoreless(int nClose,BOOL bAll);
	void AdjustZigZagCorelessType(int nClose,BOOL bAll);
	void AdjustOnewayCorelessType(int nClose,BOOL bAll);
	void AdjustAutoHalfType(int nClose,BOOL bAll);


	void PresetNormalLength();
	void CorelessGridData();
	void PushGridData(int idx);
	void PullGridData(int idx);
	BOOL IsOneWayCut(){return (GetPathType() == PATH_ONE_WAY) ?  TRUE : FALSE;}
	BOOL IsPunchCut(){return (GetPathType() == PATH_PUNCH) ?  TRUE : FALSE;}
	BOOL IsZigzagCut(){return ((GetPathType() != PATH_ONE_WAY) && (GetPathType() != PATH_AUTO_ONE)) ? TRUE : FALSE;}
//  Grid tHeader 조건
	CString double2Str(int no,double val);

	void SetShareData(int col,double val);
	double GetShareData(int col);
	void SetShareData_Str(int col,CString val);
	CString GetShareData_Str(int col);
	CString GetLandHeight_Str();
	void SetLandHeight_Str(CString str);
	CString GetClearance_Str();
	void SetClearance_Str(CString str);
  CString GetComment();
  void SetComment(CString str);

	void SetGridData(int nCol,int nRow,double val);
	void SetGridData(int nCol,int nRow,int nomach,double val);
	void SetGridData(int mch_no,int cut_no,int mat_no,int thk_no,int nCol,int nRow,double val){m_pGridDouble[cut_no][mat_no][thk_no][nCol][nRow][mch_no] = val;}
	double GetGridData(int nCol,int nRow);
	double GetGridData(int nCol,int nRow,int nomach);
	double GetGridData(int mch_no,int cut_no,int mat_no,int thk_no,int nCol,int nRow);

	void SetGridData_2(int nCol,int nRow,CString val);
	void SetGridData_2(int nCol,int nRow,double val);
	void SetGridData_2(int no,int nCol,int nRow,CString val);
	void SetGridData_2(int mch_no,int cut_no,int mat_no,int thk_no,int nCol,int nRow,CString val);
	void SetGridData_2_Inid(int nCol,int nRow,CString val);

	CString GetGridData_2(int nCol,int nRow);
	CString GetGridData_2(int mch_no,int cut_no,int mat_no,int thk_no,int nCol,int nRow);
	double GetGridValue_2(int nCol,int nRow);



	double GetOffsetAddress(int no) {return GetGridData(no,WIRE_ARR_OFFADD);}
	void SetOffsetAddress(int no,double dEle) {SetGridData(no,WIRE_ARR_OFFADD,dEle);}
	double GetOffClearance(int no) {return GetGridData(no,WIRE_ARR_OFFVAL);}
	void SetOffClearance(int no,double dEle) {SetGridData(no,WIRE_ARR_OFFVAL,dEle);}
	void SetOffsetDir(int no,int nOffDir);
	int GetOffsetDir(int no);

	void ReverseTaperAngle();
	CString GetOffsetDirAgie(int no) {return ((int)GetGridData(no,WIRE_ARR_OFFSET) == 1) ? _T("HOL") : _T("PUN");}
	double GetGridTaperAngle(int no);
	void SetGridTaperAngle(int no,double ang);
	int GetTaperDir(int no);
	int GetGridTaperDir(int no);
	void SetGridTaperDir(int no,double tap);
	int GetEjectCut_Mode(int no);
	int IsEjectPin_CutMode();
	BOOL IsTaperCut(int no){return ((int)GetGridData(no,WIRE_ARR_TAPER) == 0) ? FALSE : TRUE;}
	double GetFeedrate(int no) {return GetGridData(no,WIRE_ARR_FEED);}
	void SetFeedrate(int no,double dFeed) {SetGridData(no,WIRE_ARR_FEED,dFeed);}
	double GetElectronic(int no) {return GetGridData(no,WIRE_ARR_ELEC);}
	void SetElectronic(int no,double dEle) {SetGridData(no,WIRE_ARR_ELEC,dEle);}
	double GetHeight(int no) {return GetGridData(no,WIRE_ARR_HEIGHT);}
	void SetHeight(int no,double dEle) {SetGridData(no,WIRE_ARR_HEIGHT,dEle);}


////////Waterjet//////////////////////
	void SetWaterjetCondition();
	int GetWaterMethod(int no) {return (int)GetGridData(no,WIRE_ARR_HEIGHT);}
	void SetWaterMethod(int no,double val){SetGridData(no,WIRE_ARR_HEIGHT,val);}
	void SetWaterAppExtLength(int no,double val);
	void SetWaterRctExtLength(int no,double val){SetGridData_2_Inid(no,POS_RCT_LNG,double2Str(NO_PERIOD,val));}
	void SetWaterAppNorLength(int no,double val){SetGridData_2_Inid(no,POS_APP_NOR_LNG,double2Str(NO_PERIOD,val));}
	void SetWaterRctNorLength(int no,double val){SetGridData_2_Inid(no,POS_RCT_NOR_LNG,double2Str(NO_PERIOD,val));}
	void SetWaterFeedrate(int no,double dFeed);
	BOOL WaterCndNameFileSave(LPCTSTR szFile);
	int GetWaterPiercing();
	void SetWaterPiercing(int n);
	BOOL IsMarking(){return IsApp2nd();}
	void SetMarking(BOOL rt){SetApp2nd(rt);}

////////////////////////
	void SetGridCutModeDir(int nBit,int val);
	int GetGridCutModeDir(int nBit);
	int GetApproachType(int _no);
	void SetApproachType(int _no,int val);
	int GetRetractType(int cnt);
	void SetRetractType(int cnt,int val);
	double GetApproachRadius(int _no);
	void SetApproachRadius(int _no,CString val);
	double GetApproachLength(int _no);
	void SetApproachLength(int _no,CString val);
	double GetRetractRadius(int _no);
	void SetRetractRadius(int _no,CString val);

//  2번째 Array
	double GetAppRadius(int no,double raddefault,double & srad);
	void SetAppRadius(int no,double val);

	double GetAppExtLength(int no);
	void SetAppExtLength(int no,CString slng);
	void SetAppExtLength(int no,double val);

	double GetAppNorLength(int no) {return _tstof(GetGridData_2(no,POS_APP_NOR_LNG));}
	void SetAppNorLength(int no,CString slng){SetGridData_2(no,1,slng);}
	void SetAppNorLength(int no,double val){SetGridData_2(no,POS_APP_NOR_LNG,double2Str(NO_PERIOD,val));}

	CString GetInitial_AppCode(int no) {return GetGridData_2(no,POS_APP_INI_CODE);}

	double GetRctRadius(int no,double raddefault,double & srad);
	void SetRctRadius(int no,double val){SetGridData_2(no,POS_RCT_RAD,double2Str(NO_PERIOD,val));}

	double GetRctExtLength(int no);
	double GetRctExtLengthAbs(int no);
	void SetRctExtLength(int no,double val){SetGridData_2(no,POS_RCT_LNG,double2Str(NO_PERIOD,val));}
	void SetRctExtLength(int no,CString val){SetGridData_2(no,POS_RCT_LNG,val);}
	CString GetRctExtLengthtext(int no){return GetGridData_2(no,POS_RCT_LNG);}

	double GetRctNorLength(int no);
	void SetRctNorLength(int no,double val){SetGridData_2(no,POS_RCT_NOR_LNG,double2Str(NO_PERIOD,val));}
	void SetRctNorLength(int no,CString val);

	CString GetInitial_RctCode(int no) {return GetGridData_2(no,POS_RCT_CODE);}
	void SetInitial_RctCode(int no,CString str);

	int GetEdgeInType(int no){return _tstoi(GetGridData_2(no,POS_EDGE_INTYPE));}
	void SetEdgeInType(int no,double val);

	double GetEdgeInRadius(int no,double raddefault,double & srad);
	void SetEdgeInRadius(int no,CString str){SetGridData_2(no,POS_EDGE_INRAD,str);}
	CString GetEdgeInText(int no){return GetGridData_2(no,POS_EDGE_INRAD);}

	double GetEdgeIn_Width(int no);
	double GetEdgeIn_Height(int no);
	double GetEdgeOut_Width(int no);
	double GetEdgeOut_Height(int no);

	int GetEdgeOutType(int no);
	void SetEdgeOutType(int no,double val);
	double GetEdgeOutRadius(int no){return _tstof(GetGridData_2(no,POS_EDGE_RAD));}
	void SetEdgeOutRadius(int no,CString val){SetGridData_2(no,POS_EDGE_RAD,val);}
	CString GetEdgeOutText(int no){return GetGridData_2(no,POS_EDGE_RAD);}

	BOOL GetControlCornerRad(int no,double & dtol,double & drad); 
	CString GetCornerRadiusControlText(int no){return GetGridData_2(no,POS_CONER_RAD);}
	void SetCornerRadiusControlText(int no,CString str){SetGridData_2(no,POS_CONER_RAD,str);}

	BOOL IsApproachRadiusUnused();
	void SetApproachRadiusUnused(BOOL rt);
	BOOL IsApproachExtendLngUnused();
	void SetApproachExtendLngUnused(BOOL rt);
	BOOL IsApproachNormalLngUnused();
	void SetApproachNormalLngUnused(BOOL rt);
	BOOL IsApproachCodeUnused();
	void SetApproachCodeUnused(BOOL rt);
	BOOL IsRetractRadiusUnused();
	void SetRetractRadiusUnused(BOOL rt);
	BOOL IsRetractExtendLngUnused();
	void SetRetractExtendLngUnused(BOOL rt);
	BOOL IsRetractNormalLngUnused();
	void SetRetractNormalLngUnused(BOOL rt);
	BOOL IsRetractCodeUnused();
	void SetRetractCodeUnused(BOOL rt);

	BOOL IsIncornerUnused();
	void SetIncornerUnused(BOOL rt);
	BOOL IsOutcornerUnused();
	void SetOutcornerUnused(BOOL rt);
	BOOL IsStriperUnused();
	void SetStriperUnused(BOOL rt);

	CString GetElec2ndCondition();
	void SetElec2ndCondition(CString str);
	CString GetElec3rdCondition();
	void SetElec3rdCondition(CString str);

	CString GetLength2ndCondition();
	void SetLength2ndCondition(CString str);
	CString GetLength3rdCondition();
	void SetLength3rdCondition(CString str);

	void SetPunchExtLength(int nClose,CString lng);
	void SetAutoCutExtLength(int nClose,CString lng);

	int IsTaperCutOne();
	double GetTaperAngle(int no,BOOL bTpDir=RIGHT_TAPER_CONE);
	double GetCorelessAngle(){return GetTaperAngle(0,TRUE);}

  int GetCodeBefor_Rct();
  void SetCodeBefor_Rct(int no,double val);
  CString GetElePauseCondition();
  void SetElePauseCondition(CString str);
  CString GetMachineName(){return m_sNameMhc;}
  void SetMachineName(CString str){m_sNameMhc = str;}
  CString GetName();
  CString GetFileName();
  void SetFileName(CString str);

	CString SplitString_Number(CString str,double & d2nd);
	CString GetCommandAppElecAdd(int cnt,double & d2nd);

////////////////////////////////
	double GetElecLength(int no);
	CString GetElec1stCode(int no);

	int GetPostprocessDefineID(){return m_nMach_PostDef_ID;}
	void SetPostprocessDefineID(int no){m_nMach_PostDef_ID = no;}
	void ResetPostprocessDefineID(){m_nMach_PostDef_ID = -1;}
	BOOL IsPostprocessExec(){return (GetPostprocessDefineID() == -1) ? FALSE : TRUE;}
};



#endif // !defined(AFX_WIRESETINFOR_H__61ED3625_F0C6_11D3_909E_00C026DD1A86__INCLUDED_)