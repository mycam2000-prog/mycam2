#include "pointdef.h"

////////////////////////////////////////////////////////////////////
CDPoint::CDPoint()
{
	x = y = z = 0.;
}

CDPoint::CDPoint(double x1, double y1,double z1)
{
	x = x1;
	y = y1;
	z = z1;
}

CDPoint::CDPoint(CPoint pt)
{
	x = pt.x;
	y = pt.y;
	z = 0.;
}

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
void CDPoint::operator=(CDPoint pt)
{
	x = pt.x;
	y = pt.y;
	z = pt.z;
}					

CDPoint CDPoint::operator+(CDPoint pt) const
{
	return CDPoint(x + pt.x, y + pt.y,z + pt.z);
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
	return CDPoint(x - pt.x, y - pt.y,z - pt.z);
}

CDPoint CDPoint::operator/(double div) const
{
 	return CDPoint(x / div, y / div, z / div);
}

CDPoint CDPoint::operator*(double scr) const
{
	return CDPoint(x * scr, y * scr,z * scr);
}

void CDPoint::operator-=(CDPoint pt)
{
	x -= pt.x;
	y -= pt.y;
	z -= pt.z;
}


BOOL CDPoint::operator==(CDPoint point) const
{
	return (x == point.x && y == point.y && z == point.z);
}

BOOL CDPoint::operator!=(CDPoint point) const
{
	return (x != point.x || y != point.y || z != point.z);
}

double CDPoint::Length(CDPoint pt)
{
	double l;
	l = sqrt(((x-pt.x)*(x-pt.x)) + ((y-pt.y)*(y-pt.y)));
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

CDPoint CDPoint::RotateUnit(double ang,double rad)
{
	CDPoint pt;
	pt.x = cos(ang) * rad;
	pt.y = sin(ang) * rad;
	pt.z = z;
	return pt;
}

CDPoint CDPoint::Rotate(CDPoint pt,double ang)
{
  /*
	double vec = Vector(ptCen,pt);
  ang = Deg2Rad(ang);
	vec = vec + ang;
  double rad = Dist(ptCen,pt);
	CDPoint ptNew = ptCen.Rotate(vec,rad);
  return ptNew;
*/
	CDPoint pt1;
	double lng = Length(pt);
	double angOrg = pt.Angle(this);

	angOrg += ang;

	pt1.x = pt.x + cos(ang) * lng;
	pt1.y = pt.y + sin(ang) * lng;
	pt1.z = z;
	return pt1;
}


double CDPoint::Angle(CDPoint pt)
{
  double  Zx,Zy,vec,angle;
	double x1,y1,x2,y2;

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

double CDPoint::Angle(CDPoint * pt)
{
  double  Zx,Zy,vec,angle;
	double x1,y1,x2,y2;

	 x1 = x;
	 y1 = y;
	 x2 = pt->x;
	 y2 = pt->y;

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
