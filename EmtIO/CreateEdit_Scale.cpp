#include "StdAfx.h"
#include "CreateEdit_Scale.h"

#include "resource.h"

CCreateEdit_Scale::CCreateEdit_Scale(void)
{
	InitialScale();
	m_bSave = true;
}

CCreateEdit_Scale::CCreateEdit_Scale(int mode,bool bSave)
{
	SetType(mode);
	m_bSave = bSave;
	InitialScale();
}

CCreateEdit_Scale::CCreateEdit_Scale(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_bSave = bSave;
	SetType(mode);
	InitSet();
	InitialScale();
	SetSnapModeTemp(GetSnapModeOrigin());
}


CCreateEdit_Scale::~CCreateEdit_Scale(void)
{
//	RemoveRuler();
	m_ptOld = m_ptCurrentCursor;
	m_ptOld = m_ptOld.Screen2Real(m_pView);
	m_ptOld -= m_pt1st;
	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
/*	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		m_pLast = (CDraw*)m_Arr.GetNext(pos);
		m_pLast->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pLast->GetColor());
	}
*/

	CString str = _T("**Edit_Scale-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	DrawRuler(0,m_ptCurrentCursor);
}

void CCreateEdit_Scale::InitialScale()
{
	CString str = _T("**Edit_Scale-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	m_bCtrl = m_bCtrl_1st = true;
	m_pt2nd.x = m_pt2nd.y = 1.;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_2);
	SetCreateMessage(4,IDS_MESSAGE_28);
	SetCreateMessage(SEL_EDIT_DONE,IDS_MESSAGE_27);
//	m_bRbutton_tool = BAR_SELECT;
	m_ZoomCnt = 0;
	m_bSel = false;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	FindThreadStart();
}

void CCreateEdit_Scale::DrawOriginSelect(UINT nFlags, CDPoint point)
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

void CCreateEdit_Scale::DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point)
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
			pDraw->Display(m_pView,color);
			glCallList(pDraw->GetNoGenList());
			if(m_pLast == pDraw)
				break;
		}
	glEndList();
	glPopMatrix();
	glFlush();

	m_ptCen = point;
}
void CCreateEdit_Scale::DrawTemp(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point, BOOL reset)
{
	static CDPoint ptOld(point);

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

void CCreateEdit_Scale::ProcessScale(bool bSave)
{
		DoScale(bSave);
		m_Arr.RemoveAll();
		SetFinishSelect(FALSE);
		ThreadResume();
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);
}


void CCreateEdit_Scale::OnLButtonDown(UINT nFlags, CPoint point)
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
				ThreadSuspend();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}break;
			case 4:
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}break;
			case SEL_EDIT_DONE:
			{
				ProcessScale(true);
			}break;
		}
	}
	return;
}

void CCreateEdit_Scale::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnRButtonDown(nFlags,point);

	if(IsFinishSelect() == TRUE)
	{
		if(m_iLBtnCount == SEL_EDIT_DONE)
		{
				ProcessScale(false);
		}
		else
		{
			m_iLBtnCount = 3;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
	}
}

bool CCreateEdit_Scale::ReDraw(int mode)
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
bool CCreateEdit_Scale::Escape(int mode)
{
	bool rt = true;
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
			rt = false;
		}
		rt = false;
	}
	return rt;
}



BOOL CCreateEdit_Scale::SetInput(UINT nChar,LPCTSTR str)
{

	if(str == NULL) return FALSE;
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
				m_ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 4:
		{
			if(IsNumeric_XY(str,m_pt2nd.x,m_pt2nd.y,FALSE) == TRUE)
			{
				m_iLBtnCount = SEL_EDIT_DONE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadSuspend();
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

void CCreateEdit_Scale::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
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


void CCreateEdit_Scale::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	CCreateSelect::OnMouseMove(nFlags,point);
	if(IsFinishSelect() == TRUE)
	{
		DrawSnapPoint();
	}
	m_ptLastCursor = point;
	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
/*
	m_ptCurrentCursor = point;
	if(m_bZoom && (m_ZoomCnt == 1))
	{
		CCreateSelect::OnMouseMove(nFlags,point);
	}
	else
	{
	}
	if(IsFinishSelect() == TRUE)
	{
		DrawSnapPoint();
		glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
	}
	m_ptLastCursor = point;
*/
}

void CCreateEdit_Scale::DoScale(bool bSave)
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
			pNew->Scale(m_ptCen,m_pt2nd.x,m_pt2nd.y);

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
