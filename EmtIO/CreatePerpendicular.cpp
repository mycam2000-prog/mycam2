#include "StdAfx.h"
#include "CreatePerpendicular.h"

#include "resource.h"
#include "LangApply.h"

CCreatePerpendicular::CCreatePerpendicular(void)
{
}
CCreatePerpendicular::CCreatePerpendicular(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreateLineExt"),_T("Start"));
	CString str = _T("**CCreatePerpendicular-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_mode = mode;
	InitSet();
	FindThreadStart();
	Initial();
}



CCreatePerpendicular::~CCreatePerpendicular(void)
{
}

void CCreatePerpendicular::Initial()
{
	SetCreateMessage(0,IDS_MESSAGE_39);
	SetCreateMessage(1,IDS_MESSAGE_75);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	g_SetSnapMode(FALSE);
}

void CCreatePerpendicular::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 0)
	{
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
	else if(m_iLBtnCount == 1)
	{
		DrawRuler(GetCurrentPoint_UCS(),m_ptMove,TRUE);
		m_iLBtnCount = 0;
		g_SetSnapMode(FALSE);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}

void CCreatePerpendicular::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;
	CDPoint pt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
			{
				pt = m_pFind1st->GetNearPoint(GetCurrentPoint_UCS());
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				g_SetSnapMode(TRUE);
				DrawRuler(GetCurrentPoint_UCS(),pt,TRUE);
			}
		}break;
		case 1:
		{
			pt = m_pFind1st->GetNearPoint(GetCurrentPoint_UCS());
			DrawRuler(GetCurrentPoint_UCS(),pt,TRUE);
			m_pt1st = GetPickPoint_UCS();
			m_pt2nd = m_pFind1st->GetNearPoint(m_pt1st);
			Add();
			DrawRuler(m_pt1st,m_pt2nd,TRUE);
		}break;
	}
	m_ptLastCursor = point;
}

void CCreatePerpendicular::Add()
{
	CLine * line;
	line = new CLine (m_pView,m_pt1st,m_pt2nd,TRUE);
	line->SetRect();
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(line);
	line->SetLayer(GetACtiveLayer());
	line->glPlotEntity(m_hdcView,m_hglrc,m_pView,line->GetColorRGB());
	m_pDArray->m_pUndo->SaveUndo(line);
}

void CCreatePerpendicular::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if((m_iLBtnCount == 1) && (m_ptCurrentCursor != m_ptLastCursor))
	{
  
		m_ptMove = m_pFind1st->GetNearPoint(GetCurrentPoint_UCS());
		DrawRuler(m_ptMove,GetCurrentPoint_UCS());
	}
	m_ptLastCursor = point;
}

bool CCreatePerpendicular::Escape(int mode)
{
	bool rt = false;
	if(m_iLBtnCount == 1)
	{
		DrawRuler(GetCurrentPoint_UCS(),m_ptMove,TRUE);
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		g_SetSnapMode(FALSE);
		m_pFind1st = NULL;
		rt = true;
	}
	return rt;
}

