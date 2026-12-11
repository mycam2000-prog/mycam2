#pragma once
#include "stdafx.h"
#include "wiresetInfor.h"
#include "../Interface/VC/colors.h"
/////////////////////////////////////////////////
// 0 -3 접근방향
// 4    가공방향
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
// 25    striper사용
// 26    Splitlayer
// 27    수직값 제로
// 28    브릿지 끝 가공
#define NO_TEMP_EDM 0
#define NO_TEMP_FEED 1
#define NO_TEMP_DIAADD 2
#define NO_TEMP_ANGLE 3
#define NO_TEMP_CND 4
class DRAW_EXPORT CWireData
{
public:
	CWireData(void);
	virtual ~CWireData(void);
protected:
	double * SetHeader;

public:
	double * m_dMiscArray;
	double *** m_pGridDouble;
	TCHAR  **** m_pGrid_ch;
	int m_nMach_PostDef_ID;
	CString m_sNameMhc,m_sFileName;
	CString m_strComment,m_sLng2nd,m_sLng3rd;
	double m_cndFst_EFH[NO_TEMP_CND][MAX_MACHINE_NO];

public:
////////////////////////////////////////
	int GetWaterPiercing();
	void SetWaterPiercing(int n);
	int GetWaterMethod() {return (int)GetGridData(0,WIRE_ARR_HEIGHT);}
	void SetWaterMethod(int val){SetGridData(0,WIRE_ARR_HEIGHT,double(val));}
	void SetWaterjetCondition();
	BOOL IsMarking(){return IsApp2nd();}
	void SetMarking(BOOL rt){SetApp2nd(rt);}
	void SetMarkingCondition();
	////////////////////////////////

	void Initial();
	void CopyData(CWireData * pinfo);
	void SetData(CWireSetInfor * pinfo);
	void ReleaceData(CWireSetInfor * pinfo=NULL);
  CString GetComment();
  void SetComment(CString str);
  CString GetMachineName();
  void SetMachineName(CString str);
  CString GetFileName();
  void SetFileName(CString str);
	void RemoveWire_Condition();
	void AdjustOFfsetDir_Taper(int dirOrg);

	void ReverseCondition();
	bool Compare(CWireData * pTag);
	double * GetHeaderData(){return SetHeader;}
	void SetHeaderData(double * pData ){SetHeader = pData;}
	BOOL IsPause();
  void SetPause(BOOL i);
	int GetCutNo();
	int GetCutNoGrid();
	void SetCuttingNo(int no);
	BOOL IsPunchCut();
	int GetPathType();  // 한방향/지그자그
	void SetPathType(int i);  // 한방향/지그자그
	int GetTurnType();  // 진입방향
	void SetTurnType(int off);  // 진입방향
  BOOL IsCorelessCut();//{return (BOOL)SetHeader[5];}
  void SetCorelessCut(BOOL bCore);//{SetHeader[5] = bCore;}
	int GetThreadType(int no);   // 결선
	void SetThreadType(int no,int i);
	int GetMachineNo();
	void SetMachineNo(int cnt);
	int GetMatrialNo();
	void SetMatrialNo(int val);
	int GetThickNo();
	void SetThickNo(int cnt);
	int GetCuttingNo(BOOL bSave = FALSE);
	void SetHeaderData(int no,double val){SetHeader[no]=val;}
	double GetHeaderData(int no){return SetHeader[no];}
	void SetPunchBridgeNo(int no);
	int GetPunchBridgeNo();
	void All_CutterAble(){SetHeader[NO_CUT_ABLE] = 0x0;}
  int GetCuttingAble(){return (int)SetHeader[NO_CUT_ABLE];}  // 가공 횟수 마다 가공여부 저징
  void SetCuttingAble(int n){SetHeader[NO_CUT_ABLE] = (double)n;}  // 가공 횟수 마다 가공여부 저징
  BOOL SetRemoveCut(int no);         //SetHeader[18]

	double GetTaperHt(){return m_dMiscArray[NO_HT_Z1];}
	double GetEDMHt(){return m_dMiscArray[NO_HT_Z2];}
	double GetTaperEndHt(){return m_dMiscArray[NO_HT_Z5];}
	double GetHtLand(){return m_dMiscArray[NO_HT_LAND];}
	double GetHtProduct();

