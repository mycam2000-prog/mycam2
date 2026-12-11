#if !defined(AFX_WIRESETINFOR_OLD_H__61ED3625_F0C6_11D3_909E_00C026DD1A86__INCLUDED_)
#define AFX_WIRESETINFOR_H_OLD__61ED3625_F0C6_11D3_909E_00C026DD1A86__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WireSetInfor.h : header file
//
#define OLD_CIRCLE_CUT 0
#define OLD_CLOSE_CUT 1
#define OLD_OPEN_CUT 2
#define OLD_TUBE_SHEET 3
#define OLD_MISING_CUT 4
#define OLD_DRILL_CUT 5
#define OLD_CORNER_CUT 6
#define OLD_CURRENT_VERSION 56
#define OLD_MAX_ROW_GRID 10
#define OLD_MAX_ROW_GRID_2 20
#define OLD_MAX_COLUMN_GRID 10

#define OLD_OFFSET_ON 0
#define OLD_OFFSET_LEFT 1
#define OLD_OFFSET_RIGHT 2
#define OLD_CODE_DIA_COM_CANCEL 40
#define OLD_CODE_DIA_COM_LEFT CODE_DIA_COM_CANCEL + 1
#define OLD_CODE_DIA_COM_RIGHT CODE_DIA_COM_CANCEL + 2

#define OLD_MAX_CUT_NO 10
#define OLD_MAX_LINE_NO 20

#define OLD_NO_TAPER 0
#define OLD_TAPER 1
#define OLD_RVS_TAPER 2

#define OLD_PATH_ONE_WAY 0
#define OLD_PATH_ZIGZAG 1
#define OLD_PATH_PUNCH 2
#define OLD_PATH_AUTO_ONE 3
#define OLD_PATH_AUTO_ZIGZAG 4

#define OLD_PATH_MODE_FOREWAD 0
#define OLD_PATH_MODE_REVERSE 1
#define OLD_PATH_MODE_CORELESS 2
#define OLD_PATH_MODE_PUNCH 3
#define OLD_PATH_MODE_AUTO 4
#define OLD_PATH_MODE_BREAK 5

#define OLD_TURN_LEFT 0
#define OLD_TURN_RIGHT 1
#define OLD_NO_PERIOD 1

#define OLD_SQC_COMPLETE 0
#define OLD_SQC_ONEAFTERFINISH 1
#define OLD_SQC_ONEONLY 2

#define OLD_APPROACH_TYPE_NOMAL 0  
#define OLD_APPROACH_TYPE_ROUND 1  
#define OLD_APPROACH_TYPE_HALF 2  
#define OLD_APPROACH_TYPE_FULL 3  
#define OLD_APPROACH_TYPE_FILLET 4  

#define OLD_RETRACT_TYPE_NOMAL 0  
#define OLD_RETRACT_TYPE_ROUND 1  
#define OLD_RETRACT_TYPE_HALF 2  
#define OLD_RETRACT_TYPE_FULL 3  
#define OLD_RETRACT_TYPE_FILLET 4  

#define OLD_SETTING_PAGE_DATA_MAX_ARRAY	 30
#define OLD_SETTING_PAGE_STRING					  5
#define OLD_GRID_PAGE_DARRAY_1					 10
#define OLD_GRID_PAGE_DARRAY_2					 10
#define OLD_MAX_ROW_GRID_2 20
#define OLD_MAX_SUB_MACHINE_NO    					 5
#define OLD_MAX_SUB_THICKE_NO    					 10
#define OLD_MAX_MACHINE_NO    					 OLD_MAX_SUB_MACHINE_NO * OLD_MAX_SUB_THICKE_NO
#define OLD_NO_APP_CODE        3
#define OLD_NO_RETRACT_CODE        8

////////OLD_/////////////////////////////////////////////////////////////////////
#define OLD_GRID_PAGE_DARRAY_1           10
#define OLD_GRID_PAGE_DARRAY_2					 10

#define OLD_GRID_PAGE_DARRAY_2_OLD        6
#define OLD_SETTING_PAGE_STRING					  5
#define OLD_NO_APP_CODE        3
#define OLD_NO_RETRACT_CODE        8
#define OLD_NORMAL_CUT 0
#define OLD_EDGE_CUT 1
////////OLD_///////////////////////
#define OLD_CIRCLE_CUT 0
#define OLD_CLOSE_CUT 1
#define OLD_OPEN_CUT 2

