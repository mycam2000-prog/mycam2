#include "stdafx.h"
#include "pointdef.h"
#include "SGLMatrix44.h"
#include <GL/gl.h>
#include <GL/glu.h>

CDPoint::CDPoint()
{
	x = y = z = 0.;
	m_color = 0;
	m_drawstyle = POINT_USUAL;
	m_rad = POINT_SIZE;
}

CDPoint::CDPoint(double x1, double y1,double z1)
{
	x = x1;
	y = y1;
	z = z1;
	m_color = 0;
	m_drawstyle = POINT_USUAL;
	m_rad = POINT_SIZE;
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
	z = 0;
	m_drawstyle = POINT_USUAL;
	m_color = 0;
	m_rad = POINT_SIZE;
}

void CDPoint::SetDrawStyle(unsigned short style,double rad)
{
	m_drawstyle = style;
	m_rad = rad;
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

void CDPoint::CopyFrom(const CDPoint& pt, BOOL bapp)
{
    x = pt.x;
    y = pt.y;
    z = pt.z;
    m_color = pt.m_color;
    if (bapp == TRUE)
        m_drawstyle = pt.m_drawstyle;
    m_rad = pt.m_rad;
}

void CDPoint::operator=(CDPoint pt)
{
	x = pt.x;
	y = pt.y;
	z = pt.z;
	m_color = pt.m_color;
	m_drawstyle = pt.m_drawstyle;
	m_rad = pt.m_rad;
	return;
}					

void CDPoint::operator=(CPoint pt)
{
	x = pt.x;
	y = pt.y;
	z = 0;
	m_color = 0;
	m_drawstyle = POINT_USUAL;
	m_rad = POINT_SIZE;
	return;
}					

void CDPoint::operator=(REALPOINT * pt)
{
	x =  pt->x;
	y =  pt->y;
	z =  pt->z;
	m_drawstyle = POINT_USUAL;
	m_color = 0;
	m_rad = POINT_SIZE;
}


CDPoint::CDPoint(REALPOINT pt)
{
	x = pt.x;
	y = pt.y;
	z = pt.z;
	m_drawstyle = POINT_USUAL;
	m_color = 1;
	m_rad = POINT_SIZE;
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

void CDPoint::operator-=(double off)
{
	x -= off;
	y -= off;
}


BOOL CDPoint::operator==(CDPoint point) const
{
	BOOL ok;
	ok = (x == point.x && y == point.y && z == point.z);
	return ok;
}

BOOL CDPoint::operator!=(CDPoint point) const
{
	BOOL ok;
	ok = (x != point.x || y != point.y || z != point.z);
	return ok;
}

double CDPoint::Length(CDPoint pt,int xy)
{
	double l;
	if(xy == DIR_X)
		l = fabs(x-pt.x);
	else if(xy == DIR_Y)
		l = fabs(y-pt.y);
	else
		l = sqrt(((x-pt.x)*(x-pt.x)) + ((y-pt.y)*(y-pt.y)));
	return l;
}

REALPOINT CDPoint::ConvertRealPoint()
{
	REALPOINT ptreal;
	ptreal.x = this->x;
	ptreal.y = this->y;
	ptreal.z = this->z;
	return ptreal;
}

double CDPoint::Length(REALPOINT pt)
{
	return	sqrt(((x-pt.x)*(x-pt.x)) + ((y-pt.y)*(y-pt.y)));
}

double CDPoint::GetLength3D(CDPoint pt)
{
	double l;
	l = sqrt(((x-pt.x)*(x-pt.x)) + ((y-pt.y)*(y-pt.y)) + ((z-pt.z)*(z-pt.z)));
	return l;
}

void CDPoint::SetFindType(UINT tp)
{
	tp <<= 16;
	m_color &= 0xffff;
	m_color |= tp;
}
int CDPoint::GetFindType()
{
	UINT nbit = m_color & 0xffff0000;
	nbit >>= 16;
	return nbit;
}

void CDPoint::SetColor(int col)
{
	m_color = col;
}


CDPoint CDPoint::_EyeCoordi(double fTheta, double fPhi)
{
	double sn1,sn2,cn1,cn2;
	CDPoint ept;
   sn1 = sin (fTheta);
   sn2 = sin(fPhi);
//   cn1 = 1. - (sn1*sn1);
//   cn2 = 1. - (sn2*sn2);
   cn1 = cos(fTheta);
   cn2 = cos(fPhi);
   ept.x = -this->x * sn1 +  this->y * cn1;
   ept.y = (-this->x * cn1 * cn2) - (this->y * sn1 * cn2) + (this->z * sn2);
	 ept.z = 0;
	 return ept;
}

BOOL CDPoint::Find(VIEW * pview,CDPoint ptPick,double gap)
{
	BOOL rt;
	CDPoint Spt,Ept;
	double lng;
	Ept = ptPick.Real2Screen(pview);
	Spt = Real2Screen(pview);
	lng = Spt.Length(Ept);
	if(lng <= gap) rt = TRUE; else rt = FALSE;
	return rt;
}

CDPoint CDPoint::EyeCoordi(double ex, double ey, double ez)
{
	CDPoint pt,ptVec;
	double fTheta,fPhi;

//	ptVec = CDPoint(ex,ey,ez);
//	fTheta = atan(ey/ex);
//	fPhi = acos(ez/GetLength3DBase(ptVec));
	if((ex == 0.) && (ey == 0.))
		fTheta = -PI / 2.;
	else
		fTheta = atan(ey/ex);

	fPhi = acos(ez/sqrt((ex*ex)+(ey*ey)+(ez*ez)));

	pt = _EyeCoordi(-fTheta,-fPhi);
	return pt;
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

CDPoint CDPoint::Scale(CDPoint ptbase,CDPoint ptScale)
{
	CDPoint pt;
	pt.x = (x - ptbase.x) * fabs(ptScale.x) + ptbase.x;
	pt .y = (y - ptbase.y) * fabs(ptScale.y) + ptbase.y;
	pt .z = (z - ptbase.z) * fabs(ptScale.z) + ptbase.z;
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

	SGLMatrix44  pMat;
	pMat.identity();
	double ang = pt1.Angle(pt2);

	pMat.accumTranslate(pt1.x,pt1.y,0);
	pMat.accumRotateZ(ang);
	pMat.accumMirror_Y();
	pMat.accumRotateZ(-ang);
	pMat.accumTranslate(-pt1.x,-pt1.y,0);
	pt = pMat.Apply(this);

/*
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
*/
	return pt;
}

CDPoint CDPoint::Rotate(CDPoint ptCen,double ang)
{
	CDPoint pt1,pt2;

	SGLMatrix44  pMat;
	pMat.identity();
	pMat.accumTranslate(ptCen.x,ptCen.y,0);
	pMat.accumRotateZ(ang);
	pMat.accumTranslate(-ptCen.x,-ptCen.y,0);
	pt1 = pMat.Apply(this);

/*
	pt2 = *this - ptCen;
	pt1.x = (pt2.x * cos(ang)) - (pt2.y * sin(ang));
	pt1.y = (pt2.y * cos(ang)) + (pt2.x * sin(ang));
	pt1.z = z;
	pt1 += ptCen;
*/
	return pt1;
}


double CDPoint::Angle(double x2,double y2)
{
  double  Zx,Zy,vec,angle;
   Zx = x2 - x;
   Zy = y2 - y;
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
	
	 if(angle < 0) 
   {
		 angle = (PI + PI) + angle;
	 }
//	 if(fabs(angle-(PI+PI)) < 0.0001)
//		 angle = 0;
	 return angle;
}
double CDPoint::Angle(CDPoint pt)
{
	double ang;
	 ang = Angle(pt.x,pt.y);
	 return ang;
}
double CDPoint::Angle_Zero(CDPoint pt)
{
	double ang;
	 ang = Angle(pt.x,pt.y);
	 if(fabs(ang-(PI+PI)) < 0.0001)
		 ang = 0;
	 return ang;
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
	cn1 = 1. - (sn1*sn1);
	cn2 = 1. - (sn2*sn2);
	tpt.x = -rpt.x * sn1 +  rpt.y * cn1;
	tpt.y = -(rpt.x * cn1 * cn2) - (rpt.y * sn1 * cn2) + (Height * sn2);
*/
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

#define SET_GL_COLOR(cr) glColor3f(GetRValue(cr)/255.0f, GetGValue(cr)/255.0f, GetBValue(cr)/255.0f)

void CDPoint::DisplayTrace(CDPoint *pt,HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  glDrawBuffer(GL_FRONT);
	SET_GL_COLOR(rgbcolor);
	glBegin(GL_LINES);
  	glVertex3d(this->x,this->y,this->z);
		glVertex3d(pt->x,pt->y,pt->z);
	glEnd();
}
void CDPoint::glPlotTrace(CDPoint *pt,HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glTranslated(this->x,this->y,0);
	glScaled(xScale,yScale,1.0f);
	glTranslated(-this->x,-this->y,0);

	glTranslated(pt->x,pt->y,0);
	glScaled(xScale,yScale,1.0f);
	glTranslated(-pt->x,-pt->y,0);

	HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);
	SET_GL_COLOR(rgbcolor);
	glBegin(GL_LINES);
  	glVertex3d(this->x,this->y,this->z);
		glVertex3d(pt->x,pt->y,pt->z);
	glEnd();
	glFlush();

	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}
void CDPoint::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
    HDC oldhDC = wglGetCurrentDC();
    HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(hdc, hRC);

		glPushMatrix();
    glDrawBuffer(GL_FRONT);

		Display(pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);

		glFlush();

	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CDPoint::glPlotEntityXor(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
    HDC oldhDC = wglGetCurrentDC();
    HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(hdc, hRC);

		glPushMatrix();
    glDrawBuffer(GL_FRONT);
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_XOR);

		Display(pView,rgbcolor,1,x,y,xScale,yScale,Rotation,cx,cy);

		glFlush();

	glDrawBuffer(GL_BACK);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);

}

void CDPoint::DisplayCircle(double scale,double mx,double my)
{
	int cnt = 30;
	double dAngle,dCAng;
	CDPoint ptS,ptC;
	dAngle = (PI+PI) / cnt;
	ptC += CDPoint(mx,my);
	ptS = Rotate((dAngle/2)-(PI/2),GetRad()/scale);
	dCAng = Angle(ptS);
	glBegin(GL_LINE_STRIP);		
	for(int i = 0;i< cnt+1;i++)
	{
		glVertex3d(ptS.x, ptS.y, ptS.z);
		ptS = Rotate(dAngle+dCAng,GetRad()/scale);
		dCAng += dAngle;
	}
	glEnd();
}

void CDPoint::DisplayTryangle(int noEdge,double scale)
{
	double dAngle,dCAng;
	CDPoint ptS;
	dAngle = (PI+PI) / noEdge;
	ptS = Rotate((dAngle/2)-(PI/2),GetRad()/scale);
	dCAng = Angle(ptS);
	glBegin(GL_LINE_LOOP);		
	for(int i = 0;i<noEdge;i++)
	{
		glVertex3d(ptS.x, ptS.y, ptS.z);
		ptS = Rotate(dAngle+dCAng,GetRad()/scale);
		dCAng += dAngle;
	}
	glEnd();
}

void CDPoint::DisplayPer(double scale)
{
			glBegin(GL_LINES);		
				glVertex3d(x-GetRad()/scale,y+GetRad()/scale,z);
				glVertex3d(x-GetRad()/scale,y-GetRad()/scale,z);

				glVertex3d(x-GetRad()/scale,y-GetRad()/scale,z);
				glVertex3d(x+GetRad()/scale,y-GetRad()/scale,z);

				glVertex3d(x-GetRad()/scale,y,z);
				glVertex3d(x,y,z);

				glVertex3d(x,y,z);
				glVertex3d(x,y-GetRad()/scale,z);
/*				glVertex3d(x-POINT_DRAW_SIZE,y,z);
				glVertex3d(x+POINT_DRAW_SIZE,y,z);

				glVertex3d(x,y-POINT_DRAW_SIZE,z);
				glVertex3d(x,y+POINT_DRAW_SIZE,z);
*/
				glEnd();
}
void CDPoint::DisplayTan(double scale)
{
	SetRad(GetRad()-3.);
	DisplayCircle(scale);
	SetRad(GetRad()+3.);
	glBegin(GL_LINES);		
		glVertex3d(x-((GetRad()-3)/scale),y+GetRad()/scale,z);
		glVertex3d(x+((GetRad()-3)/scale),y+GetRad()/scale,z);
	glEnd();
}

void CDPoint::DisplayDiamond(double scale)
{
	double dAngle,dCAng;
	CDPoint ptS;
	dAngle = (PI+PI) / 4;
	ptS = Move(GetRad()/scale,0);
	dCAng = 0;
	glBegin(GL_LINE_STRIP);		
	for(int i = 0;i<5;i++)
	{
		glVertex3d(ptS.x, ptS.y, ptS.z);
		ptS = Rotate(dAngle+dCAng,GetRad()/scale);
		dCAng += dAngle;
	}
	glEnd();
}


void CDPoint::DisplayOrigin(VIEW * pView, COLORREF rgbcolor,int ltype, double xx, double yy, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glPushMatrix();
	glLineWidth(2.);
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glDisable(GL_LINE_STIPPLE);
	switch(m_drawstyle)
	{
		case POINT_PERPEN:
			DisplayPer(pView->ZoomLevel);
			break;
		case POINT_TAN:
			DisplayTan(pView->ZoomLevel);
			break;
		case POINT_DIAMOND:
			DisplayDiamond(pView->ZoomLevel);
			break;
		case POINT_USUAL:
		{
			glLineWidth(1.);
			glBegin(GL_LINES);		
				glVertex3d(x-GetRad(),y,z);
				glVertex3d(x+GetRad(),y,z);

				glVertex3d(x,y-GetRad(),z);
				glVertex3d(x,y+GetRad(),z);
/*				glVertex3d(x-POINT_DRAW_SIZE,y,z);
				glVertex3d(x+POINT_DRAW_SIZE,y,z);

				glVertex3d(x,y-POINT_DRAW_SIZE,z);
				glVertex3d(x,y+POINT_DRAW_SIZE,z);
*/
				glEnd();
		}break;
		case POINT_DOT:
		{
			glBegin(GL_POINTS);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(x,y,z);
			glEnd();
		}break;
		case POINT_TRYANGLE:
			DisplayTryangle(3,pView->ZoomLevel);
		break;
		case POINT_CIR_TRYANGLE:
		{
			DisplayCircle(pView->ZoomLevel);
			DisplayTryangle(3,pView->ZoomLevel);
		}break;
		case POINT_CIR_RECT:
		{
			DisplayCircle(pView->ZoomLevel);
			DisplayTryangle(4,pView->ZoomLevel);
		}break;
		case POINT_NEAR:
		{
			CDPoint pt[4];
			double ang = PI/4.;
			pt[0] = Rotate(ang*3,GetRad()/pView->ZoomLevel);
			pt[1] = Rotate(ang,GetRad()/pView->ZoomLevel);
			pt[2] = Rotate((ang*3)+PI,GetRad()/pView->ZoomLevel);
			pt[3] = Rotate(ang+PI,GetRad()/pView->ZoomLevel);
			glBegin(GL_LINE_LOOP);		
				glVertex3d(pt[0].x, pt[0].y, pt[0].z);
				glVertex3d(pt[1].x, pt[1].y, pt[1].z);
				glVertex3d(pt[3].x, pt[3].y, pt[3].z);
				glVertex3d(pt[2].x, pt[2].y, pt[2].z);
			glEnd();
		}break;
		case POINT_CIR_CROSS:
		{
			CDPoint ptS;
			DisplayCircle(pView->ZoomLevel);
			double ang = PI/4.;
			glBegin(GL_LINES);		
				ptS = Rotate(ang,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(ang+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
			glBegin(GL_LINES);		
				ptS = Rotate(ang*3,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate((ang*3)+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
		}break;
		case POINT_CROSS:
		{
			CDPoint ptS;
			double ang = PI/4.;
			double ang1 = ang + (PI/2.);
			glBegin(GL_LINES);		
				ptS = Rotate(ang,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(ang+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
			glBegin(GL_LINES);		
				ptS = Rotate(ang1,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(ang1+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
		}break;
		case POINT_CIRCLE:
		{
			DisplayCircle(pView->ZoomLevel);
		}break;
		case POINT_RECT:
		{
			DisplayTryangle(4,pView->ZoomLevel);
/*			double dAngle,dCAng;
			CDPoint ptS;
			dAngle = (PI+PI) / 4;
			ptS = Rotate((dAngle/2)- (PI/2),m_rad);
			dCAng = Angle(ptS);
			glBegin(GL_LINE_STRIP);		
			for(int i = 0;i<5;i++)
			{
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(dAngle+dCAng,m_rad);
				dCAng += dAngle;
			}
			glEnd();
*/
		}break;
	}
	glLineWidth(1);
	glPopMatrix();
}

void CDPoint::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double xx, double yy, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glPushMatrix();
	
	glLineWidth(2.);
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glDisable(GL_LINE_STIPPLE);

//	glRotatef(xRot,1,0,0);		//I am not happy with this b'cos the rotations are always
//	glRotatef(yRot,0,1,0);		//about the origin and not about the screen center but
		glTranslated(x,y,0);
		glScaled(xScale,yScale,1.0f);
		glTranslated(-x,-y,0);

	switch(m_drawstyle)
	{
		case POINT_PERPEN:
			DisplayPer(pView->ZoomLevel);
			break;
		case POINT_TAN:
			DisplayTan(pView->ZoomLevel);
			break;
		case POINT_DIAMOND:
			DisplayDiamond(pView->ZoomLevel);
			break;
		case POINT_USUAL:
		{
			glLineWidth(1.);
			glBegin(GL_LINES);		
				glVertex3d(x-GetRad()/pView->ZoomLevel,y,z);
				glVertex3d(x+GetRad()/pView->ZoomLevel,y,z);

				glVertex3d(x,y-GetRad()/pView->ZoomLevel,z);
				glVertex3d(x,y+GetRad()/pView->ZoomLevel,z);
/*				glVertex3d(x-POINT_DRAW_SIZE,y,z);
				glVertex3d(x+POINT_DRAW_SIZE,y,z);

				glVertex3d(x,y-POINT_DRAW_SIZE,z);
				glVertex3d(x,y+POINT_DRAW_SIZE,z);
*/
				glEnd();
		}break;
		case POINT_DOT:
		{
			glBegin(GL_POINTS);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(x,y,z);
			glEnd();
		}break;
		case POINT_TRYANGLE:
			DisplayTryangle(3,pView->ZoomLevel);
		break;
		case POINT_CIR_TRYANGLE:
		{
			DisplayCircle(pView->ZoomLevel);
			DisplayTryangle(3,pView->ZoomLevel);
		}break;
		case POINT_CIR_RECT:
		{
			DisplayCircle(pView->ZoomLevel);
			DisplayTryangle(4,pView->ZoomLevel);
		}break;
		case POINT_NEAR:
		{
			CDPoint pt[4];
			double ang = PI/4.;
			pt[0] = Rotate(ang*3,GetRad()/pView->ZoomLevel);
			pt[1] = Rotate(ang,GetRad()/pView->ZoomLevel);
			pt[2] = Rotate((ang*3)+PI,GetRad()/pView->ZoomLevel);
			pt[3] = Rotate(ang+PI,GetRad()/pView->ZoomLevel);
			glBegin(GL_LINE_LOOP);		
				glVertex3d(pt[0].x, pt[0].y, pt[0].z);
				glVertex3d(pt[1].x, pt[1].y, pt[1].z);
				glVertex3d(pt[3].x, pt[3].y, pt[3].z);
				glVertex3d(pt[2].x, pt[2].y, pt[2].z);
			glEnd();
		}break;
		case POINT_CIR_CROSS:
		{
			CDPoint ptS;
			DisplayCircle(pView->ZoomLevel);
			double ang = PI/4.;
			glBegin(GL_LINES);		
				ptS = Rotate(ang,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(ang+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
			glBegin(GL_LINES);		
				ptS = Rotate(ang*3,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate((ang*3)+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
		}break;
		case POINT_CROSS:
		{
			CDPoint ptS;
			double ang = PI/4.;
			double ang1 = ang + (PI/2.);
			glBegin(GL_LINES);		
				ptS = Rotate(ang,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(ang+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
			glBegin(GL_LINES);		
				ptS = Rotate(ang1,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(ang1+PI,GetRad()/pView->ZoomLevel);
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
		}break;
		case POINT_CIRCLE:
		{
			DisplayCircle(pView->ZoomLevel);
		}break;
		case POINT_RECT:
		{
			DisplayTryangle(4,pView->ZoomLevel);
/*			double dAngle,dCAng;
			CDPoint ptS;
			dAngle = (PI+PI) / 4;
			ptS = Rotate((dAngle/2)- (PI/2),m_rad);
			dCAng = Angle(ptS);
			glBegin(GL_LINE_STRIP);		
			for(int i = 0;i<5;i++)
			{
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(dAngle+dCAng,m_rad);
				dCAng += dAngle;
			}
			glEnd();
*/
		}break;
	}
	glLineWidth(1);
	glPopMatrix();
}
#if 0
void CDPoint::DrawSnapType(VIEW * pView, COLORREF rgbcolor,int ltype, double xx, double yy, double xScale, double yScale, double Rotation,double cx,double cy)
{
	glPushMatrix();
	
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glDisable(GL_LINE_STIPPLE);

//	glRotatef(xRot,1,0,0);		//I am not happy with this b'cos the rotations are always
//	glRotatef(yRot,0,1,0);		//about the origin and not about the screen center but
		glTranslated(x,y,0);
		glScaled(xScale,yScale,1.0f);
		glTranslated(-x,-y,0);

	switch(m_drawstyle)
	{
/*		case FIND_END:
		{
			glBegin(GL_LINES);		
				glVertex3d(x-GetRad()/pView->ZoomLevel,y,z);
				glVertex3d(x+GetRad()/pView->ZoomLevel,y,z);

				glVertex3d(x,y-GetRad()/pView->ZoomLevel,z);
				glVertex3d(x,y+GetRad()/pView->ZoomLevel,z);
				glEnd();
		}break;
*/
	/*		case FIND_MID:
		{
			glBegin(GL_POINTS);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(x,y,z);
			glEnd();
		}break;
*/
		case FIND_END:
		{
			DisplayTryangle(4,pView->ZoomLevel);
		}break;
		case FIND_MID:
			DisplayTryangle(3,pView->ZoomLevel);break;
		case FIND_CEN:
			DisplayCircle(pView->ZoomLevel);break;
		case POINT_CIR_TRYANGLE:
		{
			DisplayCircle();
			DisplayTryangle(3);
		}break;
		case FIND_TAN:
		{
			DisplayCircle();
			DisplayTryangle(4,pView->ZoomLevel);
		}break;
		case FIND_INT:
		{
			CDPoint ptS;
			DisplayCircle();
			double ang = PI/4;
			glBegin(GL_LINES);		
				ptS = Rotate(ang,GetRad());
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate(ang+PI,GetRad());
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
			glBegin(GL_LINES);		
				ptS = Rotate(ang*3,GetRad());
				glVertex3d(ptS.x, ptS.y, ptS.z);
				ptS = Rotate((ang*3)+PI,GetRad());
				glVertex3d(ptS.x, ptS.y, ptS.z);
			glEnd();
		}break;
	}

	glPopMatrix();
}
#endif

void CDPoint::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation)
{
	CPoint pt1;
	pt1 = Real2Screen(pView);
	HPEN		pen, oldpen;
	pen = CreatePen(PS_SOLID, 0, rgbcolor);
	oldpen = (HPEN)SelectObject(hdc, pen);
	switch(m_drawstyle)
	{
		case POINT_CIRCLE:
			Ellipse(hdc,(int)(pt1.x-GetRad()),(int)(pt1.y+GetRad()),
							(int)(pt1.x+GetRad()),(int)(pt1.y-GetRad()));
		default:
		case POINT_USUAL:
		{
			MoveToEx(hdc,pt1.x-GetRad(),pt1.y,NULL);
			LineTo(hdc,pt1.x+GetRad(),pt1.y);
			MoveToEx(hdc,pt1.x,pt1.y-GetRad(),NULL);
			LineTo(hdc,pt1.x,pt1.y+GetRad());
		}break;
		case POINT_DOT:
		{
			SetPixel(hdc,pt1.x,pt1.y,rgbcolor);
		}break;
	}
	SelectObject(hdc, oldpen);
	DeleteObject(pen);
}

void CDPoint::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double scale;
	scale = ptBase.z;
	CDPoint pt1;
	pt1.x = this->x;
	pt1.y = this->y;

	pt1 = pt1.Scale(CDPoint(cx,cy),xScale,yScale);
	if(Rotation != 0)
	{
		pt1 = pt1.Rotate(CDPoint(cx,cy),Rotation);
	}
		pt1.x += x;
		pt1.y += y;
		CPen pen(PS_SOLID, 1, color);
		CPen *old = pDC->SelectObject(&pen);
		pt1 = pt1.Scale(ptBase,scale,scale);
		pt1 *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.top/2.));
		ptBase *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		pt1 += (ptPrintPageCenter - ptBase);
		CPoint pt2;
		pt2.x = (UINT)pt1.x;
		pt2.y = (UINT)pt1.y;
		switch(GetDrawStyle())
		{
			case POINT_USUAL:
			{
				pDC->MoveTo(pt2.x-LENGTH_PRINT,pt2.y);
				pDC->LineTo(pt2.x+LENGTH_PRINT,pt2.y);
				pDC->MoveTo(pt2.x,pt2.y-LENGTH_PRINT);
				pDC->LineTo(pt2.x,pt2.y+LENGTH_PRINT);
	//		Ellipse( hdc,pt2.x-6,pt2.y-6,pt2.x+6,pt2.y+6);
			}break;
			case POINT_DOT:
			{
				SetPixel(hdc,pt2.x,pt2.y,color);
			}break;
		}
		pDC->SelectObject(old);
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
	pDC->MoveTo(pt1.x-GetRad(),pt1.y);
	pDC->LineTo(pt1.x+GetRad(),pt1.y);
	pDC->MoveTo(pt1.x,pt1.y-GetRad());
	pDC->LineTo(pt1.x,pt1.y+GetRad());
	if(color == COLOR_INFO)
	{
		Sleep(100);
		pen.DeleteObject();
		CPen pen(PS_SOLID, 1, CadColor[m_color]);
		pOldPen = pDC->SelectObject(&pen);
		pDC->MoveTo((int)(pt1.x-GetRad()),(int)pt1.y);
		pDC->LineTo((int)(pt1.x+GetRad()),(int)pt1.y);
		pDC->MoveTo((int)(pt1.x),(int)(pt1.y-GetRad()));
		pDC->LineTo((int)(pt1.x),(int)(pt1.y+GetRad()));
	}
	pDC->SelectObject(pOldPen);
}

