//
// SplineTrim.cpp
// NURBS Knot Insertion 으로 스플라인을 파라미터 t 에서 분할
// The NURBS Book (Piegl & Tiller) Algorithm A5.1 기반
//
// AutoCAD TRIM 동작과 동일:
//   1. 교점의 파라미터 u 계산
//   2. u 에서 knot insertion (degree 번 삽입 -> 분할점 확정)
//   3. 앞/뒤 두 스플라인으로 분리
//   4. fit point 제거, flag 단순화
//
#include "StdAfx.h"
#include "Spline_NURBS.h"
#include "../mydraw/DxfSpline.h"
#include <math.h>
#include <vector>
#include <algorithm>

#define SPL_TRIM_EPS  1.0e-10

// ---------------------------------------------------------------------------
// 내부: knot span 탐색 (The NURBS Book A2.1)
// ---------------------------------------------------------------------------
static int FindSpan(int n, int p, double u, const std::vector<double>& U)
{
    if (u >= U[n+1]) return n;
    if (u <= U[p])   return p;
    int low=p, high=n+1, mid=(low+high)/2;
    while (u < U[mid] || u >= U[mid+1])
    {
        if (u < U[mid]) high=mid;
        else            low =mid;
        mid=(low+high)/2;
    }
    return mid;
}

// ---------------------------------------------------------------------------
// 내부: 기저함수 (The NURBS Book A2.2)
// ---------------------------------------------------------------------------
static void BasisFuns(int i, double u, int p,
                      const std::vector<double>& U,
                      std::vector<double>& N)
{
    N.assign(p+1, 0.0);
    N[0]=1.0;
    std::vector<double> left(p+1), right(p+1);
    for (int j=1; j<=p; j++)
    {
        left[j]  = u - U[i+1-j];
        right[j] = U[i+j] - u;
        double saved=0.0;
        for (int r=0; r<j; r++)
        {
            double denom = right[r+1]+left[j-r];
            double tmp   = (fabs(denom)<SPL_TRIM_EPS) ? 0.0 : N[r]/denom;
            N[r]  = saved + right[r+1]*tmp;
            saved = left[j-r]*tmp;
        }
        N[j]=saved;
    }
}

// ---------------------------------------------------------------------------
// 내부: 단일 knot insertion (The NURBS Book A5.1)
// u    : 삽입할 파라미터
// k    : knot span 인덱스
// P,W  : 제어점/weight (입력)
// Qp,Qw: 결과 제어점/weight (출력)
// ---------------------------------------------------------------------------
static void InsertKnot(int n, int p, double u, int k,
                       const std::vector<std::vector<double> >& P,
                       const std::vector<double>& W,
                       std::vector<double>& Ubar,
                       std::vector<std::vector<double> >& Q,
                       std::vector<double>& Qw,
                       const std::vector<double>& U)
{
    int m = n + p + 1;
    int dim = (int)P[0].size();

    Ubar.resize(m+2);
    Q.resize(n+2, std::vector<double>(dim, 0.0));
    Qw.resize(n+2, 1.0);

    // 새 knot vector
    for (int i=0; i<=k;   i++) Ubar[i]   = U[i];
    Ubar[k+1] = u;
    for (int i=k+1; i<=m; i++) Ubar[i+1] = U[i];

    // 변하지 않는 제어점 복사
    for (int i=0; i<=k-p; i++) { Q[i]=P[i]; Qw[i]=W[i]; }
    for (int i=k; i<=n;   i++) { Q[i+1]=P[i]; Qw[i+1]=W[i]; }

    // 영향받는 제어점 갱신
    std::vector<std::vector<double> > Rw(p+1, std::vector<double>(dim,0.0));
    std::vector<double>               Rw_w(p+1, 1.0);
    for (int i=0; i<=p; i++) { Rw[i]=P[k-p+i]; Rw_w[i]=W[k-p+i]; }

    for (int j=1; j<=p; j++)
    {
        int L = k-p+j;
        for (int i=0; i<=p-j; i++)
        {
            double denom = U[L+i+p-j+1] - U[L+i];
            double alpha = (fabs(denom)<SPL_TRIM_EPS) ? 0.0
                         : (u - U[L+i]) / denom;
            for (int d=0; d<dim; d++)
                Rw[i][d] = alpha*Rw[i+1][d] + (1.0-alpha)*Rw[i][d];
            Rw_w[i] = alpha*Rw_w[i+1] + (1.0-alpha)*Rw_w[i];
        }
        Q[L]     = Rw[0];   Qw[L]     = Rw_w[0];
        Q[k+p-j] = Rw[p-j]; Qw[k+p-j] = Rw_w[p-j];
    }
}

