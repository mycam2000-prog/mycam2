//////////////////////////////////////////////////////////////////////
//  InvGearBuilder.cpp
//
//  인볼류트 기어 치형 생성
//
//  [ 형상 구성 ]
//    외치차 : 이뿌리원 -> 필렛R -> (반경방향 직선) -> 인볼류트 -> 이끝원호
//    내치차 : 이뿌리원(바깥) -> 필렛R -> 인볼류트 -> (반경방향 직선) -> 이끝원호
//
//  [ 사용한 식 ]
//    피치원   rp = m*z/2
//    기초원   rb = rp*cos(a)
//    이끝원   외치차 ra = rp + m*(1+x)      내치차 ra = rp - m*(1+x)
//    이뿌리원 외치차 rf = rp - m*(1+ck-x)   내치차 rf = rp + m*(1+ck+x)
//        ( CGearDlg::root_cir() 과 동일 )
//
//    피치원 이두께 반각  외치차 psiP = PI/(2z) + 2*x*tan(a)/z
//                        내치차 psiP = PI/(2z) - 2*x*tan(a)/z
//    기초원 이두께 반각  외치차 psiB = psiP + inv(a)
//                        내치차 psiB = psiP - inv(a)
//    반경 r 에서         외치차 psi(r) = psiB - inv(ar)
//                        내치차 psi(r) = psiB + inv(ar) ,  ar = acos(rb/r)
//        ( CGearDlg::tooth_angle() 의 m_dChi / m_dthetag 와 동일한 정의 )
//
//  VS2010 / C++03 / MFC / CP949
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "InvGearBuilder.h"

#include <math.h>

//====================================================================
//  CPolyLine 어댑터
//
//   CPolyLine 은 CDraw 요소(CLine / CArc)의 리스트이므로
//   AddVertex(CDraw*) 로 요소를 하나씩 붙여 나간다.
//
//   ※ CLine / CArc 의 생성자 형태만 프로젝트에 맞추면 됩니다.
//      (line.h / arc.h 를 주시면 정확히 맞춰 드립니다)
//====================================================================
#include "../mydraw/polyline.h"
#include "../mydraw/line.h"
#include "../mydraw/arc.h"

//  직선 요소 생성
static CDraw* Gear_NewLine(const GearPoint& a, const GearPoint& b,
                           int col, int lay)
{
    CLine* p = new CLine(CDPoint(a.x, a.y), CDPoint(b.x, b.y));
    p->SetColor(col);
    p->SetLayer((short)lay);
    return p;
}

//--------------------------------------------------------------------
//  CArc 의 각도 규약
//     0 = degree, [시작각, 끝각]   (DXF 규약)
//     1 = radian, [시작각, 끝각]
//     2 = degree, [시작각, 스윕각]
//     3 = radian, [시작각, 스윕각]
//
//   원호가 이상하게 그려지면 이 값만 0~3 으로 바꿔가며 확인하십시오.
//--------------------------------------------------------------------
#define GEAR_ARC_ANGLE_MODE   1

//  원호 요소 생성
//   [시작각 -> 끝각] 을 항상 반시계로 저장하고,
//   진행방향이 시계방향인 원호는 Reverse() 로 방향만 뒤집는다.
static CDraw* Gear_NewArc(const GearPoint& c, double r,
                          double degS, double degE, bool bCCW,
                          int col, int lay)
{
    if (!bCCW) { double t = degS; degS = degE; degE = t; }

    //  반시계 스윕량 (0 ~ 360)
    double degSweep = degE - degS;
    while (degSweep <=   0.0) degSweep += 360.0;
    while (degSweep >  360.0) degSweep -= 360.0;

    const double D2R = 3.14159265358979323846 / 180.0;

    double a1, a2;
#if   GEAR_ARC_ANGLE_MODE == 0
    a1 = degS;          a2 = degE;
#elif GEAR_ARC_ANGLE_MODE == 1
    a1 = degS * D2R;    a2 = degE * D2R;
#elif GEAR_ARC_ANGLE_MODE == 2
    a1 = degS;          a2 = degSweep;
#else
    a1 = degS * D2R;    a2 = degSweep * D2R;
#endif

    CArc* p = new CArc(CDPoint(c.x, c.y), r, a1, a2);
    p->SetColor(col);
    p->SetLayer((short)lay);

    if (!bCCW) p->Reverse();        // 형상은 그대로, 진행방향만 반대로
    return p;
}
//====================================================================


static const double GEAR_PI  = 3.14159265358979323846;
static const double GEAR_EPS = 1.0e-9;

static inline double GearMin(double a, double b) { return (a < b) ? a : b; }
static inline double GearMax(double a, double b) { return (a > b) ? a : b; }

