#pragma once
#include "createdraw.h"
enum ARC_TYPE{ARC_CEN,ARC_3P};

#include <cmath>
#include <vector>

enum TanType { TAN_POINT, TAN_LINE, TAN_CIRCLE };

struct TanElem {
    TanType type;
    CDPoint p;    // POINT: 점, LINE: 직선의 p1, CIRCLE: 중심
    CDPoint p2;   // LINE: 직선의 p2
    double r;       // CIRCLE: 반지름

    static TanElem Point(const CDPoint& pt) {
        TanElem e; e.type = TAN_POINT; e.p = pt; e.r = 0; return e;
    }
    static TanElem Line(const CDPoint& a, const CDPoint& b) {
        TanElem e; e.type = TAN_LINE; e.p = a; e.p2 = b; e.r = 0; return e;
    }
    static TanElem Circle(const CDPoint& c, double rad) {
        TanElem e; e.type = TAN_CIRCLE; e.p = c; e.r = rad; return e;
    }
};



// ---- 기본 교점 루틴들 ----

// 원-원 교점
static void IntersectCC(const CDPoint& c1, double r1,
                        const CDPoint& c2, double r2,
                        std::vector<CDPoint>& pts)
{
    double dx = c2.x - c1.x, dy = c2.y - c1.y;
    double d2 = dx*dx + dy*dy, d = sqrt(d2);
    if (d < 1e-12) return;
    if (d > r1 + r2 + 1e-9) return;
    if (d < fabs(r1 - r2) - 1e-9) return;
    double a = (r1*r1 - r2*r2 + d2) / (2*d);
    double h2 = r1*r1 - a*a;
    double h = (h2 > 0) ? sqrt(h2) : 0;
    double mx = c1.x + a*dx/d, my = c1.y + a*dy/d;
    if (h < 1e-9) { pts.push_back(CDPoint(mx, my)); }
    else {
        double ox = -dy/d*h, oy = dx/d*h;
        pts.push_back(CDPoint(mx+ox, my+oy));
        pts.push_back(CDPoint(mx-ox, my-oy));
    }
}

// 직선-원 교점. 직선은 정규화 (a,b,c): a*x+b*y+c=0
static void IntersectLC(double a, double b, double c,
                        const CDPoint& O, double R,
                        std::vector<CDPoint>& pts)
{
    double dist = a*O.x + b*O.y + c;       // 부호있는 거리
    if (fabs(dist) > R + 1e-9) return;
    double fx = O.x - dist*a, fy = O.y - dist*b;   // 수선의 발
    double h2 = R*R - dist*dist;
    double h = (h2 > 0) ? sqrt(h2) : 0;
    double tx = -b, ty = a;                // 직선 방향
    if (h < 1e-9) { pts.push_back(CDPoint(fx, fy)); }
    else {
        pts.push_back(CDPoint(fx + h*tx, fy + h*ty));
        pts.push_back(CDPoint(fx - h*tx, fy - h*ty));
    }
}

// 직선-직선 교점
static bool IntersectLL(double a1, double b1, double c1,
                        double a2, double b2, double c2,
                        CDPoint& out)
{
    double det = a1*b2 - a2*b1;
    if (fabs(det) < 1e-12) return false;   // 평행
    out.x = (-c1*b2 + c2*b1) / det;
    out.y = (-a1*c2 + a2*c1) / det;
    return true;
}

// 두 점에서 정규화 직선 (a,b,c)
static bool LineImplicit(const CDPoint& p1, const CDPoint& p2,
                         double& a, double& b, double& c)
{
    double dx = p2.x-p1.x, dy = p2.y-p1.y;
    double len = sqrt(dx*dx + dy*dy);
    if (len < 1e-12) return false;
    a = -dy/len; b = dx/len; c = -(a*p1.x + b*p1.y);
    return true;
}

// ---- 한 요소를 "중심 궤적"으로 변환 ----
// 궤적은 원(center, rad) 또는 직선(a,b,c)의 집합.
// 부호(외접/내접, 직선 양쪽) 때문에 여러 개가 나올 수 있다.
struct Locus {
    bool isLine;
    // 원일 때
    CDPoint center; double rad;
    // 직선일 때
    double a, b, c;
};

