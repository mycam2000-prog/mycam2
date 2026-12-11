#include "StdAfx.h"
#include "LaserArangeCopy.h"

#include "Resource.h"
#define LNG_ATTACH 70.

CLaserArangeCopy::CLaserArangeCopy(void)
{
}

CLaserArangeCopy::CLaserArangeCopy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CLaserArangeCopy-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_mode = mode;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_ang = 0.;
	m_pMat = g_New_Matrix();
	g_Get_Matrix_identity();
//	m_Mirror_X = m_Mirror_Y = FALSE;
//	m_pSelArrange = m_pDArray->GetArrangeLinkProperty(0);
	m_pSelArrange = m_pDArray->GetCurrentArrange_Link();
	SetCreateMessage(0,IDS_MESSAGE_21);
	SetCreateMessage(1,IDS_MESSAGE_22);
	SetCreateMessage(2,IDS_MESSAGE_24);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CLaserArangeCopy::~CLaserArangeCopy(void)
{
	RemoveSelect();
	g_Delete_Matrix(m_pMat);
}

void CLaserArangeCopy::RemoveSelect()
{
	CClLinkList * pTar;
	POSITION pos;
	pos = m_ListSel.GetHeadPosition();
	while (pos != NULL)
	{
		pTar = (CClLinkList*)m_ListSel.GetNext(pos);
		pTar->SetSelected(FALSE);
	}
	if(m_mode == MULTI_MOVE)
	{
		pos = m_ListSel.GetHeadPosition();
		while (pos != NULL)
		{
			pTar = (CClLinkList*)m_ListSel.GetNext(pos);
			pTar->Remove_CallList();
			pTar->SetDraw(FALSE);
		}
	}
}

void CLaserArangeCopy::Add(CDPoint pt)
{
	CClLinkList * pTar,* pNew;
	POSITION pos;
	pos = m_ListSel.GetHeadPosition();
	if(m_mode == MULTI_COPY)
	{
		while (pos != NULL)
		{
			pTar = (CClLinkList*)m_ListSel.GetNext(pos);
			pNew = new CClLinkList(pTar);
			pNew->glPlotEntity(m_hdcView, m_hglrc,m_pView);
			pNew->Translate(0,0,1,1,0,0,0,0,0);
			pNew->SetRectWater();
			m_pSelArrange->AddWaterLinkList(pNew);
		}
	}
	else
	{
		while (pos != NULL)
		{
			pTar = (CClLinkList*)m_ListSel.GetNext(pos);
			pTar->glPlotEntity(m_hdcView, m_hglrc,m_pView);
			pTar->Translate(0,0,1,1,0,0,0,0,0);
			pTar->SetDraw(TRUE);
			pTar->SetSelected(FALSE);
			pTar->SetRectWater();
		}
		m_ListSel.RemoveAll();
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
//	g_Get_Matrix_identity();
	DrawRuler_Arrange();
}

void CLaserArangeCopy::SetRect()
{
	m_Rect.top = -DBL_MAX;
	m_Rect.bottom = DBL_MAX;
	m_Rect.left = DBL_MAX;
	m_Rect.right = -DBL_MAX;

	CClLinkList * pTar;
	POSITION pos;
	pos = m_ListSel.GetHeadPosition();
	while (pos != NULL)
	{
		pTar = (CClLinkList*)m_ListSel.GetNext(pos);
		m_Rect.left = __min(m_Rect.left, pTar->GetRect()->left);
		m_Rect.bottom = __min(m_Rect.bottom, pTar->GetRect()->bottom);
		m_Rect.right = __max(m_Rect.right, pTar->GetRect()->right);
		m_Rect.top = __max(m_Rect.top, pTar->GetRect()->top);
	}
	m_ptCenCl.x = (m_Rect.left + m_Rect.right) / 2.;
	m_ptCenCl.y = (m_Rect.bottom + m_Rect.top) / 2.;
}
void CLaserArangeCopy::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_ListSel.GetCount() > 0)
	{
		SetRect();
		RemoveSelect();
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		m_iLBtnCount = 2;
		ReDraw(0);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}