// ---------------------------------------------------------------------------
// The NURBS Book A5.1  Curve Knot Insertion (다중 삽입 r 회)
//   np,p,UP,Pw : 입력 (제어점은 동차좌표 Pw = (w*x, w*y, w*z, w))
//   u,k,s,r    : 삽입 파라미터/스팬/기존중복도/삽입횟수
//   nq,UQ,Qw   : 출력
// ---------------------------------------------------------------------------
static void CurveKnotIns(int np, int p, const std::vector<double>& UP,
                         const std::vector<std::vector<double> >& Pw,
                         double u, int k, int s, int r,
                         int& nq, std::vector<double>& UQ,
                         std::vector<std::vector<double> >& Qw)
{
    int dim = (int)Pw[0].size();   // 4 (동차)
    int mp = np + p + 1;
    nq = np + r;

    UQ.assign(mp + r + 1, 0.0);
    Qw.assign(nq + 1, std::vector<double>(dim, 0.0));
    std::vector<std::vector<double> > Rw(p + 1, std::vector<double>(dim, 0.0));

    // 새 knot vector
    for (int i = 0; i <= k;      i++) UQ[i]     = UP[i];
    for (int i = 1; i <= r;      i++) UQ[k+i]   = u;
    for (int i = k+1; i <= mp;   i++) UQ[i+r]   = UP[i];

    // 변하지 않는 제어점
    for (int i = 0; i <= k-p;    i++) Qw[i]     = Pw[i];
    for (int i = k-s; i <= np;   i++) Qw[i+r]   = Pw[i];
    for (int i = 0; i <= p-s;    i++) Rw[i]     = Pw[k-p+i];

    // r 회 삽입
    for (int j = 1; j <= r; j++)
    {
        int L = k - p + j;
        for (int i = 0; i <= p - j - s; i++)
        {
            double denom = UP[k+1+i] - UP[L+i];
            double alpha = (fabs(denom) < SPL_TRIM_EPS) ? 0.0
                         : (u - UP[L+i]) / denom;
            for (int d = 0; d < dim; d++)
                Rw[i][d] = alpha * Rw[i+1][d] + (1.0 - alpha) * Rw[i][d];
        }
        Qw[L] = Rw[0];
        Qw[k + r - j - s] = Rw[p - j - s];
    }
    // 남은 중간 제어점
    for (int i = k-p+r; i < k-s; i++)   // (표준: L 이후 채우기)
        Qw[i] = Rw[i - (k-p+r)];
}


