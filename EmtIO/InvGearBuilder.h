//////////////////////////////////////////////////////////////////////
//  InvGearBuilder.h
//
//  인볼류트 기어(외치차 / 내치차) 치형 생성 클래스
//
//   - CGearDlg 에서 입력받은 InvGearSpec 만으로 전체 치형을 생성한다.
//   - 생성 결과는 두 가지 형태로 얻을 수 있다.
//       1) Segments() : 직선 / 원호 요소 리스트 (정확한 형상, CLine/CArc 변환용)
//       2) Points()   : 조밀 점열 (폴리라인 정점용)
//   - mydraw(CPolyLine) 의존 코드는 InvGearBuilder.cpp 상단의
//     "CPolyLine 어댑터" 한 곳에만 존재한다.
//
//  VS2010 / C++03 / MFC / CP949
//////////////////////////////////////////////////////////////////////
#pragma once

#include <vector>

#ifndef EMTIO_EXPORT
#define EMTIO_EXPORT
#endif

#pragma warning(push)
#pragma warning(disable:4251)   // std::vector DLL export 경고

class CPolyLine;

//====================================================================
//  기어 제원  (CGearDlg::OnOK() 에서 채워서 전달)
//
//  ※ 기존 GearDlg.h 안의 struct InvGearSpec 정의는 삭제하고
//     #include "InvGearBuilder.h" 로 교체하십시오.
//     (기존 정의는 생성자에서 존재하지 않는 멤버 bExternalGear 를
//      초기화하고 있어 그대로는 컴파일되지 않습니다.)
//====================================================================
struct InvGearSpec
{
    int    bInternalGear;   // 0 = 외치차(External), 1 = 내치차(Internal)
    double dModule;         // 모듈 m
    int    nTeeth;          // 잇수 z
    double dPressureAngle;  // 압력각 [deg]
    double dClearance;      // 클리어런스 계수 ck
    double dShiftCoeff;     // 전위계수 x
    double dRootFilletR;    // 이뿌리 필렛 반경 [mm]
    int    nCurveSegments;  // 인볼류트 곡선 분할수 (3~100)

    // 계산값 : 0 이면 Builder 가 자동 계산한다
    double dPitchDiam;      // 피치원 지름
    double dBaseDiam;       // 기초원 지름
    double dAddendum;       // 이끝원 지름
    double dDedendum;       // 이뿌리원 지름

    // 걸치기 이두께 입력 (형상 생성에는 사용하지 않음)
    double dSpanTeeth;
    double dSpanThickness;

    // 오버핀 입력 (형상 생성에는 사용하지 않음)
    double dOverPinDiam;
    double dOverPinDist;

    InvGearSpec()
        : bInternalGear(0)
        , dModule(0), nTeeth(0)
        , dPressureAngle(20.0), dClearance(0.25), dShiftCoeff(0)
        , dRootFilletR(0.3), nCurveSegments(10)
        , dPitchDiam(0), dBaseDiam(0), dAddendum(0), dDedendum(0)
        , dSpanTeeth(0), dSpanThickness(0)
        , dOverPinDiam(0), dOverPinDist(0)
    {}
};

//--------------------------------------------------------------------
//  2D 점
//--------------------------------------------------------------------
struct GearPoint
{
    double x, y;
    GearPoint() : x(0), y(0) {}
    GearPoint(double _x, double _y) : x(_x), y(_y) {}
};

//--------------------------------------------------------------------
//  형상 요소 (직선 또는 원호)
//--------------------------------------------------------------------
struct GearSegment
{
    enum SegType { SEG_LINE = 0, SEG_ARC = 1 };

    int       nType;    // SEG_LINE / SEG_ARC
    GearPoint p1;       // 시작점
    GearPoint p2;       // 끝점
    GearPoint ptC;      // 원호 중심 (SEG_ARC)
    double    dR;       // 원호 반경 (SEG_ARC)
    bool      bCCW;     // 원호 진행방향 (반시계 = true)

    GearSegment() : nType(SEG_LINE), dR(0), bCCW(true) {}
};

//====================================================================
//  CInvGearBuilder
//====================================================================
class EMTIO_EXPORT CInvGearBuilder
{
public:
    CInvGearBuilder();
    ~CInvGearBuilder();

    //---- 입력 --------------------------------------------------
    void  SetSpec(const InvGearSpec& spec);
    const InvGearSpec& GetSpec() const { return m_spec; }

    void  SetCenter(double cx, double cy) { m_dCx = cx; m_dCy = cy; }
    void  SetRotationDeg(double deg)      { m_dRotDeg = deg; }
    void  SetClockwise(bool bCW)          { m_bCW = bCW; }   // 진행방향 반전

    //---- 검증 / 생성 -------------------------------------------
    bool  Validate(CString& strErr) const;   // 제원 유효성 검사
    bool  Build();                           // 전체 치형 생성

