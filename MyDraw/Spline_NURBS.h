#pragma once
//#include "..\Mymath\dllmain.h"
#include "DrawLinkArray.h"
#include "DrawLink.h"
#include "draw.h"
#include <vector>
#define Closed_spline 1
#define Periodic_spline 2
#define Rational_spline 4
#define Planar_spline 8
#define Linear_spline 16

class CLWPolyLine;
class DRAW_EXPORT CSpline_NURBS :	public CDraw
{
public:
	CSpline_NURBS();
	virtual ~CSpline_NURBS();

private:
	CArray<CDPoint,CDPoint> m_ControlPoints;
	CArray<CDPoint, CDPoint> m_CurvePoints;
	CArray<double, double> m_KnotsVector;
	std::vector<double> m_Weight;
	int m_Flag,m_noCtrls,m_noKnots,m_noweight,m_noDeg,m_noFits;
	CPtrArray * m_pArrPt;
	CLWPolyLine * m_pEnt;
	GLdouble * m_pArrDouble;
	double m_Length;
public:
	CDraw * Offset(double OffDist);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	CSpline_NURBS * Offset(CDPoint ptBase,double OffDist, double dTol);
	CSpline_NURBS* Offset(double dOffset, double dTol);
	int IntersectCircle(CDPoint ptCenter, double dRadius,
                                   std::vector<CDPoint>& ptsOut);
	int IntersectLine(CDPoint ptLine1, CDPoint ptLine2,
                                 std::vector<CDPoint>& ptsOut);
	bool SplitAt(CDPoint ptPick, CDPoint ptCut,CSpline_NURBS** ppTrim);
	CSpline_NURBS* CSpline_NURBS::ExtendToLine(CDPoint ptPick,
                                           CDPoint ptLine0, CDPoint ptLine1);
	double CSpline_NURBS::FindParamAtPoint(CDPoint ptOn);
	int GetNoWeight(){return m_noweight;}
	void ConvertToLineArc();
	void SetEntityHeader(ENTITYHEADER * pHeader);
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	void SetLineType(int type,bool bChild = false);
	void SetColor(short col,bool bChild = false);
	void SetLayer(short lay,bool bChild = false);
	void Serialize(CArchive& ar);
	void GetData(CDPoint pt[],int Count);
	void SetKnotVector(double dou[],int Count);
	CDPoint * CV_calc_nurb(double u);
	void DrawControlPoint(CDrawLinkArray * pArr);
	void SetDataPara(int style,int ctrl,int fit,int deg,int knots);
	CDPoint computeNURBS(double t);
	double CSpline_NURBS::N(int i, int d, double t);
	void GenerateNurb(CDrawLinkArray * pArr,COLORREF col);
	void Remake_Arc(CDPoint * pt1,CDPoint * pt2,CDPoint * pt3,CArc * pArc);
	void Draw_Spline(CDrawLinkArray * pArr,COLORREF col);
	void Convert_Spline_LineArc();
	BOOL IsClosed();
	BOOL IsColseFind(CDPoint ptStart,CDPoint &ptNear,double & lng);
	CDPoint NearPoint(CDPoint * pt, int &mode);
	CDPoint FarPoint(CDPoint * pt, int &mode);
	CDPoint GetPoint(BOOL start = TRUE);
	CLWPolyLine * GetPolyLine(){return m_pEnt;}
	void SetPolyLine(CLWPolyLine * pDraw){m_pEnt = pDraw;}
	CDraw * CreateEle();
	CDraw * Create_ClEle();
	void Duplicate(CDraw * pDraw);
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Scale(CDPoint ptbase,double sx,double sy);
	BOOL Reverse();

	void AddVertexPoint(CDPoint  * ppt);
	void AddVertex(CDraw * pDraw);
	void SetContorlPoint(LPVOID pEntityData);
	void SetRect();
	void MoveRect(double x,double y,double z);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DefineDisplay(double scale=1,double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DrawSquare(VIEW * pView);
	void DisplayControlPoint(VIEW * pView);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CDraw * FindItemEnt(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	CDPoint GetDirectionTool(int dir,CDPoint ptStart,CDPoint ptOn,CDPoint & ptEnd);
	BOOL IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele);
	int Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	BOOL IsPtOn(CDPoint v);

	 UINT GetShapeTypeBits();
	CDPoint GetCtrlPoint(int i);
	int GetNoCtrlPoint();
	int GetNoDegree();
	int GetNURBSFlag();
	BOOL IsReverse();
	void SetReverse(BOOL brvs);
	double GetKnotVector(int i);
	int GetNoKnots();

	void AddPoint(CDPoint * pt);
	CDPoint * GetAtPoint(int no);
	int GetPointSize();
	double GetLength();
	double GetLengthCtrl();
	BOOL GetPerpendicular(CDPoint v,CDPoint & ip,double & lng);
	CDPoint GetMiddlePoint();
	DECLARE_SERIAL(CSpline_NURBS)
};

