#include "StdAfx.h"
#include "CreateEdit_Mirror.h"
#include "resource.h"

CCreateEdit_Mirror::CCreateEdit_Mirror(void)
{
	InitialMirror();
	m_bSave = true;
}

CCreateEdit_Mirror::CCreateEdit_Mirror(int mode,bool bSave)
{
	SetType(mode);
	m_bSave = bSave;
	InitialMirror();
}

CCreateEdit_Mirror::CCreateEdit_Mirror(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CCreateEdit_Mirror-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_bSave = bSave;
	SetType(mode);
	InitSet();
	InitialMirror();
	SetSnapModeTemp(GetSnapModeOrigin());
}


CCreateEdit_Mirror::~CCreateEdit_Mirror(void)
{
	CString str = _T("**CCreateEdit_Mirror-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	DrawRuler(0,m_ptCurrentCursor);
}

void CCreateEdit_Mirror::InitialMirror()
{
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	m_bCtrl = m_bCtrl_1st = true;
	m_dRotate = 0;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(SEL_MODE_NEXTPCS,IDS_MESSAGE_25);
	SetCreateMessage(SEL_MODE_NEXT_NEXTPCS,IDS_MESSAGE_26);
	m_ZoomCnt = 0;
	m_bSel = false;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;

   // ★ 추가
  m_bMirrorSnapDrawn = FALSE;
  m_ptMirrorSnapOld.SetPoint(0, 0, 0);

	SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
	FindThreadStart();
}

/*
void CCreateEdit_Mirror::DrawSpecialElement(CPoint pt)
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
*/
void CCreateEdit_Mirror::DrawOriginSelect(UINT nFlags, CDPoint point)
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

void CCreateEdit_Mirror::DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point)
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

void CCreateEdit_Mirror::ProcessMirror(bool bSave)
{
		DoMirror(bSave);
		m_Arr.RemoveAll();
		SetFinishSelect(FALSE);
		ThreadResume();
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, NULL);
}

void CCreateEdit_Mirror::OnLButtonDown(UINT nFlags, CPoint point)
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
			  m_pThreadEle = NULL;   // ★
			  m_bDrawSnap  = FALSE;  // ★

				m_pt1st.CopyFrom(ptPick);
//				m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
				DrawRuler(m_pt1st,point,TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}break;
			case SEL_MODE_NEXT_NEXTPCS:
			{
				rt = AcquirePoint(nFlags, point, ptPick, &pEnt, g_IsOrthoMode(), MK_CONTROL);
				if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			  m_pThreadEle = NULL;   // ★
			  m_bDrawSnap  = FALSE;  // ★

				m_pt2nd.CopyFrom(ptPick);
//				m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
				DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
				ThreadSuspend();
				m_iLBtnCount = SEL_EDIT_DONE;
				DrawRuler(m_pt1st,point,TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}	break;
			case SEL_EDIT_DONE:
			{
				ProcessMirror(true);
			}break;
		}
	}
	return;
}

void CCreateEdit_Mirror::OnRButtonDown(UINT nFlags, CPoint point)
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
			case SEL_MODE_NEXTPCS:
			{
	 			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			}break;
			case SEL_MODE_NEXT_NEXTPCS:
			{
				m_iLBtnCount = SEL_MODE_NEXTPCS;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}break;
			case SEL_EDIT_DONE:
			{
				ProcessMirror(false);
			}break;
		}
	}
}

bool CCreateEdit_Mirror::ReDraw(int mode)
{
	return true;
}
bool CCreateEdit_Mirror::Escape(int mode)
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



