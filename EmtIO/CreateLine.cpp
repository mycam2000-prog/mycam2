#include "StdAfx.h"
#include "CreateLine.h"

#include "global.h"
#include "..\mydraw\Line.h"

#include "resource.h"
#include "LangApply.h"

CCreateLine::CCreateLine(void)
{
	Initial();
}


CCreateLine::~CCreateLine(void)
{
//	if(m_iLBtnCount	>= 1)
//		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
//	//LogWrite(_T("Line"),_T("End"));
	if(m_iLBtnCount && 3)
	{
		if(g_IsOrthoMode() == FALSE)
			DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	}
	CString str = _T("**Line-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreateLine::CCreateLine(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
//	//LogWrite(_T("Line"),_T("Start"));
	CString str= _T("**Line-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	m_snap = m_pView->snap;
	FindThreadStart();
}

void CCreateLine::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	m_pFistTan = NULL;
	SetCreateMessage(0,IDS_MESSAGE_0);
	SetCreateMessage(1,IDS_MESSAGE_17);
	SetCreateMessage(2,IDS_MESSAGE_45);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}

BOOL CCreateLine::GetTangentPoint()
{
  BOOL ok = FALSE;
  ELEMENT ele,ele1;
	double distMin,distMax;
	m_pFind1st->LineTanC2C(m_pFind1st->GetCenterPoint(),m_pFind1st->GetRadius(),m_pFind2nd->GetCenterPoint(),m_pFind2nd->GetRadius(),ele);
  if(ele.style != 0)
	{
		ok = TRUE;
	 	distMin = m_pt1st.Length(ele.Strp) + m_pt2nd.Length(ele.Endp);
	}
	m_pFind1st->LineTanC2C(m_pFind1st->GetCenterPoint(),-m_pFind1st->GetRadius(),m_pFind2nd->GetCenterPoint(),m_pFind2nd->GetRadius(),ele1);
  if(ele1.style != 0)
	{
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
	return FALSE;
}


void CCreateLine::Add(UINT mode)
{
	double lng;
	lng = m_pt1st.Length(m_pt2nd);
	if(lng > ZERO)
	{
		CDraw * pLine;
		pLine = new CLine (m_pView,m_pt1st,m_pt2nd);
		pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pLine);
		m_pDArray->m_pUndo->SaveUndo(pLine);
		m_pJustCreated = pLine;
//		if(m_iLBtnCount == 1)
//			SetSelectThread(pLine);
	}
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	m_pt1st = m_pt2nd;
	m_ptScreen1st = m_ptScreen2nd;
}


bool CCreateLine::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount >= 1)
	{
		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
		rt = true;
	}
//	DrawSnapPoint();
	if(GetSnapIntersectEnt() != NULL)
		GetSnapIntersectEnt()->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_THD_INT);
	m_pHiLightDrawn = NULL;	// the front-buffer overlay is gone after a full redraw
	SetPointSnap(FALSE);
	return rt;
}

bool CCreateLine::Escape(int mode)
{
	bool rt=false;
	if(m_iLBtnCount >= 1)
	{
		m_ptCurrentCursor = GetOrthoPoint(m_ptCurrentCursor);
		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
		switch(mode)
		{
			case RT_ESC:
			{
				m_snap1st = 0;
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				SetSearchPer_Tan(false);
			}break;
			case RT_ZOOM_ESC:
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				break;
			default:
			{
				m_ArrSnap.RemoveAll();
			}break;
		}
		rt = true;
	}
	else 
	{
		switch(mode)
		{
			case RT_ESC:
			{
				glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(0,0,0));
				m_ArrSnap.RemoveAll();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				rt = false;
			}break;
			case RT_ZOOM_ESC:
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				rt = true;
			break;
		}
	}
	return rt;
}

void CCreateLine::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 0)
	 			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			else
			{
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				point = GetOrthoPoint(point);
				DrawRuler(m_pt1st,point,TRUE);
				SetSearchPer_Tan(false);
			}
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

CPoint CCreateLine::GetOrthoPoint(CPoint pt)
{
	CPoint point = pt;
	if(g_IsOrthoMode() == TRUE)
	{
		m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
		if(abs(m_ptScreen1st.x - pt.x) >= abs(m_ptScreen1st.y - pt.y))
			point.y = m_ptScreen1st.y;
		else
			point.x = m_ptScreen1st.x;
	}
	return point;
}

void CCreateLine::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	switch(m_iLBtnCount)
	{
		case 1:
		case 2:
		{
			if(g_IsOrthoMode() == TRUE)
			{
				point = GetOrthoPoint(point);
				DrawRuler(m_pt1st,point);
			}
			else if(m_pFind2nd)
			{
				CPoint pt;
				pt = m_pt2nd.Real2Screen(m_pView);
				DrawRuler(m_pt1st,pt);
			}
			else
			{
				if(m_snap1st == FIND_TAN)
				{
					m_pt2nd = point;
					m_pt2nd = m_pt2nd.Screen2Real(m_pView);
					ELEMENT ele,ele1;
					CDPoint pt;
					pt = m_pFistTan->LineTangent(m_pt2nd,m_pFistTan->GetCenterPoint(),m_pFistTan->GetRadius(),ele);
					pt = m_pFistTan->LineTangent(m_pt2nd,m_pFistTan->GetCenterPoint(),-m_pFistTan->GetRadius(),ele1);
					if(m_pt1st.Length(ele.Strp) < m_pt1st.Length(ele1.Strp))
						m_pt1st = ele.Strp;
					else
						m_pt1st = ele1.Strp;
				}
				DrawRuler(m_pt1st,point);
			}
		}break;
	}
	m_ptLastCursor = point;
}
void CCreateLine::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_absInc = INPUT_MODE_ABS;

	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;

	switch(m_iLBtnCount)
	{
	case 0:
		{
			// Ctrl 은 이 클래스에서 '재시작' 용도이므로 스냅해제 마스크에서 제외
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지

			m_pt1st =  ptPick;
			m_ptOrg =  ptPick;
			m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
			DrawRuler(m_pt1st, m_ptCurrentCursor, TRUE);
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND, GetCreateMessage(m_iLBtnCount));
			SetPointSnap(FALSE);
			SetSearchPer_Tan(true);
		}
		break;
	case 1:
	case 2:
		{
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, TRUE, MK_SHIFT);
			if(rt != PICK_OK) break;

			m_pt2nd    = ptPick;
			m_pFind2nd = pEnt;
			m_ptScreen2nd = m_pt2nd.Real2Screen(m_pView);
			if(g_IsOrthoMode() == FALSE)
				DrawRuler(m_pt1st, point, TRUE);
			Add(0);
			DrawRuler(m_pt2nd, m_ptCurrentCursor, TRUE);
//			m_ptScreen1st = m_pt1st.Real2Screen(m_pView);

			SendMessageCommand(MSG_COMMAND, GetCreateMessage(m_iLBtnCount));
			if(m_iLBtnCount == 1) m_iLBtnCount++;
			SetPointSnap(FALSE);

			if((nFlags & MK_CONTROL) > 0)
			{
				m_iLBtnCount = 0;
				ResetPickState();
				SendMessageCommand(MSG_COMMAND, GetCreateMessage(m_iLBtnCount));
			}
		}
		break;
	}
	m_ArrSnap.RemoveAll();
	m_ptCurrentCursor = point;
}

