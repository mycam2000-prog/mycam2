#include "stdafx.h"
#include "pointdef.h"
//MPLEMENT_SERIAL(CDPoint,CObject,1)

CDPoint::CDPoint()
{
	x = y = z = 0.;
	m_color = 1;
}

CDPoint::CDPoint(double x1, double y1,double z1)
{
	x = x1;
	y = y1;
	z = z1;
	m_color = 1;
}


/*
CDPoint::CDPoint(CDPoint &a)
{
	a.x = x;
	a.y = y;
	a.z = z;
}
*/

CDPoint::CDPoint(CPoint pt)
{
	x = pt.x;
	y = pt.y;
	z = 0.;
	m_color = 1;
}

/*
void CDPoint::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << x << y << z; 
	}
	else
	{
		ar >> x >> y >> z; 
	}
}
*/
void CDPoint::operator=(CDPoint pt)
{
	x = pt.x;
	y = pt.y;
	z = pt.z;
	m_color = pt.m_color;
	return;
}					

void CDPoint::operator=(CPoint pt)
{
	x = pt.x;
	y = pt.y;
	z = 0;
	m_color = 1;
	return;
}					

CDPoint CDPoint::operator+(CDPoint pt) const
{
	CDPoint ppt;
	ppt.x = x + pt.x;
	ppt.y = y + pt.y;
	ppt.z = z + pt.z;
	return ppt;
}


void CDPoint::operator+=(CDPoint pt)
{
	x += pt.x;
	y += pt.y;
	z += pt.z;
}

void CDPoint::operator+=(double lng)
{
	x += lng;
	y += lng;
}

void CDPoint::operator*=(CDPoint pt)
{
	x *=  pt.x;
	y *=  pt.y;
	z *=  pt.z;
}

void CDPoint::operator*=(double scale)
{
	x *=  scale;
	y *=  scale;
	z *=  scale;
}

void CDPoint::operator/=(CDPoint pt)
{
	x /=  pt.x;
	y /=  pt.y;
	z /=  pt.z;
}

CDPoint CDPoint::operator-(CDPoint pt) const
{
	CDPoint ppt;
	ppt.x = x - pt.x;
	ppt.y = y - pt.y;
	ppt.z = z - pt.z;
	return ppt;
}

CDPoint CDPoint::operator/(double div) const
{
	CDPoint ppt;
	ppt.x = x / div;
	ppt.y = y / div;
	ppt.z = z / div;
	return ppt;
}

CDPoint CDPoint::operator*(double scr) const
{
	CDPoint ppt;
	ppt.x = x * scr;
	ppt.y = y * scr;
	ppt.z = z * scr;
	return ppt;
}

void CDPoint::operator-=(CDPoint pt)
{
	x -= pt.x;
	y -= pt.y;
	z -= pt.z;
}


BOOL CDPoint::operator==(CDPoint point) const
{
	BOOL ok;
	ok = (x == point.x && y == point.y && z == point.z);
	return ok;
}

double CDPoint::Length(CDPoint pt,int xy)
{
	double l;
	if(xy == 0)
		l = sqrt(((x-pt.x)*(x-pt.x)) + ((y-pt.y)*(y-pt.y)));
	else if(xy == 1)
		l = fabs(x-pt.x);
	else
		l = fabs(y-pt.y);
	return l;
}

double CDPoint::GetLength3D(CDPoint pt)
{
	double l;
	l = sqrt(((x-pt.x)*(x-pt.x)) + ((y-pt.y)*(y-pt.y)) + ((z-pt.z)*(z-pt.z)));
	return l;
}

CDPoint CDPoint::Rotate(double ang,double rad)
{
	CDPoint pt;
	pt.x = x + cos(ang) * rad;
	pt.y = y + sin(ang) * rad;
	pt.z = z;
	return pt;
}

CDPoint CDPoint::Move(double mx,double my,double mz)
{
	CDPoint pt;
	pt.x = x + mx;
	pt.y = y + my;
	pt.z = z + mz;
	return pt;
}

