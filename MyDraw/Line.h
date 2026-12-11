#pragma once

#include "stdafx.h"
#include "draw.h"
#define LENGTH_POINT 8

class DRAW_EXPORT CLine : public CDraw
{
public:
	CLine();
	CLine(PENTLINE pLine);
	CLine(CDPoint pt1,CDPoint pt2,BOOL bDraw=FALSE);
	CLine(REALPOINT * pt1,REALPOINT * pt2);
	CLine(int color,int layer, CDPoint pt1,CDPoint pt2,BOOL bDraw=FALSE);
	CLine(int color,int layer, CDPoint pt1,double ang,double rad,BOOL bDraw=FALSE);
	CLine(int color,int layer, int ltype,double wdt,CDPoint pt1,CDPoint pt2,BOOL bDraw=FALSE);
	CLine(VIEW * pView,CDPoint pt1,CDPoint pt2,BOOL bDraw=FALSE);
	void Set(int col,int layer, CDPoint pt1,CDPoint pt2);
	~CLine();

protected:
	CDPoint m_pt;	// 라인의 끝점.

public:

	void operator=(CDraw & pDraw);
	void Set_Z_Position(double zval);
	BOOL ApplyExtrusionLine();
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	UINT AddVertex(UINT size,CPtrArray * parr);
	UINT AddRenderVertex(CPtrList * pList);
	void Display_Matrix(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayArrow(VIEW * pView, COLORREF rgbcolor,BOOL rvs);
	void DrawOffsetArrow(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor);
	void DrawOffsetArrowOn(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor);
	void DrawFilledTriangle(CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs);
	void DrawFilledTriangle_Dir(double ang,CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotTrace(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity_Direct(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,   double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Serialize(CArchive& ar);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntityPixel(VIEW * pView, HDC hdc, COLORREF rgbcolor, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void EyeCoordi(double ex, double ey, double ez);
	CDPoint Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	CDPoint IntersectTrim(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	BOOL IntersectExtend(BOOL st,double ang, CDraw * pDraw ,CDPoint ptPick,CDPoint & ptint, double & lngInt);
	void SetBlockScale(double mx,double my,double xs,double ys,double zs,double rot);
	BOOL IsSamePosition(CDraw * pDraw);
	BOOL IsSamePositionLaser(CDraw * pTar,CDPoint & pt1st,CDPoint & pt2nd,int & mode,double tol = ZERO_SAME);
	int IsSamePosition_onlyOne(CDraw * pTar,CDPoint & pt1st);
	BOOL DetectRectIn(CDPoint min,CDPoint max);
	void SetRect();
	void SetDataPoint(CDPoint * pt1,CDPoint * pt2);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	CDraw * CopyAndRepleace(CDPoint pt1,CDPoint pt2);
	UINT GetShapeTypeBits();
	void SwapData();
	void SwapPoint();
	CString PrintMessage(HWND hwnd,CDPoint * ptOrg);
	BOOL MagneticMovePolyLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt);
	BOOL MagneticMoveArrayLine(CDraw * pFollowMove,CDraw * pArray,CDPoint ptv,CDPoint & ptbase,CDPoint & ptInt);
	double Magnetic_FollowLine_Line(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove);
	double Magnetic_FollowLine_Line_to_Array(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove);
	double Magnetic_FollowLine_Arc(CDraw * pFollowMove,CDraw * pArray,CDraw * p1stMove,CDPoint & ptbase,CDPoint & ptMove);

	BOOL IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng);
	CDPoint GetDirectionTool(int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptEnd);  // dir 0=왼쪽 1=오른쪽으로 진행함
	CDPoint GetStartPoint();
	CDPoint GetEndPoint();
	CDPoint GetEndPoint(CDPoint pt);
	void SetStartPoint(CDPoint pt){m_ptOrigin = pt;}
	void SetEndPoint(CDPoint pt);
	void SetEndPoint(double x,double y,double z=0){m_pt = CDPoint(x,y,z);}
	CDPoint GetPoint(BOOL start = TRUE);
	void SetRealPoint(REALPOINT * pt1,REALPOINT * pt2);
	void SetData(CDPoint pts,CDPoint pte);
	void SetPoint(CDPoint pt,BOOL start = TRUE);
	void SetPoint(double x,double y,BOOL start = TRUE);
	CDPoint GetPointSplit(double lng,double & remain,BOOL bstart = TRUE);
	CDPoint GetPointLength(double lng,BOOL bstart = TRUE);
	CDPoint FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt,CDPoint * ptBase);
	BOOL FindItem(CDPoint pt,double ZoomLevel,double gap,double & min);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CDPoint GetVerticalPoint(CDPoint v);
	CDPoint GetNearPoint(CDPoint v);
	CDPoint GetNearPoint(CDPoint pt1,CDPoint pt2,CDPoint v);
	int IsNear_Point_StorEnd(CDPoint v);
	CDPoint GetNear_Point_StorEnd(CDPoint v,BOOL brvs = FALSE);
	BOOL IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt);
	BOOL IsPtOn(CDPoint v);
	BOOL IsPtCrossOn(CDPoint v);
	BOOL IsPtOnTrim(CDPoint v,double tol);
	BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type);
	BOOL IsPtOnLineLaser(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPtOnLine(CDPoint pt1,CDPoint pt2,CDPoint v,CDPoint & ip,double & lng);
	CDPoint GetMiddlePoint();
	BOOL Extrusion(double * pExt);
	void LineEquation(double& a, double& b, double& c);
	double GetLength();
	double GetLength(BOOL bStart,CDPoint pt);
	double GetLength(CDPoint pt);
	double GetAngle(BOOL bForward = TRUE);
	CDPoint FarPoint(CDPoint * pt, int &mode);
	CDPoint NearPoint(CDPoint * pt, int &mode);
	CDPoint BreakPoint(double lng,BOOL bst = TRUE);
	CDraw * Fillet(CDraw * pNext,CDPoint pt1st,CDPoint pt2nd,double rad);
	CDraw * CreateEle();
	CDraw * Create_ClEle(CDPoint pt,bool bstart=true);
	CDraw * Create_ClEle();
	BOOL Add(CDraw * pDraw,CDPoint pt);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Rotate(CDPoint ptCen,double ang);
	void Scale(CDPoint ptbase,double sx,double sy);
	void Move(double x,double y,double z=0);
	void Translate(double x, double y, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0,int Xmirror = 0,int Ymirror = 0);
	void Move(CDPoint pt);
	CString GetShapeTypeStr(){return _T("Line");}
	double GetWeightCenter(double & cx,double & cy);
	int Intersection(ELEMENT * pTar,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	bool GetImplicit(double& a, double& b, double& c);
	int SolveCircleCenterPointLineRadius(const CDPoint & ptPick,const CDPoint & pt,double r,std::vector<CDPoint>& centers);
	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	int OffsetSide(CDPoint ptRef);
	void Offset(double OffDist,CDPoint & pts,CDPoint & pte);
	void OffsetSelf(double OffDist);
	void OffsetSelf(CDPoint ptBase,double OffDist);
	void Offset(CDPoint ptBase,double OffDist,CLine & line);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	CDraw * Offset(double OffDist);
	int Offset(CDPoint ptBase,double OffDist,ELEMENT & ele);
	void Offset(CDPoint ptBase,double OffDist,CDPoint & pts,CDPoint & pte);
	void Duplicate(CDraw * pDraw);
	void Duplicate(ELEMENT & ele);
	void TrimByTangent(double ang,CDPoint ptint,BOOL rvs,BOOL bFirst);
	void DuplicateTrim(CDraw * pDraw,CDPoint ptClick,CDPoint ptInt,CDPoint ptCen);
	void Scale(double mx,double my,double mz,double sx,double sy,double sz=1.);
	void Translation(double tx,double ty,double tz=0.);
	void Rotate_Z(double mx,double my,double ang,BOOL bDEC);
	DECLARE_SERIAL(CLine)
};

class DRAW_EXPORT CLinePoint : public CDraw
{
public:
	CLinePoint();
	~CLinePoint();
	CLinePoint(PENTPOINT pt);
	CLinePoint(CDPoint pt1);
	CLinePoint(int color,int layer, CDPoint pt1);
	CLinePoint(VIEW * pView,CDPoint pt1);
	CLinePoint(VIEW * pView,double x,double y,double z);
protected:
	unsigned short m_drawstyle;
	double m_rad;
public:
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	void DrawRect(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Serialize(CArchive& ar);
	CString PrintMessage(HWND hwnd);
	CDPoint GetPoint(BOOL start = TRUE);
	BOOL IsSamePosition(CDraw * pDraw);
	void DefineDisplay(double scale=1,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	unsigned short GetDrawStyle(){return m_drawstyle;}
	void SetDrawStyle(unsigned short style){m_drawstyle = style;}
	double GetRad(){return m_rad;}
	void SetRad(double rad){m_rad = rad;}
	UINT GetShapeTypeBits();
	BOOL IsIntersectRect(CDPoint min,CDPoint max);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPtOnLine(VIEW * pView,CDPoint pt1,CDPoint v,CDPoint & ip,double & lng);
	BOOL DetectRectIn(CDPoint min,CDPoint max);
	CDPoint FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayCircle();
	void DisplayTryangle(int noEdge);
	void DisplayCross();
	void Display_Circle_Cross();
	void DisplayStyle(unsigned short style);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glDefineDisplay(HDC hdc, HGLRC hRC,VIEW * pView,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Scale(CDPoint ptbase,double sx,double sy);
	void Duplicate(CDraw * pDraw);
	CDraw * CreateEle();
	CDraw * Create_ClEle(CDPoint pt);
	CDraw * Create_ClEle();
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	BOOL Extrusion(double * pExt);
	void SetRect();
	CDPoint GetEndPoint(){return m_ptOrigin;}
	CDPoint GetStartPoint(){return m_ptOrigin;}
	DECLARE_SERIAL(CLinePoint)
};

