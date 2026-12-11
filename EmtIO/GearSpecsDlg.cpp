// GearSpecsDlg.cpp - Gear Specs input dialog (spec only, no drawing)
// Uses IDD_GEARDLG + existing IDC names
// VS2010 / MFC / C++03 / CP949 - ASCII only
#include "stdafx.h"
#include "GearSpecsDlg.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

IMPLEMENT_DYNAMIC(CGearSpecsDlg, CDialog)

CGearSpecsDlg::CGearSpecsDlg(CWnd* pParent)
    : CDialog(CGearSpecsDlg::IDD, pParent)
    , m_iExtGear(0)
    , m_dModule(0), m_nToothNo(0)
    , m_dAngle(20.0), m_dck(0.25), m_dModi(0), m_dFr(0.3)
    , m_nIncStep(10), m_iFactorType(0)
    , m_dPCD(0), m_dg(0), m_dAdd(0), m_dDen(0)
    , m_dZm(0), m_dSm(0)
    , m_dOverPinDia(0), m_dOverPinDist(0)
    , m_dalpha(0), m_dHelix(0), m_dHelix_d(0)
    , m_dAlpha_s(0), m_dHelix_g(0), m_dModi_Factor(0)
{
}

CGearSpecsDlg::~CGearSpecsDlg()
{
}

void CGearSpecsDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Radio(pDX, IDC_GEARTYPE,         m_iExtGear);
    DDX_Text(pDX,  IDC_MODULE,           m_dModule);
    DDX_Text(pDX,  IDC_TOOTH_NO,         m_nToothNo);
    DDX_Text(pDX,  IDC_PRESSUREANGLE,    m_dAngle);
    DDX_Text(pDX,  IDC_GEAR_CLEARANCE,   m_dck);
    DDX_Text(pDX,  IDC_MODI_FACTOR,      m_dModi);
    DDX_Text(pDX,  IDC_ROOT_RADIUS,      m_dFr);
    DDX_Text(pDX,  IDC_GEARENT_NO,       m_nIncStep);
    DDV_MinMaxInt(pDX, m_nIncStep, 3, 100);
    DDX_Radio(pDX, IDC_GEAR_DIR,         m_iFactorType);
    // derived display fields
    DDX_Text(pDX,  IDC_PCDDIA,           m_dPCD);
    DDX_Text(pDX,  IDC_BASEDIA,          m_dg);
    DDX_Text(pDX,  IDC_GEAR_ADDENDUM,    m_dAdd);
    DDX_Text(pDX,  IDC_GEAR_DEDENDUM,    m_dDen);
    // span tooth
    DDX_Text(pDX,  IDC_BASETOOTH_NO,     m_dZm);
    DDX_Text(pDX,  IDC_BASETOOTH_LENGTH, m_dSm);
    // over pin
    DDX_Text(pDX,  IDC_OVERPIN_DIA,      m_dOverPinDia);
    DDX_Text(pDX,  IDC_OVERPIN_DIST,     m_dOverPinDist);
}

BEGIN_MESSAGE_MAP(CGearSpecsDlg, CDialog)
    ON_EN_KILLFOCUS(IDC_TOOTH_NO,  OnKillfocusToothNo)
    ON_BN_CLICKED(IDC_GEAR_DIR,    OnBnClickedGearDir)
    ON_BN_CLICKED(IDC_GEAR_BASE,   OnBnClickedGearBase)
    ON_BN_CLICKED(IDC_GEAR_OVER,   OnBnClickedGearOver)
    ON_BN_CLICKED(IDC_GEAR_CALCU,  OnBnClickedCalcu)
END_MESSAGE_MAP()

BOOL CGearSpecsDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetCalcMethodUI(0);  // default: direct input
    return TRUE;
}

// -----------------------------------------------------------------------
// invr: polar involute (inverse involute)
// -----------------------------------------------------------------------
double CGearSpecsDlg::invr(double x)
{
    double co = acos(1.0 / x);
    return inv(co);
}

// -----------------------------------------------------------------------
// CalcDerived: module + teeth -> PCD, base diam
// -----------------------------------------------------------------------
void CGearSpecsDlg::CalcDerived()
{
    m_dHelix = m_dHelix_d = 0.0;
    m_dalpha    = m_dAngle * M_PI / 180.0;
    m_dAlpha_s  = atan(tan(m_dalpha) / cos(m_dHelix));
    m_dHelix_g  = atan(tan(m_dHelix) / cos(m_dAlpha_s));

    m_dPCD = (m_dModule * m_nToothNo) / cos(m_dHelix);
    m_dg   = (m_dModule * m_nToothNo) * cos(m_dalpha) / cos(m_dHelix_g);

    // addendum / dedendum diameters (standard, no shift yet)
    if (m_iExtGear == 0)  // external
    {
        m_dAdd = (m_dPCD / 2.0 + (m_dModi + 1.0) * m_dModule) * 2.0;
        m_dDen = m_dModule * (m_nToothNo / cos(m_dHelix)
                  + 2.0 * m_dModi - 2.0 - 2.0 * m_dck);
    }
    else                  // internal
    {
        m_dAdd = (m_dPCD / 2.0 - (m_dModi + 1.0) * m_dModule) * 2.0;
        m_dDen = m_dModule * (m_nToothNo / cos(m_dHelix)
                  + 2.0 * m_dModi + 2.0 + 2.0 * m_dck);
    }
}

