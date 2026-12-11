#include "StdAfx.h"
#include "resource.h"
#include "LangApply.h"

#include "..\mydraw\drawlinkarray.h"
#include "CreateEditArray.h"


CCreateEditArray::CCreateEditArray(void)
{
	Initial();
}

CCreateEditArray::CCreateEditArray(int mode)
{
	SetType(mode);
	Initial();
}


CCreateEditArray::~CCreateEditArray(void)
{
	CString str = _T("**CreateEditArray-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreateEditArray::CCreateEditArray(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CreateEditArray-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	SetType(mode);
	m_pDArray->ClearAllFlag();
	InitSet();
	Initial();
	FindThreadStart();
}

void CCreateEditArray::Initial()
{
//	m_bRbutton_tool = TRUE;
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	SetInitMessage(m_mode);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_109);
	SetCreateMessage(SEL_COLOR_MSG_NEXT,IDS_MESSAGE_174);
	m_pNextPcs = FALSE;
}

void CCreateEditArray::SetInitMessage(int mode)
{
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	switch(m_mode)
	{
		case _ARR_RECT:
		{
			//LogWrite(_T("CCreatePoint"),_T("Arr-Rect"));
			SetCreateMessage(SEL_MODE_NEXTPCS,IDS_MESSAGE_29);
			SetCreateMessage(SEL_MODE_NEXT_NEXTPCS,IDS_MESSAGE_30);
		}break;
		case _ARR_POLAR:
		{
			//LogWrite(_T("CCreatePoint"),_T("Arr-Polar"));
			SetCreateMessage(SEL_MODE_NEXTPCS,IDS_MESSAGE_2);
			SetCreateMessage(SEL_MODE_NEXT_NEXTPCS,IDS_MESSAGE_31);
		}break;
		case _ARR_ANGLE:
		{
			//LogWrite(_T("CCreatePoint"),_T("Arr-Angle"));
			SetCreateMessage(SEL_MODE_NEXTPCS,IDS_MESSAGE_32);
			SetCreateMessage(SEL_MODE_NEXT_NEXTPCS,IDS_MESSAGE_33);
		}break;
	}
}

bool CCreateEditArray::ReDraw(int mode)
{
	bool rt=false;
	if(m_ZoomCnt == 1)
	{
		DrawScaleRect(0,m_pt1st,m_pt1st,TRUE);
		rt = true;
	}
	if((m_mode == _ARR_POLAR) && (m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS))
	{
		m_ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		rt = true;
	}
	return rt;
}
void CCreateEditArray::SendMessageSelCount()
{
		CString str,str1;
		str1 = EmtLoadString(IDS_MESSAGE_121);
		str.Format(str1,m_Arr.GetSize(),m_cntSel);
		SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

void CCreateEditArray::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnLButtonDown(nFlags,point);
	else if(IsFinishSelect() == TRUE)
	{
		switch(m_iLBtnCount)
		{
			case SEL_MODE_NEXTPCS:
			{
				if((m_mode == _ARR_RECT) || (m_mode == _ARR_ANGLE))
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
				else
				{
 					CDPoint ptPick;
					CDraw*  pEnt = NULL;
					PICK_RESULT rt;
					rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
					if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
					ThreadSuspend();
					m_ptPick.CopyFrom(ptPick);

					m_ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
					ProcessInput(nFlags,m_ptPick,FALSE);
				}
			}break;
			case SEL_MODE_NEXT_NEXTPCS:
			{
				switch(m_mode)
				{
					case _ARR_RECT:
					case _ARR_ANGLE:
					{
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
					}break;
					default:
					{
						CDPoint ptPick;
						m_pFind2nd =	FindItem(m_pView->snap,point,ptPick,m_cnt,g_GetDrawItemMask());
						if((m_pView->snap <= 1) || (m_pFind2nd))
						{
							ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
							ProcessInput(nFlags,ptPick,FALSE);
						}
					};break;
				}
			}	break;
			case SEL_ANGLE_SEL:
			{
				CDPoint ptPick;
				if(IsPointSnap() == TRUE)
				{
					ptPick = GetThreadPoint();
					SetPointSnap(FALSE);
					DrawSnapPoint();
				}
				else
				{
					ptPick = point;
					ptPick = ptPick.Screen2Real(m_pView);
				}
				ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(6));
	//				m_iLBtnCount = SEL_ANGLE_SEL;

				m_iLBtnCount = SEL_EDIT_DONE;
				double a1 = PI / 2.;
				double a2 = PI;
				double a3 = a2 + PI / 2.;
				double a4 = a2 + a2;
				double ang;
				ang = m_ptAng1st.Angle(ptPick);
				if(ang > (PI + PI)) ang -= (PI + PI);
				if((ang > a1) && (ang <= a2))
					ang = ang - a1;
				else if((ang > a2) && (ang <= a3))
					ang = ang - a2;
				else if((ang > a3) && (ang <= a4))
					ang = ang - a3;

				if(fabs(a1-ang) > ang)
				{
					if(nFlags & MK_CONTROL)
						m_pt2nd.x = a1-ang;
					else
						m_pt2nd.x = -ang;
				}
				else
				{
					if(nFlags & MK_CONTROL)
						m_pt2nd.x = -ang;
					else
						m_pt2nd.x = a1-ang;
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(5));
				m_bIsDone = TRUE;
			}break;
		}
	}