// ---------------------------------------------------------------------------
// 메인: 스플라인을 파라미터 u 에서 두 개로 분할
//   entIn  : 원본 DXFENTSPLINE
//   u      : 분할 파라미터 (knot domain 안의 값)
//   entFront : [시작 ~ u] 구간 결과
//   entBack  : [u ~ 끝]  구간 결과
//   pWeight  : 원본 weight (NULL 가능)
// ---------------------------------------------------------------------------
bool SplitSplineAtParam(const DXFENTSPLINE* entIn, double u,
                        DXFENTSPLINE& entFront,
                        DXFENTSPLINE& entBack,
                        const double* pWeight)
{
    if (!entIn || entIn->nControlPt < 2) return false;

    int p = entIn->Degree;
    int n = entIn->nControlPt - 1;
    int m = entIn->nKnot - 1;

    if (m != n + p + 1) return false;

    std::vector<double> U(entIn->pKnotValue,
                          entIn->pKnotValue + entIn->nKnot);

    // 제어점 / weight
    std::vector<std::vector<double> > P(n+1, std::vector<double>(3, 0.0));
    std::vector<double> W(n+1, 1.0);
    for (int ci = 0; ci <= n; ci++)
    {
        P[ci][0] = entIn->pCtrPt[ci].x;
        P[ci][1] = entIn->pCtrPt[ci].y;
        P[ci][2] = entIn->pCtrPt[ci].z;
        if (pWeight) W[ci] = pWeight[ci];
    }
    bool bRational = (pWeight != NULL);

    // u domain 체크
    double u0 = U[p], u1 = U[n+1];
    if (u <= u0 + SPL_TRIM_EPS || u >= u1 - SPL_TRIM_EPS) return false;

    // 기존 중복도 s, 스팬 k
    int k = FindSpan(n, p, u, U);
    int s = 0;
    for (int i = 0; i < (int)U.size(); i++)
        if (fabs(U[i] - u) < SPL_TRIM_EPS) s++;
    int r = p - s;
    if (r <= 0) return false;

    // 동차좌표 Pw = (w*x, w*y, w*z, w)
    std::vector<std::vector<double> > Pw(n+1, std::vector<double>(4, 0.0));
    for (int i = 0; i <= n; i++)
    {
        double wgt = W[i];
        Pw[i][0] = P[i][0] * wgt;
        Pw[i][1] = P[i][1] * wgt;
        Pw[i][2] = P[i][2] * wgt;
        Pw[i][3] = wgt;
    }

    // 한 번에 r 회 삽입 (A5.1)
    int ncur;
    std::vector<double> Ucur;
    std::vector<std::vector<double> > Qw;
    CurveKnotIns(n, p, U, Pw, u, k, s, r, ncur, Ucur, Qw);

    // 동차 -> 3D + weight 환원
    std::vector<std::vector<double> > Pcur(ncur+1, std::vector<double>(3, 0.0));
    std::vector<double> Wcur(ncur+1, 1.0);
    for (int i = 0; i <= ncur; i++)
    {
        double wgt = Qw[i][3];
        if (fabs(wgt) < SPL_TRIM_EPS) wgt = 1.0;
        Pcur[i][0] = Qw[i][0] / wgt;
        Pcur[i][1] = Qw[i][1] / wgt;
        Pcur[i][2] = Qw[i][2] / wgt;
        Wcur[i]    = wgt;
    }

    // u 중복 구간 첫 인덱스
    int idxFirst = -1;
    for (int i = 0; i < (int)Ucur.size(); i++)
        if (fabs(Ucur[i] - u) < 1.0e-9) { idxFirst = i; break; }
    if (idxFirst < 0) return false;

    // 공유 경계 제어점 인덱스 (Front 끝 = Back 시작 = C(u))
    int spF = idxFirst - 1;
    int spB = idxFirst - 1;

    if (spF < 1 || spB > ncur - 1) return false;

    // ---- Front 스플라인 [0 ~ spF] ----
    {
        int nF = spF;
        int mF = nF + p + 1;

        DxfSplineClearEntity(entFront);
        entFront.Degree     = p;
        entFront.Flag       = (unsigned short)(entIn->Flag & 0x08);
        if (bRational) entFront.Flag |= (unsigned short)DXF_SPL_RATIONAL;
        entFront.nControlPt = nF + 1;
        entFront.nKnot      = mF + 1;
        entFront.TolKnot    = entIn->TolKnot;
        entFront.TolContolPt= entIn->TolContolPt;
        entFront.TolFitPt   = entIn->TolFitPt;

        entFront.pKnotValue = new double[entFront.nKnot];
        entFront.pCtrPt     = new REALPOINT[entFront.nControlPt];

        // knot: 앞쪽 원본 + 끝 p+1 개 clamp
        for (int fi = 0; fi <= mF; fi++)
            entFront.pKnotValue[fi] = Ucur[fi];
        for (int fi = mF - p; fi <= mF; fi++)
            entFront.pKnotValue[fi] = u;

        // 제어점
        for (int fi = 0; fi <= nF; fi++)
        {
            entFront.pCtrPt[fi].x = Pcur[fi][0];
            entFront.pCtrPt[fi].y = Pcur[fi][1];
            entFront.pCtrPt[fi].z = Pcur[fi][2];
        }

        // weight (유리일 때만)
        if (bRational)
        {
            entFront.nWeight = nF + 1;
            entFront.pWeight = new double[entFront.nWeight];
            for (int fi = 0; fi <= nF; fi++)
                entFront.pWeight[fi] = Wcur[fi];
        }
    }

    // ---- Back 스플라인 [spB ~ ncur] ----
    {
        int nB = ncur - spB;
        int mB = nB + p + 1;

        DxfSplineClearEntity(entBack);
        entBack.Degree      = p;
        entBack.Flag        = (unsigned short)(entIn->Flag & 0x08);
        if (bRational) entBack.Flag |= (unsigned short)DXF_SPL_RATIONAL;
        entBack.nControlPt  = nB + 1;
        entBack.nKnot       = mB + 1;
        entBack.TolKnot     = entIn->TolKnot;
        entBack.TolContolPt = entIn->TolContolPt;
        entBack.TolFitPt    = entIn->TolFitPt;

        entBack.pKnotValue  = new double[entBack.nKnot];
        entBack.pCtrPt      = new REALPOINT[entBack.nControlPt];

        // knot: Ucur[spB ..] 슬라이스 + 시작 p+1 개 clamp
        for (int bi = 0; bi <= mB; bi++)
            entBack.pKnotValue[bi] = Ucur[spB + bi];
        for (int bi = 0; bi <= p; bi++)
            entBack.pKnotValue[bi] = u;

        // 제어점
        for (int bi = 0; bi <= nB; bi++)
        {
            entBack.pCtrPt[bi].x = Pcur[spB + bi][0];
            entBack.pCtrPt[bi].y = Pcur[spB + bi][1];
            entBack.pCtrPt[bi].z = Pcur[spB + bi][2];
        }

        // weight (유리일 때만)
        if (bRational)
        {
            entBack.nWeight = nB + 1;
            entBack.pWeight = new double[entBack.nWeight];
            for (int bi = 0; bi <= nB; bi++)
                entBack.pWeight[bi] = Wcur[spB + bi];
        }
    }

    return true;
}

