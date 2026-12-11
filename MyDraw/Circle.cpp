#include "StdAfx.h"
#include "global_draw.h"
#include  "resource.h"
#include "Circle.h"

#include "line.h"
#include "arc.h"

IMPLEMENT_SERIAL(CCircle,CObject,1)

#define CIRCLE_TOL_PX        0.25    // 현-원 허용 오차(픽셀)
#define CIRCLE_MAX_LIST_SEG  4096    // 디스플레이 리스트 최대 분할 수
#define CIRCLE_MAX_VIS_SEG   8192    // 초고배율 시 보이는 구간 최대 분할 수

// 화면 픽셀 오차 기준 분할 각도
static double CirclePixelStep(double rad, double zoom)
{
	double rpx = fabs(rad) * zoom;              // 화면상 반지름(px)
	if (rpx < 1e-9) return PI / 4.0;
	double t = CIRCLE_TOL_PX / rpx;
	if (t >= 1.0) return PI / 4.0;
	if (t < 1e-6) return 2.0 * sqrt(2.0 * t);   // acos(1-t) 정밀도 보정
	return 2.0 * acos(1.0 - t);
}

// 현재 GL 뷰포트를 월드(현재 모델뷰 좌표계) 사각형으로 변환
static BOOL GetGLViewWorldRect(double& x0, double& y0, double& x1, double& y1)
{
	GLint vp[4];
	GLdouble mv[16], pj[16];
	glGetIntegerv(GL_VIEWPORT, vp);
	glGetDoublev(GL_MODELVIEW_MATRIX, mv);
	glGetDoublev(GL_PROJECTION_MATRIX, pj);
	if (vp[2] <= 0 || vp[3] <= 0) return FALSE;

	double sx[4] = { (double)vp[0], (double)(vp[0]+vp[2]), (double)(vp[0]+vp[2]), (double)vp[0] };
	double sy[4] = { (double)vp[1], (double)vp[1], (double)(vp[1]+vp[3]), (double)(vp[1]+vp[3]) };
	x0 = y0 = DBL_MAX;  x1 = y1 = -DBL_MAX;
	for (int i = 0; i < 4; ++i)
	{
		GLdouble wx, wy, wz;
		if (!gluUnProject(sx[i], sy[i], 0.0, mv, pj, vp, &wx, &wy, &wz)) return FALSE;
		if (wx < x0) x0 = wx;  if (wx > x1) x1 = wx;
		if (wy < y0) y0 = wy;  if (wy > y1) y1 = wy;
	}
	return TRUE;
}

// 화면 사각형 안에 들어오는 원의 각도 구간 [a0, a0+span]
// 원이 화면과 안 겹치면(또는 화면을 완전히 감싸면) FALSE
static BOOL CircleVisibleAngleRange(double cx, double cy, double r,
                                    double vx0, double vy0, double vx1, double vy1,
                                    double& a0, double& span)
{
	double nx = (cx < vx0) ? vx0 : (cx > vx1 ? vx1 : cx);
	double ny = (cy < vy0) ? vy0 : (cy > vy1 ? vy1 : cy);
	double fx = (fabs(cx - vx0) > fabs(cx - vx1)) ? vx0 : vx1;
	double fy = (fabs(cy - vy0) > fabs(cy - vy1)) ? vy0 : vy1;
	double dNear = _hypot(nx - cx, ny - cy);
	double dFar  = _hypot(fx - cx, fy - cy);
	if (r < dNear || r > dFar) return FALSE;

	if (cx >= vx0 && cx <= vx1 && cy >= vy0 && cy <= vy1)
	{
		a0 = 0.0;  span = PI + PI;  return TRUE;
	}

	double ang[4];
	ang[0] = atan2(vy0 - cy, vx0 - cx);
	ang[1] = atan2(vy0 - cy, vx1 - cx);
	ang[2] = atan2(vy1 - cy, vx1 - cx);
	ang[3] = atan2(vy1 - cy, vx0 - cx);
	double ref = ang[0], lo = 0.0, hi = 0.0;
	for (int i = 1; i < 4; ++i)
	{
		double d = ang[i] - ref;
		while (d >  PI) d -= PI + PI;
		while (d < -PI) d += PI + PI;
		if (d < lo) lo = d;
		if (d > hi) hi = d;
	}
	a0 = ref + lo;
	span = hi - lo;
	return TRUE;
}

double CCircle::GetDisplayStep(VIEW * pView)
{
	const double sLimit = (PI + PI) / CIRCLE_MAX_LIST_SEG;
	double s = CirclePixelStep(GetRadius(), pView->ZoomLevel);          // 화면 기준
	double s1 = g_GetTolerance(GetRadius(), GetCircleTolerance());      // 기존 월드 기준
	if (s >= sLimit && s1 > 0.0 && s1 < s)          // 축소 시엔 기존 품질 유지
		s = (s1 > sLimit) ? s1 : sLimit;
	if (s > PI / 18.0) s = PI / 18.0;               // 최소 36분할
	return s;
}

BOOL CCircle::IsHugeZoom(VIEW * pView)
{
	return GetDisplayStep(pView) < (PI + PI) / CIRCLE_MAX_LIST_SEG * 0.999;
}

BOOL CCircle::NeedReTess(VIEW * pView)
{
	if (m_dTessStep <= 0.0) return TRUE;
	double need = GetDisplayStep(pView);
	// 확대로 거칠어졌거나(1.5배), 많이 축소돼 과하게 촘촘하면(1/4) 재생성
	return (m_dTessStep > need * 1.5) || (m_dTessStep < need * 0.25);
}
CCircle::CCircle(void)
{
	SetShapeType(ENT_CIRCLE);
}

CCircle::~CCircle()
{
}
CCircle::CCircle(int col,int layer,CDPoint pt,double rad,BOOL bDraw)
{
	SetShapeType(ENT_CIRCLE);
	SetOriginPoint(pt);
	m_rad = rad;
	SetColor(col);
	SetLayer(layer);
	SetLineType(1);
	m_Header.Thickness = (float)1;
	SetRect();
}

CCircle::CCircle(int col,int layer,int ltype,int wdt,CDPoint pt,double rad,BOOL bDraw)
{
	SetShapeType(ENT_CIRCLE);
	SetOriginPoint(pt);
	m_rad = rad;
	SetColor(col);
	SetLayer(layer);
	SetLineType(ltype);
	m_Header.Thickness = (float)wdt;
	SetRect();
}

CCircle::CCircle(VIEW * pView,CDPoint pt,double rad,BOOL bDraw)
{
	SetShapeType(ENT_CIRCLE);
	SetOriginPoint(pt);
	m_rad = rad;
	SetProperty(pView);
	SetRect();
}

CCircle::CCircle(CDPoint pt,double rad)
{
	InitSet();
	SetOriginPoint(pt);
	m_rad = rad;
	SetRect();
}

CCircle::CCircle(PENTCIRCLE	pCircle)
{
	SetShapeType(ENT_CIRCLE);
	m_rad = pCircle->Radius;
	m_ptOrigin = &pCircle->Point0;
	SetRect();
}


void CCircle::InitSet()
{
	SetShapeType(ENT_CIRCLE);
}
UINT CCircle::GetShapeTypeBits()
{
	return MY_CIRCLE;
}
double CCircle::GetRadius(){return m_rad;};


void CCircle::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
		ar << m_rad;
	else
	{
		ar >> m_rad;
		SetRect();
	}
}

