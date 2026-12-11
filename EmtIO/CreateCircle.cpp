#include "StdAfx.h"
#include "CreateCircle.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\line.h"
#include "..\mydraw\dimension.h"
#include "..\mydraw\ellipse.h"
//#define ZERO 1e-5

#include "resource.h"

CCreateCircle::CCreateCircle(void)
{
	Initial(0);
	m_ii = 0;
}



CCreateCircle::CCreateCircle(int mode)
{
	//LogWrite(_T("CCreateCircle"),_T("Start"));
//	InitSet();
	Initial(mode);
}

CCreateCircle::CCreateCircle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreateCircle"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	FindThreadStart();
	Initial(mode);
}

CCreateCircle::~CCreateCircle(void)
{
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CIRCLE"),m_stDefault);
	switch(m_mode)
	{
		case CIR_CEN:
		{
			if(m_iLBtnCount == 1)
				DrawRulerFixedCenter(m_pt1st,m_ptCurrentCursor,TRUE);
		}break;
		case CIR_3P:
		case CIR_3P_TAN:
		{
			if(m_iLBtnCount == 2)
			{
				CDPoint ptCen;
				m_pt3rd = m_ptCurrentCursor;
				m_pt3rd = m_pt3rd.Screen2Real(m_pView);
				GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,ptCen,m_rad);
				DrawRuler(ptCen,m_pt1st,m_pt3rd,TRUE);
			}
		}break;
	}

	CString str = _T("**Circle-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	GetThread()->SuspendThread();
//	Sleep(500);
//	FindThreadEnd();
}

void CCreateCircle::Initial(int mode)
{
	CString str;
	SetType(mode);
	switch(mode)
	{
		case CIR_CEN:
		{
			SetCreateMessage(0,IDS_MESSAGE_2);
			SetCreateMessage(1,IDS_MESSAGE_3);
			m_rad = g_GetDefaultValue(CIR_DIA);
			str= _T("**Circle(Cen+Rad)-Start");
		}break;
		case CIR_3P:
		case CIR_3P_TAN:
		{
			SetCreateMessage(0,IDS_MESSAGE_0);
			SetCreateMessage(1,IDS_MESSAGE_53);
			SetCreateMessage(2,IDS_MESSAGE_54);
			str= _T("**Circle(3Point)-Start");
		}break;
	}
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CCreateCircle::Add(CDPoint ptang)
{
	CDraw * pDraw;
	pDraw = NULL;
	switch(m_mode)
	{
		case CIR_CEN:
		{
			if(m_rad > ZERO)
			{
				pDraw = new CCircle(m_pView,m_pt1st,m_rad);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				m_pDArray->m_pUndo->SaveUndo(pDraw);
				m_stDefault.Format(_T("%0.3f"),m_rad * 2);
			}
		}break;
		case CIR_3P:
		{
			if(m_rad > ZERO)
			{
				pDraw = new CCircle(m_pView,m_ptCen,m_rad);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				m_pDArray->m_pUndo->SaveUndo(pDraw);
			}
		}break;
	}
	if(pDraw)
	{
		pDraw->SetRect();
		m_pJustCreated = pDraw;
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
	m_pFind1st = NULL;
	m_iLBtnCount = 0;
}

void CCreateCircle::SetType(int type)
{
	m_mode = type;
	switch(m_mode)
	{
		case CIR_CEN:m_bIsRulerFlag = true;break;
		case CIR_3P:m_bIsRulerFlag = false;break;
	}

}

void CCreateCircle::OnMButtonUp(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount >= 1)
	{
//		DrawRulerFixedCenter(m_pt1st,point,TRUE);
		m_bIsRulerFlag = 1;
	}
}
#if 0
BOOL CCreateCircle::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
TRACE(_T("CCreateLine::OnMouseWheel\n"));
	if(m_iLBtnCount >= 1)
	{
//		m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
		m_bIsRulerFlag = 1;
		m_bWheelDown = true;
	}
	m_ArrSnap.RemoveAll();
	return TRUE;
}
#endif

void CCreateCircle::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if((nFlags == MK_MBUTTON) || (m_bWheelDown == true))
	{
//		DrawRulerFixedCenter(m_pt1st,point,TRUE);
		m_bWheelDown = false;
		m_bIsRulerFlag = 1;
	}
	m_ptCurrentCursor = point;
	switch(m_iLBtnCount)
	{
		case 1:
		{
			if(m_bIsRulerFlag == 1)
				DrawRulerFixedCenter(m_pt1st,point);
		}break;
		case 2:
		{
			if(m_mode == CIR_3P)
			{
				CDPoint ptCen;
				m_pt3rd = point;
				m_pt3rd = m_pt3rd.Screen2Real(m_pView);
				GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,ptCen,m_rad);
				DrawRuler(ptCen,m_pt1st,m_pt3rd);
			}
		}break;
	}
	m_ptLastCursor = point;
//	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
}

void CCreateCircle::OnLButtonDown(UINT nFlags, CPoint point)
{
	int snap = GetSnapMode(nFlags);

	CDPoint ptPick;
	CDraw * pEnt=NULL;
	PICK_RESULT rt;
 	switch(m_iLBtnCount)
	{
		case 0:
		case 1:
		{
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			ProcessInput(ptPick,NULL);
		}break;
		case 2:
		{
			if(m_mode == CIR_3P)
			{
				rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
				if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
				CDPoint tmp;
				tmp = point;
				tmp = tmp.Screen2Real(m_pView);
				GetCenptRad(m_pt1st,m_pt2nd,tmp,m_ptCen,m_rad);
				DrawRuler(m_ptCen,m_pt1st,tmp,TRUE);
			}
			ProcessInput(ptPick,NULL);
		}break;
	}
	return;
}

