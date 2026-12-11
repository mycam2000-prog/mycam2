#pragma once
#include "createdraw.h"

#include <vector>
#include "../mydraw/DxfSpline.h"


class CSpline_NURBS;

	enum SplMode
	{
			MODE_FIT  = 0,   // curve passes through the picked points (AutoCAD default)
			MODE_CTRL = 1    // picked points are NURBS control points (CV mode)
	};
class EMTIO_EXPORT CCreateSpline : public CCreateDraw
{
public:
	CCreateSpline(void);
	CCreateSpline(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode);
	virtual ~CCreateSpline(void);

protected:
	void Init();
 double  m_dPickMarker;   // pick point marker size (world units)
 CSpline_NURBS * m_pSpline;
public:
    // ---- session ----
    void Start(SplMode mode = MODE_FIT, int nDegree = 3);
    void Cancel();
    bool IsActive() const { return m_bActive; }

    // ---- mouse events (screen coordinates, MFC style) ----
    void OnLButtonDown(UINT nFlags, CPoint point);
    void OnRButtonDown(UINT nFlags, CPoint point);
    void OnMouseMove(UINT nFlags, CPoint point);
    void OnKeyDown(UINT nChar);
		bool ReDraw(int mode=0);
		bool DrawRuler(BOOL reset = FALSE);
		bool DrawRulerCtrlPoint_line();

    // ---- redraw request -------------------------------------------------
    // the event handlers return void, so the view asks this flag instead:
    //     m_spline.OnMouseMove(nFlags, point);
    //     if (m_spline.IsDirty()) { m_spline.ClearDirty(); Invalidate(FALSE); }
    bool IsDirty() const  { return m_bDirty; }
    void ClearDirty()     { m_bDirty = false; }

    // ---- editing commands ----
    void OnUndo();                    // backspace or 'U'
    void OnToggleClose();             // 'C'
    bool OnFinish();                  // double click / ENTER / right button

    // ---- settings ----
    void SetDegree(int n);
    void SetClosed(bool b);
    void SetChordTol(double d)  { m_dChordTol  = (d > 0.0) ? d : 1.0e-3; }
    void SetPickTol(double d)   { m_dPickTol   = (d > 0.0) ? d : 1.0e-6; }
    void SetPreviewTol(double d){ m_dPreviewTol= (d > 0.0) ? d : 1.0e-2; }

    int  GetDegree() const      { return m_nDegree; }
    bool IsClosed() const       { return m_bClosed; }
    SplMode GetMode() const     { return m_eMode; }

    // ---- geometry for drawing / result ----
    const std::vector<REALPOINT>& GetPickPoints() const { return m_ptPick; }
    const std::vector<REALPOINT>& GetPreview()    const { return m_ptPreview; }
    const std::vector<REALPOINT>& GetResult()     const { return m_ptResult; }
    bool  GetRubberEnd(REALPOINT& pt) const;     // current cursor position

    // ---- convert the finished result into a DXF entity ----
    // arrays are allocated with new[]; release with SplineFreeEntity()
    bool FillEntity(DXFENTSPLINE& ent) const;

private:
    // the ONLY place that knows about the screen <-> world mapping
    bool ScreenToWorld(CPoint pt, REALPOINT& wp);

    void AddPickPoint(const REALPOINT& ptWorld);
    void RebuildPreview();

    // XOR overlay state tracking - erase uses saved content, not rebuilt state
    bool    m_bOnScreen;
    std::vector<REALPOINT> m_ptPreviewOnScreen;
    REALPOINT m_ptCursorOnScreen;
    bool    m_bHasCursorOnScreen;
    void    EraseRulerFromScreen();
    void    DrawRulerToScreen();
    bool BuildCurve(const std::vector<REALPOINT>& src, bool bClosed,
                    double dTol, std::vector<REALPOINT>& out) const;

    SplMode m_eMode;
    bool    m_bActive;
    bool    m_bClosed;
    bool    m_bHasCursor;
    bool    m_bDirty;        // redraw request for the view
    int     m_nDegree;

    double  m_dChordTol;     // final tessellation tolerance
    double  m_dPreviewTol;   // coarser tolerance while dragging
    double  m_dPickTol;      // reject duplicated picks

    REALPOINT              m_ptCursor;
    std::vector<REALPOINT> m_ptPick;
    std::vector<REALPOINT> m_ptPreview;
    std::vector<REALPOINT> m_ptResult;
};

// global helper : releases the arrays allocated by FillEntity()
EMTIO_EXPORT void SplineFreeEntity(DXFENTSPLINE& ent);