static int IntersectCircleCircle(const CDPoint& c1, double r1,
                                 const CDPoint& c2, double r2,
                                 std::vector<CDPoint>& pts)
{
    double dx = c2.x - c1.x;
    double dy = c2.y - c1.y;
    double d2 = dx * dx + dy * dy;
    double d = sqrt(d2);

    if (d < 1e-12) return 0;
    if (d > r1 + r2 + 1e-9) return 0;
    if (d < fabs(r1 - r2) - 1e-9) return 0;

    double a = (r1 * r1 - r2 * r2 + d2) / (2.0 * d);
    double h2 = r1 * r1 - a * a;
    double h = (h2 > 0.0) ? sqrt(h2) : 0.0;

    double mx = c1.x + a * dx / d;
    double my = c1.y + a * dy / d;

    int added = 0;
    if (h < 1e-9) {
        pts.push_back(CDPoint(mx, my));
        added = 1;
    } else {
        double ox = -dy / d * h;
        double oy =  dx / d * h;
        pts.push_back(CDPoint(mx + ox, my + oy));
        pts.push_back(CDPoint(mx - ox, my - oy));
        added = 2;
    }
    return added;
}

// Functor: compare two points by squared distance to a stored reference point.
// Holds pt internally -> no global state, thread-safe.
struct DistToRefLess {
    CDPoint ref;
    DistToRefLess(const CDPoint& r) : ref(r) {}
    bool operator()(const CDPoint& a, const CDPoint& b) const {
        double dax = a.x - ref.x, day = a.y - ref.y;
        double dbx = b.x - ref.x, dby = b.y - ref.y;
        return (dax * dax + day * day) < (dbx * dbx + dby * dby);
    }
};

// Circle through pt, tangent to circle (O, R), with known radius r.
// Centers are returned sorted by ascending distance from pt (closest first).
int CCircle::SolveCircleCenterPointCircleRadius(const CDPoint & ptPick,const CDPoint& pt,double r,
                                              const CDPoint& O, double R,
                                              std::vector<CDPoint>& centers)
{
    centers.clear();
    if (r <= 1e-12) return 0;

    // External tangency: center on circle (O, R + r) and on (pt, r)
    IntersectCircleCircle(O, R + r, pt, r, centers);

    // Internal tangency: center on circle (O, |R - r|) and on (pt, r)
    double rin = fabs(R - r);
    if (rin > 1e-9) {
        IntersectCircleCircle(O, rin, pt, r, centers);
    }

    // Remove near-duplicate centers
    for (size_t i = 0; i < centers.size(); ++i) {
        for (size_t j = centers.size(); j-- > i + 1; ) {
            if (fabs(centers[i].x - centers[j].x) < 1e-6 &&
                fabs(centers[i].y - centers[j].y) < 1e-6) {
                centers.erase(centers.begin() + j);
            }
        }
    }

    // Sort by distance to pt (closest first)
		for (size_t i = 1; i < centers.size(); ++i) {
				CDPoint key = centers[i];
				double kd = (key.x - ptPick.x) * (key.x - ptPick.x) + (key.y - ptPick.y) * (key.y - ptPick.y);
				size_t j = i;
				while (j > 0) {
						double pd = (centers[j-1].x - ptPick.x) * (centers[j-1].x - ptPick.x) +
												(centers[j-1].y - ptPick.y) * (centers[j-1].y - ptPick.y);
						if (pd <= kd) break;
						centers[j] = centers[j-1];
						--j;
				}
				centers[j] = key;
		}
//    if (centers.size() > 1) {
//        std::sort(centers.begin(), centers.end(), DistToRefLess(ptPick));
//    }

    return (int)centers.size();
}
BOOL CCircle::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("CIRCLE"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbCircle"));
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetOriginPoint().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetOriginPoint().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetOriginPoint().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 40, GetRadius());
	return TRUE;
}

BOOL CCircle::ApplyExtrusionCircle()
{
	double ext[3];
	memcpy(ext,m_Header.ExtrusionDirection,sizeof(ext));
  if (Vec3IsDefault(ext)) return TRUE;
  double Ax[3], Ay[3];
  ArbitraryAxis(ext, Ax, Ay);

  double wx, wy, wz;
  wx = m_ptOrigin.x*Ax[0] + m_ptOrigin.y*Ay[0] + m_ptOrigin.z*ext[0];
  wy = m_ptOrigin.x*Ax[1] + m_ptOrigin.y*Ay[1] + m_ptOrigin.z*ext[1];
  wz = m_ptOrigin.x*Ax[2] + m_ptOrigin.y*Ay[2] + m_ptOrigin.z*ext[2];
  m_ptOrigin.x = wx; m_ptOrigin.y = wy; m_ptOrigin.z = wz;

  double spx = wx + m_rad*Ax[0];
  double spy = wy + m_rad*Ax[1];
  double dx  = spx - wx;
  double dy  = spy - wy;
  double r2d = sqrt(dx*dx + dy*dy);
  if (r2d > 1e-10)
      m_rad = r2d;
	return TRUE;
}

BOOL CCircle::IsSamePosition(CDraw * pDraw)
{
	if(pDraw->GetShapeType() != ENT_CIRCLE)
		return FALSE;
	if(m_ptOrigin.Length(pDraw->GetOriginPoint()) > g_GetIngore_EntLength())
	 return FALSE;
	if(fabs(m_rad - ((CCircle*)pDraw)->GetRadius()) > g_GetIngore_EntLength())
	 return FALSE;
	return TRUE;
}

void CCircle::EyeCoordi(double ex, double ey, double ez)
{
	CDPoint pt,pts,pte;
	double fTheta,fPhi;

	if((ex == 0.) && (ey == 0.))
		fTheta = -PI / 2.;
	else
		fTheta = atan(ey/ex);
	if((ex == 0.) && (ey == 0.) && (ez > 0.))
	{
		return;
	}
	else
	{
		fPhi = acos(ez/sqrt((ex*ex)+(ey*ey)+(ez*ez)));
		pt = _EyeCoordi(-fTheta,-fPhi,GetOriginPoint());
		pt.z = 0.;
		SetOriginPoint(pt);
	}
}

BOOL CCircle::IsPtOnLineLaser(CDPoint v,CDPoint & ip,double & lng)
{
	return IsPtOnLine(v,ip,lng);
}

BOOL CCircle::IsPtOnCross(CDPoint pt)
{
	BOOL bok = TRUE;
	double lng = m_ptOrigin.Length(pt);
	if(fabs(lng-m_rad) > ZERO)
		bok = FALSE;
	return bok;
}


BOOL CCircle::IsPtOn(CDPoint v)
{
	double lng = fabs(GetCenterPoint().Length(v) - m_rad);
	if(lng > ZERO)
		return FALSE;
	return TRUE;
}
BOOL CCircle::IsPtCrossOn(CDPoint v)
{
	BOOL rt = TRUE;
	double lng = fabs(GetCenterPoint().Length(v) - m_rad);
	if(lng > ZERO)
		rt =  FALSE;
	return rt;
}

BOOL CCircle::IsPtOnTrim(CDPoint v,double tol)
{
	double lng = fabs(GetCenterPoint().Length(v) - m_rad);
	if(lng > tol)
		return FALSE;
	return TRUE;
}

BOOL CCircle::IsPtOnLine(CDPoint v,CDPoint & ip,double & lng)
{
	double ang = GetCenterPoint().Angle(v);
	lng = fabs(GetCenterPoint().Length(v) - m_rad);
	ip.x = GetCenterPoint().x + cos(ang) * m_rad;
	ip.y = GetCenterPoint().y + sin(ang) * m_rad;
	if(lng > ZERO)
		return FALSE;
	return TRUE;
}

CDPoint CCircle::GetNearPoint(CDPoint v)
{
	CDPoint ptNear;
	double a1 = GetCenterPoint().Angle(v);
  ptNear = GetCenterPoint().Rotate(a1,m_rad);
	return ptNear;
}


