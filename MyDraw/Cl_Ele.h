#pragma once

// CCl_Ele 명령 대상입니다.
#include "Draw.h"
#include "Line.h"
#include "Arc.h"
#include "wireSetInfor.h"
#include <vector>

#define NO_GCODE_GGROUP 10
typedef struct tag_CLSTYLE {
	UINT Type;   
	TCHAR strMisc[MAX_MACHINE_NO][SIZE_DOUBLE_CHAR];  //두 배열 사이즈 같아야 한다
	TCHAR strCommand[MAX_MACHINE_NO][SIZE_DOUBLE_CHAR];
	unsigned short G_Code[NO_GCODE_GGROUP];
	double TaperAngle;//,ZvalueMove,Height,Spindle;

	double Feedrate[MAX_MACHINE_NO];
	double EDMCond[MAX_MACHINE_NO];
	double Address[MAX_MACHINE_NO];
	double OffClearance[MAX_MACHINE_NO];
} CLSTYLE, *PCLSTYLE;


#define INNER_CEN_PERCENT 0
#define OUTTER_CEN_PERCENT 0

#define MOVE_LINE_RAPID 0
#define MOVE_LINE 1
#define MOVE_ARC_CW 2
#define MOVE_ARC_CCW 3
#define MOVE_SPLINE 4
#define MOVE_PLINE 5
#define MOVE_LWPLINE 6

#define TYPE_CORELESS_APP 8
#define TYPE_JOIN 4
#define TYPE_APPROACH 2
#define TYPE_RETRACT 1
//G_Code laber
#define NO_ARR_MOVE  0
#define NO_ARR_DIA_COM  1
#define NO_ARR_PAUSE  2
#define NO_WIRE_BREAK  3
#define NO_ARR_DIR_TAP  4
#define NO_ARR_UNKNOW_5 5
#define NO_ARR_IS_APP  7
#define NO_ARR_4AXIS  8

#define CODE_DIR_COM_CANCEL 40
#define CODE_DIR_COM_LEFT CODE_DIR_COM_CANCEL + 1
#define CODE_DIR_COM_RIGHT CODE_DIR_COM_CANCEL + 2

#define CODE_DIR_TAPER_OFF 50
#define CODE_DIR_TAP_LEFT CODE_DIR_TAPER_OFF + 1
#define CODE_DIR_TAP_RIGHT CODE_DIR_TAPER_OFF + 2

#define COLOR_UNDEL_OMOK 1
#define COLOR_ROUND COLOR_RED
#define COLOR_CUTOFF COLOR_YELLOW
#define COLOR_REST COLOR_MAGENTA
#define COLOR_STRIP 241
#define COLOR_APP_ROUND 20
#define COLOR_4AXIS 161
#define COLOR_TAPER_CYLINDER COLOR_RED
#define REST_COLOR COLOR_MAGENTA

#define STR_STOP_NONE 0
#define STR_STOP_PAUSE 1
#define STR_STOP_RETRACT 2
#define STR_WIRE_BREAK 4
#define STR_WIRE_THREAD 8
#define STR_WIRE_BREAK_TAIL 0x10

// cltype
#define INSERT_APP_NONE 0
#define INSERT_APP_ROUND 1
#define INSERT_APP_AIRHOLE 2
#define INSERT_OMOK_AIRHOLE 3
#define INSERT_STOP_PAUSE 4
#define INSERT_STRIP_ARC 5
#define INSERT_FRONT_HOLE 6
#define INSERT_BACK_HOLE 7
#define INSERT_TAPER_CYLINDER 8
#define INSERT_2ND_ELE 9
#define INSERT_3RD_ELE 10

#define MODE_PROPERTY_ONLY 0
#define MODE_PROPERTY_BOTH 1
#define MODE_PROPERTY_NONE 2
#define MODE_PROPERTY_BOTH_NOTCOLOR 3
#define MODE_PROPERTY_BOTH_CLEAR_STR 4
#define MODE_PROPERTY_EDM 5

