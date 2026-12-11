#include "StdAfx.h"
#include "CreateSpline.h"


CCreateSpline_NURBS::CCreateSpline_NURBS(void)
{
}


CCreateSpline_NURBS::~CCreateSpline_NURBS(void)
{
}

#if 0

/*********************************************************************

 Simple b-spline curve algorithm

 Copyright 1994 by Keith Vertanen (vertankd@cda.mrs.umn.edu)

 Released to the public domain (your mileage may vary)

**********************************************************************/

CBSpline::CBSpline() : CArc()
{
  m_t=4;           // degree of polynomial = t-1
	m_style = 353;
	MsgNumber = IDS_MESSAGE_29;
	MsgNumberExtra = IDS_MESSAGE_28;
  m_bExecConti = TRUE;
	bFindedEnt = TRUE; 
  m_pArrPt = new CPtrArray();
/*
  SetNumberofElement();
	MakeBspline();
*/
}

CBSpline::~CBSpline()
{
	delete pts;

	int no = m_pArrPt->GetSize();
	for(int i = 0; i < no; i++)
		 delete (CDPoint *)m_pArrPt->GetAt(i);
	m_pArrPt->RemoveAll();
	delete m_pArrPt;
//	 arrpt.RemoveAll();
}

void CBSpline::SetNumberofElement()
{
  m_resolution = m_n * 5;  // how many points our in our output array
}


void CBSpline::MakeBspline()
{
  pts=new point[m_n+1];
	CDPoint * pt;
	int i;
	for(i = 0; i < m_n; i++)
	{
		pt = (CDPoint *)m_pArrPt->GetAt(i);
	  pts[i].x=pt->x;  pts[i].y=pt->y;  pts[i].z=0;
	}
/*
  pts=new point[m_n+1];
  pts[0].x=10;  pts[0].y=100;  pts[0].z=0;
  pts[1].x=200;  pts[1].y=100;  pts[1].z=0;
  pts[2].x=345;  pts[2].y=300;  pts[2].z=0;
  pts[3].x=400;  pts[3].y=250;  pts[3].z=0;
  pts[4].x=500;  pts[4].y=550;  pts[4].z=0;
  pts[5].x=550;  pts[5].y=150;  pts[5].z=0;
  pts[6].x=570;  pts[6].y=50;   pts[6].z=0;
  pts[7].x=600;  pts[7].y=100;  pts[7].z=0;

	CDraw * pDraw;
	for(int ii = 0; ii < 7; ii++)
	{
		pDraw = new CLineOne(CDPoint(pts[ii].x,pts[ii].y),CDPoint(pts[ii+1].x,pts[ii+1].y));
	  m_pFrame->m_pDoc->m_pDArray->GetAt(G_Layer)->Add(pDraw);
	}
*/
  point *out_pts;
  out_pts = new point[m_resolution];

  bspline(m_n, m_t, pts, out_pts, m_resolution);
  for (i=0; i < m_resolution; i++)
  {
    m_pMath->PickPoint(CDPoint(out_pts[i].x,out_pts[i].y));
  }
	delete out_pts;
}


void CBSpline::bspline(int n, int t, point *control, point *output, int num_output)
{
//
//Parameters:
//  n          - the number of control points minus 1
//  t          - the degree of the polynomial plus 1
//  control    - control point array made up of point stucture
//  output     - array in which the calculate spline points are to be put
//  num_output - how many points on the spline are to be calculated

//Pre-conditions:
//  n+2>t  (no curve results if n+2<=t)
//  control array contains the number of points specified by n
//  output array is the proper size to hold num_output point structures
//
  int *u;
  double increment,interval;
  point calcxyz;
  int output_index;

  u=new int[n+t+1];
  compute_intervals(u, n, t);

  increment=(double) (n-t+2)/(num_output-1);  // how much parameter goes up each time
  interval=0;

  for (output_index=0; output_index<num_output-1; output_index++)
  {
    compute_point(u, n, t, interval, control, &calcxyz);
    output[output_index].x = calcxyz.x;
    output[output_index].y = calcxyz.y;
    output[output_index].z = calcxyz.z;
    interval=interval+increment;  // increment our parameter
  }
  output[num_output-1].x=control[n].x;   // put in the last point
  output[num_output-1].y=control[n].y;
  output[num_output-1].z=control[n].z;

  delete u;
}

double CBSpline::blend(int k, int t, int *u, double v)  // calculate the blending value
{
  double value;

  if (t==1)			// base case for the recursion
  {
    if ((u[k]<=v) && (v<u[k+1]))
      value=1;
    else
      value=0;
  }
  else
  {
    if ((u[k+t-1]==u[k]) && (u[k+t]==u[k+1]))  // check for divide by zero
      value = 0;
    else
    if (u[k+t-1]==u[k]) // if a term's denominator is zero,use just the other
      value = (u[k+t] - v) / (u[k+t] - u[k+1]) * blend(k+1, t-1, u, v);
    else
    if (u[k+t]==u[k+1])
      value = (v - u[k]) / (u[k+t-1] - u[k]) * blend(k, t-1, u, v);
    else
      value = (v - u[k]) / (u[k+t-1] - u[k]) * blend(k, t-1, u, v) +
	      (u[k+t] - v) / (u[k+t] - u[k+1]) * blend(k+1, t-1, u, v);
  }
  return value;
}