void CCreateCircle::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
//	CDC * pDC;
//	pDC = m_pMainWnd->GetDC();
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(bKeyIn)
				m_snap1st = FIND_NONE;

			m_iLBtnCount = 1;
			switch(m_mode)
			{
				case CIR_CEN:
				{
					m_bIsRulerFlag = true;
					m_pt1st.CopyFrom(pt);
					DrawRulerFixedCenter(m_pt1st,m_ptCurrentCursor,TRUE);
					SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(1),(PVOID)&m_rad);
				}break;
				case  CIR_3P:
				{
					m_bIsRulerFlag = false;
					m_pt1st.CopyFrom(pt);
					m_pFind1st = pDraw;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
				}break;
			}
//			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		}break;
		case 1:
		{
			if(bKeyIn)
				m_snap2nd = FIND_NONE;
			switch(m_mode)
			{
				case CIR_CEN:
				{
					m_pt2nd = pt;
					if(bKeyIn)
						m_rad = pt.x  / 2.;
					else
						m_rad = m_pt1st.Length(m_pt2nd);

					DrawRulerFixedCenter(m_pt1st,m_ptCurrentCursor,TRUE);
					m_iLBtnCount = 0;
					m_pFind1st = NULL;
					double dia = m_rad * 2;
					g_SetDefaultValue(CIR_DIA,dia);
 					SendMessageCommand(MSG_DOUBLE,MSG_INFO_MINUS_PROMPT,(PVOID)&dia);
					Add(pt);
					m_rad = dia;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
				}break;
				case CIR_3P:
				{
					m_pt2nd.CopyFrom(pt);
					m_bIsRulerFlag = true;
					m_iLBtnCount++;
					m_pFind2nd = pDraw;
					CDPoint ptCen;
					GetCenptRad(m_pt1st,m_pt2nd,m_pt2nd,ptCen,m_rad);
					DrawRuler(ptCen,m_pt1st,m_pt2nd,TRUE);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
				}break;
			}
		}break;
		case 2:
		{
			if(bKeyIn)
				m_snap3rd = FIND_NONE;
			if(m_mode == CIR_3P)
			{
				m_pFind3rd = pDraw;
				m_pt3rd = pt;
				GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,m_ptCen,m_rad);
				DrawRuler(m_ptCen,m_pt1st,m_pt3rd,TRUE);
				SendMessageCommand(MSG_DOUBLE,MSG_INFO_MINUS_PROMPT,(PVOID)&m_rad);
				Add(pt);
			}
			else
			{
				pt.x = g_d2r(pt.x);
				Add(pt);
			}
			m_bIsRulerFlag = false;
			m_iLBtnCount = 0;
		}break; 
	}
}

void CCreateCircle::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 1)
				SetInput(NULL,NULL);
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}


BOOL CCreateCircle::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(str == NULL) return FALSE;
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			switch(m_mode)
			{
				case CIR_CEN:
				{
					if(str == NULL)
						ProcessInput(CDPoint(m_rad,0),NULL,true);
					else if(IsNumeric(str,x))
					{
						ProcessInput(CDPoint(x,x),NULL,TRUE);
					}
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
				}break;
				default:
				{
					if(IsNumeric_XY(str,x,y,FALSE))
						ProcessInput(CDPoint(x,x),NULL,TRUE);
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
				}break;
			}
		}break;
	  case 2:
		{
			if(IsNumeric(str,x))
			{
				ProcessInput(CDPoint(x,x),NULL,TRUE);
			}
			else if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

bool CCreateCircle::ReDraw(int mode)
{
	bool rt=false;
	if((m_bIsRulerFlag) && (m_iLBtnCount > 0))
	{
TRACE("CCreateCircle::ReDraw(int mode)\n");
		DrawRulerFixedCenter(m_pt1st,m_ptLastCursor,TRUE);
		SetPointSnap(FALSE);
//		m_bDrawSnap = FALSE;
//		DrawSnapPoint();
		rt = true;
	}
	SetPointSnap(FALSE);
	return rt;
}


bool CCreateCircle::Escape(int mode/*RT_ESC*/)
{
	bool rt;
	if((m_bIsRulerFlag) && (m_iLBtnCount > 0))
	{
		if((m_mode == CIR_CEN) && (m_iLBtnCount == 1))
			DrawRulerFixedCenter(m_pt1st,m_ptLastCursor,TRUE);
		else if((m_mode == CIR_3P) && (m_iLBtnCount == 2))
		{
			CDPoint tmp;
			tmp = m_ptCurrentCursor;
			tmp = tmp.Screen2Real(m_pView);
			GetCenptRad(m_pt1st,m_pt2nd,tmp,m_ptCen,m_rad);
			DrawRuler(m_ptCen,m_pt1st,tmp,TRUE);
		}
	}
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
	}
	else if(mode == RT_ZOOM_ESC)
	{
		if(m_iLBtnCount >= 0)
		{
			DrawRulerFixedCenter(m_pt1st,m_ptLastCursor);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
	}

	if(m_iLBtnCount >= 0)
		rt = true;
	else
		rt = false;
	return rt;
}

void CCreateCircle::DrawRuler(CDPoint ptCnt, CDPoint ptS, CDPoint ptE, BOOL reset)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);

