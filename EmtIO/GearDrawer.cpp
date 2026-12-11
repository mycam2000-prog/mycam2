// GearDrawer.cpp
// VS2010 / MFC / C++03 / CP949 / 32-bit -- ASCII only
#include "stdafx.h"
#include "GearDrawer.h"
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

CGearDrawer::CGearDrawer()
    : m_rPitch(0), m_rBase(0), m_rAddendum(0), m_rDedendum(0)
    , m_rFillet(0), m_dToothAngle(0), m_dHalfToothAng(0)
{}
CGearDrawer::~CGearDrawer() {}

double CGearDrawer::Involute(double alpha) { return tan(alpha) - alpha; }

GearPoint2D CGearDrawer::Rotate(const GearPoint2D& p, double rad)
{
    double c=cos(rad), s=sin(rad);
    return GearPoint2D(p.x*c-p.y*s, p.x*s+p.y*c);
}

static double InvPhi(double rBase, double r)
{
    if (r <= rBase) return 0.0;
    double ratio = r/rBase;
    return sqrt(ratio*ratio-1.0) - acos(rBase/r);
}

static double SweepCCW(double a0, double a1)
{
    double d=a1-a0;
    while (d<=0.0) d+=2.0*M_PI;
    if (d>2.0*M_PI) d-=2.0*M_PI;
    return d;
}

static double ShortSweep(double a0, double a1)
{
    double d=a1-a0;
    while (d> M_PI) d-=2.0*M_PI;
    while (d<=-M_PI) d+=2.0*M_PI;
    return d;
}

bool CGearDrawer::Build(const GearSpec& spec)
{
    if (spec.nTeeth < 4 || spec.dModule <= 0.0) return false;

    m_spec = spec;
    m_vProfile.clear();

    const double m   = spec.dModule;
    const double z   = (double)spec.nTeeth;
    const double x   = spec.dShiftCoeff;
    const double alpha = spec.dPressureAngle * M_PI / 180.0;
    const double cl  = spec.dClearance;

    m_rPitch = m*z/2.0;
    m_rBase  = m_rPitch*cos(alpha);

    if (spec.bExternalGear)
    {
        m_rAddendum = m_rPitch + m*(1.0+x);
        m_rDedendum = m_rPitch - m*(1.0+cl-x);
    }
    else
    {
        m_rAddendum = m_rPitch - m*(1.0+x);
        m_rDedendum = m_rPitch + m*(1.0+cl-x);
    }
    if (m_rDedendum < m*0.1) m_rDedendum = m*0.1;

    m_rFillet     = spec.dRootFilletR;
    m_dToothAngle = 2.0*M_PI/z;

    double tPitch   = m*(M_PI/2.0 + 2.0*x*tan(alpha));
    m_dHalfToothAng = tPitch/(2.0*m_rPitch) + Involute(alpha);

    std::vector<GearPoint2D> vOne;
    BuildOneTooth(vOne);

    int nTP = (int)vOne.size();
    m_vProfile.reserve(nTP*spec.nTeeth+4);
    for (int i=0; i<spec.nTeeth; ++i)
    {
        double rot = m_dToothAngle*(double)i;
        for (int j=0; j<nTP; ++j)
            m_vProfile.push_back(Rotate(vOne[j], rot));
    }
    if (!m_vProfile.empty())
        m_vProfile.push_back(m_vProfile[0]);
    return true;
}