void CCreateLine::ProcessInput(int no,CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
//	PostFind(no,pDraw);
	if(no < 0)
		return;
	switch(m_iLBtnCount)
	{
		case 0:
		{
 			if(bKeyIn)
				m_snap1st = FIND_NONE;

			m_pt1st = pt;
			m_ptOrg = pt;
//			pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
			DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pFind1st = pDraw;
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				if(m_absInc == INPUT_MODE_INC)
				{
					pt.x += m_pt1st.x;
					pt.y += m_pt1st.y;
				}
				else if(m_absInc == INPUT_MODE_ANG)
				{
					pt = m_pt1st.Rotate(pt.x*PI_RAD,pt.y);
				}
				m_snap2nd = FIND_NONE;
			}

//			pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_pt2nd = pt;
			m_ptScreen2nd = m_pt2nd.Real2Screen(m_pView);
			m_pFind2nd = pDraw;
//			DrawRuler(m_pt2nd,m_ptCurrentCursor,TRUE);
//			int snap = m_snap2nd;
//			snap = snap << 8;
//			snap += m_snap1st;
			Add(0);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
/*
			if((snap & 0x1010) == 0)
				DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
			else if((snap & 0x1010) > 0)
			{
				m_snap1st = m_snap2nd = FIND_NONE;
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
*/
		}break;
		case 2:
		{
			if(bKeyIn)
			{
				if(m_absInc == INPUT_MODE_INC)
				{
					pt.x += m_pt1st.x;
					pt.y += m_pt1st.y;
				}
				else if(m_absInc == INPUT_MODE_ANG)
				{
					pt = m_pt1st.Rotate(pt.x*PI_RAD,pt.y);
				}
				DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
				m_snap2nd = FIND_NONE;
			}
			m_pt2nd = pt;
			m_ptScreen2nd = m_pt2nd.Real2Screen(m_pView);
			m_iLBtnCount = 2;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pFind2nd = pDraw;
//			DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
			int snap = m_snap2nd;
			snap = snap << 8;
			snap += m_snap1st;
			Add(snap);
			if((snap & 0x1010) == 0)
				DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
		}break;
	}
}

BOOL CCreateLine::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	if(str == NULL) return FALSE;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
			{
				ProcessInput(0,CDPoint(x,y),NULL,TRUE);
			}
		}break;
		case 1:
		{
			if(g_IsOrthoMode() == TRUE)
			{
				double lng,ang;
				if(IsNumeric(str,lng) == TRUE)
				{
					m_pt2nd = m_ptCurrentCursor;
					m_pt2nd = m_pt2nd.Screen2Real(m_pView);
					if(abs(m_ptScreen1st.x - (int)m_ptCurrentCursor.x) >= abs(m_ptScreen1st.y - (int)m_ptCurrentCursor.y))
						m_pt2nd.y = m_pt1st.y;
					else
						m_pt2nd.x = m_pt1st.x;
					ang = m_pt1st.Angle(m_pt2nd);
					m_pt2nd = m_pt1st.Rotate(ang,lng);
					ProcessInput(0,m_pt2nd,NULL,TRUE);
				}
			}
			else	if(IsNumeric_XY(str,x,y,TRUE))
			{
				ProcessInput(0,CDPoint(x,y),NULL,TRUE);
			}
		}break;
		case 2:
		{
			if((str == NULL) || (wcscmp(str,_T("u")) == 0) || (wcscmp(str,_T("U")) == 0))
			{
			}
			else if((wcscmp(str,_T("c")) == 0) || (wcscmp(str,_T("C")) == 0))
			{
				SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
				DrawRuler(m_pt2nd,m_ptCurrentCursor,TRUE);
				m_pt2nd = m_ptOrg;
				m_iLBtnCount = 0;
				Add(FIND_NONE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else if(IsNumeric_XY(str,x,y,TRUE))
			{
				ProcessInput(0,CDPoint(x,y),NULL,TRUE);
			}
		}break;
	}
	return TRUE;
}


void CCreateLine::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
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
	GLfloat fOldLineWidth; glGetFloatv(GL_LINE_WIDTH, &fOldLineWidth);
	glLineWidth(1.0f);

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
	glLineWidth(fOldLineWidth);
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastPivot = pivot;
	last = tail;
}



///////////////////////////////////////////////////////////////
/////////  CCreateLineAngle_Tan
////////////////////////////////////////////////////////////////
CCreateLineAngle_Tan::CCreateLineAngle_Tan(void)
{
	InitSet();
	Initial();
}

CCreateLineAngle_Tan::~CCreateLineAngle_Tan(void)
{
	if(m_iLBtnCount == 1)
	{
		CDPoint ptr,ptn;
		ptr = m_ptCurrentCursor;
		ptr = ptr.Screen2Real(m_pView);
		DrawRuler(ptr,TRUE);
	}
	//LogWrite(_T("CCreateLineExt"),_T("End"));
	g_SetDefaultValue(_ANG_TAN,m_angdeg);
	CString str = _T("**CCreateLineAngle_Tan-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}
CCreateLineAngle_Tan::CCreateLineAngle_Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateLineExt"),_T("Start"));
	CString str = _T("**CCreateLineAngle_Tan-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	FindThreadStart(MY_CIRCLE|MY_ARC);
	g_SetSnapMode(FALSE);
//	g_SendMessageGL_VIEW(ITEM_MASK,PVOID(TRUE));
	Initial();
}

void CCreateLineAngle_Tan::Initial()
{
	SetCreateMessage(0,IDS_MESSAGE_12);
	SetCreateMessage(1,IDS_MESSAGE_98);
	SetCreateMessage(2,IDS_MESSAGE_18);
	m_iLBtnCount = 0;
	m_angdeg = g_GetDefaultValue(_ANG_TAN);
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_angdeg);
	ThreadSuspend();
//					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
}


bool CCreateLineAngle_Tan::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 1)
		{
			ThreadSuspend();
			CDPoint ptr;
			ptr = m_ptCurrentCursor;
			ptr = ptr.Screen2Real(m_pView);
			DrawRuler(ptr,TRUE);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_angdeg);
		}
		else 
			rt = false;
	}
	return rt;
}
void CCreateLineAngle_Tan::Add(CDPoint ptCen,double rad)
{
		CDraw * pLine;
		CDPoint ptr,ptl;
		double ang;
		pLine = new CLine (m_pView,m_pt1st,m_pt2nd,TRUE);
		ptl = pLine->GetNearPoint(ptCen);
		ang = ptCen.Angle(ptl);
		ptr = ptCen.Rotate(ang,rad);
		pLine->Move(ptr.x-ptl.x,ptr.y-ptl.y);
		pLine->SetRect();
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
		pLine->SetLayer(GetACtiveLayer());
		pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(pLine);
}

