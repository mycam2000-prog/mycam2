#include "StdAfx.h"
#include "CreateCircle_Tagent.h"

#include "resource.h"
#include "../mydraw/circle.h"

CCreateCircle_Tagent::CCreateCircle_Tagent(void)
{
}

CCreateCircle_Tagent::CCreateCircle_Tagent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateCircle"),_T("Start"));
	CString str = _T("**CCreateCircle_Tagent-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	FindThreadStart();
	ThreadSuspend();
	Initial();
}

CCreateCircle_Tagent::~CCreateCircle_Tagent(void)
{
	m_centers.clear();
}
void CCreateCircle_Tagent::Initial()
{
	CString str = _T("**CCreateCircle_Tagent-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_iLBtnCount = 0;
 	SetCreateMessage(0,IDS_MESSAGE_4);
	SetCreateMessage(1,IDS_MESSAGE_72);
	SetCreateMessage(2,IDS_MESSAGE_170);
	SetCreateMessage(3,IDS_MESSAGE_159);
	m_rad = g_GetDefaultValue(ARC_RAD_TAN);
	m_ii = m_iMax = 0;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_rad);
}

void CCreateCircle_Tagent::DrawTemp(BOOL reset)
{
	if(m_iMax == 0) return;
	CCircle cir;
	CDPoint pt;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	pt.x = centers[m_ii].x;
	pt.y = centers[m_ii].y;
	cir.SetOriginPoint(pt);
	cir.SetRadius(m_rad);
	cir.DisplaySub(m_pView,COLOR_TEMP_RULER,LINETYPE_HIDDEN);
	if(!reset)
	{
		m_ii = CIRCULATE_0(m_ii,m_iMax);
		pt.x = centers[m_ii].x;
		pt.y = centers[m_ii].y;
		cir.SetOriginPoint(pt);
		cir.SetRadius(m_rad);
		cir.DisplaySub(m_pView,COLOR_TEMP_RULER,LINETYPE_RULER);
	}
	glFlush();

	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
}

bool CCreateCircle_Tagent::ReDraw(int mode)
{
	DrawTemp(TRUE);
	return true;
}

bool CCreateCircle_Tagent::Escape(int mode)
{
	bool rt = false;
	return rt;
}

void CCreateCircle_Tagent::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	m_ptLastCursor = point;
}


void CCreateCircle_Tagent::OnLButtonDown(UINT nFlags, CPoint point)
{
 	switch(m_iLBtnCount)
	{
		case 1:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_pt1st.CopyFrom(ptPick);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			g_SetSnapMode(FALSE);
		}break;
		case 2:
		{
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
			{
				m_pt2nd = GetThreadNearPoint();
#ifdef _DEBUG
				m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
				Calculate2Tangent(m_rad,NULL,m_pFind1st,m_pt1st,m_pt2nd,centers);
				m_iMax = centers.size();
				DrawTemp(TRUE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadSuspend();
			}
		}break;
		case 3:
		{
			DrawTemp(TRUE);
			Add();
			m_iLBtnCount = 1;
			ThreadResume();
			g_SetSnapMode(TRUE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}

void CCreateCircle_Tagent::Add()
{
	CCircle * pCir;
	pCir = new CCircle(m_pView,centers[m_ii],m_rad);
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pCir);
	pCir->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pCir->GetColorRGB());
	m_pDArray->m_pUndo->SaveUndo(pCir);
	centers.clear();
	m_ii = m_iMax = 0;
}

BOOL CCreateCircle_Tagent::SetInput(UINT nChar,LPCTSTR str)
{
	if((str == NULL) && (m_iLBtnCount == 0)) 
	{
		m_iLBtnCount++;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		ThreadResume();
		return TRUE;
	}
	else if(str == NULL)
		return FALSE;

	if(IsNumeric(str,m_rad) == TRUE)
	{
		m_iLBtnCount++;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		ThreadResume();
	}
	return TRUE;
}
void CCreateCircle_Tagent::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 0)
			{
				if(m_rad > 0)
				{
					ThreadResume();
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);

			}
			else if(m_iLBtnCount == 3)
				DrawTemp();
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}


////////////////////////////////////////////////////////////////////////////
///
//
///
////////////////////////////////////////////////////////////////////////////////
CCreateArc_Tagent::CCreateArc_Tagent(void)
{
}

