#pragma once
#include "stdafx.h"
#include "draw.h"

class DRAW_EXPORT CCircle :	public CDraw
{
public:
	CCircle(void);
	CCircle(CDPoint pt,double rad);
	CCircle(int col,int layer,CDPoint pt,double rad,BOOL bDraw=TRUE);
	CCircle(int col,int layer,int ltype,int wdt,CDPoint pt,double rad,BOOL bDraw=TRUE);
	CCircle(VIEW * pView,CDPoint pt,double rad,BOOL bDraw=TRUE);
	void Set(CDPoint ptCen,double rad);
	CCircle(PENTCIRCLE	pCircle);
	~CCircle(void);

protected:
	double m_rad;	

protected:
	double m_dTessStep;     // 디스플레이 리스트 생성 시 사용한 분할 각도
public:
	double GetDisplayStep(VIEW * pView);
	BOOL   IsHugeZoom(VIEW * pView);
	BOOL   NeedReTess(VIEW * pView);
	int SolveCircleCenterPointCircleRadius(const CDPoint & ptPick,const CDPoint& pt,double r,
                                              const CDPoint& O, double R,
                                              std::vector<CDPoint>& centers);

	void InitSet();
	BOOL ApplyExtrusionCircle();
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	BOOL dxfSaveLineAC1014(FILE* pFile,LPTSTR pLType);
	void Serialize(CArchive& ar);
	void EyeCoordi(double ex, double ey, double ez);
	void plotEntityScreenCOLORREF(VIEW * pView, CDC * pDC,COLORREF col,BOOL blink);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color,CDPoint pt);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	int Display_Circle(VIEW * pView);

	void DrawFilledTriangle(CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs);
	void DrawOffsetArrowOn(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor);
	void RemoveDrawOffsetArrowOn(int dir,double ang_st,VIEW * pView, COLORREF rgbcolor);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity_Direct(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,   double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	BOOL IsSamePosition(CDraw * pDraw);

// mirror,rotate,scale은 cdraw에 정의
	void Rotate(CDPoint ptCen,double ang);
	void Move(double x,double y,double z=0);
	void Move(CDPoint pt);
	void Mirror(CDPoint pt1,CDPoint pt2);

	BOOL Extrusion(double * pExt);
	void SetRect();
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	UINT GetShapeTypeBits();
	CString GetShapeTypeStr(){return _T("Circle");}
	double GetLength(){return (PI + PI) * m_rad;}

	CDPoint FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt,CDPoint * ptBase);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	double GetRadius();
	void SetRadiusPlus(double inc);
	void SetRadius(double rad);
	CDraw * CreateEle();
	CDPoint GetPointAngle(double ang);
	CDPoint Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	CDPoint IntersectTrim(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear = TRUE);
	int Intersection(ELEMENT * pTar,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	BOOL IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt);
	void Offset(CDPoint ptBase,double OffDist,CCircle & circle);
	int Offset(CDPoint ptBase,double OffDist,ELEMENT & ele);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	void Offset(CDPoint ptBase,double OffDist,double & rad);
	void Duplicate(CDraw * pDraw);
	void DuplicateTrim(CDraw * pDraw,CDPoint ptClick,CDPoint ptInt,CDPoint ptCen);
	BOOL IsPtCrossOn(CDPoint v);
	BOOL IsPtOnTrim(CDPoint v,double tol);
	BOOL IsPtOnCross(CDPoint pt);
	BOOL IsPtOn(CDPoint v);
	BOOL IsPtOnLineLaser(CDPoint v,CDPoint & ip,double & lng);
	CDPoint GetNearPoint(CDPoint v);
	BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type);
	BOOL IsPtOnLine(CDPoint v,CDPoint & ip,double & lng);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	CDPoint GetPoint(BOOL start = TRUE){return GetOriginPoint();}
	void Scale(CDPoint ptbase,double sx,double sy);

	DECLARE_SERIAL(CCircle)

};