void CLaserArangeCopy::Calculate_Matrix(CDPoint point)
{
		g_Get_Matrix_identity();
		g_Get_Matrix_accumtranslate(point.x,point.y,0);
//		if(m_Mirror_X == TRUE)
//			g_Get_Matrix_accummirror_X();
//		if(m_Mirror_Y == TRUE)
//			g_Get_Matrix_accummirror_Y();
		g_Get_Matrix_accumrotateZ(m_ang);
		g_Get_Matrix_accumtranslate(-m_ptCenCl.x,-m_ptCenCl.y,0);
}

int CLaserArangeCopy::FindItemRectCL(CDPoint pt1,CDPoint pt2,CPtrList	* pListGroup)
{
	int cnt;
	cnt = m_pSelArrange->FindArrangeLinkList(pt1,pt2,pListGroup);
	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
	CString str,str1;
	str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_121);
	str.Format(str1,cnt,pListGroup->GetSize());

	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
	return cnt;
}

void CLaserArangeCopy::OnMouseMove(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 1:
		{
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			g_SendMessageGL_VIEW(RULER_OFF,NULL);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd);
		}break;
		case 2:
		{
			CDPoint ptNear;
			m_bAttach = FALSE;
			m_ptCurrentCursor = point;
			m_pt1st = point;
			m_pt1st = m_pt1st.Screen2Real(m_pView);
			m_pt2nd = m_pt1st;
			Calculate_Matrix(m_pt2nd);
			m_bAttach = m_pSelArrange->Search_Realtime_NEWS(LNG_ATTACH/m_pView->ZoomLevel,&m_ListSel,&m_pt2nd,m_org_news,ptNear);
/*
			if(m_org_news.bottom < (LNG_ATTACH/m_pView->ZoomLevel))
			{
				m_pt2nd.y -= m_org_news.bottom;
				m_bAttach = TRUE;
			}
			if(m_org_news.top < (LNG_ATTACH/m_pView->ZoomLevel))
			{
				m_pt2nd.y += m_org_news.top;
				m_bAttach = TRUE;
			}
			if(m_org_news.left < (LNG_ATTACH/m_pView->ZoomLevel))
			{
				m_pt2nd.x -= m_org_news.left;
				m_bAttach = TRUE;
			}
			if(m_org_news.right < (LNG_ATTACH/m_pView->ZoomLevel))
			{
				m_pt2nd.x += m_org_news.right;
				m_bAttach = TRUE;
			}
*/
			DrawRuler(nFlags,m_pt2nd);
		}break;
	}
}

void CLaserArangeCopy::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;
	switch(m_iLBtnCount)
	{
		case 0:
		{
				m_pt1st = point;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
				m_bZoom = TRUE;
				g_SendMessageGL_VIEW(RULER_OFF,NULL);
				DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
/*			if(m_bAttach == FALSE)
			{
				m_pt1st = point;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
			}
*/
			//			MakeCL(nFlags,m_pt2nd);
		}break;
		case 1:
		{
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			g_SendMessageGL_VIEW(RULER_ON,NULL);
			FindItemRectCL(m_pt1st,m_pt2nd,&m_ListSel);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 2:
		{
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			Add(m_pt2nd);
		}break;
	}
}

BOOL CLaserArangeCopy::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) > 0))
	{
		double ang;
		CDPoint ptl,ptr;
	//	m_pt2nd = m_ptCurrentCursor;
//		m_pt2nd = m_pt2nd.Screen2Real(m_pView);
		DrawRuler(0,m_pt2nd,TRUE);
		if(((nFlags & MK_CONTROL) > 0) && ((nFlags & MK_SHIFT) > 0))
		{
			ang = 1.;
		}
		else if((nFlags & MK_SHIFT) > 0)
		{
			ang = 5.;
		}
		else if((nFlags & MK_CONTROL) > 0)
			ang = 15.;

		if(zDelta > 0)
			m_ang += PI/180*ang;
		else
			m_ang -= PI/180*ang;

		if(m_ang > (PI+PI)) m_ang -= (PI+PI);
		else if(m_ang < -(PI+PI)) m_ang += (PI+PI);

		Calculate_Matrix(m_pt2nd);
//		CDPoint ptCenMove = m_pChoiceGrp->GetRectTranslate(ptl,ptr,m_lngx,m_lngy);
//		m_lngx /= 2.;
//		m_lngy /= 2.;
		DrawRuler(0,m_pt2nd,TRUE);
		PrintAngleMessage(0);
	}
	return TRUE;
}

