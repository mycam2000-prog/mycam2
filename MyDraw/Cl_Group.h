#pragma once
#include "stdafx.h"
#include "wiredata.h"
#include "cl_ele.h"
#include "..\\Interface\\vc\\globalarr.h"

#define No_GCode_Array 10
#define No_SQC_Array 10
#define NO_SHIFT_NOCUT 8
#define BIT_BREAK 0x80  //펀치 1차컷조건으로 가공
#define BIT_FIRST_CUT 0x40  //펀치 1차컷조건으로 가공
#define BIT_COUNT 0x3f  // 실제 가공 횟수


class CWireSetInfor;
class CDrawLinkProperty;
class CDrawLinkGroup;
class CCl_Ele;

class COffset;
class COffsetPt;
class COffsetSection;
class COffsetPolygon;
class CPolyLine;
class DRAW_EXPORT CCl_Group :	public CObject
{
public:
	CCl_Group(void);
	CCl_Group(double * pIniArr);
	CCl_Group(CCl_Group * pOrg,double * pIniArr);
	CCl_Group(CDrawLinkProperty * pGrp,double * pIniArr);
	~CCl_Group(void);

	CCl_Group * m_pNext,* m_pReverse;

private:
	unsigned int m_iType;   // 원 = 0, 폐곡선 = 1, 개곡선 = 2 , 3 = TRUESHEET
	unsigned int m_Axis;
// 헤더에 private 메서드로 추가
private:
    void SqcAddRange(unsigned __int16 start, int cnt);           // 연속 인덱스 추가
    void SqcSetBreak(int idx);                      // BIT_BREAK 세팅
    void SqcSetFirstCut(int idx, int& no);          // BIT_FIRST_CUT + NO_SHIFT 세팅
    int  SqcLastIdx() const { return (int)m_ArrSqc.GetSize() - 1; }

protected:
	int m_bIsPostFinished; // 포스트 프로세싱할때 출력 순서에서만 사용한다.
	CCl_Ele * m_pHead,* m_pTail;
	int m_FindNo[NO_SEL_MAX],m_number;  // 차수별 선택된 번호
	bool m_bDone,m_bIsSelected,m_bDirty,m_bDirtyOffset;
	CDPoint m_ptOrigin,m_ptEnd,m_ptStart,m_ptSecond,m_ptLastError;
  CWireData * m_pWireSetInfo;
	double m_dTol;  //4축가공시 원호 공차
	double m_dDistUpper,m_dDistWork,m_dDistLower;
	double m_dWireDia,m_dClerance,m_dProductThick,m_dMatrial;
	REALRECT m_Rect;

public:
	GLuint m_ngenList,m_ngenOffset,m_ngenNo;
	CPtrArray * m_pArrRapidPoint;
	CPtrArray * m_pArrIndiEle;
	CPtrArray * m_pArrOffsetEle;
	CPolyLine * m_pOffsetPoly;

public:
	BOOL isInViewableArea(VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void SetDisplayOffsetDirty(){m_bDirtyOffset = true;}
	void SetDisplayDirty(){m_bDirty = true;}
	CCl_Group * GetPre(){return this->m_pReverse;}
	CCl_Group * GetNext(){return this->m_pNext;}
	CArray <unsigned __int16,unsigned __int16 &> m_ArrSqc;
	GLuint GetNoGenList(){return m_ngenList;}
	void SetNoGenList(GLuint no){m_ngenList = no;}
	BOOL SetRepleaceRapidData(CCl_Ele * pData); 
	REALRECT * GetRect(){return &m_Rect;}
	void SetHtProduct(double ht){m_pWireSetInfo->SetHtProduct(ht);}
	double GetHtProduct(){return m_pWireSetInfo->GetHtProduct();}
	void Remove_CallList(BOOL bAll = FALSE);
	void Remove_CallList_No();
	void operator=(CCl_Group & pGrp);
	double GetTaperEndHt(){return m_pWireSetInfo->GetTaperEndHt();}
	double GetTaperHt(){return m_pWireSetInfo->GetTaperHt();}
	double GetEDMHt(){return m_pWireSetInfo->GetEDMHt();}
	CCl_Ele * ExtractAt(CCl_Ele * pCl);
	CCl_Ele * FindCLElement(int snap,VIEW * pView,int gap,CDPoint pt,CDPoint & ptPick,int nMaxGap);
	CCl_Ele * Find_App_Retract_Ele(int noCut,BOOL bApp);
	CCl_Ele * FindByLength(CCl_Ele * pStart,double lng,CDPoint & pt);
	CCl_Ele * FindByLengthReverse(CCl_Ele * pStart,double lng,CDPoint & pt);
	int FindElement(CCl_Ele * pFind);
	double GetArea(CDPoint & ptCen);
	int ReplaceSqc(int ad,int rg,int cnt);
	int IsEjectPin_CutMode();
	int GetAxis();
	void OffsetCut();
	void Make_Cylinder_4Axis();
	void Make_Taper_CylinderType();
	void SetBridgeNumberIncrease(BOOL bstart);
	BOOL CreateTaper_Cylinder(CCl_Ele * pFirst,CCl_Ele * pTail);
	CCl_Ele * AddCoreless(COffset & offset,CCl_Ele * pHead,BOOL bMinus,int color= COLOR_GRAY);
	void AddCorelessData(COffsetPolygon & apg,int color = COLOR_GRAY);
	CCl_Ele * AddCorelessElement(COffsetSection  & off,CCl_Ele * pHead,int color,COffsetPt & ptold);
	void InsertClEleCoreless(CCl_Ele * pEle);
	void SortLengthsmallToo_Indi(int no);
	CCl_Ele * AddCorelessGroup(int no,COffset & offset,CCl_Ele * pHead,BOOL bMinus,int color= COLOR_GRAY);
	void AddCorelessApproach(int no_grp,int old_parent,COffset & offset,CCl_Ele * pHead,COffsetPt old_pt);
	void AddCorelessPolygon(COffsetPolygon  & off,CCl_Ele * pHead,int color,COffsetPt & ptold);
	CCl_Ele * CreateHeadElementAngle(int no,double ang ,double & reang,CDPoint & ptInt);
	//	CCl_Ele * FindCLElementIndi(CDPoint pt,int &iEleNo,int & noCut,BOOL &bPre);
//	CCl_Ele * FindCLElementIndiView(CDPoint pt,int &iEleNo,int & noCut,BOOL &bPre);
	void ChangeMoveProperty(int sqc,bool reset=true);  // sqc = bit
	void Offset(CCl_Ele * pStart,int dir,double lng_off);
	void OffsetBridge(int nAxis,CCl_Ele * pStart,CCl_Ele * pEnd,int dir,double lng_off);
	void OffsetNC();
	void Offset_Local_Area(int noCut,CCl_Ele * p1st,CCl_Ele * p2nd,double lng_off,BOOL bAll = TRUE);
	void ClearAll_EleSel();
	void ClearAll_EleSel_Base();
	void AddRapid(int no,CCl_Ele * pEle);
	CCl_Ele * FindMiddleElement(CCl_Ele * pFirst,double lng ,CDPoint ptStart,CDPoint & outPt);
	void DrawRect(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL ZoomExtend(VIEW * pView,CDPoint & pt1,CDPoint & pt2);
	BOOL RemovePauseElement(int noCut);
	BOOL RemoveAllPauseElement();
	void SetCutStringSequence(CString stSqc,BOOL bLeave);
	void SetCutSequence(int mode,CString stSqc,BOOL bLeave);
	void SetRectRotate(CDPoint ptCen,double ang);
	void SetRect();
	void SetRectWater();
	void SetRectRapid();
	void CreateCircleAdd_Wen_CCW(int nowen,int count,CCl_Ele * pEleOrg,CCl_Ele * pHeadEle,double angStart,int color,double angExdRct);
	void CreateCircleAdd_Wen_CW(int nowen,int count,CCl_Ele * pEleOrg,CCl_Ele * pHeadEle,double angStart,int color,double angExdRct);
	void CreateCircleCut(int count);
	double GetTotalLengthAt(int type,int cutno);
	double GetTotalLength(int type,int cutno);
	int GetNumber(){return m_number;}
	void SetNumber(int no){m_number = no;}
	bool Extract();
	void Insert(CCl_Group * pNext);
	bool IsSqc_Break(int no);
	int GetAtCut_No(int no);
	void RedefineOldVer();

	int GetCutSizeReal();
	void Punch_Join_RebuildPath();
	void Punch_Join_Append(CCl_Ele * pStart,CCl_Ele * pEnd);
	short int GetCutSize(){return m_pWireSetInfo->GetCuttingNo();}
	BOOL Is4AxisCut(){return (GetAxis() == AXIS_4) ?  TRUE : FALSE;}
	void SetWater_In_Out(int inout);
	BOOL IsWaterCut_In();
	void SetCutType(int type);
	int GetCutType();
	int GetPathType(){return m_pWireSetInfo->GetPathType();}
	bool SetEjectPin_Condition();
	void CheckStartPoint_In_Element();
	int GetBreak_Post_Position(int noBrg);
	int GetNo_PostprocessEle(int no);
	CCl_Ele * GetPostprocessEle(int no,int cnt=0);
	BOOL IsPunchAddBridgeCut(int no);
	BOOL PLine2CL(CPolyLine * pLine,CDPoint * ptStart,CDPoint * ptSelect);
	BOOL RepleacePLine2CL(CPolyLine * pLine,CDPoint * ptStart,CDPoint * ptSelect);
	void OriginData2PolyLine(CPolyLine * pLine);
	void WaterReposition(CDPoint *pt); 
	void ReverseClEleIndiAll();
	CCl_Ele * ReverseCutOff(CCl_Ele * pHead,CCl_Ele * pTail);
	CCl_Ele * ReverseClEleIndi(int no,CCl_Ele * pHead,CCl_Ele * pTail);
	CCl_Ele * ReverseClEleIndiAt(int no,int noCnd);
	CCl_Ele * ReverseClEleIndiAt_Origin(int noCnd,CCl_Ele * pHead,CCl_Ele * pTail);
	void AppendReturnHome(int no);
	void CreateNextCondition(int no=1);
	void CreateSecondCondition(int cnt,int bt,double lng,CCl_Ele * pTarget,CString str,BOOL bForward);
	void SetPausePosition(double lngstop);
	void CheckSmallRadius(int no);
	CCl_Ele * CheckUnderCut();
	BOOL ChangePropertyByColor(int nCol);
	BOOL ChangeOffsetByColor(int nCol);
	double StripRad(CCl_Ele * pCur,int nDir,double rad,double dtol);
	void SetGroupInOut(int count,CDPoint ptStart,CDPoint * ptEnd=NULL);
	CCl_Ele * CreateHeadElement(double lng,double & relng,CDPoint & ptTail);
	CCl_Ele * CreateTailPoint(double lng,CDPoint & npt);
	void CreateIndiGroup(int no,CCl_Ele * pHele,int noHead,CDPoint hPt,CCl_Ele * pTail,int noTail,CDPoint tPt,CDPoint ptStart,int noin,int noout);
	CCl_Ele * CreateAppExtend(int noCut,CCl_Ele * pHead,CCl_Ele * pEle,CDPoint & hPt,int noHead);
	CCl_Ele * CreateOverCut(int no,int color,CCl_Ele * pHeadEle,CCl_Ele * pTail,CDPoint tPt,CCl_Ele * pEnd);
	CCl_Ele * SetLeadInOut(int no);
	void SetLeadInOut_Open(int no);
	CCl_Ele * GetApproachVerticalty(int no,CCl_Ele * pOrg,CCl_Ele * pNext);
	CCl_Ele * SetRetractVerticalty(int no);
	CCl_Ele *  CreateLeadFillet(int no);
	CCl_Ele *  CreateLeadAppFillet(int noCut);
	CCl_Ele *  CreateLeadRctFillet(int noCut);
	void MakeAppBridgeType(int no,int dir,CCl_Ele * pOrg,CCl_Ele * p1st);
	void MakeRetractBridgeType(int no,int dir,CCl_Ele * pOrg,CCl_Ele * p1st);
	CCl_Ele * SetApproachArc(int no,CDPoint ptStart,CCl_Ele * pOrg,CCl_Ele * pNext,int nType = 1);
	CCl_Ele * SetApproachArcHalf(int no,CDPoint ptStart,CCl_Ele * pOrg,CCl_Ele * pNext);
	CCl_Ele * SetRetractArc(int no,CDPoint ptLast,CCl_Ele * pClTail,CCl_Ele * pClDiaOff);
	CCl_Ele * SetApproachAirHoleType_0(int dir,double rad,double srad,
										CDPoint ptOrg , CCl_Ele * p1st , CCl_Ele * p2nd , double lngIn);
	CCl_Ele * SetRetractAirHoleType_0(int dir,double rad,double srad,
										CDPoint ptOrg , CCl_Ele * p1st , CCl_Ele * p2nd , double lngIn,BOOL rvs = 0);
	CCl_Ele * CCl_Group::SetApproachAirHoleType_2(int dir,double rad,double srad,
										CDPoint ptPre,CCl_Ele * pOrg,CCl_Ele * pNext);

	void SetCondition(CWireSetInfor * Info );
	void SetCondition(CWireData * Info );
	CWireData * GetCondition(){return m_pWireSetInfo;}
	void SetMachinePath(VIEW * pView,HDC hdc);


///////////////////Laser
	void SetBlanking();
	void SetLeadInOut_Waterjet(int no);
	void GetRectTranslate(CDPoint & lb,CDPoint &rt);
	BOOL CreateAll_Condition_Waterjet(BOOL bReplc = TRUE , CDPoint * ptPick = NULL);
	CCl_Ele * GetApproachCorner(int no,CCl_Ele * pApp,CCl_Ele * pOrg,CCl_Ele * pNext);
	CCl_Ele * GetApproachVerticaltyWater(int no,CCl_Ele * pOrg,CCl_Ele * pNext);
	CCl_Ele * SetRetractVerticaltyWater(int no,CCl_Ele * pTail = NULL);
	BOOL IsRectIn(CCl_Group * pGrpTar,CDPoint * ptMove,CDPoint * ptBase,double ang);
	BOOL IsRectInStartPoint(CCl_Group * pGrpTar);
	BOOL IsIn_XAxis(CDPoint v,CDPoint & ptNear,int & vec_x,int & vec_y);
	CPolyLine * GetProductOffsetPoly(){return m_pOffsetPoly;}
	void OffsetCut(CPolyLine *pLine,BOOL bHole,int no,double dofflng,double dstep,double dmargin,double dDia);
	void AddBoundary2Polyline(CPolyLine *pPolyLine,COffset & offset,int color);
	double GetOffset_Margin(){return m_dTol;}
	void SetOffset_Margin(double tol){m_dTol = tol;}
///////////////////////
	CDPoint GetLastErrorPoint(){return m_ptLastError;}
	void SetLastErrorPoint(CDPoint pt){m_ptLastError = pt;}
	void ReplaceStrriperCornerIndi(int noCut);
	void ReverseClEle();
	void ReplaceEdgeApproach(CDPoint * pt);
	BOOL ChangeCondition();
	BOOL CreateAll_Condition(int nFix = 1 , CDPoint * ptPick = NULL);
	BOOL CornerFillet(int ii);
	void PutElement2Str(int no,CString str, double angMin, double angMax,int insNo);
	BOOL CreateEdgeControl(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double rad,double srad,double angMin,double angMax);
	BOOL InsertCornerPerpendicular(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double rad,double srad,double angMin,double angMax);
	BOOL CreateCornerFillet(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double rad,double srad,double angMin,double angMax);
	BOOL CreateCornerTryAngle(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double dWidth,double lngExt,double angMin,double angMax);
	BOOL CreateCornerRepleace(CCl_Ele * pFirst,CCl_Ele * pTail);
	BOOL CreateCornerRectangle(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double dWidth,double lngExt,double angMin,double angMax);
	BOOL CreateCornerRectangle45(CCl_Ele * pFirst,CCl_Ele * pTail,int dir,double dWidth,double lngExt,double angMin,double angMax);
	void ReBuildBridge_Remain(CCl_Ele * pHead,double ext,double nor);

	void Scale(CDPoint ptbase,double sx,double sy);
	void Rotate(double mx,double my,double ang,BOOL bOrigin);
	void Move(double mx,double my,BOOL bOrigin);
	void MoveOrogin(double mx,double my,BOOL bStart = FALSE);
	void Add(CCl_Ele * pEle);
	void AddTail(CCl_Ele * pEle,double x,double y);
	BOOL InsertAfter(CCl_Ele * pBase,CCl_Ele * pAdd);
	void AddCPtrArray(CPtrArray * pArr);
	void AddPolyLine(CPolyLine * pPoly);
	void RemoveAll_Offset_Array(BOOL bCreate);
	void RemoveAll_Indi(bool bRapid = true);
	void RemoveAt(CCl_Ele * pDel);
	void RemoveAt2End(CCl_Ele * pDel);
	void RemoveAt_Indi(int no);
	BOOL RemoveAtRapid(unsigned int cnt,CDPoint ptPick);
	int GetSizeIndi(int noCut);
	int Cl2CutNo(CCl_Ele ** pArr);
	CCl_Ele * GetLastIndi(int noCut);
	CCl_Ele * GetAt(int n);
	CCl_Ele * GetTail();
	CCl_Ele * GetAtIndi(int noCut,int cnt);
	CCl_Ele * GetAtBridge(int noCut,int cnt = 0);
	CCl_Ele * GetAtApproach(int noCut);
	int GetAtIndiCount(int noCut,CCl_Ele * pSel);
	CCl_Ele * GetAtIndiView(int noCut,int cnt);
	BOOL FindRect(CDPoint ptMin,CDPoint ptMax,UINT nFlags);
	CCl_Ele * FindItemIndi(int no,int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol);
	int FindBridge(VIEW * pView,CDPoint point);
	CCl_Ele * FindItemIndiNear(int no,CDPoint point,CDPoint & ptaround,double & tol);

	int FindPunchBridge(int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle);
	CCl_Ele * FindItemThread(VIEW * pView,double gap,CDPoint point,CDPoint & ptaround,CDPoint * ptBase);
	CCl_Ele * FindItem(int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle);
	CCl_Ele * FindItemNear(CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle);
	CCl_Ele * FindItemNearOrigin(CDPoint point,CDPoint & ptaround,double & tol);
	int FindItemOrigin(int SnapM, int ItemM,VIEW * pView,CDPoint point,CDPoint & ptaround,double & tol,CCl_Ele ** pArrEle);
	bool IsCloseFirstElement(int no);
	int FindRapidPoint(int SnapM, int ItemM,VIEW * pView, CDPoint point,CDPoint ptLink,CCl_Ele ** pArrEle);
	int NoFindHeadEle(CCl_Ele * pHead);
	int NoFindEle(CCl_Ele * pFind);

	double GetLength();
	CDPoint GetPosition(double lng);
	double GetLengthIndi(int mode,int no);
	int GetSizeRapidPoint(){return m_pArrRapidPoint->GetSize();}
	int GetSizeOffsetEle(){return m_pArrOffsetEle->GetSize();}
	void SetHomeStartPoint(CDPoint pt);
	void SetHomeEndPoint(CDPoint pt){m_ptEnd = pt;}
	void Initial(double * pIniArr);
	int GetColor(){return m_pWireSetInfo->GetColor();}
	void SetColor(int no){m_pWireSetInfo->SetColor(no);}
	COLORREF GetColorRGB();  

	unsigned int GetSize();
	CCl_Ele * GetHead();
	bool Make4Axis(CCl_Group * pUV,double tol,BOOL bSamePosi);
	void SetAxis(int axis);
	void AddData(CDrawLinkGroup * pGroup,BOOL bSetColor=FALSE);
	void Serialize(CArchive& ar);
	void SetSelected(bool bok);
	bool IsSelected(){return m_bIsSelected;}
	void UnSelected(){m_bIsSelected = false;}
	void ClearSelect();
	CString GetConditionName(){return m_pWireSetInfo->GetFileName();}
	void SetConditionName(CString str){m_pWireSetInfo->SetFileName(str);}
	CDPoint GetHomeStartPoint(){return m_ptOrigin;}
	CDPoint GetHomeEndPoint(){return m_ptEnd;}
	CDPoint GetStartPoint();
	void SetStartPoint(CDPoint pt);
	void Hidden(VIEW * pView, HDC hdc);

	void RenderTessUpDownFace(int no,CCl_Ele * pStart);
	void RenderUpDownCaps(CCl_Ele * pHead,COLORREF col);
	void RenderPierceBox(CCl_Ele * pHead,COLORREF capCol,COLORREF wallCol);
	void glDefineDisplay(HDC hdc, HGLRC hRC,VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void CallSequenceList();
	void DefineDisplay(double scale=1,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	int DisplayHidden(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayNo(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayString(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayEjectAngle(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	int DisplaySub(int no,VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void OnPrintText(CDC* pDC, CPrintInfo* pInfo, COLORREF col,CDPoint pt, REALRECT * rect,CString str,double dFSize,int PenWidth);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,int nColor,int penwidth);
	void DisplayOffset(VIEW * pView,int mode = 1);
	void DisplayNumber(VIEW * pView,int no);
	void DisplayPunchBirdge(VIEW * pView,int no);
	void SetUVElement(bool bInt=true);
	void SetUVElement_4Axis(double ht);
	void JoinUVElement();
	void glBlinking(HDC hdc, HGLRC hRC);
	void glBlinking_Indi(HDC hdc, HGLRC hRC,VIEW * pVIEW,COLORREF colref,CCl_Ele * pHead);
	void glBlinking_Indi(HDC hdc, HGLRC hRC,VIEW * pVIEW,int no,COLORREF colref);
	void WriteBitmap(VIEW * pView, CDC * pDC, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotRapidLine(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, CPtrArray * pArr,CDPoint pt1,CDPoint pt2);

	void PlotRapidLine(VIEW * pView, COLORREF rgbcolor, CPtrArray * pArr,CDPoint pt1,CDPoint pt2);
	void PlotEntity(VIEW * pView, HDC hdc,int color=COLOR_MYSELF, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PrintMessage(HWND hwnd,int mode,int wint);
	void PrintMessageIndiData(HWND hwnd,int mode,int wint);
	void DrawDiaCompasation(CCl_Ele * pEle,VIEW * pView,HDC hdc);
	double GetTolerance(){return m_dTol;}
	void SetTolerance(double tol);
	CDPoint GetStartPoint_Indi(int no);
	CDPoint GetEndPoint_Indi(int no);
	double GetElec1stLength(int no);
	CString GetElec1stCode(int no);
	BOOL IsAutoCut(){return m_pWireSetInfo->GetPathType() >= PATH_AUTO_ONE ? TRUE : FALSE;}
	BOOL IsPunchCut(){return m_pWireSetInfo->GetPathType() == PATH_PUNCH ? TRUE : FALSE;}
	int GetPostCount(int no);
	void SetPostCount(int no);
	BOOL IsMarkingCut();
	void SetDone(bool bDone = true){m_bDone = bDone;}
	bool IsDone(){return (m_bDone == true) ?  true : false;}
	CCl_Ele * OnLength(CDPoint pt,double & lng);

	DECLARE_SERIAL(CCl_Group)

};

