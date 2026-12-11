
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "..\Interface\VC\mydrawdef.h"
#define PI   3.1415926535897932384626433832795
#define PI_RAD 0.01745329251994329576923690768489
#define PI_DEG 57.295779513082320876798154814105
#define INTS_TOL 1e-3
#define ZERO 1e-5

#define BOOL int
#define TRUE 1
#define FALSE 0
 extern "C" __declspec(dllexport) double Dist(double x1, double y1,double x2,double y2)
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
}

extern "C" __declspec(dllexport) double DistPt(MyPoint pt1,MyPoint pt2)
{
	return Dist(pt1.x,pt1.y,pt2.x,pt2.y);
}

extern "C" __declspec(dllexport) double Vector(double x1, double y1,double x2,double y2)
{
  double  Zx,Zy,vec,angle;

   Zx = x2 - x1;
   Zy = y2 - y1;
   if (Zx != 0.)
     {
	     vec = atan(Zy/Zx);
	     if ((Zx > 0.) && (Zy >= 0.))
	        { angle = vec; }
        else if ((Zx < 0.) && (Zy >= 0.)) 
				   { angle = PI + vec;  }
	      else if ((Zx < 0.) && (Zy < 0.))
				   { angle = PI + vec; }
        else 
				{angle = vec;}
	   }
	 else
		{	
	    if (Zx == 0. && Zy >= 0.) 
			    { angle = PI / 2.;}
	    else if (Zx == 0. && Zy < 0.)
				  { angle = PI / 2. + PI;}
		}
	
	 if ((angle+0.0001) < 0.) 
	      {angle = (PI * 2.) + angle;}
	 return angle;
}


extern "C" __declspec(dllexport) int IntSL2L(double a,double b,double c,double a1,double b1,double c1,double &ix,double & iy)
{
  double det, Adet;
  int km=1;
	ix = 0.;
	iy = 0.;
  det = a*b1 - a1*b;
  if (det < 0.) { Adet = 0. - det; } else { Adet = det;}
  if (Adet<0.0001) { km = 0; } 
      else
   {
     det = 1.0/det;
     ix = (b*c1 - b1*c)*det;
     iy = (a1*c - a*c1)*det;
   }
  return km;
}

extern "C" __declspec(dllexport) void PolarRad(double x, double y,double ang,double radius,
	double & px,double & py)
{
  px = x + cos(ang) * radius;
  py = y + sin(ang) * radius;
}

int cliptest(double p, double q, double u1, double u2, double &uu1, double &uu2) 
{
 double r;
 int ok = 1;
 uu1 = u1;
 uu2 = u2;
 if(p < 0)
   {
	   r = q /p;
	   if(r > u2) 
			  ok = 0;
	      else if(r > u1) uu1 = r;
	 }
	 else if( p > 0)
		 {
	     r = q / p ;
	     if(r < u1) ok = 0;
	       else if(r < u2) uu2 = r;
	   }
	    else if(q < 0) ok = 0;
  return ok;
 }	    

extern "C" __declspec(dllexport)int clipper(double mx1,double my1 ,double mx2,double my2,
	   double x1,double y1 ,double x2,double y2, MyELEMENT & ele)
{
	memset(&ele,0,sizeof(MyELEMENT));
  double u1,u2,dx,dy;
  int box_in = 1;

   ele.ptStart.x = x1;
	 ele.ptStart.y = y1;
	 ele.ptEnd.x = x2;
	 ele.ptEnd.y = y2;

   u1 = 0;
   u2 = 1;
   dx = x2-x1;
   if(cliptest(-dx,x1-mx1,u1,u2,u1,u2))
		 {
      if(cliptest(dx,mx2-x1,u1,u2,u1,u2))
			 {
				 dy = y2 -y1;
				 if(cliptest(-dy,y1-my1,u1,u2,u1,u2))
				 {
				   if(cliptest(dy,my2-y1,u1,u2,u1,u2))
				     {
						   if(u2 < 1) 
							   {
					         ele.ptEnd.x = x1 + u2 * dx;
					         ele.ptEnd.y = y1 + u2 * dy;
						     }
								if(u1 > 0)
								 {
									ele.ptStart.x = x1 + u1 * dx;
									ele.ptStart.y = y1 + u1 * dy;
								 }   
							 box_in = 1;
					   } 
				     else box_in = 0;
			   } 
				 else box_in = 0;	
		   }
	   }
	 return box_in;
}
   