void SplineFreeEntity(DXFENTSPLINE& ent)
{
    if (ent.pCtrPt)     { delete[] ent.pCtrPt;     ent.pCtrPt = NULL; }
    if (ent.pFitPt)     { delete[] ent.pFitPt;     ent.pFitPt = NULL; }
    if (ent.pKnotValue) { delete[] ent.pKnotValue; ent.pKnotValue = NULL; }
    if (ent.pWeight)    { delete[] ent.pWeight;     ent.pWeight = NULL; }  // 있으면
    ent.nControlPt = ent.nFitPt = ent.nKnot = 0;
}

// ---------------------------------------------------------------------------
// 교점 좌표로 파라미터 u 를 역산
// m_CurvePoints 의 세그먼트 인덱스로 근사 파라미터 계산
// ---------------------------------------------------------------------------
double CSpline_NURBS::FindParamAtPoint(CDPoint ptOn)
{
    // ---- 현재 스플라인을 DXFSPLWORK 로 구성 ----
    DXFENTSPLINE ent;
    DxfSplineClearEntity(ent);
    ent.Degree     = m_noDeg;
    ent.Flag       = (unsigned short)(m_Flag & 0x08);
    ent.nControlPt = m_noCtrls;
    ent.nKnot      = m_noKnots;

    std::vector<REALPOINT> ctr(m_noCtrls);
    for (int i=0; i<m_noCtrls; i++)
    {
        ctr[i].x = m_ControlPoints.GetAt(i).x;
        ctr[i].y = m_ControlPoints.GetAt(i).y;
        ctr[i].z = m_ControlPoints.GetAt(i).z;
    }
    ent.pCtrPt = &ctr[0];

    std::vector<double> knots(m_noKnots);
    for (int i=0; i<m_noKnots; i++) knots[i] = m_KnotsVector.GetAt(i);
    ent.pKnotValue = &knots[0];

    const double* pW = m_Weight.empty() ? NULL : &m_Weight[0];

    DXFSPLWORK w;
    if (!DxfSplineBuildWork(&ent, w, pW))
        return m_KnotsVector.GetAt(m_noDeg);

    double ua, ub;
    DxfSplineDomain(w, ua, ub);

    // ---- 1. 조밀 샘플로 최근접 파라미터 초기값 탐색 ----
    const int NSAMP = 200;
    double bestU = ua, bestD = 1.0e300;
    for (int i=0; i<=NSAMP; i++)
    {
        double u = ua + (ub-ua) * ((double)i/NSAMP);
        REALPOINT c; DxfSplineEvalPoint(w, u, c);
        double dx = c.x-ptOn.x, dy = c.y-ptOn.y;
        double d  = dx*dx + dy*dy;
        if (d < bestD) { bestD=d; bestU=u; }
    }

    // ---- 2. Newton 반복으로 정밀화 ----
    //   f(u) = (C(u)-P)*C'(u) = 0
    double u = bestU;
    double span = ub - ua;
    double h    = span * 1.0e-6;   // 수치미분 스텝
    for (int it=0; it<30; it++)
    {
        REALPOINT c, cp, cm;
        DxfSplineEvalPoint(w, u, c);
        double up = (u+h > ub) ? ub : u+h;
        double um = (u-h < ua) ? ua : u-h;
        DxfSplineEvalPoint(w, up, cp);
        DxfSplineEvalPoint(w, um, cm);

        double dx  = (cp.x-cm.x)/(up-um);   // C'(u)
        double dy  = (cp.y-cm.y)/(up-um);
        double d2x = (cp.x-2.0*c.x+cm.x)/(h*h);  // C''(u) 근사
        double d2y = (cp.y-2.0*c.y+cm.y)/(h*h);

        double ex = c.x-ptOn.x, ey = c.y-ptOn.y;
        double f  = ex*dx + ey*dy;                 // f(u)
        double fp = dx*dx + dy*dy + ex*d2x + ey*d2y; // f'(u)
        if (fabs(fp) < SPL_TRIM_EPS) break;

        double un = u - f/fp;
        if (un < ua) un = ua;
        if (un > ub) un = ub;
        if (fabs(un-u) < span*1.0e-12) { u = un; break; }
        u = un;
    }
    return u;
}