void CBSpline::compute_intervals(int *u, int n, int t)   // figure out the knots
{
  int j;

  for (j=0; j<=n+t; j++)
  {
    if (j<t)
      u[j]=0;
    else
    if ((t<=j) && (j<=n))
      u[j]=j-t+1;
    else
    if (j>n)
      u[j]=n-t+2;  // if n-t=-2 then we're screwed, everything goes to 0
  }
}

void CBSpline::compute_point(int *u, int n, int t, double v, point *control,
			point *output)
{
  int k;
  double temp;

  // initialize the variables that will hold our outputted point
  output->x=0;
  output->y=0;
  output->z=0;

  for (k=0; k<=n; k++)
  {
    temp = blend(k,t,u,v);  // same blend is used for each dimension coordinate
    output->x = output->x + (control[k]).x * temp;
    output->y = output->y + (control[k]).y * temp;
    output->z = output->z + (control[k]).z * temp;
  }
}

void CBSpline::OnLButtonDown(UINT nFlags, CDPoint pt, BOOL bIsKeyIn)
{
  CArc::OnLButtonDown(nFlags, pt,bIsKeyIn);
	if(m_bIsFirst)
		m_pMath->PickPoint(m_ptOrigin);
  else if(m_bIsFinish)
	{
		m_pFrame->m_pDoc->m_pDArray->ChainElementOutPoint(m_ptstMouse,m_ptndMouse,m_pEle1st,m_pEle2nd,m_pArrPt);
		m_n = m_pArrPt->GetSize();
	  SetNumberofElement();
		MakeBspline();
		m_bIsFinish = FALSE;
		m_pFrame->m_pTDlg->OnTool2(G_CurrentID);
	}
}


///////////////////////////////////////////////////////////////
// 베이저 곡선
CFerguson::CFerguson()
{
	m_style = 354;
	m_pArrPt = new CPtrArray();
	bFindedEnt = TRUE; 
}

CFerguson::~CFerguson()
{
	for(int i = 0; i < m_no; i++)
		delete (CDPoint *)m_pArrPt->GetAt(i);
	m_pArrPt->RemoveAll();
	delete m_pArrPt;
}

double CFerguson::Hermit(int i,double u)
{ // 퍼거슨 블렌딩 함수
	double uu;
	switch(i)
	{
		case 0:
			uu = 2*u*u*u - 3*u*u + 1;
			break;
		case 1:
			uu = -2*u*u*u + 3*u*u;
			break;
		case 2:
			uu = u*u*u - 2*u*u + u;
			break;
		case 3:
			uu = u*u*u - u*u;
			break;
		default:
			uu = 0;
			break;
	}
	return uu;
}


double CFerguson::CalcFerguson(double p0,double p1,double t0,double t1,double u)
{
	double r;
	r= p0 * Hermit(0,u);
	r += p1 * Hermit(1,u);
	r += t0 * Hermit(2,u);
	r += t1 * Hermit(3,u);
	return r;
}

void CFerguson::OnLButtonDown(UINT nFlags, CDPoint pt, BOOL bIsKeyIn)
{
  CArc::OnLButtonDown(nFlags, pt,bIsKeyIn);
	if(m_bIsFirst)
		m_pMath->PickPoint(m_ptOrigin);
  else if(m_bIsFinish)
	{
		m_pFrame->m_pDoc->m_pDArray->ChainElementOutPoint(m_ptstMouse,m_ptndMouse,m_pEle1st,m_pEle2nd,m_pArrPt);
		m_no = m_pArrPt->GetSize();
		double u;
		CDPoint pt;
		CDPoint * pt0, * pt1, * pt2, * pt3;
		for(int i = 0; i < m_no-3; i++)
		{
			pt0 = (CDPoint *)m_pArrPt->GetAt(i);
			pt1 = (CDPoint *)m_pArrPt->GetAt(i+1);
			pt2 = (CDPoint *)m_pArrPt->GetAt(i+2);
			pt3 = (CDPoint *)m_pArrPt->GetAt(i+3);
			for(u=0; u <=1.001; u+=0.05)
			{
				pt.x = CalcFerguson(pt0->x,pt2->x,(pt1->x-pt0->x),(pt3->x-pt2->x),u);
				pt.y = CalcFerguson(pt0->y,pt2->y,(pt1->y-pt0->y),(pt3->y-pt2->y),u);
				pt.Draw();
			}
		}
		m_bIsFinish = FALSE;
		m_pFrame->m_pTDlg->OnTool2(G_CurrentID);
	}
}