extern "C" __declspec(dllexport)int pClipper(REALRECT * pm, REALRECT * pb, MyELEMENT & ele)
{
	memset(&ele,0,sizeof(MyELEMENT));
  double u1,u2,dx,dy;
  int box_in = 1;

	 ele.ptStart.x = pb->left;
	 ele.ptStart.y = pb->bottom;
	 ele.ptEnd.x = pb->right;
	 ele.ptEnd.y = pb->top;

   u1 = 0;
   u2 = 1;
   dx = pb->right-pb->left;
   if(cliptest(-dx,pb->left-pm->left,u1,u2,u1,u2))
		 {
			 if(cliptest(dx,pm->right - pb->left,u1,u2,u1,u2))
			 {
				 dy = pb->top -pb->bottom;
				 if(cliptest(-dy,pb->bottom - pm->left,u1,u2,u1,u2))
				 {
				   if(cliptest(dy,pm->top - pb->bottom,u1,u2,u1,u2))
				     {
						   if(u2 < 1) 
							   {
					         ele.ptEnd.x = pb->left + u2 * dx;
					         ele.ptEnd.y = pb->bottom + u2 * dy;
						     }
								if(u1 > 0)
								 {
									ele.ptStart.x = pb->left + u1 * dx;
									ele.ptStart.y = pb->bottom + u1 * dy;
								 }   
							 box_in = 1;
					   } 
				     else box_in = 0;
			   } 
				 else box_in = 0;	
		   }
	   }
	 return box_in;
}
   
extern "C" __declspec(dllexport) double str2double(char * lpStr,double & smallRad)
{
	double rad;
/*	CString str = GetGridData_2(GetMachineID(),no,10);
	double rad;
	int n;
	srad = raddefault;
	n = str.Find('/');
	if(n < 0)
	{
		rad = _tstof(str);
		return rad;
	}
	CString s = str.Left(n);
	rad = _tstof(s);
	str.Delete(0,n+1);
	srad = _tstof(str);
*/
	return 0;
}

extern "C" __declspec(dllexport) double deg2rad(double dDeg)
{
	double dRad;
	dRad = dDeg * PI_RAD;
	return dRad;
}

extern "C" __declspec(dllexport) double rad2deg2(double dRad)
{
	double dDeg;
	dDeg = dRad * PI_DEG;
	return dDeg;
}
/*
extern "C" __declspec(dllexport) double BetweenAngAbs(double a1,double a2)
{
	if(a1 < 0.)
		a1 = a1 + PI + PI;
	else if(a1 > (PI + PI))
		a1 = a1 - PI - PI;

	if(a2 < 0.)
		a2 = a2 + PI + PI;
	else if(a2 > (PI + PI))
		a2 = a2 - PI - PI;

	double a3;
  a3 = a2 - a1;
  if(a3 < 0.)
		a3 += (PI * 2.);
//  a3 = PI - a3;
  if(fabs(a2-a1) < 0.001)
	{
		return 180.;
	}
	else if(fabs(fabs(a3) - PI) < 0.001)
	{
		return  0.;
	}
	else
	{
		if(a3 > PI)
			a3 = (PI + PI) - a3;
		a3 = a3 * PI_DEG;
	}
	return a3;
}
*/
extern "C" __declspec(dllexport) double BetweenAngAbs(double a1,double a2)
{
	if(a1 < 0.)
		a1 = a1 + PI + PI;
	else if(a1 > (PI + PI))
		a1 = a1 - PI - PI;

	if(a2 < 0.)
		a2 = a2 + PI + PI;
	else if(a2 > (PI + PI))
		a2 = a2 - PI - PI;

	double a3,a4;
  a3 = a2 - a1;
  if(a3 < 0.)
		a3 += (PI * 2.);
  a3 = PI - a3;
  if(fabs(a2-a1) < 0.0001)
		a3 = PI;
	else if(fabs((fabs(a2-a1) - PI)) < 0.0001)
	{
		return 0.;
	}
	a4 = fabs(a3) * PI_DEG;
	return a4;
}
extern "C" __declspec(dllexport) double BetweenAng(double a1,double a2)
{
	double ang;
	ang = a2 - a1;
	if(ang < 0.)
		ang = ang + PI + PI;
	return ang;
}

extern "C" __declspec(dllexport) double BetweenAngDir(int dir,double a1,double a2)
{
	double ang;
	if(dir == 1)
		ang = a2 - a1;
	else
		ang = a1 - a2;
	if(ang < 0.)
		ang = ang + PI + PI;
	if(fabs(ang) < 1e-10) 
		ang = PI + PI;
	return ang;
}

