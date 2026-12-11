#pragma once

//====================================================================
//  GearBuilder.h
//
//  인볼류트 기어 제원 계산 + 치형(도형) 생성 클래스
//  - 대화상자(CGearDlg)에서 UI/DDX 만 담당하고,
//    계산과 도형 생성은 전부 이 클래스가 담당한다.
//  - MFC 대화상자 없이도(배치 처리, 스크립트, 매크로) 단독 사용 가능.
//
//  ※ EMTIO_EXPORT 매크로는 GearDlg.h 와 동일하게
//     stdafx.h(또는 global.h) 가 먼저 include 되어 있어야 한다.
//====================================================================

class CPolyLine;
class CDPoint;

//--------------------------------------------------------------------
// 기어 제원 (입력 + 계산 결과)
//--------------------------------------------------------------------
struct InvGearSpec
{
    // ---- 입력 ----
    int    bExternalGear;   // 0 = 외접(외치차), 1 = 내접(내치차)  ※ 이름은 기존 호환 유지
    double dModule;         // 모듈
    int    nTeeth;          // 잇수
    double dPressureAngle;  // 압력각 (degree)
    double dClearance;      // 클리어런스 계수 (ck)
    double dShiftCoeff;     // 전위계수 (profile shift)
    double dRootFilletR;    // 이뿌리 필렛 반경
    int    nCurveSegments;  // 인볼류트 분할수 (3~100)

    // ---- 계산 결과 ----
    double dPitchDiam;      // 피치원 지름 (PCD)
    double dBaseDiam;       // 기초원 지름
    double dAddendum;       // 이끝원 지름
    double dDedendum;       // 이뿌리원 지름

    // ---- 걸치기 이두께 입력 ----
    double dSpanTeeth;      // 걸치기 잇수
    double dSpanThickness;  // 걸치기 이두께

    // ---- 오버핀 입력 ----
    double dOverPinDiam;    // 오버핀 지름
    double dOverPinDist;    // 오버핀 치수

    InvGearSpec()
        : bExternalGear(0)
        , dModule(0), nTeeth(0)
        , dPressureAngle(20.0), dClearance(0.25), dShiftCoeff(0)
        , dRootFilletR(0.3), nCurveSegments(10)
        , dPitchDiam(0), dBaseDiam(0), dAddendum(0), dDedendum(0)
        , dSpanTeeth(0), dSpanThickness(0)
        , dOverPinDiam(0), dOverPinDist(0)
    {}
};

//--------------------------------------------------------------------
// 인볼류트 기어 도형 생성기
//
//  [사용 예]
//      InvGearSpec spec;
//      spec.dModule        = 2.0;
//      spec.nTeeth         = 24;
//      spec.dPressureAngle = 20.0;
//
//      CGearBuilder gear(spec);
//      gear.SetPen(col, lay);
//      gear.SetCenter(100.0, 50.0);
//      gear.CalcAll(CGearBuilder::SHIFT_DIRECT);   // 제원 계산
//      if(!gear.Build(polyline))                   // 도형 생성
//          AfxMessageBox(gear.GetErrorMsg());
//      spec = gear.GetSpec();                      // 계산된 제원 회수
//--------------------------------------------------------------------
class EMTIO_EXPORT CGearBuilder
{
public:
    // 기어 종류 (InvGearSpec::bExternalGear 값)
    enum { GEAR_EXTERNAL = 0, GEAR_INTERNAL = 1 };

    // 전위계수 입력 방식 (대화상자 라디오와 동일 순서)
    enum { SHIFT_DIRECT = 0, SHIFT_SPAN = 1, SHIFT_OVERPIN = 2 };

    CGearBuilder();
    explicit CGearBuilder(const InvGearSpec& spec);
    virtual ~CGearBuilder();

    // ---------------- 설정 ----------------
    void  SetSpec(const InvGearSpec& spec);
    const InvGearSpec& GetSpec() const { return m_spec; }
    InvGearSpec&       GetSpec()       { return m_spec; }

    void  SetPen(int col, int lay) { m_col = col; m_lay = lay; }
    void  SetCenter(double x, double y) { m_dCenX = x; m_dCenY = y; }

    // ---------------- 제원 계산 ----------------
    void  CalcBasic();          // 피치원 / 기초원 지름
    void  CalcShiftBySpan();    // 걸치기 이두께 -> 전위계수
    void  CalcShiftByOverPin(); // 오버핀 치수   -> 전위계수
    void  CalcTipRoot();        // 이끝원 / 이뿌리원 지름
    void  CalcAll(int nShiftInput);  // SHIFT_xxx 방식으로 일괄 계산

    // 계산 결과 조회 (도형 생성 전 확인용)
    double GetBaseRadius()  const { return m_rg;  }
    double GetTipRadius()   const { return m_drk; }
    double GetRootRadius()  const { return m_drr; }

    // ---------------- 검증 / 도형 생성 ----------------
    BOOL  Validate(CString& strMsg);         // 제원 타당성 검사
    BOOL  Build(CPolyLine& poly);            // 전체 기어(전 잇수) 생성
    BOOL  BuildOneTooth(CPolyLine& poly);    // 1피치(치형 절반) 만 생성

    const CString& GetErrorMsg() const { return m_strError; }

    // ---------------- 인볼류트 함수 ----------------
    static double inv(double x);   // inv(a) = tan(a) - a
    static double invr(double x);  // 반경비(r/rb) 에 대한 인볼류트각

protected:
    void    PrepareRadius();      // spec -> m_rg / m_drk / m_drr
    void    ToothAngle();         // 치형 각도(m_dsigma, m_dChi ...) 계산
    BOOL    ExternalToothProfile(CPolyLine& poly);
    void    InternalToothProfile(CPolyLine& poly);
    void    AddMirror(CPolyLine& poly);   // 치형 절반 -> 대칭 복사
    void    AddRotate(CPolyLine& poly);   // 1피치 -> 전 잇수 회전 복사

    CDPoint InvoluteLine(CPolyLine& poly,
                         double inv_end_radius, double tip_radius,
                         double base_circle_radius, double half_tooth_tip_angle,
                         int inc_step, double startx, double starty);

    CDPoint InvoluteLineInternal(CPolyLine& poly,
                         double inv_end_radius, double tip_radius,
                         double base_circle_radius, double base_half_tooth_tip_angle,
                         int inc_step, double startx, double starty);

protected:
    InvGearSpec m_spec;

    int     m_col, m_lay;       // 색상 / 레이어
    double  m_dCenX, m_dCenY;   // 기어 중심
    CString m_strError;         // 마지막 오류 메시지

    // ---- 작업용 중간 계산값 ----
    double  m_dHelix;       // 비틀림각 (rad) - 평기어는 0
    double  m_dHelix_g;     // 기초원 상 비틀림각
    double  m_dalpha;       // 압력각 (rad)
    double  m_dAlpha_s;     // 정면 압력각
    double  m_rg;           // 기초원 반경
    double  m_drk;          // 이끝원 반경
    double  m_drr;          // 이뿌리원 반경
    double  m_dChi;         // 피치원 이홈 각
    double  m_dthetag;      // 내치차 피치원 이홈 각
    double  m_dsigma;       // 이홈 반각
    double  m_dS_thetag;    // 내치차 피치원 이두께 반각
    double  m_dtooth_half;  // 치두께 반각
};