// -----------------------------------------------------------------------
// CalcFromSpan: span tooth -> shift coeff
// -----------------------------------------------------------------------
void CGearSpecsDlg::CalcFromSpan()
{
    int zm = (int)(m_nToothNo * m_dAngle / 180.0
                   + tan(m_dAlpha_s) * pow(tan(m_dHelix_g), 2) / M_PI + 0.5);
    double sm = (m_nToothNo * inv(m_dAlpha_s) + M_PI * (zm - 0.5))
                * m_dModule * cos(m_dalpha);
    double sm_modi = (m_dZm - zm) * M_PI * m_dModule * cos(m_dalpha);
    m_dModi = (m_dSm - sm - sm_modi) / (2.0 * m_dModule * sin(m_dalpha));
    m_dModi_Factor = m_dModi;
}

// -----------------------------------------------------------------------
// CalcFromOverPin: over pin -> shift coeff
// -----------------------------------------------------------------------
void CGearSpecsDlg::CalcFromOverPin()
{
    double phi;
    if (m_iExtGear == 0)
    {
        if ((m_nToothNo % 2) == 0)
            phi = acos(m_dg / (m_dOverPinDist - m_dOverPinDia));
        else
            phi = acos(m_dg * cos(0.5 * M_PI / m_nToothNo)
                       / (m_dOverPinDist - m_dOverPinDia));
        m_dModi = (inv(phi) - inv(m_dAlpha_s)
                   + M_PI / (2 * m_nToothNo)
                   - m_dOverPinDia / (m_nToothNo * m_dModule * cos(m_dalpha)))
                  * m_nToothNo / (2.0 * tan(m_dalpha));
    }
    else
    {
        if ((m_nToothNo % 2) == 0)
            phi = acos(m_dg / (m_dOverPinDist + m_dOverPinDia));
        else
            phi = acos(m_dg * cos(0.5 * M_PI / m_nToothNo)
                       / (m_dOverPinDist + m_dOverPinDia));
        m_dModi = -(inv(phi) - inv(m_dAlpha_s)
                    + M_PI / (2 * m_nToothNo)
                    + m_dOverPinDia / (m_nToothNo * m_dModule * cos(m_dalpha)))
                   * m_nToothNo / (2.0 * tan(m_dalpha));
    }
    m_dModi_Factor = m_dModi;
}

void CGearSpecsDlg::UpdateDerivedUI()
{
    UpdateData(FALSE);
}

void CGearSpecsDlg::SetCalcMethodUI(int method)
{
    // method 0=direct 1=span 2=overpin
    BOOL bDirect  = (method == 0);
    BOOL bSpan    = (method == 1);
    BOOL bOverPin = (method == 2);

    GetDlgItem(IDC_MODI_FACTOR     )->EnableWindow(bDirect);
    GetDlgItem(IDC_GEAR_ADDENDUM   )->EnableWindow(bDirect);
    GetDlgItem(IDC_GEAR_DEDENDUM   )->EnableWindow(bDirect);

    GetDlgItem(IDC_BASETOOTH_NO    )->EnableWindow(bSpan);
    GetDlgItem(IDC_BASETOOTH_LENGTH)->EnableWindow(bSpan);

    GetDlgItem(IDC_OVERPIN_DIA     )->EnableWindow(bOverPin);
    GetDlgItem(IDC_OVERPIN_DIST    )->EnableWindow(bOverPin);

    // OK enabled only when direct or after calculation
    GetDlgItem(IDOK)->EnableWindow(bDirect);
}

// -----------------------------------------------------------------------
// handlers
// -----------------------------------------------------------------------
void CGearSpecsDlg::OnKillfocusToothNo()
{
    UpdateData(TRUE);
    m_dFr = m_dModule * 0.3;
    CalcDerived();
    UpdateDerivedUI();
}

void CGearSpecsDlg::OnBnClickedGearDir()
{
    UpdateData(TRUE);
    m_iFactorType = 0;
    SetCalcMethodUI(0);
}

void CGearSpecsDlg::OnBnClickedGearBase()
{
    UpdateData(TRUE);
    m_iFactorType = 1;
    SetCalcMethodUI(1);
}

void CGearSpecsDlg::OnBnClickedGearOver()
{
    UpdateData(TRUE);
    m_iFactorType = 2;
    SetCalcMethodUI(2);
}

void CGearSpecsDlg::OnBnClickedCalcu()
{
    UpdateData(TRUE);
    CalcDerived();

    if (m_iFactorType == 1)
        CalcFromSpan();
    else if (m_iFactorType == 2)
        CalcFromOverPin();

    m_dModi_Factor = m_dModi;
    CalcDerived();  // recalc add/den with updated shift
    UpdateDerivedUI();
    GetDlgItem(IDOK)->EnableWindow(TRUE);
}

// -----------------------------------------------------------------------
// OnOK: fill GearSpec and return
// -----------------------------------------------------------------------
void CGearSpecsDlg::OnOK()
{
    UpdateData(TRUE);
    CalcDerived();

    m_spec.bExternalGear  = (m_iExtGear == 0);
    m_spec.dModule        = m_dModule;
    m_spec.nTeeth         = m_nToothNo;
    m_spec.dPressureAngle = m_dAngle;
    m_spec.dClearance     = m_dck;
    m_spec.dShiftCoeff    = m_dModi;
    m_spec.dRootFilletR   = m_dFr;
    m_spec.nCurveSegments = m_nIncStep;
    m_spec.calcMethod     = (GearSpec::CalcMethod)m_iFactorType;
    m_spec.dPitchDiam     = m_dPCD;
    m_spec.dBaseDiam      = m_dg;
    m_spec.dAddendum      = m_dAdd;
    m_spec.dDedendum      = m_dDen;
    m_spec.dSpanTeeth     = m_dZm;
    m_spec.dSpanThickness = m_dSm;
    m_spec.dOverPinDiam   = m_dOverPinDia;
    m_spec.dOverPinDist   = m_dOverPinDist;

    CDialog::OnOK();
}