bool CCreatePerpendicular::ReDraw(int mode)
{
	bool rt=true;
	if(m_iLBtnCount == 1)
	{
		DrawRuler(GetCurrentPoint_UCS(),m_ptMove,TRUE);
	}
	return rt;
}
//g_GetLength_Short()
void CCreatePerpendicular::DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset)
{
	static CDPoint lastPivot(pivot);
	static CDPoint last(tail);
	if(reset)
	{
		lastPivot = pivot;
		last = tail;
	}

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glColor3f(0.5f, 0.5f, 0.5f);


	glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(lastPivot.x,lastPivot.y,0.0f);
		glVertex3d(last.x,last.y,0.0f);
	glEnd();

	if(!reset)
	{
		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
			glVertex3d(pivot.x,pivot.y,0);
			glVertex3d(tail.x,tail.y,0);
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



///////////////////////////////////////////////////////////////
///CCreatePerpendicular_Full
/////////////////////////////////////////////////////////
CCreatePerpendicular_Full::CCreatePerpendicular_Full(void)
{
}
CCreatePerpendicular_Full::CCreatePerpendicular_Full(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreateLineExt"),_T("Start"));
	CString str = _T("**CCreatePerpendicular-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_mode = mode;
	InitSet();
	FindThreadStart();
	Initial();
}



CCreatePerpendicular_Full::~CCreatePerpendicular_Full(void)
{
}

void CCreatePerpendicular_Full::Initial()
{
	SetCreateMessage(0,IDS_MESSAGE_39);
	SetCreateMessage(1,IDS_MESSAGE_75);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	g_SetSnapMode(FALSE);
}

void CCreatePerpendicular_Full::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 0)
	{
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
	else if(m_iLBtnCount == 1)
	{
		DrawRuler(GetCurrentPoint_UCS(),m_ang,TRUE);
		m_iLBtnCount = 0;
		g_SetSnapMode(FALSE);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}

void CCreatePerpendicular_Full::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;
	CDPoint pt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
			{
				switch(m_pFind1st->GetShapeType())
				{
					case ENT_LINE:
						pt = m_pFind1st->GetNearPoint(GetCurrentPoint_UCS());
						m_ang = GetCurrentPoint_UCS().Angle(pt);
					break;
					case ENT_ARC:
					case ENT_CIRCLE:
						m_ang = GetCurrentPoint_UCS().Angle(m_pFind1st->GetOriginPoint());
					break;
				}
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				g_SetSnapMode(TRUE);
				DrawRuler(GetCurrentPoint_UCS(),m_ang,TRUE);
			}
		}break;
		case 1:
		{
			DrawRuler(GetCurrentPoint_UCS(),m_ang,TRUE);
			pt = GetPickPoint_UCS();
			DrawRuler(pt,m_ang,TRUE);
			Add();
		}break;
	}
	m_ptLastCursor = point;
}

void CCreatePerpendicular_Full::Add()
{
	CLine * line;
	line = new CLine (m_pView,m_pt1st,m_pt2nd,TRUE);
	line->SetRect();
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(line);
	line->SetLayer(GetACtiveLayer());
	line->glPlotEntity(m_hdcView,m_hglrc,m_pView,line->GetColorRGB());
	m_pDArray->m_pUndo->SaveUndo(line);
}

void CCreatePerpendicular_Full::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 1)
	{
		switch(m_pFind1st->GetShapeType())
		{
			case ENT_LINE:
				DrawRuler(GetCurrentPoint_UCS(),m_ang);break;
			case ENT_ARC:
			case ENT_CIRCLE:
				m_ang = GetCurrentPoint_UCS().Angle(m_pFind1st->GetOriginPoint());
				DrawRuler(GetCurrentPoint_UCS(),m_ang);
			break;
		}
	}
	m_ptLastCursor = point;
}

bool CCreatePerpendicular_Full::Escape(int mode)
{
	bool rt = false;
	if(m_iLBtnCount == 1)
	{
		DrawRuler(GetCurrentPoint_UCS(),m_ang,TRUE);
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_pFind1st = NULL;
		g_SetSnapMode(FALSE);
		rt = true;
	}
	return rt;
}

bool CCreatePerpendicular_Full::ReDraw(int mode)
{
	bool rt=true;
	if(m_iLBtnCount == 1)
	{
		DrawRuler(GetCurrentPoint_UCS(),m_ang,TRUE);
	}
	return rt;
}

void CCreatePerpendicular_Full::DrawRuler(CDPoint pivot,  double ang , BOOL reset)
{
	static CDPoint lastPivot(pivot);
	static double lastang(ang);
	if(reset)
	{
		lastPivot = pivot;
		lastang = ang;
	}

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

	CDPoint pt21,pt22;
	g_polarRad(lastPivot.x,lastPivot.y,lastang,1.e10,pt21.x,pt21.y);
	g_polarRad(lastPivot.x,lastPivot.y,lastang,-1.e10,pt22.x,pt22.y);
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
		g_polarRad(pivot.x,pivot.y,ang,1.e10,pt21.x,pt21.y);
		g_polarRad(pivot.x,pivot.y,ang,-1.e10,pt22.x,pt22.y);
		g_DetectLine2In(pt11.x,pt11.y,pt12.x,pt12.y,pt21.x,pt21.y,pt22.x,pt22.y,ele);
		glBegin(GL_LINES);		//LINE_STRIP So that it will be common for Open and Closed Curves
			glVertex3d(ele.ptStart.x,ele.ptStart.y,0);
			glVertex3d(ele.ptEnd.x,ele.ptEnd.y,0);
		glEnd();
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(hDC, hglRC);

	g_LeaveGLFront();
	lastPivot = pivot;
	lastang = ang;
}


//g_GetLength_Short()