///////////////////////////////////////////////////////////////
// 자유곡선
CBezierComplex::CBezierComplex()
{
	m_style = 354;
	MsgNumber = IDS_MESSAGE_29;
	m_pArrPt = new CPtrArray();
	bFindedEnt = TRUE; 
	m_no = 0;
	ItemMode = MY_LINE | MY_POINT;
}

CBezierComplex::~CBezierComplex()
{
	for(int i = 0; i < m_no; i++)
		delete (CDPoint *)m_pArrPt->GetAt(i);
	m_pArrPt->RemoveAll();
	delete m_pArrPt;
}

double CBezierComplex::Bernstein(int i,double u)
{
	double ub = 1.-u;
	switch (i)
	{
		case 0:
			return ub*ub*ub;
		case 1:	 
			return 3.*ub*ub*u;
		case 2:
			return 3.*ub*u*u;
		case 3:
			return u*u*u;
		default :
			return 0;
	}
}

CDPoint CBezierComplex::Get_Bezier_Vertex(double u)
{
	CDPoint pt;
	double B[4];
	int i;
	for(i=0; i<4; i++)
		B[i] = Bernstein(i,u);
	pt.x = 0.;
	pt.y = 0.;

	for(i=0; i<4; i++)
	{
		pt.x += B[i] * (Control_Point[i].x);
		pt.y += B[i] * (Control_Point[i].y);
	}
	return pt;
}

void CBezierComplex::Draw_Bezier()
{
	double l,t1,t2,u;
	CDPoint * ptm1, * pt0, * pt1, * pt2;
	CDPoint * pt;
	CDPoint T[2];
	CPtrArray * m_pArrBezierPt = new CPtrArray();
	int i;

	for(i=1; i < m_no-2; i++)
	{
		ptm1 = (CDPoint *)m_pArrPt->GetAt(i-1);
		pt0 = (CDPoint *)m_pArrPt->GetAt(i);
		pt1 = (CDPoint *)m_pArrPt->GetAt(i+1);
		pt2 = (CDPoint *)m_pArrPt->GetAt(i+2);

		l = sqrt(pow(pt1->x - pt0->x,2.) + pow(pt1->y - pt0->y,2.));
		t1 = sqrt(pow(pt1->x - ptm1->x,2.) + pow(pt1->y - ptm1->y,2.));
		t2 = sqrt(pow(pt2->x - pt0->x,2.) + pow(pt2->y - pt0->y,2.));
		T[0].x = l * (pt1->x - ptm1->x) /t1;
		T[0].y = l * (pt1->y - ptm1->y) /t1;
		T[1].x = l * (pt2->x - pt0->x) /t1;
		T[1].y = l * (pt2->y - pt0->y) /t1;

		Control_Point[0].x = pt0->x;
		Control_Point[0].y = pt0->y;
		Control_Point[3].x = pt1->x;
		Control_Point[3].y = pt1->y;
		Control_Point[1].x = Control_Point[0].x + (1./3.) * T[0].x;
		Control_Point[1].y = Control_Point[0].y + (1./3.) * T[0].y;
		Control_Point[2].x = Control_Point[3].x - (1./3.) * T[1].x;
		Control_Point[2].y = Control_Point[3].y - (1./3.) * T[1].y;

		for(int j=0; j <= 16;j++)
		{
			pt = new CDPoint();
			u = 1./16.*j;
			*pt = Get_Bezier_Vertex(u);
			if(j < 16)
				m_pArrBezierPt->Add(pt);
			else if(i < m_no - 3)
				delete pt;
		}
	}

	m_pArrBezierPt->Add(pt);

	int n = m_pArrBezierPt->GetSize();
	CDPoint ptmir, ptCen, ptNew;
	CCirclePPP circle;
	pt0 = (CDPoint *)m_pArrBezierPt->GetAt(0);
	pt1 = (CDPoint *)m_pArrBezierPt->GetAt(1);
	pt2 = (CDPoint *)m_pArrBezierPt->GetAt(2);
	circle.m_ptapMouse = *pt0;
	circle.m_ptstMouse = *pt1;
	circle.CalcuCenptRad(*pt2);
	ptCen = circle.GetOriginPoint();
	double rad,ang1,ang2,ba1,ba2;
	CArcCenRad * pCir;
	for(i = 1; i < n-1; i++)
	{
		ptNew = m_pFrame->m_pMath->GetMirror(*pt0,ptCen,*pt1);
		circle.m_ptapMouse = *pt0;
		circle.m_ptstMouse = *pt1;
		circle.CalcuCenptRad(ptNew);
		ptCen = circle.GetOriginPoint();
		rad = circle.GetRadius();
		ang1 = ptCen.Angle(*pt0);
		ang2 = ptCen.Angle(*pt1);
		ba1 = m_pFrame->m_pMath->BetweenAng(ang1,ang2);
		ba2 = m_pFrame->m_pMath->BetweenAng(ang2,ang1);
		if(ba1 < ba2)
			pCir = new CArcCenRad(ptCen,ang1,ang2,rad);
		else
			pCir = new CArcCenRad(ptCen,ang2,ang1,rad);
		m_pFrame->m_pDoc->m_pDArray->AddDraw(G_Layer,pCir);
		ptCen = pCir->m_ptOrigin;
		pt0 = (CDPoint *)m_pArrBezierPt->GetAt(i);
		pt1 = (CDPoint *)m_pArrBezierPt->GetAt(i+1);
	}
// 마지막 원호를 그린다.
	pt0 = (CDPoint *)m_pArrBezierPt->GetAt(n-1);
	pt1 = (CDPoint *)m_pArrBezierPt->GetAt(n-2);
	ptNew = m_pFrame->m_pMath->GetMirror(*pt0,ptCen,*pt1);
	circle.m_ptapMouse = *pt0;
	circle.m_ptstMouse = *pt1;
	circle.CalcuCenptRad(ptNew);
	ptCen = circle.GetOriginPoint();
	rad = circle.GetRadius();
	ang1 = ptCen.Angle(*pt0);
	ang2 = ptCen.Angle(*pt1);
	ba1 = m_pFrame->m_pMath->BetweenAng(ang1,ang2);
	ba2 = m_pFrame->m_pMath->BetweenAng(ang2,ang1);
	if(ba1 < ba2)
		pCir = new CArcCenRad(ptCen,ang1,ang2,rad);
	else
		pCir = new CArcCenRad(ptCen,ang2,ang1,rad);
	m_pFrame->m_pDoc->m_pDArray->AddDraw(G_Layer,pCir);
/////////////

	for(i = 0; i < n; i++)
	{  // Array내의 포인터를 지운다.
		delete (CDPoint *)m_pArrBezierPt->GetAt(i);
	}
	m_pArrBezierPt->RemoveAll();
	delete m_pArrBezierPt;
	return;
}