static void BuildLoci(const TanElem& e, double r, std::vector<Locus>& loci)
{
    if (e.type == TAN_POINT) {
        Locus L; L.isLine = false; L.center = e.p; L.rad = r;
        loci.push_back(L);
    }
    else if (e.type == TAN_CIRCLE) {
        // 외접
        Locus Lo; Lo.isLine = false; Lo.center = e.p; Lo.rad = e.r + r;
        loci.push_back(Lo);
        // 내접
        double rin = fabs(e.r - r);
        if (rin > 1e-9) {
            Locus Li; Li.isLine = false; Li.center = e.p; Li.rad = rin;
            loci.push_back(Li);
        }
    }
    else { // LINE
        double a, b, c;
        if (!LineImplicit(e.p, e.p2, a, b, c)) return;
        // 양쪽으로 r 평행이동: c -> c - r, c -> c + r
        Locus L1; L1.isLine = true; L1.a = a; L1.b = b; L1.c = c - r;
        Locus L2; L2.isLine = true; L2.a = a; L2.b = b; L2.c = c + r;
        loci.push_back(L1);
        loci.push_back(L2);
    }
}

// 두 궤적의 교점
static void IntersectLoci(const Locus& A, const Locus& B,
                          std::vector<CDPoint>& pts)
{
    if (!A.isLine && !B.isLine)
        IntersectCC(A.center, A.rad, B.center, B.rad, pts);
    else if (A.isLine && !B.isLine)
        IntersectLC(A.a, A.b, A.c, B.center, B.rad, pts);
    else if (!A.isLine && B.isLine)
        IntersectLC(B.a, B.b, B.c, A.center, A.rad, pts);
    else {
        CDPoint p;
        if (IntersectLL(A.a, A.b, A.c, B.a, B.b, B.c, p))
            pts.push_back(p);
    }
}

// 검증: 중심 c, 반지름 r 인 원이 요소 e 에 실제로 접하는가
static bool Verify(const TanElem& e, const CDPoint& c, double r, double tol)
{
    if (e.type == TAN_POINT) {
        double d = sqrt((c.x-e.p.x)*(c.x-e.p.x) + (c.y-e.p.y)*(c.y-e.p.y));
        return fabs(d - r) < tol;
    }
    if (e.type == TAN_CIRCLE) {
        double d = sqrt((c.x-e.p.x)*(c.x-e.p.x) + (c.y-e.p.y)*(c.y-e.p.y));
        return fabs(d - (e.r + r)) < tol || fabs(d - fabs(e.r - r)) < tol;
    }
    double a, b, cc;
    if (!LineImplicit(e.p, e.p2, a, b, cc)) return false;
    double d = fabs(a*c.x + b*c.y + cc);
    return fabs(d - r) < tol;
}

// ---- 메인: 두 요소에 접하고 반지름 r 인 원의 중심들 ----
static int SolveCenterTwoElemRadius(const TanElem& E0, const TanElem& E1,
                                    double r,
                                    std::vector<CDPoint>& centers)
{
    centers.clear();
    if (r <= 1e-12) return 0;

    std::vector<Locus> loci0, loci1;
    BuildLoci(E0, r, loci0);
    BuildLoci(E1, r, loci1);

    for (size_t i = 0; i < loci0.size(); ++i)
        for (size_t j = 0; j < loci1.size(); ++j)
            IntersectLoci(loci0[i], loci1[j], centers);

    // 검증 + 중복 제거
    std::vector<CDPoint> valid;
    for (size_t k = 0; k < centers.size(); ++k) {
        if (Verify(E0, centers[k], r, 1e-6) && Verify(E1, centers[k], r, 1e-6)) {
            bool dup = false;
            for (size_t m = 0; m < valid.size(); ++m) {
                if (fabs(valid[m].x - centers[k].x) < 1e-6 &&
                    fabs(valid[m].y - centers[k].y) < 1e-6) { dup = true; break; }
            }
            if (!dup) valid.push_back(centers[k]);
        }
    }
    centers = valid;
    return (int)centers.size();
}

// 두 픽 위치(pt1, pt2)에 가까운 순으로 정렬해 중심들을 반환.
// 정렬 기준: 각 중심에서 pt1, pt2 까지의 거리 제곱 합 (작을수록 앞).
static int SolveCenterTwoElemRadiusSorted(const TanElem& E0, const TanElem& E1,
                                          double r,
                                          const CDPoint& pt1, const CDPoint& pt2,
                                          std::vector<CDPoint>& centers)
{
    int n = SolveCenterTwoElemRadius(E0, E1, r, centers);
    if (n <= 1) return n;

    // 삽입 정렬 (해가 최대 4개 정도라 충분). <algorithm> 불필요.
    for (size_t i = 1; i < centers.size(); ++i) {
        CDPoint key = centers[i];
        double kx1 = key.x - pt1.x, ky1 = key.y - pt1.y;
        double kx2 = key.x - pt2.x, ky2 = key.y - pt2.y;
        double kd = (kx1*kx1 + ky1*ky1) + (kx2*kx2 + ky2*ky2);

        size_t j = i;
        while (j > 0) {
            const CDPoint& prev = centers[j-1];
            double px1 = prev.x - pt1.x, py1 = prev.y - pt1.y;
            double px2 = prev.x - pt2.x, py2 = prev.y - pt2.y;
            double pd = (px1*px1 + py1*py1) + (px2*px2 + py2*py2);
            if (pd <= kd) break;
            centers[j] = centers[j-1];
            --j;
        }
        centers[j] = key;
    }
    return (int)centers.size();
}

