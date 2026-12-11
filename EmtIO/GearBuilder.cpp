//====================================================================
//  GearBuilder.cpp : 인볼류트 기어 제원 계산 + 치형 생성
//
//  치형 계산식은 기존 CGearDlg 의 검증된 코드를 그대로 이식하고,
//  Center_X / Center_Y 매크로만 m_dCenX / m_dCenY 로 바꿔
//  임의 위치에 기어를 생성할 수 있게 하였다.
//====================================================================

#include "stdafx.h"
#include "../mydraw/polyline.h"
#include "../mydraw/line.h"
#include "../mydraw/arc.h"

#include "GearBuilder.h"
#include "global.h"

#define DIG_MODI 3

//====================================================================
//  생성 / 소멸
//====================================================================
CGearBuilder::CGearBuilder()
{
    m_col = 0;  m_lay = 0;
    m_dCenX = 0.0; m_dCenY = 0.0;

    m_dHelix = m_dHelix_g = 0.0;
    m_dalpha = m_dAlpha_s = 0.0;
    m_rg = m_drk = m_drr = 0.0;
    m_dChi = m_dthetag = m_dsigma = m_dS_thetag = m_dtooth_half = 0.0;
}

CGearBuilder::CGearBuilder(const InvGearSpec& spec)
{
    m_col = 0;  m_lay = 0;
    m_dCenX = 0.0; m_dCenY = 0.0;

    m_dHelix = m_dHelix_g = 0.0;
    m_dalpha = m_dAlpha_s = 0.0;
    m_rg = m_drk = m_drr = 0.0;
    m_dChi = m_dthetag = m_dsigma = m_dS_thetag = m_dtooth_half = 0.0;

    m_spec = spec;
}

CGearBuilder::~CGearBuilder()
{
}

void CGearBuilder::SetSpec(const InvGearSpec& spec)
{
    m_spec = spec;
}

//====================================================================
//  인볼류트 함수
//====================================================================
double CGearBuilder::inv(double x)
{
    return (tan(x) - x);
}

double CGearBuilder::invr(double x)
{
    if(x <= 1.0)  return 0.0;       // 기초원 안쪽은 인볼류트가 없다
    double co = acos(1. / x);
    return inv(co);
}

//====================================================================
//  제원 계산
//====================================================================

// 피치원 / 기초원 지름
void CGearBuilder::CalcBasic()
{
    m_dHelix   = 0.;                                    // 평기어
    m_dalpha   = m_spec.dPressureAngle * PI / 180.;
    m_dAlpha_s = atan(tan(m_dalpha) / cos(m_dHelix));
    m_dHelix_g = atan(tan(m_dHelix) / cos(m_dAlpha_s));

    m_spec.dPitchDiam = (m_spec.dModule * m_spec.nTeeth) / cos(m_dHelix);
    m_spec.dBaseDiam  = (m_spec.dModule * m_spec.nTeeth)
                        * cos(m_dalpha) / cos(m_dHelix_g);
    m_spec.dBaseDiam  = ROUNDING(m_spec.dBaseDiam, 3);

    m_rg = m_spec.dBaseDiam / 2.;
}

// 이끝원 / 이뿌리원 지름  (구 root_cir)
void CGearBuilder::CalcTipRoot()
{
    if(m_spec.bExternalGear == GEAR_EXTERNAL)
    {
        m_spec.dAddendum = (m_spec.dPitchDiam / 2.0
                            + (m_spec.dShiftCoeff + 1.0) * m_spec.dModule) * 2.0;
        m_spec.dDedendum = m_spec.dModule * (m_spec.nTeeth / cos(m_dHelix)
                            + 2.0 * m_spec.dShiftCoeff - 2.0 - 2.0 * m_spec.dClearance);
    }
    else
    {
        m_spec.dAddendum = (m_spec.dPitchDiam / 2.0
                            - (m_spec.dShiftCoeff + 1.0) * m_spec.dModule) * 2.0;
        m_spec.dDedendum = m_spec.dModule * (m_spec.nTeeth / cos(m_dHelix)
                            + 2.0 * m_spec.dShiftCoeff + 2.0 + 2.0 * m_spec.dClearance);
    }

    m_drk = m_spec.dAddendum / 2.;
    m_drr = m_spec.dDedendum / 2.;
}

