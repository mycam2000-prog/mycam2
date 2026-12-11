#include "StdAfx.h"
#include "..\mydraw\drawpattern.h"
#include "..\mydraw\polyline.h"
#include "../mydraw/mymtext.h"
#include "../mydraw/readncdata.h"

#include "global_wire.h"
#include "Resource.h"
#include "Simulator.h"

#define COLOR_UV RGB(128,128,128)
#define COLOR_JOIN RGB(0,128,0)
#define DELAY_TIME 20
#define AXON_ROT_STEP 5   // degrees per arrow-key press
/////////////////////////////////////////////////////////////////////////////
// NC Trace
/////////////////////////////////////////////////////////////////////////////
CNC_Trace::CNC_Trace(CString * szFileName,int axis,int mode)
{
	CString str = _T("**CNC_Trace-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_mode = mode;
	m_bWireframe = false;
	m_bIsExit = false;
	InitSetCreateMessage(szFileName,axis);
}


CNC_Trace::~CNC_Trace(void)
{
	if(m_pTransferThread)
	{
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
//				m_pTransferThread->ResumeThread();
				m_bIsExit = true;
        int supendCount;
        do{//재실행이 됨을 보장한다.
            supendCount = m_pTransferThread->ResumeThread();
        }while(supendCount > 0);
				Sleep(1000);
//				SetEvent(m_hTransferAbortEvent);
//			TerminateThread(m_pTransferThread->m_hThread,nExitCode);
		}
//		else
//			CloseHandle(m_hTransferAbortEvent);
//		m_pTransferThread = NULL;
//		delete m_pTransferThread;
		m_pDArray->SetWorkArea(FALSE);
		g_SendMessage_VIEW(EMT_ZOOM_EXT,NULL);
		g_SendMessage_VIEW(EMT_REDRAW,NULL);
		g_SendMessage_VIEW(RULER_ON,NULL);
	}
	g_SendMessage_VIEW(EMT_NC_LIST_CLEAR,NULL);	// drop NC list pointers before elements are freed
	m_pEleCur = m_pDArray->GetAt(0)->GetHeadCL()->GetAt(0)->GetAtIndi(0,0);
//	m_pDArray->GetAt(0)->GetHeadCL()->RemoveAllSimulatorEle();
	m_pDArray->GetAt(0)->GetHeadCL()->RemoveAll();
	m_pDArray->GetAt(0)->GetHead()->RemoveAll();
	CString str = _T("**CNC_Trace-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->SetWorkArea(FALSE);
	g_SendMessage_VIEW(EMT_TOP_VIEW,NULL);	// switch to top view on exit
}
void CNC_Trace::ThreadCreateSimulator()
{
//	m_hTransferAbortEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
//	ASSERT(m_hTransferAbortEvent);
	if(m_pTransferThread == NULL)
	{
		m_bresume = true;
		m_hTransferAbortEvent = CreateEvent(NULL,TRUE,FALSE,NULL);
		ASSERT(m_hTransferAbortEvent);

		m_pTransferThread = AfxBeginThread(ThreadFunction, this);
		ASSERT(m_pTransferThread);
//		CloseHandle(m_pTransferThread);
	}
}

void CNC_Trace::InitSetCreateMessage(CString * pName,int axis)
{
	m_pTransferThread = NULL;
	m_Count = 0;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	unsigned __int16 lay = 0;
	m_CurkeyNo = 0;
	m_delayTime = 50;
	m_pEleCur = NULL;
	m_pOrigin = NULL;
	m_pStepEle = NULL;
	m_bDone = false;
 	m_pDArray->SetWorkArea(TRUE);
	CReadNCData readnc;
	m_pCl = readnc.Load(*pName,m_pDArray,0,1,axis);
	if(m_pCl == NULL) return;
	m_pCl->m_ArrSqc.Add(lay);
//	m_pCl->DisplayOffset(m_pView);
	m_pCl->Move(m_pView->Origin_X,m_pView->Origin_Y,0);


	g_SendMessage_VIEW(EMT_ZOOM_EXT,NULL);
	g_SendMessage_VIEW(EMT_REDRAW,NULL);
	m_pEleCur = m_pDArray->GetAt(0)->GetHeadCL()->GetAt(0)->GetAtIndi(0,0);
	m_pOrigin = m_pEleCur;
	m_pTail = m_pDArray->GetAt(0)->GetHeadCL()->GetAt(0)->GetAtIndi(0,-1);
  return;
}

UINT CNC_Trace::ThreadFunction(LPVOID pParam) 
{
	CNC_Trace* pSim = (CNC_Trace*)pParam;
	ASSERT(pSim);
	CCl_Ele * pEle = pSim->m_pEleCur;
	while(pEle)
	{
		if(::WaitForSingleObject(pSim->m_hTransferAbortEvent,0) == WAIT_OBJECT_0)
		{
			CloseHandle(pSim->m_hTransferAbortEvent);
			return 0;
		}
		if(pSim->m_bIsExit == true)
		{
			CloseHandle(pSim->m_hTransferAbortEvent);
			return 0;
		}
		if(pEle->GetElement())
		{
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
//			Sleep(pSim->m_delayTime);
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
				// first element: full redraw (clears buffer); rest: incremental
				// single-element draw so long paths stay fast at the tail
				pSim->m_pStepEle = pEle;
				g_SendMessage_VIEW(EMT_NC_LIST_SELECT,(PVOID)pEle);	// sync NC list highlight
				pSim->m_pEleCur = pEle->m_pNext;
				if(pEle == pSim->m_pOrigin)
					g_SendMessage_VIEW(EMT_REDRAW,NULL);
				else
					g_SendMessage_VIEW(EMT_TRACE_STEP,NULL);
				Sleep(DELAY_TIME);

		}
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
			pEle = pEle->m_pNext;
			if(pSim->m_bIsExit == true)
			{
				CloseHandle(pSim->m_hTransferAbortEvent);
				return 0;
			}
		pSim->m_pEleCur = pEle;
	}
	pSim->m_bDone = true;
	if(pSim->m_bIsExit == true)
	{
		CloseHandle(pSim->m_hTransferAbortEvent);
		return 0;
	}
	else
	{
		g_SendMessage_VIEW(EMT_REDRAW,NULL);	// final frame: draw top/bottom caps
		g_SendMessage_VIEW(RULER_ON,NULL);
	}
	return 0;
}


BOOL CNC_Trace::SetInput(UINT nChar,LPCTSTR str)
{
	return TRUE;
}

void CNC_Trace::OnKeyDown(UINT nChar)
{
	switch(nChar)
	{
		case VK_ADD: // +
		{
			if(m_delayTime > 6)
				m_delayTime -= 5;
		}break;
		case VK_SUBTRACT: // -
		{
			if(m_delayTime < 900)
				m_delayTime += 10;
		}break;
		case VK_F2:	// toggle shaded surface <-> wireframe
		{
			m_bWireframe = !m_bWireframe;
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}break;
		case VK_F3:	// toggle shading / hidden-surface
		{
			CCl_Ele::SetShade4Axis(!CCl_Ele::IsShade4Axis());
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}break;
		case VK_F5:	// top view
			g_SendMessage_VIEW(EMT_TOP_VIEW,NULL);
			break;
		case VK_TAB:	// toggle blanking <-> piercing display
		{
			m_mode = (m_mode == MODE_BLANKING) ? MODE_PIERCING : MODE_BLANKING;
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}break;
		case VK_PRIOR: // pgUp
		case VK_RIGHT:
				DrawPageUp(10);g_SendMessage_VIEW(EMT_NC_LIST_SELECT,(PVOID)m_pEleCur);break;
		case VK_NEXT: // pgDn
		case VK_LEFT:
		{
			DrawPageDown(-10);
			g_SendMessage_VIEW(EMT_NC_LIST_SELECT,(PVOID)m_pEleCur);
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}break;
		case VK_SPACE:
		{ 
 			if(m_pTransferThread)
			{
				DWORD nExitCode = NULL;
				GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
				if(nExitCode != 0)
				{
					m_bresume ^= true;
  					if(m_bresume)
					{
						g_SendMessage_VIEW(RULER_OFF,NULL);
						m_pTransferThread->ResumeThread();
					}
					else
					{
						g_SendMessage_VIEW(RULER_ON,NULL);
						m_pTransferThread->SuspendThread();
					}
				}
				else
				{
					g_SendMessage_VIEW(RULER_OFF,NULL);
					m_pEleCur = m_pOrigin;
					m_bresume = true;
//					m_pTransferThread->ResumeThread();
					TerminateThread(m_pTransferThread->m_hThread,nExitCode);
					m_pTransferThread = NULL;
					ThreadCreateSimulator();
				}
			}
			else
			{
				g_SendMessage_VIEW(RULER_OFF,NULL);
				g_SendMessage_VIEW(EMT_REDRAW,NULL);
 				ThreadCreateSimulator();
			}
		}break;
		case VK_HOME:
		{
			m_pEleCur = m_pOrigin;
			m_bresume = m_bDone = false;
			g_SendMessage_VIEW(EMT_NC_LIST_SELECT,(PVOID)m_pEleCur);
			m_pEleCur->GetElement()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetColorRGB());
			m_pEleCur->GetElement4()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_UV);
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}break;
		case VK_END:
		{
			m_pEleCur = m_pTail;
			m_bDone = true;
			g_SendMessage_VIEW(EMT_NC_LIST_SELECT,(PVOID)m_pEleCur);
			Draw();
		}break;
		case VK_UP:
		{
			if(m_CurkeyNo == VK_DOWN)
			{
			}
			while(m_pEleCur)
			{
				if(m_pEleCur->IsInMoveCode() == TRUE)
				{
					m_pEleCur->GetElement()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,0);
					m_pEleCur->GetElement4()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,0);
					m_pEleCur->GetElement()->GetPoint(FALSE).glPlotTrace(&m_pEleCur->GetElement4()->GetPoint(FALSE),
								GetViewHDC(),GetViewHGLRC(),m_pView,0);
					Sleep(m_delayTime);
					m_pEleCur->GetElement4()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_UV);
					m_pEleCur->GetElement()->glPlotTrace(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleCur->GetElement()->GetColorRGB());
					m_pEleCur->GetElement()->GetPoint(FALSE).glPlotTrace(&m_pEleCur->GetElement4()->GetPoint(FALSE),
								GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_UV);
					::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
					g_SendMessage_VIEW(EMT_NC_LIST_SELECT,(PVOID)m_pEleCur);
					m_pEleCur = m_pEleCur->GetNext();
					break;
				}
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
//				::SendMessage(g_hwndCommand, WM_USER_RULER, EMT_TRACE_GOTO, (LPARAM)m_pEleCur);
				m_pEleCur = m_pEleCur->GetNext();
			}
		}break;
		case VK_DOWN:
		{
			if(m_CurkeyNo == VK_UP)
			{
			}
			if(m_pEleCur == NULL)
				m_pEleCur = m_pTail;
			while(m_pEleCur)
			{
				if(m_pEleCur->IsInMoveCode() == TRUE)
				{
					m_pEleCur = m_pEleCur->GetPre();
					g_SendMessage_VIEW(EMT_NC_LIST_SELECT,(PVOID)m_pEleCur);
					g_SendMessage_VIEW(EMT_REDRAW,NULL);
					::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
					break;
				}
				::SendMessage(g_hwndCommand, WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)&m_pEleCur->GetProperty()->strMisc[0]);
				m_pEleCur = m_pEleCur->GetPre();
			}
		}break;
	}
	m_CurkeyNo = nChar;
}