//  glPushAttrib(GL_ALL_ATTRIB_BITS);
//	glDisable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
//	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

//	glPopMatrix();
//	glMatrixMode(GL_PROJECTION);
//	glPopMatrix();

	glColor3ub(128, 128, 128);

		static CDPoint lastptS(ptS);
		static CDPoint lastCp(ptCnt);
		static CDPoint lastptE(ptE);
		if(reset) 
		{
			lastptS = ptS;
			lastptE = ptE;
			lastCp = ptCnt;
		}
		double rad,angS,angE;
		rad = g_dist(lastCp.x,lastCp.y,lastptS.x,lastptS.y);
		angS = 0;
		angE = PI_2;

		DrawArc03Screen(lastCp,rad,angS,angE,RGB(192,192,192));
		if(!reset)
		{
			rad = g_dist(ptCnt.x,ptCnt.y,ptS.x,ptS.y);
			angS = 0;
			angE = PI_2;
			DrawArc03Screen(ptCnt,rad,angS,angE,RGB(192,192,192));
		}
	glFlush();

	// restore all the drawing modes
//	glPopAttrib();
	glDrawBuffer(GL_BACK);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastptS = ptS;
	lastptE = ptE;
	lastCp = ptCnt;
}



void CCreateCircle::DrawRulerFixedCenter(CDPoint ptCnt, CPoint pt, BOOL reset)
{
	if(m_iLBtnCount == 0) return;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	glColor3ub(128, 128, 128);

	static CPoint last(pt);
	static CDPoint lastCp(ptCnt);
	if(reset) 
	{
	  last = pt;
		lastCp = ptCnt;
	}
	double rad;
	CDPoint ptCursor;
	ptCursor = last;
	ptCursor = ptCursor.Screen2Real(m_pView);
	rad = g_dist(lastCp.x,lastCp.y,ptCursor.x,ptCursor.y);
	DrawArc03Screen(lastCp,rad,0,-0.001,RGB(192,192,192));
	if(!reset)
	{
		ptCursor = pt;
		ptCursor = ptCursor.Screen2Real(m_pView);
		rad = g_dist(lastCp.x,lastCp.y,ptCursor.x,ptCursor.y);
		DrawArc03Screen(lastCp,rad,0,-0.001,RGB(192,192,192));
	}
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glDisable(GL_COLOR_LOGIC_OP);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	last = pt;
	lastCp = ptCnt;
}

///////////////////////////////////////////////////////////////

#include <cmath>
#include <vector>


// One tangency element: a point, a line (two points), or a circle.
enum ApolloType { AP_POINT, AP_LINE, AP_CIRCLE };

struct ApolloElem {
    ApolloType type;
    CDPoint  p;      // POINT: the point;  LINE: p1;  CIRCLE: center
    CDPoint  p2;     // LINE: p2 (second point on the line)
    double     r;      // CIRCLE: radius

    static ApolloElem Point(const CDPoint& pt) {
        ApolloElem e; e.type = AP_POINT; e.p = pt; e.r = 0; return e;
    }
    static ApolloElem Line(const CDPoint& a, const CDPoint& b) {
        ApolloElem e; e.type = AP_LINE; e.p = a; e.p2 = b; e.r = 0; return e;
    }
    static ApolloElem Circle(const CDPoint& c, double rad) {
        ApolloElem e; e.type = AP_CIRCLE; e.p = c; e.r = rad; return e;
    }
};

// ---------------------------------------------------------------------------
// A single tangency condition, written as a constraint on (cx, cy, r).
//
// Every condition can be expressed in the "distance form":
//     dist( center , <feature> )  =  r * kQuad   ( + offset )
// but for solving we use the fact that each is of the form
//     (cx - ux)^2 + (cy - uy)^2  =  (w0 + w1*r)^2      ... a "quadratic form"
// where (ux,uy) is a reference point and (w0,w1) linear-in-r radius.
//
// POINT p:   center is at distance r from p, so p passes through the circle:
//            (cx-px)^2 + (cy-py)^2 = r^2          -> u=p, w0=0,  w1=1
// CIRCLE(O,R), sign s (+1 external, -1 internal):
//            (cx-Ox)^2 + (cy-Oy)^2 = (R + s*r)^2  -> u=O, w0=R,  w1=s
// LINE: handled separately (it is linear, not this quadratic form):
//            s*(a*cx + b*cy + c) = r
// ---------------------------------------------------------------------------

// Normalized implicit line a*x+b*y+c=0 from two points. Returns false if degenerate.
static bool LineImplicit(const CDPoint& p1, const CDPoint& p2,
                         double& a, double& b, double& c)
{
    double dx = p2.x - p1.x, dy = p2.y - p1.y;
    double len = sqrt(dx * dx + dy * dy);
    if (len < 1e-12) return false;
    a = -dy / len; b = dx / len; c = -(a * p1.x + b * p1.y);
    return true;
}

// Solve quadratic A*r^2 + B*r + C = 0 for r; store positive-ish roots in rs[], return count.
static int SolveQuadR(double A, double B, double C, double rs[2])
{
    int n = 0;
    if (fabs(A) < 1e-14) {
        if (fabs(B) > 1e-14) rs[n++] = -C / B;
    } else {
        double disc = B * B - 4.0 * A * C;
        if (disc >= 0.0) {
            double sq = sqrt(disc);
            rs[n++] = (-B + sq) / (2.0 * A);
            rs[n++] = (-B - sq) / (2.0 * A);
        }
    }
    return n;
}