BOOL CCircle::IsPerpendicular(CDraw * pTar,CDPoint & ip,double & lng,int & type)
{
	BOOL rt = FALSE;
	BOOL rts,rte;
	CDPoint ptl,pts,pte;
	switch(pTar->GetShapeType())
	{
		case ENT_LINE:
		{
			ptl = pTar->GetNearPoint(GetCenterPoint());
			rt = pTar->IsPtOn(ptl);
			if(rt == TRUE)
			{
				double ang = GetCenterPoint().Angle(ptl);
				ip = GetCenterPoint().Rotate(ang,GetRadius());
				lng = ip.Length(ptl);
				rt = IsPtOn(ip);
				if(rt == TRUE)
				{
					type = NEARPOINT_CENTER;
					return rt;
				}
			}
			pts = this->GetNearPoint(pTar->GetPoint());
			pte = this->GetNearPoint(pTar->GetPoint(FALSE));
			rts = this->IsPtOn(pts);
			rte = this->IsPtOn(pte);
			if(rts && rte)
			{
				rt = TRUE;
				double l1,l2;
				l1 = pTar->GetPoint().Length(pts);
				l2 = pTar->GetPoint(FALSE).Length(pte);
				if(l1 < l2)
				{
					type = NEARPOINT_START;
					ip = pts;
					lng = l1; 
				}
				else 
				{
					type = NEARPOINT_END;
					ip = pte;
					lng = l2;
				}
			}
			else if(rts == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_START;
				lng = pTar->GetPoint().Length(pts);
				ip = pts;
			}
			else if(rte == TRUE)
			{
				rt = TRUE;
				type = NEARPOINT_END;
				lng = pTar->GetPoint(FALSE).Length(pte);
				ip = pte;
			}
		}break;
		case ENT_ARC:
		{
			ptl = pTar->GetNearPoint(GetCenterPoint());
			rt = pTar->IsPtOn(ptl);
			if(rt == TRUE)
			{
				double ang = GetCenterPoint().Angle(ptl);
				ip = GetCenterPoint().Rotate(ang,GetRadius());
				lng = ip.Length(ptl);
				rt = IsPtOn(ip);
				if(rt == TRUE)
				{
					type = NEARPOINT_CENTER;
					return rt;
				}
			}
			pts = this->GetNearPoint(pTar->GetPoint());
			pte = this->GetNearPoint(pTar->GetPoint(FALSE));
			rts = this->IsPtOn(pts);
			rte = this->IsPtOn(pte);
			if(rts && rte)
			{
				rt = TRUE;
				double l1,l2;
				l1 = pTar->GetPoint().Length(pts);
				l2 = pTar->GetPoint(FALSE).Length(pte);
				if(l1 < l2)
				{
					type = NEARPOINT_START;
					ip = pts;
					lng = l1; 
				}
				else 
				{
					type = NEARPOINT_END;
					ip = pte;
					lng = l2;
				}
			}
			else if(rts == TRUE)
			{
				type = NEARPOINT_START;
				rt = TRUE;
				lng = pTar->GetPoint().Length(pts);
				ip = pts;
			}
			else if(rte == TRUE)
			{
				type = NEARPOINT_END;
				rt = TRUE;
				lng = pTar->GetPoint(FALSE).Length(pte);
				ip = pte;
			}
		}break;
		case ENT_CIRCLE:
		{
			ptl = pTar->GetNearPoint(GetCenterPoint());
			rt = pTar->IsPtOn(ptl);
			if(rt == TRUE)
			{
				double ang = GetCenterPoint().Angle(ptl);
				ip = GetCenterPoint().Rotate(ang,GetRadius());
				lng = ip.Length(ptl);
/*				rt = IsPtOn(ip);
				if(rt == TRUE)
				{
					type = NEARPOINT_CENTER;
					return rt;
				}
*/
			}
		}break;
	}
	return rt;
}

BOOL CCircle::GetPerpendicular(CDPoint v,CDPoint & ip,double & lng)
{
	double ang = GetCenterPoint().Angle(v);
	lng = fabs(GetCenterPoint().Length(v) - m_rad);
	ip.x = GetCenterPoint().x + cos(ang) * m_rad;
	ip.y = GetCenterPoint().y + sin(ang) * m_rad;
	return TRUE;
}

BOOL CCircle::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	BOOL rt = FALSE;
	CDPoint pt1,pt2,ptint,ip;
	double lng;
	CLine line;
	pt1 = CDPoint(min.x,max.y);
	pt2 = min;
	line.SetOriginPoint(pt2);
	line.SetEndPoint(pt1);
	int ii;
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(line.IsPtOnLine(ele.Strp,ip,lng) ||
			line.IsPtOnLine(ele.Endp,ip,lng))
			return TRUE;
	}
	pt1 = CDPoint(min.x,max.y);
	pt2 = max;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(line.IsPtOnLine(ele.Strp,ip,lng) ||
			line.IsPtOnLine(ele.Endp,ip,lng))
			return TRUE;
	}
	pt1 = max;
	pt2 = CDPoint(max.x,min.y);
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(line.IsPtOnLine(ele.Strp,ip,lng) ||
			line.IsPtOnLine(ele.Endp,ip,lng))
			return TRUE;
	}
	pt1 = CDPoint(max.x,min.y);
	pt2 = min;
	line.SetOriginPoint(pt1);
	line.SetEndPoint(pt2);
	ii = Intersection(&line,pt1,ptint,ele);
	if(ii != 0)
	{
		if(line.IsPtOnLine(ele.Strp,ip,lng) ||
			line.IsPtOnLine(ele.Endp,ip,lng))
			return TRUE;
	}
	return rt;
}

#if 0
BOOL CCircle::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
	BOOL rt = FALSE;
	CDPoint pt1,pt2,ptint,ip;
	MyELEMENT myele;
	rt = g_DetectLine2In(min.x,min.y,max.x,max.y,m_ptOrigin.x-m_rad,m_ptOrigin.y+m_rad,m_ptOrigin.x+m_rad,m_ptOrigin.y+m_rad,myele);
	if(rt == 1)
			return TRUE;
	rt = g_DetectLine2In(min.x,min.y,max.x,max.y,m_ptOrigin.x-m_rad,m_ptOrigin.y-m_rad,m_ptOrigin.x+m_rad,m_ptOrigin.y-m_rad,myele);
	if(rt == 1)
			return TRUE;
	rt = g_DetectLine2In(min.x,min.y,max.x,max.y,m_ptOrigin.x-m_rad,m_ptOrigin.y-m_rad,m_ptOrigin.x+m_rad,m_ptOrigin.y-m_rad,myele);
	if(rt == 1)
			return TRUE;
	rt = g_DetectLine2In(min.x,min.y,max.x,max.y,m_ptOrigin.x-m_rad,m_ptOrigin.y+m_rad,m_ptOrigin.x+m_rad,m_ptOrigin.y+m_rad,myele);
	if(rt == 1)
			return TRUE;
	return rt;
}
#endif

CDPoint CCircle::IntersectTrim(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	return Intersect(pDraw,ptPick,iNo,lngInt,bNear);
}