void CCreateLineAngle_Tan::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick;
	if(m_iLBtnCount == 1)
	{
		m_pFind1st = GetThreadEle();
		if(m_pFind1st)
		{
			ptPick = m_ptCurrentCursor;
			ptPick = ptPick.Screen2Real(m_pView);
			DrawRuler(ptPick,TRUE);
			Add(m_pFind1st->GetOriginPoint(),m_pFind1st->GetRadius());
			DrawRuler(ptPick,TRUE);
		}
	}
}


void CCreateLineAngle_Tan::DrawRuler(CDPoint pivot, BOOL reset)
{
	static CDPoint lastPivot(pivot);
	if(reset)
		lastPivot = pivot;

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glColor3f(0.5f, 0.5f, 0.5f);

	CDPoint pt11,pt12;

	pt11.x = m_pView->WindowRight-5;
	pt11.y = 5;
	pt12.x = 5;
	pt12.y = m_pView->WindowBottom-5;
	pt11 = pt11.Screen2Real(m_pView);
	pt12 = pt12.Screen2Real(m_pView);

	CDPoint pt21,pt22,pts,pte;
	g_polarRad(lastPivot.x,lastPivot.y,m_ang,1.e10,pt21.x,pt21.y);
	g_polarRad(lastPivot.x,lastPivot.y,m_ang,-1.e10,pt22.x,pt22.y);
	MyELEMENT ele;
	g_DetectLine2In(pt11.x,pt11.y,pt12.x,pt12.y,pt21.x,pt21.y,pt22.x,pt22.y,ele);
	m_pt1st.x = ele.ptStart.x;
	m_pt1st.y = ele.ptStart.y;
	m_pt2nd.x = ele.ptEnd.x;
	m_pt2nd.y = ele.ptEnd.y;
	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(m_pt1st.x,m_pt1st.y,m_pt1st.z);
		glVertex3d(m_pt2nd.x,m_pt2nd.y,m_pt2nd.z);
	glEnd();

	if(!reset)
	{
		glColor3f(0.5f, 0.5f, 0.5f);
		g_polarRad(pivot.x,pivot.y,m_ang,1.e10,pt21.x,pt21.y);
		g_polarRad(pivot.x,pivot.y,m_ang,-1.e10,pt22.x,pt22.y);
		g_DetectLine2In(pt11.x,pt11.y,pt12.x,pt12.y,pt21.x,pt21.y,pt22.x,pt22.y,ele);
		pts.x = ele.ptStart.x;
		pts.y = ele.ptStart.y;
		pte.x = ele.ptEnd.x;
		pte.y = ele.ptEnd.y;
		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
			glVertex3d(pts.x,pts.y,pts.z);
			glVertex3d(pte.x,pte.y,pte.z);
		glEnd();
	}

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastPivot = pivot;
}


#if 0
void CCreateLineAngle_Tan::DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset)
{
	static CDPoint lastPivot(pivot);
	static CDPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}
//  CRect rectClient;
//  m_pMainWnd->GetClientRect(&rectClient);

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	CDPoint ptlast = last;
	glColor3ub(128, 128, 128);

	glBegin(GL_LINES);
		glVertex3f((float)lastPivot.x, (float)lastPivot.y, 0.0f);
		glVertex3f((float)ptlast.x, (float)ptlast.y, 0.0f);
	glEnd();

  if(!reset)
	{
		ptlast = tail;
		ptlast = ptlast.Screen2Real(m_pView);
		glBegin(GL_LINES);
			glVertex3f((float)pivot.x, (float)pivot.y, 0.0f);
			glVertex3f((float)tail.x, (float)tail.y, 0.0f);
		glEnd();
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	lastPivot = pivot;
	last = tail;
}
#endif

void CCreateLineAngle_Tan::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 1)
	{
		CDPoint ptr;
		ptr = m_ptCurrentCursor;
		ptr = ptr.Screen2Real(m_pView);
		DrawRuler(ptr);
	}
	m_ptLastCursor = point;
}

bool CCreateLineAngle_Tan::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount == 1)
	{
		CDPoint ptr,ptn;
		ptr = m_ptCurrentCursor;
		ptr = ptr.Screen2Real(m_pView);
		DrawRuler(ptr,TRUE);
	}
	return rt;
}


BOOL CCreateLineAngle_Tan::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL bNum = FALSE;
	CDPoint pt;
 	if(m_iLBtnCount == 0)
	{
		pt = m_ptCurrentCursor;
		pt = pt.Screen2Real(m_pView);
		if(str == NULL)
		{
			m_ang = g_d2r(m_angdeg);
			m_iLBtnCount = 1;
			DrawRuler(pt,TRUE);
			ThreadResume();
		}
		else
		{
			m_stDefault = str;
			if(IsNumeric(str,m_angdeg,true))
			{
				m_ang = g_d2r(m_angdeg);
				m_iLBtnCount = 1;
				DrawRuler(pt,TRUE);
				ThreadResume();
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
		}
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	return TRUE;
}



///////////////////////////////////////////////////////////////
/////////  CCreateLineAngle_Tan_St
////////////////////////////////////////////////////////////////
CCreateLineAngle_Tan_St::CCreateLineAngle_Tan_St(void)
{
	InitSet();
	Initial();
}

CCreateLineAngle_Tan_St::~CCreateLineAngle_Tan_St(void)
{
	//LogWrite(_T("CCreateLineExt"),_T("End"));
	g_SetDefaultValue(_ANG_TAN,m_angdeg);
	CString str = _T("**CCreateLineAngle_Tan-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}
CCreateLineAngle_Tan_St::CCreateLineAngle_Tan_St(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateLineExt"),_T("Start"));
	CString str = _T("**CCreateLineAngle_Tan-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	g_SetSnapMode(FALSE);
	FindThreadStart(MY_CIRCLE|MY_ARC);
	Initial();
}

void CCreateLineAngle_Tan_St::Initial()
{
	SetCreateMessage(0,IDS_MESSAGE_12);
	SetCreateMessage(1,IDS_MESSAGE_98);
	SetCreateMessage(2,IDS_MESSAGE_18);
	m_iLBtnCount = 0;
	m_angdeg = g_GetDefaultValue(_ANG_TAN);
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_angdeg);
	ThreadSuspend();
//					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
}


bool CCreateLineAngle_Tan_St::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 2)
		{
			ThreadSuspend();
			DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
			if(m_pFind1st)
				m_pFind1st->glPlotEntity(m_hdcView,m_hglrc,m_pView,m_pFind1st->GetColorRGB());
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_angdeg);
		}
		else 
			rt = false;
	}
	return rt;
}
void CCreateLineAngle_Tan_St::Add(CDPoint ptCen)
{
		CDraw * pLine;
		m_pt2nd = m_line.GetNearPoint(ptCen);
		pLine = new CLine (m_pView,m_pt1st,m_pt2nd,TRUE);
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
		pLine->SetLayer(GetACtiveLayer());
		pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(pLine);
}

void CCreateLineAngle_Tan_St::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 0)
	{
		m_ang = g_d2r(m_angdeg);
		ThreadResume();
		m_iLBtnCount = 1;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}