void CLaserArangeCopy::DrawRuler(UINT nFlags, CDPoint point, BOOL reset)
{
	static CDPoint lastPivot(point);
	if(reset)
	{
		lastPivot = point;
	}
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glColor3ub(128, 128, 128);

	double xx,yy;
	xx = lastPivot.x;
	yy = lastPivot.y;
	Calculate_Matrix(lastPivot);

	CClLinkList	* pTar;
	POSITION pos;
	pos = m_ListSel.GetHeadPosition();
	while (pos != NULL)
	{
		pTar = (CClLinkList*)m_ListSel.GetNext(pos);
		pTar->DisplayRuler(0,m_pView,RGB(128,128,128),lastPivot.x-m_ptCenCl.x,lastPivot.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
		pTar->DisplayBoundary_Ruler(m_pView,RGB(0,128,0),lastPivot.x-m_ptCenCl.x,lastPivot.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
	}
/*
	glColor3ub(128,128,128);
	glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
  	glVertex3d(xx-(m_lngx+m_lng_search),yy+m_lngy+m_lng_search,0);
  	glVertex3d(xx-(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy+(m_lngy+m_lng_search),0);
	glEnd();
*/
	if(!reset)
	{
		xx = point.x;
		yy = point.y;
		Calculate_Matrix(point);
		pos = m_ListSel.GetHeadPosition();
		while (pos != NULL)
		{
			pTar = (CClLinkList*)m_ListSel.GetNext(pos);
			pTar->DisplayRuler(0,m_pView,RGB(128,128,128),point.x-m_ptCenCl.x,point.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
			pTar->DisplayBoundary_Ruler(m_pView,RGB(0,128,0),point.x-m_ptCenCl.x,point.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
		}
/*
		glColor3ub(128,128,128);
		glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
  	glVertex3d(xx-(m_lngx+m_lng_search),yy+m_lngy+m_lng_search,0);
  	glVertex3d(xx-(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy+(m_lngy+m_lng_search),0);
		glEnd();
*/
	}

	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	wglMakeCurrent(hDC, hglRC);
	lastPivot = point;
}

bool CLaserArangeCopy::ReDraw(int mode)
{
TRACE("CLaserArangeCopy::ReDraw\n");
//	m_pt2nd = m_ptCurrentCursor;
//	m_pt1st = m_pt2nd.Screen2Real(m_pView);
if(m_iLBtnCount == 0)
{
	DrawRuler_Arrange();
}
else if(m_iLBtnCount == 2)
{
	DrawRuler_Arrange();
	DrawRuler(0,m_pt2nd,TRUE);
}
	return true;
}
void CLaserArangeCopy::DrawRuler_Arrange()
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);
	glEnable(GL_COLOR_LOGIC_OP);

	g_Get_Matrix_identity();
	m_pSelArrange->DisplayBoundary_Ruler(m_pView,0);

	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	wglMakeCurrent(hDC, hglRC);

}
void CLaserArangeCopy::PrintAngleMessage(int mode)
{
	CString str,str1;
	switch(mode)
	{
		case 0:
		{
			str1.LoadString(IDS_MESSAGE_177);
			str.Format(str1,m_ang * 180 / PI);
		}break;
	}
	g_SendMessageCommand(MSG_INFO,0,&str);
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

bool CLaserArangeCopy::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case RT_ESC:
		{
			RemoveSelect();
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			rt = false;
		}break;
		case RT_RETURN:
		{
		}break;
		case RT_ZOOM:
		{
		}break;
	}
	return rt;
}