CDPoint CCircle::Intersect(CDraw * pDraw ,CDPoint ptPick, int & iNo,double & lngInt,BOOL bNear)
{
	lngInt = 0.;
	CDPoint ptInt = CDPoint(0,0);
	iNo = 0;
	int nIntNo = 0;
	double angShout;
	ELEMENT ele;
	int intNo = Intersection(pDraw,ptPick,ptInt,ele);
	CDPoint ptTemp;
	if(intNo == 0)
	{
		return ptInt;
	}
	angShout = 0.;
//	BOOL bExist1st = pDraw->IsPtOnLine(ele.Strp,ptTemp,lngInt) & IsPtOnLine(ele.Strp,ptTemp,lngInt);
//	BOOL bExist2nd = pDraw->IsPtOnLine(ele.Endp,ptTemp,lngInt) & IsPtOnLine(ele.Endp,ptTemp,lngInt);
	BOOL bExist1st = pDraw->IsPtOn(ele.Strp) & IsPtOn(ele.Strp);
	BOOL bExist2nd = pDraw->IsPtOn(ele.Endp) & IsPtOn(ele.Endp);
	if(bExist1st && bExist2nd)
		nIntNo = 5;
	else if(bExist1st)
	{  // ele.Strp 교점
		nIntNo = 4;
		ele.Endp = ele.Strp;
	}
	else if(bExist2nd)
	{  // ele.Strp 교점
		nIntNo = 4;
		ele.Strp = ele.Endp;
	}
	else
		nIntNo = 0;
	iNo = nIntNo;
	double angGap;
	double a1,a2;
	if(bNear)
	{
		a1 = GetOriginPoint().Angle(ele.Strp);  //첫번째 교점 각도
		a2 = GetOriginPoint().Angle(ptPick);     // 마우스 교점 각도
		ptInt = ele.Strp;
		angGap = BetweenAng(a2,a1);
	}
	else
	{
		a1 = GetOriginPoint().Angle(ele.Endp);  //첫번째 교점 각도
		a2 = GetOriginPoint().Angle(ptPick);     // 마우스 교점 각도
		ptInt = ele.Endp;
		angGap = BetweenAng(a2,a1);
	}
	lngInt = GetRadius() * angGap;
	return ptInt;
}

BOOL CCircle::IntersectionBOth(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt)
{
	BOOL rt = FALSE;;
	ELEMENT ele;
	int ii;
	ii = Intersection(pDraw,ptPick,ptInt,ele);
	if(ii != 0)
	{
		rt = (pDraw->IsPtOn(ptInt) & IsPtOn(ptInt));
		if(rt == FALSE)
		{
			rt = (pDraw->IsPtOn(ele.Strp) & IsPtOn(ele.Strp));
			if(rt == TRUE)
			{
				ptInt = ele.Strp;
			}
			else
			{
				rt = (pDraw->IsPtOn(ele.Endp) & IsPtOn(ele.Endp));
				if(rt == TRUE)
				{
					ptInt = ele.Strp;
				}
			}
		}
	}
	return rt;
}