// 걸치기 이두께 -> 전위계수   (구 Base_Tangent)
void CGearBuilder::CalcShiftBySpan()
{
    int zm = (int)(m_spec.nTeeth * m_spec.dPressureAngle / 180.0
                   + tan(m_dAlpha_s) * pow(tan(m_dHelix_g), 2) / PI + 0.5);

    double sm = (m_spec.nTeeth * inv(m_dAlpha_s) + PI * (zm - 0.5))
                * m_spec.dModule * cos(m_dalpha);

    double sm_modi = (m_spec.dSpanTeeth - zm) * PI * m_spec.dModule * cos(m_dalpha);

    m_spec.dShiftCoeff = (m_spec.dSpanThickness - sm - sm_modi)
                         / (2.0 * m_spec.dModule * sin(m_dalpha));
    m_spec.dShiftCoeff = ROUNDING(m_spec.dShiftCoeff, DIG_MODI);
}

// 오버핀 치수 -> 전위계수   (구 Over_pin)
void CGearBuilder::CalcShiftByOverPin()
{
    double phi;

    if(m_spec.bExternalGear == GEAR_EXTERNAL)
    {
        if((m_spec.nTeeth % 2) == 0)
            phi = acos(m_spec.dBaseDiam / (m_spec.dOverPinDist - m_spec.dOverPinDiam));
        else
            phi = acos(m_spec.dBaseDiam * cos(0.5 * PI / m_spec.nTeeth)
                       / (m_spec.dOverPinDist - m_spec.dOverPinDiam));

        m_spec.dShiftCoeff = (inv(phi) - inv(m_dAlpha_s)
                              + PI / (2 * m_spec.nTeeth)
                              - m_spec.dOverPinDiam
                                / (m_spec.nTeeth * m_spec.dModule * cos(m_dalpha)))
                             * m_spec.nTeeth / (2.0 * tan(m_dalpha));
    }
    else
    {
        if((m_spec.nTeeth % 2) == 0)
            phi = acos(m_spec.dBaseDiam / (m_spec.dOverPinDist + m_spec.dOverPinDiam));
        else
            phi = acos(m_spec.dBaseDiam * cos(0.5 * PI / m_spec.nTeeth)
                       / (m_spec.dOverPinDist + m_spec.dOverPinDiam));

        m_spec.dShiftCoeff = -(inv(phi) - inv(m_dAlpha_s)
                               + PI / (2 * m_spec.nTeeth)
                               + m_spec.dOverPinDiam
                                 / (m_spec.nTeeth * m_spec.dModule * cos(m_dalpha)))
                              * m_spec.nTeeth / (2.0 * tan(m_dalpha));
    }

    m_spec.dShiftCoeff = ROUNDING(m_spec.dShiftCoeff, DIG_MODI);
}

// 일괄 계산
void CGearBuilder::CalcAll(int nShiftInput)
{
    CalcBasic();

    if(nShiftInput == SHIFT_SPAN)         CalcShiftBySpan();
    else if(nShiftInput == SHIFT_OVERPIN) CalcShiftByOverPin();

    CalcTipRoot();
}

