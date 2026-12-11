#include "StdAfx.h"
#include "resource.h"
#include "LangApply.h"

#include "createdraw.h"

#include "..\mydraw\line.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\circle.h"
#include "CreateLoopArc.h"

#include "..\Interface\VC\globalarr.h"

#define LOOP_EPS 1.e-9

CCreateLoopArc::CCreateLoopArc(void)
{
}

CCreateLoopArc::CCreateLoopArc(CWnd* pMainWnd, CDrawLinkArray* pArr)
{
    CString str = _T("**LoopArc-Start");
    SendMessageCommand(MSG_COMMAND_STR, 0, (PVOID)&str);
    m_pMainWnd   = pMainWnd;
    m_pDArray    = pArr;
    m_pView      = m_pDArray->GetViewProperty();
    m_pUndo      = NULL;
    m_offlng     = g_GetDefaultValue(FIL_RAD);
    SetCreateMessage(0, IDS_MESSAGE_4);
    SetCreateMessage(1, IDS_MESSAGE_9);
    SetCreateMessage(2, IDS_MESSAGE_10);
    FindThreadStart(MY_LINE | MY_ARC);
		ThreadSuspend();
    g_SetSnapMode(FALSE);
    SendMessageCommand(MSG_COMMAND_DEFAULT, GetCreateMessage(m_iLBtnCount), (PVOID)&m_offlng);
}

CCreateLoopArc::~CCreateLoopArc(void)
{
    CString str = _T("**LoopArc-End");
    SendMessageCommand(MSG_COMMAND_STR, 0, (PVOID)&str);
}

//======================================================================
//  Geometric helpers
//======================================================================
CDPoint CCreateLoopArc::MakePt(double x, double y, double z)
{
    return CDPoint(x, y, z);
}

