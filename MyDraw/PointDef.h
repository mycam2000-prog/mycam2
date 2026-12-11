#ifndef __CDPoint__
#define __CDPoint__
#include "stdafx.h"
#include "..\interface\vc\drawingdef.h"
#include "..\interface\vc\dxfdef.h"
#include "..\interface\vc\colors.h"
#include <math.h>

#define PI_HALF PI / 2
#define ZOOMSCALE 1.2
#define POINT_DRAW_SIZE 5

#define COLOR_REMOVE 0
#define COLOR_INFO 2
#define COLOR_NORMAL 3
#define COLOR_SEL 4
#define COLOR_SELECTED 25

#define PI	3.1415926535897932384626433832795

class  DRAW_EXPORT CDPoint //: public CObject
{
public:
	CDPoint();
	CDPoint(double x1, double y1, double z1 = 0.);
	CDPoint(CPoint pt);
//	CDPoint(CDPoint &a);
	~CDPoint(){};

public:
	double x;
	double y;
	double z;
	int m_color;
public:
//	void Serialize(CArchive& ar);
	void operator=(CDPoint pt);
	void operator=(CPoint pt);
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
	BOOL operator==(CDPoint point) const;
	double Length(CDPoint pt,int xy=0);
	double GetLength3D(CDPoint pt);

	CDPoint Rotate(double ang,double rad);
	CDPoint RotateUnit(double ang, double rad);
	CDPoint Mirror(CDPoint pt1,CDPoint pt2);
	CDPoint Rotate(CDPoint ptCen,double ang);
	CDPoint Move(double mx,double my,double mz=0);
	CDPoint Scale(CDPoint ptbase,double mx,double my,double mz=1.);
	double Angle(CDPoint pt);
	CDPoint Screen2Real(VIEW * pview);
	CPoint Real2Screen(VIEW * pview);
	void SetParam(double dx,double dy,double dz){x = dx;y = dy;z = dz;}

	COLORREF GetColor(int color);
	void plotEntityScreen(VIEW * pView, CDC * pDC,int color);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0);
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