int CCircle::Intersection(ELEMENT * pTar,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt=0;
	CDPoint ptint2;
	switch(pTar->style)
	{
	  case ENT_LINE:
		{
			rt = ele.no =IntSL2C(pTar->Strp,pTar->Endp, GetOriginPoint(), fabs(GetRadius()),ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
	  case ENT_CIRCLE:
		{
			rt = ele.no =IntSC2C(GetOriginPoint(), fabs(GetRadius()),pTar->Strp, pTar->r,ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}
	  case ENT_ARC:
		{
			rt = ele.no =IntSC2C(GetOriginPoint(), fabs(GetRadius()),pTar->Strp, pTar->r,ptInt,ptint2);
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt == 2)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
		default:
			rt = ele.no = 0;break;
	}
	return rt;
}

int CCircle::Intersection(CDraw * pDraw,CDPoint ptPick,CDPoint &ptInt,ELEMENT & ele)
{
	int rt = 0;
	CDPoint ptint2;
	switch(pDraw->GetShapeType())
	{
	  case ENT_LINE:
		{
			rt = IntSL2C(pDraw->GetOriginPoint(), ((CLine*)pDraw)->GetEndPoint(), GetOriginPoint(), GetRadius(),ptInt,ptint2);
			ele.no = rt;
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt != 0)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
	  case ENT_CIRCLE:
		{
			rt = IntSC2C(GetOriginPoint(), GetRadius(),pDraw->GetOriginPoint(), ((CCircle*)pDraw)->GetRadius(),ptInt,ptint2);
			ele.no = rt;
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt != 0)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
	  case ENT_ARC:
		{
			rt = IntSC2C(GetOriginPoint(), GetRadius(),pDraw->GetOriginPoint(), ((CArc*)pDraw)->GetRadius(),ptInt,ptint2);
			ele.no = rt;
			ele.Strp = ptInt;
			ele.Endp = ptint2;
			if(rt != 0)
			{
				if(ptPick.Length(ptint2) < ptPick.Length(ptInt))
					ptInt = ptint2;
			}
		}break;
	}
	return rt;
}

void CCircle::Scale(CDPoint ptbase,double sx,double sy)
{
  CDPoint ptS,ptE,ptCen;
	if(sx > sy)
	  m_rad *= sx;
	else
	  m_rad *= sy;

	m_ptOrigin.x = (m_ptOrigin.x - ptbase.x) * fabs(sx) + ptbase.x;
	m_ptOrigin.y = (m_ptOrigin.y - ptbase.y) * fabs(sy) + ptbase.y;
	return;
}

void CCircle::Mirror(CDPoint pt1,CDPoint pt2)
{
	m_ptOrigin = GetOriginPoint().Mirror(pt1,pt2);
	return;
}


void CCircle::Move(double x,double y,double z)
{
	m_ptOrigin += CDPoint(x,y,z);
}

void CCircle::Rotate(CDPoint ptCen,double ang)
{
	if(ang != 0.)
	{
		m_ptOrigin = m_ptOrigin.Rotate(ptCen,ang);
	}
}

void CCircle::Move(CDPoint pt)
{
	m_ptOrigin += pt;
}

CDraw * CCircle::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CCircle();
	pDraw->Duplicate(this);
	return pDraw;
}

BOOL CCircle::Extrusion(double * pExt)
{
	BOOL rt = TRUE;
	double ex,ey,ez;
	ex = pExt[0];
	ey = pExt[1];
	ez = pExt[2];
	if((fabs(ex - 0) < ZERO) && (fabs(ey - 0) < ZERO) && (ez >= 0))
	{
		rt =TRUE;
	}
	else if((fabs(ex - 0) < ZERO) && (fabs(ey - 0) < ZERO) && (ez < 0))
	{
		Mirror(CDPoint(0,0),CDPoint(0,10));
		rt =TRUE;
	}
	else
		rt =FALSE;
	return rt;
}

void CCircle::SetRect()
{
	m_pRect->top = GetOriginPoint().y + m_rad;
	m_pRect->bottom = GetOriginPoint().y - m_rad;
	m_pRect->left = GetOriginPoint().x - m_rad;
	m_pRect->right = GetOriginPoint().x + m_rad;
}
void CCircle::SetRadiusPlus(double inc)
{
	m_rad += inc;
}
void CCircle::SetRadius(double rad)
{
	m_rad  = rad;
}

void CCircle::Set(CDPoint ptCen,double rad)
{
	SetOriginPoint(ptCen);
	m_rad  = rad;
}

int CCircle::Offset(CDPoint ptBase,double OffDist,ELEMENT & ele)
{
	double lng = ele.Strp.Length(ptBase);
	if(lng > m_rad)
		ele.r += OffDist;
	else
		ele.r -= OffDist;
	return 0;
}

CDraw * CCircle::Offset(CDPoint ptBase,double OffDist)
{
	CDraw * pEle;
	pEle = CreateEle();
	double rad;
	Offset(ptBase,OffDist,rad);
	((CCircle*)pEle)->SetRadius(rad);
	return pEle;
}
void CCircle::Offset(CDPoint ptBase,double OffDist,CCircle & circle)
{
	circle.Duplicate(this);
	Offset(ptBase,OffDist,circle.m_rad);
}

void  CCircle::Offset(CDPoint ptBase,double OffDist,double & rad)
{
	double lng = GetCenterPoint().Length(ptBase);
	if(lng > m_rad)
		rad =  m_rad + OffDist;
	else
		rad = m_rad - OffDist;
}
void CCircle::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	SetOriginPoint(pDraw->GetOriginPoint());
	m_rad = ((CCircle*)pDraw)->m_rad;
}

void CCircle::DuplicateTrim(CDraw * pDraw,CDPoint ptClick,CDPoint ptInt,CDPoint ptCen)
{
	Duplicate(pDraw);
}

CDPoint CCircle::GetPointAngle(double ang)
{
	CDPoint pt;
	pt.x = cos(ang)*m_rad + GetCenterPoint().x;
	pt.y = sin(ang)*m_rad + GetCenterPoint().y;
	return pt;
}

double CCircle::FindItem(int snap,VIEW * pView,double gap,CDPoint pt,CDPoint & ptPick,int nMaxGap,CDPoint * ptBase)
{
	double dDist = -1.;
	ptPick = pt;
	double rad = pt.Length(m_ptOrigin);
	double lng = fabs(rad-m_rad);
	lng *= pView->ZoomLevel;

	if(lng <= gap)
		dDist = 1.;
	else if((lng <= nMaxGap) && (lng > gap))
		dDist = lng;

	if(dDist > 0)
	{
		ptPick = FindSnapPoint(snap,NULL,pt,ptBase);
	}
/*
	if(dDist > 0)
	{
		switch(snap)
		{
			case FIND_MID:
			case FIND_CEN:
				ptPick = GetCenterPoint();break;
			case FIND_QRT:
			{
				double lng=1e10;
				double ang,lg;
				CDPoint ptTemp;
				for(int i=0;i < 4; i++)
				{
					ang = (PI/2) * i;
					ptTemp.x = GetCenterPoint().x + cos(ang) * GetRadius();
					ptTemp.y = GetCenterPoint().y + sin(ang) * GetRadius();
					lg = pt.Length(ptTemp);
					if(lg < lng)
					{
						lng = lg;
						ptPick = ptTemp;
					}
				}
			}break;
			case FIND_NEAREST:
			{
				if((int)lng > gap)
						dDist = -1.;
			}break;
			case FIND_TAN:
//			case FIND_INT:
			case FIND_NEAR:
				IsPtOnLine(ptPick,ptPick,lng);break;
//			default: dDist = -1;break;
		}
	}
*/
	return dDist;
}

CDPoint CCircle::FindSnapPoint(int snap,CDraw * pFirst,CDPoint pt,CDPoint * ptBase)
{
	CDPoint ptPick,ptOld;
	double lng,lngold;
	lng = lngold = DBL_MAX;
	ELEMENT ele;
	int bit = 0;
	int nfind;
	for(int i=0; i < NO_FIND_SNAP; i++)
	{
		bit = 1 << i;
		nfind = snap & bit;
		switch(nfind)
		{
			case FIND_CEN:
			{
				ptOld = GetCenterPoint();
				lng = pt.Length(ptOld);
				if(lng < lngold)
				{
					lngold = lng;
					ptPick = ptOld;
				}
			}break;
			case FIND_TAN:
			{
				if(ptBase)
				{
					IsPtOnLine(*ptBase,ptOld,lng);
					lng = pt.Length(ptOld);
					if(lng < lngold)
					{
						lngold = lng;
						ptPick = ptOld;
					}
				}
			}break;
			case FIND_NEAREST:
			case FIND_NEAR:
			{
				IsPtOnLine(pt,ptOld,lng);
				lng = pt.Length(ptOld);
				if(lng < lngold)
				{
					lngold = lng;
					ptPick = ptOld;
				}
			}break;
			case FIND_PER:
			{
				if(ptBase)
				{
					GetPerpendicular(*ptBase,ptOld,lng);
					lng = pt.Length(ptOld);
					if(lng < lngold)
					{
						lngold = lng;
						ptPick = ptOld;
					}
				}
			}break;
			case FIND_INT:
			{
				if(pFirst)
					Intersection(pFirst,pt,ptPick,ele);
			}break;
			case FIND_QRT:
			{
				double lngtemp=DBL_MAX;
				double ang,lg;
				CDPoint ptTemp;
				for(int i=0;i < 4; i++)
				{
					ang = (PI/2) * i;
					ptTemp.x = GetCenterPoint().x + cos(ang) * GetRadius();
					ptTemp.y = GetCenterPoint().y + sin(ang) * GetRadius();
					lg = pt.Length(ptTemp);
					if(lg < lngtemp)
					{
						lngtemp = lg;
						ptOld = ptTemp;
					}
				}
				if(lngtemp < lngold)
				{
					lngold = lngtemp;
					ptPick = ptOld;
				}
			}break;
		}
	}
	return ptPick;
}



void CCircle::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	CPen pen,* pOldPen;
	GetPenStyle(color,ltype,penwidth,pen,TRUE);
	pOldPen = pDC->SelectObject(&pen);

	CDPoint old_pt;
	double angEnd = PI  + PI;
	double incAng = g_GetTolerance(GetRadius(),0.01);
	double i = incAng;
	old_pt =GetOriginPoint().Rotate(0,m_rad);
	int cnt = 0;
	CPoint * pt;
	pt = new CPoint[1024];
	double scale;
	scale = ptBase.z;
	CDPoint ptPrintPageCenter = CDPoint(pInfo->m_rectDraw.right/2.,fabs(pInfo->m_rectDraw.top/2.));
	CDPoint ptOrg = ptBase;
	ptOrg *= CDPoint(METRIC_SCALE,METRIC_SCALE);
	while (i <= angEnd)
	{
		ConvertMatrix(old_pt,old_pt.x,old_pt.y,old_pt.z);
		old_pt = old_pt.Scale(ptBase,scale,scale);
		old_pt *= CDPoint(METRIC_SCALE,METRIC_SCALE);
		old_pt += (ptPrintPageCenter - ptOrg);
		pt[cnt].x = (int)old_pt.x;
		pt[cnt].y = (int)old_pt.y;

		old_pt = GetOriginPoint().Rotate(i,m_rad);
		i += incAng;
		cnt++;
	}
	old_pt = GetOriginPoint().Rotate(angEnd,m_rad);
	ConvertMatrix(old_pt,old_pt.x,old_pt.y,old_pt.z);
	old_pt = old_pt.Scale(ptBase,scale,scale);
	old_pt *= CDPoint(METRIC_SCALE,METRIC_SCALE);
	old_pt += (ptPrintPageCenter - ptOrg);
	pt[cnt].x = (int)old_pt.x;
	pt[cnt].y = (int)old_pt.y;
	cnt++;
	pDC->Polyline(pt, cnt); 
	pDC->SelectObject(pOldPen);	
	delete [] pt;
}



void CCircle::plotEntityScreen(VIEW * pView, CDC * pDC,int color,CDPoint pt)
{
	COLORREF col;
	if(pDC->IsPrinting()) 
	{
		if((GetColorNo() == COLOR_WHITE) || (GetColorNo() == 0) || (GetColorNo() == 255))
			col = 0;
		else
			col = GetColor(color);
	}
	else
		col = GetColor(color);

	CPen pen,* pOldPen;
	GetPenStyle(col,1,pen);
//	pDC->SetROP2(R2_COPYPEN);
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);

	CDPoint ptCen,pt2;
	CPoint ell_ul,ell_lr;

	ptCen = GetOriginPoint(pt);
	pt2.x = ptCen.x + GetRadius();
	pt2.y = ptCen.y + GetRadius();
	ell_ul = pt2.Real2Screen(pView);
	pt2.x = ptCen.x - GetRadius();
	pt2.y = ptCen.y - GetRadius();
	ell_lr = pt2.Real2Screen(pView);
	pDC->Ellipse(ell_ul.x,ell_ul.y,ell_lr.x,ell_lr.y);
	pDC->SelectObject(pOldPen);
	if(color == COLOR_INFO)
	{
		Sleep(100);
		col = CadColor[GetColorNo()];
		CPen pen(PS_SOLID, 1, col), *pOldPen;
		pOldPen = pDC->SelectObject(&pen);
		pDC->Ellipse(ell_ul.x,ell_ul.y,ell_lr.x,ell_lr.y);
		pDC->SelectObject(pOldPen);
	}
	pDC->SelectObject(pOldBrush);
}