double CCreateLoopArc::Dist(CDPoint a, CDPoint b)
{
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

double CCreateLoopArc::NormAng(double a)
{
    while (a <  0.0)       a += 2.0 * PI;
    while (a >= 2.0 * PI)  a -= 2.0 * PI;
    return a;
}

double CCreateLoopArc::AngleAt(CDPoint ptCen, CDPoint pt)
{
    return NormAng(atan2(pt.y - ptCen.y, pt.x - ptCen.x));
}

BOOL CCreateLoopArc::UnitVec(CDPoint a, CDPoint b, double& ux, double& uy)
{
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double d  = sqrt(dx * dx + dy * dy);
    if (d < LOOP_EPS) { ux = 0.0; uy = 0.0; return FALSE; }
    ux = dx / d;
    uy = dy / d;
    return TRUE;
}

CDPoint CCreateLoopArc::FootOnLine(CDPoint a, CDPoint b, CDPoint p)
{
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double dd = dx * dx + dy * dy;
    if (dd < LOOP_EPS) return a;
    double t = ((p.x - a.x) * dx + (p.y - a.y) * dy) / dd;
    return MakePt(a.x + dx * t, a.y + dy * t, a.z);
}

BOOL CCreateLoopArc::IntLineLine(CDPoint p1, CDPoint p2, CDPoint p3, CDPoint p4, CDPoint& ptInt)
{
    double den = (p2.x - p1.x) * (p4.y - p3.y) - (p2.y - p1.y) * (p4.x - p3.x);
    if (fabs(den) < LOOP_EPS) return FALSE;
    double t = ((p3.x - p1.x) * (p4.y - p3.y) - (p3.y - p1.y) * (p4.x - p3.x)) / den;
    ptInt = MakePt(p1.x + (p2.x - p1.x) * t, p1.y + (p2.y - p1.y) * t, p1.z);
    return TRUE;
}

int CCreateLoopArc::IntLineCircle(CDPoint a, CDPoint b, CDPoint ptC, double r, CDPoint* pInt2)
{
    double ux, uy;
    if (!UnitVec(a, b, ux, uy)) return 0;

    double t = (ptC.x - a.x) * ux + (ptC.y - a.y) * uy;
    CDPoint f = MakePt(a.x + ux * t, a.y + uy * t, a.z);

    double d = Dist(ptC, f);
    if (d > r + ZERO) return 0;

    double h2 = r * r - d * d;
    if (h2 < 0.0) h2 = 0.0;
    double h = sqrt(h2);

    if (h < ZERO)
    {
        pInt2[0] = f;
        return 1;
    }
    pInt2[0] = MakePt(f.x + ux * h, f.y + uy * h, a.z);
    pInt2[1] = MakePt(f.x - ux * h, f.y - uy * h, a.z);
    return 2;
}

int CCreateLoopArc::IntCircleCircle(CDPoint c1, double r1, CDPoint c2, double r2, CDPoint* pInt2)
{
    double d = Dist(c1, c2);
    if (d < LOOP_EPS) return 0;
    if (d > r1 + r2 + ZERO) return 0;
    if (d < fabs(r1 - r2) - ZERO) return 0;

    double a  = (d * d + r1 * r1 - r2 * r2) / (2.0 * d);
    double h2 = r1 * r1 - a * a;
    if (h2 < 0.0) h2 = 0.0;
    double h = sqrt(h2);

    double ux = (c2.x - c1.x) / d;
    double uy = (c2.y - c1.y) / d;
    CDPoint m = MakePt(c1.x + ux * a, c1.y + uy * a, c1.z);

    if (h < ZERO)
    {
        pInt2[0] = m;
        return 1;
    }
    pInt2[0] = MakePt(m.x - uy * h, m.y + ux * h, c1.z);
    pInt2[1] = MakePt(m.x + uy * h, m.y - ux * h, c1.z);
    return 2;
}

BOOL CCreateLoopArc::GetElem(CDraw* pDraw, CDPoint ptPick, LELEM& ele)
{
    if (pDraw == NULL) return FALSE;

    UINT bits = pDraw->GetShapeTypeBits();

    ele.ptPick = ptPick;
    ele.rad    = 0.;
    ele.dir    = DIR_CCW;

    if (bits & MY_LINE)
    {
        CLine* pLine = (CLine*)pDraw;
        ele.type = MY_LINE;
        ele.ptS  = pLine->GetStartPoint();
        ele.ptE  = pLine->GetEndPoint();
        return (Dist(ele.ptS, ele.ptE) > LOOP_EPS) ? TRUE : FALSE;
    }

    if (bits & MY_ARC)
    {
        CArc* pArc = (CArc*)pDraw;
        ele.type = MY_ARC;
        ele.ptC  = pArc->GetOriginPoint();
        ele.rad  = pArc->GetRadius();
        ele.ptS  = pArc->GetStartPoint();
        ele.ptE  = pArc->GetEndPoint();
        ele.dir  = pArc->GetDir();
        return (ele.rad > LOOP_EPS) ? TRUE : FALSE;
    }

    if (bits & MY_CIRCLE)
    {
        CCircle* pCir = (CCircle*)pDraw;
        ele.type = MY_CIRCLE;
        ele.ptC  = pCir->GetOriginPoint();
        ele.rad  = pCir->GetRadius();
        ele.ptS  = ele.ptC;
        ele.ptE  = ele.ptC;
        return (ele.rad > LOOP_EPS) ? TRUE : FALSE;
    }

    return FALSE;
}

int CCreateLoopArc::SideOf(const LELEM& ele, CDPoint pt)
{
    if (ele.type == MY_LINE)
    {
        double dx = ele.ptE.x - ele.ptS.x;
        double dy = ele.ptE.y - ele.ptS.y;
        double dl = sqrt(dx * dx + dy * dy);
        if (dl < LOOP_EPS) return 0;

        double cr = (dx * (pt.y - ele.ptS.y) - dy * (pt.x - ele.ptS.x)) / dl;

        if (cr >  ZERO_3) return  1;
        if (cr < -ZERO_3) return -1;
        return 0;
    }

    double d = Dist(ele.ptC, pt) - ele.rad;

    if (d >  ZERO_3) return  1;
    if (d < -ZERO_3) return -1;
    return 0;
}

int CCreateLoopArc::BuildOffset(const LELEM& ele, double rad, LOFS* pOfs2)
{
    int n = 0;

    if (ele.type == MY_LINE)
    {
        double ux, uy;
        if (!UnitVec(ele.ptS, ele.ptE, ux, uy)) return 0;

        double nx = -uy;
        double ny =  ux;

        int i;
        for (i = 0; i < 2; i++)
        {
            double s = (i == 0) ? rad : -rad;
            pOfs2[n].type = 0;
            pOfs2[n].a = MakePt(ele.ptS.x + nx * s, ele.ptS.y + ny * s, ele.ptS.z);
            pOfs2[n].b = MakePt(ele.ptE.x + nx * s, ele.ptE.y + ny * s, ele.ptE.z);
            n++;
        }
        return n;
    }

    if (ele.rad < LOOP_EPS) return 0;

    pOfs2[n].type = 1;
    pOfs2[n].c    = ele.ptC;
    pOfs2[n].r    = ele.rad + rad;
    n++;

    double rin = fabs(ele.rad - rad);
    if (rin > LOOP_EPS)
    {
        pOfs2[n].type = 1;
        pOfs2[n].c    = ele.ptC;
        pOfs2[n].r    = rin;
        n++;
    }
    return n;
}

int CCreateLoopArc::IntersectElem(const LELEM& e1, const LELEM& e2, CDPoint* pOut2)
{
    if (e1.type == MY_LINE && e2.type == MY_LINE)
    {
        if (IntLineLine(e1.ptS, e1.ptE, e2.ptS, e2.ptE, pOut2[0])) return 1;
        return 0;
    }

    if (e1.type == MY_LINE)
        return IntLineCircle(e1.ptS, e1.ptE, e2.ptC, e2.rad, pOut2);

    if (e2.type == MY_LINE)
        return IntLineCircle(e2.ptS, e2.ptE, e1.ptC, e1.rad, pOut2);

    return IntCircleCircle(e1.ptC, e1.rad, e2.ptC, e2.rad, pOut2);
}

int CCreateLoopArc::ArcDirection(CDPoint ptCen, CDPoint ptTan1, CDPoint ptTan2, BOOL bLargeArc)
{
    double a1 = AngleAt(ptCen, ptTan1);
    double a2 = AngleAt(ptCen, ptTan2);

    double swCCW = NormAng(a2 - a1);

    BOOL bCCWisSmall = (swCCW <= PI) ? TRUE : FALSE;

    if (bLargeArc) return bCCWisSmall ? DIR_CW  : DIR_CCW;
    return            bCCWisSmall ? DIR_CCW : DIR_CW;
}

//======================================================================
//  IntersectElemWithCircle
//======================================================================
int CCreateLoopArc::IntersectElemWithCircle(const LELEM& ele,
                                             CDPoint ptCen, double rad,
                                             CDPoint* pInt2)
{
    if (ele.type == MY_LINE)
        return IntLineCircle(ele.ptS, ele.ptE, ptCen, rad, pInt2);
    return IntCircleCircle(ele.ptC, ele.rad, ptCen, rad, pInt2);
}

//  Returns TRUE if pt is within the arc's angular extent (always TRUE for line/circle).
BOOL CCreateLoopArc::IsInArcRange(const LELEM& ele, CDPoint pt, double tol)
{
    if (ele.type != MY_ARC) return TRUE;

    double a0 = atan2(ele.ptS.y - ele.ptC.y, ele.ptS.x - ele.ptC.x);
    double a1 = atan2(ele.ptE.y - ele.ptC.y, ele.ptE.x - ele.ptC.x);
    double ap = atan2(pt.y     - ele.ptC.y,  pt.x     - ele.ptC.x);

    const double TWO_PI = 2.0 * PI;
    if (ele.dir == DIR_CCW)
    {
        double sw = a1 - a0; while (sw < 0.) sw += TWO_PI; if (sw < 1.e-12) sw = TWO_PI;
        double dp = ap - a0; while (dp < 0.) dp += TWO_PI;
        return dp <= sw + tol;
    }
    else
    {
        double sw = a0 - a1; while (sw < 0.) sw += TWO_PI; if (sw < 1.e-12) sw = TWO_PI;
        double dp = a0 - ap; while (dp < 0.) dp += TWO_PI;
        return dp <= sw + tol;
    }
}

// Among two candidates, pick the one in-range and farthest from K.
CDPoint CCreateLoopArc::BestIntersection(const LELEM& ele,
                                          int ni, CDPoint* intP, CDPoint K)
{
    if (ni == 1) return intP[0];
    BOOL r0 = IsInArcRange(ele, intP[0]);
    BOOL r1 = IsInArcRange(ele, intP[1]);
    if (r0 && !r1) return intP[0];
    if (!r0 && r1) return intP[1];
    // both (or neither) in range: pick farthest from K
    double d0 = (intP[0].x-K.x)*(intP[0].x-K.x)+(intP[0].y-K.y)*(intP[0].y-K.y);
    double d1 = (intP[1].x-K.x)*(intP[1].x-K.x)+(intP[1].y-K.y)*(intP[1].y-K.y);
    return (d0 >= d1) ? intP[0] : intP[1];
}

//======================================================================
//  SolveLoop
//======================================================================
int CCreateLoopArc::SolveLoop(CDraw* p1st, CDPoint pt1st,
                               CDraw* p2nd, CDPoint pt2nd, double rad,
                               CDPoint& ptCen,
                               CDPoint& ptArcStart, CDPoint& ptArcEnd, int& dir)
{
    LELEM e1, e2;
		double rat = 0.2;
    if (!GetElem(p1st, pt1st, e1)) return LOOPARC_ERR_ELEMENT;
    if (!GetElem(p2nd, pt2nd, e2)) return LOOPARC_ERR_ELEMENT;

    // 1. Corner K
    CDPoint ptK[2];
    int nK = IntersectElem(e1, e2, ptK);
    if (nK == 0)
    {
        if (e1.type == MY_LINE && e2.type == MY_LINE) return LOOPARC_ERR_PARALLEL;
        return LOOPARC_ERR_NOSOLUTION;
    }
    CDPoint K;
    if (nK == 1)
    {
        K = ptK[0];
    }
    else
    {
        double sc0 = Dist(ptK[0], pt1st) + Dist(ptK[0], pt2nd);
        double sc1 = Dist(ptK[1], pt1st) + Dist(ptK[1], pt2nd);
        K = (sc0 <= sc1) ? ptK[0] : ptK[1];
    }

    // 2. Half-radius offsets
    LOFS o1[2], o2[2];
    int n1 = BuildOffset(e1, rad * rat, o1);
    int n2 = BuildOffset(e2, rad * rat, o2);
    if (n1 == 0 || n2 == 0) return LOOPARC_ERR_ELEMENT;

    // 3. Candidate centers
    CDPoint cand[8];
    int nCand = 0;
    int i, j, k;
    for (i = 0; i < n1; i++)
    {
        for (j = 0; j < n2; j++)
        {
            CDPoint ptHit[2];
            int nHit = 0;
            if (o1[i].type == 0 && o2[j].type == 0)
            {
                if (IntLineLine(o1[i].a, o1[i].b, o2[j].a, o2[j].b, ptHit[0])) nHit = 1;
            }
            else if (o1[i].type == 0 && o2[j].type == 1)
                nHit = IntLineCircle(o1[i].a, o1[i].b, o2[j].c, o2[j].r, ptHit);
            else if (o1[i].type == 1 && o2[j].type == 0)
                nHit = IntLineCircle(o2[j].a, o2[j].b, o1[i].c, o1[i].r, ptHit);
            else
                nHit = IntCircleCircle(o1[i].c, o1[i].r, o2[j].c, o2[j].r, ptHit);
            for (k = 0; k < nHit; k++)
                if (nCand < 8) cand[nCand++] = ptHit[k];
        }
    }
    if (nCand == 0) return LOOPARC_ERR_NOSOLUTION;

    // 4-5. Pick inside-corner center using bisector of pick vectors from K.
    //      This is order-independent (works for any line/arc combination).
    double v1x = pt1st.x - K.x, v1y = pt1st.y - K.y;
    double v2x = pt2nd.x - K.x, v2y = pt2nd.y - K.y;
    double l1 = sqrt(v1x*v1x + v1y*v1y);
    double l2 = sqrt(v2x*v2x + v2y*v2y);
    if (l1 > LOOP_EPS) { v1x /= l1; v1y /= l1; }
    if (l2 > LOOP_EPS) { v2x /= l2; v2y /= l2; }
    double bx = v1x + v2x, by = v1y + v2y; // inside bisector (unnormalized)
    double blen = sqrt(bx*bx + by*by);

    int     nBest = -1;
    double  dBest = 0.;
    CDPoint ptBest1, ptBest2;

    int nPass;
    for (nPass = 0; nPass < 2 && nBest < 0; nPass++)
    {
        for (i = 0; i < nCand; i++)
        {
            if (nPass == 0)
            {
                // Skip candidates on the outside (dot product with bisector < 0)
                double dcx = cand[i].x - K.x, dcy = cand[i].y - K.y;
                if (blen > LOOP_EPS && dcx * bx + dcy * by < 0.)
                    continue;
            }

            CDPoint intP1[2], intP2[2];
            int ni1 = IntersectElemWithCircle(e1, cand[i], rad, intP1);
            int ni2 = IntersectElemWithCircle(e2, cand[i], rad, intP2);
            if (ni1 == 0 || ni2 == 0) continue;

            // Prefer in-range intersection; among ties, pick farthest from K.
            CDPoint t1 = BestIntersection(e1, ni1, intP1, K);
            CDPoint t2 = BestIntersection(e2, ni2, intP2, K);

            double sc = Dist(t1, pt1st) + Dist(t2, pt2nd);
            if (nBest < 0 || sc < dBest)
            {
                nBest   = i;
                dBest   = sc;
                ptBest1 = t1;
                ptBest2 = t2;
            }
        }
    }

    if (nBest < 0) return LOOPARC_ERR_NOSOLUTION;

    double z   = p1st->GetOriginPoint().z;
    ptCen      = MakePt(cand[nBest].x, cand[nBest].y, z);
    ptArcStart = MakePt(ptBest1.x, ptBest1.y, z);
    ptArcEnd   = MakePt(ptBest2.x, ptBest2.y, z);
    dir        = ArcDirection(ptCen, ptArcStart, ptArcEnd, TRUE);
    return LOOPARC_OK;
}

//======================================================================
//  Create  --  static factory
//======================================================================
CArc* CCreateLoopArc::Create(CDraw* p1st, CDPoint pt1st,
                              CDraw* p2nd, CDPoint pt2nd,
                              double rad, int& dir,
                              CDPoint& ptArcStart, CDPoint& ptArcEnd,
                              int* pErr)
{
    CDPoint ptCen;
    dir = DIR_CCW;

    int nRet = SolveLoop(p1st, pt1st, p2nd, pt2nd, rad,
                         ptCen, ptArcStart, ptArcEnd, dir);
    if (pErr) *pErr = nRet;
    if (nRet != LOOPARC_OK) return NULL;

    CArc* pArc = new CArc(p1st->GetColorNo(), (int)p1st->GetLayer(),
                          ptCen, rad, ptArcStart, ptArcEnd, dir);
    if (!pArc) return NULL;
    pArc->SetLineType(p1st->GetLineType());
    pArc->SetRect();
    return pArc;
}

//======================================================================
//  TrimElement
//  Cuts pDraw at ptCut, keeping the end farther from ptCorner (the corner K).
//  For inside-corner loop arcs: the endpoint closer to the corner is removed.
//======================================================================
void CCreateLoopArc::TrimElement(CDraw* pDraw, CDPoint ptCut, CDPoint ptCorner)
{
    if (!pDraw) return;

    UINT bits = pDraw->GetShapeTypeBits();
    if (!(bits & (MY_LINE | MY_ARC))) return;

    pDraw->glPlotEntity(GetViewHDC(), GetViewHGLRC(), m_pView, COLOR_REMOVE);

    CDraw* pNew = pDraw->CreateEle();

    if (bits & MY_LINE)
    {
        CLine* pL = (CLine*)pNew;
        CDPoint ptS = pL->GetStartPoint();
        CDPoint ptE = pL->GetEndPoint();
        // Replace the endpoint closer to the corner with ptCut
        if (Dist(ptS, ptCorner) < Dist(ptE, ptCorner))
            pL->SetStartPoint(ptCut);
        else
            pL->SetEndPoint(ptCut);
    }
    else if (bits & MY_ARC)
    {
        CArc* pA = (CArc*)pNew;
        CDPoint ptAS = pA->GetStartPoint();
        CDPoint ptAE = pA->GetEndPoint();
        if (Dist(ptAS, ptCorner) < Dist(ptAE, ptCorner))
            pA->SetAngle(ptCut, ptAE);
        else
            pA->SetAngle(ptAS, ptCut);
    }

    pNew->SetRect();

    m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
    m_pUndo->GetHead()->AddUndoDelete(pDraw);

    m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
    pNew->glPlotEntity(GetViewHDC(), GetViewHGLRC(), m_pView, pNew->GetColorRGB());
    m_pUndo->GetHead()->AddUndo(pNew);
}

//======================================================================
//  AddLoopArc  --  compute and add arc to the drawing
//======================================================================
BOOL CCreateLoopArc::AddLoopArc()
{
    int     err, dir;
    CDPoint ptArcStart, ptArcEnd;
    CArc*   pArc = Create(m_pFind1st, m_pt1st, m_pFind2nd, m_pt2nd,
                          m_offlng, dir, ptArcStart, ptArcEnd, &err);

    m_pUndo = m_pDArray->m_pUndo->SaveUndo(NULL);

    if (pArc)
    {
        m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(pArc);
        pArc->glPlotEntity(GetViewHDC(), GetViewHGLRC(), m_pView, pArc->GetColorRGB());
        m_pUndo->GetHead()->AddUndo(pArc);

        // Compute corner K for trim direction
        CDPoint ptK = ptArcStart; // fallback
        LELEM e1, e2;
        if (GetElem(m_pFind1st, m_pt1st, e1) && GetElem(m_pFind2nd, m_pt2nd, e2))
        {
            CDPoint ptK2[2];
            int nK = IntersectElem(e1, e2, ptK2);
            if (nK == 1)
                ptK = ptK2[0];
            else if (nK == 2)
            {
                // Pick the corner closest to both pick points (same as SolveLoop).
                double sc0 = Dist(ptK2[0], m_pt1st) + Dist(ptK2[0], m_pt2nd);
                double sc1 = Dist(ptK2[1], m_pt1st) + Dist(ptK2[1], m_pt2nd);
                ptK = (sc0 <= sc1) ? ptK2[0] : ptK2[1];
            }
        }
        TrimElement(m_pFind1st, ptArcStart, ptK);
        TrimElement(m_pFind2nd, ptArcEnd,   ptK);
        return TRUE;
    }

    switch (err)
    {
    case LOOPARC_ERR_PARALLEL:
        SendMessageCommand(MSG_ERROR, IDS_ERR_FILLET_PARALLEL);
        break;
    default:
        SendMessageCommand(MSG_ERROR, IDS_MESSAGE_ERR_INT);
        break;
    }
    return FALSE;
}

//======================================================================
//  ProcessInput  --  state machine (radius -> pick1 -> pick2)
//======================================================================
void CCreateLoopArc::ProcessInput(CDPoint pt, CDraw* pDraw, BOOL bKeyIn)
{
    switch (m_iLBtnCount)
    {
    case 0:
        m_offlng = pt.x;
        g_SetDefaultValue(FIL_RAD, m_offlng);
        ThreadResume();
        SendMessageCommand(MSG_COMMAND, GetCreateMessage(++m_iLBtnCount));
        break;

    case 1:
        m_pFind1st     = pDraw;
        m_pt1st        = pt;
        m_ptScreen1st  = m_ptCurrentCursor;
        SendMessageCommand(MSG_COMMAND, GetCreateMessage(++m_iLBtnCount));
        break;

    case 2:
        if (m_pFind1st != pDraw)
        {
            m_pFind2nd    = pDraw;
            m_pt2nd       = pt;
            m_ptScreen2nd = m_ptCurrentCursor;
            DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
            DrawOriginColor(m_pFind2nd);
            AddLoopArc();
            m_iLBtnCount = 1;
            m_pFind1st   = NULL;
            m_pFind2nd   = NULL;
		        SendMessageCommand(MSG_COMMAND, GetCreateMessage(m_iLBtnCount));
        }
        break;
    }
}

//======================================================================
//  Interactive event handlers
//======================================================================
void CCreateLoopArc::OnLButtonDown(UINT nFlags, CPoint point)
{
    CDPoint pt;
    CDraw*  pDraw = NULL;
    pDraw = GetThreadFind(pt);
    if (pDraw)
        ProcessInput(pt, pDraw);
}

void CCreateLoopArc::OnRButtonDown(UINT nFlags, CPoint point)
{
    if (m_iLBtnCount > 0)
    {
        m_iLBtnCount = 0;
        m_pFind1st   = NULL;
        m_pFind2nd   = NULL;
        SendMessageCommand(MSG_COMMAND_DEFAULT, GetCreateMessage(0), (PVOID)&m_offlng);
    }
}

void CCreateLoopArc::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

BOOL CCreateLoopArc::SetInput(UINT nChar, LPCTSTR str)
{
    double x;
		if(str == NULL)
		{
        ProcessInput(CDPoint(m_offlng, m_offlng), NULL, true);
        return TRUE;
		}
    if (m_iLBtnCount == 0 && str && IsNumeric(str, x, true))
    {
        m_stDefault = str;
        ProcessInput(CDPoint(x, x), NULL, true);
        return TRUE;
    }
    ::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR, IDS_MESSAGE_ERR_SYNTAX);
    return TRUE;
}

bool CCreateLoopArc::Escape(int mode)
{
    bool rt = true;
    if (mode == RT_ESC)
    {
        if (m_iLBtnCount > 0)
        {
            m_iLBtnCount--;
            if (m_iLBtnCount == 0)
            {
                SetItemMask(MY_LINE | MY_ARC);
                SendMessageCommand(MSG_COMMAND_DEFAULT_STR, GetCreateMessage(0), (PVOID)&m_stDefault);
            }
            else
            {
                if (m_pFind1st)
                {
                    m_pFind1st->ClearSelect();
                    SetSelectThread(NULL);
                    m_pFind1st = NULL;
                }
                SendMessageCommand(MSG_COMMAND, GetCreateMessage(m_iLBtnCount));
            }
            rt = true;
        }
        else
            rt = false;
    }
    return rt;
}