CDPoint CDPoint::Scale(CDPoint ptbase,double mx,double my,double mz)
{
	CDPoint pt;
	pt.x = (x - ptbase.x) * fabs(mx) + ptbase.x;
	pt .y = (y - ptbase.y) * fabs(my) + ptbase.y;
	pt .z = (z - ptbase.z) * fabs(mz) + ptbase.z;
	return pt;
}

CDPoint CDPoint::RotateUnit(double ang,double rad)
{
	CDPoint pt;
	pt.x = cos(ang) * rad;
	pt.y = sin(ang) * rad;
	pt.z = z;
	return pt;
}

CDPoint CDPoint::Mirror(CDPoint pt1,CDPoint pt2)
{
	CDPoint pt;
	double a,b,c;

	double ax,ay,rr;
	ax = pt1.x - pt2.x;
	ay = pt1.y - pt2.y;
	rr = ax*ax+ay*ay;
	if (rr > 1e-10)
	{
		rr = 1. /sqrt(rr);
		a = -ay * rr;
		b = ax * rr;
		c = (pt2.x*pt1.y-pt1.x*pt2.y)*rr;
	}
	else
	{
		a = -1;
		b = 0;
		c = pt1.y;
	}
//	_pointfun(pt1.x,pt1.y,pt2.x,pt2.y,a,b,c);
	pt.x = ((x*(b*b-a*a)) - (2*a*(b*y+c))) / (a*a + b*b);
	pt.y = ((y*(a*a-b*b)) - (2*b*(a*x+c)))/ (a*a + b*b);
	return pt;
}

CDPoint CDPoint::Rotate(CDPoint ptCen,double ang)
{
	CDPoint pt1;
	double lng = Length(ptCen);
	double angOrg = ptCen.Angle(CDPoint(x,y));

	angOrg += ang;

	pt1.x = ptCen.x + cos(angOrg) * lng;
	pt1.y = ptCen.y + sin(angOrg) * lng;
	pt1.z = z;
	return pt1;
}


double CDPoint::Angle(CDPoint pt)
{
  double  Zx,Zy,vec,angle;
	double x1,y1,x2,y2;
	angle = 0;
	 x1 = x;
	 y1 = y;
	 x2 = pt.x;
	 y2 = pt.y;

   Zx = x2 - x1;
   Zy = y2 - y1;
   if (Zx != 0)
     {
	     vec = atan(Zy/Zx);
	     if ((Zx > 0) && (Zy >= 0))
	        { angle = vec; }
        else if ((Zx < 0) && (Zy >= 0)) 
				   { angle = PI + vec;  }
	      else if ((Zx < 0) && (Zy < 0))
				   { angle = PI + vec; }
        else 
				{angle = vec;}
	   }
	 else
		{	
	    if (Zx == 0 && Zy >= 0) 
			    { angle = PI / 2;}
	    else if (Zx == 0 && Zy < 0)
				  { angle = PI / 2 + PI;}
		}
	
	 if ((angle+0.0001) < 0) 
	      {angle = (PI * 2) + angle;}
	 return angle;
}


CDPoint CDPoint::Screen2Real(VIEW * pview)
{
//	double sn1, sn2, cn1, cn2; 
	double Height  = 0;
	CDPoint tpt, rpt;

	rpt.x = ((x - pview->WindowCen_X) * (1. / pview->ZoomLevel)) + pview->CenterX;
	rpt.y = -((y - pview->WindowCen_Y) * (1. / pview->ZoomLevel)) + pview->CenterY;

/*
	sn1 = sin(pview->Theta);
	sn2 = sin(pview->Pi);
	cn1 = cos(pview->Theta);
	cn2 = cos(pview->Pi);
//	cn1 = 1. - (sn1*sn1);
//	cn2 = 1. - (sn2*sn2);
	tpt.x = -rpt.x * sn1 +  rpt.y * cn1;
	tpt.y = -(rpt.x * cn1 * cn2) - (rpt.y * sn1 * cn2) + (Height * sn2);
*/
	rpt.x -= pview->Origin_X;
	rpt.y -= pview->Origin_Y;
	return rpt;
}