static double NormAng(double a)
{
    while (a <    0.0)         a += 2.0 * GEAR_PI;
    while (a >= 2.0 * GEAR_PI) a -= 2.0 * GEAR_PI;
    return a;
}

//  인볼류트 함수
static inline double InvFunc(double a) { return tan(a) - a; }

//--------------------------------------------------------------------
//  세그먼트 변환 유틸
//--------------------------------------------------------------------
static GearSegment MirrorSeg(const GearSegment& s)   // X축 대칭
{
    GearSegment t = s;
    t.p1.y  = -s.p1.y;
    t.p2.y  = -s.p2.y;
    t.ptC.y = -s.ptC.y;
    t.bCCW  = !s.bCCW;
    return t;
}

static GearSegment ReverseSeg(const GearSegment& s)  // 진행방향 반전
{
    GearSegment t = s;
    t.p1   = s.p2;
    t.p2   = s.p1;
    t.bCCW = !s.bCCW;
    return t;
}

static GearPoint RotatePt(const GearPoint& p, double c, double s)
{
    return GearPoint(p.x * c - p.y * s, p.x * s + p.y * c);
}

static GearSegment RotateSeg(const GearSegment& s, double ang)
{
    double c = cos(ang), n = sin(ang);
    GearSegment t = s;
    t.p1  = RotatePt(s.p1,  c, n);
    t.p2  = RotatePt(s.p2,  c, n);
    t.ptC = RotatePt(s.ptC, c, n);
    return t;
}

//====================================================================
//  CInvGearBuilder
//====================================================================
CInvGearBuilder::CInvGearBuilder()
{
    m_dCx = m_dCy = 0.0;
    m_dRotDeg = 0.0;
    m_bCW  = false;

    m_bInt = false;
    m_z    = 0;
    m_nSeg = 10;
    m_alpha = 20.0 * GEAR_PI / 180.0;
    m_rp = m_rb = m_ra = m_rf = 0.0;
    m_psiB = 0.0;
    m_rho  = 0.0;
    m_aRoot = 0.0;
}

CInvGearBuilder::~CInvGearBuilder()
{
}

void CInvGearBuilder::SetSpec(const InvGearSpec& spec)
{
    m_spec = spec;
    m_segs.clear();
    m_pts.clear();
}

//--------------------------------------------------------------------
//  기본 치수 계산
//--------------------------------------------------------------------
bool CInvGearBuilder::Prepare()
{
    const InvGearSpec& s = m_spec;

    if (s.dModule <= 0.0 || s.nTeeth < 3) return false;

    m_bInt  = (s.bInternalGear != 0);
    m_z     = s.nTeeth;
    m_alpha = s.dPressureAngle * GEAR_PI / 180.0;

    m_nSeg = s.nCurveSegments;
    if (m_nSeg <   3) m_nSeg = 3;
    if (m_nSeg > 100) m_nSeg = 100;

    const double m = s.dModule;
    const double x = s.dShiftCoeff;
    const double c = s.dClearance;
    const double z = (double)m_z;

    m_rp = (s.dPitchDiam > GEAR_EPS) ? s.dPitchDiam * 0.5 : m * z * 0.5;
    m_rb = (s.dBaseDiam  > GEAR_EPS) ? s.dBaseDiam  * 0.5 : m * z * cos(m_alpha) * 0.5;

    if (!m_bInt)
    {
        m_ra = (s.dAddendum > GEAR_EPS) ? s.dAddendum * 0.5 : m_rp + m * (1.0 + x);
        m_rf = (s.dDedendum > GEAR_EPS) ? s.dDedendum * 0.5 : m_rp - m * (1.0 + c - x);
    }
    else
    {
        m_ra = (s.dAddendum > GEAR_EPS) ? s.dAddendum * 0.5 : m_rp - m * (1.0 + x);
        m_rf = (s.dDedendum > GEAR_EPS) ? s.dDedendum * 0.5 : m_rp + m * (1.0 + c + x);
    }

    //  이두께 반각
    double psiP;
    if (!m_bInt)
    {
        psiP   = GEAR_PI / (2.0 * z) + 2.0 * x * tan(m_alpha) / z;
        m_psiB = psiP + InvFunc(m_alpha);
    }
    else
    {
        psiP   = GEAR_PI / (2.0 * z) - 2.0 * x * tan(m_alpha) / z;
        m_psiB = psiP - InvFunc(m_alpha);
    }

    m_rho = s.dRootFilletR;
    if (m_rho < 0.0) m_rho = 0.0;

    //  필렛 R 상한 (원주피치의 1/4)
    double rhoMax = 0.25 * GEAR_PI * m;
    if (m_rho > rhoMax) m_rho = rhoMax;

    //  외치차이고 이뿌리원이 기초원보다 안쪽이면 : 반경방향 직선과
    //  이뿌리원에 동시 접하는 필렛의 기하학적 상한을 적용한다.
    if (!m_bInt && m_rf < m_rb && m_rf > GEAR_EPS)
    {
        double lim = (m_rb * m_rb - m_rf * m_rf) / (2.0 * m_rf);
        if (m_rho > lim * 0.95) m_rho = lim * 0.95;
    }
    if (m_rho < 1.0e-6) m_rho = 0.0;

    return true;
}