// Verify a candidate circle against one element (point/line/circle), within tol.
static bool VerifyElem(const ApolloElem& e, const CDPoint& c, double r, double tol)
{
    if (e.type == AP_POINT) {
        double d = sqrt((c.x - e.p.x) * (c.x - e.p.x) + (c.y - e.p.y) * (c.y - e.p.y));
        return fabs(d - r) < tol;
    } else if (e.type == AP_CIRCLE) {
        double d = sqrt((c.x - e.p.x) * (c.x - e.p.x) + (c.y - e.p.y) * (c.y - e.p.y));
        return fabs(d - (e.r + r)) < tol || fabs(d - fabs(e.r - r)) < tol;
    } else { // LINE
        double a, b, cc;
        if (!LineImplicit(e.p, e.p2, a, b, cc)) return false;
        double d = fabs(a * c.x + b * c.y + cc);
        return fabs(d - r) < tol;
    }
}

// Build the "quadratic form" (u, w0, w1) for a POINT or CIRCLE element with sign s.
// Returns false for LINE (must be handled as linear).
static bool QuadForm(const ApolloElem& e, double s,
                     double& ux, double& uy, double& w0, double& w1)
{
    if (e.type == AP_POINT) { ux = e.p.x; uy = e.p.y; w0 = 0.0; w1 = 1.0; return true; }
    if (e.type == AP_CIRCLE){ ux = e.p.x; uy = e.p.y; w0 = e.r; w1 = s;   return true; }
    return false; // line
}