void CCreateLineAngle_Tan_St::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;
	CDPoint ptPick;
	switch(m_iLBtnCount)
	{
		case 1:
		{
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
			{
				ptPick = GetThreadNearPoint();
				m_rad = m_pFind1st->GetRadius();
				CDPoint pt1,pt2;
				pt1 = m_pFind1st->GetOriginPoint().Rotate(m_ang + (PI/2.),m_rad);
				pt2 = m_pFind1st->GetOriginPoint().Rotate(m_ang - (PI/2.),m_rad);
				if(ptPick.Length(pt1) < ptPick.Length(pt2))
					m_pt1st = pt1; else m_pt1st = pt2;
	#ifdef _DEBUG
			m_pt1st.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
	#endif
				m_line.SetPoint(m_pt1st);
				m_line.SetPoint(m_pt1st.Rotate(m_ang,10),FALSE);
				DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			m_pt2nd = m_ptCurrentCursor;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			Add(m_pt2nd);
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
	m_ptLastCursor = point;
}

void CCreateLineAngle_Tan_St::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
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
	ptlast = m_line.GetNearPoint(ptlast);

	glBegin(GL_LINES);
		glVertex3f((float)lastPivot.x, (float)lastPivot.y, 0.0f);
		glVertex3f((float)ptlast.x, (float)ptlast.y, 0.0f);
	glEnd();
/*	if(IsPointSnap() == TRUE)
		GetSnapPoint()->Display(m_pView,RGB(0,255,0));
  if(m_pThreadEle)
	{
		m_ptThread.Display(m_pView,RGB(0,255,0));
		SetPointSnap(TRUE);
		m_bDrawSnap = TRUE;
	}
	else
		SetPointSnap(FALSE);
	m_ptOldSnap = m_ptThread;
*/

  if(!reset)
	{
		glColor3ub(128, 128, 128);
		ptlast = tail;
		ptlast = ptlast.Screen2Real(m_pView);
		ptlast = m_line.GetNearPoint(ptlast);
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


void CCreateLineAngle_Tan_St::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 2)
		DrawRuler(m_pt1st,m_ptCurrentCursor);
	m_ptLastCursor = point;
}

bool CCreateLineAngle_Tan_St::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount == 2)
	{
		CDPoint ptr,ptn;
		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	}
	return rt;
}


