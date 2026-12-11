#include "stdafx.h"
#include "DxfSpline.h"
#include <math.h>

#define DXF_SPL_EPS         1.0e-12
#define DXF_SPL_KNOTEPS     1.0e-9
#define DXF_SPL_MAXDEPTH    16
#define DXF_SPL_MINDEPTH    2

// ===========================================================================
// small helpers
// ===========================================================================
static double DxfSplDist(const REALPOINT& a, const REALPOINT& b)
{
    double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

// distance from p to segment (a,b)
static double DxfSplSag(const REALPOINT& a, const REALPOINT& b, const REALPOINT& p)
{
    double vx = b.x - a.x, vy = b.y - a.y, vz = b.z - a.z;
    double wx = p.x - a.x, wy = p.y - a.y, wz = p.z - a.z;
    double vv = vx * vx + vy * vy + vz * vz;
    double t, dx, dy, dz;

    if (vv < DXF_SPL_EPS)
        return sqrt(wx * wx + wy * wy + wz * wz);

    t = (wx * vx + wy * vy + wz * vz) / vv;
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;

    dx = wx - t * vx;
    dy = wy - t * vy;
    dz = wz - t * vz;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

void DxfSplineClearEntity(DXFENTSPLINE& ent)
{
    ent.pCtrPt       = NULL;
    ent.pFitPt       = NULL;
    ent.pKnotValue   = NULL;
		ent.pWeight      = NULL;
    ent.Flag         = 0;
    ent.Degree       = 0;
    ent.nKnot        = 0;
    ent.nControlPt   = 0;
    ent.nFitPt       = 0;
		ent.nWeight      = 0;
    ent.TolKnot      = 1.0e-7;
    ent.TolContolPt  = 1.0e-7;
    ent.TolFitPt     = 1.0e-10;
    ent.StartTanget.x = ent.StartTanget.y = ent.StartTanget.z = 0.0;
    ent.EndTanget.x   = ent.EndTanget.y   = ent.EndTanget.z   = 0.0;
}

// ===========================================================================
// B-spline basis (The NURBS Book, A2.1 / A2.2)
// ===========================================================================
static int DxfSplFindSpan(int n, int p, double u, const double* U)
{
    int low, high, mid;

    if (u >= U[n + 1]) return n;
    if (u <= U[p])     return p;

    low = p; high = n + 1; mid = (low + high) / 2;
    while (u < U[mid] || u >= U[mid + 1])
    {
        if (u < U[mid]) high = mid;
        else            low  = mid;
        mid = (low + high) / 2;
    }
    return mid;
}

static void DxfSplBasisFuns(int i, double u, int p, const double* U, double* N)
{
    double left[DXF_SPL_MAXDEG + 1];
    double right[DXF_SPL_MAXDEG + 1];
    double saved, temp, denom;
    int j, r;

    N[0] = 1.0;
    for (j = 1; j <= p; j++)
    {
        left[j]  = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        saved = 0.0;
        for (r = 0; r < j; r++)
        {
            denom = right[r + 1] + left[j - r];
            // guard against repeated (multiple) knots -> 0/0
            temp = (fabs(denom) < DXF_SPL_EPS) ? 0.0 : (N[r] / denom);
            N[r]  = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        N[j] = saved;
    }
}

// ===========================================================================
// evaluation (rational aware)
// ===========================================================================
void DxfSplineEvalPoint(const DXFSPLWORK& w, double u, REALPOINT& pt)
{
    int n = (int)w.P.size() - 1;
    int p = w.p;
    double N[DXF_SPL_MAXDEG + 1];
    int span, j, idx;
    double wsum = 0.0, x = 0.0, y = 0.0, z = 0.0, ww, c;

    pt.x = pt.y = pt.z = 0.0;
    if (n < p) return;

    if (u < w.U[p])     u = w.U[p];
    if (u > w.U[n + 1]) u = w.U[n + 1];

    span = DxfSplFindSpan(n, p, u, &w.U[0]);
    DxfSplBasisFuns(span, u, p, &w.U[0], N);

    for (j = 0; j <= p; j++)
    {
        idx = span - p + j;
        if (idx < 0 || idx > n) continue;
        ww = w.rational ? w.W[idx] : 1.0;
        c  = N[j] * ww;
        x += c * w.P[idx].x;
        y += c * w.P[idx].y;
        z += c * w.P[idx].z;
        wsum += c;
    }

    if (fabs(wsum) < DXF_SPL_EPS) wsum = 1.0;
    pt.x = x / wsum;
    pt.y = y / wsum;
    pt.z = z / wsum;
}

void DxfSplineDomain(const DXFSPLWORK& w, double& u0, double& u1)
{
    int n = (int)w.P.size() - 1;
    u0 = w.U[w.p];
    u1 = w.U[n + 1];
}

// ===========================================================================
// fit point interpolation (used when the entity has no usable control points)
// The NURBS Book A9.1 : centripetal parameterization + averaged knots
// ===========================================================================
static bool DxfSplSolve(std::vector<double>& A, int n, std::vector<double>& B)
{
    int i, j, k, piv;
    double amax, t;

    for (k = 0; k < n; k++)
    {
        piv = k; amax = fabs(A[k * n + k]);
        for (i = k + 1; i < n; i++)
        {
            if (fabs(A[i * n + k]) > amax) { amax = fabs(A[i * n + k]); piv = i; }
        }
        if (amax < 1.0e-14) return false;

        if (piv != k)
        {
            for (j = 0; j < n; j++)
            {
                t = A[k * n + j]; A[k * n + j] = A[piv * n + j]; A[piv * n + j] = t;
            }
            for (j = 0; j < 3; j++)
            {
                t = B[k * 3 + j]; B[k * 3 + j] = B[piv * 3 + j]; B[piv * 3 + j] = t;
            }
        }

        for (i = k + 1; i < n; i++)
        {
            t = A[i * n + k] / A[k * n + k];
            if (t == 0.0) continue;
            for (j = k; j < n; j++) A[i * n + j] -= t * A[k * n + j];
            for (j = 0; j < 3; j++) B[i * 3 + j] -= t * B[k * 3 + j];
        }
    }

    for (i = n - 1; i >= 0; i--)
    {
        for (j = 0; j < 3; j++)
        {
            t = B[i * 3 + j];
            for (k = i + 1; k < n; k++) t -= A[i * n + k] * B[k * 3 + j];
            B[i * 3 + j] = t / A[i * n + i];
        }
    }
    return true;
}

static bool DxfSplInterpolateFit(const REALPOINT* pFit, int nFit, int deg,
                                 bool bClosed, DXFSPLWORK& w)
{
    std::vector<REALPOINT> Q;
    std::vector<double> uk, U, A, B;
    double N[DXF_SPL_MAXDEG + 1];
    double d, s;
    int i, j, k, n, m, span;

    if (pFit == NULL || nFit < 2) return false;

    // drop consecutive duplicates (they make the linear system singular)
    Q.push_back(pFit[0]);
    for (i = 1; i < nFit; i++)
    {
        if (DxfSplDist(pFit[i], Q[Q.size() - 1]) > 1.0e-10) Q.push_back(pFit[i]);
    }
    if (bClosed && DxfSplDist(Q[0], Q[Q.size() - 1]) > 1.0e-10) Q.push_back(Q[0]);
    if (Q.size() < 2) return false;

    n = (int)Q.size() - 1;             // highest index
    if (deg < 1) deg = 3;
    if (deg > n) deg = n;              // degree must be <= n
    if (deg > DXF_SPL_MAXDEG) deg = DXF_SPL_MAXDEG;

    // centripetal parameters
    uk.resize(n + 1);
    d = 0.0;
    for (i = 1; i <= n; i++) d += sqrt(DxfSplDist(Q[i], Q[i - 1]));
    if (d < DXF_SPL_EPS) return false;
    uk[0] = 0.0; uk[n] = 1.0;
    s = 0.0;
    for (i = 1; i < n; i++)
    {
        s += sqrt(DxfSplDist(Q[i], Q[i - 1]));
        uk[i] = s / d;
    }

    // averaged knot vector
    m = n + deg + 1;
    U.assign(m + 1, 0.0);
    for (i = n + 1; i <= m; i++) U[i] = 1.0;
    for (j = 1; j <= n - deg; j++)
    {
        s = 0.0;
        for (i = j; i <= j + deg - 1; i++) s += uk[i];
        U[j + deg] = s / (double)deg;
    }

    // build and solve  A * P = Q
    A.assign((n + 1) * (n + 1), 0.0);
    B.assign((n + 1) * 3, 0.0);
    for (k = 0; k <= n; k++)
    {
        span = DxfSplFindSpan(n, deg, uk[k], &U[0]);
        DxfSplBasisFuns(span, uk[k], deg, &U[0], N);
        for (j = 0; j <= deg; j++) A[k * (n + 1) + (span - deg + j)] = N[j];
        B[k * 3 + 0] = Q[k].x;
        B[k * 3 + 1] = Q[k].y;
        B[k * 3 + 2] = Q[k].z;
    }
    if (!DxfSplSolve(A, n + 1, B)) return false;

    w.P.clear(); w.W.clear();
    for (k = 0; k <= n; k++)
    {
        REALPOINT pt;
        pt.x = B[k * 3 + 0];
        pt.y = B[k * 3 + 1];
        pt.z = B[k * 3 + 2];
        w.P.push_back(pt);
        w.W.push_back(1.0);
    }
    w.U = U;
    w.p = deg;
    w.rational = false;
    w.closed = bClosed;
    return true;
}

// ===========================================================================
// build evaluation data, applying every bit of group code 70
// ===========================================================================
bool DxfSplineBuildWork(const DXFENTSPLINE* pS, DXFSPLWORK& w,
                        const double* pWeight)
{
    int i, nCtl, nKn, deg, want, nc, mm;
    bool bClosed, bPeriodic, bRational, bClamped;
    double T, ww;

    w.P.clear(); w.W.clear(); w.U.clear();
    w.p = 3; w.rational = false; w.closed = false;
    if (pS == NULL) return false;

    deg       = pS->Degree;
    nCtl      = pS->nControlPt;
    nKn       = pS->nKnot;
    bClosed   = (pS->Flag & DXF_SPL_CLOSED)   != 0;
    bPeriodic = (pS->Flag & DXF_SPL_PERIODIC) != 0;
    bRational = (pS->Flag & DXF_SPL_RATIONAL) != 0;

    // ---- no usable control points: fall back to fit point interpolation ----
    if (nCtl < 2 || pS->pCtrPt == NULL)
    {
        if (deg < 1) deg = 3;
        return DxfSplInterpolateFit(pS->pFitPt, pS->nFitPt, deg, bClosed, w);
    }

    if (deg < 1) deg = (nCtl >= 4) ? 3 : (nCtl - 1);
    if (deg > DXF_SPL_MAXDEG) deg = DXF_SPL_MAXDEG;
    if (deg >= nCtl)          deg = nCtl - 1;
    if (deg < 1) return false;

    w.p = deg;
    w.closed = bClosed;

    // ---- control points + weights (bit 4 : rational) ----
    for (i = 0; i < nCtl; i++) w.P.push_back(pS->pCtrPt[i]);
    w.W.assign(nCtl, 1.0);
    if (bRational && pWeight != NULL)
    {
        for (i = 0; i < nCtl; i++)
        {
            ww = pWeight[i];
            w.W[i] = (ww > DXF_SPL_EPS) ? ww : 1.0;
        }
        w.rational = true;
    }

    // ---- knot vector (bit 1 / bit 2 : closed & periodic) ----
    want = nCtl + deg + 1;

    if (pS->pKnotValue != NULL && nKn == nCtl + 2 * deg + 1)
    {
        // already-periodic knot vector: wrap 'deg' control points
        for (i = 0; i < deg; i++)
        {
            w.P.push_back(w.P[i]);
            w.W.push_back(w.W[i]);
        }
        w.U.assign(pS->pKnotValue, pS->pKnotValue + nKn);
    }
    else if (pS->pKnotValue != NULL && nKn == want)
    {
        bClamped =
            (fabs(pS->pKnotValue[0]       - pS->pKnotValue[deg])           < DXF_SPL_KNOTEPS) &&
            (fabs(pS->pKnotValue[nKn - 1] - pS->pKnotValue[nKn - 1 - deg]) < DXF_SPL_KNOTEPS);

        w.U.assign(pS->pKnotValue, pS->pKnotValue + nKn);

        if (bPeriodic && !bClamped)
        {
            // unclamped periodic form: extend both control points and knots
            // by one period so the whole loop lies inside the valid domain
            T = pS->pKnotValue[nCtl] - pS->pKnotValue[deg];
            for (i = 0; i < deg; i++)
            {
                w.P.push_back(w.P[i]);
                w.W.push_back(w.W[i]);
                w.U.push_back(pS->pKnotValue[deg + 1 + i] + T);
            }
        }
    }
    else
    {
        // knot data missing or inconsistent -> rebuild
        if (bPeriodic || bClosed)
        {
            for (i = 0; i < deg; i++)
            {
                w.P.push_back(w.P[i]);
                w.W.push_back(w.W[i]);
            }
            mm = (int)w.P.size() + deg + 1;
            w.U.resize(mm);
            for (i = 0; i < mm; i++) w.U[i] = (double)i;    // uniform, unclamped
        }
        else
        {
            nc = (int)w.P.size();
            mm = nc + deg + 1;
            w.U.assign(mm, 1.0);
            for (i = 0; i <= deg; i++) w.U[i] = 0.0;
            for (i = 1; i < nc - deg; i++)
                w.U[deg + i] = (double)i / (double)(nc - deg);
        }
    }

    // ---- final sanity checks ----
    if ((int)w.U.size() != (int)w.P.size() + deg + 1) return false;
    for (i = 1; i < (int)w.U.size(); i++)
    {
        if (w.U[i] < w.U[i - 1]) w.U[i] = w.U[i - 1];   // force non-decreasing
    }
    if (w.U[w.U.size() - 1] - w.U[0] < DXF_SPL_EPS) return false;

    return true;
}

// ===========================================================================
// adaptive tessellation by chord height
// ===========================================================================
static void DxfSplSubDiv(const DXFSPLWORK& w,
                         double u0, const REALPOINT& p0,
                         double u1, const REALPOINT& p1,
                         double dTol, int depth,
                         std::vector<REALPOINT>& out)
{
    REALPOINT pm;
    double um = 0.5 * (u0 + u1);

    DxfSplineEvalPoint(w, um, pm);

    if (depth >= DXF_SPL_MAXDEPTH ||
        (depth >= DXF_SPL_MINDEPTH && DxfSplSag(p0, p1, pm) <= dTol))
    {
        out.push_back(p1);
        return;
    }

    DxfSplSubDiv(w, u0, p0, um, pm, dTol, depth + 1, out);
    DxfSplSubDiv(w, um, pm, u1, p1, dTol, depth + 1, out);
}

void DxfSplineTessellate(const DXFSPLWORK& w, double dTol,
                         std::vector<REALPOINT>& ptsOut)
{
    double ua, ub, us, ue;
    REALPOINT ps, pe;
    int i, n = (int)w.P.size() - 1;

    ptsOut.clear();
    if (n < w.p) return;
    if (dTol <= 0.0) dTol = 1.0e-3;

    DxfSplineDomain(w, ua, ub);

    DxfSplineEvalPoint(w, ua, ps);
    ptsOut.push_back(ps);

    // walk span by span so that C1 breaks at interior knots are never skipped
    for (i = w.p; i <= n; i++)
    {
        us = w.U[i];
        ue = w.U[i + 1];
        if (ue - us < DXF_SPL_EPS) continue;      // zero length span
        if (ue < ua || us > ub) continue;
        if (us < ua) us = ua;
        if (ue > ub) ue = ub;

        DxfSplineEvalPoint(w, us, ps);
        DxfSplineEvalPoint(w, ue, pe);
        DxfSplSubDiv(w, us, ps, ue, pe, dTol, 0, ptsOut);
    }

    // bit 1 (closed): guarantee an exactly closed loop
    if (w.closed && ptsOut.size() > 2)
    {
        if (DxfSplDist(ptsOut[0], ptsOut[ptsOut.size() - 1]) > 1.0e-9)
            ptsOut.push_back(ptsOut[0]);
        else
            ptsOut[ptsOut.size() - 1] = ptsOut[0];
    }
}

// ===========================================================================
// main entry point
// ===========================================================================
bool DxfSplineToPolyline(const DXFENTSPLINE* pS, double dTol,
                         std::vector<REALPOINT>& ptsOut,
                         const double* pWeight)
{
    DXFSPLWORK w;
    int i;

    ptsOut.clear();
    if (pS == NULL) return false;

    // ---- bit 16 (linear): the control polygon IS the curve ----
    if (pS->Flag & DXF_SPL_LINEAR)
    {
        if (pS->pCtrPt != NULL && pS->nControlPt >= 2)
        {
            for (i = 0; i < pS->nControlPt; i++) ptsOut.push_back(pS->pCtrPt[i]);
        }
        else if (pS->pFitPt != NULL && pS->nFitPt >= 2)
        {
            for (i = 0; i < pS->nFitPt; i++) ptsOut.push_back(pS->pFitPt[i]);
        }
        else return false;

        if ((pS->Flag & DXF_SPL_CLOSED) &&
            DxfSplDist(ptsOut[0], ptsOut[ptsOut.size() - 1]) > 1.0e-9)
            ptsOut.push_back(ptsOut[0]);
        return true;
    }

    if (!DxfSplineBuildWork(pS, w, pWeight)) return false;

    DxfSplineTessellate(w, dTol, ptsOut);

    // ---- bit 8 (planar): flatten residual numeric noise on Z ----
    if (pS->Flag & DXF_SPL_PLANAR)
    {
        bool bFlat = true;
        double z0 = ptsOut.empty() ? 0.0 : ptsOut[0].z;
        for (i = 1; i < (int)ptsOut.size(); i++)
        {
            if (fabs(ptsOut[i].z - z0) > 1.0e-7) { bFlat = false; break; }
        }
        if (bFlat)
        {
            for (i = 0; i < (int)ptsOut.size(); i++) ptsOut[i].z = z0;
        }
    }

    return ptsOut.size() >= 2;
}