// ptPick 과 조각 곡선(폴리라인) 사이 최소 거리
static double SplMinDistToCtrl(const DXFENTSPLINE& ent, CDPoint ptPick)
{
    std::vector<REALPOINT> pts;
    if (!DxfSplineToPolyline(&ent, 0.01, pts, ent.pWeight) || pts.size() < 2)
    {
        // 실패 시 제어점 기준 폴백
        double best = 1.0e300;
        for (int i=0; i<ent.nControlPt; i++)
        {
            double dx = ent.pCtrPt[i].x - ptPick.x;
            double dy = ent.pCtrPt[i].y - ptPick.y;
            double d  = dx*dx + dy*dy;
            if (d < best) best = d;
        }
        return best;
    }

    double best = 1.0e300;
    for (size_t i=0; i+1<pts.size(); i++)
    {
        double ax=pts[i].x,   ay=pts[i].y;
        double bx=pts[i+1].x, by=pts[i+1].y;
        double dx=bx-ax, dy=by-ay;
        double len2=dx*dx+dy*dy;
        double t=0.0;
        if (len2 > SPL_TRIM_EPS)
            t = ((ptPick.x-ax)*dx + (ptPick.y-ay)*dy) / len2;
        if (t<0.0) t=0.0; else if (t>1.0) t=1.0;
        double px=ax+t*dx-ptPick.x, py=ay+t*dy-ptPick.y;
        double d=px*px+py*py;
        if (d<best) best=d;
    }
    return best;
}
// ---------------------------------------------------------------------------
// CSpline_NURBS 를 교점(ptCut)에서 분할하고, ptPick 에 가까운 조각만 반환
//   ptPick : 사용자가 남기려고 찍은 점 (이 점에 가까운 조각을 남김)
//   ptCut  : 교점 좌표 (분할 위치)
//   ppTrim : 결과 스플라인 (new 로 생성, 호출자가 delete)
// ---------------------------------------------------------------------------
bool CSpline_NURBS::SplitAt(CDPoint ptPick, CDPoint ptCut,
                            CSpline_NURBS** ppTrim)
{
    if (!ppTrim) return false;
    *ppTrim = NULL;

    // 파라미터 역산
    double u = FindParamAtPoint(ptCut);

    // 현재 엔티티를 DXFENTSPLINE 으로 구성
    DXFENTSPLINE entIn;
    DxfSplineClearEntity(entIn);
    entIn.Degree     = m_noDeg;
    entIn.Flag       = (unsigned short)(m_Flag & 0x08);
    entIn.nControlPt = m_noCtrls;
    entIn.nKnot      = m_noKnots;

    std::vector<REALPOINT> ctrPts(m_noCtrls);
    for (int i=0; i<m_noCtrls; i++)
    {
        ctrPts[i].x = m_ControlPoints.GetAt(i).x;
        ctrPts[i].y = m_ControlPoints.GetAt(i).y;
        ctrPts[i].z = m_ControlPoints.GetAt(i).z;
    }
    entIn.pCtrPt = &ctrPts[0];

    std::vector<double> knots(m_noKnots);
    for (int i=0; i<m_noKnots; i++)
        knots[i] = m_KnotsVector.GetAt(i);
    entIn.pKnotValue = &knots[0];

    const double* pW = m_Weight.empty() ? NULL : &m_Weight[0];

    // 분할
    DXFENTSPLINE entFront, entBack;
    if (!SplitSplineAtParam(&entIn, u, entFront, entBack, pW))
        return false;
#ifdef _DEBUG
    REALPOINT c;
    {
        DXFSPLWORK wtmp;
        DxfSplineBuildWork(&entIn, wtmp, pW);
        DxfSplineEvalPoint(wtmp, u, c);
    }
    TRACE("u=%.6f  Cu=(%.4f,%.4f)\n", u, c.x, c.y);
    TRACE("Back  P0=(%.4f,%.4f)  knot0..: ", entBack.pCtrPt[0].x, entBack.pCtrPt[0].y);
    for (int i=0; i<=m_noDeg+1 && i<entBack.nKnot; i++)
        TRACE("%.6f ", entBack.pKnotValue[i]);
    TRACE("\n");
    TRACE("Front Pend=(%.4f,%.4f)\n",
          entFront.pCtrPt[entFront.nControlPt-1].x,
          entFront.pCtrPt[entFront.nControlPt-1].y);
#endif


    // ---- ptPick 에 가까운 조각 선택 ----
    // 각 조각의 제어점들 중 ptPick 에 가장 가까운 거리로 판정
    double dF = SplMinDistToCtrl(entFront, ptPick);
    double dB = SplMinDistToCtrl(entBack,  ptPick);

    DXFENTSPLINE& entKeep = (dF <= dB) ? entFront : entBack;

    *ppTrim = new CSpline_NURBS();
    (*ppTrim)->SetContorlPoint(&entKeep);

    SplineFreeEntity(entFront);
    SplineFreeEntity(entBack);

    return true;
}