#define OLD_AXIS_2 2
#define OLD_AXIS_4 4
#define OLD_DIACOM_CANCEL_VALUE  99999

/////////////////////////////////////////////////////////////////////////////
// CWireSetInfor dialog

class CWireSetInfo_Old
{
// Construction
public:
	CWireSetInfo_Old();   // standard constructor
	~CWireSetInfo_Old();   // standard constructor

CString FileLoad(CString fname, BOOL bIsDlgLoad,int & nVer);


protected:
	CString m_sNameMhc;
	CString m_strComment;
	CString m_strElec2nd,m_strElec3rd;
	double m_dTempRctExt,m_dTempRctNor;
	int m_nMach_PostDef_ID;

// Overrides
//private:
public:
	double SetHeader[OLD_SETTING_PAGE_DATA_MAX_ARRAY];
	CString SetString[OLD_SETTING_PAGE_STRING];
	CString GridStrRct[OLD_MAX_MACHINE_NO][2][OLD_GRID_PAGE_DARRAY_2];
//private:
 	double GridHeader[OLD_MAX_MACHINE_NO][OLD_GRID_PAGE_DARRAY_1][OLD_GRID_PAGE_DARRAY_2];
 	CString GridHeader_2[OLD_MAX_MACHINE_NO][OLD_GRID_PAGE_DARRAY_1][OLD_MAX_ROW_GRID_2];
// Implementation
public:

//  SetHeader 조건
	BOOL ReadFile(CFile* file);
	int GetCuttingNo(BOOL bSave = FALSE);
	void SetCuttingNo(int no);

	int GetMachineID();
	void SetMachineID(int nMach,int nThick);
	void SetCutNoMachID(int no,int mode);
	int GetComboMachineNo();
	int GetComboThickNo();
	BOOL IsPostFinish(int no);

	double GetHeaderData(int i){return SetHeader[i];}
	void SetHeaderData(int i,double val){SetHeader[i] = val;}
	CString GetHeaderStringData(int i){return SetString[i];}
	void SetHeaderStrinsData(int i,CString val){SetString[i] = val;}
	void ReSet();
	void SetCutCondition(int i, double dval){SetHeader[i] = dval;}
	double GetCutCondition(int i){return SetHeader[i];}
  double GetCoreTotalLength(){return SetHeader[0];}
  void SetCoreTotalLength(double dLng){SetHeader[0] = dLng;}
	int GetPathType() {return (int)SetHeader[1];}  // 한방향/지그자그
	void SetPathType(int i) {SetHeader[1] = (double)i;}  // 한방향/지그자그
	BOOL IsLastPause(){return (GetPathType() <= 1) ? TRUE : FALSE;}
	int GetTurnType();  // 진입방향
	void SetTurnType(int off);  // 진입방향
	void SetPunchBridgeNo(int no);
	int GetPunchBridgeNo();
  double GetCoreStepLength(){return SetHeader[3];}
  void SetCoreStep(double dist){SetHeader[3] = dist;}
	BOOL IsCutoffLast(){return (int)SetHeader[4];}  //cutoff 마지막 가공
	void SetCutoffLast(int dl){SetHeader[4] = dl;}  // 코너 In 최대 사이각
	BOOL LeadTypeArc();  
  BOOL IsCorelessCut(){return (BOOL)SetHeader[5];}
  void SetCorelessCut(BOOL bCore){SetHeader[5] = bCore;}
                                                 // 6 = cutting no
	double GetPauseLength(){return SetHeader[7];}  // 잠시멈춤 길이
	int GetFinishandNextGroup(); // 완가공 or 1차후 완가공
	void SetFinishandNextGroup(int i){SetHeader[8] = i;}  // 완가공 or 1차후 완가공
	int GetAppEdgeType(){return (int)SetHeader[9];}  // 수직 or Edge 진입
	void SetAppEdgeType(int ntype){SetHeader[9] = ntype;}  // 수직 or Edge 진입
	BOOL IsCutoffStop(){return  (int)SetHeader[10];}  // 펀치 가공전멈춤 코드 출력
	void SetCutoffStop(int ntype){SetHeader[10] = ntype;}  // 수직 or Edge 진입
	BOOL IsRetractStop(){return  (int)SetHeader[27];}  // 퇴각전  멈춤 코드 출력
	void SetRetractStop(int ntype){SetHeader[27] = ntype;}  // 수직 or Edge 진입
	double IsReturnHome(){return SetHeader[11];}           // 가공후 원점 복귀 
	void SetReturnHome(int bChk){SetHeader[11] = bChk;}
	double GetCircleMaxRad(){return SetHeader[12];}
	BOOL IsUnderCutRecover(){return (BOOL)SetHeader[12];}
	int IsSplitLayer(){return (int)SetHeader[13];}
  COLORREF GetColor(){return (COLORREF)SetHeader[14];}
  void SetColor(COLORREF col){SetHeader[14] = col;}
  double GetCoreTolerance(){return SetHeader[15];}
  double GetCirclePlusRad(){return SetHeader[16];}
  BOOL IsCutoffApp(){return (BOOL) ((int)SetHeader[17] == 1) ? TRUE : FALSE;}  // 원 두블록 가공
	void All_CutterAble(){SetHeader[18] = 0x0;}
  int GetSquareNumber(int n);
  BOOL SetRemoveCut(int no);         //SetHeader[18]
	BOOL IsSkipCut(int n);
  int GetCuttingAble(){return (int)SetHeader[18];}  // 가공 횟수 마다 가공여부 저징
  void SetCuttingAble(int n){SetHeader[18] = n;}  // 가공 횟수 마다 가공여부 저징
	void RebuildOldVersion();  //old version 재 구성
	void RebuildAppRctType();
	void RebuildCornerControl();
	void PushGridDataCoreless();
	void SetReverseTaper();