	void SetTaperHt(double val){m_dMiscArray[NO_HT_Z1] = val;}
	void SetEDMHt(double val){m_dMiscArray[NO_HT_Z2] = val;}
	void SetTaperEndHt(double val){m_dMiscArray[NO_HT_Z5] = val;}
	void SetHtProduct(double val){m_dMiscArray[NO_HT_WORK] = val;}
	void SetHtLand(double val){m_dMiscArray[NO_HT_LAND] = val;}

	double GetEjectAngle_0();
//	double GetEjectAngle_3();
//	double GetEjectAngle_ht();
//	double GetEjectAngle_Second();
	int GetEjectMode();
	double GetEjectLength_Land();
	int IsEjectPin_CutMode();
	double GetEject_lng_Pause();
	double GetEjectSideClearance();
	double GetEjectLandClearance();
	double GetEjectAppClearance();

	void SetEjectAngle_0(double dd);
	void SetEjectAppClearance(double dd);
	void SetEjectLandClearance(double dd);
	void SetEjectSideClearance(double dd);
//	void SetEjectAngle_3(double dd);
	void SetEject_lng_Pause(double dd);
//	void SetEjectAngle_ht(double dd);
//	void SetEjectAngle_Second(double dd);
	void SetEjectMode(double dd);
	void SetEjectLength_Land(double dd);
	BOOL GetEjectPin_LandApp();
	void SetEjectPin_LandApp(BOOL i);

	int GetPostprocessDefineID(){return m_nMach_PostDef_ID;}
	void SetPostprocessDefineID(int no);
	void ResetPostprocessDefineID(){m_nMach_PostDef_ID = -1;}
	BOOL IsPostprocessExec(){return (GetPostprocessDefineID() == -1) ? FALSE : TRUE;}


	void AdjustPunchType(int nClose,BOOL bAll);

	int GetEdgeInType(int no){return _tstoi(GetGridData_2(no,POS_EDGE_INTYPE));}
	void SetEdgeInType(int no,double val);
	double GetEdgeInRadius(int no,double raddefault,double & srad);
	void SetEdgeInRadius(int no,CString str){SetGridData_2(no,POS_EDGE_INRAD,str);}
	CString GetEdgeInText(int no){return GetGridData_2(no,POS_EDGE_INRAD);}
	void SetPunchExtLength(int nClose,double lng);

	double GetEdgeIn_Width(int no);
	double GetEdgeIn_Height(int no);
	double GetEdgeOut_Width(int no);
	double GetEdgeOut_Height(int no);
	void PresetNormalLength();
	CString double2Str(int no,double val);
	double  StrSlash2double(CString str,double drad,double & srad);
	int GetEdgeOutType(int no);
	void SetEdgeOutType(int no,double val);
	double GetEdgeOutRadius(int no);
	void SetEdgeOutRadius(int no,CString val);
	CString GetEdgeOutText(int no);
	BOOL GetControlCornerRad(CString * pStr,double & dtol,double & minrad,double & maxrad); 
	CString GetCornerRadiusControlText(int no);
	void SetCornerRadiusControlText(int no,CString str);

	double GetAppRadius(int no,double raddefault,double & srad);
	void SetAppRadius(int no,double val);

	double GetAppExtLength(int no);
	double GetAppExtLength_Open(int no);
	void SetAppExtLength(int no,CString slng);
	void SetAppExtLength(int no,double val);
	double GetApproachEscapeHole(int no);
	double GetAppNorLength(int no);
	void SetAppNorLength(int no,CString slng){SetGridData_2(no,POS_APP_NOR_LNG,slng);}
	void SetAppNorLength(int no,double val){SetGridData_2(no,POS_APP_NOR_LNG,double2Str(NO_PERIOD,val));}