void CGearDrawer::BuildOneTooth(std::vector<GearPoint2D>& vTooth) const
{
    if (!m_spec.bExternalGear)
    {
        BuildOneToothInternal(vTooth);
        return;
    }

    vTooth.clear();

    int nSeg  = (m_spec.nCurveSegments < 2) ? 2 : m_spec.nCurveSegments;
    int nFSeg = (nSeg >= 4) ? nSeg/2 : 2;

    const double rBase = m_rBase;
    const double rTip  = m_rAddendum;
    const double rRoot = m_rDedendum;
    const double half  = m_dHalfToothAng;
    const double m     = m_spec.dModule;
    const double cl    = m_spec.dClearance;
    const double x     = m_spec.dShiftCoeff;

    double rF_tool = m_rFillet;
    if (rF_tool < 1e-9) rF_tool = 0.38*m;
    double h_tool = m*(1.0+cl-x)-rF_tool;

    // Trochoidal fillet
    // Tool center in gear frame (tooth axis=+X):
    //   xc = (rPitch-h)*cos(phi) - rPitch*phi*sin(phi)
    //   yc = (rPitch-h)*sin(phi) + rPitch*phi*cos(phi)
    // rotate_R = +toothAngle/2 -> troch_R(0) at right tooth boundary (+toothAng/2)
    // rotate_L = -toothAngle/2 -> troch_L(0) at left  tooth boundary (-toothAng/2)
    // phi_clip: troch_R.ang = -toothAng/2 (clip at left boundary)
    // Profile:
    //   [1] Root arc   : angRootR-toothAngle -> angRootR (sweep=toothAngle exactly)
    //   [2] Rt trochoid: phi=0 -> phi_clip
    //   [3] Rt bridge  : clip -> (rBase,+half)
    //   [4] Rt involute: rBase -> rTip
    //   [5] Tip arc
    //   [6] Lt involute: rTip -> rBase
    //   [7] Lt bridge  : (rBase,-half) -> clip
    //   [8] Lt trochoid: phi_clip -> phi=0
    //   endpoint = (rRoot, -toothAngle/2)

    bool bHasTroch = (rF_tool > 1e-9) && (rBase > rRoot+1e-9);

    double angRootR =  m_dToothAngle*0.5;
    double rotate_R =  m_dToothAngle*0.5;
    double rotate_L = -m_dToothAngle*0.5;
    double phi_at_base=0.0, phi_clip=0.0;

    if (bHasTroch)
    {
        // phi_at_base: trochoid r = rBase
        {
            double lo=0.0,hi=1.5;
            for (int i=0;i<60;++i)
            {
                double pm=0.5*(lo+hi),s=m_rPitch*pm;
                double xc=(m_rPitch-h_tool)*cos(pm)-s*sin(pm);
                double yc=(m_rPitch-h_tool)*sin(pm)+s*cos(pm);
                if (sqrt(xc*xc+yc*yc)-rF_tool<rBase) lo=pm; else hi=pm;
            }
            phi_at_base=0.5*(lo+hi);
        }
        // phi_clip: troch_R.ang = -toothAng/2
        {
            double s=m_rPitch*phi_at_base;
            double xc=(m_rPitch-h_tool)*cos(phi_at_base)-s*sin(phi_at_base);
            double yc=(m_rPitch-h_tool)*sin(phi_at_base)+s*cos(phi_at_base);
            double ang_end=-atan2(yc,xc)+rotate_R;
            if (ang_end > -m_dToothAngle*0.5)
            {
                phi_clip=phi_at_base;
            }
            else
            {
                double lo=0.0,hi=phi_at_base;
                for (int i=0;i<60;++i)
                {
                    double pm=0.5*(lo+hi),s2=m_rPitch*pm;
                    double xc2=(m_rPitch-h_tool)*cos(pm)-s2*sin(pm);
                    double yc2=(m_rPitch-h_tool)*sin(pm)+s2*cos(pm);
                    double ang=-atan2(yc2,xc2)+rotate_R;
                    if (ang>-m_dToothAngle*0.5) lo=pm; else hi=pm;
                }
                phi_clip=0.5*(lo+hi);
            }
        }
    }

    // Helper: trochoid point evaluator
    struct Tr {
        static GearPoint2D R(double phi,double rP,double ht,double rF,double rotR){
            double s=rP*phi;
            double xc=(rP-ht)*cos(phi)-s*sin(phi);
            double yc=(rP-ht)*sin(phi)+s*cos(phi);
            double rc=sqrt(xc*xc+yc*yc);
            double rf=rc-rF,a=-atan2(yc,xc)+rotR;
            return GearPoint2D(rf*cos(a),rf*sin(a));
        }
        static GearPoint2D L(double phi,double rP,double ht,double rF,double rotL){
            double s=rP*phi;
            double xc=(rP-ht)*cos(phi)-s*sin(phi);
            double yc=(rP-ht)*sin(phi)+s*cos(phi);
            double rc=sqrt(xc*xc+yc*yc);
            double rf=rc-rF,a=atan2(yc,xc)+rotL;
            return GearPoint2D(rf*cos(a),rf*sin(a));
        }
    };

    // [1] Root arc: angRootR-toothAngle -> angRootR (sweep=toothAngle)
    {
        double a0=angRootR-m_dToothAngle;
        for (int k=0;k<=nSeg;++k)
        {
            double a=a0+m_dToothAngle*(double)k/(double)nSeg;
            vTooth.push_back(GearPoint2D(rRoot*cos(a),rRoot*sin(a)));
        }
    }
    if (bHasTroch)
    {
        // [2] Right trochoid: phi=0->phi_clip (skip first=dup with root arc end)
        int nT=(phi_clip>1e-6)?nFSeg:0;
        for (int k=1;k<=nT;++k)
        {
            double phi=phi_clip*(double)k/(double)nT;
            vTooth.push_back(Tr::R(phi,m_rPitch,h_tool,rF_tool,rotate_R));
        }
        // [3] Right bridge: clip -> (rBase,+half)
        vTooth.push_back(GearPoint2D(rBase*cos(half),rBase*sin(half)));
    }
    else
    {
        vTooth.push_back(GearPoint2D(rRoot*cos(half),rRoot*sin(half)));
        for (int k=1;k<=2;++k)
        {
            double r=rRoot+(rBase-rRoot)*(double)k/2.0;
            vTooth.push_back(GearPoint2D(r*cos(half),r*sin(half)));
        }
    }
    // [4] Right involute: rBase->rTip
    for (int k=1;k<=nSeg;++k)
    {
        double r=rBase+(rTip-rBase)*(double)k/(double)nSeg;
        double ang=half-InvPhi(rBase,r);
        vTooth.push_back(GearPoint2D(r*cos(ang),r*sin(ang)));
    }
    // [5] Tip arc
    {
        double a0=atan2(vTooth[(int)vTooth.size()-1].y,
                        vTooth[(int)vTooth.size()-1].x);
        double a1=-(half-InvPhi(rBase,rTip));
        double d=ShortSweep(a0,a1);
        for (int k=1;k<=nFSeg;++k)
        {
            double a=a0+d*(double)k/(double)nFSeg;
            vTooth.push_back(GearPoint2D(rTip*cos(a),rTip*sin(a)));
        }
    }
    // [6] Left involute: rTip->rBase
    for (int k=1;k<=nSeg;++k)
    {
        double r=rTip+(rBase-rTip)*(double)k/(double)nSeg;
        double ang=-(half-InvPhi(rBase,r));
        vTooth.push_back(GearPoint2D(r*cos(ang),r*sin(ang)));
    }
    if (bHasTroch)
    {
        // [7] Left bridge: (rBase,-half) -> clip
        vTooth.push_back(Tr::L(phi_clip,m_rPitch,h_tool,rF_tool,rotate_L));
        // [8] Left trochoid: phi_clip->phi=0 (include endpoint=angRootL)
        int nT=(phi_clip>1e-6)?nFSeg:0;
        for (int k=1;k<=nT;++k)
        {
            double phi=phi_clip*(1.0-(double)k/(double)nT);
            vTooth.push_back(Tr::L(phi,m_rPitch,h_tool,rF_tool,rotate_L));
        }
    }
    else
    {
        for (int k=1;k<=2;++k)
        {
            double r=rBase+(rRoot-rBase)*(double)k/2.0;
            vTooth.push_back(GearPoint2D(r*cos(-half),r*sin(-half)));
        }
        vTooth.push_back(GearPoint2D(rRoot*cos(-half),rRoot*sin(-half)));
    }
}