  BOOL IsApp2nd(){return (BOOL)((int)SetHeader[19] == 1) ? TRUE : FALSE;}

	int GetInOutStripMode(){return (int)SetHeader[20];} // bit 연산 0 =true  1= FALSE
	void SetInOutStripMode(int no){SetHeader[20] = no;}
	BOOL IsIncornerUnused(){return (GetInOutStripMode() & 1) ? TRUE : FALSE;}
	BOOL IsOutcornerUnused(){return (GetInOutStripMode() & 2) ? TRUE : FALSE;}
	BOOL IsStriperUnused(){return (GetInOutStripMode() & 4) ? TRUE : FALSE;}
	double GetStripIncRad(){return SetHeader[21];}
	BOOL IsCornerBreak(){return (BOOL)((int)SetHeader[22] == 1) ? TRUE : FALSE;}
	double GetLandHeight(){return SetHeader[23];}
	void SetLandHeight(double lng){SetHeader[23] = lng;}
	void SetApproachAngle(BOOL bApp){SetHeader[24] = bApp;}
	BOOL IsApproachAngle(){return (BOOL)((int)SetHeader[24] == 1) ? TRUE : FALSE;}

	double GetRemoveCornerSmallRadiusBolok(){return SetHeader[25];}
	double GetAutoOverCutLength(){return SetHeader[26];}

	void PushGridData(int idx);
	void PullGridData(int idx);
	BOOL IsOneWayCut(){return (GetPathType() == OLD_PATH_ONE_WAY) ?  TRUE : FALSE;}
	BOOL IsPunchCut(){return (GetPathType() == OLD_PATH_PUNCH) ?  TRUE : FALSE;}
	BOOL IsZigzagCut(){return ((GetPathType() != OLD_PATH_ONE_WAY) && (GetPathType() != OLD_PATH_AUTO_ONE)) ? TRUE : FALSE;}
//  Grid tHeader 조건
	CString double2Str(int no,double val);
	void SetOtherGridValue(int nRow,int nCol,double val){GridHeader[GetMachineID()][nRow][nCol] = val;}
	void SetOtherGridValue_2(int nRow,int nCol,CString val){GridHeader_2[GetMachineID()][nRow][nCol] = val;}

	void SetGridData(int mode_no,int nRow,int nCol,double val){GridHeader[mode_no][nRow][nCol] = val;}
	void SetGridData_2(int mode_no,int nRow,int nCol,CString val){GridHeader_2[mode_no][nRow][nCol] = val;}

	void SetData(int nRow,int nCol,double val){GridHeader[GetMachineID()][nRow][nCol] = val;}
	void SetData_2(int nRow,int nCol,CString val){GridHeader_2[GetMachineID()][nRow][nCol] = val;}
	void SetData_2(int nRow,int nCol,double val){GridHeader_2[GetMachineID()][nRow][nCol] = double2Str(OLD_NO_PERIOD,val);}
	CString GetData_2(int nRow,int nCol){return GridHeader_2[GetMachineID()][nRow][nCol];}