//--------------------------------------------------------------------
//  제원 검증
//--------------------------------------------------------------------
bool CInvGearBuilder::Validate(CString& strErr) const
{
    strErr.Empty();

    const InvGearSpec& s = m_spec;

    if (s.dModule <= 0.0)
    { strErr = _T("모듈이 0 입니다."); return false; }

    if (s.nTeeth < 3)
    { strErr = _T("잇수는 3 이상이어야 합니다."); return false; }

    if (s.dPressureAngle < 5.0 || s.dPressureAngle > 40.0)
    { strErr = _T("압력각이 유효범위(5~40도)를 벗어났습니다."); return false; }

    CInvGearBuilder tmp(*this);
    if (!tmp.Prepare())
    { strErr = _T("제원으로부터 기본 치수를 계산할 수 없습니다."); return false; }

    if (tmp.m_rf <= 0.0 || tmp.m_ra <= 0.0)
    { strErr = _T("이끝원 / 이뿌리원 지름이 잘못되었습니다."); return false; }

    if (!tmp.m_bInt)
    {
        if (tmp.m_ra - tmp.m_rb < 0.05)
        { strErr = _T("이끝원이 기초원보다 작습니다. (이끝 높이 확인)"); return false; }

        if (tmp.m_ra - tmp.m_rf < 0.05)
        { strErr = _T("이끝원이 이뿌리원보다 크지 않습니다."); return false; }
    }
    else
    {
        //  내치차는 이끝원이 기초원 안쪽이어도 무방하다.
        //  (그 구간은 반경방향 직선으로 처리한다)
        if (tmp.m_rf - tmp.m_ra < 0.05)
        { strErr = _T("이뿌리원이 이끝원보다 크지 않습니다."); return false; }
    }

    //  이끝이 뾰족해지는지 검사
    if (tmp.FlankAng(tmp.m_ra) <= 0.0)
    { strErr = _T("이끝 두께가 0 입니다. 전위계수 또는 잇수를 조정하십시오."); return false; }

    //  이뿌리에서 이웃 이와 간섭하는지 검사
    if (tmp.FlankAng(tmp.m_rf) >= GEAR_PI / (double)tmp.m_z)
    { strErr = _T("이뿌리에서 인접 치형과 간섭합니다. 제원을 확인하십시오."); return false; }

    return true;
}

//--------------------------------------------------------------------
//  치면 각도 / 좌표
//--------------------------------------------------------------------
double CInvGearBuilder::FlankAng(double r) const
{
    if (r <= m_rb + GEAR_EPS) return m_psiB;    // 기초원 안쪽 : 반경방향 직선

    double q = m_rb / r;
    if (q > 1.0) q = 1.0;
    double a  = acos(q);
    double iv = InvFunc(a);

    return m_bInt ? (m_psiB + iv) : (m_psiB - iv);
}

GearPoint CInvGearBuilder::FlankPt(double r) const
{
    double a = FlankAng(r);
    return GearPoint(r * cos(a), r * sin(a));
}

//--------------------------------------------------------------------
//  요소 추가
//--------------------------------------------------------------------
void CInvGearBuilder::AddLine(std::vector<GearSegment>& segs,
                              const GearPoint& a, const GearPoint& b) const
{
    double dx = b.x - a.x, dy = b.y - a.y;
    if (dx * dx + dy * dy < 1.0e-14) return;

    GearSegment s;
    s.nType = GearSegment::SEG_LINE;
    s.p1 = a;
    s.p2 = b;
    segs.push_back(s);
}

void CInvGearBuilder::AddArc(std::vector<GearSegment>& segs,
                             const GearPoint& c, double r,
                             const GearPoint& a, const GearPoint& b,
                             bool bCCW) const
{
    if (r < 1.0e-9) return;

    double dx = b.x - a.x, dy = b.y - a.y;
    if (dx * dx + dy * dy < 1.0e-14) return;

    GearSegment s;
    s.nType = GearSegment::SEG_ARC;
    s.ptC   = c;
    s.dR    = r;
    s.p1    = a;
    s.p2    = b;
    s.bCCW  = bCCW;
    segs.push_back(s);
}

