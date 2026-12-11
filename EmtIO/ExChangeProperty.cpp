#include "StdAfx.h"
#include "ExChangeProperty.h"
#include "resource.h"


CExChangeProperty::CExChangeProperty(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**CExChangeProperty-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
	FindThreadStart(MY_LINE|MY_ARC|MY_CIRCLE);
	g_SetSnapMode(FALSE);
}


CExChangeProperty::~CExChangeProperty(void)
{
	m_itemmask = m_mask_temp;
	CString str = _T("**CChangeCircleProperty-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CExChangeProperty::Initial()
{
	g_pCreateDraw = this;
 	m_pDArray->ClearAllFlag();
	m_col =	m_ltype = 0;
	m_iLBtnCount = 5;
	m_mask_temp = m_itemmask & 0xffffff7f;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_23);
	SetCreateMessage(4,IDS_MESSAGE_24);
	SetCreateMessage(5,IDS_MESSAGE_125);
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CExChangeProperty::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(	m_iLBtnCount == 5)
	{
		CDraw * pDraw;
		pDraw =	GetThreadEle();
		if(pDraw)
		{
			m_col = pDraw->GetColorNo();
			m_ltype = pDraw->GetLineType();
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
	}
	else
		CCreateSelect::OnLButtonDown(nFlags,point);
}
void CExChangeProperty::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 0)
		Do();
	else
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	return;
}

void CExChangeProperty::Do()
{
		HDC oldhDC = wglGetCurrentDC();
		HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

		glDrawBuffer(GL_FRONT);

		POSITION pos;
		pos = m_Arr.GetHeadPosition();
		CDraw * pDraw;
 		int col = 1;
		int size = m_Arr.GetCount();
		while (pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->SetSelected(FALSE);
			pDraw->SetColor(m_col);
			if(pDraw->GetShapeType() != ENT_POINT)
				pDraw->SetLineType(m_ltype);
			pDraw->SetDisplayDirty();
			pDraw->Display(m_pView,pDraw->GetColorRGB(),m_ltype);
		}
		glFlush();
		glDrawBuffer(GL_BACK);
		wglMakeCurrent(oldhDC, oldhglRC);
		m_Arr.RemoveAll();
//		g_SendMessageGL_VIEW(RULER_ON,NULL);
}
#if 0
void CExChangeProperty::SelectZoom(UINT nFlags, CPoint point)
{
	if(m_ZoomCnt == 0)
	{
			m_ZoomCnt ++;
			m_pt1st = point;
			m_pt1st = m_pt1st.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
			::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
//				g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
	else if((m_bZoom) && (m_ZoomCnt == 1))
	{
		m_ZoomCnt = 0;
		m_pt2nd = point;
		m_pt2nd = m_pt2nd.Screen2Real(m_pView);
		DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
		::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,&m_Arr);
		POSITION pos,postemp;
		pos = m_Arr.GetHeadPosition();
		CDraw * pDraw;
 		int cnt = 1;
		int size = m_Arr.GetCount();
		while (pos != NULL)
		{
			postemp = pos;
			pDraw = (CDraw*)m_Arr.GetNext(pos);
/*			if(fabs(((CCircle*)pDraw)->GetRadius() - rad) > ZERO)
			{
				pDraw->SetSelected(false);
				m_Arr.RemoveAt(postemp);
			}
*/
		}

		HDC oldhDC = wglGetCurrentDC();
		HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

		glDrawBuffer(GL_FRONT);

		pos = m_Arr.GetHeadPosition();
		size = m_Arr.GetCount();
		while(pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->DefineDisplay();
		}

		glFlush();

		glDrawBuffer(GL_BACK);

		wglMakeCurrent(oldhDC, oldhglRC);
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
}
#endif