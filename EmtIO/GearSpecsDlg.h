#pragma once
// GearSpecsDlg.h - Gear Specs input dialog (spec only, no drawing)
// Uses IDD_GEARDLG + existing IDC names from resource.h
// VS2010 / MFC / C++03 / CP949 - ASCII only

#include "resource.h"
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Output spec struct filled after DoModal()==IDOK
struct GearSpec
{
    bool   bExternalGear;  // true=external false=internal
    double dModule;
    int    nTeeth;
    double dPressureAngle;
    double dClearance;
    double dShiftCoeff;    // profile shift (modi factor)
    double dRootFilletR;
    int    nCurveSegments;

    // derived (calculated)
    double dPitchDiam;     // PCD diameter
    double dBaseDiam;      // base circle diameter
    double dAddendum;      // tip  diameter
    double dDedendum;      // root diameter

    // shift coeff calculation method
    enum CalcMethod { DIRECT_INPUT = 0, SPAN_TOOTH, OVER_PIN };
    CalcMethod calcMethod;

    // span tooth input
    double dSpanTeeth;
    double dSpanThickness;

    // over pin input
    double dOverPinDiam;
    double dOverPinDist;

    bool   bPrintOutput;

    GearSpec()
        : bExternalGear(true)
        , dModule(0), nTeeth(0)
        , dPressureAngle(20.0), dClearance(0.25), dShiftCoeff(0)
        , dRootFilletR(0.3), nCurveSegments(10)
        , dPitchDiam(0), dBaseDiam(0), dAddendum(0), dDedendum(0)
        , calcMethod(GearSpec::DIRECT_INPUT)
        , dSpanTeeth(0), dSpanThickness(0)
        , dOverPinDiam(0), dOverPinDist(0)
        , bPrintOutput(false)
    {}
};

class CGearSpecsDlg : public CDialog
{
public:
    DECLARE_DYNAMIC(CGearSpecsDlg)
    CGearSpecsDlg(CWnd* pParent = NULL);
    virtual ~CGearSpecsDlg();

    enum { IDD = IDD_GEARDLG };

    GearSpec m_spec;  // filled on IDOK

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual void OnOK();

    DECLARE_MESSAGE_MAP()

    // DDX members matching existing IDC names
    int     m_iExtGear;        // IDC_GEARTYPE  (DDX_Radio)
    double  m_dModule;         // IDC_MODULE
    int     m_nToothNo;        // IDC_TOOTH_NO
    double  m_dAngle;          // IDC_PRESSUREANGLE
    double  m_dck;             // IDC_GEAR_CLEARANCE
    double  m_dModi;           // IDC_MODI_FACTOR
    double  m_dFr;             // IDC_ROOT_RADIUS
    int     m_nIncStep;        // IDC_GEARENT_NO
    int     m_iFactorType;     // IDC_GEAR_DIR  (DDX_Radio)

    // derived display (read-only)
    double  m_dPCD;            // IDC_PCDDIA
    double  m_dg;              // IDC_BASEDIA
    double  m_dAdd;            // IDC_GEAR_ADDENDUM
    double  m_dDen;            // IDC_GEAR_DEDENDUM

    // span tooth
    double  m_dZm;             // IDC_BASETOOTH_NO
    double  m_dSm;             // IDC_BASETOOTH_LENGTH

    // over pin
    double  m_dOverPinDia;     // IDC_OVERPIN_DIA
    double  m_dOverPinDist;    // IDC_OVERPIN_DIST

    // internal calculation
    double  m_dalpha;
    double  m_dHelix;
    double  m_dHelix_d;
    double  m_dAlpha_s;
    double  m_dHelix_g;
    double  m_dModi_Factor;

    void CalcDerived();   // PCD, base diam, add/den from module+teeth
    void CalcFromSpan();  // shift coeff from span tooth measurement
    void CalcFromOverPin(); // shift coeff from over pin measurement
    void UpdateDerivedUI();
    void SetCalcMethodUI(int method);

    double inv(double x)  { return tan(x) - x; }
    double invr(double x);

    afx_msg void OnKillfocusToothNo();
    afx_msg void OnBnClickedGearDir();
    afx_msg void OnBnClickedGearBase();
    afx_msg void OnBnClickedGearOver();
    afx_msg void OnBnClickedCalcu();
};