// ---------------------------------------------------------------------------
// Core solver. Given 3 elements, find all tangent circles.
// Strategy by how many of the three are LINES (0..3):
//   We always turn two of the three constraints into a linear equation in
//   (cx, cy, r) by subtracting quadratic forms or using line equations, giving
//   two linear equations -> center as linear function of r -> substitute into
//   the third (quadratic) constraint -> quadratic in r.
// Sign combinations are enumerated (each line: 2 sides; each circle: 2 tangency).
// ---------------------------------------------------------------------------
static int SolveApollonius(const ApolloElem& E0,
                           const ApolloElem& E1,
                           const ApolloElem& E2,
                           std::vector<CDCircle2D>& out)
{
    out.clear();
    const ApolloElem* E[3] = { &E0, &E1, &E2 };

    // Sign multiplicity per element: line -> 2, circle -> 2, point -> 1
    int mult[3];
    for (int i = 0; i < 3; ++i)
        mult[i] = (E[i]->type == AP_POINT) ? 1 : 2;

    // Precompute line implicit forms
    double la[3], lb[3], lc[3];
    bool   lineOk[3] = { false, false, false };
    for (int i = 0; i < 3; ++i)
        if (E[i]->type == AP_LINE)
            lineOk[i] = LineImplicit(E[i]->p, E[i]->p2, la[i], lb[i], lc[i]);

    // Each element i, with its sign index si (0..mult-1), yields a "linear-in-(cx,cy,r)"
    // equation of the form:   Lx*cx + Ly*cy + Lr*r = Lk
    // For LINE:   s*(a*cx + b*cy + c) = r  ->  s*a*cx + s*b*cy - r = -s*c
    // For POINT/CIRCLE we cannot get a linear eq alone; instead we get it by
    // SUBTRACTING two quadratic forms. So we handle two families:
    //   - We pick element 2 (index m) as the "quadratic residue" to substitute into.
    //   - Elements 0 and 1 provide two linear equations. A linear equation comes
    //     directly from a LINE; from a POINT/CIRCLE it must be paired (subtracted)
    //     with element m's quadratic form.
    //
    // To keep it uniform, we generate the two linear equations like this:
    //   For k in {0,1}: if E[k] is LINE -> its own linear eq.
    //                   else -> (quadratic form of E[k]) minus (quadratic form of E[m]).
    //   The second requires E[m] to have a quadratic form (POINT or CIRCLE).
    // If E[m] is a LINE, we instead rotate roles so that m points to a non-line.
    // If all three are lines (LLL), handle separately.

    // ---- Special case: all three are lines (LLL) ----
    bool allLine = (E[0]->type == AP_LINE && E[1]->type == AP_LINE && E[2]->type == AP_LINE);
    if (allLine) {
        // center equidistant (=r) from all three lines: intersect two angle bisectors.
        for (int s0 = 0; s0 < 2; ++s0)
        for (int s1 = 0; s1 < 2; ++s1) {
            double sg0 = s0 ? -1.0 : 1.0;
            double sg1 = s1 ? -1.0 : 1.0;
            // s*(a*cx+b*cy+c) = r for line0 and line1; subtract to remove r:
            //   sg0*(a0 cx+b0 cy+c0) - sg1*(a1 cx+b1 cy+c1) = 0   (bisector 0-1)
            // and use line0 vs line2 similarly:
            for (int s2 = 0; s2 < 2; ++s2) {
                double sg2 = s2 ? -1.0 : 1.0;
                // Bisector A: sg0*L0 - sg1*L1 = 0
                double Ax = sg0 * la[0] - sg1 * la[1];
                double Ay = sg0 * lb[0] - sg1 * lb[1];
                double Ac = sg0 * lc[0] - sg1 * lc[1];
                // Bisector B: sg0*L0 - sg2*L2 = 0
                double Bx = sg0 * la[0] - sg2 * la[2];
                double By = sg0 * lb[0] - sg2 * lb[2];
                double Bc = sg0 * lc[0] - sg2 * lc[2];
                double det = Ax * By - Ay * Bx;
                if (fabs(det) < 1e-12) continue;
                double cx = (-Ac * By + Bc * Ay) / det;
                double cy = (-Ax * Bc + Bx * Ac) / det;
                double r = fabs(la[0] * cx + lb[0] * cy + lc[0]);
                if (r <= 1e-9) continue;
                CDCircle2D cir(CDPoint (cx, cy), r);
                if (VerifyElem(E0, cir.center, r, 1e-6) &&
                    VerifyElem(E1, cir.center, r, 1e-6) &&
                    VerifyElem(E2, cir.center, r, 1e-6))
                    out.push_back(cir);
            }
        }
        // dedup below
    }
    else {
        // Choose m = index of an element that has a quadratic form (POINT or CIRCLE),
        // preferably to be the substitution target. Any non-line works.
        int m = -1;
        for (int i = 0; i < 3; ++i)
            if (E[i]->type != AP_LINE) { m = i; break; }
        // m is guaranteed valid here (not all lines).
        int k0 = -1, k1 = -1;
        for (int i = 0; i < 3; ++i) if (i != m) { if (k0 < 0) k0 = i; else k1 = i; }

        // Enumerate sign combinations for all three elements.
        for (int si0 = 0; si0 < mult[0]; ++si0)
        for (int si1 = 0; si1 < mult[1]; ++si1)
        for (int si2 = 0; si2 < mult[2]; ++si2) {
            int si[3] = { si0, si1, si2 };
            double sgn[3];
            for (int i = 0; i < 3; ++i) sgn[i] = (si[i] == 0) ? 1.0 : -1.0;

            // Quadratic form of m: (cx-umx)^2+(cy-umy)^2 = (wm0 + wm1*r)^2
            double umx, umy, wm0, wm1;
            QuadForm(*E[m], sgn[m], umx, umy, wm0, wm1);

            // Build two linear equations (in cx, cy, r): Lx*cx + Ly*cy + Lr*r = Lk
            double Lx[2], Ly[2], Lr[2], Lk[2];
            bool ok = true;

            for (int t = 0; t < 2; ++t) {
                int k = (t == 0) ? k0 : k1;
                if (E[k]->type == AP_LINE) {
                    // s*(a cx + b cy + c) = r
                    if (!lineOk[k]) { ok = false; break; }
                    Lx[t] = sgn[k] * la[k];
                    Ly[t] = sgn[k] * lb[k];
                    Lr[t] = -1.0;
                    Lk[t] = -sgn[k] * lc[k];
                } else {
                    // Subtract quadratic forms: form(k) - form(m):
                    //  (cx-ukx)^2+(cy-uky)^2 - (wk0+wk1 r)^2
                    //   - [ (cx-umx)^2+(cy-umy)^2 - (wm0+wm1 r)^2 ] = 0
                    // Expand -> linear in cx,cy,r:
                    //  -2(ukx-umx)cx -2(uky-umy)cy + (ukx^2+uky^2-umx^2-umy^2)
                    //   - (wk0^2 - wm0^2) - 2(wk0 wk1 - wm0 wm1) r
                    //   - (wk1^2 - wm1^2) r^2  = 0
                    // The r^2 terms cancel only if wk1^2 == wm1^2. For point/circle
                    // w1 is +/-1, so wk1^2 = wm1^2 = 1 -> r^2 cancels. Good.
                    double ukx, uky, wk0, wk1;
                    QuadForm(*E[k], sgn[k], ukx, uky, wk0, wk1);
                    // guard: r^2 coefficient must cancel
                    if (fabs(wk1 * wk1 - wm1 * wm1) > 1e-12) { ok = false; break; }
                    Lx[t] = -2.0 * (ukx - umx);
                    Ly[t] = -2.0 * (uky - umy);
                    Lr[t] = -2.0 * (wk0 * wk1 - wm0 * wm1);
                    Lk[t] = -((ukx*ukx + uky*uky - umx*umx - umy*umy) - (wk0*wk0 - wm0*wm0));
                }
            }
            if (!ok) continue;

            // Solve the 2 linear eqs for cx, cy in terms of r:
            //   Lx0*cx + Ly0*cy = Lk0 - Lr0*r
            //   Lx1*cx + Ly1*cy = Lk1 - Lr1*r
            double det = Lx[0] * Ly[1] - Ly[0] * Lx[1];
            if (fabs(det) < 1e-12) continue;

            // cx = ( (Lk0 - Lr0 r)*Ly1 - Ly0*(Lk1 - Lr1 r) ) / det
            //    = cxr*r + cx0
            double cxr = (-Lr[0] * Ly[1] + Ly[0] * Lr[1]) / det;
            double cx0 = ( Lk[0] * Ly[1] - Ly[0] * Lk[1]) / det;
            // cy = ( Lx0*(Lk1 - Lr1 r) - (Lk0 - Lr0 r)*Lx1 ) / det
            double cyr = (-Lx[0] * Lr[1] + Lr[0] * Lx[1]) / det;
            double cy0 = ( Lx[0] * Lk[1] - Lk[0] * Lx[1]) / det;

            // Substitute into m's quadratic form:
            //  (cx-umx)^2 + (cy-umy)^2 = (wm0 + wm1 r)^2
            //  cx-umx = cxr*r + (cx0-umx);  cy-umy = cyr*r + (cy0-umy)
            double ex = cx0 - umx, ey = cy0 - umy;
            // LHS = (cxr^2+cyr^2) r^2 + 2(cxr ex + cyr ey) r + (ex^2+ey^2)
            // RHS = wm1^2 r^2 + 2 wm0 wm1 r + wm0^2
            double A = (cxr*cxr + cyr*cyr) - (wm1*wm1);
            double B = 2.0*(cxr*ex + cyr*ey) - 2.0*(wm0*wm1);
            double C = (ex*ex + ey*ey) - (wm0*wm0);

            double rs[2];
            int nr = SolveQuadR(A, B, C, rs);
            for (int i = 0; i < nr; ++i) {
                double r = rs[i];
                if (r <= 1e-9) continue;
                CDCircle2D cir;
                cir.center.x = cxr * r + cx0;
                cir.center.y = cyr * r + cy0;
                cir.radius = r;
                if (VerifyElem(E0, cir.center, r, 1e-6) &&
                    VerifyElem(E1, cir.center, r, 1e-6) &&
                    VerifyElem(E2, cir.center, r, 1e-6))
                    out.push_back(cir);
            }
        }
    }

    // Remove near-duplicate solutions
    for (size_t i = 0; i < out.size(); ++i) {
        for (size_t j = out.size(); j-- > i + 1; ) {
            if (fabs(out[i].center.x - out[j].center.x) < 1e-6 &&
                fabs(out[i].center.y - out[j].center.y) < 1e-6 &&
                fabs(out[i].radius   - out[j].radius)   < 1e-6) {
                out.erase(out.begin() + j);
            }
        }
    }
    return (int)out.size();
}