void CNC_Trace::Draw()
{
	CCl_Ele * pDraw = m_pOrigin;
	if(m_pOrigin == NULL) return;
	CCl_Ele::SetFill4Axis(!m_bWireframe);	// F2 off -> shaded surface, on -> wireframe

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);
	glClear(GL_DEPTH_BUFFER_BIT);		// fresh depth -> hidden-surface removal
	double tol = (m_pCl != NULL) ? m_pCl->GetTolerance() : 0.01;
	while(pDraw != m_pEleCur)
	{
		if(pDraw->GetElement()->GetShapeType() != ENT_POINT)
			pDraw->Display4Axis(1,tol,m_pView,pDraw->GetElement()->GetColorRGB());
		pDraw = pDraw->m_pNext;
	}
	// finished part: cap the cut as a solid (blanking) or punch holes in a stock box (piercing)
	if(m_bDone && m_pCl != NULL && !m_bWireframe)
	{
		if(m_mode == MODE_BLANKING)
			m_pCl->RenderUpDownCaps(m_pOrigin,RGB(82,54,27));
		else
			m_pCl->RenderPierceBox(m_pOrigin,RGB(82,54,27),RGB(150,154,162));
	}
	glFlush();
	CCl_Ele::SetFill4Axis(false);

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CNC_Trace::DrawPageUp(int cnt)
{
	CCl_Ele * pDraw = m_pEleCur;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);
	int no_oldgrp,no_curGrp;
	if(pDraw)
	{
		no_curGrp = no_oldgrp = pDraw->GetSequenceNo_ReadNc();
	}
	while(pDraw)
	{
		if(pDraw->GetElement())
		{
			if(no_oldgrp != no_curGrp)
				break;
			if(pDraw->GetElement()->GetShapeType() != ENT_POINT)
			{
				pDraw->GetElement()->DisplaySub(m_pView,0,pDraw->GetElement()->GetLineType());
	glFlush();
				Sleep(m_delayTime);
				pDraw->GetElement()->DisplaySub(m_pView,pDraw->GetColorRGB(),pDraw->GetElement()->GetLineType());
	glFlush();
			}
			no_curGrp = pDraw->GetSequenceNo_ReadNc();
		}
		m_pEleCur = pDraw;
		pDraw = pDraw->m_pNext;
	}
	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CNC_Trace::DrawPageDown(int cnt)
{
	CCl_Ele * pDraw = m_pEleCur;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
//  glDrawBuffer(GL_FRONT_AND_BACK);
  glDrawBuffer(GL_FRONT);
	int no_oldgrp,no_curGrp;
	if(pDraw)
	{
		no_curGrp = no_oldgrp = pDraw->GetSequenceNo_ReadNc();
	}
	while(pDraw)
	{
		if(pDraw->GetElement())
		{
			if(no_oldgrp != no_curGrp)
				break;
			if(pDraw->GetElement()->GetShapeType() != ENT_POINT)
			{
				pDraw->GetElement()->DisplaySub(m_pView,0,pDraw->GetElement()->GetLineType());
	glFlush();
//				Sleep(m_delayTime);
//				pDraw->GetElement()->DisplaySub(m_pView,pDraw->GetColorRGB(),pDraw->GetElement()->GetLineType());
//	glFlush();
			}
			no_curGrp = pDraw->GetSequenceNo_ReadNc();
		}
		m_pEleCur = pDraw;
		pDraw = pDraw->m_pReverse;
	}

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

bool CNC_Trace::ReDraw(int mode)
{
	if(mode == EMT_TRACE_STEP)	// incremental: draw only the current element
	{
		if(m_pStepEle)
			DrawRuled4Axis(m_pStepEle);
		return true;
	}
	// any repaint (normal / pan / zoom) -> redraw the surface in the current view
	Draw();
	return true;
}
void CNC_Trace::OnMouseMove(UINT nFlags, CPoint point)
{
	// pan/zoom redraw is handled by CGLView::Draw() -> ReDraw() under the
	// rotated view; drawing here (unwrapped) also painted a top-view copy
}

// Draw the 3D ruled surface for one CL element: XY(base) rail, UV(upper)
// rail and the connecting wire rungs between them. Used by the NC trace so
// the cut is always shown as a 4-axis ruled surface, not a flat profile.
void CNC_Trace::DrawRuled4Axis(CCl_Ele * pEle)
{
	if(pEle == NULL) return;
	CDraw * pXY = pEle->GetElement();
	CDraw * pUV = pEle->GetElement4();
	if(pXY == NULL || pUV == NULL) return;
	if(pXY->GetShapeType() == ENT_POINT) return;

	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
	glDrawBuffer(GL_FRONT);

	double tol = (m_pCl != NULL) ? m_pCl->GetTolerance() : 0.01;
	COLORREF colxy = pXY->GetColorRGB();

	CCl_Ele::SetFill4Axis(!m_bWireframe);	// F2 off -> shaded surface, on -> wireframe
	// XY/UV rails + intermediate wire rungs for curved (arc) segments
	pEle->Display4Axis(1, tol, m_pView, colxy);

	// connecting wires at the segment ends (covers straight line-line faces)
	CDPoint xys = pXY->GetPoint();
	CDPoint xye = pXY->GetPoint(FALSE);
	CDPoint uvs = pUV->GetPoint();
	CDPoint uve = pUV->GetPoint(FALSE);
	glColor3ub(GetRValue(COLOR_UV), GetGValue(COLOR_UV), GetBValue(COLOR_UV));
	glBegin(GL_LINES);
		glVertex3d(xys.x, xys.y, xys.z);
		glVertex3d(uvs.x, uvs.y, uvs.z);
		glVertex3d(xye.x, xye.y, xye.z);
		glVertex3d(uve.x, uve.y, uve.z);
	glEnd();

	glFlush();
	CCl_Ele::SetFill4Axis(false);

	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
}

// Jump the trace to the element picked in the NC list pane: pause any running
// playback, then redraw the ruled surface up to (and including) that element.
void CNC_Trace::OnNcListGoto(void* p)
{
	CCl_Ele * pEle = (CCl_Ele*)p;
	if(pEle == NULL) return;

	// pause auto-play so the view stays on the picked element
	if(m_pTransferThread && m_bresume)
	{
		DWORD nExitCode = 0;
		GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
		if(nExitCode != 0)
		{
			m_bresume = false;
			g_SendMessage_VIEW(RULER_ON,NULL);
			m_pTransferThread->SuspendThread();
		}
	}

	// Draw() renders elements while(pDraw != m_pEleCur); advancing one past the
	// pick makes the picked element the last one shown
	CCl_Ele * pNext = pEle->GetNext();
	if(pNext == NULL)
	{
		m_pEleCur = m_pTail;
		m_bDone = true;		// last element -> cap the solid
	}
	else
	{
		m_pEleCur = pNext;
		m_bDone = false;
	}
	g_SendMessage_VIEW(EMT_REDRAW,NULL);
}