BOOL CCreateLineAngle_Tan_St::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL bNum = FALSE;
	CDPoint pt;
  if(m_iLBtnCount == 0)
	{
		pt = m_ptCurrentCursor;
		pt = pt.Screen2Real(m_pView);
		if(str == NULL)
		{
			m_ang = g_d2r(m_angdeg);
			m_iLBtnCount = 1;
			ThreadResume();
		}
		else
		{
			m_stDefault = str;
			if(IsNumeric(str,m_angdeg,true))
			{
				m_ang = g_d2r(m_angdeg);
				m_iLBtnCount = 1;
				ThreadResume();
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
		}
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	return TRUE;
}


///////////////////////////////////////////////////////////////
/////////  CCreateLineExt
////////////////////////////////////////////////////////////////
CCreateLineExt::CCreateLineExt(void)
{
	InitSet();
	Initial();
}

CCreateLineExt::~CCreateLineExt(void)
{
	CString str = _T("**LineExtend-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if((m_iLBtnCount == 2) && (m_mode == TYPE_ANGLE))
	{
		CDPoint ptr;
		ptr = m_ptCurrentCursor;
		DrawRuler(ptr.Screen2Real(m_pView),TRUE);
	}
	//LogWrite(_T("CCreateLineExt"),_T("End"));
}
CCreateLineExt::CCreateLineExt(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreateLineExt"),_T("Start"));
	CString str = _T("**LineExtend-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_mode = mode;
	InitSet();
	FindThreadStart();

	Initial();
}

void CCreateLineExt::Initial()
{
	SetCreateMessage(0,IDS_MESSAGE_11);
	SetCreateMessage(1,IDS_MESSAGE_12);
	SetCreateMessage(2,IDS_MESSAGE_39);
	SetCreateMessage(3,IDS_MESSAGE_0);
	SetCreateMessage(4,IDS_MESSAGE_80);
	SetCreateMessage(5,IDS_MESSAGE_113);
	switch(m_mode)
	{
		case -1:
		{ 
			wchar_t ch = g_GetszDefaultLineExt();
			m_stDefault.Format(_T("%c"),ch); 
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
		}break;
		case TYPE_HORI:SetInput(NULL,_T("h"));break;
		case TYPE_VERT:SetInput(NULL,_T("v"));break;
		case TYPE_ANGLE:SetInput(NULL,_T("a"));break;
		case TYPE_PERPEN:SetInput(NULL,_T("p"));break;
		case TYPE_NORMAL:SetInput(NULL,_T("n"));break;
		case TYPE_MIDDLE:SetInput(NULL,_T("m"));break;
		case TYPE_ROTATE:SetInput(NULL,_T("r"));break;
	}
};

void CCreateLineExt::Add(CDraw * pAdd)
{
	double lng;
	lng = m_pt1st.Length(m_pt2nd);
	if(lng > ZERO)
	{
		CDraw *line;
		if(pAdd)
		{
			pAdd->SetRect();
			pAdd->SetLayer(GetACtiveLayer());
			pAdd->glPlotEntity(m_hdcView,m_hglrc,m_pView,pAdd->GetColorRGB());
			m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pAdd);
			m_pDArray->m_pUndo->SaveUndo(pAdd);
		}
		else
		{
			line = new CLine (m_pView,m_pt1st,m_pt2nd,TRUE);
			line->SetRect();
			line->SetLayer(GetACtiveLayer());
			line->glPlotEntity(m_hdcView,m_hglrc,m_pView,line->GetColorRGB());
			m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(line);
			m_pDArray->m_pUndo->SaveUndo(line);
		}
	}
	if(m_pFind1st)
	{
		m_pFind1st->SetSelected(FALSE);
//		m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	if(m_pFind2nd)
	{
//		Sleep(100);
		m_pFind2nd->SetSelected(FALSE);
//		m_pFind2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}

}

void CCreateLineExt::DrawRuler(CDPoint pivot, BOOL reset)
{
	static CDPoint lastPivot(pivot);
	if(reset)
		lastPivot = pivot;

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glColor3f(0.5f, 0.5f, 0.5f);

	CDPoint pt11,pt12;
	if((m_mode == TYPE_ANGLE) || (m_mode == TYPE_PERPEN))
	{
		pt11.x = m_pView->WindowRight-5;
		pt11.y = 5;
		pt12.x = 5;
		pt12.y = m_pView->WindowBottom-5;
		pt11 = pt11.Screen2Real(m_pView);
		pt12 = pt12.Screen2Real(m_pView);

		CDPoint pt21,pt22,pts,pte;
		g_polarRad(lastPivot.x,lastPivot.y,m_ang,99999,pt21.x,pt21.y);
		g_polarRad(lastPivot.x,lastPivot.y,m_ang,-99999,pt22.x,pt22.y);
		MyELEMENT ele;
		g_DetectLine2In(pt11.x,pt11.y,pt12.x,pt12.y,pt21.x,pt21.y,pt22.x,pt22.y,ele);
		m_pt1st.x = ele.ptStart.x;
		m_pt1st.y = ele.ptStart.y;
		m_pt2nd.x = ele.ptEnd.x;
		m_pt2nd.y = ele.ptEnd.y;
		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
			glVertex3d(m_pt1st.x,m_pt1st.y,m_pt1st.z);
			glVertex3d(m_pt2nd.x,m_pt2nd.y,m_pt2nd.z);
		glEnd();
		if(!reset)
		{
			g_polarRad(pivot.x,pivot.y,m_ang,99999,pt21.x,pt21.y);
			g_polarRad(pivot.x,pivot.y,m_ang,-99999,pt22.x,pt22.y);
			g_DetectLine2In(pt11.x,pt11.y,pt12.x,pt12.y,pt21.x,pt21.y,pt22.x,pt22.y,ele);
			pts.x = ele.ptStart.x;
			pts.y = ele.ptStart.y;
			pte.x = ele.ptEnd.x;
			pte.y = ele.ptEnd.y;
			glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(pts.x,pts.y,pts.z);
				glVertex3d(pte.x,pte.y,pte.z);
			glEnd();
		}
	}
	else if(m_mode == TYPE_NORMAL)
	{
		double lng;
		CDPoint pttemp;
		if(m_pFind1st)
			m_pFind1st->IsPtOnLine(lastPivot,pttemp,lng);
		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
			glVertex3d(pttemp.x,pttemp.y,pttemp.z);
			glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
		glEnd();
		if(!reset)
		{
			if(m_pFind1st)
				m_pFind1st->IsPtOnLine(pivot,pttemp,lng);
			glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(pttemp.x,pttemp.y,pttemp.z);
				glVertex3d(pivot.x,pivot.y,pivot.z);
			glEnd();
		}
	/*		if((m_pView->snap & (FIND_END|FIND_MID)) == 0)
			m_pFind1st->IsPtOnLine(lastPivot,pttemp,lng);
		else
		{
 			CDPoint ptTemp;
			m_pFind1st->IsPtOnLine(lastPivot,ptTemp,lng);
			lastPivot = m_pt1st.Rotate(ptTemp.Angle(lastPivot),lng);
		}
		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
			glVertex3d(m_pt1st.x,m_pt1st.y,m_pt1st.z);
			glVertex3d(lastPivot.x,lastPivot.y,lastPivot.z);
		glEnd();
		if(!reset)
		{
			if((m_pView->snap & (FIND_END|FIND_MID)) == 0)
				m_pFind1st->IsPtOnLine(pivot,m_pt1st,lng);
			else
			{
				CDPoint ptTemp;
				m_pFind1st->IsPtOnLine(pivot,ptTemp,lng);
				pivot = m_pt1st.Rotate(ptTemp.Angle(pivot),lng);
			}
			glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
				glVertex3d(m_pt1st.x,m_pt1st.y,m_pt1st.z);
				glVertex3d(pivot.x,pivot.y,pivot.z);
			glEnd();
			m_pt2nd = pivot;
		}
*/
	}

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastPivot = pivot;
}

bool CCreateLineExt::Escape(int mode)
{
	bool rt;
//		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	switch(mode)
	{
		case RT_ESC:
		{
			switch(m_mode)
			{
				case TYPE_HORI:
				case TYPE_VERT:
				{
					if(m_iLBtnCount == 3)
					{
						m_iLBtnCount = 0;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
						return false;
				}break;
				case TYPE_PERPEN:
				{
					if(m_iLBtnCount == 2)
					{
						m_pt1st = m_ptCurrentCursor;
						DrawRuler(m_pt1st.Screen2Real(m_pView),TRUE);
		//				m_bRbutton_tool = FALSE;
					}
					m_iLBtnCount--;
					if(m_iLBtnCount == 1)
					{
						m_pFind1st->SetSelected(FALSE);
						m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
						m_pFind1st = NULL;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
					}
					else if(m_iLBtnCount == 0)
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					ThreadSuspend();
				}break;
				case TYPE_ANGLE:
				{
					if(m_iLBtnCount == 2)
					{
						m_pt1st = m_ptCurrentCursor;
						DrawRuler(m_pt1st.Screen2Real(m_pView),TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(--m_iLBtnCount));
						ThreadSuspend();
					}
					else
						return false;
				}break;
				default : return false;
			}
		}break;
	}
	if(m_iLBtnCount >= 0)
		rt = true;
	else 
		rt = false;
	return rt;
}

void CCreateLineExt::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	switch(m_iLBtnCount)
	{
		case 1:
		{
			m_pt1st = pt;
			if(pDraw)
			{
				switch(pDraw->GetShapeType())
				{
					case ENT_LINE:
					case ENT_ARC:
					case ENT_CIRCLE:
					{
						m_iLBtnCount++;
						m_pFind1st = pDraw;
						m_pFind1st->SetSelected();
//						m_pt1st = pt;
						CDPoint ptOn,ptr;
						ptr = m_ptCurrentCursor;
						ptr = ptr.Screen2Real(m_pView);
						DrawRuler(ptr,TRUE);
//						m_bRbutton_tool = TRUE;
					}break;
					default :
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);break;
				}
			}
			else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);break;
		}break;
		case 2:
		{
			m_pt2nd = pt;
			CDPoint ptr;
			ptr = m_ptCurrentCursor;
			ptr = ptr.Screen2Real(m_pView);
			switch(m_mode)
			{
				case TYPE_MIDDLE:
				{
					int no;
					double lng,ang;
					m_pFind2nd = pDraw;
					CDPoint ptInt;
					ELEMENT ele;
					CDraw * pNew = NULL;
					no = m_pFind1st->Intersection(m_pFind2nd,m_pt2nd,ptInt,ele);
					CString str,strinfo;
					if(no == 0)
					{
						str = EmtLoadString(IDS_MESSAGE_150);
						m_pFind1st->IsPtOnLine(m_pt2nd,ptr,lng);
						ang = m_pFind1st->GetAngle() * PI_DEG;
						double dBB = (ang	- int(ang)) * 60;
						strinfo.Format(str,lng/2,(int)ang,int(dBB),(dBB-int(dBB)) * 60,ang);
						pNew = m_pFind1st->Offset(m_pt2nd,lng/2);
						Add(pNew);
					}
					else
					{
						double sa,ea,ssa,eea,lng;
						sa = ptInt.Angle(m_pt1st);
						ea = ptInt.Angle(m_pt2nd);
						ssa = g_BetweenAng(sa,ea);
						eea = g_BetweenAng(ea,sa);
						str = EmtLoadString(IDS_MESSAGE_261);
						if(ssa < eea)
						{
							m_pt2nd = m_pt1st;
							m_pt1st = ptInt;
							lng = ptInt.Length(m_pt2nd);
							m_pt2nd = ptInt.Rotate(sa+ssa/2,lng);
							ang = ssa * PI_DEG;
							double dBB = (ang	- int(ang)) * 60;
							strinfo.Format(str,(int)ang,int(dBB),(dBB-int(dBB)) * 60,ang,ptInt.x,ptInt.y);
						}
						else
						{
							m_pt1st = ptInt;
							lng = ptInt.Length(m_pt2nd);
							m_pt2nd = ptInt.Rotate(ea+eea/2,lng);
							ang = eea * PI_DEG;
							double dBB = (ang	- int(ang)) * 60;
							strinfo.Format(str,(int)ang,int(dBB),(dBB-int(dBB)) * 60,ang,ptInt.x,ptInt.y);
						}
//						MessageBeep((WORD)-1);
						Add();
					}
					::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strinfo.GetBuffer());
					m_pFind1st = NULL;
					m_pFind2nd = NULL;
					m_iLBtnCount = 1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(4));
				}break;
				case TYPE_PERPEN:
				case TYPE_ANGLE:
				{
					if(pDraw)
					{
						DrawRuler(ptr,TRUE);
						if((pDraw->GetShapeType() == ENT_CIRCLE || pDraw->GetShapeType() == ENT_ARC) && ((m_pView->snap & FIND_TAN) > 0))
						{
							double ang;
							CDPoint pt1,pt2;
							ang = m_ang + (PI / 2);
							pt1.x = pDraw->GetOriginPoint().x + cos(ang) * pDraw->GetRadius();
							pt1.y = pDraw->GetOriginPoint().y + sin(ang) * pDraw->GetRadius();
							ang += PI;
							pt2.x = pDraw->GetOriginPoint().x + cos(ang) * pDraw->GetRadius();
							pt2.y = pDraw->GetOriginPoint().y + sin(ang) * pDraw->GetRadius();
							if(pt.Length(pt1) < pt.Length(pt2))
								pt = pt1;
							else
								pt = pt2;
							DrawRuler(pt,TRUE);
						}
						DrawRuler(pt,TRUE);
						Add();
					}
					else
					{
						DrawRuler(ptr,TRUE);
						DrawRuler(pt,TRUE);
						Add();
					}
				}break;
				case TYPE_NORMAL:
				{
					double lng;
					m_pt2nd = pt;
					m_pFind1st->IsPtOnLine(pt,m_pt1st,lng);
					Add();
//						ThreadSuspend();
/*
						if(pDraw)
						{
							DrawRuler(ptr,TRUE);
							DrawRuler(pt,TRUE);
							m_pt2nd = pt;
							Add();
							DrawRuler(ptr,TRUE);
						}
						else
						{
							if(bKeyIn)
							{
								double lng;
								m_pt2nd = pt;
								m_pFind1st->IsPtOnLine(pt,m_pt1st,lng);
								Add();
							}
							else
							{
								if((m_pView->snap & (FIND_END|FIND_MID)) > 0)
								{
									CDPoint ptTemp;double lng;
									m_pFind1st->IsPtOnLine(m_pt2nd,ptTemp,lng);
									m_pt2nd = m_pt1st.Rotate(ptTemp.Angle(m_pt2nd),lng);
								}
								Add();
								DrawRuler(ptr,TRUE);
							}
						}
*/
				}break;
			}
			if(m_mode == TYPE_ANGLE)
			{
				m_iLBtnCount = 2;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
			}
		}break;
		case 3:
		{
			if(m_mode == TYPE_HORI)
			{
				m_pt1st = pt;
				m_pt2nd = pt;
				m_pt1st.x = 1;
				m_pt2nd.x = m_pView->WindowRight -1;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
				m_pt2nd = m_pt2nd.Screen2Real(m_pView);
				m_pt1st.y = m_pt2nd.y = pt.y;
			}
			else if(m_mode == TYPE_VERT)
			{
				m_pt1st = pt;
				m_pt2nd = pt;
				m_pt1st.y = 1;
				m_pt2nd.y = m_pView->WindowBottom -1;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
				m_pt2nd = m_pt2nd.Screen2Real(m_pView);
				m_pt1st.x = m_pt2nd.x = pt.x;
			}
			Add();
		}break;
		default :
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);break;
	}
}