extern "C" __declspec(dllexport) double BetweenAngSmall(double a1, double a2)
{
  double a3;
	a3	= a2 - a1;
  if(a3 < 0.)
		a3 = a3 + PI + PI;
	if(a3 > PI) 
		a3 = PI + PI - a3;
  return a3;
}


extern "C" __declspec(dllexport) double angb(double a1,double a2)
{
  double a3,a4 ;
	if(a1 < 0.)
		a1 = a1 + PI + PI;
	else if(a1 > (PI + PI))
		a1 = a1 - PI - PI;

	if(a2 < 0.)
		a2 = a2 + PI + PI;
	else if(a2 > (PI + PI))
		a2 = a2 - PI - PI;

	a3	= a2 - a1;
  if(a3 < 0.0)
		a4 = a3 + PI + PI;
	else a4 = a3;
  return a4;
}

extern "C" __declspec(dllexport) int DetectRectIn(double x1,double y1,double x2,double y2,double tx,double ty) 
{
  short  aa1;
	double MinX,MinY,MaxX,MaxY;
	int rt;
	 if(x1 < x2)
	 {
		 MinX = x1;
		 MaxX = x2;
	 }
	 else
	 {
		 MinX = x2;
		 MaxX = x1;
	 }

	 if(y1 < y2)
	 {
		 MinY = y1;
		 MaxY = y2;
	 }
	 else
	 {
		 MinY = y2;
		 MaxY = y1;
	 }

	if(tx < MinX) 
			aa1 = 1;
   else if(tx > MaxX)
      aa1 = 2;
	 else aa1 = 0;

   if(ty < MinY) aa1 = aa1 + 4;
   else if(ty > MaxY) aa1 = aa1 + 8;

   if(aa1 == 0) 
		 rt = 1;
	 else 
		 rt = 0;

	 return rt;
}

extern "C" __declspec(dllexport) int DetectLine2In(double x1,double y1,double x2,double y2,double 
	    sx,double sy,double ex,double ey, MyELEMENT  &eleNew) 

{ 
	memset(&eleNew,0,sizeof(MyELEMENT));
	 double MinX,MinY,MaxX,MaxY;
	 short aa1,bb1;
	 int ok = 1;
	 if(x1 < x2)
	 {
		 MinX = x1;
		 MaxX = x2;
	 }
	 else
	 {
		 MinX = x2;
		 MaxX = x1;
	 }

	 if(y1 < y2)
	 {
		 MinY = y1;
		 MaxY = y2;
	 }
	 else
	 {
		 MinY = y2;
		 MaxY = y1;
	 }
	 if(sx < MinX)
	   aa1 = 1;
     else if(sx > MaxX) 
			 aa1 = 2;
	     else aa1 = 0;

	 if(sy < MinY) 
    aa1 = aa1 + 4;
  else if(sy > MaxY)
		     aa1 = aa1 + 8;
    
  if(ex < MinX) 
     bb1 = 1;
     else if(ex > MaxX) 
		    bb1 = 2;
	      else bb1 = 0;
  
	if(ey < MinY) 
		bb1 = bb1 + 4;
    else if(ey > MaxY) bb1 = bb1 + 8;

	if((aa1 != 0) || (bb1 !=0))
	{
		if ((aa1 & bb1) == 0)
		{
			clipper(MinX,MinY,MaxX,MaxY,sx,sy,ex,ey,eleNew);
			ok = 1;
			if ((Dist(sx,sy,eleNew.ptStart.x,eleNew.ptStart.y)+
					Dist(ex,ey,eleNew.ptEnd.x,eleNew.ptEnd.y)) < 1e-3)
			{
				if ((aa1 || bb1 ) != 0) ok = 0;
			}
		} 
		else 
		{
			eleNew.ptStart.x = sx;
			eleNew.ptStart.y = sy;
			eleNew.ptEnd.x = ex;
			eleNew.ptEnd.y = ey;
			ok = 0;
		}		      
	}
	else
	{
////////// 두점 모두 window안에 있다.  //////////
		eleNew.ptStart.x = sx;
		eleNew.ptStart.y = sy;
		eleNew.ptEnd.x = ex;
		eleNew.ptEnd.y = ey;
		ok = 1;
  }
return ok;
}

extern "C" __declspec(dllexport) int pDetectLine2In(REALRECT * pBound,REALRECT * pRect, MyELEMENT  &eleNew) 