// 픽한 엔티티를 ApolloElem 으로 변환. 순서*타입 무관하게 이거 하나만 통과시킨다.
static bool ToApolloElem(CDraw* pEnt, ApolloElem& out)
{
    if (!pEnt) return false;

    // MyCAM2의 실제 타입 판별 방식으로 (아래는 예시)
    UINT bits = pEnt->GetShapeTypeBits();

    if (bits & MY_POINT) {
        CDPoint p = pEnt->GetOriginPoint();
        out = ApolloElem::Point(CDPoint(p.x, p.y));
        return true;
    }
    if (bits & MY_LINE) {
        CDPoint a = pEnt->GetStartPoint();
        CDPoint b = pEnt->GetEndPoint();
        out = ApolloElem::Line(CDPoint(a.x, a.y), CDPoint(b.x, b.y));
        return true;
    }
    if (bits & (MY_CIRCLE | MY_ARC)) {   // 호도 무한 원으로 취급
        CDPoint c = pEnt->GetCenterPoint();
        double  r = pEnt->GetRadius();
        out = ApolloElem::Circle(CDPoint(c.x, c.y), r);
        return true;
    }
    return false;   // 지원 안 하는 타입
}

// 점에서 원 둘레까지의 거리 (0이면 점이 원 위)
static double DistToOutline(const CDPoint& p, const CDCircle2D& cir)
{
    double dx = p.x - cir.center.x;
    double dy = p.y - cir.center.y;
    double dc = sqrt(dx*dx + dy*dy);
    return fabs(dc - cir.radius);
}

// 세 픽 위치까지의 (원 둘레) 거리 합
static double SumDistThreePicks(const CDCircle2D& cir,
                                const CDPoint& p1,
                                const CDPoint& p2,
                                const CDPoint& p3)
{
    return DistToOutline(p1, cir)
         + DistToOutline(p2, cir)
         + DistToOutline(p3, cir);
}

// 아폴로니우스 해를 세 픽 위치에 가까운 순으로 정렬.
// pick1/2/3: 각 요소(E0/E1/E2)를 선택한 위치.
static int SolveApolloniusSorted3(const ApolloElem& E0,
                                  const ApolloElem& E1,
                                  const ApolloElem& E2,
                                  const CDPoint& pick1,
                                  const CDPoint& pick2,
                                  const CDPoint& pick3,
                                  std::vector<CDCircle2D>& out)
{
    int n = SolveApollonius(E0, E1, E2, out);
    if (n <= 1) return n;

    // 삽입 정렬: 세 픽까지 거리 합 오름차순. <algorithm> 불필요.
    for (size_t i = 1; i < out.size(); ++i) {
        CDCircle2D key = out[i];
        double kd = SumDistThreePicks(key, pick1, pick2, pick3);
        size_t j = i;
        while (j > 0) {
            double pd = SumDistThreePicks(out[j-1], pick1, pick2, pick3);
            if (pd <= kd) break;
            out[j] = out[j-1];
            --j;
        }
        out[j] = key;
    }
    return (int)out.size();
}

/////////////////////////////////////////////////////////
// 원 접원
///////////////////////////////////////////////////
CCreateCircleTangent::CCreateCircleTangent(void)
{
	Initial(0);
}