void CCreateLineExt::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	int snap = 0;
/*	if((nFlags & MK_CONTROL) > 0)
		snap = FIND_NONE;
	else
		snap = m_pView->snap;
*/
	int cnt=-1;
	CDPoint ptPick;
	CDraw * pDraw=NULL;
	switch(m_iLBtnCount)
	{
		case 1:
		{
			switch(m_mode)
			{
				case TYPE_ROTATE:
						pDraw =	GetThreadEle();break;
				case TYPE_PERPEN:
				{
					pDraw =	GetThreadFind(ptPick);
					if(pDraw != NULL)
					{
						ThreadResume();
						pDraw->SetSelected(TRUE);
						m_ang = pDraw->GetAngle() + (PI / 2.);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
					}
				}break;
				case TYPE_NORMAL:
				{
					pDraw =	GetThreadFind(ptPick);
					if(pDraw != NULL)
					{
						ThreadResume();
						pDraw->SetSelected(TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
					}
				}break;
				case TYPE_MIDDLE:
				{
					snap = FIND_NEAR;
					pDraw =	FindItem(snap,point,ptPick,cnt,MY_LINE);
					if(pDraw)
					{
						pDraw->SetSelected(TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(5));
					}
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
				}break;
				case TYPE_ANGLE:
				{
					snap = FIND_NEAR;
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
				}break;
			}
		}break;
		case 2:
		{
			if(m_mode == TYPE_MIDDLE)
			{
				snap = FIND_NEAR;
				pDraw =	FindItem(snap,point,ptPick,cnt,MY_LINE);
				if(pDraw)
				{
					pDraw->SetSelected(TRUE);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
			}
			else
			{
				CDraw * pEnt=NULL;
				PICK_RESULT rt;
				rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
				if(rt != PICK_OK) return;			// PENDING/MULTI/FAIL -> 상태 유지
				cnt = 0;
			}
		}break;
		case 3:
		{
			CDraw * pEnt=NULL;
			PICK_RESULT rt;
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) return;			// PENDING/MULTI/FAIL -> 상태 유지
			cnt = 0;
		}break;
//		default:pDraw =	FindItem(snap,pt,ptPick,cnt,g_GetDrawItemMask());break;
	}
	if(cnt >= 0)
		ProcessInput(ptPick,pDraw);
	return;
}


void CCreateLineExt::OnMouseMove(UINT nFlags, CPoint point)
{
 m_ptCurrentCursor = point;
	CDPoint ptr;
	if((nFlags & MK_MBUTTON) >= 1)
	{
		m_bMiddleBt = TRUE;
	}
	if(((nFlags & MK_MBUTTON) == 0) && (m_bMiddleBt == TRUE))
	{
		if(m_iLBtnCount == 2)
		{
			if(m_mode == TYPE_PERPEN)
			{
//				DrawRuler(ptr.Screen2Real(m_pView),TRUE);
			}
			ptr = m_ptLastCursor;
			m_bMiddleBt = FALSE;
			DrawRuler(ptr.Screen2Real(m_pView),TRUE);
		}
	}
	else if(m_iLBtnCount == 2)
	{
		ptr = point;
		DrawRuler(ptr.Screen2Real(m_pView));
	}
	m_ptLastCursor = point;
}

bool CCreateLineExt::ReDraw(int mode)
{
	bool rt=true;
/*	switch(m_iLBtnCount)
	{
		case 1:
		{
			if(m_mode == TYPE_ANGLE)
			{
				if(mode != MK_MBUTTON)
				{
					CDPoint ptr = m_ptLastCursor;
					DrawRuler(ptr.Screen2Real(m_pView),TRUE);
					rt = true;
				}
			}
		}break;
	}
*/
	return rt;
}


