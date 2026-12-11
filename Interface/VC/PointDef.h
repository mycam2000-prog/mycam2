#ifndef __CDPoint__
#define __CDPoint__

#include "stdafx.h"

class CDPoint// : public CObject
{
public:
	CDPoint();
	CDPoint(double x1, double y1, double z1 = 0.);
	CDPoint(CPoint pt);
	~CDPoint(){};

public:
	double x;
	double y;
	double z;

public:
	void operator=(CDPoint pt);
	CDPoint operator+(CDPoint pt) const;
	CDPoint operator-(CDPoint pt) const;
	CDPoint operator/(double div) const;
	CDPoint operator*(double scr) const;

	void operator+=(CDPoint pt);
	void operator+=(double lng);
  void operator*=(CDPoint pt);
	void operator*=(double scale);
  void operator/=(CDPoint pt);
	void operator-=(CDPoint pt);
	BOOL operator==(CDPoint point) const;
	BOOL operator!=(CDPoint point) const;
	void Draw(int lng = 7, COLORREF color = RGB(0,255,0),CDC *pDC = NULL);
	void DrawXOR(int lng = 7, COLORREF color = RGB(0,255,0),CDC *pDC = NULL);
		
	double Length(CDPoint pt);
	double GetLength3D(CDPoint pt);
	double LengthX(CDPoint pt){return fabs(x-pt.x);}
	double LengthY(CDPoint pt){return fabs(y-pt.y);}
	double Angle(CDPoint pt);
	double Angle(CDPoint * pt);
	CDPoint Rotate(double ang,double rad);
	CDPoint Rotate(CDPoint pt,double ang);
	CDPoint RotateUnit(double ang, double rad);
};
#endif __CDPoint__