//	SendMessageSelCount();
	return;
}

void CCreateEditArray::OnRButtonDown(UINT nFlags, CPoint point)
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
				if(m_mode != _ARR_POLAR)
					ThreadSuspend();
			}break;
		}
	}
	return;
}

void CCreateEditArray::DrawRuler(CDPoint pivot, CPoint tail, BOOL reset)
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


void CCreateEditArray::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if((m_bZoom) && (m_ZoomCnt == 1))
	{
			g_SendMessageGL_VIEW(RULER_OFF,NULL);
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			BOOL bDownMid;
			if((nFlags & MK_MBUTTON) > 0)
				bDownMid = TRUE;
			else
				bDownMid = FALSE;
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,bDownMid);
	}
	m_ptLastCursor = point;
}

BOOL CCreateEditArray::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	if(m_iLBtnCount == SEL_MODE_NEXTPCS)
	{
		double x,y;
		switch(m_mode)
		{
			case _ARR_RECT:
			{
				if(IsNumeric_XY(str,x,y,FALSE))
				{
					m_pt1st.x = x;
					m_pt1st.y = y;
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}break;
			case _ARR_ANGLE:
			{
				if(IsNumeric_XY(str,x,y,FALSE))
				{
					m_ang = x * PI_RAD;
					m_dist = y;
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}break;
			default:
			{
				if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(0,CDPoint(x,y),TRUE);
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}break;
		}
	}
	else if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
	{
		switch(m_mode)
		{
			case _ARR_ANGLE:
			{
				double x;
				if(IsNumeric(str,x))
				{
					m_cnt = (int)x;
					DoExec();
					ThreadResume();
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}break;
			case _ARR_POLAR:
			case _ARR_RECT:
			{
				double x,y;
				if(IsNumeric_XY(str,x,y,FALSE))
					ProcessInput(0,CDPoint(x,y),TRUE);
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}break;
			default:
			{
				double x,y;
				if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(0,CDPoint(x,y),TRUE);
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}break;
		}
	}
	return TRUE;
}


void CCreateEditArray::ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL Rbtn)
{
	ProcessArrRect_Polar(nFlags,pt,bKeyIn);
}

void CCreateEditArray::ProcessArrRect_Polar(UINT nFlags,CDPoint pt,BOOL bKeyIn)
{
	if((m_iLBtnCount == SEL_MODE_NEXTPCS) || (m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS))
	{
		if(bKeyIn)
		{
			switch(m_iLBtnCount)
			{
				case SEL_MODE_NEXTPCS:
				{
					m_iLBtnCount++;
					m_pt1st = pt;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}break;
				case SEL_MODE_NEXT_NEXTPCS:
				{
					m_iLBtnCount = 0;
					m_pt2nd.x = pt.x;
					m_pt2nd.y = pt.y;
					DoExec();
					Initial();
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
					ThreadResume();
				}break;
			}
		}
		else
		{
			switch(m_iLBtnCount)
			{
				case SEL_MODE_NEXTPCS:
				{
					m_iLBtnCount++;
					m_pt1st = pt;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}break;
				case SEL_MODE_NEXT_NEXTPCS:
				{
					m_iLBtnCount = 0;
					m_pt2nd.x = pt.x;
					m_pt2nd.y = pt.y;
					DoExec();
					Initial();
					m_Arr.RemoveAll();
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
				}break;
			}
		}
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	}
}

CDPoint CCreateEditArray::GetEnent(UINT nFlags,CDPoint pt,BOOL bKeyIn,int & cnt)
{
	CDPoint ptr;
	if(bKeyIn)
	{
		cnt = 1;
		return pt;
	}

	if(((nFlags & MK_CONTROL) > 0) || (m_pView->snap == 0))
	{
		ptr = pt;
		ptr = ptr.Screen2Real(m_pView);
		cnt = 1;
		return ptr;
	}
	else
	{
		CDraw * pDraw;
		pDraw =	FindItem(m_pView->snap,pt,ptr,cnt,g_GetDrawItemMask());
		if(pDraw)
		{
			if(cnt < 0)
			{
				PostFind(cnt,pDraw);
				cnt = SANP_INT;
				return ptr;
			}
			else
			{
				cnt = 1;
				return ptr;
			}
		}
	}
	cnt = 0;
	return pt;
}

void CCreateEditArray::DoArrRect(bool bSave)
{
	if(m_Arr.GetSize() > 0)
	{

		CDraw * pDraw,* pNew;
		if(m_pt2nd.y == 0)
			m_pt2nd.y = 1;
		if(m_pt2nd.x == 0)
			m_pt2nd.x = 1;
		if(m_pt1st.x == 0)
			m_pt1st.x = 1;
		
		CDrawLinkProperty * pGrp;
		pGrp = m_pDArray->CreateCDrawLinkProperty();
		double mx,my,bx,by;
		mx = m_pt1st.y;
		my = m_pt2nd.y;
		int nstart;
		short lay = GetACtiveLayer();
		POSITION pos = m_Arr.GetHeadPosition();
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->ClearSelect();
			nstart = 1;
			for(int j=0; j < (int)m_pt2nd.x; j++)
			{
				by = j * my;
				for(int i=nstart; i < (int)m_pt1st.x; i++)
				{
					bx = i * mx;
					pNew = pDraw->CreateEle();
					pNew->Move(bx,by);
					pNew->MoveRect(bx,by,0);
					pNew->Display(m_pView,pNew->GetColorRGB());
					pNew->SetLayer(lay);
					m_pDArray->GetAt(lay)->GetHead()->Add(pNew);
					pGrp->GetHead()->AddUndo(pNew);
				}
				nstart = 0;
			}
		}
		m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
		m_Arr.RemoveAll();
	}
}


