#include "StdAfx.h"
#include "CreateLine_Tan2Tan.h"

#include "global.h"
#include "..\mydraw\Line.h"

#include "resource.h"
#include "LangApply.h"


#include <cmath>
#include <vector>

class CLine;
// Line defined by two points (the two tangent points, one on each circle).
struct CDLine2D {
    CDPoint p1, p2;
    CDLine2D() {}
    CDLine2D(const CDPoint& a, const CDPoint& b) : p1(a), p2(b) {}
};


// Foot of perpendicular from point O onto the normalized line (a,b,c).
// This is the tangent point on the circle centered at O.
static CDPoint FootOnLine(double a, double b, double c, const CDPoint& O)
{
    double s = a * O.x + b * O.y + c;   // signed distance
    CDPoint t;
    t.x = O.x - s * a;
    t.y = O.y - s * b;
    return t;
}

// Choose the tangent line best matching the two pick positions.
// pt1: pick near circle 1, pt2: pick near circle 2.
// Each tangent's p1 is the tangent point on circle 1, p2 on circle 2.
// Returns index of best line, or -1 if none.
static int SelectTangentByPicks(const std::vector<CDLine2D>& lines,
                                const CDPoint& pt1, const CDPoint& pt2)
{
    int best = -1;
    double bestDist = 1e300;

    for (size_t i = 0; i < lines.size(); ++i) {
        double d1x = lines[i].p1.x - pt1.x;
        double d1y = lines[i].p1.y - pt1.y;
        double d2x = lines[i].p2.x - pt2.x;
        double d2y = lines[i].p2.y - pt2.y;

        // 거리 제곱의 합 (sqrt 불필요)
        double dist = (d1x*d1x + d1y*d1y) + (d2x*d2x + d2y*d2y);

        if (dist < bestDist) {
            bestDist = dist;
            best = (int)i;
        }
    }
    return best;
}
// Common tangent lines to circle (O1, R1) and circle (O2, R2).
// Each returned CDLine2D holds the tangent point on circle 1 (p1)
// and the tangent point on circle 2 (p2). Up to 4 lines.
static int SolveCommonTangents(const CDPoint& O1, double R1,
                               const CDPoint& O2, double R2,
                               std::vector<CDLine2D>& lines)
{
    lines.clear();

    double dx = O2.x - O1.x;
    double dy = O2.y - O1.y;
    double d2 = dx * dx + dy * dy;
    if (d2 < 1e-18) return 0;          // concentric: no common tangent
    double d = sqrt(d2);

    // Normalized line (a,b,c): dist to O1 = R1, dist to O2 = s2*R2.
    //   a*dx + b*dy = s2*R2 - R1,  with a*a+b*b = 1.
    for (int si = 0; si < 2; ++si) {
        double s2 = (si == 0) ? 1.0 : -1.0;   // outer, then inner
        double h = s2 * R2 - R1;

        double cosv = h / d;
        if (cosv > 1.0 + 1e-12 || cosv < -1.0 - 1e-12)
            continue;                          // no tangent of this kind
        if (cosv >  1.0) cosv =  1.0;
        if (cosv < -1.0) cosv = -1.0;

        double p = atan2(dy, dx);
        double delta = acos(cosv);

        for (int k = 0; k < 2; ++k) {
            double t = (k == 0) ? (p + delta) : (p - delta);
            if (k == 1 && delta < 1e-9)
                continue;                       // single tangent of this kind

            double a = cos(t);
            double b = sin(t);
            double c = R1 - (a * O1.x + b * O1.y);

            // Tangent points: feet of perpendicular from each center.
            CDPoint t1 = FootOnLine(a, b, c, O1);
            CDPoint t2 = FootOnLine(a, b, c, O2);
            lines.push_back(CDLine2D(t1, t2));
        }
    }

    return (int)lines.size();
}
CCreateLine_Tan2Tan::CCreateLine_Tan2Tan(void)
{
}

CCreateLine_Tan2Tan::CCreateLine_Tan2Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
//	//LogWrite(_T("Line"),_T("Start"));
	CString str= _T("**CCreateLine_Tan2Tan-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	FindThreadStart(MY_CIRCLE|MY_ARC);
	g_SetSnapMode(FALSE);
}

void CCreateLine_Tan2Tan::Initial()
{
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_66);
	SetCreateMessage(1,IDS_MESSAGE_67);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CCreateLine_Tan2Tan::~CCreateLine_Tan2Tan(void)
{
}

void CCreateLine_Tan2Tan::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDraw * pDraw=NULL;
	CDPoint ptPick;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
			{
				m_pt1st = GetThreadNearPoint();
#ifdef _DEBUG
		m_pt1st.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
#endif
				m_rad1st = m_pFind1st->GetRadius();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		case 1:
		{
			m_pFind2nd = GetThreadEle();
//			m_pFind2nd =	FindItem(FIND_NEAR,point,m_pt2nd,cnt,MY_CIRCLE|MY_ARC);
			if(m_pFind2nd) 
			{
				if(m_pFind1st == m_pFind2nd)
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
					break;
				}
				m_pt2nd = GetThreadNearPoint();
#ifdef _DEBUG
		m_pt2nd.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
#endif
				if(GetTangentPoint() == FALSE)
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTAN);
				}
				m_pFind1st = m_pFind2nd = NULL;
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);

		}break;
	}
}

