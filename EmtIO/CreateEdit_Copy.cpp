#include "StdAfx.h"
#include "CreateEdit_Copy.h"
#include "global.h"
#include "../mydraw/dimension.h"

#include "resource.h"

CCreateEdit_Copy::CCreateEdit_Copy(void)
{
	InitialCopy();
	SetType(_COPY);
	m_bSave = true;
}

CCreateEdit_Copy::CCreateEdit_Copy(int mode,bool bSave)
{
	SetType(mode);
	m_bSave = bSave;
	InitialCopy();
}

CCreateEdit_Copy::CCreateEdit_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CCreateEdit_Copy-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_bSave = bSave;
	SetType(mode);
	InitSet();
	InitialCopy();
	SetSnapModeTemp(GetSnapModeOrigin());
}


CCreateEdit_Copy::~CCreateEdit_Copy(void)
{
//	RemoveRuler();
	m_ptOld = m_ptCurrentCursor;
	m_ptOld = m_ptOld.Screen2Real(m_pView);
	m_ptOld -= m_pt1st;
	m_pFind1st = NULL;
//	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
/*	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		m_pLast = (CDraw*)m_Arr.GetNext(pos);
		m_pLast->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pLast->GetColor());
	}
*/

	CString str = _T("**CCreateEdit_Copy-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	DrawRuler(0,m_ptCurrentCursor);
}

void CCreateEdit_Copy::InitialCopy()
{
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	m_bCtrl = m_bCtrl_1st = true;
	m_dRotate = 0;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_109);
	SetCreateMessage(SEL_MODE_NEXTPCS,IDS_MESSAGE_23);
	SetCreateMessage(SEL_MODE_NEXT_NEXTPCS,IDS_MESSAGE_24);
//	m_bRbutton_tool = BAR_SELECT;
	m_ZoomCnt = 0;
	m_bSel = false;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
	FindThreadStart();
}

void CCreateEdit_Copy::DrawSpecialElement(CPoint pt)
{
	CDraw * pDraw;
	POSITION pos = m_Arr.GetHeadPosition();
	int penstyle;
	penstyle = SetROP2(g_hdcView,R2_XORPEN); //R2_COPYPEN  R2_XORPEN
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		pDraw->PlotEntity(m_pView,GetViewHDC(),pDraw->GetColorRGB(),1,m_ptOld.x,m_ptOld.y,1,1,m_dRotate,m_pt1st.x,m_pt1st.y);
		if(m_pLast == pDraw)
			break;
	}
}

void CCreateEdit_Copy::DrawOriginSelect(UINT nFlags, CDPoint point)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	MSG msg;
	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		m_pLast = (CDraw*)m_Arr.GetNext(pos);
		m_pLast->DefineDisplay();
		if(::PeekMessage(&msg,NULL,WM_MOUSEMOVE,WM_MOUSEMOVE,PM_REMOVE))
		{
			TRACE(_T("CCreateEdit_Copy::DrawOriginSelect\n"));
			break;
		}
	}
	m_ptOld = point;
	m_ptOld -= m_pt1st;
	glFlush();

	// restore all the drawing modes
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

void CCreateEdit_Copy::DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point)
{
	CDraw * pDraw;
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);
	COLORREF color;
	POSITION pos = m_Arr.GetHeadPosition();
	m_ngenList = glGenLists(1);
	glNewList(m_ngenList,GL_COMPILE);
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->SetSelected(FALSE);
			color = pDraw->GetColorRGB();
			glCallList(pDraw->GetNoGenList());
//			if(m_pLast == pDraw)
//				break;
		}
	glEndList();

	glPopMatrix();
	glFlush();

	m_ptCen = point;
}

/*
BOOL CCreateEdit_Copy::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
//		glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(0,0,0));
	m_ArrSnap.RemoveAll();
	DrawHiLight_Thread(m_hdcView, m_hglrcThread,NULL);
	DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
//	m_pHiLightEle = m_pHiLightDrawn = NULL;	// the front-buffer overlay is gone after a full redraw
//	OnMouseMove(0,m_ptCurrentCursor);
//		DrawCopy(m_hdcView,m_hglrc,nFlags,m_pt1st);
	return TRUE;
}
*/