CCreateCircleTangent::~CCreateCircleTangent(void)
{
	if(m_iLBtnCount == 3)
		DrawTemp(TRUE);
//  for (size_t i = 0; i < m_sols.size(); ++i) delete m_sols[i];
  m_sols.clear();

	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CIRCLE"),m_stDefault);
	CString str = _T("**CCreateCircleTangent-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreateCircleTangent::CCreateCircleTangent(int mode)
{
	//LogWrite(_T("CCreateCircleTangent"),_T("Start"));
//	InitSet();
	Initial(mode);
}

CCreateCircleTangent::CCreateCircleTangent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreateCircleTangent"),_T("Start"));
	CString str = _T("**CCreateCircleTangent-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial(mode);
}

void CCreateCircleTangent::Initial(int mode)
{
	m_ii = 0;
	SetType(mode);
	SetCreateMessage(0,IDS_MESSAGE_9);
	SetCreateMessage(1,IDS_MESSAGE_10);
	SetCreateMessage(2,IDS_MESSAGE_16);
	SetCreateMessage(3,IDS_MESSAGE_159);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	g_SetSnapMode(FALSE);
	FindThreadStart(MY_LINE|MY_ARC|MY_CIRCLE|MY_POINT);
}

void CCreateCircleTangent::SetType(int type)
{
	m_mode = type;
	switch(m_mode)
	{
		case CIR_CEN:m_bIsRulerFlag = true;break;
		case CIR_3P:m_bIsRulerFlag = false;break;
	}

}

void CCreateCircleTangent::OnMButtonUp(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount >= 1)
	{
//		DrawRulerFixedCenter(m_pt1st,point,TRUE);
		m_bIsRulerFlag = 1;
	}
}

BOOL CCreateCircleTangent::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
TRACE(_T("CCreateLine::OnMouseWheel\n"));
	if(m_iLBtnCount >= 1)
	{
//		m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
		m_bIsRulerFlag = 1;
		m_bWheelDown = true;
	}
	return TRUE;
}


void CCreateCircleTangent::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

void CCreateCircleTangent::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	if(m_iLBtnCount == 3)
	{
		ProcessInput(ptPick,NULL);
	}
	else
	{
		CDraw * pDraw;
		pDraw =	GetThreadEle();
		if(pDraw)
		{
			ProcessInput(ptPick,pDraw);
		}
	}
	return;
}

void CCreateCircleTangent::Get3Element()
{
// 사용자가 픽한 3개 (순서 무관, 타입 무관)
// 세 요소를 선택한 위치들 (요소를 픽할 때마다 저장)
	CDPoint pick1(m_pt1st.x, m_pt1st.y);
	CDPoint pick2(m_pt2nd.x, m_pt2nd.y);
	CDPoint pick3(m_pt3rd.x, m_pt3rd.y);
	// 사용자가 픽한 3개 (순서 무관, 타입 무관)
	CDraw* picked[3] = { m_pFind1st, m_pFind2nd, m_pFind3rd };

	ApolloElem elems[3];
	bool ok = true;
	for (int i = 0; i < 3; ++i)
			if (!ToApolloElem(picked[i], elems[i])) { ok = false; break; }

	if (ok) 
	{
		int n = SolveApolloniusSorted3(elems[0], elems[1], elems[2],
																	 pick1, pick2, pick3, m_sols);
		m_iMax = m_sols.size();
		DrawTemp(TRUE);
	}

	//if (n > 0) {
	//    CDCircle2D best = sols[0];   // 세 픽에 가장 가까운 원
			// best.center.x, best.center.y, best.radius
}

void CCreateCircleTangent::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_iLBtnCount = 1;
			m_bIsRulerFlag = false;
			m_pt1st = pt;
			m_pFind1st = pDraw;
//			m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}break;
		case 1:
		{
			m_pt2nd = pt;
			m_bIsRulerFlag = true;
			if(m_pFind1st == pDraw)
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
				return;
			}
			else
			{
				m_pFind2nd = pDraw;
//				m_pFind2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
		}break;
		case 2:
		{
			m_pt3rd = pt;
			if(m_pFind1st == pDraw)
			{
//				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
				return;
			}
			else if(m_pFind2nd == pDraw)
			{
//				m_pFind2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
				return;
			}
			m_pFind3rd = pDraw;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			Get3Element();
		}break; 
		case 3:
		{
			Done();
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			Clear();
		}break;
	}
}

void CCreateCircleTangent::Done()
{
	if(m_ii == m_sols.size()) return;
	CCircle * pCir;
	pCir = new CCircle(m_pView->color,m_pView->layer,m_sols[m_ii].center,m_sols[m_ii].radius);
	pCir->SetRect();
	pCir->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pCir->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pCir);
	m_pDArray->m_pUndo->SaveUndo(pCir);
	DrawTemp(TRUE);
	m_sols.clear();
}

void CCreateCircleTangent::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 3)
				DrawTemp();
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

BOOL CCreateCircleTangent::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(str == NULL) return FALSE;
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			switch(m_mode)
			{
				case CIR_CEN:
				{
					if(IsNumeric(str,x))
					{
						ProcessInput(CDPoint(x,x),NULL,TRUE);
					}
					else if(str == NULL)
						ProcessInput(CDPoint(m_rad,0),NULL,true);
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
				}break;
				default:
				{
					if(IsNumeric_XY(str,x,y,FALSE))
						ProcessInput(CDPoint(x,x),NULL,TRUE);
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
				}break;
			}
		}break;
	  case 2:
		{
			if(IsNumeric(str,x))
			{
				ProcessInput(CDPoint(x,x),NULL,TRUE);
			}
			else if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

bool CCreateCircleTangent::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount == 3)
	{
		DrawTemp(TRUE);
		rt = true;
	}
	return rt;
}