void CGearDrawer::BuildOneToothInternal(std::vector<GearPoint2D>& vTooth) const
{
    // Internal (ring) gear tooth profile
    //   rTip  = m_rAddendum = rPitch - m*(1+x)    inner circle (tooth tip, SMALLER)
    //   rRoot = m_rDedendum = rPitch + m*(1+cl-x)  outer circle (tooth root, LARGER)
    //   rTip < rBase < rPitch < rRoot
    //
    // Same angle formula as external gear: ang = half - InvPhi
    //   Right flank: ang = +(half - InvPhi(rBase,r))
    //   Left  flank: ang = -(half - InvPhi(rBase,r))
    // Involute runs rBase -> rRoot (outward). rTip<rBase: straight lines.
    //
    // Profile (same structure as BuildOneTooth, seamless rotation-copy):
    //   [1] Root arc : angRootL -> angRootR+toothAngle  CCW
    //   [2] Rt involute: rRoot(angRootR) -> rBase(+half)  [inward]
    //   [3] Rt straight: rBase -> rTip  (if rTip < rBase)
    //   [4] Tip arc  : angTipR(+half) -> angTipL(-half)  CW
    //   [5] Lt straight: rTip -> rBase
    //   [6] Lt involute: rBase(-half) -> rRoot(angRootL)  [outward]

    vTooth.clear();

    int nSeg  = (m_spec.nCurveSegments < 2) ? 2 : m_spec.nCurveSegments;
    int nFSeg = (nSeg >= 4) ? nSeg/2 : 2;

    const double rBase = m_rBase;
    const double half  = m_dHalfToothAng;

    // Ensure rTip(inner) < rRoot(outer)
    double rTip  = m_rAddendum;
    double rRoot = m_rDedendum;
    if (rTip > rRoot) { double t=rTip; rTip=rRoot; rRoot=t; }

    double angRootR =  (half - InvPhi(rBase, rRoot));   // small positive
    double angRootL = -(half - InvPhi(rBase, rRoot));   // small negative
    double angTipR  =  half;
    double angTipL  = -half;

    // [1] Root arc: angRootL -> angRootR  (short arc = tooth width on root circle)
    //     Tooth space between teeth is the gap left by rotation-copy.
    {
        double a0 = angRootL;
        double a1 = angRootR;
        double d  = SweepCCW(a0, a1);
        for (int k = 0; k < nSeg; ++k)
        {
            double a = a0 + d*(double)k/(double)nSeg;
            vTooth.push_back(GearPoint2D(rRoot*cos(a), rRoot*sin(a)));
        }
    }

    // [2] Right involute: rRoot(angRootR) -> rBase(+half)  inward
    for (int k = 0; k <= nSeg; ++k)
    {
        double r   = rRoot + (rBase-rRoot)*(double)k/(double)nSeg;
        double ang = half - InvPhi(rBase, r);
        vTooth.push_back(GearPoint2D(r*cos(ang), r*sin(ang)));
    }

    // [3] Right straight: rBase -> rTip
    if (rTip < rBase)
    {
        for (int k = 1; k <= 2; ++k)
        {
            double r = rBase + (rTip-rBase)*(double)k/2.0;
            vTooth.push_back(GearPoint2D(r*cos(angTipR), r*sin(angTipR)));
        }
    }

    // [4] Tip arc: angTipR(+half) -> angTipL(-half)  CW
    {
        double a0 = angTipR;
        double a1 = angTipL;
        double d  = ShortSweep(a0, a1);
        for (int k = 1; k <= nFSeg; ++k)
        {
            double a = a0 + d*(double)k/(double)nFSeg;
            vTooth.push_back(GearPoint2D(rTip*cos(a), rTip*sin(a)));
        }
    }

    // [5] Left straight: rTip -> rBase
    if (rTip < rBase)
    {
        for (int k = 1; k <= 2; ++k)
        {
            double r = rTip + (rBase-rTip)*(double)k/2.0;
            vTooth.push_back(GearPoint2D(r*cos(angTipL), r*sin(angTipL)));
        }
    }

    // [6] Left involute: rBase(-half) -> rRoot(angRootL)  outward
    for (int k = 1; k <= nSeg; ++k)
    {
        double r   = rBase + (rRoot-rBase)*(double)k/(double)nSeg;
        double ang = -(half - InvPhi(rBase, r));
        vTooth.push_back(GearPoint2D(r*cos(ang), r*sin(ang)));
    }
    // endpoint = (rRoot, angRootL)
}