//====================================================================
//  검증
//====================================================================
BOOL CGearBuilder::Validate(CString& strMsg)
{
    strMsg.Empty();

    if(m_spec.dModule <= 0.)
    {
        strMsg = _T("Invalid module.");
        m_strError = strMsg;  return FALSE;
    }
    if(m_spec.nTeeth < 3)
    {
        strMsg = _T("Invalid tooth number.");
        m_strError = strMsg;  return FALSE;
    }
    if(m_spec.nCurveSegments < 3)   m_spec.nCurveSegments = 3;
    if(m_spec.nCurveSegments > 100) m_spec.nCurveSegments = 100;
    if(m_spec.dRootFilletR < 0.)    m_spec.dRootFilletR = 0.;

    PrepareRadius();

    if(m_spec.bExternalGear == GEAR_EXTERNAL)
    {
        if((m_drk - m_rg) < 0.05)
        {
            strMsg = _T("Too large addendum diameter.");
            m_strError = strMsg;  return FALSE;
        }
        if(m_drr >= m_drk)
        {
            strMsg = _T("Invalid root diameter.");
            m_strError = strMsg;  return FALSE;
        }
        if(m_spec.dRootFilletR >= (m_drk - m_drr))
        {
            strMsg = _T("Too large fillet radius.");
            m_strError = strMsg;  return FALSE;
        }
    }
    else
    {
        if((m_rg - m_drk) < 0.05)
        {
            strMsg = _T("Too large addendum diameter.");
            m_strError = strMsg;  return FALSE;
        }
        if(m_drr <= m_drk)
        {
            strMsg = _T("Invalid root diameter.");
            m_strError = strMsg;  return FALSE;
        }
        if(m_spec.dRootFilletR >= (m_drr - m_drk))
        {
            strMsg = _T("Too large fillet radius.");
            m_strError = strMsg;  return FALSE;
        }
    }
    return TRUE;
}

//====================================================================
//  도형 생성
//====================================================================
void CGearBuilder::PrepareRadius()
{
    CalcBasic();

    // 이끝원 / 이뿌리원이 아직 계산되지 않았으면 표준 제원으로 자동 계산
    if(m_spec.dAddendum <= 0. || m_spec.dDedendum <= 0.)
        CalcTipRoot();

    m_rg  = m_spec.dBaseDiam  / 2.;
    m_drk = m_spec.dAddendum  / 2.;
    m_drr = m_spec.dDedendum  / 2.;
}

// 치형 각도 계산 (구 tooth_angle)
void CGearBuilder::ToothAngle()
{
    if(m_spec.bExternalGear == GEAR_EXTERNAL)
    {
        m_dChi = ((PI - 4.0 * m_spec.dShiftCoeff * tan(m_dAlpha_s)) / m_spec.nTeeth)
                 - 2.0 * inv(m_dAlpha_s);                    // 피치원 이홈 각
        m_dsigma      = PI / m_spec.nTeeth - m_dChi / 2.0 - invr(m_drk / m_rg);
        m_dtooth_half = m_dsigma + invr(m_drk / m_rg);
    }
    else
    {
        m_dthetag   = (PI + 4.0 * m_spec.dShiftCoeff * tan(m_dAlpha_s)) / m_spec.nTeeth
                      + 2.0 * inv(m_dAlpha_s);               // 피치원 이홈 각
        m_dsigma    = m_dthetag / 2. - invr(m_drr / m_rg);   // 이뿌리원 이홈 반각
        m_dS_thetag = (2. * PI / m_spec.nTeeth - m_dthetag) / 2.;
    }
}

BOOL CGearBuilder::BuildOneTooth(CPolyLine& poly)
{
    CString strMsg;
    if(!Validate(strMsg))
        return FALSE;

    ToothAngle();

    if(m_spec.bExternalGear == GEAR_EXTERNAL)
        return ExternalToothProfile(poly);

    InternalToothProfile(poly);
    return TRUE;
}

BOOL CGearBuilder::Build(CPolyLine& poly)
{
    if(!BuildOneTooth(poly))
        return FALSE;

    AddMirror(poly);
    AddRotate(poly);
    return TRUE;
}