void CBezierComplex::OnLButtonDown(UINT nFlags, CDPoint pt, BOOL bIsKeyIn)
{
  CArc::OnLButtonDown(nFlags, pt,bIsKeyIn);
	if(!m_bIsFirst && !m_bIsFinish)
	{
		if(m_pEle1st->GetShapeType() == MY_LINE)
			ItemMode = MY_LINE;
		else
			ItemMode = MY_POINT;
	}
	else if(m_bIsFirst)
		m_pMath->PickPoint(m_ptOrigin);
  else if(m_bIsFinish)
	{
		if(m_pEle1st->GetShapeType() == MY_LINE)
			m_pFrame->m_pDoc->m_pDArray->ChainElementOutPoint(m_ptstMouse,m_ptndMouse,m_pEle1st,m_pEle2nd,m_pArrPt);
		else
			m_pFrame->m_pDoc->m_pDArray->ChainElementNearPoint(m_pEle1st,m_pEle2nd,m_pArrPt);
		double rad;
		CDPoint ptTemp;
//  처음 요소의 법선 벡타를 계산한다.
		CDPoint ptCen = m_pFrame->m_pMath->Circle3Point((CDPoint*)m_pArrPt->GetAt(0),(CDPoint*)m_pArrPt->GetAt(1),(CDPoint*)m_pArrPt->GetAt(2),rad);
		double v1 = ptCen.Angle((CDPoint*)m_pArrPt->GetAt(0));
		double v2 = ptCen.Angle((CDPoint*)m_pArrPt->GetAt(1));
		double ba = m_pFrame->m_pMath->BetweenAngSmall(v1,v2);
		double va = v2 - v1;
		if(va < -PI)
			va += (PI + PI);
		if((va > 0.) && (va < PI))
			ptTemp = ptCen.Rotate(v1-ba,rad);
		else
			ptTemp = ptCen.Rotate(v1+ba,rad);

#ifdef _DEBUG
		ptCen.Draw();
		ptTemp.Draw();
#endif

		CDPoint * pPt;
		pPt = new CDPoint(ptTemp.x,ptTemp.y);
		m_pArrPt->InsertAt(0,pPt);
		m_no = m_pArrPt->GetSize();

//  마지막 요소의 법선 벡타를 계산한다.
		ptCen = m_pFrame->m_pMath->Circle3Point((CDPoint*)m_pArrPt->GetAt(m_no-1),(CDPoint*)m_pArrPt->GetAt(m_no-2),(CDPoint*)m_pArrPt->GetAt(m_no-3),rad);
		v1 = ptCen.Angle((CDPoint*)m_pArrPt->GetAt(m_no-1));
		v2 = ptCen.Angle((CDPoint*)m_pArrPt->GetAt(m_no-2));
		ba = m_pFrame->m_pMath->BetweenAngSmall(v1,v2);
		va = v2 - v1;

		if(va < -PI)
			va += (PI + PI);
		if((va > 0.) && (va < PI))
			ptTemp = ptCen.Rotate(v1-ba,rad);
		else
			ptTemp = ptCen.Rotate(v1+ba,rad);

#ifdef _DEBUG
		ptCen.Draw();
		ptTemp.Draw();
#endif

		pPt = new CDPoint(ptTemp.x,ptTemp.y);
		m_pArrPt->Add(pPt);
		m_no = m_pArrPt->GetSize();

		if(m_no > 3)
		{
			Draw_Bezier();
			m_bIsFinish = FALSE;
			m_pFrame->m_pTDlg->OnTool();
		}
		else
		{
			m_bIsFinish = FALSE;
			m_pFrame->m_pMDlg->ErrorMessage(IDS_MESSAGE_115);
		}

	}
}


