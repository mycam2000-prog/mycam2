//
// SplineIntersect.cpp
// CSpline_NURBS 와 직선/원의 교점 계산
// m_CurvePoints (폴리라인) 의 각 세그먼트와 교점 탐색
//

#include "StdAfx.h"
#include "Spline_NURBS.h"
#include <math.h>
#include <vector>

#define SPL_INT_EPS   1.0e-10

static double Dist2D(double x1,double y1,double x2,double y2)
{
    double dx=x2-x1, dy=y2-y1;
    return sqrt(dx*dx+dy*dy);
}

// ---------------------------------------------------------------------------
// 선분 (p1->p2) 과 선분 (p3->p4) 교점
// t : p1->p2 의 파라미터 (0~1)
// ---------------------------------------------------------------------------
static bool SegSeg(double x1,double y1,double x2,double y2,
                   double x3,double y3,double x4,double y4,
                   double& ix,double& iy)
{
    double dx1=x2-x1, dy1=y2-y1;
    double dx2=x4-x3, dy2=y4-y3;
    double denom = dx1*dy2 - dy1*dx2;
    if (fabs(denom) < SPL_INT_EPS) return false;   // 평행

    double t = ((x3-x1)*dy2 - (y3-y1)*dx2) / denom;
    double s = ((x3-x1)*dy1 - (y3-y1)*dx1) / denom;

    if (t < -SPL_INT_EPS || t > 1.0+SPL_INT_EPS) return false;
    if (s < -SPL_INT_EPS || s > 1.0+SPL_INT_EPS) return false;

    ix = x1 + t*dx1;
    iy = y1 + t*dy1;
    return true;
}

// ---------------------------------------------------------------------------
// 선분 (p1->p2) 과 원 (cx,cy,r) 교점
// ---------------------------------------------------------------------------
static int SegCircle(double x1,double y1,double x2,double y2,
                     double cx,double cy,double r,
                     double& ix0,double& iy0,
                     double& ix1,double& iy1)
{
    double dx = x2-x1, dy = y2-y1;
    double fx = x1-cx, fy = y1-cy;

    double a = dx*dx + dy*dy;
    double b = 2.0*(fx*dx + fy*dy);
    double c = fx*fx + fy*fy - r*r;
    double disc = b*b - 4.0*a*c;

    if (disc < 0.0) return 0;
    if (a < SPL_INT_EPS) return 0;

    int cnt = 0;
    double sq = sqrt(disc < 0.0 ? 0.0 : disc);

    double t0 = (-b - sq) / (2.0*a);
    double t1 = (-b + sq) / (2.0*a);

    if (t0 >= -SPL_INT_EPS && t0 <= 1.0+SPL_INT_EPS)
    {
        ix0 = x1 + t0*dx;
        iy0 = y1 + t0*dy;
        cnt++;
    }
    if (fabs(disc) > SPL_INT_EPS &&
        t1 >= -SPL_INT_EPS && t1 <= 1.0+SPL_INT_EPS)
    {
        if (cnt == 0) { ix0=x1+t1*dx; iy0=y1+t1*dy; }
        else          { ix1=x1+t1*dx; iy1=y1+t1*dy; }
        cnt++;
    }
    return cnt;
}

// ===========================================================================
// CSpline_NURBS 와 직선의 교점
//   ptLine1, ptLine2 : 직선 위의 두 점 (무한 직선)
//   ptsOut           : 교점 배열 (여러 개 가능)
// ===========================================================================
int CSpline_NURBS::IntersectLine(CDPoint ptLine1, CDPoint ptLine2,
                                 std::vector<CDPoint>& ptsOut)
{
    ptsOut.clear();
    int total = (int)m_CurvePoints.GetSize();
    if (total < 2) return 0;

    // 직선을 충분히 긴 선분으로 확장
    double dx = ptLine2.x - ptLine1.x;
    double dy = ptLine2.y - ptLine1.y;
    double len = sqrt(dx*dx + dy*dy);
    if (len < SPL_INT_EPS) return 0;

    const double BIG = 1.0e9;
    double lx1 = ptLine1.x - dx/len*BIG;
    double ly1 = ptLine1.y - dy/len*BIG;
    double lx2 = ptLine1.x + dx/len*BIG;
    double ly2 = ptLine1.y + dy/len*BIG;

    for (int i = 0; i < total-1; i++)
    {
        double ix, iy;
        if (SegSeg(m_CurvePoints[i].x,   m_CurvePoints[i].y,
                   m_CurvePoints[i+1].x, m_CurvePoints[i+1].y,
                   lx1, ly1, lx2, ly2,
                   ix, iy))
        {
            // 중복 제거
            bool bDup = false;
            for (int k = 0; k < (int)ptsOut.size(); k++)
            {
                if (Dist2D(ptsOut[k].x, ptsOut[k].y, ix, iy) < 1.0e-6)
                { bDup = true; break; }
            }
            if (!bDup)
            {
                CDPoint pt;
                pt.x = ix; pt.y = iy; pt.z = 0.0;
                ptsOut.push_back(pt);
            }
        }
    }
    return (int)ptsOut.size();
}

// ===========================================================================
// CSpline_NURBS 와 원의 교점
//   ptCenter : 원 중심
//   dRadius  : 반지름
//   ptsOut   : 교점 배열 (여러 개 가능)
// ===========================================================================
int CSpline_NURBS::IntersectCircle(CDPoint ptCenter, double dRadius,
                                   std::vector<CDPoint>& ptsOut)
{
    ptsOut.clear();
    int total = (int)m_CurvePoints.GetSize();
    if (total < 2) return 0;

    for (int i = 0; i < total-1; i++)
    {
        double ix0=0,iy0=0,ix1=0,iy1=0;
        int cnt = SegCircle(
            m_CurvePoints[i].x,   m_CurvePoints[i].y,
            m_CurvePoints[i+1].x, m_CurvePoints[i+1].y,
            ptCenter.x, ptCenter.y, dRadius,
            ix0, iy0, ix1, iy1);

        for (int j = 0; j < cnt; j++)
        {
            double ix = (j==0) ? ix0 : ix1;
            double iy = (j==0) ? iy0 : iy1;

            // 중복 제거
            bool bDup = false;
            for (int k = 0; k < (int)ptsOut.size(); k++)
            {
                if (Dist2D(ptsOut[k].x, ptsOut[k].y, ix, iy) < 1.0e-6)
                { bDup = true; break; }
            }
            if (!bDup)
            {
                CDPoint pt;
                pt.x = ix; pt.y = iy; pt.z = 0.0;
                ptsOut.push_back(pt);
            }
        }
    }
    return (int)ptsOut.size();
}