BOOL CCreateLineExt::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	BOOL bNum = FALSE;
	CDPoint pt;
 	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(str == NULL)
				m_stDefault.Format(_T("%c"),g_GetszDefaultLineExt()); 
			else
				m_stDefault = str;
			if(m_stDefault.GetLength() == 1)
			{
				if((m_stDefault == 'H') || (m_stDefault == 'h'))
				{
					m_mode = TYPE_HORI;
					m_ang = 0;
					m_iLBtnCount =3;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
//					m_bRbutton_tool = TRUE;
				}
				else if((m_stDefault == 'V') || (m_stDefault == 'v'))
				{
					m_mode = TYPE_VERT;
					m_iLBtnCount =3;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
				}
				else if((m_stDefault == 'A') || (m_stDefault == 'a'))
				{
					Sleep(10);
					ThreadSuspend();
					m_mode = TYPE_ANGLE;
					m_iLBtnCount =1;
					SetCreateMessage(2,IDS_MESSAGE_23);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
					SetPointSnap(TRUE);
				}
				else if((m_stDefault == 'P') || (m_stDefault == 'p'))
				{
					ThreadSuspend();
					m_mode = TYPE_PERPEN;
					m_iLBtnCount =1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
				}
				else if((m_stDefault == 'N') || (m_stDefault == 'n'))
				{
					ThreadSuspend();
					m_mode = TYPE_NORMAL;
					m_iLBtnCount =1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
				}
				else if((m_stDefault == 'M') || (m_stDefault == 'm'))
				{
					ThreadSuspend();
					m_mode = TYPE_MIDDLE;
					m_iLBtnCount =1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(4));
					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
				}
				else if((m_stDefault == 'R') || (m_stDefault == 'r'))
				{
					m_mode = TYPE_ROTATE;
					m_iLBtnCount =1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
					g_SetszDefaultLineExt(m_stDefault.GetAt(0));
				}
				else	
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_UNKNOWN);
			}
			else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
		}break;
		case 1:
		{
			if(str == NULL) return FALSE;
			if(IsNumeric(str,m_ang,true) && (m_mode == TYPE_ANGLE))
			{
				m_ang = m_ang * PI_RAD;
				DrawRuler(m_ptCurrentCursor,TRUE);
				m_iLBtnCount =2;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadResume();
//				m_bRbutton_tool = TRUE;
			}
		}break;
		case 2:
		{

			switch(m_mode)
			{
				case TYPE_MIDDLE:
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_6);
				}break;
				default:
				{
					if(str == NULL) return FALSE;
					if(IsNumeric_XY(str,x,y,TRUE))
						ProcessInput(CDPoint(x,y),NULL,TRUE);
				}
			}
		}break;
		case 3:
		{
			if(str == NULL) return FALSE;
			if(IsNumeric(str,x,true))
			{
				y=x;
				x += m_pView->Origin_X;
				y += m_pView->Origin_Y;
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			}
		}break;
	}
	return TRUE;
}

BOOL CCreateLineExt::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	m_ptCurrentCursor = pt;
	switch(m_mode)
	{
		case TYPE_ANGLE:
		case TYPE_PERPEN:
		{
			if(m_iLBtnCount == 2)
			{

				CDPoint ptr = m_ptLastCursor;
				DrawRuler(ptr.Screen2Real(m_pView),TRUE);
				ptr = m_ptCurrentCursor;
				DrawRuler(ptr.Screen2Real(m_pView),TRUE);
			}
		}break;
	}
	m_ptLastCursor = pt;
	m_ArrSnap.RemoveAll();
	return TRUE;
}


//////////////////////////////////////////////////////////////////
////  point
///////////////////////////////////////////////////////////
CCreatePoint::CCreatePoint(void)
{
	Initial(MODE_ABS);
	m_pMainWnd = g_pCWnd;
	m_pDArray = g_pDArray;
	m_pView = g_pViewProperty;
}


CCreatePoint::~CCreatePoint(void)
{
	CString str = _T("**Point-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("POINT"),m_stDefault);
}

CCreatePoint::CCreatePoint(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreatePoint"),_T("Start"));
	CString str = _T("**Point-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial(mode);
}

void CCreatePoint::Initial(int mode)
{
//	m_bRbutton_tool = TRUE;
	m_mode = mode;
	switch(m_mode)
	{
		case MODE_ABS:
			SetCreateMessage(0,IDS_MESSAGE_60);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			FindThreadStart(SELECT_POINT);
			break;
		case MODE_INC:
		{
			SetCreateMessage(1,IDS_MESSAGE_23);
			SetCreateMessage(2,IDS_MESSAGE_38);
			m_iLBtnCount = 1;
			m_stDefault = g_GetDefaultChar(POINT_INC);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			FindThreadStart(SELECT_LINE);
		}break;
		case MODE_MID:
		{
			m_iLBtnCount = 3;
			SetCreateMessage(3,IDS_MESSAGE_0);
			SetCreateMessage(4,IDS_MESSAGE_39);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			FindThreadStart(SELECT_LINE);
		}break;
		case MODE_PER:
		{
			m_iLBtnCount = 5;
			SetCreateMessage(5,IDS_MESSAGE_161);
			SetCreateMessage(6,IDS_MESSAGE_39);
			SetCreateMessage(8,IDS_MESSAGE_19);
			g_SetDefaultValue(POINT_PER,1.2);
			m_delta_x = g_GetDefaultValue(POINT_PER);
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_delta_x);
			FindThreadStart(SELECT_POINT);
			ThreadSuspend();
		}break;
		case MODE_CIR:
		{
			m_iLBtnCount = 7;
			SetCreateMessage(7,IDS_MESSAGE_162);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			FindThreadStart(MY_CIRCLE);
			g_SetSnapMode(FALSE);
		}break;
	}
//	SetCreateMessage(1,IDS_MESSAGE_23);
//	SetCreateMessage(2,IDS_MESSAGE_1);
//	SetCreateMessage(3,IDS_MESSAGE_23);
}

void CCreatePoint::Add(double x,double y)
{
		CDraw *mypoint;
		mypoint = new CLinePoint (m_pView,x,y,0);
		m_ptMulti.x = x;
		m_ptMulti.y = y;
//		pPoint = new CLinePoint(m_pView,x,y,0);
//		pPoint->SetLTypeAndLayer(&m_pDArray->m_Table);
		((CLinePoint*)mypoint)->SetRad(g_GetSizePoint()/2.);
		mypoint->SetLayer(GetACtiveLayer());
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(mypoint);
		mypoint->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,mypoint->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(mypoint);
}

void CCreatePoint::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}
/*
bool CCreatePoint::ReDraw(int mode)
{
	bool rt=false;
	SetPointSnap(FALSE);
	return rt;
}
*/

bool CCreatePoint::Escape(int mode)
{
	bool rt=false;
	if(mode == RT_ESC)
	{
		switch(m_iLBtnCount)
		{
			case MODE_INC:
			case MODE_MID:
			{
				rt = false;
			}break;
			default:rt = false;break; 
		}
	}
	else rt = true;
	return rt;
}