//--------------------------------------------------------------------
//  외치차 치형 (구 external_gear_pf)
//--------------------------------------------------------------------
BOOL CGearBuilder::ExternalToothProfile(CPolyLine& poly)
{
    double rrfr, root_fillet_start_radius, rs, theta_fillet;
    double theta_f_start;
    double xp1, yp1, xp2, yp2, fillet_centerx, fillet_centery, rad;
    CDPoint pt1, ptCen;
    CLine* pLine;
    CArc * pArcAdd, * pArcFillet, * pArcRoot;
    CDPoint ptBase = CDPoint(m_dCenX, m_dCenY);

    xp1 = m_dCenX - m_drk * sin(m_dsigma);
    xp2 = m_dCenX + m_drk * sin(m_dsigma);
    yp1 = m_dCenY + m_drk * cos(m_dsigma);
    yp2 = m_dCenY + m_drk * cos(m_dsigma);

    // [1] 이끝원 호
    rad = ptBase.Length(CDPoint(xp2, yp2));
    pArcAdd = new CArc(m_col, m_lay, ptBase, rad, CDPoint(xp1, yp1), CDPoint(xp2, yp2), 0);
    poly.AddVertex(pArcAdd);

    rrfr         = m_drr + m_spec.dRootFilletR;
    theta_fillet = asin(m_spec.dRootFilletR / rrfr);
    root_fillet_start_radius = rrfr * cos(theta_fillet);

    if(root_fillet_start_radius <= m_rg)   // 필렛 시작점이 기초원 안쪽
    {
        // [2] 인볼류트 (이끝원 -> 기초원)
        pt1 = InvoluteLine(poly, m_rg, m_drk, m_rg, m_dsigma,
                           m_spec.nCurveSegments, xp2, yp2);

        theta_fillet  = asin(m_spec.dRootFilletR / rrfr);
        theta_f_start = m_dsigma + invr(m_drk / m_rg);
        xp2 = m_dCenX + rrfr * cos(theta_fillet) * sin(theta_f_start);
        yp2 = m_dCenY + rrfr * cos(theta_fillet) * cos(theta_f_start);

        // [3] 기초원 아래 직선 구간
        if(root_fillet_start_radius < m_rg)
        {
            pLine = new CLine(m_col, m_lay, pt1, CDPoint(xp2, yp2));
            poly.AddVertex(pLine);
        }

        pt1.x = xp2; pt1.y = yp2;
        fillet_centerx = m_dCenX + rrfr  * sin(theta_f_start + theta_fillet);
        fillet_centery = m_dCenY + rrfr  * cos(theta_f_start + theta_fillet);
        xp2            = m_dCenX + m_drr * sin(theta_f_start + theta_fillet);
        yp2            = m_dCenY + m_drr * cos(theta_f_start + theta_fillet);

        // [4] 이뿌리 필렛
        if(theta_fillet > 0.)
        {
            rad = CDPoint(fillet_centerx, fillet_centery).Length(pt1);
            pArcFillet = new CArc(m_col, m_lay, CDPoint(fillet_centerx, fillet_centery),
                                  rad, pt1, CDPoint(xp2, yp2), 1);
            poly.AddVertex(pArcFillet);
        }

        // [5] 이뿌리원 호
        pt1.x = xp2; pt1.y = yp2;
        rad = ptBase.Length(pt1);
        xp2 = m_dCenX + m_drr * sin(2. * PI / m_spec.nTeeth - theta_f_start - theta_fillet);
        yp2 = m_dCenY + m_drr * cos(2. * PI / m_spec.nTeeth - theta_f_start - theta_fillet);
        pArcRoot = new CArc(m_col, m_lay, ptBase, rad, pt1, CDPoint(xp2, yp2), 0);
        poly.AddVertex(pArcRoot);
    }
    else                                   // 필렛 시작점이 기초원 바깥
    {
        rs = sqrt(pow((sqrt(rrfr * rrfr - m_rg * m_rg) - m_spec.dRootFilletR), 2)
                  + m_rg * m_rg);

        pt1 = InvoluteLine(poly, rs, m_drk, m_rg, m_dsigma,
                           m_spec.nCurveSegments, xp2, yp2);

        theta_f_start = m_dsigma + invr(m_drk / m_rg) - invr(rs / m_rg);
        theta_fillet  = acos((rs * rs + rrfr * rrfr
                              - m_spec.dRootFilletR * m_spec.dRootFilletR)
                             / (2 * rs * rrfr));

        fillet_centerx = m_dCenX + rrfr  * sin(theta_f_start + theta_fillet);
        fillet_centery = m_dCenY + rrfr  * cos(theta_f_start + theta_fillet);
        xp2            = m_dCenX + m_drr * sin(theta_f_start + theta_fillet);
        yp2            = m_dCenY + m_drr * cos(theta_f_start + theta_fillet);

        if(theta_fillet > 0.)
        {
            g_GetCen_3Point(fillet_centerx, fillet_centery, pt1.x, pt1.y,
                            xp2, yp2, ptCen.x, ptCen.y, rad);
            pArcFillet = new CArc(m_col, m_lay, ptBase, rad, CDPoint(xp2, yp2),
                                  CDPoint(fillet_centerx, fillet_centery), 0);
            poly.AddVertex(pArcFillet);
        }

        pt1.x = xp2; pt1.y = yp2;
        rad = ptBase.Length(pt1);
        xp2 = m_dCenX + m_drr * sin(2. * PI / m_spec.nTeeth - theta_f_start - theta_fillet);
        yp2 = m_dCenY + m_drr * cos(2. * PI / m_spec.nTeeth - theta_f_start - theta_fillet);
        pArcRoot = new CArc(m_col, m_lay, ptBase, rad, pt1, CDPoint(xp2, yp2), 0);
        poly.AddVertex(pArcRoot);
    }
    return TRUE;
}

