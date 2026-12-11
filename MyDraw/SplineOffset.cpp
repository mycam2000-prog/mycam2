//
// SplineOffset.cpp
// CSpline_NURBS offset
//
// AutoCAD 방식:
//   1. m_CurvePoints (폴리라인) 각 점에서 법선 방향으로 dOffset 이동
//   2. 이동된 점들로 새 CSpline_NURBS 생성 (fit point 보간)
//
#include "StdAfx.h"
#include "Spline_NURBS.h"
#include "../mydraw/DxfSpline.h"
#include <math.h>
#include <vector>

#define SPL_OFF_EPS  1.0e-10

// ---------------------------------------------------------------------------
// 법선 벡터 계산 (2D, 좌측 법선)
// 진행방향 (dx,dy) -> 법선 (-dy, dx) 정규화
// ---------------------------------------------------------------------------
static void CalcNormal(double dx, double dy,
                       double& nx, double& ny)
{
    double len = sqrt(dx*dx + dy*dy);
    if (len < SPL_OFF_EPS) { nx=0.0; ny=1.0; return; }
    // 좌측 법선 (반시계 방향)
    nx = -dy / len;
    ny =  dx / len;
}

// ---------------------------------------------------------------------------
// 폴리라인 각 점의 법선 계산
// 내부점: 앞뒤 세그먼트 법선의 평균 (miter)
// 끝점  : 인접 세그먼트 법선 그대로
// ---------------------------------------------------------------------------
static void CalcNormals(const std::vector<double>& px,
                        const std::vector<double>& py,
                        std::vector<double>& nx,
                        std::vector<double>& ny)
{
    int n = (int)px.size();
    nx.resize(n, 0.0);
    ny.resize(n, 0.0);

    int i;
    for (i = 0; i < n; i++)
    {
        double ax=0, ay=0, bx=0, by=0;
        double dx, dy;
        bool hasPrev = (i > 0);
        bool hasNext = (i < n-1);

        if (hasPrev)
        {
            dx = px[i]-px[i-1]; dy = py[i]-py[i-1];
            CalcNormal(dx, dy, ax, ay);
        }
        if (hasNext)
        {
            dx = px[i+1]-px[i]; dy = py[i+1]-py[i];
            CalcNormal(dx, dy, bx, by);
        }

        if (hasPrev && hasNext)
        {
            double avgx = ax+bx, avgy = ay+by;
            double len = sqrt(avgx*avgx + avgy*avgy);
            if (len < SPL_OFF_EPS) { nx[i]=ax; ny[i]=ay; }
            else { nx[i]=avgx/len; ny[i]=avgy/len; }
        }
        else if (hasPrev) { nx[i]=ax; ny[i]=ay; }
        else if (hasNext) { nx[i]=bx; ny[i]=by; }
    }
}