void CCreatePoint::OnLButtonDown(UINT nFlags, CPoint point)
{ 
 	CDraw * pDraw=NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
				ProcessInput(ptPick);
		}break;
		case  1: // 상대점
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
			DrawHiLight_Thread(m_hdcView, m_hglrcThread,NULL);
			ThreadSuspend();
			ProcessInput(ptPick);
			m_stDefault = g_GetDefaultChar(POINT_INC);
		}break;
		case  3://중간점 시작
		case  4://중간점 시작
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			ProcessInput(ptPick);
		}break;
		case  6://수직 시작
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(pEntPick == NULL)
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
				break;
			}
			m_pFind1st = pEntPick;
			m_pt1st.CopyFrom(ptPick);
			m_cnt = 0;
			m_iLBtnCount = 8;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			ThreadSuspend();
		}break;
		case  7://원->점
		{
			m_pFind1st =	GetThreadEle();
			if(m_pFind1st)
			{
				DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
				m_pFind1st->ClearSelect();
				m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				CDraw * pPoint;
				pPoint = new CLinePoint(m_pView,m_pFind1st->GetPoint());
				m_pDArray->GetAt(pPoint->GetLayer())->GetHead()->Add(pPoint);
				((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
				pPoint->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pPoint->GetColorRGB());
				m_pUndo = m_pDArray->m_pUndo->SaveUndo(pPoint);
				m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
				m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
			}
		}break;
		case 8:
		{
			ptPick = point;
			ptPick = ptPick.Screen2Real(m_pView);
			ProcessInput(ptPick);
			m_pFind1st = NULL;
//			g_SetSnapDefAbs(FALSE);
			ThreadResume();
			m_iLBtnCount = 6;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		default:
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	m_ArrSnap.RemoveAll();
	return;
}

void CCreatePoint::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 2:
			SetInput(NULL,NULL);break;
		case 4:
		{	
			m_iLBtnCount--;
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
		}break;
		case 1:
		case 5:
			SetInput(NULL,NULL);break;
		case 6:
			m_iLBtnCount--;
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_delta_x);
		break;
		default:
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);break;
	}
}

BOOL CCreatePoint::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	double x,y;
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(str == NULL)
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else if((wcscmp(str,_T("a")) == 0) || (wcscmp(str,_T("A")) == 0))
			{
				Initial(MODE_ABS);
				SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			}
			else if((wcscmp(str,_T("i")) == 0) || (wcscmp(str,_T("I")) == 0))
			{
				Initial(MODE_INC);
				SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			}
			else if((wcscmp(str,_T("m")) == 0) || (wcscmp(str,_T("M")) == 0))
			{
				m_iLBtnCount = 3;
				SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			}
			else if(IsNumeric_XY(str,x,y,TRUE))
				ProcessInput(CDPoint(x,y),TRUE);
		}break;
		case 2:
		{
			if(str == NULL)
			{
				if(IsNumeric_XY(m_stDefault,m_delta_x,m_delta_y,FALSE))
				{
					ProcessInput(CDPoint(m_delta_x,m_delta_y),TRUE);
					g_SetDefaultChar(POINT_INC,m_stDefault.GetBuffer());
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}
			else if(IsNumeric(str,m_delta_x))
			{
				m_stDefault = str;
				m_delta_y = m_delta_x;
				g_SetDefaultChar(POINT_INC,m_stDefault.GetBuffer());
				ProcessInput(CDPoint(m_delta_x,m_delta_y),TRUE);
			}
			else if(IsNumeric_XY(str,m_delta_x,m_delta_y,FALSE))
			{
				m_stDefault = str;
				g_SetDefaultChar(POINT_INC,m_stDefault.GetBuffer());
				ProcessInput(CDPoint(m_delta_x,m_delta_y),TRUE);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 5:
		{
			if(str == NULL)
			{
				if(m_delta_x != 0)
				{
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
					ThreadResume();
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_NOT_ZERO);
			}
			else
			{
				if(IsNumeric(str,m_delta_x))
				{
					if(m_delta_x != 0)
					{
						g_SetDefaultValue(POINT_PER,m_delta_x);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
						ThreadResume();
					}
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_NOT_ZERO);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}
		}break;
		default:SendMessageCommand(MSG_ERROR,IDS_MESSAGE_7);break;
	}
	return TRUE;
}

void CCreatePoint::ProcessInput(CDPoint pt,BOOL bKeyIn)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(bKeyIn)
				m_snap1st = FIND_NONE;
			else
				m_snap1st = m_pView->snap;
			if(m_absInc == INPUT_MODE_INC)
			{
				pt.x += m_ptMulti.x;
				pt.y += m_ptMulti.y;
			}
			Add( pt.x, pt.y);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			m_pt1st.CopyFrom(pt);
			m_iLBtnCount ++;
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
		}break;
		case 2:
		{
			if(bKeyIn)
				m_snap2nd = FIND_NONE;
			else
				m_snap2nd = m_pView->snap;

			g_SendMessageGL_VIEW(RULER_OFF,NULL);
			if(m_absInc == INPUT_MODE_ANG)
			{
				CDPoint pt;
				pt = m_pt1st.Rotate(m_delta_x * PI_RAD,m_delta_y);
				Add(pt.x,pt.y);
			}
			else
				Add(m_pt1st.x + m_delta_x,m_pt1st.y + m_delta_y);

			g_SendMessageGL_VIEW(RULER_ON,NULL);

			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			ThreadResume();
		}break;
		case 3:
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			m_pt1st.CopyFrom(pt);
			break;
		case 4:
		{
			CDPoint ptmid;
			double lng,ang;
//			m_pFind2nd->IsPtOnLine(m_pt1st,m_pt2nd,lng);
			m_pt2nd.CopyFrom(pt);
			ang = m_pt1st.Angle(m_pt2nd);
			lng = m_pt1st.Length(m_pt2nd);
			ptmid = m_pt1st.Rotate(ang,lng/2.);
			Add(ptmid.x,ptmid.y);
			m_pFind1st = NULL;
			m_pFind2nd = NULL;
			m_iLBtnCount = 3;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//			m_bRbutton_tool = TRUE;
			SendMessageCommand(MSG_POINT,MSG_INFO_MINUS_PROMPT,(PVOID)&ptmid);
		}break;
		case 6:
		{
//			m_pt1st = pt;
			CDPoint ptmid;
			double lng,ang;
			if(GetThreadEle())
			{
				GetThreadEle()->IsPtOnLine(pt,m_pt2nd,lng);
				ang = m_pt2nd.Angle(pt);
				ptmid = m_pt1st.Rotate(ang,m_delta_x);
				Add(ptmid.x,ptmid.y);
			}
		}break;
		case 8:
		{
			CDPoint ptmid,ptper;
			double ang;
			m_pFind1st->IsPtOnLine(pt,ptper,ang);
			ang = ptper.Angle(pt);
			ptmid = m_pt1st.Rotate(ang,m_delta_x);
			Add(ptmid.x,ptmid.y);
		}break;
	}
}