//  인볼류트 구간 (r1 -> r2). 롤각에 비례하도록 sqrt(r^2-rb^2) 등간격 분할.
void CInvGearBuilder::AddInvolute(std::vector<GearSegment>& segs,
                                  double r1, double r2) const
{
    double a = GearMax(r1, m_rb);
    double b = GearMax(r2, m_rb);
    if (fabs(b - a) < 1.0e-7) return;

    double u1 = sqrt(GearMax(0.0, a * a - m_rb * m_rb));
    double u2 = sqrt(GearMax(0.0, b * b - m_rb * m_rb));

    GearPoint prev = FlankPt(a);
    for (int i = 1; i <= m_nSeg; ++i)
    {
        double u = u1 + (u2 - u1) * (double)i / (double)m_nSeg;
        double r = sqrt(m_rb * m_rb + u * u);
        GearPoint cur = FlankPt(r);
        AddLine(segs, prev, cur);
        prev = cur;
    }
}

//--------------------------------------------------------------------
//  이뿌리 필렛 계산
//
//   치면 위의 점 Q(r) 에서 치홈쪽 법선 N 방향으로 rho 만큼 간 점이
//   필렛 중심 C 이고, |C| 가 (rf ± rho) 가 되는 r 을 찾는다.
//     외치차 : |C| = rf + rho  (이뿌리원 바깥쪽에서 접함)
//     내치차 : |C| = rf - rho  (이뿌리원 안쪽에서 접함)
//--------------------------------------------------------------------
double CInvGearBuilder::FilletFunc(double r, double dTarget, GearPoint* pC) const
{
    double h = GearMax(1.0e-6, m_rp * 1.0e-6);

    GearPoint q  = FlankPt(r);
    GearPoint qa = FlankPt(r - h);
    GearPoint qb = FlankPt(r + h);

    double tx = qb.x - qa.x, ty = qb.y - qa.y;
    double tl = sqrt(tx * tx + ty * ty);
    if (tl < 1.0e-15) return 1.0e30;
    tx /= tl; ty /= tl;

    //  법선 후보 중 극각이 커지는(치홈쪽) 방향 선택
    double nx = -ty, ny = tx;
    if (nx * (-q.y) + ny * (q.x) < 0.0) { nx = -nx; ny = -ny; }

    GearPoint c(q.x + m_rho * nx, q.y + m_rho * ny);
    if (pC) *pC = c;

    return sqrt(c.x * c.x + c.y * c.y) - dTarget;
}

bool CInvGearBuilder::SolveFillet(double& rTan, GearPoint& ptC) const
{
    if (m_rho <= GEAR_EPS) return false;

    double dTarget = m_bInt ? (m_rf - m_rho) : (m_rf + m_rho);
    if (dTarget <= GEAR_EPS) return false;

    //  탐색 구간 : 이뿌리원에서 치면을 따라 최대 3*rho 만큼
    double rEnd;
    if (!m_bInt) rEnd = GearMin(m_ra, m_rf + 3.0 * m_rho);
    else         rEnd = GearMax(m_ra, m_rf - 3.0 * m_rho);
    if (fabs(rEnd - m_rf) < 1.0e-9) return false;

    const int N = 240;
    double r0 = m_rf;
    double g0 = FilletFunc(r0, dTarget, NULL);

    for (int i = 1; i <= N; ++i)
    {
        double r1 = m_rf + (rEnd - m_rf) * (double)i / (double)N;
        double g1 = FilletFunc(r1, dTarget, NULL);

        if ((g0 <= 0.0 && g1 >= 0.0) || (g0 >= 0.0 && g1 <= 0.0))
        {
            double lo = r0, hi = r1, glo = g0;
            for (int k = 0; k < 80; ++k)
            {
                double mid = 0.5 * (lo + hi);
                double gm  = FilletFunc(mid, dTarget, NULL);
                if ((glo <= 0.0 && gm <= 0.0) || (glo >= 0.0 && gm >= 0.0))
                { lo = mid; glo = gm; }
                else
                    hi = mid;
            }
            rTan = 0.5 * (lo + hi);
            FilletFunc(rTan, dTarget, &ptC);
            return true;
        }
        r0 = r1;
        g0 = g1;
    }
    return false;
}