void CCircle::plotEntityScreenCOLORREF(VIEW * pView, CDC * pDC,COLORREF col,BOOL blink)
{
	CPen pen,* pOldPen;
	GetPenStyle(col,1,pen);
//	pDC->SetROP2(R2_COPYPEN);
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);

	CPoint ptCen,ell_ul,ell_lr;
	ptCen = GetCenterPoint().Real2Screen(pView);
	CDPoint pt2;
	pt2.x = GetCenterPoint().x + GetRadius();
	pt2.y = GetCenterPoint().y + GetRadius();
	ell_ul = pt2.Real2Screen(pView);

	pt2.x = GetCenterPoint().x - GetRadius();
	pt2.y = GetCenterPoint().y - GetRadius();
	ell_lr = pt2.Real2Screen(pView);
	pDC->Ellipse(ell_ul.x,ell_ul.y,ell_lr.x,ell_lr.y);
	pDC->SelectObject(pOldPen);
	if(blink)
	{
		Sleep(100);
		col = CadColor[GetColorNo()];
		CPen pen(PS_SOLID, 1, col), *pOldPen;
		pOldPen = pDC->SelectObject(&pen);
		pDC->Ellipse(ell_ul.x,ell_ul.y,ell_lr.x,ell_lr.y);
		pDC->SelectObject(pOldPen);
	}
	pDC->SelectObject(pOldBrush);
}

void CCircle::plotEntityScreen(VIEW * pView, CDC * pDC,int color)
{
	BOOL blink = FALSE;
	COLORREF col;
	col = GetColor(color);
	if(color == COLOR_INFO)
		blink = TRUE;
	plotEntityScreenCOLORREF(pView,pDC,col,blink);

/*		pt2 = m_pt.Real2Screen(pView);
	pDC->SetROP2(R2_COPYPEN);
	CPen pen(PS_SOLID, 1, RGB(192,192,192)), *pOldPen;
	pOldPen = pDC->SelectObject(&pen);
	pDC->MoveTo(pt1.x,pt1.y);
	pDC->LineTo(pt2.x,pt2.y);
	pDC->SelectObject(pOldPen);
*/
}

void CCircle::glPlotEntity_Direct(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);
	DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CCircle::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
	glDrawBuffer(GL_FRONT);

	if (IsHugeZoom(pView))
	{
		COLORREF col = rgbcolor;
		if (GetColorRGB() == rgbcolor && GetSelected())
			col = CadColor[g_Color_Select()];
		DisplaySub(pView, col, GetLineType(), x, y, xScale, yScale, Rotation, cx, cy);
	}
	else
	{
		BOOL bReady = TRUE;
		if (GetNoGenList() == 0 || NeedReTess(pView))
		{
			if (s_bInListCompile)
				bReady = (GetNoGenList() != 0);   // 컴파일 중엔 재생성 불가 → 기존 리스트 사용
			else
			{
				if (GetNoGenList() != 0) m_bDirty = true;
				Display(pView, GetColorRGB(), GetLineType(), x, y, xScale, yScale, Rotation, cx, cy);
			}
		}
		if (bReady)
		{
			if (GetColorRGB() != rgbcolor)
				DisplaySub(pView, rgbcolor, GetLineType(), x, y, xScale, yScale, Rotation, cx, cy);
			else if (GetSelected() == FALSE)
				glCallList(GetNoGenList());
			else
				glCallList(GetNoGenList() + 1);
		}
	}

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);   // 기존: s_bInListCompile일 때 return 하면서 복원 누락
}

#if 0
void CCircle::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);

	if(GetNoGenList() == 0)
	{
		if(s_bInListCompile) return;
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
		glCallList(GetNoGenList());
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetSelected() == FALSE)
		glCallList(GetNoGenList());
	else
		glCallList(GetNoGenList()+1);

	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}
#endif

#if 0
int CCircle::Display_Circle(VIEW * pView)
{
	double rad = GetRadius();
	double angInc;
	angInc= g_GetTolerance(rad,0.01);
	rad *= pView->ZoomLevel;
	CDPoint ptCen;
	ptCen = GetCenterPoint();

	int cnt = g_Matrix_arr->GetSize();
	SGLMatrix44 * pMat = NULL;
	CDPoint new_pt;
	double sa,angEnd;
	sa =  0;
	angEnd = PI + PI;

	int sum = int(angEnd / angInc);
	sum += 2;
	sum *= 3;
	if((sum < 0) || (sum > NO_VERTEX_ARR))
		return 0;
	
	int size = 0;
	std::vector<double> v;
	while (sa < angEnd)
	{
		new_pt = ptCen.Rotate(sa,GetRadius());
		ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
		v.push_back(new_pt.x);
		v.push_back(new_pt.y);
		v.push_back(new_pt.z);
		sa += angInc;
	}
	new_pt = ptCen.Rotate(angEnd,GetRadius());
	ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
	v.push_back(new_pt.x);
	v.push_back(new_pt.y);
	v.push_back(new_pt.z);
	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_DOUBLE, 0, &v[0]);
	glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)(v.size() / 3));
	glDisableClientState(GL_VERTEX_ARRAY);
	return size;
}
#endif

int CCircle::Display_Circle(VIEW * pView)
{
	double step = GetDisplayStep(pView);
	int n = (int)ceil((PI + PI) / step);
	if (n < 8) n = 8;
	if (n > CIRCLE_MAX_LIST_SEG) n = CIRCLE_MAX_LIST_SEG;
	m_dTessStep = (PI + PI) / n;

	CDPoint ptCen = GetCenterPoint(), p;
	std::vector<double> v;
	v.reserve((n + 1) * 3);
	for (int i = 0; i <= n; ++i)
	{
		double a = (i == n) ? 0.0 : m_dTessStep * i;   // 마지막 점 = 시작점 (누적오차 없음)
		p = ptCen.Rotate(a, GetRadius());
		ConvertMatrix(p, p.x, p.y, p.z);
		v.push_back(p.x);  v.push_back(p.y);  v.push_back(p.z);
	}
	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_DOUBLE, 0, &v[0]);
	glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)(v.size() / 3));
	glDisableClientState(GL_VERTEX_ARRAY);
	return n;
}
double FindNearestAngle(double dAngle, double dStep = 10.0)
{
    // 반올림으로 가장 가까운 배수 찾기
    return floor(dAngle / dStep + 0.5) * dStep;
}

void CCircle::RemoveDrawOffsetArrowOn(int dir,double ang_st,VIEW * pView, COLORREF rgbcolor)
{
	double lng = 5. / pView->ZoomLevel;
	double ang,rad_pt,l;
	BOOL bstCen = TRUE;//GetCl_StartPoint();
	CArc arc;
	BOOL dir_ar;
	arc.SetOriginPoint(GetCenterPoint());
	arc.SetRadius(GetRadius());

	CDPoint ptMid = arc.GetMiddlePoint();
	arc.SetPoint(ptMid,FALSE);
	ptMid = arc.GetMiddlePoint();
	arc.SetPoint(ptMid,FALSE);
	rad_pt = -lng;
	arc.SetRadius(GetRadius() + rad_pt);
	
	CDPoint pts,pte;
	double a1;
	ang = ang_st;
	if(bstCen == TRUE)
	{
		ang = FindNearestAngle(ang,(PI/4.));
	}

	pts = GetCenterPoint().Rotate(ang,GetRadius());
	arc.SetPoint(pts,TRUE);
	a1 = PI / 4;
	if(dir == TURN_LEFT)
	{
		if(rad_pt < 0)
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang+a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CCW);
			dir_ar = FALSE;
		}
		else
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang-a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CW);
			dir_ar = TRUE;
		}
	}
	else
	{
		if(rad_pt > 0)
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang+a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CCW);
			dir_ar = FALSE;
		}
		else
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang-a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CW);
			dir_ar = TRUE;
		}
	}

