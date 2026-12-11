#include "StdAfx.h"
#include "CreateSpline.h"
#include <math.h>
#include "resource.h"

#include "../mydraw/spline_nurbs.h"

static double SplTrkDist(const REALPOINT& a, const REALPOINT& b)
{
    double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

// ===========================================================================
CCreateSpline::CCreateSpline(void)
{
	Init();
}

CCreateSpline::CCreateSpline(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreatePolygon"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_eMode = (SplMode)mode;
	InitSet();
	Init();
	FindThreadStart();
	Start(m_eMode, 3);
}

CCreateSpline::~CCreateSpline(void)
{
}

void CCreateSpline::Init()
{
    m_eMode       = GetMode();
    m_bActive     = false;
    m_bClosed     = false;
    m_bHasCursor  = false;
    m_bDirty      = false;
    m_nDegree     = 3;
    m_dChordTol   = 1.0e-3;
    m_dPreviewTol = 1.0e-2;
    m_dPickTol    = 1.0e-6;
    m_ptCursor.x = m_ptCursor.y = m_ptCursor.z = 0.0;
		m_dPickMarker = 5.;
		m_pSpline = NULL;
		m_bOnScreen = false;
		m_bHasCursorOnScreen = false;
		SetCreateMessage(0,IDS_MESSAGE_0);
		SetCreateMessage(1,IDS_MESSAGE_1);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}

// ===========================================================================
// screen -> world
// Every other routine of this class works in world coordinates.
// ===========================================================================
bool CCreateSpline::ScreenToWorld(CPoint pt, REALPOINT& wp)
{
    if (m_pView == NULL) return false;
		CDPoint ptr;
    ptr = pt;                          // REALPOINT::operator = (CPoint)
    ptr = ptr.Screen2Real(m_pView);
		wp.x = ptr.x;
		wp.y = ptr.y;
		wp.z = ptr.z;
    return true;
}

// ===========================================================================
// session
// ===========================================================================
void CCreateSpline::Start(SplMode mode, int nDegree)
{
    m_eMode      = mode;
    m_bActive    = true;
    m_bClosed    = false;
    m_bHasCursor = false;
    m_bDirty     = true;
    m_nDegree    = (nDegree >= 1 && nDegree <= 10) ? nDegree : 3;
    m_ptPick.clear();
    m_ptPreview.clear();
    m_ptResult.clear();
    // pre-warm tessellator: first call to DxfSplineToPolyline has one-time init cost
    {
        REALPOINT wp0, wp1;
        wp0.x = 0.0; wp0.y = 0.0; wp0.z = 0.0;
        wp1.x = 1.0; wp1.y = 0.0; wp1.z = 0.0;
        std::vector<REALPOINT> wpts(2), wout;
        wpts[0] = wp0; wpts[1] = wp1;
        BuildCurve(wpts, false, m_dPreviewTol, wout);
    }
}

void CCreateSpline::Cancel()
{
    m_bActive    = false;
    m_bHasCursor = false;
    m_bDirty     = true;
    m_ptPick.clear();
    m_ptPreview.clear();
}

void CCreateSpline::SetDegree(int n)
{
    if (n < 1)  n = 1;
    if (n > 10) n = 10;
    m_nDegree = n;
    RebuildPreview();
    m_bDirty = true;
}

void CCreateSpline::SetClosed(bool b)
{
    m_bClosed = b;
    RebuildPreview();
    m_bDirty = true;
}

bool CCreateSpline::GetRubberEnd(REALPOINT& pt) const
{
    if (!m_bActive || !m_bHasCursor) return false;
    pt = m_ptCursor;
    return true;
}

// ===========================================================================
// mouse events
// ===========================================================================
void CCreateSpline::AddPickPoint(const REALPOINT& ptWorld)
{
    // reject a pick that lands on the previous one (a zero length segment
    // makes the interpolation matrix singular)
    if (!m_ptPick.empty())
    {
        if (SplTrkDist(ptWorld, m_ptPick[m_ptPick.size() - 1]) <= m_dPickTol)
            return;
    }

    m_ptPick.push_back(ptWorld);
    m_ptCursor   = ptWorld;
    m_bHasCursor = true;
    RebuildPreview();
    m_bDirty = true;
}

bool CCreateSpline::ReDraw(int mode)
{
	m_bOnScreen = false;
	DrawRulerToScreen();
	return true;
}

void CCreateSpline::EraseRulerFromScreen()
{
    if (!m_bOnScreen) return;
    std::vector<REALPOINT> savePrev = m_ptPreview;
    REALPOINT saveCursor = m_ptCursor;
    bool saveHasCursor = m_bHasCursor;
    m_ptPreview  = m_ptPreviewOnScreen;
    m_ptCursor   = m_ptCursorOnScreen;
    m_bHasCursor = m_bHasCursorOnScreen;
    DrawRuler();
    m_ptPreview  = savePrev;
    m_ptCursor   = saveCursor;
    m_bHasCursor = saveHasCursor;
    m_bOnScreen  = false;
}

void CCreateSpline::DrawRulerToScreen()
{
    DrawRuler();
    m_ptPreviewOnScreen  = m_ptPreview;
    m_ptCursorOnScreen   = m_ptCursor;
    m_bHasCursorOnScreen = m_bHasCursor;
    m_bOnScreen = true;
}

bool CCreateSpline::DrawRulerCtrlPoint_line()
{
  HDC   hDC   = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
 
  wglMakeCurrent(m_hdcView, m_hglrc);
  glDrawBuffer(GL_FRONT);
  glEnable(GL_COLOR_LOGIC_OP);
  glLogicOp(GL_XOR);
  const std::vector<REALPOINT>& pick = GetPickPoints();

		glColor3f(0.5f, 0.5f, 0.5f);
		if (!pick.empty())
		{
				glBegin(GL_LINE_STRIP);
				glVertex2d(pick[0].x, pick[0].y);
				for (size_t i = 1; i < pick.size(); i++)
					glVertex2d(pick[i].x, pick[i].y);
				glEnd();
		}

    // --------------------------------------------------------
    // 2. ?? ?? ???? ? ????(+)  ??? m_dPickMarker (???? ????)
    // --------------------------------------------------------
		glColor3f(1.0f, 1.0f, 0.f);
TRACE(_T("size = %d\n"),pick.size());
    if (!pick.empty())
    {
        const double R = m_dPickMarker;
 
        glBegin(GL_LINES);
        for (size_t i = 0; i < pick.size(); i++)
        {
            double x = pick[i].x, y = pick[i].y;
            glVertex2d(x - R, y);  glVertex2d(x + R, y);   // ????
            glVertex2d(x, y - R);  glVertex2d(x, y + R);   // ????
        }
        glEnd();
    }
 

  glFlush();
  glDisable(GL_COLOR_LOGIC_OP);
  glDrawBuffer(GL_BACK);
 
  wglMakeCurrent(hDC, hglRC);
 return true;
}

bool CCreateSpline::DrawRuler(BOOL reset)
{
    if (m_pView == NULL) return false;
    RebuildPreview();
 
    // ---- ???? ?????? ??? ----
    HDC   hDC   = wglGetCurrentDC();
    HGLRC hglRC = wglGetCurrentContext();
 
    wglMakeCurrent(m_hdcView, m_hglrc);
    // Set up world-space projection explicitly for consistent XOR
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(m_pView->ViewLeft, m_pView->ViewRight,
            m_pView->ViewBottom, m_pView->ViewTop, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
 
    // ---- front buffer ?? XOR ???? ??? ----
    glDrawBuffer(GL_FRONT);
    glEnable(GL_COLOR_LOGIC_OP);
    glLogicOp(GL_XOR);
 
    // XOR ????? (R=1 G=1 B=0). ???? ??? ?? ?? = ???? ?????? ????(?????)
    glColor3f(1.0f, 1.0f, 0.0f);
 
 //   glDisable(GL_DEPTH_TEST);   // rubber-band ?? ??? ????
 
    // --------------------------------------------------------
    // 1. ??????? ???o??? ??
    // --------------------------------------------------------
    const std::vector<REALPOINT>& prev = GetPreview();
    if (prev.size() >= 2)
    {
        glBegin(GL_LINE_STRIP);
        for (size_t i = 0; i < prev.size(); i++)
            glVertex2d(prev[i].x, prev[i].y);
        glEnd();
    }
/* 
    // --------------------------------------------------------
    // 2. ?? ?? ???? ? ????(+)  ??? m_dPickMarker (???? ????)
    // --------------------------------------------------------
TRACE(_T("size = %d\n"),pick.size());
    if (!pick.empty())
    {
        const double R = m_dPickMarker;
 
        glBegin(GL_LINES);
        for (size_t i = 0; i < pick.size(); i++)
        {
            double x = pick[i].x, y = pick[i].y;
            glVertex2d(x - R, y);  glVertex2d(x + R, y);   // ????
            glVertex2d(x, y - R);  glVertex2d(x, y + R);   // ????
        }
        glEnd();
    }
*/
    // ruler: straight line from last pick to cursor
    glColor3f(0.5f, 0.5f, 0.5f);
    {
        const std::vector<REALPOINT>& pick = GetPickPoints();
        REALPOINT ptEnd;
        if (!pick.empty() && GetRubberEnd(ptEnd))
        {
            glBegin(GL_LINES);
            glVertex2d(pick[pick.size() - 1].x, pick[pick.size() - 1].y);
            glVertex2d(ptEnd.x, ptEnd.y);
            glEnd();
        }
    }
    // ---- ???? ----
    glFlush();
//    glEnable(GL_DEPTH_TEST);
    glDisable(GL_COLOR_LOGIC_OP);
    glDrawBuffer(GL_BACK);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
 
    wglMakeCurrent(hDC, hglRC);
 
    return true;
}
 
void CCreateSpline::OnLButtonDown(UINT nFlags, CPoint point)
{
    REALPOINT ptPick;

		m_pFind1st = GetThreadEle();
		if(m_pFind1st)
		{
			m_pt1st = GetThreadPoint();
		}
		else
		{
			m_pt1st = point;
			m_pt1st = m_pt1st.Screen2Real(m_pView);
		}
//		m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
    if (!m_bActive) return;
		ptPick = m_pt1st.ConvertRealPoint();
    EraseRulerFromScreen();
    AddPickPoint(ptPick);
		if (m_pMainWnd) m_pMainWnd->Invalidate(FALSE);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		m_ptCurrentCursor = point;
}

void CCreateSpline::OnMouseMove(UINT nFlags, CPoint point)
{
		m_ptCurrentCursor = point;
    REALPOINT ptPick;
		CDPoint pt;
		if (!m_bActive || m_ptPick.empty()) return;

		pt = point;
		pt = pt.Screen2Real(m_pView);
		ptPick = pt.ConvertRealPoint();
    m_ptCursor   = ptPick;
    m_bHasCursor = true;
		if(IsTRUEING(nFlags,MK_MBUTTON) == TRUE)
			DrawRulerCtrlPoint_line();
    m_bDirty = true;
    m_ptLastCursor = point;
		if (m_pMainWnd) m_pMainWnd->Invalidate(FALSE);
}

void CCreateSpline::OnRButtonDown(UINT nFlags, CPoint point)
{
  m_ptCurrentCursor = point;
	REALPOINT ptPick;
	CDPoint pt;
	pt = point;
	pt = pt.Screen2Real(m_pView);
	ptPick = pt.ConvertRealPoint();
  AddPickPoint(ptPick);


  if (!m_bActive) return;

  // right button ends the command, exactly like AutoCAD
  OnFinish();
  m_bDirty = true;
}

// ===========================================================================
// key events
// ===========================================================================
void CCreateSpline::OnKeyDown(UINT nChar)
{
    if (!m_bActive) return;

    switch (nChar)
    {
    case VK_ESCAPE:
        Cancel();
        break;

    case VK_RETURN:
    case VK_SPACE:
        OnFinish();
        m_bDirty = true;
        break;

    case VK_BACK:
    case 'U':
        OnUndo();
        break;

    case 'C':
        OnToggleClose();
        break;

    default:
        break;
    }
}

// ===========================================================================
// editing commands
// ===========================================================================
void CCreateSpline::OnUndo()
{
    if (!m_bActive || m_ptPick.empty()) return;

    EraseRulerFromScreen();
    m_ptPick.pop_back();
    if (m_ptPick.empty()) m_bHasCursor = false;
    m_bDirty = true;
    if (m_pMainWnd) m_pMainWnd->Invalidate(FALSE);
}

void CCreateSpline::OnToggleClose()
{
    if (!m_bActive) return;

    m_bClosed = !m_bClosed;
    RebuildPreview();
    m_bDirty = true;
}

bool CCreateSpline::OnFinish()
{
    if (!m_bActive) return false;

    m_ptResult.clear();
    if ((int)m_ptPick.size() < 2)
    {
        Cancel();
        return false;
    }

    if (!BuildCurve(m_ptPick, m_bClosed, m_dChordTol, m_ptResult))
    {
        Cancel();
        return false;
    }

    DrawRulerCtrlPoint_line();        // ??? ???????? + ??? ???? ?????

    // ---- CSpline_NURBS ???? ----
    if (m_pSpline)
    {
        delete m_pSpline;
        m_pSpline = NULL;
    }

    m_pSpline = new CSpline_NURBS();

    DXFENTSPLINE ent;
    if (FillEntity(ent))
    {
        ENTITYHEADER header;
        memset(&header, 0, sizeof(header));
        header.Color = m_pView->color;
        header.Layer = m_pView->layer;
        header.EntityType = ENT_SPLINE;
        m_pSpline->SetEntityHeader(&header);

        m_pSpline->SetContorlPoint(&ent);
        m_pSpline->glPlotEntity(m_hdcView, m_hglrc, m_pView, m_pSpline->GetColorRGB());
        m_pSpline->SetRect();

        SplineFreeEntity(ent);
    }

    // ---- ?????? ???? ???? (??? ??????? ?????) ----
    m_ptPick.clear();
    m_ptPreview.clear();
    m_bHasCursor = false;

    // ---- ?????? ????? ??? ----
    if (m_pSpline != NULL && m_pDArray != NULL)
    {
        m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(m_pSpline);
        m_pDArray->m_pUndo->SaveUndo(m_pSpline);
        m_pSpline = NULL;
    }
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
    Start();
    return true;
}
// ===========================================================================
// preview
// ===========================================================================
void CCreateSpline::RebuildPreview()
{
    std::vector<REALPOINT> src;
    size_t i;

    m_ptPreview.clear();
    if (!m_bActive || m_ptPick.empty()) return;

    for (i = 0; i < m_ptPick.size(); i++) src.push_back(m_ptPick[i]);

    // append the rubber band end point
    if (m_bHasCursor && SplTrkDist(m_ptCursor, src[src.size() - 1]) > m_dPickTol)
        src.push_back(m_ptCursor);

    if (src.size() < 2)
    {
        m_ptPreview = src;
        return;
    }

    // coarser tolerance while dragging keeps the redraw smooth
    if (!BuildCurve(src, m_bClosed, m_dPreviewTol, m_ptPreview))
        m_ptPreview = src;              // fall back to the pick polyline
}

// ===========================================================================
// curve construction : reuses the DXF spline evaluator
// ===========================================================================
bool CCreateSpline::BuildCurve(const std::vector<REALPOINT>& src, bool bClosed,
                               double dTol, std::vector<REALPOINT>& out) const
{
    DXFENTSPLINE ent;
    int n = (int)src.size();
    int deg = m_nDegree;

    out.clear();
    if (n < 2) return false;

    if (deg >= n) deg = n - 1;
    if (deg < 1)  deg = 1;

    DxfSplineClearEntity(ent);
    ent.Degree = deg;
    ent.Flag   = (unsigned short)(DXF_SPL_PLANAR | (bClosed ? DXF_SPL_CLOSED : 0));

    if (m_eMode == MODE_FIT)
    {
        // picked points are fit points -> interpolate control points
        ent.pFitPt      = (PREALPOINT)&src[0];
        ent.nFitPt      = n;
    }
    else
    {
        // picked points are control points -> uniform clamped knots are
        // rebuilt automatically because pKnotValue is NULL
        ent.pCtrPt      = (PREALPOINT)&src[0];
        ent.nControlPt  = n;
    }

    // interactive splines are never rational, so no weight array is passed
    return DxfSplineToPolyline(&ent, dTol, out, NULL);
}

// ===========================================================================
// export to a DXF entity
// ===========================================================================
bool CCreateSpline::FillEntity(DXFENTSPLINE& ent) const
{
    DXFSPLWORK w;
    DXFENTSPLINE tmp;
    int i, n, deg;

    DxfSplineClearEntity(ent);
    n = (int)m_ptPick.size();
    if (n < 2) return false;

    deg = m_nDegree;
    if (deg >= n) deg = n - 1;
    if (deg < 1)  deg = 1;

    DxfSplineClearEntity(tmp);
    tmp.Degree = deg;
    tmp.Flag   = (unsigned short)(DXF_SPL_PLANAR | (m_bClosed ? DXF_SPL_CLOSED : 0));
    if (m_eMode == MODE_FIT)
    {
        tmp.pFitPt = (PREALPOINT)&m_ptPick[0];
        tmp.nFitPt = n;
    }
    else
    {
        tmp.pCtrPt     = (PREALPOINT)&m_ptPick[0];
        tmp.nControlPt = n;
    }

    // build the normalized NURBS data, then store it as real entity arrays
    if (!DxfSplineBuildWork(&tmp, w, NULL)) return false;

    ent.Degree       = w.p;
    ent.Flag         = tmp.Flag;
    ent.nControlPt   = (int)w.P.size();
    ent.nKnot        = (int)w.U.size();
    ent.TolKnot      = 1.0e-7;
    ent.TolContolPt  = 1.0e-7;
    ent.TolFitPt     = 1.0e-10;

    ent.pCtrPt = new REALPOINT[ent.nControlPt];
    for (i = 0; i < ent.nControlPt; i++) ent.pCtrPt[i] = w.P[i];

    ent.pKnotValue = new double[ent.nKnot];
    for (i = 0; i < ent.nKnot; i++) ent.pKnotValue[i] = w.U[i];

    if (m_eMode == MODE_FIT)
    {
        ent.nFitPt = n;
        ent.pFitPt = new REALPOINT[n];
        for (i = 0; i < n; i++) ent.pFitPt[i] = m_ptPick[i];
    }
    return true;
}

// ===========================================================================
void SplineFreeEntity(DXFENTSPLINE& ent)
{
    if (ent.pCtrPt)     { delete [] ent.pCtrPt;     ent.pCtrPt = NULL; }
    if (ent.pFitPt)     { delete [] ent.pFitPt;     ent.pFitPt = NULL; }
    if (ent.pKnotValue) { delete [] ent.pKnotValue; ent.pKnotValue = NULL; }
    if (ent.pWeight)    { delete[] ent.pWeight;    ent.pWeight = NULL; }  // ?? ???
	    ent.nControlPt = ent.nFitPt = ent.nKnot = ent.nWeight = 0;
}