//--------------------------------------------------------------------
//  이 한쪽 면 ( +측, 이뿌리 -> 이끝 )
//--------------------------------------------------------------------
bool CInvGearBuilder::BuildHalfFlank(std::vector<GearSegment>& segs)
{
    segs.clear();

    double rStart = m_rf;

    //---- 이뿌리 필렛 -------------------------------------------
    double rTan = 0.0;
    GearPoint ptC;
    if (m_rho > GEAR_EPS && SolveFillet(rTan, ptC))
    {
        double ac = atan2(ptC.y, ptC.x);
        GearPoint ptRoot(m_rf * cos(ac), m_rf * sin(ac));
        GearPoint ptFlank = FlankPt(rTan);

        //  180도 미만이 되는 방향으로 원호 생성
        double a1 = atan2(ptRoot.y  - ptC.y, ptRoot.x  - ptC.x);
        double a2 = atan2(ptFlank.y - ptC.y, ptFlank.x - ptC.x);
        bool bCCW = (NormAng(a2 - a1) <= GEAR_PI);

        AddArc(segs, ptC, m_rho, ptRoot, ptFlank, bCCW);
        rStart = rTan;
    }

    //---- 치면 -------------------------------------------------
    if (!m_bInt)
    {
        //  기초원 안쪽은 반경방향 직선
        if (rStart < m_rb - GEAR_EPS)
        {
            double rEnd = GearMin(m_rb, m_ra);
            AddLine(segs, FlankPt(rStart), FlankPt(rEnd));
            rStart = rEnd;
        }
        AddInvolute(segs, rStart, m_ra);
    }
    else
    {
        if (rStart > m_rb + GEAR_EPS)
        {
            double rEnd = GearMax(m_rb, m_ra);
            AddInvolute(segs, rStart, rEnd);
            rStart = rEnd;
        }
        if (rStart > m_ra + GEAR_EPS)
            AddLine(segs, FlankPt(rStart), FlankPt(m_ra));
    }

    if (segs.empty()) return false;

    m_aRoot = atan2(segs[0].p1.y, segs[0].p1.x);
    return true;
}

//--------------------------------------------------------------------
//  전체 치형 생성
//--------------------------------------------------------------------
bool CInvGearBuilder::Build()
{
    m_segs.clear();
    m_pts.clear();

    if (!Prepare()) return false;

    const double pitchAng = 2.0 * GEAR_PI / (double)m_z;

    //---- 이 한쪽 면 생성 (필렛이 크면 자동 축소하며 재시도) ----
    std::vector<GearSegment> half;
    bool bOK = false;
    for (int retry = 0; retry < 8; ++retry)
    {
        if (BuildHalfFlank(half) && m_aRoot > 0.0 && 2.0 * m_aRoot < pitchAng * 0.98)
        { bOK = true; break; }

        if (m_rho <= GEAR_EPS) break;
        m_rho *= 0.5;
        if (m_rho < 1.0e-6) m_rho = 0.0;
    }
    if (!bOK)
    {
        m_rho = 0.0;
        if (!BuildHalfFlank(half)) return false;
        if (m_aRoot <= 0.0 || 2.0 * m_aRoot >= pitchAng) return false;
    }

    //---- 이 하나 ( 각도 증가 방향 ) ---------------------------
    std::vector<GearSegment> tooth;
    size_t i;

    //  -측 : 이뿌리 -> 이끝
    for (i = 0; i < half.size(); ++i)
        tooth.push_back(MirrorSeg(half[i]));

    //  이끝 원호 : -psi(ra) -> +psi(ra)
    {
        GearPoint tip = FlankPt(m_ra);
        GearPoint tim(tip.x, -tip.y);
        AddArc(tooth, GearPoint(0.0, 0.0), m_ra, tim, tip, true);
    }

    //  +측 : 이끝 -> 이뿌리
    for (i = half.size(); i-- > 0; )
        tooth.push_back(ReverseSeg(half[i]));

    //---- 잇수만큼 배열 + 이뿌리 원호 --------------------------
    for (int k = 0; k < m_z; ++k)
    {
        double phi = pitchAng * (double)k;

        for (i = 0; i < tooth.size(); ++i)
            m_segs.push_back(RotateSeg(tooth[i], phi));

        double a1 = phi + m_aRoot;
        double a2 = phi + pitchAng - m_aRoot;
        AddArc(m_segs, GearPoint(0.0, 0.0), m_rf,
               GearPoint(m_rf * cos(a1), m_rf * sin(a1)),
               GearPoint(m_rf * cos(a2), m_rf * sin(a2)), true);
    }

    if (m_segs.empty()) return false;

    //---- 진행방향 반전 ----------------------------------------
    if (m_bCW)
    {
        std::vector<GearSegment> rev;
        rev.reserve(m_segs.size());
        for (i = m_segs.size(); i-- > 0; )
            rev.push_back(ReverseSeg(m_segs[i]));
        m_segs.swap(rev);
    }

    //---- 회전 / 이동 ------------------------------------------
    double rot = m_dRotDeg * GEAR_PI / 180.0;
    if (fabs(rot) > 1.0e-12)
    {
        for (i = 0; i < m_segs.size(); ++i)
            m_segs[i] = RotateSeg(m_segs[i], rot);
    }
    if (fabs(m_dCx) > 1.0e-12 || fabs(m_dCy) > 1.0e-12)
    {
        for (i = 0; i < m_segs.size(); ++i)
        {
            m_segs[i].p1.x  += m_dCx;  m_segs[i].p1.y  += m_dCy;
            m_segs[i].p2.x  += m_dCx;  m_segs[i].p2.y  += m_dCy;
            m_segs[i].ptC.x += m_dCx;  m_segs[i].ptC.y += m_dCy;
        }
    }

    MakePoints();
    return (m_pts.size() >= 3);
}

