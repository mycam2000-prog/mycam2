#ifndef __CDPoint__
#define __CDPoint__
#include "stdafx.h"
#include "..\interface\vc\drawingdef.h"
//#include "..\interface\vc\dxfdef.h"
#include "..\interface\vc\colors.h"
#include <math.h>

#define ZOOMSCALE 1.2

#define DIR_BOTH 0
#define DIR_X 1
#define DIR_Y 2
#define POINT_SIZE 5.


#define POINT_NONE 0
#define POINT_USUAL 1
#define POINT_DOT 2
#define POINT_CIRCLE 3
#define POINT_TRYANGLE 4
#define POINT_RECT 5
#define POINT_CIR_CROSS 6
#define POINT_CIR_TRYANGLE 7
#define POINT_CIR_RECT 8
#define POINT_CROSS 9
#define POINT_DIAMOND 10
#define POINT_PERPEN 11
#define POINT_TAN 12
#define POINT_NEAR 13


#define LENGTH_PRINT 10
#define METRIC_SCALE 10

//  Base ----------
/*
typedef struct tag_REALPOINT
{
	double	x;
	double	y;
	double	z;
} REALPOINT, *PREALPOINT;
*/


//#define PI	3.1415926535897932384626433832795

class  POINT_EXPORT CDPoint //: public CObject
{
public:
	CDPoint();
	CDPoint(double x1, double y1, double z1 = 0.);
	CDPoint(CPoint pt);
	CDPoint(REALPOINT pt);
//	CDPoint(CDPoint &a);
	~CDPoint(){};

public:
	double x;
	double y;
	double z;
	UINT m_color;
	unsigned short m_drawstyle;
	double m_rad;
public:
//	void Serialize(CArchive& ar);
	int GetColor(){return m_color & 0xffff;}
	void SetColor(int col);
	void SetFindType(UINT tp);
	int GetFindType();
	unsigned short GetDrawStyle(){return m_drawstyle;}
	void SetDrawStyle(unsigned short style,double rad = POINT_SIZE);
	double GetRad(){return m_rad;}
	void SetRad(double rad){m_rad = rad;}
	void CopyFrom(const CDPoint& pt, BOOL bapp = FALSE);

	void operator=(REALPOINT * pt);
	void operator=(CDPoint pt);
	void operator=(CPoint pt);
	void operator=(REALPOINT pt);
	CDPoint operator+(CDPoint pt) const;
	void operator+=(CDPoint pt);
	void operator+=(double lng);
  void operator*=(CDPoint pt);
	void operator*=(double scale);
  void operator/=(CDPoint pt);
	CDPoint operator-(CDPoint pt) const;
	CDPoint operator/(double div) const;
	CDPoint operator*(double scr) const;
	void operator-=(CDPoint pt);
	void operator-=(double off);
	BOOL operator==(CDPoint point) const;
	BOOL operator!=(CDPoint point) const;

	BOOL Find(VIEW * pview,CDPoint ptPick,double gap);
	double Length(CDPoint pt,int xy=DIR_BOTH);
	double Length(REALPOINT pt);
	double GetLength3D(CDPoint pt);
	REALPOINT ConvertRealPoint();
	CDPoint _EyeCoordi(double fTheta, double fPhi);
	CDPoint EyeCoordi(double ex, double ey, double ez);
	CDPoint Rotate(double ang,double rad);
	CDPoint RotateUnit(double ang, double rad);
	CDPoint Mirror(CDPoint pt1,CDPoint pt2);
	CDPoint Rotate(CDPoint ptCen,double ang);
	CDPoint Move(double mx,double my,double mz=0);
	CDPoint Scale(CDPoint ptbase,double sx,double sy,double sz=1.);
	CDPoint Scale(CDPoint ptbase,CDPoint ptScale);
	double Angle(double x2,double y2);
	double Angle_Zero(CDPoint pt);
	double Angle(CDPoint pt);
	CDPoint Screen2Real(VIEW * pview);
	CPoint Real2Screen(VIEW * pview);
	void SetPoint(double dx,double dy,double dz){x = dx;y = dy;z = dz;}
	void Display(VIEW * pView, COLORREF rgbcolor,int ltype=1, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayOrigin(VIEW * pView, COLORREF rgbcolor,int ltype=1, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
//	void DrawSnapType(VIEW * pView, COLORREF rgbcolor,int ltype=1, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void DisplayCircle(double scale = 1.,double mx=0,double my=0);
	void DisplayTryangle(int noEdge,double scale = 1.);
	void DisplayDiamond(double scale = 1.);
	void DisplayPer(double scale = 1.);
	void DisplayTan(double scale = 1.);
	void DisplayTrace(CDPoint *pt,HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotTrace(CDPoint *pt,HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void glPlotEntityXor(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	COLORREF GetColor(int color);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0);
	void OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int penwidth, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
//	DECLARE_SERIAL(CDPoint)
};

typedef struct _ELEMENT{

	 int style ,snap;
	 int no;
//	 REALPOINT Strp,Endp;
	 CDPoint Strp,Endp;
	 double r;
}ELEMENT;


#endif __CDPoint__