void CCreateEdit_Copy::DrawTemp(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point, BOOL reset)
{
	static CDPoint ptOld(point);
	if(!reset && fabs(point.x-ptOld.x)<1e-9 && fabs(point.y-ptOld.y)<1e-9) return;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(hdc, hRC);
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glPushMatrix();

	if(reset)
	{
		ptOld = point;
	}
	CDPoint pt = ptOld - m_ptCen;
	glTranslated(pt.x,pt.y,0);
	CDraw::SetHiLightWidth(1.0f);
	glCallList(m_ngenList);
	if(!reset)
	{
		CDPoint pt1 = point - m_ptCen;
		glTranslated(pt1.x,pt1.y,0);
		glTranslated(-pt.x,-pt.y,0);
		glCallList(m_ngenList);
	}
	CDraw::SetHiLightWidth(0.0f);

	glLogicOp(GL_COPY);
	glFlush();
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
	g_LeaveGLFront();
	ptOld = point;
}

void CCreateEdit_Copy::ProcessCopy(UINT nFlags,CDPoint pt,BOOL bKeyIn)
{
	CDPoint ptPick;
	ptPick = pt;
	switch(m_iLBtnCount)
	{
		case SEL_MODE_NEXTPCS:
		{
//			ptPick = GetEnent(nFlags,pt,bKeyIn,rt);
//			DrawOriginSelect(nFlags,pt);
//			if(m_bSave == true)
			DrawCopy(m_hdcView,m_hglrc,nFlags,m_pt1st);
			DrawTemp(m_hdcView,m_hglrc,nFlags,m_pt1st,TRUE);
			DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
			DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case SEL_MODE_NEXT_NEXTPCS:
		{
//			if(nFlags & MK_CONTROL)
//				m_pt2nd = m_ptCen;
//			else
				m_pt2nd = ptPick;

			DoCopy(m_bSave);
			m_bIsDone = true;
			if(m_bSave)
				m_iLBtnCount = SEL_MODE_NEXT_NEXTPCS;
			else
			{
				m_iLBtnCount = 0;
				m_Arr.RemoveAll();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);
			}
			DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
			DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
		}break;
	}
}

void CCreateEdit_Copy::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	int snap = GetSnapMode(nFlags);
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnLButtonDown(nFlags,point);
	else 
	{
		CDPoint ptPick;
		CDraw*  pEnt = NULL;
		PICK_RESULT rt;
		switch(m_iLBtnCount)
		{
			case SEL_MODE_NEXTPCS:
			{
				rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
				if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
//			  m_pThreadEle = NULL;   // ★
//			  m_bDrawSnap  = FALSE;  // ★

				m_pt1st.CopyFrom(ptPick);
//				m_pt1st.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
				ProcessCopy(nFlags,m_pt1st,FALSE);
				DrawRuler(m_pt1st,point,TRUE);
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}break;
			case SEL_MODE_NEXT_NEXTPCS:
			{
				rt = AcquirePoint(nFlags, point, ptPick, &pEnt, g_IsOrthoMode(), MK_CONTROL);
				if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
//			  m_pThreadEle = NULL;   // ★
//			  m_bDrawSnap  = FALSE;  // ★

				m_pt2nd.CopyFrom(ptPick);
//				CPoint GetOrthoPoint(CDPoint ptbase,CPoint ptcur) ;

//				m_pt1st.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,0,0));
//				m_pt2nd.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
				if(GetMode() == _COPY)
				{
					if(m_bSave)
					{
//						DrawTemp(m_hdcView,m_hglrc,nFlags,ptPick,TRUE);
						ProcessCopy(nFlags,m_pt2nd,FALSE);
						::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);

						DrawRuler(m_pt1st,point,TRUE);
						DrawRuler(m_pt2nd,point,TRUE);
					}
					else
					{
						DrawTemp(m_hdcView,m_hglrc,nFlags,m_pt1st,TRUE);
						ProcessCopy(nFlags,m_pt2nd,FALSE);
						::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);
						ExecSelectMode(SEL_MODE_INDI);
						m_iLBtnCount = 0;
						SetFinishSelect(FALSE);
					}
				}
				else
				{
					ThreadSuspend();
					m_iLBtnCount = SEL_EDIT_DONE;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}	break;
		}
	}
	return;
}

