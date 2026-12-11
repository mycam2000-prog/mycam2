// OcsToWcs.h - OCS to WCS coordinate transform
// AutoCAD Arbitrary Axis Algorithm
// VS2010 / C++03 / ASCII only

#pragma once
#include <math.h>

// ============================================================
//  Vector utilities
// ============================================================

inline void Vec3Cross(const double a[3], const double b[3], double out[3])
{
    out[0] = a[1]*b[2] - a[2]*b[1];
    out[1] = a[2]*b[0] - a[0]*b[2];
    out[2] = a[0]*b[1] - a[1]*b[0];
}

inline void Vec3Normalize(double v[3])
{
    double len = sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    if (len > 1e-12) { v[0]/=len; v[1]/=len; v[2]/=len; }
}

inline bool Vec3IsDefault(const double v[3])
{
    return (fabs(v[0]) < 1e-10 &&
            fabs(v[1]) < 1e-10 &&
            fabs(v[2] - 1.0) < 1e-10);
}

// ============================================================
//  Arbitrary Axis Algorithm
// ============================================================

inline void ArbitraryAxis(const double N[3], double Ax[3], double Ay[3])
{
    static const double WorldZ[3] = {0.0, 0.0, 1.0};
    static const double WorldY[3] = {0.0, 1.0, 0.0};

    if (fabs(N[0]) < (1.0/64.0) && fabs(N[1]) < (1.0/64.0))
        Vec3Cross(WorldY, N, Ax);
    else
        Vec3Cross(WorldZ, N, Ax);

    Vec3Normalize(Ax);
    Vec3Cross(N, Ax, Ay);
    Vec3Normalize(Ay);
}

// ============================================================
//  OCS point -> WCS point
// ============================================================

inline void OcsToWcs(
    double  px, double py, double pz,
    const double N[3],
    double& wx, double& wy, double& wz)
{
    double Ax[3], Ay[3];
    ArbitraryAxis(N, Ax, Ay);

    wx = px*Ax[0] + py*Ay[0] + pz*N[0];
    wy = px*Ax[1] + py*Ay[1] + pz*N[1];
    wz = px*Ax[2] + py*Ay[2] + pz*N[2];
}

// ============================================================
//  OCS angle -> WCS XY angle
//
//  OCS angle a means direction: cos(a)*Ax + sin(a)*Ay  in WCS
//  Project this direction onto WCS XY plane -> atan2(y, x)
// ============================================================

inline double OcsAngleToWcs2D(double angleDeg, const double Ax[3], const double Ay[3])
{
    double a  = angleDeg * (3.14159265358979323846 / 180.0);
    double dx = cos(a)*Ax[0] + sin(a)*Ay[0];  // WCS X component
    double dy = cos(a)*Ax[1] + sin(a)*Ay[1];  // WCS Y component
    double result = atan2(dy, dx) * (180.0 / 3.14159265358979323846);
    while (result <    0.0) result += 360.0;
    while (result >= 360.0) result -= 360.0;
    return result;
}

// ============================================================
//  Apply extrusion transform to ARC
// ============================================================

inline void ApplyExtrusionArc(
    const double ext[3],
    double& cx, double& cy, double& cz,
    double& startAngle,
    double& endAngle,
    double& radius)          // radius is corrected to 2D projected value
{
    if (Vec3IsDefault(ext)) return;

    double Ax[3], Ay[3];
    ArbitraryAxis(ext, Ax, Ay);

    // Transform center point OCS -> WCS
    double wx, wy, wz;
    wx = cx*Ax[0] + cy*Ay[0] + cz*ext[0];
    wy = cx*Ax[1] + cy*Ay[1] + cz*ext[1];
    wz = cx*Ax[2] + cy*Ay[2] + cz*ext[2];
    cx = wx; cy = wy; cz = wz;

    // Compute 2D projected radius:
    // arc start point in 3D = center_wcs + r*(cos(sa)*Ax + sin(sa)*Ay)
    // then distance from center_wcs XY to that point XY
    {
        double sa = startAngle * (3.14159265358979323846 / 180.0);
        double spx = wx + radius*(cos(sa)*Ax[0] + sin(sa)*Ay[0]);  // 3D start X
        double spy = wy + radius*(cos(sa)*Ax[1] + sin(sa)*Ay[1]);  // 3D start Y
        double dx  = spx - wx;
        double dy  = spy - wy;
        double r2d = sqrt(dx*dx + dy*dy);
        if (r2d > 1e-10)
            radius = r2d;
    }

    // Transform angles using Arbitrary Axis
    startAngle = OcsAngleToWcs2D(startAngle, Ax, Ay);
    endAngle   = OcsAngleToWcs2D(endAngle,   Ax, Ay);

    // When N.z < 0, arc direction is reversed in WCS
    // -> swap start/end to keep CCW convention
    if (ext[2] < 0.0)
    {
        double tmp = startAngle;
        startAngle = endAngle;
        endAngle   = tmp;
    }
}

// ============================================================
//  Apply extrusion transform to CIRCLE
// ============================================================

inline void ApplyExtrusionCircle(
    const double ext[3],
    double& cx, double& cy, double& cz,
    double& radius)          // radius corrected to 2D projected value
{
    if (Vec3IsDefault(ext)) return;

    double Ax[3], Ay[3];
    ArbitraryAxis(ext, Ax, Ay);

    double wx = cx*Ax[0] + cy*Ay[0] + cz*ext[0];
    double wy = cx*Ax[1] + cy*Ay[1] + cz*ext[1];
    double wz = cx*Ax[2] + cy*Ay[2] + cz*ext[2];
    cx = wx; cy = wy; cz = wz;

    // 2D projected radius: distance from center XY to a point on circle XY
    // Use Ax direction (angle=0) as reference
    double spx = wx + radius*Ax[0];
    double spy = wy + radius*Ax[1];
    double dx  = spx - wx;
    double dy  = spy - wy;
    double r2d = sqrt(dx*dx + dy*dy);
    if (r2d > 1e-10)
        radius = r2d;
}

// OcsToWcs.h ¿¡ Ãß°¡
inline void ApplyExtrusionLine(
    const double ext[3],
    double& x0, double& y0, double& z0,  // Point0 (10,20,30)
    double& x1, double& y1, double& z1)  // Point1 (11,21,31)
{
    if (Vec3IsDefault(ext)) return;

    double Ax[3], Ay[3];
    ArbitraryAxis(ext, Ax, Ay);

    double wx, wy, wz;
    // Transform Point0
    wx = x0*Ax[0] + y0*Ay[0] + z0*ext[0];
    wy = x0*Ax[1] + y0*Ay[1] + z0*ext[1];
    wz = x0*Ax[2] + y0*Ay[2] + z0*ext[2];
    x0 = wx; y0 = wy; z0 = wz;

    // Transform Point1
    wx = x1*Ax[0] + y1*Ay[0] + z1*ext[0];
    wy = x1*Ax[1] + y1*Ay[1] + z1*ext[1];
    wz = x1*Ax[2] + y1*Ay[2] + z1*ext[2];
    x1 = wx; y1 = wy; z1 = wz;
}