#define OFFSET_ZERO 0.
#define SHARE_MISC 10
class CWireSetInfor;
class CWireData;
class DRAW_EXPORT CCl_Ele : public CObject
{
public:
	CCl_Ele();
	CCl_Ele(CDPoint pt);
	CCl_Ele(CCl_Ele * pEle,CDPoint pt1,CDPoint pt2);
	CCl_Ele(CCl_Ele * pEle,double lng,bool bStart);
	CCl_Ele(CDraw * pDraw,bool bReverse = false);
	CCl_Ele(CArc * pArc);//lwpolyline에서만 사용
	CCl_Ele(CLine * pLine);//lwpolyline에서만 사용
	CCl_Ele(CCl_Ele * pEle);
	CCl_Ele(CDraw * pDraw,CDPoint pt,bool bstart = true);
	CCl_Ele(CDPoint pt1,CDPoint pt2);
	CCl_Ele(REALPOINT * pt1,REALPOINT * pt2);
	CCl_Ele(CDraw * pDraw,CDPoint pt1,CDPoint pt2);
	CCl_Ele(int gcode,int col,CDPoint ptCen,double rad,CDPoint pts,CDPoint pte);
	CCl_Ele(short gcode,int col,CDPoint ptCen, double radius, double sa,double ea);
	CCl_Ele(CCl_Ele * pSrc,int col,CDPoint ptCen,double rad,CDPoint pts,CDPoint pte);
	~CCl_Ele();
protected:
	CLSTYLE * m_Property;
	bool m_bSel;
//	CString m_strComment,m_strMisc;

public:
	CCl_Ele * m_pNext, * m_pReverse;
	CDraw *m_pEle,* m_pEle4Axis, * m_pEleXY, * m_pEleUV;
public:
	UINT AddVertex(int type,UINT size,CPtrArray * parr);
	UINT AddVertex4(int type,UINT size,CPtrArray * parr);
	static void SetFill4Axis(bool b);	// fill ruled surface only during NC trace
	static bool IsFill4Axis();
	static void SetShade4Axis(bool b);	// F3: shading + hidden-surface on/off
	static bool IsShade4Axis();
	void Duplicate(CCl_Ele * pCl);
	CCl_Ele * GetTail();
	CCl_Ele * GetRetract();
	double GetTolerance(int b2axis,double tol);
	void Add4Axis(CCl_Ele * pEle,double tol);
	void Add4Axis(CDPoint pt1,CDPoint pt2);
	void Add4Axis(CDPoint pt1);
	BOOL Str2Condition(LPTSTR strWrite);
	CCl_Ele * AddCircle(double rad,double ang,bool bFront);
	CCl_Ele * AddCircle4(double rad,double ang,bool bFront);
	void SetData(CDraw * pDraw){m_pEle = pDraw;}
	CCl_Ele * Put(CDPoint pt,CDPoint pt4,BOOL bStart,BOOL bLine,int axis);
	CCl_Ele * Put(double lng,BOOL bStart,BOOL bLine,int axis);
	void Repleace(CDPoint pt,BOOL bStart,int axis = AXIS_2);
	void RepleaceOne(CDPoint pt,BOOL bStart,int axis = AXIS_2);
	void SetElement(CDraw * pDraw);
	void SetElement4(CDraw * pDraw);
	void SetGcodeArr(int i,int no);
	void Init_CLProperty(PCLSTYLE pPro=NULL);
	void CopyStyle(CLSTYLE * pStyle);
	void CopyProperty(CCl_Ele * pCl);
	void ClearMiscString(BOOL bAll = TRUE);
	void ResetData(int gcode,int col,CDPoint ptCen,double rad,CDPoint pts,CDPoint pte);
	bool Offset4(double lng,CDPoint & pts,CDPoint & pte);
	bool Offset(double lng,CDPoint & pts,CDPoint & pte);
	UINT GetSize();
	CDraw * Offset(double lng);
	CDraw * OffsetAbs(double lng);
	CDraw * OffsetTaper(double lng);
	BOOL Fillet_Replace(CCl_Ele * pNext,CCl_Ele * pReplace,int color,double rad ,int mode = 0);
	CCl_Ele * CircleQuart(CCl_Ele * pNext,int color,double rad,int nDir,double angMin,double angMax,BOOL bCheck = TRUE);
	CCl_Ele * CircleQuadrant_3(CCl_Ele * pNext,int color,double rad,int nDir,double angMin,double angMax,BOOL bCheck = TRUE);
	CCl_Ele * Fillet(CCl_Ele * pNext,int color,double rad,int nDir,double angMin,double angMax,BOOL bCheck = TRUE);
	BOOL EdgeUnderCut_Type_Line(CCl_Ele * pNext,double rad,double lngin,CDPoint & ptCen,CDPoint & pt1,CDPoint & pt2);
	BOOL EdgeUnderCut_Type_Arc(CCl_Ele * pNext,double rad,double lngin,CDPoint & ptCen,CDPoint & pt1,CDPoint & pt2,bool bptpick = true);
	BOOL EdgeUnderCut_Type_PLine(CCl_Ele * pNext,double rad,double lngin,CDPoint & ptCen,CDPoint & pt1,CDPoint & pt2);
	CCl_Ele * EdgeUnderCut_Hole(CCl_Ele * pNext,int color,double rad,int nDir,double angMin,double angMax,double lngIn,BOOL bCheck = TRUE);
	CCl_Ele * Triangle(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewEle);
	CCl_Ele * RectanglePick(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewEle,BOOL bFirst);
	CCl_Ele * Rectangle(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewEle);
	CCl_Ele * Rectangle45(CCl_Ele * pNext,int color,int nDir,double dWidth,double lngExt,double angMin,double angMax,CCl_Ele ** pNewEle);
	CCl_Ele * FindByLength(double lng,CDPoint & pt,BOOL bForward);
	void Set_Z_Position(double z);
	void Rotate(double cx,double cy,double ang);
	void MoveAbs(CDPoint pt);
	void Move(double mx,double my,double mz=0);
	void MoveXY(double mx,double my,double mz=0);
	void MoveUV(double mx,double my,double mz=0);
	bool IsSelected(){return m_bSel;}
	void  SetSelect(bool bsel);
	void ReverseProperty();
	void DeleteElement();
	void ReplaceElement(CDraw * pEle);
	void RemoveElement();
	CDPoint GetPointLength(double lng,BOOL bstart,int axis = AXIS_2);