// ---------------------------------------------------------------------------
// Miter 길이 보정
// 두 세그먼트 사이 miter 가 너무 길어지는 것을 방지
// ---------------------------------------------------------------------------
static double MiterScale(double nx1, double ny1,
                         double nx2, double ny2)
{
    double dot = nx1*nx2 + ny1*ny2;      // = cos(2φ)
    if (dot < -0.9999) return 1.0;       // ~180도 반전, 폭주 방지
    double c = (1.0 + dot) * 0.5;        // cos²φ
    if (c < 1.0e-12) return 1.0;
    double scale = 1.0 / sqrt(c);        // 1/cosφ
    return (scale > 3.0) ? 3.0 : scale;  // 합리적 상한
}
// ===========================================================================
// CSpline_NURBS::Offset
//   dOffset  : offset 거리 (양수=좌측, 음수=우측)
//   dTol     : 샘플링 공차 (기본 0.001)
//   반환값   : 새 CSpline_NURBS (호출자가 delete)
//              실패 시 NULL
// ===========================================================================
CSpline_NURBS* CSpline_NURBS::Offset(CDPoint pt, double dOffset, double dTol)
{
    int total = (int)m_CurvePoints.GetSize();
    if (total < 2) return NULL;
    if (fabs(dOffset) < SPL_OFF_EPS) return NULL;

    double mag = fabs(dOffset);   // 크기만 사용, 방향은 pt로 결정

    // ---- 1. 폴리라인 좌표 추출 ----
    std::vector<double> px(total), py(total);
    for (int i = 0; i < total; i++)
    {
        px[i] = m_CurvePoints.GetAt(i).x;
        py[i] = m_CurvePoints.GetAt(i).y;
    }

    // ---- 2. 각 점의 법선 계산 ----
    std::vector<double> nx, ny;
    CalcNormals(px, py, nx, ny);

    // ---- 2.5. pt 에 가장 가까운 곡선 점을 찾아 offset 부호 결정 ----
    // 가장 가까운 점의 +법선 방향이 pt 쪽이면 +, 반대면 - 를 선택
    double sign = 1.0;
    {
        int    iMin  = 0;
        double dMin2 = 1.0e300;
        for (int i = 0; i < total; i++)
        {
            double ddx = pt.x - px[i];
            double ddy = pt.y - py[i];
            double d2  = ddx*ddx + ddy*ddy;
            if (d2 < dMin2) { dMin2 = d2; iMin = i; }
        }
        double tx = pt.x - px[iMin];
        double ty = pt.y - py[iMin];
        double dotN = tx * nx[iMin] + ty * ny[iMin];
        sign = (dotN >= 0.0) ? 1.0 : -1.0;
    }
    double dOff = mag * sign;

    // ---- 3. 법선 방향으로 이동 ----
    std::vector<double> ox(total), oy(total);
    for (int i = 0; i < total; i++)
    {
        double scale = 1.0;
        if (i > 0 && i < total-1)
        {
            double dx0 = px[i]-px[i-1], dy0 = py[i]-py[i-1];
            double dx1 = px[i+1]-px[i], dy1 = py[i+1]-py[i];
            double n0x, n0y, n1x, n1y;
            CalcNormal(dx0, dy0, n0x, n0y);
            CalcNormal(dx1, dy1, n1x, n1y);
            scale = MiterScale(n0x, n0y, n1x, n1y);
        }
        ox[i] = px[i] + nx[i] * dOff * scale;
        oy[i] = py[i] + ny[i] * dOff * scale;
    }

    // ---- 4. 이동된 점들을 REALPOINT 배열로 변환 ----
    std::vector<REALPOINT> fitPts(total);
    double z0 = (m_CurvePoints.GetSize() > 0) ? m_CurvePoints.GetAt(0).z : 0.0;
    for (int i = 0; i < total; i++)
    {
        fitPts[i].x = ox[i];
        fitPts[i].y = oy[i];
        fitPts[i].z = z0;
    }

    // ---- 5. fit point 보간으로 새 스플라인 생성 ----
    DXFENTSPLINE entNew;
    DxfSplineClearEntity(entNew);
    entNew.Degree     = (m_noDeg >= 1) ? m_noDeg : 3;
    entNew.Flag       = (unsigned short)(DXF_SPL_PLANAR);
    entNew.pFitPt     = &fitPts[0];
    entNew.nFitPt     = total;
    entNew.TolKnot    = 1.0e-7;
    entNew.TolContolPt= 1.0e-7;
    entNew.TolFitPt   = 1.0e-10;

    std::vector<REALPOINT> resultPts;
    if (!DxfSplineToPolyline(&entNew, dTol, resultPts, NULL) ||
        resultPts.size() < 2)
        return NULL;

    // ---- 6. CSpline_NURBS 생성 (제어점/knot 역산) ----
    DXFSPLWORK w;
    if (!DxfSplineBuildWork(&entNew, w, NULL))
        return NULL;

    DXFENTSPLINE entCtrl;
    DxfSplineClearEntity(entCtrl);
    entCtrl.Degree      = w.p;
    entCtrl.Flag        = (unsigned short)(DXF_SPL_PLANAR);
    entCtrl.nControlPt  = (int)w.P.size();
    entCtrl.nKnot       = (int)w.U.size();
    entCtrl.TolKnot     = 1.0e-7;
    entCtrl.TolContolPt = 1.0e-7;
    entCtrl.TolFitPt    = 1.0e-10;

    std::vector<REALPOINT> ctrPts((int)w.P.size());
    std::vector<double>    knotVec((int)w.U.size());
    for (int i = 0; i < (int)w.P.size(); i++)
    {
        ctrPts[i].x = w.P[i].x;
        ctrPts[i].y = w.P[i].y;
        ctrPts[i].z = w.P[i].z;
    }
    for (int i = 0; i < (int)w.U.size(); i++)
        knotVec[i] = w.U[i];

    entCtrl.pCtrPt     = &ctrPts[0];
    entCtrl.pKnotValue = &knotVec[0];

    CSpline_NURBS* pNew = new CSpline_NURBS();
    pNew->SetContorlPoint(&entCtrl);
    pNew->SetEntityHeader(GetEntityHeader());

    return pNew;
}