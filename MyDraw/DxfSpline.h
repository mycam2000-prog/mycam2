#ifndef __DXF_SPLINE_H__
#define __DXF_SPLINE_H__

//
// DXF SPLINE (group code 70) full flag handling for VS2010 / C++03
//
// REALPOINT is assumed to expose the members x, y, z.
//
// The weight array (group code 41) is NOT a member of DXFENTSPLINE, so it is
// passed as a separate optional argument. Leave it NULL when the entity is
// not rational. Once the DXF reader parses code 41, hand the array over and
// rational splines (arcs / ellipses exported as SPLINE by other CAD systems)
// will keep their exact shape.
//

#include <vector>
#include "../Interface/VC/DXFDef.h"
// ---------------------------------------------------------------------------
// Group code 70 bit flags
// ---------------------------------------------------------------------------
#define DXF_SPL_CLOSED      1
#define DXF_SPL_PERIODIC    2
#define DXF_SPL_RATIONAL    4
#define DXF_SPL_PLANAR      8
#define DXF_SPL_LINEAR      16

#define DXF_SPL_MAXDEG      24

// ---------------------------------------------------------------------------
// Normalized (evaluation ready) NURBS data built from DXFENTSPLINE
// ---------------------------------------------------------------------------
typedef struct tag_DXFSPLWORK
{
    std::vector<REALPOINT> P;        // control points (wrapped when periodic)
    std::vector<double>    W;        // weights, same count as P
    std::vector<double>    U;        // knot vector, count = P.size() + p + 1
    int                    p;        // degree
    bool                   rational;
    bool                   closed;
} DXFSPLWORK;

// ---------------------------------------------------------------------------
// Main entry point.
//   pS      : parsed SPLINE entity
//   dTol    : chord height (sag) tolerance in drawing units, e.g. 0.001
//   ptsOut  : resulting polyline (cleared first)
//   pWeight : optional group code 41 array, nControlPt items, NULL if none
//   returns false when the entity is unusable
// ---------------------------------------------------------------------------
DRAW_EXPORT bool DxfSplineToPolyline(const DXFENTSPLINE* pS,
                         double dTol,
                         std::vector<REALPOINT>& ptsOut,
                         const double* pWeight = NULL);

// ---------------------------------------------------------------------------
// Lower level helpers (exposed for reuse: offsetting, tangents, hit test, ...)
// ---------------------------------------------------------------------------
DRAW_EXPORT bool DxfSplineBuildWork(const DXFENTSPLINE* pS, DXFSPLWORK& w,
                        const double* pWeight = NULL);
DRAW_EXPORT void DxfSplineEvalPoint(const DXFSPLWORK& w, double u, REALPOINT& pt);
DRAW_EXPORT void DxfSplineDomain(const DXFSPLWORK& w, double& u0, double& u1);
DRAW_EXPORT void DxfSplineTessellate(const DXFSPLWORK& w, double dTol,
                         std::vector<REALPOINT>& ptsOut);

// zero initialize an entity without memset (REALPOINT may be a class)
DRAW_EXPORT void DxfSplineClearEntity(DXFENTSPLINE& ent);

#endif // __DXF_SPLINE_H__