    //---- 결과 --------------------------------------------------
    const std::vector<GearSegment>& Segments() const { return m_segs; }
    const std::vector<GearPoint>&   Points()   const { return m_pts; }

    //  결과를 CPolyLine 으로.
    //   bUseArc = TRUE  : 원호 구간(이끝/이뿌리/필렛)을 CArc 로 생성
    //   bUseArc = FALSE : 전부 CLine 으로 생성
    bool  ToPolyLine(CPolyLine& pl, int col = 0, int lay = 0,
                     BOOL bUseArc = TRUE) const;

    //---- 참고 치수 (Build 이후 유효) ---------------------------
    double PitchR()  const { return m_rp; }   // 피치원 반경
    double BaseR()   const { return m_rb; }   // 기초원 반경
    double TipR()    const { return m_ra; }   // 이끝원 반경
    double RootR()   const { return m_rf; }   // 이뿌리원 반경
    double FilletR() const { return m_rho; }  // 실제 적용된 필렛 R

    //---- 편의 함수 ---------------------------------------------
    //  제원 -> CPolyLine 한 번에 (실패 시 false, pErr 에 사유)
    static bool CreateGear(const InvGearSpec& spec, CPolyLine& pl,
                           double cx = 0.0, double cy = 0.0,
                           int col = 0, int lay = 0,
                           CString* pErr = NULL);

private:
    bool   Prepare();                                   // 기본 치수 계산
    bool   BuildHalfFlank(std::vector<GearSegment>& s);  // 이 한쪽 면(+측)
    bool   SolveFillet(double& rTan, GearPoint& ptC) const;
    double FilletFunc(double r, double dTarget, GearPoint* pC) const;

    double FlankAng(double r) const;                    // 반경 r 에서 치면 각도
    GearPoint FlankPt(double r) const;

    void   AddLine(std::vector<GearSegment>& s,
                   const GearPoint& a, const GearPoint& b) const;
    void   AddArc (std::vector<GearSegment>& s, const GearPoint& c, double r,
                   const GearPoint& a, const GearPoint& b, bool bCCW) const;
    void   AddInvolute(std::vector<GearSegment>& s, double r1, double r2) const;

    void   MakePoints();

private:
    InvGearSpec m_spec;

    double m_dCx, m_dCy;    // 중심
    double m_dRotDeg;       // 전체 회전
    bool   m_bCW;           // 진행방향

    // 계산값
    bool   m_bInt;          // 내치차 여부
    int    m_z;
    int    m_nSeg;
    double m_alpha;         // 압력각 [rad]
    double m_rp, m_rb, m_ra, m_rf;
    double m_psiB;          // 기초원에서의 이두께 반각
    double m_rho;           // 필렛 반경 (자동 축소 적용값)
    double m_aRoot;         // 이뿌리 접점 각도 (+측)

    std::vector<GearSegment> m_segs;
    std::vector<GearPoint>   m_pts;
};

//====================================================================
//  CInvGearCalc
//    걸치기 이두께 / 오버핀 치수 계산 (형상과 동일한 각도 정의 사용)
//
//    모든 함수는 InvGearSpec 의
//      dModule, nTeeth, dPressureAngle, dShiftCoeff, bInternalGear
//    만 사용한다. 계산 불가 시 0 을 반환.
//====================================================================
class EMTIO_EXPORT CInvGearCalc
{
public:
    static double Inv(double a);            // 인볼류트 함수  inv(a) = tan a - a
    static double InvInv(double v);         // 역인볼류트 (수치해)

    //---- 걸치기 (base tangent) ---------------------------------
    static int    SpanTeethNo (const InvGearSpec& s);              // 걸치기 잇수 k
    static double SpanThickness(const InvGearSpec& s, int k);      // 걸치기 이두께 W
    static double SpanContactR(const InvGearSpec& s, int k);       // 측정면 접촉 반경
    static bool   SpanIsValid (const InvGearSpec& s, int k);       // 접촉점이 유효 구간인지
    static double ShiftFromSpan(const InvGearSpec& s, int k, double W);  // W -> 전위계수

    //---- 오버핀 (over pin / between pin) -----------------------
    static double BestPinDiam  (const InvGearSpec& s);             // 피치원 접촉 핀지름
    static double PinCenterR   (const InvGearSpec& s, double dp);  // 핀 중심 반경
    static double PinContactR  (const InvGearSpec& s, double dp);  // 핀 접촉 반경
    static double OverPinDist  (const InvGearSpec& s, double dp);  // 오버핀 치수 M
    static double ShiftFromOverPin(const InvGearSpec& s, double dp, double M);

private:
    static bool   Basic(const InvGearSpec& s, double& m, double& z, double& al,
                        double& x, double& rb, double& sigmaB, bool& bInt);
};

#pragma warning(pop)