void CCreateEditArray::DoArrPolar(bool bSave)
{
	if(m_Arr.GetSize() > 0)
	{
		CDraw * pDraw,* pNew;
		if(m_pMainWnd->GetSafeHwnd() != NULL)
		{
			CDrawLinkProperty * pGrp;
			pGrp = m_pDArray->CreateCDrawLinkProperty();
			double ang;
			POSITION pos = m_Arr.GetHeadPosition();
			short lay = GetACtiveLayer();
			while(pos != NULL)
			{
				pDraw = (CDraw*)m_Arr.GetNext(pos);
				pDraw->ClearSelect();
//				pDraw->DefineDisplay();
				for(int i= 1; i < (int)m_pt2nd.x; i++)
				{
					ang = i * m_pt2nd.y * PI_RAD;
					pNew = pDraw->CreateEle();
					pNew->Rotate(m_pt1st,ang);
					pNew->SetRect();
					pNew->SetLayer(lay);
					pNew->Display(m_pView,pNew->GetColorRGB());
					m_pDArray->GetAt(lay)->GetHead()->Add(pNew);
					pGrp->GetHead()->AddUndo(pNew);
				}
			}
			m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
		}
		m_Arr.RemoveAll();
	}
}



void CCreateEditArray::DoExec(bool bSave)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	switch(m_mode)
	{
		case _ARR_RECT:	DoArrRect(bSave); break;
		case _ARR_POLAR: DoArrPolar(bSave); break;
		case _ARR_ANGLE: DoArrAngle(m_cnt,m_ang,m_dist,bSave); break;
	}

	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(hDC, hglRC);

	m_Arr.RemoveAll();
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateEditArray::DoArrAngle(int cnt,double ang,double lng,bool bSave)
{
	if(m_Arr.GetSize() == 0) return;

	CDraw * pDraw,* pNew;
	if(m_pMainWnd->GetSafeHwnd() != NULL)
	{
		CDrawLinkProperty * pGrp;
		pGrp = m_pDArray->CreateCDrawLinkProperty();
		double mx,my;
		POSITION pos = m_Arr.GetHeadPosition();
		short lay = GetACtiveLayer();
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->ClearSelect();
			pDraw->DefineDisplay();
			for(int i= 1; i < cnt; i++)
			{
				mx = cos(ang) * (lng * i);
				my = sin(ang) * (lng * i);
				pNew = pDraw->CreateEle();
				pNew->Move(mx,my);
				pNew->SetRect();
				pNew->SetLayer(lay);
				pNew->Display(m_pView,pNew->GetColorRGB());
				m_pDArray->GetAt(lay)->GetHead()->Add(pNew);
				pGrp->GetHead()->AddUndo(pNew);
			}
		}
		m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	}
	m_Arr.RemoveAll();
}

void CCreateEditArray::NextProcess(int no)
{
	SendMessageSelCount();
	if(m_ZoomCnt == 1)
	{
		DrawScaleRect(0,m_ptPreviouPoint,m_ptCurrentCursor,TRUE);
	}
	m_bZoom = false;
	m_ZoomCnt = 0;
	m_bSel = false;
	m_iLBtnCount = SEL_MODE_NEXTPCS;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(no));
	if((m_mode == _ROTATE) || (m_mode == _MIRROR)|| (m_mode == _SCALE))
	{
		ThreadResume();
	}
}


bool CCreateEditArray::Escape(int mode)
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
//					::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, RULER_OFF, (LPARAM)&m_ptLastCursor);
					rt = false;
				}
			}
			else if(m_iLBtnCount == SEL_MODE_NEXT_NEXTPCS)
			{
				DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
				rt = false;
			}
			else
				rt = false;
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
						g_SendMessageGL_VIEW(RULER_ON,NULL);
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
		case RT_TAB:
		{
			m_Arr.RemoveAll();
			m_pDArray->ReverseSelected(&m_Arr);
			m_pDArray->Render(GLWIREFRAME);
//			RemoveAll_PointData(&m_Arr);
		}break;
	}
	return rt;
}