CSpline::CSpline()
{
	m_style = 354;
	ItemMode = MY_LINE | MY_POINT;
	m_pArrPt = new CPtrArray();
	bFindedEnt = TRUE; 
}

CSpline::~CSpline()
{
	int size = m_pArrPt->GetSize();
	for(int i = 0; i < size; i++)
		delete (CDPoint *)m_pArrPt->GetAt(i);
	m_pArrPt->RemoveAll();
	delete m_pArrPt;
	m_ControlPoints.RemoveAll();
	m_CurvePoints.RemoveAll();
	m_KnotsVector.RemoveAll();
}

void CSpline::GetData(CDPoint pt[], int Count)
{
	for(int i = 0; i < Count; i++)
	{
		m_ControlPoints.Add(pt[i]);
	}
}

double CSpline::GetLength()
{
	double lng = 0.;
	CDPoint pt1,pt2;
	pt1 = m_ControlPoints.GetAt(0);
	int size = m_ControlPoints.GetSize();
	for(int i = 1; i < size; i++)
	{
		pt2 = m_ControlPoints.GetAt(i);
		lng += pt1.Length(pt2);
		pt1 = pt2;
	}

	return lng;
}

void CSpline::DrawControlPoint(CDrawLinkArray * pArr,COLORREF col)
{
	int Count = m_ControlPoints.GetSize();
	CLinePoint * pPoint;
	for(int i = 0; i < Count; i++)
	{
		pPoint = new CLinePoint(G_Layer,col,m_ControlPoints.GetAt(i),TRUE);
		pArr->AddDraw(G_Layer,pPoint);
	}
}

