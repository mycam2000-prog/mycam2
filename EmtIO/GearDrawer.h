#pragma once
// GearDrawer.h - gear tooth profile generator
// VS2010 / MFC / C++03 / CP949 - ASCII only, no unicode chars

#include "GearSpecsDlg.h"
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct GearPoint2D
{
    double x, y;
    GearPoint2D() : x(0), y(0) {}
    GearPoint2D(double _x, double _y) : x(_x), y(_y) {}
};

class CGearDrawer
{
public:
    CGearDrawer();
    ~CGearDrawer();

    bool    Build(const GearSpec& spec);
    void    DrawGL() const;
    bool    ExportDxf(const char* szPath) const;

    double  GetPitchR()      const { return m_rPitch;    }
    double  GetBaseR()       const { return m_rBase;     }
    double  GetAddendumR()   const { return m_rAddendum; }
    double  GetDedendumR()   const { return m_rDedendum; }
    double  GetRootFilletR() const { return m_rFillet;   }

    const std::vector<GearPoint2D>& GetProfile() const { return m_vProfile; }

private:
    static double      Involute(double alpha);
    static GearPoint2D Rotate(const GearPoint2D& p, double rad);
    void               BuildOneTooth(std::vector<GearPoint2D>& vTooth) const;
    void               BuildOneToothInternal(std::vector<GearPoint2D>& vTooth) const;

    GearSpec m_spec;

    double  m_rPitch;
    double  m_rBase;
    double  m_rAddendum;
    double  m_rDedendum;
    double  m_rFillet;
    double  m_dToothAngle;
    double  m_dHalfToothAng;

    std::vector<GearPoint2D> m_vProfile;
};
