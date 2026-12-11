#pragma once

#include "stdafx.h"
#include "draw.h"
#define DIR_CCW 1
#define DIR_CW 0
class DRAW_EXPORT CArc : public CDraw
{
public:

	CArc(void);
	CArc(PENTARC pArc);
	CArc(CDPoint ptCen,double rad,double angstart,double angend,int dir = DIR_CCW);
	CArc(VIEW * pView,CDPoint ptCen,double rad,double angstart,double angend,int dir = DIR_CCW);
	CArc(int col,int layer,int ltype,double wdt,CDPoint ptCen,double rad,double angstart,double angend,int dir = DIR_CCW);
	CArc(int col,int layer,CDPoint ptCen,double rad,double angstart,double angend,int dir = DIR_CCW);
	CArc(int col,int layer,int ltype,double wdt,CDPoint ptCen,double rad, CDPoint pts,CDPoint pte,int dir = DIR_CCW);
	CArc(int col,int layer,CDPoint ptCen,double rad, CDPoint pts,CDPoint pte,int dir = DIR_CCW);
	~CArc(void);

protected:
	double m_rad,m_angStart,m_angEnd;
	int m_dir;

public:
	void operator=(CDraw * pDraw);
	BOOL ApplyExtrusionArc();
	double Magnetic_FollowArc_Line(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove);
	double Magnetic_FollowArc_Arc
		(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove);
	BOOL MagneticMoveArrayLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt);
	BOOL MagneticMovePolyLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt);
	BOOL Change2Vertex(ENT_LW_VERTEX * pVertex);
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	UINT AddVertex(UINT type,CPtrArray * parr);
	UINT AddRenderVertex(CPtrList * pList);
	void DrawOffsetArrow(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor);
	void DrawOffsetArrowOn(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor);
	void Display_Matrix(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayArrow(VIEW * pView, COLORREF rgbcolor,BOOL rvs);
	void DrawFilledTriangle(CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotTrace(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity_Direct(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,   double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	int GetDir(){return m_dir;}
	BOOL IsSamePosition(CDraw * pDraw);
	BOOL IsSamePositionLaser(CDraw * pTar,CDPoint & pt1st,CDPoint & pt2nd,int & mode,double tol = ZERO_SAME);
	void SetDir(int dir) {m_dir = dir;}
	void SetRect();
	void Set(int col,int layer,CDPoint ptCen,double rad,double angstart,double angend,int dir = 1);
	void Serialize(CArchive& ar);
	CDPoint Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	int Intersection(ELEMENT * pTar,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	BOOL IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt);
	BOOL IntersectExtend(BOOL st,double ang, CDraw * pDraw ,CDPoint ptPick,CDPoint & ptint, double & lngInt);
	CDPoint IntersectTrim(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	CDPoint FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt,CDPoint * ptBase);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	BOOL FindItem(CDPoint pt,double ZoomLevel,double gap,double & min);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL isInViewableArea(VIEW * pView);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	CDraw * CopyAndRepleaceAngle(double sa,double ea,double rad = 0.);
	UINT GetShapeTypeBits();
	CString GetShapeTypeStr(){return _T("Arc");}
	CString PrintMessage(HWND hwnd,CDPoint * ptOrg);
	BOOL Extrusion(double * pExt);
	void ReverseDir();
	void SwapAngle();
	void SwapAngleOnly();
	void SwapData();
	void Set_Z_Position(double zval){m_ptOrigin.z = zval;}
	BOOL DetectRectIn(CDPoint min,CDPoint max);

	BOOL IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng);
	double GetWeightCenter(double & cx,double & cy);
	double GetBetweenAng();
	double GetBetweenAng(double ang2);
	double GetTolerance2Length(double tol);
	double GetLength();
	double GetLength(BOOL bStart,CDPoint pt);
	double GetAngleStart();
	double GetAngleEnd();
	double GetAngle(BOOL bForward = TRUE);
	double GetAngleTangent(BOOL bForward);
	double GetAngleTangentUnderCut(BOOL bForward);
	void SetAngleStart(double sa);
	void SetAngleEnd(double ea);
	void SetRadius(double rad);
	void SetAngle(double sa,double ea);
	void SetAngle(CDPoint pts,CDPoint pte);
	void SetAngle(double sa,int bstart=TRUE);
	CDraw * Fillet(CDraw * pNext,CDPoint pt1st,CDPoint pt2nd,double rad);
	int OffsetSide(CDPoint ptRef);
	int Offset(CDPoint ptBase,double OffDist,ELEMENT & ele);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	void Offset(CDPoint ptBase,double OffDist,CArc & arc);
	void Offset(CDPoint ptBase,double OffDist,double & rad);
	void OffsetSelf(CDPoint ptBase,double OffDist);
	void OffsetSelf(double OffDist);
	CDraw * Offset(double OffDist);
	int SamePtStartEnd(CDPoint pt);
	CDPoint FarPoint(CDPoint * pt, int &mode);
	CDPoint NearPoint(CDPoint * pt, int &mode);
	CDPoint BreakPoint(double lng,BOOL bst = TRUE);
	CDraw * CreateEle();
	CDraw * Create_ClEle(CDPoint pt,bool bstart=true);
	CDraw * Create_ClEle();
	BOOL Add(CDraw * pDraw,CDPoint pt);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	int IsNear_Point_StorEnd(CDPoint v);
	CDPoint GetNear_Point_StorEnd(CDPoint v,BOOL brvs = FALSE);
	CDPoint GetNearPoint(CDPoint v);
	BOOL IsPtOnCross(CDPoint pt);
	BOOL IsPtOn(CDPoint v);
	BOOL IsPtOnLineLaser(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPtCrossOn(CDPoint v);
	BOOL IsPtOnTrim(CDPoint v,double tol);
	BOOL IsPtOnTrimIn(CDPoint v,double tol);
	BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type);
	BOOL GetDirectionTool(int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptFar,CDPoint & ptEnd);  // dir 0=왼쪽 1=오른쪽으로 진행함
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Translate(double x, double y, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0,int Xmirror = 0,int Ymirror = 0);
	void Rotate(CDPoint ptCen,double ang);
	void Scale(CDPoint ptbase,double sx,double sy);
	double GetGapAngle(CDPoint pt,BOOL bStart);
	void Move(double x,double y,double z=0);
	void Move(CDPoint pt);
	CDPoint GetPointLength(double lng,BOOL bstart = TRUE);
	CDPoint GetPointSplit(double lng,double & remain,BOOL bstart = TRUE);
//	CDPoint GetPointExtend(double lng,BOOL bstart = TRUE);

	CDPoint GetPointAngle(double ang);
	CDPoint GetPointAngleInc(double ang,double & ang1);
	CDPoint GetStartPoint();
	CDPoint GetEndPoint();
	void SetPoint(CDPoint pt,BOOL start = TRUE);
	CDPoint GetPoint(BOOL start = TRUE);
	CDPoint GetMiddlePoint();
	double GetRadius();
	void Duplicate(CDraw * pDraw);
	void Duplicate(ELEMENT & ele);
	void DuplicateTrim(CDraw * pDraw,CDPoint ptClick,CDPoint ptInt,CDPoint ptCen);

	DECLARE_SERIAL(CArc)
};

/*
class DRAW_EXPORT CCl_Arc : public CArc
{
public:

	CCl_Arc(void);
	~CCl_Arc(void);

protected:
	CLSTYLE m_Property;
	CDraw * m_pDraw4Axis;

public:
	void InitSet(){};
	void SetDir(short int dir){m_Property.dir = dir;}
	short int GetDir(){return m_Property.dir;}
	void Serialize(CArchive& ar);

	DECLARE_SERIAL(CCl_Arc)
};
*/