void CSpline::Draw_Spline(CDrawLinkArray * pArr,COLORREF col)
{
#define MINRADIUS 0.1
#define MAXRADIUS 5000.
#define ARC_MIN_LENGTH 0.01

	int i;
	int nStart = 0;
	CLine * pLine;
	CArcPntPntRad * pCir;
	CDPoint * pt, * pt1, * pt2, * pt3;
	CDPoint ptCen,ptCenOld;
	double rad,ang,oldang,lng,lng2;
	double ang1,ang2,ba1,ba2;
	BOOL bLine = FALSE;

	int size = GetPointSize();

#ifdef _DEBUG
	pt1 = GetAtPoint(0);
	for(i = 1; i < size; i++)
	{
		pt2 = GetAtPoint(i);
		pLine = new CLine(RGB(0,255,0),0,*pt1,*pt2,FALSE);
		pArr->AddDraw(0,pLine,FALSE);
		pt1 = pt2;
	}
#endif

	pt1 = GetAtPoint(0);
	pt2 = GetAtPoint(1);
	pt3 = GetAtPoint(2);

	ptCenOld = m_pFrame->m_pMath->Circle3Point(pt1,pt2,pt3,rad);
	if((rad < MINRADIUS) || (rad > MAXRADIUS))
	{
		bLine = TRUE;
		oldang = pt1->Angle(pt3);
	}
	else
	{
		bLine = FALSE;
	}

	for(i = 3; i < size; i++)
	{
		pt = GetAtPoint(i);
		ptCen = m_pFrame->m_pMath->Circle3Point(pt,pt1,pt2,rad);
		lng = ptCen.Length(ptCenOld);
//		TRACE("rad = %f ang = %f lng = %f\n",rad,ang,lng);
		if((rad < MINRADIUS) || (rad > MAXRADIUS))
		{  // line
			if(!bLine)
			{
				//pt1 = pt2;
				bLine = TRUE;
				oldang = pt1->Angle(pt);
			}
			else
			{
				ang = pt1->Angle(pt);
				if(fabs(ang - oldang) > 1.0e-3)
				{
					pt2 = GetAtPoint(i-1);
					pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
					pArr->AddDraw(G_Layer,pLine,FALSE);
					pt1 = pt2;
					pt2 = pt;
					oldang = pt1->Angle(pt2);
					nStart = i;
				}
			}
		}
		else
		{  // arc
			if(bLine)
			{
				pt2 = GetAtPoint(i-1);
				pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
				nStart = i;
				pArr->AddDraw(G_Layer,pLine,FALSE);
				pt1 = pt2;
				pt2 = pt;
				i++;
				if(i < size)
				{
					pt = GetAtPoint(i);
					ptCenOld = m_pFrame->m_pMath->Circle3Point(pt,pt1,pt2,rad);
					if((rad < MINRADIUS) || (rad > MAXRADIUS))
					{  // line
						bLine = TRUE;
						oldang = pt1->Angle(pt);
					}
					else
						bLine = FALSE;
				}
				else
				{
					pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
					pArr->AddDraw(G_Layer,pLine,FALSE);
					nStart = i;
				}
			}
			else
			{
				bLine = FALSE;
				if((lng < 0.01) && ((size - nStart) == 3))
				{
					pt2 = GetAtPoint(size-1);
					pt1 = GetAtPoint(nStart-1);
					pt = GetAtPoint(size-3);
					ptCenOld = m_pFrame->m_pMath->Circle3Point(pt,pt1,pt2,rad);
				}
				else if(lng > 0.01)
				{
					pt2 = GetAtPoint(i-1);
					ang1 = ptCenOld.Angle(pt1);
					ang2 = ptCenOld.Angle(pt2);
					ba1 = m_pFrame->m_pMath->BetweenAng(ang1,ang2);
					ba2 = m_pFrame->m_pMath->BetweenAng(ang2,ang1);
					rad = ptCen.Length(*pt1);
					if(rad > 9999.)
					{
							pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
							pArr->AddDraw(G_Layer,pLine,FALSE);
					}
					else
					{
						if(ba1 < ba2)
							pCir = new CArcPntPntRad(ptCenOld,pt1,pt2,rad);
						else
							pCir = new CArcPntPntRad(ptCenOld,pt2,pt1,rad);

//if(i == 1183)
//{
	CDPoint pts1 = pCir->GetStartPoint();
	CDPoint pts2 = pCir->GetEndPoint();
	double drad = pCir->GetRadius();
	CDPoint ptsc = pCir->GetOriginPoint();
	double sa = ((CArc*)pCir)->GetAngleStart();
	double ea = ((CArc*)pCir)->GetAngleEnd();
//}
TRACE(_T("Draw_Spline %d = rad %0.3f (pt1 %0.3f %0.3f)->pt2( %0.3f %0.3f)->ptcen( %0.3f %0.3f)     pDraw rad %0.3f (pt1 %0.3f %0.3f)->pt2( %0.3f %0.3f) Cen( %0.3f %0.3f)\n"),
							i,rad,pt1->x,pt1->y,pt2->x,pt2->y,ptCenOld.x,ptCenOld.y
	             ,drad,pts1.x,pts1.y,pts2.x,pts2.y,ptsc.x,ptsc.y);

						lng2 = pCir->GetLength();

						if(pCir->GetLength() > ARC_MIN_LENGTH)
						{
							pCir->SetColor(col);
							pArr->AddDraw(G_Layer,pCir,FALSE);
						}
						else
						{
							delete pCir;
							pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
							pArr->AddDraw(G_Layer,pLine,FALSE);
						}
					}
					nStart = i;

/*
#ifdef _DEBUG
						pPoint = new CLinePoint(ptCenOld);
						pPoint->SetColor(RGB(0,128,0));
						pArr->AddDraw(0,pPoint);
#endif
*/

					pt1 = pt2;
					pt2 = pt;
					i++;
					if(i < size)
					{
						pt = GetAtPoint(i);
						ptCenOld = m_pFrame->m_pMath->Circle3Point(pt,pt1,pt2,rad);
						if((rad < MINRADIUS) || (rad > MAXRADIUS))
						{  // line
							bLine = TRUE;
							oldang = pt1->Angle(pt);
						}
					}
					else
					{
						if((nStart + 1) != size)
						{
							pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
							pArr->AddDraw(G_Layer,pLine,FALSE);
							nStart = i;
						}
					}
				}
			}
		}  // arc
	}  // for


	if(bLine)
	{
		pLine = new CLine(col,G_Layer,*pt,*pt1,TRUE);
		pArr->AddDraw(G_Layer,pLine,FALSE);
	}
	else
	{
		pt2 = GetAtPoint(size-1);
		ang1 = ptCenOld.Angle(pt1);
		ang2 = ptCenOld.Angle(pt2);
		ba1 = m_pFrame->m_pMath->BetweenAng(ang1,ang2);
		ba2 = m_pFrame->m_pMath->BetweenAng(ang2,ang1);
		if(rad > 9999.)
		{
				pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
				pArr->AddDraw(G_Layer,pLine,FALSE);
		}
		else
		{
			if(ba1 < ba2)
				pCir = new CArcPntPntRad(ptCenOld,pt1,pt2,rad);
			else
				pCir = new CArcPntPntRad(ptCenOld,pt2,pt1,rad);

			lng2 = pCir->GetLength();
			if(pCir->GetLength() > ARC_MIN_LENGTH)
			{
				pCir->SetColor(col);
				pArr->AddDraw(G_Layer,pCir,FALSE);
			}
			else
			{ // short too
				delete pCir;
				pLine = new CLine(col,G_Layer,*pt1,*pt2,TRUE);
				pArr->AddDraw(G_Layer,pLine,FALSE);
			}
		}
	}
}