	double GetRctExtLength(int no);
	double GetRctExtLength_Open(int no);
	double GetRctExtLengthAbs(int no);
	void SetRctExtLength(int no,double val){SetGridData_2(no,POS_RCT_LNG,double2Str(NO_PERIOD,val));}
	void SetRctExtLength(int no,CString val){SetGridData_2(no,POS_RCT_LNG,val);}
	CString GetRctExtLengthtext(int no){return GetGridData_2(no,POS_RCT_LNG);}
	double GetRctNorLength(int no);
	void SetRctNorLength(int no,double val){SetGridData_2(no,POS_RCT_NOR_LNG,double2Str(NO_PERIOD,val));}
	void SetRctNorLength(int no,CString val){SetGridData_2(no,POS_RCT_NOR_LNG,val);}
	CString GetStrRctractNormal(int no);


	CString GetInitial_AppCode(int no);
	CString GetInitial_AppCodeMach(int no,int nomach);// {return GetGridData_2(no,POS_APP_INI_CODE);}
	void SetInitial_AppCode(int no,CString str) {return SetGridData_2(no,POS_APP_INI_CODE,str);}
	CString GetInitial_RctCode(int no) {return GetGridData_2(no,POS_RCT_CODE);}
	CString GetInitial_RctCodeMach(int no,int nomach) {return GetGridData_2(no,POS_RCT_CODE,nomach);}
	void SetInitial_RctCode(int no,CString str) {return SetGridData_2(no,POS_RCT_CODE,str);}

	CString GetElePauseCondition();
	double GetLandHeight();
	void SetLandHeight(double str);
	CString GetLandHeight_Str();
	void SetLandHeight_Str(CString str);
	CString GetClearance_Str();
	void SetClearance_Str(CString str);
	void SetElePauseCondition(CString str);
  int GetCodeBefor_Rct();
  void SetCodeBefor_Rct(int no);

	int GetNoWen_Hole(int no);
	double GetRctRadius(int no,double raddefault,double & srad);
	void SetRctRadius(int no,double val){SetGridData_2(no,POS_RCT_RAD,double2Str(NO_PERIOD,val));}
	void SetGridCutModeDir(int nBit,int val);
	int GetGridCutModeDir(int nBit);
	int GetApproachType(int _no);
	int GetCutPathMode(int no);
	void SetApproachType(int _no,int val);
	int GetRetractType(int cnt);
	void SetRetractType(int cnt,int val);
	BOOL IsSkipCut(int n);
  void SetPunchStartPoint(BOOL rt);

  int GetColor();
  void SetColor(int col);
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


	void SetApproachCondition(int no);
	void SetRetractCondition(int no);
	void SetStr2Condition(CString szCmd, double & edm,double & feed,double & add,double & ang);
	void SetAppCode_to_MainCnd(BOOL rt); // 접근코드를 본 가공으로 반단
	BOOL IsAppCode_to_MainCnd();
	BOOL IsIncornerUnused();
	void SetIncornerUnused(BOOL rt);
	BOOL IsOutcornerUnused();
	void SetOutcornerUnused(BOOL rt);
	BOOL IsStriperUnused();
	void SetStriperUnused(BOOL rt);
	void SetApproachAngle(BOOL bApp);
	BOOL IsApproachAngle(int no);
	void SetSplitPunch(BOOL bApp);
	BOOL IsSplitPunch();
		BOOL IsUnderCutRecover();
	void SetUnderCutRecover(BOOL rt);
	BOOL IsSplitLayer();
	void SetSplitLayer(BOOL rt);
	void SetPauseLength(double dist);
	BOOL IsPunchBridgeEnd();
	void SetPunchBridgeEnd(BOOL rt);
	double GetPauseLength();  // 잠시멈춤 길이
	int GetAppEdgeType();  // 수직 or Edge 진입
	void SetAppEdgeType(int ntype);  // 수직 or Edge 진입
	BOOL IsColorCnd_Apply();
	void SetColorCnd_Apply(BOOL rt);
	BOOL IsReturnHome();
	void SetReturnHome(int bChk);
  int GetAppendCondition();
	void SetAppendCondition(int rt);
  BOOL IsApp2nd();
  void SetApp2nd(BOOL rt);
  void SetPunchApplyOffset(BOOL rt);
	void SetSequenceMode(int val);
	int GetSequenceMode();
  BOOL IsPunchStartPoint();
  BOOL IsPunchApplyOffset();
  double GetLengthPunchOffsetDist();
	void SetLengthPunchOffsetDist(double dist);
  double GetLengthPunchJoinDist();
	void SetLengthPunchJoinDist(double dist);
	int IsTaperCutOne();
	double GetTaperAngle(int no,BOOL bTpDir=RIGHT_TAPER_CONE);
	double GetTaperAngle_Max();