CCreateArc_Tagent::CCreateArc_Tagent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateCircle"),_T("Start"));
	CString str = _T("**CCreateArc_Tagent-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	FindThreadStart();
	ThreadSuspend();
	Initial();
}

CCreateArc_Tagent::~CCreateArc_Tagent(void)
{
	CString str = _T("**CCreateArc_Tagent-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CCreateArc_Tagent::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 0)
			{
				if(m_rad > 0)
				{
					ThreadResume();
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);

			}
			else if(m_iLBtnCount == 3)
				DrawTemp();
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}


void CCreateArc_Tagent::OnLButtonDown(UINT nFlags, CPoint point)
{
	pEntPick = NULL;
 	switch(m_iLBtnCount)
	{
		case 0:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);break;
		case 1:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_pt1st.CopyFrom(ptPick);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			g_SetSnapMode(FALSE);
		}break;
		case 2:
		{
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
			{
				m_pt2nd = GetThreadNearPoint();
				m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColorRGB());
#ifdef _DEBUG
				m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
				Calculate2Tangent(m_rad,NULL,m_pFind1st,m_pt1st,m_pt2nd,centers);
				m_iMax = centers.size();
				GetAngleTan_Tan(m_rad,m_pt1st,m_pFind1st,centers);
				DrawTemp(TRUE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadSuspend();
			}
		}break;
		case 3:
		{
			DrawTemp(TRUE);
			Add();
			m_iLBtnCount = 1;
			ThreadResume();
			g_SetSnapMode(TRUE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}

bool CCreateArc_Tagent::Escape(int mode)
{
	bool rt = false;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 3)
			DrawTemp(TRUE);
	}
	return rt;
}
void CCreateArc_Tagent::Add()
{
	CArc * pArc;
	pArc = new CArc();
	pArc->SetOriginPoint(m_centers[m_ii].ptCen);
	pArc->SetRadius(m_rad);
	pArc->SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
	pArc->SetDir(DIR_CCW);
	pArc->SetColor(m_pView->color);
	pArc->SetLayer(m_pView->layer);
	pArc->SetRect();
	pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);
	m_pDArray->m_pUndo->SaveUndo(pArc);
	m_iLBtnCount = 1;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	m_iMax = m_ii = 0;
	Clear();
}

void CCreateArc_Tagent::DrawTemp(BOOL reset)
{
	if(m_iMax == 0) return;
	static CArc cir;
	static CDPoint pt;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	cir.SetOriginPoint(m_centers[m_ii].ptCen);
	cir.SetRadius(m_rad);
	cir.SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
	cir.DisplaySub(m_pView,RGB(128,128,128),LINETYPE_CONTINUOS);
	if(!reset)
	{
		m_ii = CIRCULATE_0(m_ii,m_iMax);
		cir.SetOriginPoint(m_centers[m_ii].ptCen);
		cir.SetRadius(m_rad);
		cir.SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
		cir.DisplaySub(m_pView,RGB(128,128,128),LINETYPE_CONTINUOS);
	}
	glFlush();

	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);
}

bool CCreateArc_Tagent::ReDraw(int mode)
{
	DrawTemp(TRUE);
	return true;
}

void CCreateArc_Tagent::GetAngleTan_Tan(double rad,CDPoint ptc1,CDraw * p2nd,std::vector<CDPoint>& centers)
{
	m_iMax = centers.size();
	if(m_iMax == 0)
	{
		m_iLBtnCount = 0;
		ThreadSuspend();
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	ARC_CEN_2A arc;
	double sa,ea,lng;
	ArcInfo info;
	m_centers.clear();
	CCircle c1;
	int no;
	CDPoint ptc2;
	for(int i=0; i < m_iMax; i++)
	{
		memset(&arc,0,sizeof(ARC_CEN_2A));
		arc.ptCen = centers[i];

		c1.SetOriginPoint(arc.ptCen);
		c1.SetRadius(rad);
		ptc2 = c1.Intersect(p2nd,m_pt2nd,no,lng);
#ifdef _DEBUG
		c1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,255,0));
		ptc1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
		ptc2.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
#endif
		sa = centers[i].Angle(ptc1);
		ea = centers[i].Angle(ptc2);
		arc.sa = sa;
		arc.ea = ea;
		info = GetShorterArc(centers[i],m_rad,sa,ea);
		arc.dir = TRUE;
		if(info.ccw == FALSE)
		{

			arc.sa = ea;
			arc.ea = sa;
		}
		m_centers.push_back(arc);
	}
}