bool CCreateCircleTangent::Escape(int mode/*RT_ESC*/)
{
	bool rt;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 1)
		{
			m_pFind1st->SetSelected(FALSE);
			m_pFind1st = NULL;
		}
		else if(m_iLBtnCount == 2)
		{
			m_pFind2nd->SetSelected(FALSE);
			m_pFind2nd = NULL;
		}
		else if(m_iLBtnCount == 3)
		{
			m_pFind3rd->SetSelected(FALSE);
			m_pFind3rd = NULL;
			DrawTemp(TRUE);
			m_sols.clear();
		}
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
	}
	else if(mode == RT_ZOOM_ESC)
	{
		if(m_iLBtnCount == 3)
		{
			DrawTemp(TRUE);
		}
	}

	if(m_iLBtnCount >= 0)
		rt = true;
	else
		rt = false;
	return rt;
}

void CCreateCircleTangent::DrawTemp(BOOL reset)
{
	if(m_iMax == 0) return;
	CCircle cir;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	cir.SetOriginPoint(m_sols[m_ii].center.x,m_sols[m_ii].center.y);
	cir.SetRadius(m_sols[m_ii].radius);
	cir.DisplaySub(m_pView,COLOR_TEMP_RULER,LINETYPE_RULER);
	if(!reset)
	{
		m_ii = CIRCULATE_0(m_ii,m_iMax);
		cir.SetOriginPoint(m_sols[m_ii].center.x,m_sols[m_ii].center.y);
		cir.SetRadius(m_sols[m_ii].radius);
		cir.DisplaySub(m_pView,COLOR_TEMP_RULER,LINETYPE_RULER);
	}
	glFlush();

	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);
}


///////////////////////////////////////////////////////////
//  직선산위에 원은 중심이 있고 다른 요소에 접하는 원
CCreateTangent_On::CCreateTangent_On(void)
{
	CString str = _T("**Circle_Tangent_On-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	Initial();
	m_ii = 0;
}

CCreateTangent_On::CCreateTangent_On(int mode)
{
	//LogWrite(_T("CCreateCircle"),_T("Start"));
//	InitSet();
	CString str = _T("**Circle_Tangent_On-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	Initial();
}

CCreateTangent_On::CCreateTangent_On(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateCircle"),_T("Start"));
	CString str = _T("**Circle_Tangent_On-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
}

CCreateTangent_On::~CCreateTangent_On(void)
{
	CString str = _T("**Circle_Tangent_On-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateTangent_On::Initial()
{
	FindThreadStart(MY_LINE|MY_ARC|MY_CIRCLE);
	g_SetSnapMode(FALSE);
	ThreadSuspend();
	SetCreateMessage(0,IDS_MESSAGE_4);
	SetCreateMessage(1,IDS_MESSAGE_175);
	SetCreateMessage(2,IDS_MESSAGE_176);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateTangent_On::Add(double rad,CDPoint ptOff,CDraw * pDrawOn,CDraw * pDrawTan)
{
	CDraw * pOff;
	pOff = pDrawTan->Offset(ptOff,rad);
	CDPoint pt1,pt2,ptCen;
	ELEMENT ele;
	pDrawOn->Intersection(pOff,ptCen,pt1,ele);
	if(ele.no == 1)
	{
		CDraw* pCir;
		ptCen = ele.Strp;
		pCir = new CCircle(m_pView,ptCen,rad);
		m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(pCir);
		pCir->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pCir->GetColorRGB());
	}
	else if(ele.no == 2)
	{
		CDraw* pCir;
		if(ptOff.Length(ele.Strp) < ptOff.Length(ele.Endp))
			ptCen = ele.Strp;
		else
			ptCen = ele.Endp;

		pCir = new CCircle(m_pView,ptCen,rad);
		m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(pCir);
		pCir->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pCir->GetColorRGB());
	}
	delete pOff;
	pDrawOn = pDrawTan = NULL;
	m_iLBtnCount = 1;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CCreateTangent_On::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int cnt;
	CDPoint ptPick;
 	switch(m_iLBtnCount)
	{
	case 0:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		break;
		case 1:
		{
			m_pFind1st =	GetThreadFind(m_pt1st);
			if(m_pFind1st)
			{
//				m_pFind1st->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			m_pFind2nd =	GetThreadEle();
			if(m_pFind2nd)
			{
//				m_pFind2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				Add(m_rad,m_pt1st,m_pFind1st,m_pFind2nd);
				SetSelectThread(NULL);
			}
		}break;
	}
	return;
}


void CCreateTangent_On::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 1)
				SetInput(NULL,NULL);
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}


BOOL CCreateTangent_On::SetInput(UINT nChar,LPCTSTR str)
{
	if(m_iLBtnCount == 0)
	{
		if(str == NULL) return FALSE;
		if(IsNumeric(str,m_rad))
		{
			ThreadResume();
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	return TRUE;
}


bool CCreateTangent_On::Escape(int mode/*RT_ESC*/)
{
	bool rt;
	if((m_bIsRulerFlag) && (m_iLBtnCount > 0))
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
	}
	if(m_iLBtnCount >= 0)
		rt = true;
	else
		rt = false;
	return rt;
}