	double GetOffsetAddress(int no,BOOL bAbs = FALSE);
	double GetOffsetAddressMach(int no,int nomach,BOOL bAbs);
	void SetOffsetAddress(int no,double dEle) {SetGridData(no,WIRE_ARR_OFFADD,dEle);}
	double GetOffClearance(int no) {return GetGridData(no,WIRE_ARR_OFFVAL);}
	double GetOffClearanceMach(int no,int nomach) {return GetGridData(no,WIRE_ARR_OFFVAL,nomach);}
	void SetOffClearance(int no,double dEle) {SetGridData(no,WIRE_ARR_OFFVAL,dEle);}
	void SetOffsetDir(int no,int nOffDir);
	int GetOffsetDir(int no);
	double GetElectronic(int no,BOOL bAbs = FALSE);
	double GetElectronicMach(int no,int nomach,BOOL bAbs);
	void SetElectronic(int no,double dEle) {SetGridData(no,WIRE_ARR_ELEC,dEle);}
	void SetElectronicMach(int no,int nomach,double dEle) {SetGridData(no,WIRE_ARR_ELEC,nomach,dEle);}
	double GetFeedrate(int no,BOOL bAbs = FALSE);
	double GetFeedrateMach(int no,int nomach,BOOL bAbs);
	void SetFeedrate(int no,double dFeed) {SetGridData(no,WIRE_ARR_FEED,dFeed);}
	double GetGridTaperAngle(int no) {return GetGridData(no,WIRE_ARR_ANGLE);}
	double GetTaperAngleMach(int no,int nomach) {return GetGridData(no,WIRE_ARR_ANGLE,nomach);}
	void SetGridTaperAngle(int no,double ang) {SetGridData(no,WIRE_ARR_ANGLE,ang);}
  int GetSquareNumber(int n);

	double GetGridData(int nCol,int nRow);
	double GetGridData(int nCol,int nRow,int nomach);
	void SetGridData(int nCol,int nRow,double val);
	void SetGridData(int nCol,int nRow,int nomach,double val);
	CString GetGridData_2(int nCol,int nRow);
	CString GetGridData_2(int nCol,int nRow,int nomach);
	void SetGridData_2(int nCol,int nRow,CString val);

	void SetShareData(double val);
	double GetShareData();
//	void SetShareData_Str(int nCol,int nRow,CString val);
//	CString GetShareData_Str(int nCol,int nRow);

	CString GetOffsetDirAgie(int no) {return ((int)GetGridData(no,2) == 1) ? _T("HOL") : _T("PUN");}
	int GetTaperDir(int no);
	int GetGridTaperDir(int no){return (int)GetGridData(no,WIRE_ARR_TAPER);}
	void SetGridTaperDir(int no,double tap);
	int GetEjectCut_Mode(int no);
	double GetHeight(int no) {return GetGridData(no,WIRE_ARR_HEIGHT);}
	void SetHeight(int no,double dEle) {SetGridData(no,WIRE_ARR_HEIGHT,dEle);}

	BOOL IsTaperCut(int no);
	double GetLengthBridge();
	void SetLengthBridge(double val);
	double GetRctractEscapeHole(int no);
	CString GetElec2ndCondition();
	void SetElec2ndCondition(CString str);
	CString GetElec3rdCondition();
	void SetElec3rdCondition(CString str);
	double GetLength2ndCondition(int no,BOOL &bTail);

	CString SplitString_Number(CString str,double & d2nd,BOOL & bTail);
	CString GetCommandAppElecAdd(int cnt,double & d2nd,BOOL & bTail);
  double GetCoreTotalLength();
  void SetCoreTotalLength(double dLng);
  double GetCoreTolerance();
	void SetCoreTolerance(double dist);
  double GetCoreStepLength();
  void SetCoreStep(double dist);
};