//--------------------------------------------------------------------
//  내치차 치형 (구 internal_gear_pf)
//--------------------------------------------------------------------
void CGearBuilder::InternalToothProfile(CPolyLine& poly)
{
    double rrfr, rs, theta_fillet;
    double theta_f_start, rad;
    double xp1, yp1, xp2, yp2, fillet_centerx, fillet_centery, half_tip_angle;
    CArc*   pArc;

		CDPoint pt1;
    CDPoint ptBase = CDPoint(m_dCenX, m_dCenY);

    // 이끝원에서의 치두께 반각
    half_tip_angle = m_dS_thetag + invr(m_drk / m_rg);

    xp1 = m_dCenX - m_drk * sin(half_tip_angle);
    xp2 = m_dCenX + m_drk * sin(half_tip_angle);
    yp1 = m_dCenY + m_drk * cos(half_tip_angle);
    yp2 = m_dCenY + m_drk * cos(half_tip_angle);
    rad = ptBase.Length(CDPoint(xp2, yp2));

    // [1] 이끝호 : xp1 -> xp2 (CCW, 짧은 호)
    pArc = new CArc(m_col, m_lay, ptBase, rad, CDPoint(xp1, yp1), CDPoint(xp2, yp2));
    poly.AddVertex(pArc);

    rrfr = m_drr - m_spec.dRootFilletR;      // 필렛 중심의 원점 거리
    rs   = sqrt(pow((sqrt(rrfr * rrfr - m_rg * m_rg) + m_spec.dRootFilletR), 2)
                + m_rg * m_rg);

    // [2] 인볼류트 : 이끝원 -> rs
    pt1 = InvoluteLineInternal(poly, rs, m_drk, m_rg, m_dS_thetag,
                               m_spec.nCurveSegments, xp2, yp2);

    theta_f_start = m_dS_thetag + invr(rs / m_rg);
    theta_fillet  = acos((rs * rs + rrfr * rrfr
                          - m_spec.dRootFilletR * m_spec.dRootFilletR)
                         / (2. * rs * rrfr));

    // 필렛이 인접 이를 침범하면 필렛 없이 직선 연결
    if(theta_f_start + theta_fillet >= PI / m_spec.nTeeth)
    {
        xp2 = m_dCenX + m_drr * sin(theta_f_start);
        yp2 = m_dCenY + m_drr * cos(theta_f_start);
        CLine* pLine = new CLine(m_col, m_lay, pt1, CDPoint(xp2, yp2));
        poly.AddVertex(pLine);

        pt1.x = xp2; pt1.y = yp2;
        xp2 = m_dCenX + m_drr * sin(2. * PI / m_spec.nTeeth - theta_f_start);
        yp2 = m_dCenY + m_drr * cos(2. * PI / m_spec.nTeeth - theta_f_start);
        rad = ptBase.Length(pt1);
        pArc = new CArc(m_col, m_lay, ptBase, rad, pt1, CDPoint(xp2, yp2));
        poly.AddVertex(pArc);   // Root
        return;
    }

    // [3] 필렛 원호 (dir = 1 : CW)
    fillet_centerx = m_dCenX + rrfr  * sin(theta_f_start + theta_fillet);
    fillet_centery = m_dCenY + rrfr  * cos(theta_f_start + theta_fillet);
    xp2            = m_dCenX + m_drr * sin(theta_f_start + theta_fillet);
    yp2            = m_dCenY + m_drr * cos(theta_f_start + theta_fillet);
    rad = pt1.Length(CDPoint(fillet_centerx, fillet_centery));
    pArc = new CArc(m_col, m_lay, CDPoint(fillet_centerx, fillet_centery),
                    rad, pt1, CDPoint(xp2, yp2), 1);
    poly.AddVertex(pArc);   // Fillet

    // [4] 이뿌리호
    pt1.x = xp2; pt1.y = yp2;
    xp2 = m_dCenX + m_drr * sin(2. * PI / m_spec.nTeeth - theta_f_start - theta_fillet);
    yp2 = m_dCenY + m_drr * cos(2. * PI / m_spec.nTeeth - theta_f_start - theta_fillet);
    rad = ptBase.Length(pt1);
    pArc = new CArc(m_col, m_lay, ptBase, rad, pt1, CDPoint(xp2, yp2));
    poly.AddVertex(pArc);   // Root
}