//--------------------------------------------------------------------
//  요소 리스트 -> 조밀 점열
//--------------------------------------------------------------------
void CInvGearBuilder::MakePoints()
{
    m_pts.clear();
    if (m_segs.empty()) return;

    m_pts.push_back(m_segs[0].p1);

    for (size_t i = 0; i < m_segs.size(); ++i)
    {
        const GearSegment& s = m_segs[i];

        if (s.nType == GearSegment::SEG_LINE)
        {
            m_pts.push_back(s.p2);
            continue;
        }

        double a1 = atan2(s.p1.y - s.ptC.y, s.p1.x - s.ptC.x);
        double a2 = atan2(s.p2.y - s.ptC.y, s.p2.x - s.ptC.x);
        double sw = a2 - a1;

        if (s.bCCW) { while (sw <= 1.0e-12) sw += 2.0 * GEAR_PI; }
        else        { while (sw >= -1.0e-12) sw -= 2.0 * GEAR_PI; }

        //  약 2도 간격
        int n = (int)(fabs(sw) / (2.0 * GEAR_PI / 180.0)) + 1;
        if (n < 2)   n = 2;
        if (n > 720) n = 720;

        for (int k = 1; k <= n; ++k)
        {
            double a = a1 + sw * (double)k / (double)n;
            m_pts.push_back(GearPoint(s.ptC.x + s.dR * cos(a),
                                      s.ptC.y + s.dR * sin(a)));
        }
        m_pts[m_pts.size() - 1] = s.p2;     // 끝점 정확도 보정
    }
}

//--------------------------------------------------------------------
//  CPolyLine 출력
//--------------------------------------------------------------------
bool CInvGearBuilder::ToPolyLine(CPolyLine& pl, int col, int lay,
                                 BOOL bUseArc) const
{
    if (m_segs.empty()) return false;

    size_t i;

    if (!bUseArc)
    {
        //---- 전부 직선으로 -------------------------------------
        if (m_pts.size() < 3) return false;

        size_t n = m_pts.size();
        double dx = m_pts[n - 1].x - m_pts[0].x;
        double dy = m_pts[n - 1].y - m_pts[0].y;
        if (dx * dx + dy * dy < 1.0e-14) n--;      // 첫 점과 겹치는 끝점 제거

        for (i = 0; i < n; ++i)
        {
            size_t j = (i + 1) % n;
            pl.AddVertex(Gear_NewLine(m_pts[i], m_pts[j], col, lay));
        }
    }
    else
    {
        //---- 직선 + 원호 ---------------------------------------
        for (i = 0; i < m_segs.size(); ++i)
        {
            const GearSegment& s = m_segs[i];

            if (s.nType == GearSegment::SEG_LINE)
            {
                pl.AddVertex(Gear_NewLine(s.p1, s.p2, col, lay));
                continue;
            }

            double a1 = atan2(s.p1.y - s.ptC.y, s.p1.x - s.ptC.x);
            double a2 = atan2(s.p2.y - s.ptC.y, s.p2.x - s.ptC.x);

            double degS = NormAng(a1) * 180.0 / GEAR_PI;
            double degE = NormAng(a2) * 180.0 / GEAR_PI;

            pl.AddVertex(Gear_NewArc(s.ptC, s.dR, degS, degE, s.bCCW, col, lay));
        }
    }

    pl.SetColor(col);
    pl.SetLayer((short)lay);
    pl.SetClosed(TRUE);
    pl.SetCount();
    pl.SetRectAll();
    return true;
}

