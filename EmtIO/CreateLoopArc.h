#pragma once
#include "createdraw.h"
#include "..\mydraw\arc.h"

#define LOOPARC_OK              0
#define LOOPARC_ERR_ELEMENT     2
#define LOOPARC_ERR_PARALLEL    3
#define LOOPARC_ERR_NOSOLUTION  4

// Large-sweep loop arc connecting two elements.
// Center is placed at half the radius from the corner intersection.
// The arc always spans more than 180 degrees (loop shape).
class EMTIO_EXPORT CCreateLoopArc : public CCreateDraw
{
public:
    CCreateLoopArc(void);
    CCreateLoopArc(CWnd* pMainWnd, CDrawLinkArray* pArr);
    ~CCreateLoopArc(void);

    // Create the loop arc (not added to the drawing).
    //   p1st/pt1st : approach element and pick point
    //   p2nd/pt2nd : exit element and pick point
    //   rad        : arc radius
    //   dir        : [out] DIR_CCW or DIR_CW
    //   ptArcStart : [out] arc start on p1st
    //   ptArcEnd   : [out] arc end   on p2nd
    //   pErr       : [out] LOOPARC_OK / LOOPARC_ERR_xxx
    static CArc* Create(CDraw* p1st, CDPoint pt1st,
                        CDraw* p2nd, CDPoint pt2nd,
                        double rad, int& dir,
                        CDPoint& ptArcStart, CDPoint& ptArcEnd,
                        int* pErr = NULL);

protected:
    struct LELEM
    {
        UINT    type;
        CDPoint ptS, ptE;
        CDPoint ptC;
        double  rad;
        int     dir;
        CDPoint ptPick;
    };

    struct LOFS
    {
        int     type;
        CDPoint a, b;
        CDPoint c;
        double  r;
    };

    // Center at rad/2 from corner; arc endpoints are circle/line intersections.
    static int SolveLoop(CDraw* p1st, CDPoint pt1st,
                         CDraw* p2nd, CDPoint pt2nd, double rad,
                         CDPoint& ptCen,
                         CDPoint& ptArcStart, CDPoint& ptArcEnd, int& dir);

    // Circle(ptCen, rad) intersected with ele (infinite extent).
    static int IntersectElemWithCircle(const LELEM& ele,
                                       CDPoint ptCen, double rad,
                                       CDPoint* pInt2);

    // Geometric helpers (self-contained copies).
    static CDPoint  MakePt(double x, double y, double z = 0.);
    static double   Dist(CDPoint a, CDPoint b);
    static double   NormAng(double a);
    static double   AngleAt(CDPoint ptCen, CDPoint pt);
    static BOOL     UnitVec(CDPoint a, CDPoint b, double& ux, double& uy);
    static CDPoint  FootOnLine(CDPoint a, CDPoint b, CDPoint p);
    static BOOL     IntLineLine(CDPoint p1, CDPoint p2, CDPoint p3, CDPoint p4, CDPoint& ptInt);
    static int      IntLineCircle(CDPoint a, CDPoint b, CDPoint ptC, double r, CDPoint* pInt2);
    static int      IntCircleCircle(CDPoint c1, double r1, CDPoint c2, double r2, CDPoint* pInt2);
    static BOOL     GetElem(CDraw* pDraw, CDPoint ptPick, LELEM& ele);
    static int      SideOf(const LELEM& ele, CDPoint pt);
    static int      BuildOffset(const LELEM& ele, double rad, LOFS* pOfs2);
    static int      IntersectElem(const LELEM& e1, const LELEM& e2, CDPoint* pOut2);
    static int      ArcDirection(CDPoint ptCen, CDPoint ptTan1, CDPoint ptTan2, BOOL bLargeArc);
    static BOOL     IsInArcRange(const LELEM& ele, CDPoint pt, double tol = 1.e-3);
    static CDPoint  BestIntersection(const LELEM& ele, int ni, CDPoint* intP, CDPoint K);

    double m_offlng;
    BOOL   AddLoopArc();
    void   TrimElement(CDraw* pDraw, CDPoint ptCut, CDPoint ptCorner);
    void   ProcessInput(CDPoint pt, CDraw* pDraw, BOOL bKeyIn = FALSE);

public:
    void OnLButtonDown(UINT nFlags, CPoint point);
    void OnRButtonDown(UINT nFlags, CPoint point);
    void OnMouseMove(UINT nFlags, CPoint point);
    BOOL SetInput(UINT nChar, LPCTSTR str);
    bool Escape(int mode = RT_ESC);
};