// ---------------------------------------------------------------------------
// 스플라인을 직선까지 연장한 새 스플라인을 생성해 반환 (원본 this 는 불변)
//   ptPick    : 연장할 끝 판정용
//   ptLine0/1 : 직선 위 두 점 (무한 연장선)
//   반환값    : 연장된 새 CSpline_NURBS (호출자가 delete), 실패 시 NULL
// ---------------------------------------------------------------------------
CSpline_NURBS* CSpline_NURBS::ExtendToLine(CDPoint ptPick,
                                           CDPoint ptLine0, CDPoint ptLine1)
{
    if (m_noCtrls < 2) return NULL;

    // ---- 1. 현재 스플라인을 DXFSPLWORK 로 구성 ----
    DXFENTSPLINE ent;
    DxfSplineClearEntity(ent);
    ent.Degree     = m_noDeg;
    ent.Flag       = (unsigned short)(m_Flag & 0x08);
    ent.nControlPt = m_noCtrls;
    ent.nKnot      = m_noKnots;

    std::vector<REALPOINT> ctr(m_noCtrls);
    for (int i = 0; i < m_noCtrls; i++)
    {
        ctr[i].x = m_ControlPoints.GetAt(i).x;
        ctr[i].y = m_ControlPoints.GetAt(i).y;
        ctr[i].z = m_ControlPoints.GetAt(i).z;
    }
    ent.pCtrPt = &ctr[0];

    std::vector<double> knots(m_noKnots);
    for (int i = 0; i < m_noKnots; i++) knots[i] = m_KnotsVector.GetAt(i);
    ent.pKnotValue = &knots[0];

    const double* pW = m_Weight.empty() ? NULL : &m_Weight[0];

    DXFSPLWORK w;
    if (!DxfSplineBuildWork(&ent, w, pW)) return NULL;

    double ua, ub;
    DxfSplineDomain(w, ua, ub);

    // ---- 2. 양 끝점 좌표 ----
    REALPOINT ps, pe;
    DxfSplineEvalPoint(w, ua, ps);
    DxfSplineEvalPoint(w, ub, pe);

    double dS = (ptPick.x-ps.x)*(ptPick.x-ps.x) + (ptPick.y-ps.y)*(ptPick.y-ps.y);
    double dE = (ptPick.x-pe.x)*(ptPick.x-pe.x) + (ptPick.y-pe.y)*(ptPick.y-pe.y);
    bool bStart = (dS < dE);

    // ---- 3. 연장할 끝의 접선 방향 (바깥) ----
    double h = (ub - ua) * 1.0e-5;
    REALPOINT pA, pB;
    if (bStart) { DxfSplineEvalPoint(w, ua, pA);   DxfSplineEvalPoint(w, ua+h, pB); }
    else        { DxfSplineEvalPoint(w, ub-h, pA); DxfSplineEvalPoint(w, ub, pB);   }

    double tx, ty;
    if (bStart) { tx = pA.x - pB.x; ty = pA.y - pB.y; }
    else        { tx = pB.x - pA.x; ty = pB.y - pA.y; }
    double tl = sqrt(tx*tx + ty*ty);
    if (tl < 1.0e-12) return NULL;
    tx /= tl; ty /= tl;

    REALPOINT pEnd = bStart ? ps : pe;

    // ---- 4. 접선 반직선 교차 직선(무한) 교점 ----
    double Lx = ptLine1.x - ptLine0.x;
    double Ly = ptLine1.y - ptLine0.y;

    double det = tx*(-Ly) - (-Lx)*ty;
    if (fabs(det) < 1.0e-12) return NULL;   // 평행

    double rhsx = ptLine0.x - pEnd.x;
    double rhsy = ptLine0.y - pEnd.y;
    double s = (rhsx*(-Ly) - (-Lx)*rhsy) / det;

    if (s <= 1.0e-9) return NULL;   // 연장 반대 방향

    REALPOINT ix;
    ix.x = pEnd.x + s*tx;
    ix.y = pEnd.y + s*ty;
    ix.z = pEnd.z;

    // ---- 5. 제어점 1개 + knot 1개 추가 (도메인 clamp 유지) ----
    int p = m_noDeg;

    std::vector<REALPOINT> newCtr;
    std::vector<double>    newKnot;
    std::vector<double>    newW;

    double kd0 = knots[p];
    double kd1 = knots[m_noKnots - p - 1];
    double dspan = kd1 - kd0;
    if (dspan < 1.0e-12) dspan = 1.0;
    double add = dspan / (double)(m_noCtrls - p);

    bool bRational = !m_Weight.empty();

    if (bStart)
    {
        newCtr.push_back(ix);
        for (int i = 0; i < m_noCtrls; i++) newCtr.push_back(ctr[i]);

        double kIns = kd0 + add * 0.5;
        for (int i = 0; i <= p; i++)          newKnot.push_back(knots[i]);
        newKnot.push_back(kIns);
        for (int i = p+1; i < m_noKnots; i++) newKnot.push_back(knots[i]);

        if (bRational)
        {
            newW.push_back(1.0);
            for (size_t i = 0; i < m_Weight.size(); i++) newW.push_back(m_Weight[i]);
        }
    }
    else
    {
        for (int i = 0; i < m_noCtrls; i++) newCtr.push_back(ctr[i]);
        newCtr.push_back(ix);

        double kIns = kd1 - add * 0.5;
        int lastClampStart = m_noKnots - p - 1;
        for (int i = 0; i < lastClampStart; i++) newKnot.push_back(knots[i]);
        newKnot.push_back(kIns);
        for (int i = lastClampStart; i < m_noKnots; i++) newKnot.push_back(knots[i]);

        if (bRational)
        {
            for (size_t i = 0; i < m_Weight.size(); i++) newW.push_back(m_Weight[i]);
            newW.push_back(1.0);
        }
    }

    // ---- 6. 새 엔티티 구성 후 새 CSpline_NURBS 생성해 반환 ----
    DXFENTSPLINE entNew;
    DxfSplineClearEntity(entNew);
    entNew.Degree     = p;
    entNew.Flag       = (unsigned short)(m_Flag & 0x08);
    if (bRational) entNew.Flag |= (unsigned short)DXF_SPL_RATIONAL;
    entNew.nControlPt = (int)newCtr.size();
    entNew.nKnot      = (int)newKnot.size();
    entNew.TolKnot    = 1.0e-7;
    entNew.TolContolPt= 1.0e-7;
    entNew.TolFitPt   = 1.0e-10;
    entNew.pCtrPt     = &newCtr[0];
    entNew.pKnotValue = &newKnot[0];
    if (bRational) { entNew.pWeight = &newW[0]; entNew.nWeight = (int)newW.size(); }

    CSpline_NURBS* pNew = new CSpline_NURBS();
    pNew->SetContorlPoint(&entNew);
    pNew->SetEntityHeader(GetEntityHeader());   // 레이어/색상 등 승계

    return pNew;
}