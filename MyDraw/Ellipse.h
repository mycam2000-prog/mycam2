#pragma once
#include "drawpattern.h"
class CDrawLinkGroup;
class DRAW_EXPORT CEllipse :	public CDraw
{
public:
	CEllipse(void);
	CEllipse(int col,int layer,int ltype,float wdt,  CDPoint ptCen, CDPoint ptMajor,double ratio,double angStart,double angEnd,double ang);
//	CEllipse(int col,int lay,CDPoint ptCen, CDPoint ptMajor,double ratio,double angStart,double angEnd,double dMirror);
	CEllipse(VIEW * pView,  CDPoint ptCen, CDPoint ptMajor,double ratio,double angStart,double angEnd,double ang);
	~CEllipse(void);

protected:
	double m_angRotate,m_width,m_height,m_ang;
  CDPoint		m_MajorAxisEndPoint;
  double		m_MinorToMajorRatio;
  double		m_StartParam;
  double		m_EndParam;
	CPolyLine * m_pEnt;
	GLdouble * m_pArrDouble;
	int m_nArrsize;

public:
	BOOL dxfSaveLine(FILE* pFile,LPTSTR pLType);
	CDraw * Offset(CDPoint ptBase,double OffDist);
	void Serialize(CArchive& ar);
	void SetRect();
	void MoveRect(double x,double y,double z);
	void ConvertDXF(PENTELLIPSE pData);
	void SetDataParam(CDraw * pDraw);
	void MakeEllipse();
	CPolyLine * GetPolyLine(){return m_pEnt;}
	void SetData(CPolyLine * pEle){m_pEnt = pEle;}
	void Explode(CDrawLinkGroup * pAdd,CDrawLinkGroup * pUndo);
	CDPoint GetAng2Point(double ang);
	double GetBetweenAng();
	double GetBetweenAng(double ang2);
	BOOL Reverse();
	BOOL IsClosed();
	BOOL IsSamePosition(CDraw * pDraw);
	void Trim();
	double Area();
	double Length();
	double GetLength();
	double GetAngleRotate(){return m_angRotate;}
	double GetAngleStart(){return m_StartParam;}
	double GetAngleEnd(){return m_EndParam;}
	double GetLengthLarge(){return m_width;}
	double GetLengthShort(){return m_height;}
	CDPoint FarPoint(CDPoint *pt, int &mode);
	CDPoint NearPoint(CDPoint *pt, int &mode);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	CDraw * MakeCircle();
	CDraw * CreateEle();
	CDraw * Create_ClEle();
	void Duplicate(CDraw * pDraw);
	CString GetMessageInfo(CDPoint ptOrg,int mode);
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color,CDPoint pt);
	BOOL Extrusion(double * pExt);
	BOOL Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele);
	BOOL IsPtOn(CDPoint v);
	void Move(double x,double y,double z=0);
	void Rotate(CDPoint ptCen,double ang);
	void Mirror(CDPoint pt1,CDPoint pt2);
	void Scale(CDPoint ptbase,double sx,double sy);
	CDPoint GetPoint(BOOL start = TRUE);
	double FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase);
	CDPoint GetQuart(CDPoint pt);
	UINT GetShapeTypeBits(){return MY_ELLIPSE;}
	void SetClosed(BOOL rt);
	void SetEntityHeader(ENTITYHEADER * pHeader);
	void SetLayer(short lay,bool bChild = false);
	DECLARE_SERIAL(CEllipse)
};