void CCreateEdit_Copy::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnRButtonDown(nFlags,point);

	if(IsFinishSelect() == TRUE)
	{
		switch(m_iLBtnCount)
		{
			case 0:
			{
				m_iLBtnCount = SEL_MODE_NEXTPCS;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadResume();
			}break;
			case SEL_MODE_NEXT_NEXTPCS:
			{
//				::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);
				CDPoint ptCursorW = point;
				ptCursorW = ptCursorW.Screen2Real(m_pView);
				DrawTemp(m_hdcView,m_hglrc,-1,ptCursorW,TRUE);
//				DrawTemp(m_hdcView,m_hglrc,-1,m_ptCurrentCursor);
				DrawRuler(m_pt1st,point,TRUE);
	 			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			}break;
		}
	}
}

bool CCreateEdit_Copy::ReDraw(int mode)
{
	bool rt = true;
	if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
	{
		// After zoom, ptOld==m_pt1st causes XOR cancelation at origin; use cursor world pos instead
		CDPoint ptCursorW = m_ptCurrentCursor;
		ptCursorW = ptCursorW.Screen2Real(m_pView);
		DrawTemp(m_hdcView,m_hglrc,-1,ptCursorW,TRUE);
		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	}
/*	else if(m_iLBtnCount != 0)
	{
		DrawTemp(m_hdcView,m_hglrc,-1,m_pt1st,TRUE);
		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	}
*/	return rt;
}
bool CCreateEdit_Copy::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RULER_ON, (LPARAM)&m_ptLastCursor);
					}
					else
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
//					::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RULER_OFF, (LPARAM)&m_ptLastCursor);  //복사시 에러
					rt = false;
				}
			}
			else
			{
				DrawTemp(m_hdcView,m_hglrc,-1,m_ptCurrentCursor);
				DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				if(m_Arr.GetSize() > 0)
				{
					g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
					return FALSE;
				}
				rt = false;
			}
		}break;
		case RT_WHILL:
		{
	//			DrawTemp(m_hdcView,m_hglrc,-1,m_ptCurrentCursor);
		}break;
		case RT_RETURN:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
				}
				else
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case RT_ZOOM:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						g_SendMessageGL_VIEW(RULER_ON,NULL);
					}
				}
			}
		}break;
	}
	return rt;
}