	CCl_Ele * CreateBetweenAng(double lng,CCl_Ele * p2nd,CCl_Ele * p3rd,BOOL bRevers = FALSE);
	CCl_Ele * CreateBetweenAng(double lng,CCl_Ele * p2nd,BOOL bRevers);
	CDPoint GetBetweenPoint(double lng,CCl_Ele * p2nd,BOOL bRevers);
	void	ResetCondition();
	CLSTYLE * GetProperty(){return m_Property;}
	double GetOffsetData(int no=0){return m_Property->Address[no];}
	BOOL IsTaperCut(){return m_Property->TaperAngle == 0 ? FALSE : TRUE;}
	CDPoint Intersect(CCl_Ele * pEle ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	CDPoint Intersect(CDraw * pEle ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	CDPoint Intersect(CCl_Ele * pEle ,CDPoint ptPick, BOOL bNear);
	BOOL IsPtOn(CDPoint v);
	BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng);
  double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	double GetTaperAngle(){return /*(GetDirTaper() == CODE_DIR_TAPER_OFF) ? 0 : */m_Property->TaperAngle;}
	void SetTaperAngle(double ang,BOOL abs = FALSE);

	double GetFeedrate(int no){return m_Property->Feedrate[no];}
	void SetFeedrates(double feed);
	void SetFeedratesSingle(int nomach,double feed){m_Property->Feedrate[nomach] = feed;}
	double GetOffClearance(int no);
	void SetOffClearance(double cle);
	double GetEDMCondition(int no){return m_Property->EDMCond[no];}
	void SetEDMCondition(double edm);
	void SetEDMConditionSingle(int nomach,double edm);
	double GetDiaAddress(int no){return m_Property->Address[no];}
	void SetDiaAddress(double add);
	void SetDiaAddressSingle(int nomach,double add){m_Property->Address[nomach] = add;}
	void SetChangeConditionAfter(double base,double edm,double feed,double add,double ang);

	int GetDiaCompensation(){return m_Property->G_Code[NO_ARR_DIA_COM];}

	unsigned short IsPause();
	unsigned short GetPause(){return IsPause();}
	void SetPause(unsigned short i);
	bool IsPauseFront();
	void SetPauseFront(bool frt);

	bool Is4Axis();
	void SetDiaCompensation(int no,BOOL bStart=FALSE);
	void SetDiaComCancel(int no,BOOL bStart=FALSE);
	void SetDiaComCancelOnly(int no);
	int GetDirTaper(){return m_Property->G_Code[NO_ARR_DIR_TAP];}
	void SetDirTaper(int no);

	void SetProperty(int mode,CString str);
	void SetProperty(int no,int diacom,int movetype,int dirtap,double offadd,double feed,double edm,double ang,CWireData * pWinfor=NULL);
	void SetProperty(int no,CWireData * pWinfor,int col = -1);
	void SetProperty(CCl_Ele * pEle,int mode = MODE_PROPERTY_BOTH);
	void SetPropertyCutInfo(int no,CWireData * pWinfor);
	void SetProperty_Until_End(int no,CWireData * pWinfor,int col = -1);
	void FirstProperty(int no,CWireData * pWinfor,BOOL bOrigin);
	void SetProperty_PauseStr(CWireData * pWinfor,CCl_Ele * pLast = NULL);
	void RepleaceDiaCompensation(UINT col,unsigned short dcom,CCl_Ele * pLast = NULL);
	void SetApproachCondition(int no,int col,CWireData * pWinfor,BOOL bCode = FALSE);
	void SetRetractCondition(int no,int col,CWireData * pWinfor,BOOL bCode = FALSE);

	void SetShareData(int no,int mode,CWireData  * pData);
	void StoreNCString(CString * pstr);
	CString GetNCString();
	void SetMiscString(PVOID str,int no=0);
	BOOL IsMiscStringEmpty();
	CString GetMiscString(int no=0);
	CString GetMiscFrontString(int no=0);
	CString GetMiscBackString(int no=0);
	void SetCommendString(PVOID pd,int no=0,bool bAll=false);
	CString GetCommendString(int no=0);

	double BetweenAngWire(double a1, double a2);
	double GetAngle4(BOOL bForward=TRUE);
	double GetAngle(BOOL bForward=TRUE);
	double GetAngleArc(BOOL bForward=TRUE);
	double GetPreviouseEleAngle(CDPoint ptLast);
	double GetAngle(BOOL bStart, CDPoint ptLast);
	double GetArcAngle(CDPoint ptLast,int nAxis);
	double GetBetweenAngle(CCl_Ele * pElenext);
	CDPoint GetExtendPoint(double dlng, CDPoint ptLast,BOOL bForward);
	void GetInforPrintMessage(HWND hwnd,CDPoint * ptOrg,BOOL bEntity = TRUE);
	void PrintMessageTrace(HWND hwnd,CDPoint * ptOrg,BOOL bEntity = TRUE);
	void PrintMessageTrace_Alone(HWND hwnd,CDPoint * ptOrg,BOOL bEntity = TRUE);
	CString PrintMessage(HWND hwnd,bool bshow = false);
	BOOL Reverse();
	BOOL ReverseAll();
	void ExchangePathProperty();
	unsigned short GetMoveType();
	unsigned short GetMoveType4();
	void SwapArcElement();
	void  SetLine2RapidType(unsigned short gmove);  // 포스트 프로세서에서 bapp = diacom 진입
	void  SetMoveCode(unsigned short gmove);
	void  SetMoveType(unsigned short gmove=MOVE_LINE_RAPID,BOOL bApp = FALSE);  // 포스트 프로세서에서 bapp = diacom 진입
	void SetMoveRapidType();
	void  SetMoveType4(unsigned short gmove);  // 포스트 프로세서에서 bapp = diacom 진입
	void SetApproachType(int bApp = 0);
	int GetApproachType();
	BOOL IsRetractType();
	BOOL IsApproachType();
	BOOL IsApproach();
	BOOL IsRetract();

///////////////////////
// readncdata
	unsigned short GetSequenceNo_ReadNc(){return m_Property->G_Code[NO_ARR_UNKNOW_5];}  
	void SetSequenceNo_ReadNc(unsigned short no){m_Property->G_Code[NO_ARR_UNKNOW_5] = no;}  
	BOOL IsInMoveCode(){return (BOOL)m_Property->G_Code[NO_ARR_PAUSE];}  
	void SetInMoveCode(unsigned short no){m_Property->G_Code[NO_ARR_PAUSE] = no;}  
/////////////////////////	

	double GetUnKnow_5(){return (double)m_Property->G_Code[NO_ARR_UNKNOW_5];}  
	double GetGcodeArr(int no){return m_Property->G_Code[no];}
	void SetXYPoint(CDPoint pt,BOOL btail = TRUE);
	void SetXYPoint4(CDPoint pt,BOOL btail = TRUE);
	void SetXYPoint(REALPOINT * pt,BOOL btail = TRUE);
	void SetXYPoint4(REALPOINT * pt,BOOL btail = TRUE);
	void SetCenterPoint(CDPoint pts,CDPoint pte);
	void SetRadius(double rad,int nAxis = AXIS_2);
	double GetRadius(int nAxis = AXIS_2);
	double GetRadius4();

	BOOL IsElement_4Axis();
	bool IsStartPoint(CDPoint pt);
	CDPoint GetNearPoint(CDPoint pt);
	bool IsGetPoint(BOOL bDirForward,CDPoint ptLast,double &lng, CDPoint & ptOn);
	CDPoint GetPoint(CDraw * pEle,CDPoint ptLast,double lng, BOOL bDirForward = TRUE);
	CDPoint GetPoint(CDPoint ptLast,double lng, BOOL bDirForward = TRUE);
	CDPoint GetPoint4(CDPoint ptLast,double lng, BOOL bDirForward = TRUE);
	BOOL GetSearchPoint(CDPoint ptLast,double lng, BOOL bDirForward);
	CDPoint GetPoint(BOOL bStart = TRUE);
	CDPoint GetXYPoint(BOOL bTail = TRUE);
	CDPoint GetXYPoint4(BOOL bTail = TRUE);
	CDPoint GetCenterPoint(){return m_pEle->GetCenterPoint();}
	CDPoint GetCenterPoint4(){return m_pEle4Axis->GetCenterPoint();}
	double GetLengthOn(CDPoint pt);
	double GetLength(CDPoint pt,BOOL bStart = FALSE);
	double GetLength4(CDPoint pt,BOOL bStart = FALSE);
	double GetLength(){return m_pEle->GetLength();}
	double GetLengthUV(CDPoint pt){return m_pEle4Axis->GetLength();}
	double GetLengthZero(CDPoint ptLast,int nAxis=AXIS_2);
	bool Extract(bool brepos = true);
	void RemoveString();
	CCl_Ele * RemovePause();
	CCl_Ele * GetNext(){return m_pNext;}
	CCl_Ele * GetPre(){return m_pReverse;}
	void Insert(CCl_Ele * pNext,bool bEmpty = false);
	void InsertPre(CCl_Ele * pPre,bool bEmpty = false);
	CCl_Ele * InsertAt(CCl_Ele * pNext,int no=0);
	CCl_Ele * Add(CCl_Ele * pNext);
	CDraw * GetElementUV(){return m_pEleUV;}
	CDraw * GetElementXY(){return m_pEleXY;}
	CDraw * GetElement(){return m_pEle;}
	CDraw * GetElement4(){return m_pEle4Axis;}
	CDPoint FarPoint(CDPoint * pt,int & type){return m_pEle->FarPoint(pt,type);}
	CDPoint NearPoint(CDPoint * pt,int & type){return m_pEle->NearPoint(pt,type);}
//	void Add(CCl_Ele * pEle);
	int GetColor(int col = COLOR_NORMAL){return m_pEle->GetColor(col);}
	int GetColorText(){return m_pEle->GetColorText();}
	void SetColorText(int col){m_pEle->SetColorText(col);}
	int GetColorNo(){return m_pEle->GetColorNo();}
	COLORREF GetColorRGB(){return m_pEle->GetColorRGB();}
	void SetColor(int col);
	void SetColorOrigin(int col);
	int GetColorOrigin(){return m_pEle->GetColorOrigin();}
	int GetDir();
	void SetCLType(int type);
	int GetCLType();
	void ClearCLType();
	BOOL IsDisAbled();
	void SetDisAbled(int val);

	void SetBridgeSequence(int val);
	int GetBridgeSequence(); // 펀치 브릿지 순서
	void SetBridgeStartType(BOOL val);
	BOOL GetBridgeStartType(); // 0,끝점,1-시작점에서 출발
	double GetLengthToBridge(CCl_Ele * pBrg); // 펀치 끝에서 브릿지까지 거리

	void PlotArrow(VIEW * pView, HDC hdc,COLORREF col,CDPoint * pts,CDPoint * pte);
	void PlotUVLine(VIEW * pView, HDC hdc,COLORREF col,CDPoint * pts,CDPoint * pte);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	int SplitArcAndArc(CArc * pArcxy,CArc * pArcuv,double dTol,double & ang1,double & ang2);
	int SplitLineAndArc(CLine * pLine,CArc * pArc,double dTol,double & lng,double & ang);
	void DisplayText(int ntype,int no,VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayString(int ntype,int no,VIEW * pView, COLORREF rgbcolor,int cnt, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayPause(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Draw4Axis(COLORREF colorxy,COLORREF coloruv,CDPoint ptxy,CDPoint ptxyold,CDPoint ptuv,CDPoint ptuvold);
	void Draw4Axis(COLORREF colorxy,COLORREF coloruv,REALPOINT * ptxy,REALPOINT * ptxyold,REALPOINT * ptuv,REALPOINT * ptuvold);
	void Display4Axis(int no,double dtol,VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void GetSplitPoint_4Axis_Arc_Line(int size, double tol, double ang2, double di2, CArc* pXY, CLine* pUV,
		std::vector<CDPoint>& v_ptxy, std::vector<CDPoint>& v_ptuv);
	void GetSplitPoint_4Axis_Line_Arc(int size, double tol, double di2, double ang2, CLine* pXY, CArc* pUV,
		std::vector<CDPoint>& v_ptxy, std::vector<CDPoint>& v_ptuv);
	void GetSplitPoint_4Axis_Arc_Arc(int size, double tol, double ang1, double ang2, CArc* pXY, CArc* pUV,
		std::vector<CDPoint>& v_ptxy, std::vector<CDPoint>& v_ptuv);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glBlinking(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Serialize(CArchive& ar);
	DECLARE_SERIAL(CCl_Ele)
};