//--------------------------------------------------------------------
//  외치차 인볼류트 곡선 (구 involute_line)
//--------------------------------------------------------------------
CDPoint CGearBuilder::InvoluteLine(CPolyLine& poly,
                                   double inv_end_radius, double tip_radius,
                                   double base_circle_radius, double half_tooth_tip_angle,
                                   int inc_step, double startx, double starty)
{
    int    i;
    double delta_r, rp, theta_p, rad;
    CArc*  pArc;
    CDPoint ptCen, pt1, pt2, pt3;

    delta_r = (tip_radius - inv_end_radius) / inc_step;

    pt1.x = startx;
    pt1.y = starty;

    rp = tip_radius - delta_r * 1;
    theta_p = half_tooth_tip_angle + invr(tip_radius / base_circle_radius)
              - invr(rp / base_circle_radius);
    pt2.x = m_dCenX + rp * sin(theta_p);
    pt2.y = m_dCenY + rp * cos(theta_p);

    rp = tip_radius - delta_r * 2;
    theta_p = half_tooth_tip_angle + invr(tip_radius / base_circle_radius)
              - invr(rp / base_circle_radius);
    pt3.x = m_dCenX + rp * sin(theta_p);
    pt3.y = m_dCenY + rp * cos(theta_p);

    g_GetCen_3Point(pt1.x, pt1.y, pt2.x, pt2.y, pt3.x, pt3.y, ptCen.x, ptCen.y, rad);

    for(i = 1; i <= inc_step; i++)
    {
        rp = tip_radius - delta_r * i;
        theta_p = half_tooth_tip_angle + invr(tip_radius / base_circle_radius)
                  - invr(rp / base_circle_radius);
        pt2.x = m_dCenX + rp * sin(theta_p);
        pt2.y = m_dCenY + rp * cos(theta_p);

        pt3 = pt2.Mirror(ptCen, pt1);
        g_GetCen_3Point(pt1.x, pt1.y, pt2.x, pt2.y, pt3.x, pt3.y, ptCen.x, ptCen.y, rad);

        pArc = new CArc(m_col, m_lay, ptCen, rad, pt1, pt2, 0);
        poly.AddVertex(pArc);

        pt1 = pt2;
    }
    return pt2;
}