{ 
	memset(&eleNew,0,sizeof(MyELEMENT));
	 double MinX,MinY,MaxX,MaxY;
	 short aa1,bb1;
	 int ok = 1;
	 if(pBound->left < pBound->right)
	 {
		 MinX = pBound->left;
		 MaxX = pBound->right;
	 }
	 else
	 {
		 MinX = pBound->right;
		 MaxX = pBound->left;
	 }

	 if(pBound->bottom < pBound->top)
	 {
		 MinY = pBound->bottom;
		 MaxY = pBound->top;
	 }
	 else
	 {
		 MinY = pBound->top;
		 MaxY = pBound->bottom;
	 }
	 if(pRect->left < MinX)
	   aa1 = 1;
     else if(pRect->left > MaxX) 
			 aa1 = 2;
	     else aa1 = 0;

	 if(pRect->bottom < MinY) 
    aa1 = aa1 + 4;
  else if(pRect->bottom > MaxY)
		     aa1 = aa1 + 8;
    
	 if(pRect->right < MinX) 
     bb1 = 1;
    else if(pRect->right > MaxX) 
	    bb1 = 2;
    else bb1 = 0;
  
	if(pRect->top < MinY) 
		bb1 = bb1 + 4;
   else if(pRect->top > MaxY) bb1 = bb1 + 8;

	if((aa1 != 0) || (bb1 !=0))
	{
		if ((aa1 & bb1) == 0)
		{
			pClipper(pBound,pRect,eleNew);
			ok = 1;
			if ((Dist(pRect->left,pRect->bottom,eleNew.ptStart.x,eleNew.ptStart.y)+
					Dist(pRect->right,pRect->top,eleNew.ptEnd.x,eleNew.ptEnd.y)) < 1e-3)
			{
				if ((aa1 || bb1 ) != 0) ok = 0;
			}
		} 
		else 
		{
			eleNew.ptStart.x = pRect->left;
			eleNew.ptStart.y = pRect->bottom;
			eleNew.ptEnd.x = pRect->right;
			eleNew.ptEnd.y = pRect->top;
			ok = 0;
		}		      
	}
	else
	{
////////// 두점 모두 window안에 있다.  //////////
		eleNew.ptStart.x = pRect->left;
		eleNew.ptStart.y = pRect->bottom;
		eleNew.ptEnd.x = pRect->right;
		eleNew.ptEnd.y = pRect->top;
		ok = 1;
  }
return ok;
}

extern "C" __declspec(dllexport) void middleline(double x1,double y1,
	                             double x2,double y2,double & mx,double & my)
{
  double d,ang;
	mx = (x2+x1)/2.;
	my = (y2+y1)/2.;
//  d = Dist(x1,y1,x2,y2);
//  d = d/2.;
//  ang = Vector(x1,y1,x2,y2);
//	PolarRad(x1,y1,ang,d,Ipt.x,Ipt.y);
}

extern "C" __declspec(dllexport) void SwapPoint(double a1,double a2,double & a3,double & a4)
{
	a3 = a2;
	a4 = a1;
}

extern "C" __declspec(dllexport) void Pointfn(double x1,double y1,double x2,double y2,double & a,double & b,double &c )
{
	double ax,ay,rr;
	ax = x1 - x2;
	ay = y1 - y2;
	rr = ax*ax+ay*ay;
	if (rr > 1e-10)
	{
		rr = 1. /sqrt(rr);
		a = -ay * rr;
		b = ax * rr;
		c = (x2*y1-x1*y2)*rr;
	}
	return;
}
extern "C" __declspec(dllexport) double GetTolerance(double Radius, double Tol)
{
  double Dtr5 = PI_RAD / 5;
  double Bot,angle;
  if (Radius < 2) Radius = 2; 
  Bot = Radius-Tol;
  if (Bot <= 0.01) return Dtr5;
  double h = sqrt((Radius*Radius)-(Bot*Bot));
  angle = atan(h/Bot);
  if (angle < Dtr5) angle = Dtr5;
	return angle;
}

extern "C" __declspec(dllexport) void LineEquation(double x1,double y1,double x2,double y2,double& a, double& b, double& c)
{
 double ax,ay,rr;

  ax = x1 - x2;
  ay = y1 - y2;
  rr = ax*ax+ay*ay;
  if (rr > 1e-7)
	{
    rr = 1. /sqrt(rr);
	  a = -ay * rr;
	  b = ax * rr;
	  c = (x2 * y1 - x1 * y2)*rr;
	}
}