BOOL CCreateEdit_Mirror::SetInput(UINT nChar,LPCTSTR str)
{
	if(IsFinishSelect() == FALSE)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_UNKNOWN);
		return FALSE;
	}
	if(m_iLBtnCount == SEL_MODE_NEXTPCS)
	{
		if((wcscmp(str,_T("x")) == 0) || (wcscmp(str,_T("X")) == 0))
		{
			m_pt1st = CDPoint(-100.,0.);
			m_pt2nd = CDPoint(100.,0.);
			m_iLBtnCount = SEL_EDIT_DONE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else if((wcscmp(str,_T("y")) == 0) || (wcscmp(str,_T("Y")) == 0))
		{
			m_pt1st = CDPoint(0,-100.);
			m_pt2nd = CDPoint(0,100.);
			m_iLBtnCount = SEL_EDIT_DONE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_UNKNOWN);
	}
	else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_UNKNOWN);
	return FALSE;
}

void CCreateEdit_Mirror::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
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

// ── 강제 지우기: LButtonDown 직전, ThreadSuspend 직전에 호출 ──
void CCreateEdit_Mirror::EraseMirrorSnapPoint()
{
    if (m_bMirrorSnapDrawn == FALSE) return;

    HDC   hDC   = wglGetCurrentDC();
    HGLRC hglRC = wglGetCurrentContext();
    wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

    glDrawBuffer(GL_FRONT);
    glEnable(GL_COLOR_LOGIC_OP);
    glLogicOp(GL_XOR);

    // XOR로 동일 점을 한 번 더 그리면 지워짐
    m_ptMirrorSnapOld.Display(m_pView, RGB(0, 255, 0));

    glFlush();
    m_bMirrorSnapDrawn = FALSE;

    glDisable(GL_COLOR_LOGIC_OP);
    glDrawBuffer(GL_BACK);
    wglMakeCurrent(hDC, hglRC);
}
// ── Mirror 전용 스냅 마커 (XOR 방식, DrawSnapPoint와 동일 원리) ──
void CCreateEdit_Mirror::DrawMirrorSnapPoint()
{
    // 스냅 모드가 꺼져 있으면 아무것도 하지 않음
    if (g_IsSnapMode() == FALSE) return;

    // 스레드 변수를 한 번만 스냅샷 (XOR 쌍 불일치 방지)
    CDraw*  pThreadEle = m_pThreadEle;
    CDPoint ptThread   = m_ptThread;

    HDC   hDC   = wglGetCurrentDC();
    HGLRC hglRC = wglGetCurrentContext();
    wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

    glDrawBuffer(GL_FRONT);
    glEnable(GL_COLOR_LOGIC_OP);
    glLogicOp(GL_XOR);

    // ① 이전 마커 지우기 (같은 점을 XOR로 다시 그리면 소거됨)
    if (m_bMirrorSnapDrawn == TRUE)
        m_ptMirrorSnapOld.Display(m_pView, RGB(0, 255, 0));

    // 2) 새 마커 그리기
    if (pThreadEle)
    {
        ptThread.Display(m_pView, RGB(0, 255, 0));
        m_bMirrorSnapDrawn = TRUE;
    }
    else
    {
        m_bMirrorSnapDrawn = FALSE;
    }

    glFlush();
    m_ptMirrorSnapOld = ptThread;   // 다음 호출 때 지우기용

    glDisable(GL_COLOR_LOGIC_OP);
    glDrawBuffer(GL_BACK);
    wglMakeCurrent(hDC, hglRC);
}

void CCreateEdit_Mirror::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	CCreateSelect::OnMouseMove(nFlags,point);
//	if(IsFinishSelect() == TRUE)
//			DrawSnapPoint();

	if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
	{
		if(g_IsOrthoMode() == TRUE)
		{
			int dx = abs(m_ptScreen1st.x - point.x);
			int dy = abs(m_ptScreen1st.y - point.y);
			if(dx > dy)
				point.y = m_ptScreen1st.y;
			else
				point.x = m_ptScreen1st.x;
		}
		DrawRuler(m_pt1st,point);
	}
	m_ptLastCursor = point;
}

void CCreateEdit_Mirror::DoMirror(bool bSave)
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
			pNew->Mirror(m_pt1st,m_pt2nd);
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