void CSpline::GenerateNurb(CDrawLinkArray * pArr,COLORREF col)
{
	double u,minu,maxu,inc;
	CDPoint * pt;
	double lng = GetLength();
	lng = lng * 10.;

//	lng = lng * 0.5;
	minu = GetKnotVector(0);
	maxu = GetKnotVector(GetNoKnots()-1);
	if(lng > 10.)
		inc = fabs((maxu - minu) / lng);
	else
		inc = fabs((maxu - minu) / 5.);
	if(lng < 1.)
		inc = fabs((maxu - minu) / 10.);
	pt = CV_calc_nurb(minu);
	AddPoint(pt);
	u = minu + inc;
	while(u <= maxu)
	{
		pt = CV_calc_nurb(u);
		AddPoint(pt);
		if(u == maxu)
			break;
		u = u + inc;
		if(u > maxu)
			u = maxu;
	}
	Draw_Spline(pArr,col);
// convert line or arc for point dara;
}

void CSpline::Generate(CDrawLinkArray * pArr,COLORREF col)
{
	CLine * pLine;
	if(m_ControlPoints.GetSize() == 2)
	{
		pLine = new CLine(col,G_Layer,m_ControlPoints.GetAt(0),m_ControlPoints.GetAt(1));
		pArr->AddDraw(G_Layer,pLine,FALSE);
	}
	else if(m_ControlPoints.GetSize() > 2)
	{
		//create a spline object
		Spline spline(m_ControlPoints.GetData(), m_ControlPoints.GetSize());
		//generate a curve
		spline.Generate();
		//get the curve points number
		m_CurvePoints.SetSize(spline.GetCurveCount());
		//get the points number
		int PointCount = 0;
		spline.GetCurve(m_CurvePoints.GetData(), PointCount);
	}
	else
		return;
	
	CDPoint pt0,pt1,pt2;
	int CurvePoints_no = m_CurvePoints.GetSize();
	int i;
	if(CurvePoints_no > 1)
	{
		pt1 = m_CurvePoints[0];
		for(i=1; i<CurvePoints_no; i++)
		{
			pt2 = m_CurvePoints[i];
//			m_pMath->DrawLine01UCS(pt1,pt2,RGB(255,255,255));
//			pt2.Draw(2);
				
			pLine = new CLine(col,G_Layer,pt1,pt2);
			pArr->AddDraw(G_Layer,pLine,FALSE);
			pt1 = pt2;
		}
	}

/*
	CDPoint ptmir, ptCen, ptNew;
	CCirclePPP circle;

	pt0 = m_CurvePoints.GetAt(0);
	pt1 = m_CurvePoints.GetAt(1);
	pt2 = m_CurvePoints.GetAt(2);
	circle.m_ptapMouse = pt0;
	circle.m_ptstMouse = pt1;
	circle.CalcuCenptRad(pt2);
	ptCen = circle.GetOriginPoint();
	double rad,ang1,ang2,ba1,ba2;
	CArcCenRad * pCir;
	for(i = 1; i < CurvePoints_no-1; i++)
	{
		ptNew = m_pFrame->m_pMath->GetMirror(pt0,ptCen,pt1);
		circle.m_ptapMouse = pt0;
		circle.m_ptstMouse = pt1;
		if(circle.CalcuCenptRad(ptNew))
		{
		ptCen = circle.GetOriginPoint();
		rad = circle.GetRadius();
		ang1 = ptCen.Angle(pt0);
		ang2 = ptCen.Angle(pt1);
		ba1 = m_pFrame->m_pMath->BetweenAng(ang1,ang2);
		ba2 = m_pFrame->m_pMath->BetweenAng(ang2,ang1);
		if(ba1 < ba2)
			pCir = new CArcCenRad(ptCen,ang1,ang2,rad);
		else
			pCir = new CArcCenRad(ptCen,ang2,ang1,rad);
		pArr->AddDraw(G_Layer,pCir);
		ptCen = pCir->m_ptOrigin;
		}
		pt0 = m_CurvePoints.GetAt(i);
		pt1 = m_CurvePoints.GetAt(i+1);
	}
// 마지막 원호를 그린다.
	pt0 = m_CurvePoints.GetAt(CurvePoints_no-1);
	pt1 = m_CurvePoints.GetAt(CurvePoints_no-2);
	ptNew = m_pFrame->m_pMath->GetMirror(pt0,ptCen,pt1);
	circle.m_ptapMouse = pt0;
	circle.m_ptstMouse = pt1;
	circle.CalcuCenptRad(ptNew);
	ptCen = circle.GetOriginPoint();
	rad = circle.GetRadius();
	ang1 = ptCen.Angle(pt0);
	ang2 = ptCen.Angle(pt1);
	ba1 = m_pFrame->m_pMath->BetweenAng(ang1,ang2);
	ba2 = m_pFrame->m_pMath->BetweenAng(ang2,ang1);
	if(ba1 < ba2)
		pCir = new CArcCenRad(ptCen,ang1,ang2,rad);
	else
		pCir = new CArcCenRad(ptCen,ang2,ang1,rad);
	pArr->AddDraw(G_Layer,pCir);
/////////////
*/
}