extern "C" __declspec(dllexport) void EqToPara(double a, double b,double c,MyPoint &lxy, MyPoint &lfg)
{
  double sector,root;

  root = (a*a)+(b*b);
  root = 1.0/root;
  sector=-c*root;
  root=sqrt(root);
  lxy.x = a*sector;
  lxy.y = b*sector;
  lfg.x = b*root;
  lfg.y = -a*root;
}

extern "C" __declspec(dllexport) int IntSL2CFun(double a,double b,double c, MyPoint ptCnt, double dRad,MyPoint & ptInt,MyPoint & ptInt2)
{
	double xj0,yj0,root,t1,t2;
	int rt = 0;
	MyPoint lxy,lfg;
  double fsq,gsq,fgsq,fygx,fxgy,fginv;
  EqToPara(a,b,c,lxy,lfg);
  fsq = lfg.x*lfg.x;
  gsq = lfg.y*lfg.y;					 
  fgsq = fsq + gsq;
  if(fgsq>=INTS_TOL) 
	 {
	   xj0 = ptCnt.x - lxy.x;
	   yj0 = ptCnt.y - lxy.y;
	   fygx = lfg.x*yj0 - lfg.y*xj0;
	   root = (dRad*dRad) * fgsq - fygx*fygx;
	   if(root< -INTS_TOL) 
			 rt = 0; 
	   else
		  {
		   fxgy = lfg.x * xj0 + lfg.y * yj0;
		   if(root<INTS_TOL)
			 {
				 rt = 1;
				 t1 = fxgy/fgsq;
				 ptInt.x = lxy.x + lfg.x * t1;
				 ptInt.y = lxy.y + lfg.y * t1;
         ptInt2 = ptInt;
			 }
		  else
	     {
				 rt = 2;
				 root = sqrt(root);
				 fginv = 1.0/fgsq;
				 t1 = (fxgy - root)*fginv;
				 t2 = (fxgy + root)*fginv;
				 ptInt.x = lxy.x + lfg.x * t1;
				 ptInt.y = lxy.y + lfg.y * t1;
				 ptInt2.x = lxy.x + lfg.x * t2;
				 ptInt2.y = lxy.y + lfg.y * t2;
				 if(DistPt(ptInt,ptInt2) <= INTS_TOL)
					rt = 1;
		    }
    }
  }
	return rt;
}

extern "C" __declspec(dllexport) int IntSC2C(MyPoint pt1st, double c1r,MyPoint pt2nd, double c2r, MyPoint & pt1,MyPoint &pt2)
{
	/*
	  style = 교점 갯수
		Strp = 첫번째 교점
		Endp = 두번째 교점
	*/
	int rt;
	double rksq,rlsq,xlk,ylk,distsq,distinv;
  double root,delrsq,sumrsq,scl,xfac,yfac;
	double c1x,c1y,c2x,c2y;

	c1x = pt1st.x;
	c1y = pt1st.y;
	c2x = pt2nd.x;
	c2y = pt2nd.y;

  rksq = c1r*c1r;
  rlsq = c2r*c2r;
  xlk  = c2x - c1x;
  ylk  = c2y - c1y;
  distsq = (xlk*xlk) + (ylk*ylk);
  if (distsq<1.e-8) 
	{
		rt =3;
		pt1 = pt1st;
		pt2 = pt2nd;
		return 0;
	}
  else
	 {
		 delrsq = rlsq - rksq;
		 sumrsq = rksq + rlsq;
		 root   = 2.0*sumrsq*distsq - (distsq*distsq) - (delrsq*delrsq);
		 double zz1 = Dist(c1x,c1y,c2x,c2y);
		 double zz = zz1 - (c1r + c2r);
		 if(zz > INTS_TOL)
			{
				 rt = 0; 
				 return 0;
			 }  
			 zz = fabs(c1r-c2r);
			 zz1 = zz - zz1;
			 if(zz1 > INTS_TOL)
			 {
			   rt=0;
				 return 0;
			  }
       else
	     {
				 distinv = 0.5/distsq;
				 scl	 = 0.5 - delrsq*distinv;
				 pt1.x	= xlk*scl + c1x;
				 pt1.y	= ylk*scl + c1y;
				 if(root<1.e-8)
				 {
					 rt = 1;
					 pt2 = pt1;
				 }
				 else
				 {
						rt = 2;
						root = distinv*sqrt(root);
						xfac = xlk*root;
						yfac = ylk*root;
						pt2.x = pt1.x + yfac;
						pt2.y = pt1.y - xfac;
						pt1.x = pt1.x - yfac;
						pt1.y = pt1.y + xfac;
						if(DistPt(pt1,pt2) <= ZERO)
							rt = 1;
					} // of root<tol 
	      } // of root<-tol 
    } // of dist<tol 
	return rt;
 } // of PROCEDURE IntCircleToCircle 