BOOL CCreateEdit_Copy::SetInput(UINT nChar,LPCTSTR str)
{
	if(m_Arr.GetSize() == 0)
	{
		return FALSE;
	}
	if(m_iLBtnCount == SEL_MODE_INDI)
	{
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			ExecSelectMode(SEL_MODE_WINDOW);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
	}
	else if(m_iLBtnCount == SEL_MODE_NEXTPCS)
	{
		double x,y;
		if(IsNumeric_XY(str,x,y,TRUE))
			ProcessCopy(0,CDPoint(x,y),TRUE);
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	else if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
	{
		if(str == NULL)
		{
			g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
			return FALSE;
		}
		double lng,x,y;
		if(IsNumeric(str,lng) == TRUE)
		{
				double ang;
				m_pt2nd = m_ptCurrentCursor;
				m_pt2nd = m_pt2nd.Screen2Real(m_pView);
				if(g_IsOrthoMode() == TRUE)
				{
					if(abs(m_ptScreen1st.x - (int)m_ptCurrentCursor.x) >= abs(m_ptScreen1st.y - (int)m_ptCurrentCursor.y))
						m_pt2nd.y = m_pt1st.y;
					else
						m_pt2nd.x = m_pt1st.x;
				}
				ang = m_pt1st.Angle(m_pt2nd);
				m_pt2nd = m_pt1st.Rotate(ang,lng);
				ProcessCopy(0,m_pt2nd,TRUE);
		}
		else if(IsNumeric_XY(str,x,y,TRUE))
		{
			if(m_absInc == INPUT_MODE_INC)
			{
				x += m_pt1st.x;
				y += m_pt1st.y;
			}
			else if(m_absInc == INPUT_MODE_ANG)
			{
				CDPoint pt;
				pt = m_pt1st.Rotate(x*PI_RAD,y);
				x = pt.x;
				y = pt.y;
			}
			m_snap2nd = FIND_NONE;
			ProcessCopy(0,CDPoint(x,y),TRUE);
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	return TRUE;
}

void CCreateEdit_Copy::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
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

/*
BOOL CCreateEdit_Copy::OnMouseWheel(UINT nFlags, short zDelta, CPoint point)
{
//		glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(0,0,0));
	m_ArrSnap.RemoveAll();
//	DrawRuler(m_pt1st,m_ptCurrentCursor);
	DrawTemp(m_hdcView,m_hglrc,nFlags,m_pt2nd,TRUE);
	DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
//	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
//	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
	return TRUE;
}
*/


void CCreateEdit_Copy::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(IsFinishSelect() == FALSE)
	{
		CCreateSelect::OnMouseMove(nFlags,point);
	}
	else
	{
		switch(GetMode())
		{
			case _COPY:
			{
				if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
				{
					m_pt2nd = point;
					m_pt2nd = m_pt2nd.Screen2Real(m_pView);
					if(g_IsOrthoMode() == TRUE)
					{
						double dx,dy;
						dx = fabs(m_pt1st.x - m_pt2nd.x);
						dy = fabs(m_pt1st.y - m_pt2nd.y);
						if(dx > dy)
						{
							m_pt2nd.y = m_pt1st.y;
						}
						else
						{
							m_pt2nd.x = m_pt1st.x;
						}
						point = m_pt2nd.Real2Screen(m_pView);
					}
					DrawRuler(m_pt1st,point);
					DrawTemp(m_hdcView,m_hglrc,nFlags,m_pt2nd);
				}
			}break;
		}
	}
	m_ptLastCursor = point;
}

void CCreateEdit_Copy::DoCopy(bool bSave)
{
	if(m_Arr.GetSize() > 0)
	{
		HDC oldhDC = wglGetCurrentDC();
		HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_COPY);

		CDraw * pDraw,* pNew;
		double mx,my;
		mx = m_pt2nd.x - m_pt1st.x;
		my = m_pt2nd.y - m_pt1st.y;
		CDrawLinkProperty * pGrp;
		pGrp = m_pDArray->CreateCDrawLinkProperty();
		POSITION pos = m_Arr.GetHeadPosition();
//		m_pView->bDrawCallList = true;
//		DrawTemp(m_hdcView,m_hglrc,-1,m_ptCurrentCursor);
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->ClearSelect();
			pNew = pDraw->CreateEle();
			ASSERT(pNew);
			pNew->Move(mx,my);
			if(m_dRotate != 0)
				pNew->Rotate(m_pt2nd,m_dRotate);
			pNew->MoveRect(mx,my,0);

			pNew->Display(m_pView,pNew->GetColor(),pNew->GetLineType());
			if(bSave == false)
			{
				pDraw->DisplaySub(m_pView,0);
				CDrawLinkProperty * pDel;
				pDel = m_pDArray->GetAt(pDraw->GetLayer());
				pDel->GetHead()->Extract(pDraw);

				pGrp->GetHead()->AddUndoDelete(pDraw);
			}
			m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
			pGrp->GetHead()->AddUndo(pNew);
		}
		m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

		glFlush();
		glDrawBuffer(GL_BACK);
		glPopMatrix();
		glDisable(GL_COLOR_LOGIC_OP);
		wglMakeCurrent(oldhDC, oldhglRC);
	}
//	m_pDArray->ZoomExtend(TRUE);
//	GetThread()->SuspendThread();
}

////////////////////////////////////////////////////
////CCreateEdit_Rotate
///////////////////////////////////////////////
CCreateEdit_Rotate::CCreateEdit_Rotate(void)
{
	InitialRotate();
	SetType(_COPY);
	m_bSave = true;
}

CCreateEdit_Rotate::CCreateEdit_Rotate(int mode,bool bSave)
{
	SetType(mode);
	m_bSave = bSave;
	InitialRotate();
}

CCreateEdit_Rotate::CCreateEdit_Rotate(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_bSave = bSave;
	SetType(mode);
	InitSet();
	InitialRotate();
	SetSnapModeTemp(GetSnapModeOrigin());
}