#ifdef _DEBUG
//pts.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//pte.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	CDPoint pt;
	pts = GetCenterPoint().Rotate(ang,arc.GetRadius());
	Set_glDrawColor(rgbcolor);
	if(bstCen == TRUE)
		pt = GetCenterPoint();
	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(pt.x,pt.y,pt.z);
		glVertex3d(pts.x,pts.y,pts.z);
	glEnd();

	arc.DisplaySub(pView,rgbcolor);
	arc.DrawFilledTriangle(arc.GetPoint(FALSE),pView,rgbcolor,dir_ar);
}

void CCircle::DrawOffsetArrowOn(int dir,CDPoint pt,VIEW * pView, COLORREF rgbcolor)
{
	double lng = 5. / pView->ZoomLevel;
	double ang,rad_pt,l;
	BOOL bstCen = GetCl_StartPoint();
	CArc arc;
	BOOL dir_ar;
	arc.SetOriginPoint(GetCenterPoint());
	arc.SetRadius(GetRadius());

	CDPoint ptMid = arc.GetMiddlePoint();
	arc.SetPoint(ptMid,FALSE);
	ptMid = arc.GetMiddlePoint();
	arc.SetPoint(ptMid,FALSE);
	if(bstCen == TRUE)
		rad_pt = -lng;
	else
	{
		l = GetCenterPoint().Length(pt);
		rad_pt = (l < GetRadius()) ? -lng : lng;
	}
	arc.SetRadius(GetRadius() + rad_pt);


	
	CDPoint pts,pte;
	double a1;
	ang = GetCenterPoint().Angle(pt);
	if(bstCen == TRUE)
	{
		ang = FindNearestAngle(ang,(PI/4.));
	}

	pts = GetCenterPoint().Rotate(ang,GetRadius());
	arc.SetPoint(pts,TRUE);
	a1 = PI / 4;
	if(dir == TURN_LEFT)
	{
		if(rad_pt < 0)
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang+a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CCW);
			dir_ar = FALSE;
		}
		else
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang-a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CW);
			dir_ar = TRUE;
		}
	}
	else
	{
		if(rad_pt > 0)
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang+a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CCW);
			dir_ar = FALSE;
		}
		else
		{
			arc.SetPoint(pts);
			pte = GetCenterPoint().Rotate(ang-a1,GetRadius());
			arc.SetPoint(pte,FALSE);
			arc.SetDir(DIR_CW);
			dir_ar = TRUE;
		}
	}

#ifdef _DEBUG
//pts.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(255,0,0));
//pte.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
#endif
	pts = GetCenterPoint().Rotate(ang,arc.GetRadius());
	Set_glDrawColor(rgbcolor);
	if(bstCen == TRUE)
		pt = GetCenterPoint();
	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(pt.x,pt.y,pt.z);
		glVertex3d(pts.x,pts.y,pts.z);
	glEnd();

	arc.DisplaySub(pView,rgbcolor);
	arc.DrawFilledTriangle(arc.GetPoint(FALSE),pView,rgbcolor,dir_ar);
}

void CCircle::DrawFilledTriangle(CDPoint pt,VIEW * pView, COLORREF rgbcolor,BOOL rvs)
{
//	DisplaySub(pView,rgbcolor,GetLineType());
	double ang;
	ang = GetCenterPoint().Angle(pt);
	if(GetDir() == DIR_CCW)
		ang += (PI / 2.);
	else
		ang -= (PI / 2.);

	glPushMatrix();
		glTranslated(pt.x,pt.y,pt.z);
		glRotated(ang*PI_DEG,0,0,1);		
//		glScaled(20.f,20.f,1.0f);
		glScaled(SIZE_ARROW/pView->ZoomLevel,SIZE_ARROW/pView->ZoomLevel,1.0f);

		Set_glDrawColor(rgbcolor);
    glBegin(GL_TRIANGLES);
			glVertex3d(-0.5,0.12,0);
			glVertex3d(0,0,0);
			glVertex3d(-0.5,-0.12,0);
    glEnd();

	glPopMatrix();
}


void CCircle::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	if((pView->bDrawCallList == true) && (GetSelected() == FALSE))

	if (!s_bInListCompile && IsHugeZoom(pView))          // 초고배율: 리스트 대신 즉시 그림
	{
		DisplaySub(pView, rgbcolor, ltype, x, y, xScale, yScale, Rotation, cx, cy);
		return;
	}
	if (GetNoGenList() != 0 && !m_bDirty && !s_bInListCompile && NeedReTess(pView))
		m_bDirty = true;                                  // 줌 변화 → 재분할

		if(GetNoGenList() == 0)
		{
			if(s_bInListCompile) return;
			SetNoGenList(glGenLists(2));
			m_ngenGeom = glGenLists(1);
			m_bDirty = true;
		}

		if(m_bDirty == true)
		{
		// capture the vertex array once; colour comes from the wrapper lists below
			glEnableClientState(GL_VERTEX_ARRAY);
			BeginList(m_ngenGeom,GL_COMPILE);
				glSetLineType(ltype,pView->ZoomLevel);
				Display_Circle(pView);
			EndList();
			glDisableClientState(GL_VERTEX_ARRAY);

			BeginList(GetNoGenList(),GL_COMPILE);
				Set_glDrawColor(rgbcolor);
				glCallList(m_ngenGeom);
			EndList();

			rgbcolor = CadColor[g_Color_Select()];
			BeginList(GetNoGenList()+1,GL_COMPILE);
				glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
				glCallList(m_ngenGeom);
			EndList();
			m_bDirty = false;
		}
		glCallList(GetNoGenList());

}

#if 0
void CCircle::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double rad = GetRadius();
	rad *= pView->ZoomLevel;
	CDPoint ptCen;
	ptCen = GetCenterPoint();
/*
	if(Rotation != 0)
		ptCen = ptCen.Rotate(CDPoint(cx,cy),Rotation);
	ptCen.x += x;
	ptCen.y += y;
*/
	int cnt = g_Matrix_arr->GetSize();
	SGLMatrix44 * pMat = NULL;
	CDPoint new_pt;
	double angInc;

		angInc= g_GetTolerance(rad,GetCircleTolerance());
//	angInc = 0.05;
	double sa,angEnd;
	sa =  0;
	angEnd = PI + PI;

	int sum = int(angEnd / angInc);
	sum += 2;
	sum *= 3;
	if(sum < 0) return;
	if(angInc > 0.0 && angEnd/angInc > 1996.0) angInc = angEnd/1996.0;   // cap tessellation to g_pVertex_arr capacity
	int size = 0;
	register int i;
	std::vector<double> v;
	while (sa < angEnd)
	{
		new_pt = ptCen.Rotate(sa,GetRadius());
/*		for(i = cnt-1; i >= 0; i--)
		{
			pMat = (SGLMatrix44*)g_Matrix_arr->GetAt(i);
			new_pt = pMat->operator*(new_pt);
		}
*/
		ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
		v.push_back(new_pt.x);
		v.push_back(new_pt.y);
		v.push_back(new_pt.z);
		sa += angInc;
	}
	new_pt = ptCen.Rotate(angEnd,GetRadius());
/*	for(i = cnt-1; i >= 0; i--)
	{
		pMat = (SGLMatrix44*)g_Matrix_arr->GetAt(i);
		new_pt = pMat->operator*(new_pt);
	}
*/
	ConvertMatrix(new_pt,new_pt.x,new_pt.y,new_pt.z);
	v.push_back(new_pt.x);
	v.push_back(new_pt.y);
	v.push_back(new_pt.z);

	glEnableClientState(GL_VERTEX_ARRAY);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype,pView->ZoomLevel);
	glVertexPointer(3, GL_DOUBLE, 0, &v[0]);
	glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)(v.size() / 3));

	glDisableClientState(GL_VERTEX_ARRAY);
	glDisable(GL_LINE_STIPPLE);
}
#endif