extern "C" __declspec(dllexport) void GetNearPoint(double x1,double y1,double x2,double y2,double px,double py,double & nx,double & ny)
{
	double a,b,c,t,u;
	LineEquation(x1,y1,x2,y2,a,b,c);
	t = a*px+b*py+c;
	u = a*a+b*b;
	// 직교점
	nx = px - a*t/u;
	ny = py - b*t/u;
}

extern "C" __declspec(dllexport) int IsPtOn(double x1,double y1,double x2,double y2,double px,double py)
{
	double t,d1,d2,s;
	t = Dist(x1,y1,x2,y2);
	d1 = Dist(x1,y1,px,py);
	d2 = Dist(x2,y2,px,py);
	s = t - (d1+d2);
	if(fabs(s) < ZERO)
		return 1;
	return 0;
}

extern "C" __declspec(dllexport) double GetCenptRad(MyPoint pt1,MyPoint pt2, MyPoint pt3,MyPoint & ptCen)
{
 double x12,y12,x13,y13;
 x12 = pt2.x - pt1.x;
 y12 = pt2.y - pt1.y;
 x13 = pt3.x - pt1.x;
 y13 = pt3.y - pt1.y;
 double rad;
 double cr = x12*y13-x13*y12;
 if(fabs(cr) < 1.e-10) 
	 return FALSE;
 else
 {    
	 double Di = 0.5 / cr;
	 double r12 = x12 * x12 + y12 * y12;
	 double r13 = x13 * x13 + y13 * y13;
	 double XT = Di * (r12 * y13 - r13 * y12);
	 double YT = Di * (r13 * x12 - r12 * x13);
	 double RT = (XT * XT + YT * YT);
 	 ptCen.x = XT + pt1.x;
 	 ptCen.y = YT + pt1.y;
	 rad = fabs(sqrt(RT));
   return rad;
 }
}

extern "C" __declspec(dllexport) MyPoint Circle3Point(MyPoint pt1,MyPoint pt2,MyPoint pt3, double &rad)
{
	MyPoint ptCen;
	rad = 0.;
	ptCen.x = ptCen.y = ptCen.z = 0;
	double x12,y12,x13,y13;
	x12 = pt2.x - pt1.x;
	y12 = pt2.y - pt1.y;
	x13 = pt3.x - pt1.x;
	y13 = pt3.y - pt1.y;
	double cr = x12*y13-x13*y12;
	if(fabs(cr) < 1e-10) return ptCen;
	else
	{    
		double Di = 0.5 / cr;
		double r12 = x12 * x12 + y12 * y12;
		double r13 = x13 * x13 + y13 * y13;
		double XT = Di * (r12 * y13 - r13 * y12);
		double YT = Di * (r13 * x12 - r12 * x13);
		double RT = (XT * XT + YT * YT);
 		ptCen.x = XT + pt1.x;
 		ptCen.y = YT + pt1.y;
		rad = fabs(sqrt(RT));
	}
	return ptCen;
}

extern "C" __declspec(dllexport) BOOL GetCircle3Point(double x1, double y1,double x2,double y2,double x3,double y3,double & cx,double & cy,double &rad)
{
	rad = 0.;
	cx = cy = 0;
	double x12,y12,x13,y13;
	x12 = x2 - x1;
	y12 = y2 - y1;
	x13 = x3 - x1;
	y13 = y3 - y1;
	double cr = x12*y13-x13*y12;
	if(fabs(cr) < 1e-10) return FALSE;
	else
	{    
		double Di = 0.5 / cr;
		double r12 = x12 * x12 + y12 * y12;
		double r13 = x13 * x13 + y13 * y13;
		double XT = Di * (r12 * y13 - r13 * y12);
		double YT = Di * (r13 * x12 - r12 * x13);
		double RT = (XT * XT + YT * YT);
 		cx = XT + x1;
 		cy = YT + y1;
		rad = fabs(sqrt(RT));
	}
	return TRUE;
}