void CSpline::OnLButtonDown(UINT nFlags, CDPoint pt, BOOL bIsKeyIn)
{
  CArc::OnLButtonDown(nFlags, pt,bIsKeyIn);
	if(!m_bIsFirst && !m_bIsFinish)
	{
		if(m_pEle1st->GetShapeType() == MY_LINE)
			ItemMode = MY_LINE;
		else
			ItemMode = MY_POINT;
	}

  else if(m_bIsFinish)
	{
		if(m_pEle1st->GetShapeType() == MY_LINE)
			m_pFrame->m_pDoc->m_pDArray->ChainElementOutPoint(m_ptstMouse,m_ptndMouse,m_pEle1st,m_pEle2nd,m_pArrPt);
		else
			m_pFrame->m_pDoc->m_pDArray->ChainElementNearPoint(m_pEle1st,m_pEle2nd,m_pArrPt);

		int k = m_pArrPt->GetSize();
		for(int kk = 0; kk < k; kk++)
		{
			m_ControlPoints.Add(CDPoint(((CDPoint*)m_pArrPt->GetAt(kk))->x,((CDPoint*)m_pArrPt->GetAt(kk))->y));
		}
//	m_bIsFirst = TRUE;

/*

//  기존 spline을 지운다.
	if(m_CurvePoints.GetSize()>1)
	{
		pt1 = m_CurvePoints[0];
		for(int i=1; i<m_CurvePoints.GetSize(); i++)
		{
			pt2 = m_CurvePoints[i];
			m_pMath->DrawLine01UCS(pt1,pt2,RGB(0,0,0));
			pt1 = pt2;
		}
	}
*/
		Generate(m_pFrame->m_pDoc->m_pDArray,m_pFrame->m_pView->GetCurrentDrawColor());
	}

}

void CSpline::SetDataPara(int style,int deg,int knots,int ctrl,int fit)
{
	m_noStyle = style;
	m_noCtrls = ctrl;
	m_noFits = fit;
	m_noDeg = deg;
	m_noKnots = knots;
}


CDPoint * CSpline::CV_calc_nurb(double u)
{
	CDPoint * ptNurb;
	double uu,t1,t2;
	int i,j,k,loc,jm1,dmk,kk;
	CDPoint pttemp[15];

	uu = u;
	kk = GetNoCtrlPoint();
	for(i=0; i < GetNoCtrlPoint()+GetNoDegree(); i++)
	{
		if(GetKnotVector(i) <= uu && uu < GetKnotVector(i+1))
		{
			kk = i;
			break;
		}
	}

	loc = kk - GetNoDegree();

	for(i = 0; i <= GetNoDegree(); i++)
	{
		pttemp[i] = GetCtrlPoint(loc+i);
	}

	for(k=1; k <= GetNoDegree(); k++)
	{
		dmk = GetNoDegree() - k;
		for(j = GetNoDegree(); j >= k; j--)
		{
			jm1 = j - 1;
			t1 = GetKnotVector(j+dmk+loc+1) - GetKnotVector(jm1+loc+1);
			if((GetNURBSFlag() & 4) == 0)
			{
				if(fabs(t1) <= 1e-10)
					t1 = 1.0;
				else
					t1 = (u - GetKnotVector(jm1+loc+1)) / t1;

				t2 = 1.0 - t1;

				pttemp[j].x = (t2 * pttemp[j-1].x + t1 * pttemp[j].x);
				pttemp[j].y = (t2 * pttemp[j-1].y + t1 * pttemp[j].y);
				pttemp[j].z = 0.;
			}
			else
			{
				if(fabs(t1) <= 1e-10)
					t1 = 1.0;
				else
					t1 = (u - GetKnotVector(jm1+loc+1)) / t1;

				t2 = 1.0 - t1;

				pttemp[j].x = (t2 * pttemp[j-1].x + t1 * pttemp[j].x);
				pttemp[j].y = (t2 * pttemp[j-1].y + t1 * pttemp[j].y);
				pttemp[j].z = 0.;
			}
		}
	}
	ptNurb = new CDPoint(pttemp[GetNoDegree()]);

	return ptNurb;
}

void CSpline::SetKnotVector(double dou[],int Count)
{
	for(int i = 0; i < Count; i++)
	{
		m_KnotsVector.Add(dou[i]);
	}
}

#endif