//--------------------------------------------------------------------
//  편의 함수
//--------------------------------------------------------------------
bool CInvGearBuilder::CreateGear(const InvGearSpec& spec, CPolyLine& pl,
                                 double cx, double cy,
                                 int col, int lay, CString* pErr)
{
    CInvGearBuilder bld;
    bld.SetSpec(spec);
    bld.SetCenter(cx, cy);

    CString err;
    if (!bld.Validate(err))
    {
        if (pErr) *pErr = err;
        return false;
    }
    if (!bld.Build())
    {
        if (pErr) *pErr = _T("치형 생성에 실패했습니다. 제원을 확인하십시오.");
        return false;
    }
    if (!bld.ToPolyLine(pl, col, lay))
    {
        if (pErr) *pErr = _T("폴리라인 변환에 실패했습니다.");
        return false;
    }
    return true;
}

//====================================================================
//  CInvGearCalc  -  걸치기 이두께 / 오버핀 치수
//
//  [ 기호 ]
//    rb     기초원 반경 = m*z*cos(a)/2
//    sigmaB 기초원에서의 "이홈" 반각
//             외치차 : PI/(2z) - 2x*tan(a)/z - inv(a)
//             내치차 : PI/(2z) + 2x*tan(a)/z + inv(a)
//           ( 형상 생성에 쓴 이두께 반각 psiB 와 sigmaB = PI/z - psiB 관계 )
//
//  [ 걸치기 ]
//    측정면은 기초원 접선이므로
//      W = rb * ( 2*sigmaB' + (k-1)*2PI/z )
//        = m*cos(a)*( PI*(k-0.5) + z*inv(a) ) + 2*x*m*sin(a)
//    (내치차는 이홈 k 개를 내측 마이크로미터로 측정 - 식은 동일)
//    접촉 반경 rM = sqrt( rb^2 + (W/2)^2 )
//
//  [ 오버핀 ]
//    핀 중심을 이홈 중심선 위 반경 R 에 두면 (cos p = rb/R)
//      외치차 : rho = rb*( inv(p) + sigmaB )   ->  inv(p) = rho/rb - sigmaB
//      내치차 : rho = rb*( sigmaB - inv(p) )   ->  inv(p) = sigmaB - rho/rb
//    짝수 잇수 : M = 2R +- dp
//    홀수 잇수 : M = 2R*cos(PI/(2z)) +- dp     ( + 외치차, - 내치차 )
//====================================================================

double CInvGearCalc::Inv(double a)
{
    return tan(a) - a;
}

//  역인볼류트 (Newton)
double CInvGearCalc::InvInv(double v)
{
    if (v <= 0.0) return 0.0;

    double p = pow(3.0 * v, 1.0 / 3.0);     // 초기값
    for (int i = 0; i < 60; ++i)
    {
        if (p > 1.5533) p = 1.5533;         // 89도 제한
        double t  = tan(p);
        double f  = t - p - v;
        double df = t * t;                  // d/dp (tan p - p) = tan^2 p
        if (df < 1.0e-12) break;
        double d = f / df;
        p -= d;
        if (fabs(d) < 1.0e-14) break;
    }
    return p;
}

bool CInvGearCalc::Basic(const InvGearSpec& s, double& m, double& z, double& al,
                         double& x, double& rb, double& sigmaB, bool& bInt)
{
    m = s.dModule;
    z = (double)s.nTeeth;
    al = s.dPressureAngle * GEAR_PI / 180.0;
    x = s.dShiftCoeff;
    bInt = (s.bInternalGear != 0);

    if (m <= 0.0 || s.nTeeth < 3 || al <= 0.0 || al >= GEAR_PI * 0.5) return false;

    rb = m * z * cos(al) * 0.5;
    if (rb <= 0.0) return false;

    double t = 2.0 * x * tan(al) / z;
    double iv = Inv(al);

    sigmaB = bInt ? (GEAR_PI / (2.0 * z) + t + iv)
                  : (GEAR_PI / (2.0 * z) - t - iv);
    return true;
}

//--------------------------------------------------------------------
//  걸치기 잇수 : 접촉점이 피치원에 가장 가까워지는 정수
//--------------------------------------------------------------------
int CInvGearCalc::SpanTeethNo(const InvGearSpec& s)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0;

    double k = z * al / GEAR_PI + 0.5 - 2.0 * x * tan(al) / GEAR_PI;

    int n = (int)(k + 0.5);
    if (n < 2) n = 2;
    if (n > s.nTeeth - 1) n = s.nTeeth - 1;
    return n;
}

double CInvGearCalc::SpanThickness(const InvGearSpec& s, int k)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;
    if (k < 1) return 0.0;

    return m * cos(al) * (GEAR_PI * ((double)k - 0.5) + z * Inv(al))
         + 2.0 * x * m * sin(al);
}