// TanElem 타입 판별 헬퍼
inline bool IsPoint (const TanElem& e) { return e.type == TAN_POINT;  }
inline bool IsLine  (const TanElem& e) { return e.type == TAN_LINE;   }
inline bool IsCircle(const TanElem& e) { return e.type == TAN_CIRCLE; }

// 타입 이름 문자열 (디버그/로그용)
inline const char* TanTypeName(const TanElem& e)
{
    switch (e.type) {
    case TAN_POINT:  return "POINT";
    case TAN_LINE:   return "LINE";
    case TAN_CIRCLE: return "CIRCLE";
    default:         return "UNKNOWN";
    }
}

// 두 요소 조합을 하나의 코드로 (순서 무관)
enum ComboType {
    COMBO_PP,   // 점-점
    COMBO_PL,   // 점-선
    COMBO_PC,   // 점-원
    COMBO_LL,   // 선-선
    COMBO_LC,   // 선-원
    COMBO_CC,   // 원-원
    COMBO_UNKNOWN
};

class EMTIO_EXPORT CCreateArc :	public CCreateDraw
{
public:
	CCreateArc(void);
	CCreateArc(int type);
	CCreateArc(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int type = ARC_CEN);
	~CCreateArc(void);

protected:
	double m_rad;
	double m_angStart,m_angEnd;
	CDPoint m_ptCen,m_pt3rd;
	bool m_bdirccw;
protected:
	void Add();
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void ProcessCenRad(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void ProcessPPP(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void Initial();
	void SetType(int type);
	double GetBetweenAng(double sa,double ea,double ang2);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawRuler(CDPoint ptCnt, CDPoint ptS, CDPoint ptE, BOOL reset = FALSE);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	ComboType GetCombo(const TanElem& a, const TanElem& b);

};


#include <cmath>

#ifndef PI
#define PI 3.14159265358979323846
#endif

struct ArcInfo {
    double startAng;   // 짧은 호의 시작 각도 (rad)
    double endAng;     // 짧은 호의 끝 각도 (rad)
    double sweep;      // 호각 (rad, 항상 양수, 0~PI)
    BOOL   ccw;        // true면 시작->끝이 반시계 방향
    double arcLength;  // 호의 길이
};

// 중심 center, 반지름 radius, 두 점의 각도 sa, ea 가 주어졌을 때
// 두 호 중 짧은 쪽 정보를 구한다.
static ArcInfo GetShorterArc(const CDPoint& center, double radius,
                             double sa, double ea)
{
    ArcInfo info;

    // 각도 차이를 -PI ~ +PI 로 정규화
    double diff = ea - sa;
    while (diff >  PI) diff -= 2.0 * PI;
    while (diff < -PI) diff += 2.0 * PI;
    // 이제 |diff| <= PI 이고, 이게 짧은 호의 부호있는 스윕

    info.startAng  = sa;
    info.endAng    = ea;
    info.sweep     = fabs(diff);          // 항상 0~PI (짧은 호)
    info.ccw       = (diff > 0);          // 양수면 반시계
    info.arcLength = radius * info.sweep; // 호의 길이 = r * 각

    return info;
}

typedef struct tag_ARC_CEN
{
	CDPoint ptCen;
	double	sa;
	double	ea;
	BOOL	dir;
} ARC_CEN_2A;


class EMTIO_EXPORT CCreateArc_TanTanRad :	public CCreateDraw
{
public:
	CCreateArc_TanTanRad(void);
	CCreateArc_TanTanRad(int type);
	CCreateArc_TanTanRad(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int type = ARC_CEN);
	~CCreateArc_TanTanRad(void);


public:
	int Calculate_Tangent_CC(CDraw * p1st,CDraw * p2nd,double rad);
	CDPoint GetCenterPoint(CDPoint ptNear);
protected:
	double m_rad;
	CDPoint m_ptCen;
	int m_iMax,m_ii;
	std::vector<ARC_CEN_2A> m_centers;
protected:

	void Initial(BOOL bAll);
	void Add();
	void GetAngleTan_Tan(double rad,CDraw * p1st,CDraw * p2nd,std::vector<CDPoint>& centers);
	void Calculate2Tangent(double rad,CDraw * p1st,CDraw * p2nd,CDPoint pt1st,CDPoint pt2nd,std::vector<CDPoint>& centers);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawTemp(BOOL reset = FALSE);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	ComboType GetCombo(const TanElem& a, const TanElem& b);
};