CCreateEdit_Rotate::~CCreateEdit_Rotate(void)
{
	CString str = _T("**Edit_Rotate-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateEdit_Rotate::InitialRotate()
{
	CString str = _T("**Edit_Rotate-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	m_bCtrl = m_bCtrl_1st = true;
	m_dRotate = 0;
	SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_109);
	SetCreateMessage(3,IDS_MESSAGE_2);
	SetCreateMessage(4,IDS_MESSAGE_143);
	SetCreateMessage(5,IDS_MESSAGE_142);
//	SetCreateMessage(SEL_EDIT_DONE,IDS_MESSAGE_27);
//	m_bRbutton_tool = BAR_SELECT;
	m_ZoomCnt = 0;
	m_bSel = false;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
	m_itemmask = g_GetDrawItemMask();
	FindThreadStart();
}

void CCreateEdit_Rotate::DrawSpecialElement(CPoint pt)
{
	CDraw * pDraw;
	POSITION pos = m_Arr.GetHeadPosition();
	int penstyle;
	penstyle = SetROP2(g_hdcView,R2_XORPEN); //R2_COPYPEN  R2_XORPEN
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		pDraw->PlotEntity(m_pView,GetViewHDC(),pDraw->GetColorRGB(),1,m_ptOld.x,m_ptOld.y,1,1,m_dRotate,m_pt1st.x,m_pt1st.y);
		if(m_pLast == pDraw)
			break;
	}
}

void CCreateEdit_Rotate::DrawOriginSelect(UINT nFlags, CDPoint point)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	MSG msg;
	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		m_pLast = (CDraw*)m_Arr.GetNext(pos);
		m_pLast->DefineDisplay();
		if(::PeekMessage(&msg,NULL,WM_MOUSEMOVE,WM_MOUSEMOVE,PM_REMOVE))
		{
			TRACE(_T("CCreateEdit_Copy::DrawOriginSelect\n"));
			break;
		}
	}
	m_ptOld = point;
	m_ptOld -= m_pt1st;
	glFlush();

	// restore all the drawing modes
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
}

void CCreateEdit_Rotate::DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point)
{
	CDraw * pDraw;
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);
	COLORREF color;
	POSITION pos = m_Arr.GetHeadPosition();
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			color = pDraw->GetColorRGB();
			glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));
			pDraw->DisplaySub(m_pView,color);
			if(m_pLast == pDraw)
				break;
		}
	glEndList();
	glPopMatrix();
	glFlush();

	m_ptCen = point;
}
void CCreateEdit_Rotate::DrawTemp(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point, BOOL reset)
{
	static CDPoint ptOld(point);
	if(!reset && fabs(point.x-ptOld.x)<1e-9 && fabs(point.y-ptOld.y)<1e-9) return;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glPushMatrix();

	if(reset)
	{
		ptOld = point;
	}
	CDPoint pt = ptOld - m_ptCen;
	glTranslated(pt.x,pt.y,0);
	if(!reset)
	{
		CDPoint pt1 = point - m_ptCen;
		glTranslated(pt1.x,pt1.y,0);
		glTranslated(-pt.x,-pt.y,0);
	}

	glFlush();
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
	ptOld = point;
#if 0
	MSG msg;
	CDraw * pDraw;
	CDPoint ptMouse;
	ptMouse = point;
	ptMouse = ptMouse.Screen2Real(m_pView);

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	COLORREF color;
	POSITION pos = m_Arr.GetHeadPosition();
	if(m_bIsDone == false)
	{
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			if(nFlags == -1)
				color = 0;
			else
				color = pDraw->GetColorRGB();
			pDraw->DefineDisplay(1,m_ptOld.x,m_ptOld.y,1,1,(m_dRotate*180/PI),m_pt1st.x,m_pt1st.y);
			glFlush();
			if(m_pLast == pDraw)
				break;
		}
	}
	else
		m_bIsDone = false;

	pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		if(nFlags == MK_CONTROL)
		{
			if(m_bCtrl_1st == true)
			{
				m_ptCen = ptMouse;
				m_bCtrl_1st = false;
			}
			else
			{
				double ang;
				ang = m_ptCen.Angle(ptMouse);
				m_dRotate = ang;
				m_pLast = (CDraw*)m_Arr.GetNext(pos);
				m_pLast->DefineDisplay(1,m_ptOld.x,m_ptOld.y,1,1,(m_dRotate*180/PI),m_pt1st.x,m_pt1st.y);
				glFlush();
				TRACE(_T(" m_ptOld x= %0.3f,y=%0.3f\n"),m_ptOld.x,m_ptOld.y);
			}
		}
		else
		{
			if(m_bCtrl_1st == false)
			{
				CPoint cur;
				g_ptPrePos = cur = m_ptCen.Real2Screen(m_pView);
				ClientToScreen( g_pCWnd->m_hWnd, &cur );
				SetCursorPos(cur.x,cur.y);
				m_bCtrl_1st = true;
			}
			CDPoint pt = ptMouse;
			pt -= m_pt1st;
			m_pLast = (CDraw*)m_Arr.GetNext(pos);
			m_pLast->DefineDisplay(1,pt.x,pt.y,1,1,(m_dRotate*180/PI),m_pt1st.x,m_pt1st.y);
			glFlush();
			m_ptOld = pt;
		}
		if(::PeekMessage(&msg,NULL,WM_MOUSEMOVE,WM_MOUSEMOVE,PM_REMOVE))
		{
			TRACE(_T("CCreateEdit_Copy::DrawTemp %x\n"),msg.message);
			break;
		}
	}
	glFlush();

	// restore all the drawing modes
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
//	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
#endif
}