	double GetGridData(int mode_no,int nRow,int nCol){return GridHeader[mode_no][nRow][nCol];}
	CString GetGridData_2(int mode_no,int nRow,int nCol){return GridHeader_2[mode_no][nRow][nCol];}

	double GetGridValue(int nRow,int nCol){return GridHeader[GetMachineID()][nRow][nCol];}
	double GetGridValue_2(int nRow,int nCol){return _ttof(GridHeader_2[GetMachineID()][nRow][nCol]);}
	CString GetGridText_2(int nRow,int nCol){return GridHeader_2[GetMachineID()][nRow][nCol];}

	double GetOffsetAddress(int no);
	void SetOffsetAddress(int no,double dEle) {GridHeader[GetMachineID()][no][0] = dEle;}
	double GetOffClearance(int no) {return GridHeader[GetMachineID()][no][1];}
	void SetOffClearance(int no,double dEle) {GridHeader[GetMachineID()][no][1] = dEle;}
	int GetOffsetDir(int no);


	void SetOffsetValue(int n,double value){GridHeader[GetMachineID()][n][0] = value;}
	void SetOffsetDir(int no,int nOffDir) {GridHeader[GetMachineID()][no][2] =  nOffDir;}
	CString GetOffsetDirAgie(int no) {return ((int)GridHeader[GetMachineID()][no][2] == 1) ? _T("HOL") : _T("PUN");}

	double GetGridTaperAngle(int no) {return GridHeader[GetMachineID()][no][3];}
	void SetGridTaperAngle(int no,double ang) {GridHeader[GetMachineID()][no][3] = ang;}
	int GetTaperDir(int no);
	int GetGridTaperDir(int no){return (int)GridHeader[GetMachineID()][no][4];}
	void SetGridTaperDir(int no,double tap) {GridHeader[GetMachineID()][no][4] = tap;}
	BOOL IsTaperCut(int no){return ((int)GridHeader[GetMachineID()][no][4] == 0) ? FALSE : TRUE;}
	double GetFeedrate(int no) {return GridHeader[GetMachineID()][no][5];}
	void SetFeedrate(int no,double dFeed) {GridHeader[GetMachineID()][no][5] = dFeed;}
	double GetElectronic(int no) {return GridHeader[GetMachineID()][no][6];}

	void SetElectronic(int no,double dEle) {GridHeader[GetMachineID()][no][6] = dEle;}
	double GetHeight(int no) {return GridHeader[GetMachineID()][no][7];}
	void SetHeight(int no,double dEle) {GridHeader[GetMachineID()][no][7] = dEle;}

	void SetGridCutModeDir(int col,int no) {GridHeader[GetMachineID()][col][8] =  no;}
	int GetGridCutModeDir(int col) {return (int)GridHeader[GetMachineID()][col][8];}

	int GetApproachType(int no) {return (int)(GridHeader[GetMachineID()][no][9]);}
	void SetApproachType(int no,int val) {GridHeader[GetMachineID()][no][9] = val;}
//  2번째 Array
	void SetAppRadius(int no,double val) {GridHeader_2[GetMachineID()][no][0] = double2Str(OLD_NO_PERIOD,val);}

	void SetAppExtLength(int no,CString slng){GridHeader_2[GetMachineID()][no][1] = slng;}
	void SetAppExtLength(int no,double val) {GridHeader_2[GetMachineID()][no][1] = double2Str(OLD_NO_PERIOD,val);}

	double GetAppNorLength(int no) {return _ttof(GridHeader_2[GetMachineID()][no][2]);}
	void SetAppNorLength(int no,double lng){GridHeader_2[GetMachineID()][no][2] = double2Str(OLD_NO_PERIOD,lng);}
	CString GetInitial_AppCode(int no) {return GridHeader_2[GetMachineID()][no][3];}

	int IsSameProperty(int des,int src);

	void SetRetractType(int no,double val){GridHeader_2[GetMachineID()][no][4] = double2Str(OLD_NO_PERIOD,val);}
	int GetRetractType(int no){return _ttoi(GetGridData_2(GetMachineID(),no,4));}

	void SetRctRadius(int no,double val) {GridHeader_2[GetMachineID()][no][5] = double2Str(OLD_NO_PERIOD,val);}

	void SetRctExtLength(int no,double lng){GridHeader_2[GetMachineID()][no][6] = double2Str(OLD_NO_PERIOD,lng);}
	void SetRctExtLength(int no,CString slng){GridHeader_2[GetMachineID()][no][6] = slng;}
	CString GetRctExtLengthtext(int no);