double CInvGearCalc::SpanContactR(const InvGearSpec& s, int k)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;

    double W = SpanThickness(s, k);
    if (W <= 0.0) return 0.0;

    return sqrt(rb * rb + 0.25 * W * W);
}

//  접촉점이 이끝원 / 이뿌리원(기초원) 사이에 있는가
bool CInvGearCalc::SpanIsValid(const InvGearSpec& s, int k)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return false;

    double rM = SpanContactR(s, k);
    if (rM <= rb) return false;

    double ra, rf;
    if (!bInt)
    {
        ra = (s.dAddendum > 0.0) ? s.dAddendum * 0.5 : m * z * 0.5 + m * (1.0 + x);
        rf = (s.dDedendum > 0.0) ? s.dDedendum * 0.5 : m * z * 0.5 - m * (1.0 + s.dClearance - x);
        return (rM < ra - 0.2 * m) && (rM > (rf > rb ? rf : rb));
    }
    ra = (s.dAddendum > 0.0) ? s.dAddendum * 0.5 : m * z * 0.5 - m * (1.0 + x);
    rf = (s.dDedendum > 0.0) ? s.dDedendum * 0.5 : m * z * 0.5 + m * (1.0 + s.dClearance + x);
    return (rM > (ra > rb ? ra : rb)) && (rM < rf - 0.2 * m);
}

double CInvGearCalc::ShiftFromSpan(const InvGearSpec& s, int k, double W)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;
    if (k < 1 || W <= 0.0) return 0.0;

    double W0 = m * cos(al) * (GEAR_PI * ((double)k - 0.5) + z * Inv(al));
    return (W - W0) / (2.0 * m * sin(al));
}

//--------------------------------------------------------------------
//  오버핀
//--------------------------------------------------------------------
//  핀이 피치원에서 접하는 지름 (표준 핀지름)
double CInvGearCalc::BestPinDiam(const InvGearSpec& s)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;

    double p, rho;
    if (!bInt)
    {
        p   = tan(al) + sb;
        rho = rb * (Inv(p) + sb);
    }
    else
    {
        p   = tan(al) - sb;
        if (p <= 0.0) return 0.0;
        rho = rb * (sb - Inv(p));
    }
    return (rho > 0.0) ? 2.0 * rho : 0.0;
}

double CInvGearCalc::PinCenterR(const InvGearSpec& s, double dp)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;
    if (dp <= 0.0) return 0.0;

    double rho = dp * 0.5;
    double ivp = bInt ? (sb - rho / rb) : (rho / rb - sb);
    if (ivp <= 0.0) return 0.0;             // 핀지름이 부적절

    double p = InvInv(ivp);
    double c = cos(p);
    if (c < 1.0e-9) return 0.0;

    return rb / c;
}

double CInvGearCalc::PinContactR(const InvGearSpec& s, double dp)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;

    double R = PinCenterR(s, dp);
    if (R <= 0.0) return 0.0;

    double p = acos(rb / R);
    double t = bInt ? (p + sb) : (p - sb);
    if (t <= 0.0) return 0.0;

    return rb * sqrt(1.0 + t * t);
}

double CInvGearCalc::OverPinDist(const InvGearSpec& s, double dp)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;

    double R = PinCenterR(s, dp);
    if (R <= 0.0) return 0.0;

    double d = 2.0 * R;
    if (s.nTeeth % 2) d *= cos(GEAR_PI / (2.0 * z));    // 홀수 잇수

    return bInt ? (d - dp) : (d + dp);
}

double CInvGearCalc::ShiftFromOverPin(const InvGearSpec& s, double dp, double M)
{
    double m, z, al, x, rb, sb; bool bInt;
    if (!Basic(s, m, z, al, x, rb, sb, bInt)) return 0.0;
    if (dp <= 0.0 || M <= 0.0) return 0.0;

    double d = bInt ? (M + dp) : (M - dp);
    if (s.nTeeth % 2)
    {
        double c = cos(GEAR_PI / (2.0 * z));
        if (c < 1.0e-9) return 0.0;
        d /= c;
    }

    double R = d * 0.5;
    if (R <= rb) return 0.0;

    double p   = acos(rb / R);
    double rho = dp * 0.5;

    //  sigmaB 를 역산한 뒤 전위계수로 환원
    double sB = bInt ? (rho / rb + Inv(p)) : (rho / rb - Inv(p));
    double t2 = 2.0 * tan(al);
    if (fabs(t2) < 1.0e-12) return 0.0;

    double base = GEAR_PI / (2.0 * z) + Inv(al);
    return bInt ? (z * (sB - base) / t2)
                : (z * (GEAR_PI / (2.0 * z) - Inv(al) - sB) / t2);
}