void CCreateEdit_Rotate::ProcessRotate(bool bSave)
{
	DoRotate(bSave);
	m_Arr.RemoveAll();
	SetFinishSelect(FALSE);
	m_iLBtnCount = 0;
	m_dRotate = 0.;
	ThreadResume();
	SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
	::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);
}


void CCreateEdit_Rotate::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	int snap = GetSnapMode(nFlags);
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnLButtonDown(nFlags,point);
	else if(IsFinishSelect() == TRUE)
	{
		CDPoint ptPick;
		CDraw*  pEnt = NULL;
		PICK_RESULT rt;
		switch(m_iLBtnCount)
		{
			case 3:
			{
				rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
				if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
				m_ptCen.CopyFrom(ptPick);
				m_ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}break;
			case 4:
			{
				rt = AcquirePoint(nFlags, point, m_pt1st, &pEnt, FALSE, MK_SHIFT);
				if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}break;
			case 5:
			{
				rt = AcquirePoint(nFlags, point, m_pt2nd, &pEnt, FALSE, MK_SHIFT);
				if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
				m_dRotate = m_pt1st.Angle(m_pt2nd);
				m_iLBtnCount = SEL_EDIT_DONE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}	break;
			case SEL_EDIT_DONE:
			{
				ProcessRotate(true);
			}break;
		}
	}
	return;
}

void CCreateEdit_Rotate::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnRButtonDown(nFlags,point);

	if(IsFinishSelect() == TRUE)
	{
		if(m_iLBtnCount == SEL_EDIT_DONE)
		{
				ProcessRotate(false);
		}
		else
		{
			m_iLBtnCount = 3;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			ThreadResume();
		}
	}
}

#if 0
void CCreateEdit_Copy::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
 		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			switch(m_iLBtnCount)
			{
				case SEL_MODE_INDI:
				{
					if((m_bZoom) && (m_ZoomCnt == 1))
					{
						DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
						m_bZoom = FALSE;
						NextProcess();
//						ThreadResume();
						g_SendMessageGL_VIEW(RULER_ON,NULL);
					}
					else if(m_Arr.GetSize() > 0)
					{
						ThreadResume();
					}
					else
			 			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}break;
				case SEL_MODE_COLOR:
				{
					if(m_Arr.GetSize() > 0)
					{
						m_bSel = FALSE;
						m_iLBtnCount = SEL_MODE_NEXTPCS;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTHING);
						//IDS_MESSAGE_ERR_NOTHING
				}break;
				case SEL_MODE_CHAIN:
				{
						NextProcess();
						ThreadResume();
				}break;
				case SEL_MODE_CHAIN_NEXT:  // chain 선택에서 두번째
				{
					g_pDArray->ChainSelect(&m_pt1st,NULL,m_pFind1st,NULL,&m_Arr);
					m_iLBtnCount = SEL_MODE_CHAIN;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}break;
				case SEL_MODE_NEXTPCS:
				case SEL_MODE_NEXT_NEXTPCS:
				{
			 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}break;
			}
		}
	}
	else
	::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SELECT);
	return;
}
#endif
bool CCreateEdit_Rotate::ReDraw(int mode)
{
	bool rt = true;
	if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
	{
		DrawTemp(m_hdcView,m_hglrc,-1,m_pt1st,TRUE);
	}
/*	else if(m_iLBtnCount != 0)
	{
		DrawTemp(m_hdcView,m_hglrc,-1,m_pt1st,TRUE);
		DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	}
*/	return rt;
}
bool CCreateEdit_Rotate::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RULER_ON, (LPARAM)&m_ptLastCursor);
					}
					else
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
//					::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RULER_OFF, (LPARAM)&m_ptLastCursor);  //복사시 에러
					rt = false;
				}
			}
			else
			{
				DrawTemp(m_hdcView,m_hglrc,-1,m_ptCurrentCursor);
				DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				if(m_Arr.GetSize() > 0)
				{
					g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
					return FALSE;
				}
				rt = false;
			}
		}break;
		case RT_WHILL:
		{
	//			DrawTemp(m_hdcView,m_hglrc,-1,m_ptCurrentCursor);
		}break;
		case RT_RETURN:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
				}
				else
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case RT_ZOOM:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						g_SendMessageGL_VIEW(RULER_ON,NULL);
					}
				}
			}
		}break;
	}
	return rt;
}