BOOL CCreateLine_Tan2Tan::GetTangentPoint()
{
	BOOL rt = FALSE;;
	std::vector<CDLine2D> lines;
	SolveCommonTangents(m_pFind1st->GetCenterPoint(),m_pFind1st->GetRadius(),m_pFind2nd->GetCenterPoint(),m_pFind2nd->GetRadius(),lines);
	if(lines.size() > 0)
	{
		int no = SelectTangentByPicks(lines,m_pt1st,m_pt2nd);
		CLine * pLine;
		pLine = new CLine(m_pView->color,m_pView->layer,lines[no].p1,lines[no].p2);
		Add(pLine);
		pLine = NULL;
		rt = TRUE;
	}
#if 0
	BOOL ok = FALSE;
  ELEMENT ele,ele1;
	double distMin,distMax;
#ifdef _DEBUG
		m_pt1st.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
		m_pt2nd.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
#endif
	m_pFind1st->LineTanC2C(m_pFind1st->GetCenterPoint(),m_pFind1st->GetRadius(),m_pFind2nd->GetCenterPoint(),m_pFind2nd->GetRadius(),ele);
  if(ele.style != 0)
	{
		ok = TRUE;
	 	distMin = m_pt1st.Length(ele.Strp) + m_pt2nd.Length(ele.Endp);
#ifdef _DEBUG
		ele.Strp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
		ele.Endp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
#endif
	}
	m_pFind1st->LineTanC2C(m_pFind1st->GetCenterPoint(),-m_pFind1st->GetRadius(),m_pFind2nd->GetCenterPoint(),m_pFind2nd->GetRadius(),ele1);
  if(ele1.style != 0)
	{
#ifdef _DEBUG
		ele.Strp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
		ele.Endp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
#endif
	 	distMax = m_pt1st.Length(ele1.Strp) + m_pt2nd.Length(ele1.Endp);
		if(!ok) distMin = distMax;
		ok = TRUE;
		if(distMax < distMin)
		{
			ele = ele1;
			distMin = distMax;
		}
	}

	m_pFind1st->LineTanC2C(m_pFind1st->GetCenterPoint(),m_pFind1st->GetRadius(),m_pFind2nd->GetCenterPoint(),-m_pFind2nd->GetRadius(),ele1);
	if(ele1.style != 0)
	{
#ifdef _DEBUG
		ele.Strp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
		ele.Endp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
#endif
	 	distMax = m_pt1st.Length(ele1.Strp) + m_pt2nd.Length(ele1.Endp);
		if(!ok) distMin = distMax;
		ok = TRUE;
		if(distMax < distMin)
		{
			ele = ele1;
			distMin = distMax;
		}
	}

	m_pFind1st->LineTanC2C(m_pFind1st->GetCenterPoint(),-m_pFind1st->GetRadius(),m_pFind2nd->GetCenterPoint(),-m_pFind2nd->GetRadius(),ele1);
	if(ele1.style != 0)
	{
#ifdef _DEBUG
		ele.Strp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
		ele.Endp.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
#endif
	 	distMax = m_pt1st.Length(ele1.Strp) + m_pt2nd.Length(ele1.Endp);
		if(!ok) distMin = distMax;
		ok = TRUE;
		if(distMax < distMin)
		{
			ele = ele1;
			distMin = distMax;
		}
	}

	if(ok)		
	{
		m_pt1st = ele.Strp;
		m_pt2nd = ele.Endp;
		return TRUE;
	}
#endif
	return rt;
}

///////////////////////////////////////////////////////////////
//한점을 지나고 원에 접하는 직선
//
//
//
//////////////////////////////////////////////////////////////
#include <cmath>
#include <vector>

// Find tangent lines from point pt to circle (O, R).
// Returns tangent points on the circle (0, 1, or 2).
// The tangent line is the line through pt and each returned tangent point.
static int SolveTangentLinesPointCircle(const CDPoint& pt,
                                        const CDPoint& O, double R,
                                        std::vector<CDPoint>& tangentPts)
{
    tangentPts.clear();
    if (R <= 1e-12) return 0;

    double dx = pt.x - O.x;
    double dy = pt.y - O.y;
    double d2 = dx * dx + dy * dy;
    double d = sqrt(d2);                 // distance from center to pt

    if (d < R - 1e-9) return 0;          // pt inside circle: no tangent

    if (fabs(d - R) < 1e-9) {            // pt on circle: single tangent at pt
        tangentPts.push_back(pt);
        return 1;
    }

    // pt outside: tangent length L = sqrt(d^2 - R^2)
    // The tangent point T satisfies: O->T is perpendicular to T->pt.
    // Projection of T onto the O->pt direction is at distance a = R^2 / d from O,
    // with perpendicular offset h = R * L / d.
    double a = R * R / d;
    double h2 = R * R - a * a;
    double h = (h2 > 0.0) ? sqrt(h2) : 0.0;

    // Unit vector from O toward pt
    double ux = dx / d, uy = dy / d;
    // Perpendicular unit vector
    double vx = -uy, vy = ux;

    // Base point on the O->pt line
    double bx = O.x + a * ux;
    double by = O.y + a * uy;

    tangentPts.push_back(CDPoint(bx + h * vx, by + h * vy));
    tangentPts.push_back(CDPoint(bx - h * vx, by - h * vy));
    return 2;
}

