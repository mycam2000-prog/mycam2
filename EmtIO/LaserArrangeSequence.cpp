#include "StdAfx.h"
#include "LaserArrangeSequence.h"

#include "Resource.h"

CLaserArrangeSequence::CLaserArrangeSequence(void)
{
}

CLaserArrangeSequence::CLaserArrangeSequence(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CLaserArrangeSequence-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pList1st = m_pList2nd = NULL;
//	m_Mirror_X = m_Mirror_Y = FALSE;
//	m_pSelArrange = m_pDArray->GetArrangeLinkProperty(0);
	m_pSelArrange = m_pDArray->GetCurrentArrange_Link();
	if(m_pSelArrange == NULL)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
	else
	{
		DrawRuler();
		SetCreateMessage(0,IDS_MESSAGE_179);
		SetCreateMessage(1,IDS_MESSAGE_180);
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}


CLaserArrangeSequence::~CLaserArrangeSequence(void)
{
	Reset();
	CString str= _T("**CLaserArrangeSequence-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CLaserArrangeSequence::Reset()
{
	if(m_pList1st)
	{
		m_pList1st->SetSelected(FALSE);
		m_pList1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	if(m_pList2nd)
	{
		m_pList2nd->SetSelected(FALSE);
		m_pList2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
}

void CLaserArrangeSequence::DrawRuler()
{
	if(m_pSelArrange)
	{
		HDC hDC = wglGetCurrentDC();
		HGLRC hglRC = wglGetCurrentContext();
		wglMakeCurrent(m_hdcView, m_hglrc);
		// set drawing mode to front-buffer, etc
		glDrawBuffer(GL_FRONT);

		CDPoint ptStart;
		CClLinkList	* pTar;
		pTar = m_pSelArrange->GetAtCL(0);
		while(pTar)
		{
			pTar->PlotRapid(ptStart);
			pTar = pTar->m_pNext;
		}

//		glFlush();
//		glDisable(GL_COLOR_LOGIC_OP);
		wglMakeCurrent(hDC, hglRC);
	}
}

void CLaserArrangeSequence::OnMouseMove(UINT nFlags, CPoint point)
{
	DrawRuler();
}

bool CLaserArrangeSequence::ReDraw(int mode)
{
	DrawRuler();
	return true;
}
void CLaserArrangeSequence::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	Reset();
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CLaserArrangeSequence::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;
	switch(m_iLBtnCount)
	{
		case 0:
		{
				m_pt1st = point;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
				m_pList1st = m_pSelArrange->FindItemArrangeLinkList(m_pView,m_pt1st);
				if(m_pList1st == NULL)
				{
					m_pList1st = m_pSelArrange->GetAtCL(0);
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
					m_pList1st->SetSelected(TRUE);
					m_pList1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
		}break;
		case 1:
		{
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			m_pList2nd = m_pSelArrange->FindItemArrangeLinkList(m_pView,m_pt2nd);
			if(m_pList2nd == NULL)
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
			else
			{
				m_pList1st->SetSelected(FALSE);
				m_pList1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pSelArrange->InsertArrangeAfter(m_pList1st,m_pList2nd);
				DrawRuler();
				m_pList1st = m_pList2nd;
				m_pList1st->SetSelected(TRUE);
				m_pList1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_pList2nd = NULL;
			}
		}break;
	}
}