BOOL CCreateEdit_Rotate::SetInput(UINT nChar,LPCTSTR str)
{
	if(m_Arr.GetSize() == 0)
	{
		return FALSE;
	}
	switch(m_iLBtnCount)
	{
		case SEL_MODE_INDI:
		{
			if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
			{
				m_bZoom = TRUE;
				ExecSelectMode(SEL_MODE_WINDOW);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			}
		}break;
		case 3:
		{
			if(IsNumeric_XY(str,m_ptCen.x,m_ptCen.y,TRUE) == TRUE)
			{
				m_iLBtnCount = 4;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 4:
		{
			double radang;
			if(IsNumeric(str,radang) == TRUE)
			{
				ThreadSuspend();
				m_dRotate = g_d2r(radang);
				m_iLBtnCount = SEL_EDIT_DONE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

void CCreateEdit_Rotate::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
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
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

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
	lastPivot = pivot;
	last = tail;
}


void CCreateEdit_Rotate::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_bZoom && (m_ZoomCnt == 1))
	{
		CCreateSelect::OnMouseMove(nFlags,point);
	}
	else
	{
		switch(GetMode())
		{
			case _COPY:
			{
				if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
				{
					m_pt2nd = point;
					m_pt2nd = m_pt2nd.Screen2Real(m_pView);
					if(g_IsOrthoMode() == TRUE)
					{
						double dx,dy;
						dx = fabs(m_pt1st.x - m_pt2nd.x);
						dy = fabs(m_pt1st.y - m_pt2nd.y);
						if(dx > dy)
						{
							m_pt2nd.y = m_pt1st.y;
						}
						else
						{
							m_pt2nd.x = m_pt1st.x;
						}
						point = m_pt2nd.Real2Screen(m_pView);
					}
					DrawRuler(m_pt1st,point);
					DrawTemp(m_hdcView,m_hglrc,nFlags,m_pt2nd);
				}
			}break;
		}
	}
	m_ptLastCursor = point;
}

void CCreateEdit_Rotate::DoRotate(bool bSave)
{
	if(m_Arr.GetSize() > 0)
	{
		HDC oldhDC = wglGetCurrentDC();
		HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
		CDraw * pDraw,* pNew;
		CDrawLinkProperty * pGrp;
		pGrp = m_pDArray->CreateCDrawLinkProperty();
		POSITION pos = m_Arr.GetHeadPosition();
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->ClearSelect();
			pNew = pDraw->CreateEle();
			pNew->Rotate(m_ptCen,m_dRotate);

			pNew->SetRect();
			m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
			pGrp->GetHead()->AddUndo(pNew);

			if(bSave == false)
			{
				CDrawLinkProperty * pDel;
				pDel = m_pDArray->GetAt(pDraw->GetLayer());
				pDel->GetHead()->Extract(pDraw);
				pGrp->GetHead()->AddUndoDelete(pDraw);
			}
		}
		m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

		glFlush();
		glDrawBuffer(GL_BACK);
		glPopMatrix();
		wglMakeCurrent(oldhDC, oldhglRC);
	}
}
////////////////////////////////////////////////////
////CCalculateLength
///////////////////////////////////////////////
CCalculateLength::CCalculateLength(void)
{
	InitialCopy();
	SetType(_COPY);
}

CCalculateLength::CCalculateLength(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CCalculateLength-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	InitialCopy();
	FindThreadStart();
	SetItemMask_Minus(MY_DIM|MY_TEXT);
}

CCalculateLength::~CCalculateLength(void)
{
	CString str = _T("**CCalculateLength-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCalculateLength::InitialCopy()
{
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_23);
	SetCreateMessage(4,IDS_MESSAGE_24);
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}
BOOL CCalculateLength::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 0)
	{
		if(str == NULL)
		{
			Calculate();
		}
		else if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
	}
	else
	{
		Calculate();
	}
	return TRUE;
}
void CCalculateLength::Calculate()
{
	CString str1;
	CDraw * pDraw;
	double lng,tlng;
	tlng = 0;
	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		lng = pDraw->GetLength();
		if(m_bZoom == FALSE)
		{
			str1.Format(_T("%s Length = %0.3f"),pDraw->GetShapeTypeStr(),lng);
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)str1.GetBuffer());
		}
		tlng += lng;
	}
	str1.Format(_T("Total length = %0.3f"),tlng);
	::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)str1.GetBuffer());
}