void CGearDrawer::DrawGL() const
{
    if (m_vProfile.empty()) return;
    glBegin(GL_LINE_STRIP);
    for (int i=0;i<(int)m_vProfile.size();++i)
        glVertex2d(m_vProfile[i].x, m_vProfile[i].y);
    glEnd();
    glPushAttrib(GL_LINE_BIT);
    glLineStipple(1,0x0F0F);
    glEnable(GL_LINE_STIPPLE);
    glBegin(GL_LINE_LOOP);
    {
        const int nC=72;
        for (int i=0;i<nC;++i)
        {
            double a=2.0*M_PI*(double)i/(double)nC;
            glVertex2d(m_rPitch*cos(a),m_rPitch*sin(a));
        }
    }
    glEnd();
    glDisable(GL_LINE_STIPPLE);
    glPopAttrib();
}

bool CGearDrawer::ExportDxf(const char* szPath) const
{
    if (m_vProfile.empty()||!szPath) return false;
    FILE* fp=fopen(szPath,"w");
    if (!fp) return false;
    fprintf(fp,"0\nSECTION\n2\nHEADER\n9\n$ACADVER\n1\nAC1009\n0\nENDSEC\n");
    fprintf(fp,"0\nSECTION\n2\nENTITIES\n");
    int nPts=(int)m_vProfile.size();
    fprintf(fp,"0\nLWPOLYLINE\n8\nGEAR_PROFILE\n70\n1\n90\n%d\n",nPts);
    for (int i=0;i<nPts;++i)
        fprintf(fp,"10\n%.6f\n20\n%.6f\n",m_vProfile[i].x,m_vProfile[i].y);
    fprintf(fp,"0\nCIRCLE\n8\nGEAR_PITCH\n10\n0\n20\n0\n30\n0\n40\n%.6f\n",m_rPitch);
    fprintf(fp,"0\nCIRCLE\n8\nGEAR_ADDENDUM\n10\n0\n20\n0\n30\n0\n40\n%.6f\n",m_rAddendum);
    fprintf(fp,"0\nCIRCLE\n8\nGEAR_DEDENDUM\n10\n0\n20\n0\n30\n0\n40\n%.6f\n",m_rDedendum);
    fprintf(fp,"0\nENDSEC\n0\nEOF\n");
    fclose(fp);
    return true;
}