CCreateLine_Point2Tan::CCreateLine_Point2Tan(void)
{
}

CCreateLine_Point2Tan::CCreateLine_Point2Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
//	//LogWrite(_T("Line"),_T("Start"));
	CString str= _T("**CCreateLine_Point2Tan-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	FindThreadStart();
}

void CCreateLine_Point2Tan::Initial()
{
	m_no = 0;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_0);
	SetCreateMessage(1,IDS_MESSAGE_74);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CCreateLine_Point2Tan::~CCreateLine_Point2Tan(void)
{
}

void CCreateLine_Point2Tan::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;

	CDraw * pDraw=NULL;
	CDPoint ptPick;
	pEntPick = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			SetItemMask(MY_CIRCLE|MY_ARC);
			m_pt1st.CopyFrom(ptPick);
			m_pt1st.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
			g_SetSnapMode(FALSE);
			DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
			m_iLBtnCount = 1;

			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			m_pFind2nd = GetThreadEle();
			if(m_pFind2nd)
			{
//				DrawRuler(m_pt1st,point,TRUE);
				m_pt2nd = point;
				m_pt2nd = m_pt2nd.Screen2Real(m_pView);
				SolveTangentLinesPointCircle(m_pt1st,m_pFind2nd->GetOriginPoint(),m_pFind2nd->GetRadius(),m_tangentPts);
				if(m_tangentPts.size() > 0)
				{
					if(m_pt2nd.Length(m_tangentPts[0]) < (m_pt2nd.Length(m_tangentPts[1])))
						m_pt2nd = m_tangentPts[0]; else m_pt2nd = m_tangentPts[1];
					Add();
					CPoint ptsc = m_pt2nd.Real2Screen(m_pView);
//					DrawRuler(m_pt1st,ptsc,TRUE);
					SetItemMaskUI();
					g_SetSnapMode(TRUE);
				}
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
	}
}

void CCreateLine_Point2Tan::Add()
{
	double lng;
	lng = m_pt1st.Length(m_pt2nd);
	if(lng > ZERO)
	{
		CDraw * pLine;
		pLine = new CLine (m_pView,m_pt1st,m_pt2nd);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
//		m_pDArray->GetDoc()->UpdateAllViews(NULL);
		pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(pLine);
	}
}
void CCreateLine_Point2Tan::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	pEntPick = NULL;
	if(m_iLBtnCount == 1)
	{
		rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
		if(rtpick != PICK_OK) return;;			// PENDING/MULTI/FAIL -> 상태 유지
		pEntPick = GetThreadEle();
		if(pEntPick)
		{
			CDPoint pt = GetThreadNearPoint();
			SolveTangentLinesPointCircle(m_pt1st,pEntPick->GetOriginPoint(),pEntPick->GetRadius(),m_tangentPts);
			if(m_tangentPts.size() > 0)
			{
				if(pt.Length(m_tangentPts[0]) < pt.Length(m_tangentPts[1]))
					m_ptTan = m_tangentPts[0]; else m_ptTan = m_tangentPts[1];
				CPoint tan = m_ptTan.Real2Screen(m_pView);
				DrawRuler(m_pt1st,tan);
			}
		}
		else
		{
			DrawRuler(m_pt1st,m_ptCurrentCursor);
		}
	}
	m_ptLastCursor = point;
}

bool CCreateLine_Point2Tan::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount >= 1)
	{
		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
		rt = true;
	}
	return rt;
}

void CCreateLine_Point2Tan::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
{
	static CDPoint lastPivot(pivot);
	static CPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}
//  CRect rectClient;
//  m_pMainWnd->GetClientRect(&rectClient);

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	CDPoint ptlast = last;
	glColor3ub(128, 128, 128);
	ptlast = ptlast.Screen2Real(m_pView);

	glBegin(GL_LINES);
		glVertex3f((float)lastPivot.x, (float)lastPivot.y, 0.0f);
		glVertex3f((float)ptlast.x, (float)ptlast.y, 0.0f);
	glEnd();

  if(!reset)
	{
		glColor3ub(128, 128, 128);
		ptlast = tail;
		ptlast = ptlast.Screen2Real(m_pView);
		glBegin(GL_LINES);
			glVertex3f((float)pivot.x, (float)pivot.y, 0.0f);
			glVertex3f((float)ptlast.x, (float)ptlast.y, 0.0f);
		glEnd();
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastPivot = pivot;
	last = tail;
}