void CCalculateLength::OnRButtonDown(UINT nFlags, CPoint point)
{
	Calculate();
}

void CCalculateLength::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CCreateSelect::OnLButtonDown(nFlags,point);
}


/////////////////////////////////////////////////////////
// 치수 업데이트
///////////////////////////////////////////////////////

CDimAUpdate::CDimAUpdate(void)
{
		CString str = _T("**CDimAUpdate Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
}

CDimAUpdate::CDimAUpdate(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
}

CDimAUpdate::~CDimAUpdate(void)
{
	CString str = _T("**CDimAUpdate End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CDimAUpdate::Initial()
{
	m_dscale =  g_GetDimScale();
	m_iLBtnCount = 2;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_167);
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_dscale);
}


void CDimAUpdate::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount== 2)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		return;
	}
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnLButtonDown(nFlags,point);
	return;
}

void CDimAUpdate::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount== 2)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		return;
	}
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnRButtonDown(nFlags,point);

	if(IsFinishSelect() == TRUE)
	{
		DoUpdate(&m_Arr,g_GetHeightDim());
		m_Arr.RemoveAll();
		SetFinishSelect(FALSE);
	}
	else if(m_iLBtnCount == 2)
	{
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
	 	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}

BOOL CDimAUpdate::DoUpdate(CPtrList * pList,double ht)
{
	BOOL rt = TRUE;
	CDraw * pDraw;

  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	
	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	POSITION pos = pList->GetHeadPosition();
	POSITION posTemp;
	while(pos != NULL)
	{
		posTemp = pos;
		pDraw = (CDraw*)pList->GetNext(pos);
		pDraw->DefineDisplay();
		pDraw->ClearSelect();
		((CDimension*)pDraw)->UpdateHeight(ht);
		pDraw->SetDisplayDirty();
		pDraw->Display(m_pView,pDraw->GetColorRGB());
		pDraw->SetRect();
	}
	glFlush();

	// restore all the drawing modes
	glPopMatrix();

	glDisable(GL_COLOR_LOGIC_OP);

	wglMakeCurrent(oldhDC, oldhglRC);
	return rt;
}
BOOL CDimAUpdate::SetInput(UINT nChar,LPCTSTR str)
{
	switch(m_iLBtnCount)
	{
		case 2:
		{
			if(str == NULL)
			{
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				double scale;
				if(IsNumeric(str,scale))
				{
					m_dscale = scale;
					g_SetDimScale(m_dscale);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					FindThreadStart(MY_DIM);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}
		}break;
		default:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);break;
	}
	return TRUE;
}
bool CDimAUpdate::Escape(int mode)
{
	bool rt = true;
	if(m_iLBtnCount == 0)
	{
		m_iLBtnCount = 2;
		SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_dscale);
	}
	else
	{
		rt = false;
	}
	return rt;
}