CPoint CDPoint::Real2Screen(VIEW * pview)
{
  double  cn12,sn12;
  double  ex,ey;
	CPoint  point;
	double sn1, sn2, cn1, cn2; 
	sn1 = -1;
	sn2 = 0.;
	cn1 = 0;
	cn2 = 1;
//	sn1 = sin(pview->Theta);
//	sn2 = sin(pview->Pi);
//	cn1 = cos(pview->Theta);
//	cn2 = cos(pview->Pi);

  ex = -x * sn1 +  y * cn1;
  cn12 = cn1 * cn2;
  sn12 = sn1 * cn2;
  ey = (-x * cn12) - (y * sn12) + (z * sn2);
  point.x = (int)floor((ex - pview->CenterX) * pview->ZoomLevel + pview->WindowCen_X);
  point.y = (int)floor(-(ey - pview->CenterY) * pview->ZoomLevel + pview->WindowCen_Y);
	return point;
}

COLORREF CDPoint::GetColor(int color)
{
	COLORREF col;
		if(color == COLOR_REMOVE)
			col = RGB(0,0,0);
		else if(color == COLOR_INFO)
			col = RGB(128,128,128);
		else if(color > 256)
			col = CadColor[color % 256];
		else
			col = CadColor[m_color];

	return col;
}

void CDPoint::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation)
{
	CPoint pt1;
	pt1 = Real2Screen(pView);
	HPEN		pen, oldpen;
	pen = CreatePen(PS_SOLID, 0, rgbcolor);
	oldpen = (HPEN)SelectObject(hdc, pen);
	MoveToEx(hdc,pt1.x-POINT_DRAW_SIZE,pt1.y,NULL);
	LineTo(hdc,pt1.x+POINT_DRAW_SIZE,pt1.y);
	MoveToEx(hdc,pt1.x,pt1.y-POINT_DRAW_SIZE,NULL);
	LineTo(hdc,pt1.x,pt1.y+POINT_DRAW_SIZE);
	SelectObject(hdc, oldpen);
	DeleteObject(pen);
}

void CDPoint::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
/*   CPen* pOldPen = pDC->GetCurrentPen();
	DWORD style[] = {15,5,5,5}; //사용자 정의 스타일 배열 3,3
	LOGBRUSH lb;
	lb.lbStyle = BS_SOLID;
	lb.lbColor = RGB(192,0,0);
	CPen NewPen;
	NewPen.CreatePen( PS_SOLID ,1,&lb); //PS_JOIN_MITER가 추가되었다.[추가코드]
//	NewPen.CreatePen(PS_GEOMETRIC | PS_USERSTYLE | PS_ENDCAP_FLAT |PS_JOIN_MITER, 1, &lb, 4, style);
	//선 속성 설정, 굵기 3의 색은 빨간색인, 유저스타일 실선, 끝부분 처리는 뾰족함.
*/
	COLORREF col;
	col = GetColor(color);

	CPoint pt1;
	pt1 = Real2Screen(pView);
	pDC->SetROP2(R2_COPYPEN);
	CPen pen(PS_SOLID, 1, col), *pOldPen;
	pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(pt1.x-POINT_DRAW_SIZE,pt1.y);
	pDC->LineTo(pt1.x+POINT_DRAW_SIZE,pt1.y);
	pDC->MoveTo(pt1.x,pt1.y-POINT_DRAW_SIZE);
	pDC->LineTo(pt1.x,pt1.y+POINT_DRAW_SIZE);
	if(color == COLOR_INFO)
	{
		Sleep(100);
		pen.DeleteObject();
		CPen pen(PS_SOLID, 1, CadColor[m_color]);
		pOldPen = pDC->SelectObject(&pen);
		pDC->MoveTo(pt1.x-POINT_DRAW_SIZE,pt1.y);
		pDC->LineTo(pt1.x+POINT_DRAW_SIZE,pt1.y);
		pDC->MoveTo(pt1.x,pt1.y-POINT_DRAW_SIZE);
		pDC->LineTo(pt1.x,pt1.y+POINT_DRAW_SIZE);
	}
	pDC->SelectObject(pOldPen);
}

