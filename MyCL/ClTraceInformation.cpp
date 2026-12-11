#include "StdAfx.h"
#include "ClTraceInformation.h"

#include "Resource.h"

#include "../mydraw/Global_Draw.h"
#include "../mydraw/Globalset_Draw.h"
#include "global_wire.h"

CClTraceInformation::CClTraceInformation(void)
{
	CString str = _T("**CClTraceInformation-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_CurEle = NULL;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_bShow = false;
}


CClTraceInformation::~CClTraceInformation(void)
{
	if(m_pGroup)
		m_pGroup->ClearAll_EleSel_Base();
	if(m_CurEle)
		DrawRuler(m_CurEle,TRUE);


	m_pGroup = NULL;
	CString str = _T("**CClTraceInformation-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClTraceInformation::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

BOOL CClTraceInformation::SetInput(UINT nChar,LPCTSTR str)
{
	return TRUE;
}


void CClTraceInformation::DrawElement(float wd,CDraw * pDraw)
{
	CDPoint pt1,pt2;
	glLineWidth(wd);
	switch(pDraw->GetShapeType())
	{
		case ENT_LINE:
		{
			pt1 = pDraw->GetPoint();
			pt2 = pDraw->GetPoint(FALSE);
			glBegin(GL_LINES);
				glVertex3d(pt1.x,pt1.y, pt1.z);
				glVertex3d(pt2.x,pt2.y, pt2.z);
			glEnd();
		}break;
		case ENT_ARC:
		{
			pt1 = ((CArc*)pDraw)->GetCenterPoint();
			int dir = ((CArc*)pDraw)->GetDir();
			double rad = ((CArc*)pDraw)->GetRadius();
			double sa = ((CArc*)pDraw)->GetAngleStart();
			double ea = ((CArc*)pDraw)->GetAngleEnd();
			((CArc*)pDraw)->DisplayArc(NULL,dir,pt1,rad,sa,ea);
		}break;
	}
}

void CClTraceInformation::DrawRuler(CCl_Ele * pivot, BOOL reset)
{
	if(pivot == NULL) return;
	static CCl_Ele * lastPivot(pivot);
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glDisable(GL_LINE_STIPPLE);

	GLushort pattern = 0xAAAA;
	glLineStipple(4,pattern);

//	glEnable(GL_LINE_STIPPLE);
	glColor3ub(255, 0, 0);
	DrawElement(5.,pivot->GetElement());
//	glDisable(GL_LINE_STIPPLE);

	glColor3ub(0, 255 ,0);
	if(pivot->GetPre())
		DrawElement(5.,pivot->GetPre()->GetElement());
	glColor3ub(0, 0 ,255);
	if(pivot->GetNext())
		DrawElement(5.,pivot->GetNext()->GetElement());

  if(!reset)
	{
		glColor3ub(255, 0, 0);
		DrawElement(5.,lastPivot->GetElement());
		glColor3ub(0, 255 ,0);
		if(lastPivot->GetPre())
			DrawElement(5.,lastPivot->GetPre()->GetElement());
		glColor3ub(0, 0 ,255);
		if(lastPivot->GetNext())
			DrawElement(5.,lastPivot->GetNext()->GetElement());
	}

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	glDisable(GL_LINE_STIPPLE);
	wglMakeCurrent(hDC, hglRC);
	lastPivot = pivot;
}
bool CClTraceInformation::ReDraw(int mode)
{
	if(m_CurEle)
		DrawRuler(m_CurEle,TRUE);
	return false;
}

void CClTraceInformation::OnKeyDown(UINT nChar)
{
	if(m_CurEle)
	{
		switch(nChar)
		{
			case VK_UP:
			{
				m_CurEle = m_CurEle->GetNext();
				if(m_CurEle)
					DrawRuler(m_CurEle,FALSE);
				else
					m_bShow = false;
			}break;
			case VK_DOWN:
			{
				m_CurEle = m_CurEle->GetPre();
				if(m_CurEle)
					DrawRuler(m_CurEle,FALSE);
				else
					m_bShow = false;
			}break;
		}
		if(m_CurEle)
			m_CurEle->PrintMessageTrace(g_GetWireCommandWnd(),&m_CurEle->GetXYPoint());			
	}
	else
	{
		if(m_pGroup)
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_102);
			m_CurEle = m_pGroup->GetAt(1);
		}
		else
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_66);
		}
	}
}

void CClTraceInformation::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	CCl_Ele * pArr[NO_SEL_MAX];
	CCl_Ele * pEle;
	CLine line;
	CArc arc;
	memset(pArr,0,sizeof(pArr));

	if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{ 
		m_pGroup = m_pGroupSel[0];
		if(m_pGroup)
		{
			m_CurEle = pEle = GetAr_FirstSelect_Ele();
			if(m_bShow)
				DrawRuler(m_CurEle,FALSE);
			else
				DrawRuler(m_CurEle,TRUE);
			m_bShow = true;
			pEle->PrintMessageTrace(g_GetWireCommandWnd(),&pEle->GetXYPoint());			
		}
	}
}