//--------------------------------------------------------------------
//  내치차 인볼류트 곡선 (구 involute_line_internal)
//--------------------------------------------------------------------
CDPoint CGearBuilder::InvoluteLineInternal(CPolyLine& poly,
                                   double inv_end_radius, double tip_radius,
                                   double base_circle_radius, double base_half_tooth_tip_angle,
                                   int inc_step, double startx, double starty)
{
    int    i;
    double delta_r, rp, theta_p, rad;
    CDPoint pt1, pt2, pt3, ptCen;

    delta_r = (inv_end_radius - tip_radius) / inc_step;

    // 초기 3점 (rs 에서 시작)
    rp = tip_radius + delta_r * inc_step;
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt1.x = m_dCenX + rp * sin(theta_p);
    pt1.y = m_dCenY + rp * cos(theta_p);

    rp = tip_radius + delta_r * (inc_step - 1);
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt2.x = m_dCenX + rp * sin(theta_p);
    pt2.y = m_dCenY + rp * cos(theta_p);

    rp = tip_radius + delta_r * (inc_step - 2);
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt3.x = m_dCenX + rp * sin(theta_p);
    pt3.y = m_dCenY + rp * cos(theta_p);

    g_GetCen_3Point(pt1.x, pt1.y, pt2.x, pt2.y, pt3.x, pt3.y, ptCen.x, ptCen.y, rad);

    CLine* pLine = NULL;

    for(i = inc_step - 1; i >= 0; i--)
    {
        rp = tip_radius + delta_r * i;
        theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
        pt2.x = m_dCenX + rp * sin(theta_p);
        pt2.y = m_dCenY + rp * cos(theta_p);

        if(i == 0)
        {   // 마지막 점은 이끝호 끝점에 정확히 맞춘다
            pt2.x = startx;
            pt2.y = starty;
        }

        pt3 = pt2.Mirror(ptCen, pt1);
        g_GetCen_3Point(pt1.x, pt1.y, pt2.x, pt2.y, pt3.x, pt3.y, ptCen.x, ptCen.y, rad);

        pLine = new CLine(m_col, m_lay, pt1, pt2);
        poly.AddVertex(pLine);

        pt1 = pt2;
    }

    // 반환 : rs 위의 점 (필렛 시작점)
    rp = tip_radius + delta_r * inc_step;
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt1.x = m_dCenX + rp * sin(theta_p);
    pt1.y = m_dCenY + rp * cos(theta_p);
    return pt1;
}

//--------------------------------------------------------------------
//  치형 절반 -> 대칭 복사 (구 AddMirror)
//--------------------------------------------------------------------
void CGearBuilder::AddMirror(CPolyLine& poly)
{
    poly.Reverse();

    CDraw *pFirst, *pTail, *pNew;
    pFirst = poly.GetHead();
    pTail  = poly.GetTail();
    pTail  = pTail->m_pPre;

    while(pFirst != pTail)
    {
        pNew = pTail->CreateEle();
        pNew->Mirror(CDPoint(m_dCenX, m_dCenY), CDPoint(m_dCenX, m_dCenY + 10.));
        pNew->SwapData();
        poly.AddVertex(pNew);
        pTail = pTail->m_pPre;
    }
}

//--------------------------------------------------------------------
//  1피치 -> 전 잇수 회전 복사 (구 AddRotate)
//--------------------------------------------------------------------
void CGearBuilder::AddRotate(CPolyLine& poly)
{
    CDraw *pPoly, *pOrg;
    pOrg = poly.CreateEle();

    double incang = (PI + PI) / m_spec.nTeeth;
    double ang;

    for(int i = 1; i < m_spec.nTeeth; i++)
    {
        ang   = incang * i;
        pPoly = pOrg->CreateEle();
        pPoly->Rotate(CDPoint(m_dCenX, m_dCenY), ang);
        poly.AddVertex(pPoly);
        pPoly = NULL;
    }
    poly.SetCountinue(TRUE);
    delete pOrg;
}