void CCircle::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	double step = GetDisplayStep(pView);
	double a0 = 0.0, span = PI + PI;
	CDPoint ptCen = GetCenterPoint();

	// 리스트 컴파일 중이 아니고, 블록 변환이 없을 때만 화면 클리핑
	if (IsHugeZoom(pView) && !s_bInListCompile && g_Matrix_arr->GetSize() == 0)
	{
		double vx0, vy0, vx1, vy1;
		if (GetGLViewWorldRect(vx0, vy0, vx1, vy1))
		{
			double m = 2.0 / pView->ZoomLevel;      // 2px 여유
			if (!CircleVisibleAngleRange(ptCen.x, ptCen.y, GetRadius(),
			                             vx0 - m, vy0 - m, vx1 + m, vy1 + m, a0, span))
				return;                              // 화면에 안 보임
		}
	}

	BOOL bFull = (span >= PI + PI - 1e-12);
	int n = (int)ceil(span / step);
	if (n < (bFull ? 8 : 1)) n = bFull ? 8 : 1;
	if (n > CIRCLE_MAX_VIS_SEG) n = CIRCLE_MAX_VIS_SEG;
	double d = span / n;

	CDPoint p;
	std::vector<double> v;
	v.reserve((n + 1) * 3);
	for (int i = 0; i <= n; ++i)
	{
		double a = (bFull && i == n) ? a0 : a0 + d * i;
		p = ptCen.Rotate(a, GetRadius());
		ConvertMatrix(p, p.x, p.y, p.z);
		v.push_back(p.x);  v.push_back(p.y);  v.push_back(p.z);
	}

	glEnableClientState(GL_VERTEX_ARRAY);
	Set_glDrawColor(rgbcolor);
	glSetLineType(ltype, pView->ZoomLevel);
	glVertexPointer(3, GL_DOUBLE, 0, &v[0]);
	glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)(v.size() / 3));
	glDisableClientState(GL_VERTEX_ARRAY);
	glDisable(GL_LINE_STIPPLE);
}

void CCircle::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
/*	ix1 = U2PXROT(GetOriginPoint().x,GetOriginPoint().y);
	iy1 = U2PYROT(GetOriginPoint().x,GetOriginPoint().y);
	ix2 = U2PXROT(m_pt.x,m_pt.y);
	iy2 = U2PYROT(m_pt.x,m_pt.y);
*/
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	CPen pen;
	HPEN hpen,hOldPen;
	HBRUSH hbrush,hOldbrush;
	GetPenStyle(rgbcolor,ltype,pen);
	hpen = (HPEN)pen;

	CBrush brush;
	brush.CreateStockObject(NULL_BRUSH);
	hbrush = (HBRUSH)brush;

	hOldbrush = (HBRUSH)SelectObject(hdc,hbrush);

	CPoint ptCen,ell_ul,ell_lr;
	CDPoint ptOrg;
	ptOrg = GetCenterPoint();
	ptOrg.x += x;
	ptOrg.y += y;
	ptCen = ptOrg.Real2Screen(pView);

	CDPoint pt2;
	pt2.x = ptOrg.x + GetRadius();
	pt2.y = ptOrg.y + GetRadius();
	ell_ul = pt2.Real2Screen(pView);

	pt2.x = ptOrg.x - GetRadius();
	pt2.y = ptOrg.y - GetRadius();
	ell_lr = pt2.Real2Screen(pView);

	hOldPen = (HPEN)SelectObject(hdc,hpen);
	if(g_dist(ell_ul.x,ell_ul.y,ell_lr.x,ell_lr.y) < 4)
	{
		SetPixel(hdc,ell_ul.x,ell_ul.y,rgbcolor);
	}
	else
		Ellipse(hdc,ell_ul.x,ell_ul.y,ell_lr.x,ell_lr.y);
	SelectObject(hdc,hOldPen);
	SelectObject(hdc,hOldbrush);
	DeleteObject(pen);
	DeleteObject(brush);

//	DrawRect(pView,hdc,rgbcolor);

#if 0
	if(rgbcolor < 0)
		rgbcolor = GetColorRGB();

	double x1,y1,x2,y2;
	x1 = GetOriginPoint().x-GetRadius();
	y1 = GetOriginPoint().y-GetRadius();
	x2 = GetOriginPoint().x+GetRadius();
	y2 = GetOriginPoint().y+GetRadius();
	if((m_pLtype == NULL) || (m_pLtype->PatternLength==0))
	{ // Solid Line
		CPoint pt1,pt2;
		pt1 = CDPoint(x1,y1).Real2Screen(pView);
		pt2 = CDPoint(x2,y2).Real2Screen(pView);
		HPEN		pen, oldpen;
//		CBrush brush, *pOldBrush;
		pen = CreatePen(PS_SOLID, 1, rgbcolor);
//		brush.CreateStockObject(NULL_BRUSH);

		oldpen = (HPEN)SelectObject(hdc, pen);
//		SelectObject(hdc,&brush);
		Ellipse( hdc,pt1.x,pt1.y,pt2.x,pt2.y);

		SelectObject(hdc, oldpen);
		DeleteObject(pen);
	}
	else
	{ // Line has Pattern
		double scale = GetLineTypeScale();
		double primeter = 2*PI*GetRadius()*xScale;

		if((primeter<m_pLtype->PatternLength*scale) || (m_pLtype->PatternLength*scale * pView->PPU*pView->ZoomLevel<5))
		{
			CPoint pt1,pt2;
			pt1 = CDPoint(x1,y1).Real2Screen(pView);
			pt2 = CDPoint(x2,y2).Real2Screen(pView);
			HPEN		pen, oldpen;
			pen = CreatePen(PS_SOLID, 0, rgbcolor);
			oldpen = (HPEN)SelectObject(hdc, pen);
			Ellipse( hdc,pt1.x,pt1.y,pt2.x,pt2.y);
			SelectObject(hdc, oldpen);
			DeleteObject(pen);
		}
		else
		{
				double n, alpha;
				double x11, y11;
				double x21, y21;
				double PatternStartPoint=0;
				double len = 0;

				scale = primeter/ceil(primeter/(m_pLtype->PatternLength*scale))/m_pLtype->PatternLength;
				n = ceil((primeter*pView->ZoomLevel*pView->PPU) / 5);
				if(n<8)	n = 8;
				if(n>100)
					n=100;
				alpha = 2*PI/n;

				x21 = GetOriginPoint().x + GetRadius();
				y21 = GetOriginPoint().y;
				for(int i=1; i<=n; i++)
				{
					x11 = x21;
					y11 = y21;
					x21 = GetOriginPoint().x + GetRadius()*cos(alpha*double(i));
					y21 = GetOriginPoint().y + GetRadius()*sin(alpha*double(i));
					len = sqrt((x11-x21)*(x11-x21)+(y11-y21)*(y11-y21));
					DrawDashLine(pView, hdc, *m_pLtype, x11, y11, x21, y21, rgbcolor, scale, PatternStartPoint, x, y, xScale, yScale, Rotation);
					PatternStartPoint = fmod(PatternStartPoint+len,m_pLtype->PatternLength*scale);
				}
		}
	}
#endif
}

CString CCircle::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_CIRCLE);
	strinfo.Format(str,GetColorNo(),GetLayer(),GetOriginPoint().x-ptOrg.x,GetOriginPoint().y-ptOrg.y,GetRadius()*2.,GetRadius(),GetRadius()*2.*PI);
	return strinfo;
}

BOOL CCircle::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("CIRCLE"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, GetOriginPoint().x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, GetOriginPoint().y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, GetOriginPoint().z);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 40, GetRadius());
    return TRUE;
}