////////////////////////////////////////////////////////////////
////가공경로 확인
///////////////////////////////////////////////////////////////

CClTraceInformation_2::CClTraceInformation_2(void)
{
	CString str = _T("**CClTraceInformation-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_CurEle = NULL;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_bShow = false;
}


CClTraceInformation_2::~CClTraceInformation_2(void)
{
	if(m_pGroup)
		m_pGroup->ClearAll_EleSel_Base();

	m_pGroup = NULL;
	CString str = _T("**CClTraceInformation-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClTraceInformation_2::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

BOOL CClTraceInformation_2::SetInput(UINT nChar,LPCTSTR str)
{
	return TRUE;
}


void CClTraceInformation_2::DrawElement(float wd,CDraw * pDraw)
{
	CDPoint pt1,pt2;
	glLineWidth(wd);
	switch(pDraw->GetShapeType())
	{
		case ENT_LINE:
		{
			pt1 = pDraw->GetPoint();
			pt2 = pDraw->GetPoint(FALSE);
			glBegin(GL_LINES);
				glVertex3d(pt1.x,pt1.y, pt1.z);
				glVertex3d(pt2.x,pt2.y, pt2.z);
			glEnd();
		}break;
		case ENT_ARC:
		{
			pt1 = ((CArc*)pDraw)->GetCenterPoint();
			int dir = ((CArc*)pDraw)->GetDir();
			double rad = ((CArc*)pDraw)->GetRadius();
			double sa = ((CArc*)pDraw)->GetAngleStart();
			double ea = ((CArc*)pDraw)->GetAngleEnd();
			((CArc*)pDraw)->DisplayArc(NULL,dir,pt1,rad,sa,ea);
		}break;
	}
}

void CClTraceInformation_2::DrawRuler(CCl_Ele * pivot, BOOL reset)
{
	if(pivot == NULL) return;
	static CCl_Ele * lastPivot(pivot);
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glDisable(GL_LINE_STIPPLE);

	GLushort pattern = 0xAAAA;
	glLineStipple(4,pattern);

//	glEnable(GL_LINE_STIPPLE);
	if(pivot->GetMoveType() == MOVE_LINE_RAPID)
		glColor3ub(255, 255, 255);
	else
		glColor3ub(255, 0, 0);

	DrawElement(5.,pivot->GetElement());
//	glDisable(GL_LINE_STIPPLE);

/*
	glColor3ub(0, 255 ,0);
	if(pivot->GetPre())
		DrawElement(5.,pivot->GetPre()->GetElement());
	glColor3ub(0, 0 ,255);
	if(pivot->GetNext())
		DrawElement(5.,pivot->GetNext()->GetElement());
*/

  if(!reset)
	{
		if(lastPivot->GetMoveType() == MOVE_LINE_RAPID)
			glColor3ub(255, 255, 255);
		else
			glColor3ub(255, 0, 0);
		DrawElement(5.,lastPivot->GetElement());
/*		glColor3ub(0, 255 ,0);
		if(lastPivot->GetPre())
			DrawElement(5.,lastPivot->GetPre()->GetElement());
		glColor3ub(0, 0 ,255);
		if(lastPivot->GetNext())
			DrawElement(5.,lastPivot->GetNext()->GetElement());
*/
	}

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	glDisable(GL_LINE_STIPPLE);
	wglMakeCurrent(hDC, hglRC);
	lastPivot = pivot;
}
bool CClTraceInformation_2::ReDraw(int mode)
{
	if(m_CurEle)
		DrawRuler(m_CurEle,TRUE);
	return false;
}

void CClTraceInformation_2::OnKeyDown(UINT nChar)
{
	if(m_CurEle)
	{
		switch(nChar)
		{
			case VK_UP:
			{
				m_CurEle = m_CurEle->GetNext();
				if(m_CurEle)
					DrawRuler(m_CurEle,FALSE);
				else
					m_bShow = false;
			}break;
			case VK_DOWN:
			{
				m_CurEle = m_CurEle->GetPre();
				if(m_CurEle)
					DrawRuler(m_CurEle,FALSE);
				else
					m_bShow = false;
			}break;
		}
		if(m_CurEle)
			m_CurEle->PrintMessageTrace_Alone(g_GetWireCommandWnd(),&m_CurEle->GetXYPoint());			
	}
	else
	{
		if(m_pGroup)
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_102);
			m_CurEle = m_pGroup->GetAt(1);
		}
		else
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_66);
		}
	}
}

void CClTraceInformation_2::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	CCl_Ele * pArr[NO_SEL_MAX];
	CCl_Ele * pEle;
	CLine line;
	CArc arc;
	memset(pArr,0,sizeof(pArr));

	if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{ 
		m_pGroup = m_pGroupSel[0];
		if(m_pGroup)
		{
			m_CurEle = pEle = GetAr_FirstSelect_Ele();
			if(m_bShow)
				DrawRuler(m_CurEle,FALSE);
			else
				DrawRuler(m_CurEle,TRUE);
			m_bShow = true;
			pEle->PrintMessageTrace(g_GetWireCommandWnd(),&pEle->GetXYPoint());			
		}
	}
}