	double GetRctNorLength(int no);
	void SetRctNorLength(int no,double lng){GridHeader_2[GetMachineID()][no][7] = double2Str(OLD_NO_PERIOD,lng);}

	CString GetInitial_RctCode(int no) {return GridHeader_2[GetMachineID()][no][8];}

	int GetEdgeInType(int no){return _ttoi(GetGridData_2(GetMachineID(),no,9));}
	void SetEdgeInType(int no,double val){GridHeader_2[GetMachineID()][no][9] = double2Str(OLD_NO_PERIOD,val);}
	void SetEdgeInRadius(int no,CString str){SetGridData_2(GetMachineID(),no,10,str);}
	CString GetEdgeInText(int no){return GridHeader_2[GetMachineID()][no][10];}
	double GetEdgeIn_Width(int no);
	double GetEdgeIn_Height(int no);
	double GetEdgeOut_Width(int no);
	double GetEdgeOut_Height(int no);

	int GetEdgeOutType(int no){return _ttoi(GetGridData_2(GetMachineID(),no,11));}
	void SetEdgeOutType(int no,double val){GridHeader_2[GetMachineID()][no][11] = double2Str(OLD_NO_PERIOD,val);}
	double GetEdgeOutRadius(int no){return _ttoi(GetGridData_2(GetMachineID(),no,12));}
	void SetEdgeOutRadius(int no,CString str){SetGridData_2(GetMachineID(),no,12,str);}
	CString GetEdgeOutText(int no){return GridHeader_2[GetMachineID()][no][12];}

	BOOL GetControlCornerRad(int no,double & dtol,double & drad);
	CString GetCornerRadiusControlText(int no){return GridHeader_2[GetMachineID()][no][13];}
	void SetCornerRadiusControlText(int no,CString str){GridHeader_2[GetMachineID()][no][13] = str;}

	CString GetElec2ndCondition();
	CString GetElec2ndLength();
	CString GetElec3rdCondition();
	CString GetElec3rdLength();

	void SetElec2ndCondition(CString str){GridHeader_2[GetMachineID()][0][19] = str;}
	void SetElec3rdCondition(CString str){GridHeader_2[GetMachineID()][1][19] = str;}

	void SetPunchExtLength(int nClose,double lng);

	double GetTaperAngleOne();
	int IsTaperCutOne();
	double GetTaperAngle(int no,BOOL bTpDir);
	double GetCorelessAngle(){return GetTaperAngle(0,TRUE);}


  CString GetSetString(int no){return SetString[no];}
  void SetSetString(int no,CString str){SetString[no] = str;}

  CString GetGridString(int column,int row){return GridStrRct[GetMachineID()][column][row];}
  void SetGridString(int column,int row,CString str){GridStrRct[GetMachineID()][column][row] = str;}
  CString GetGridText(int mode_id,int column,int row){return GridStrRct[mode_id][column][row];}
  void SetGridText(int mode_no,int column,int row,CString str){GridStrRct[mode_no][column][row] = str;}

  CString GetComment(){return m_strComment;}
  void SetComment(CString str){m_strComment = str;}
  CString GetMachineName(){return m_sNameMhc;}
  void SetMachineName(CString str){m_sNameMhc = str;}

//	CString GetRetractStr(int row){return GetGridText(GetMachineID(),0,row);}
	void SetRetractStr(int row,CString str){SetGridText(GetMachineID(),0,row,str);}
//	CString GetApproachStr(int row){return GetGridText(GetMachineID(),1,row);}
	void SetApproachStr(int row,CString str){SetGridText(GetMachineID(),1,row,str);}

	CString GetAppElecSecond(){return m_strElec2nd;}
	void SetAppElecSecond(CString str){m_strElec2nd = str;}
	CString GetAppElecThird(){return m_strElec3rd;}
	void SetAppElecThird(CString str){m_strElec3rd = str;}

//	double GetElecLength(int no);
	CString GetElec1stCode(int no);

	int GetPostprocessDefineID(){return m_nMach_PostDef_ID;}
	void SetPostprocessDefineID(int no){m_nMach_PostDef_ID = no;}
	void ResetPostprocessDefineID(){m_nMach_PostDef_ID = -1;}
	BOOL IsPostprocessExec(){return (GetPostprocessDefineID() == -1) ? FALSE : TRUE;}


};



#endif // !defined(AFX_WIRESETINFOR_H_OLD__61ED3625_F0C6_11D3_909E_00C026DD1A86__INCLUDED_)
