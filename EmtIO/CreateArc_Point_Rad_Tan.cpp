#include "StdAfx.h"

#include "resource.h"
#include "..\mydraw\global_draw.h"
#include "..\mydraw\circle.h"
#include "..\mydraw\Arc.h"

#include "CreateArc_Point_Rad_Tan.h"

CCreateArc_Point_Rad_Tan::CCreateArc_Point_Rad_Tan(void)
{
	CString str = _T("**CCreateArc_Point_Rad_Tan-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray = NULL;
//	Initial(TRUE);
	m_rad = 0.;
}

CCreateArc_Point_Rad_Tan::CCreateArc_Point_Rad_Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int type)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	SetType(type);
	FindThreadStart();
	Initial(TRUE);
}

CCreateArc_Point_Rad_Tan::~CCreateArc_Point_Rad_Tan(void)
{
//	DrawTemp(TRUE);
	CString str = _T("**CCreateArc_Point_Rad_Tan-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateArc_Point_Rad_Tan::Initial(BOOL bAll)
{
	Clear();
	m_iMax = m_ii = 0;
	CString str = _T("**CCreateArc_Point_Rad_Tan-Start");
 	SetCreateMessage(0,IDS_MESSAGE_4);
	SetCreateMessage(1,IDS_MESSAGE_72);
	SetCreateMessage(2,IDS_MESSAGE_63);
	SetCreateMessage(3,IDS_MESSAGE_159);
	ThreadSuspend();
		
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_rad = g_GetDefaultValue(ARC_RAD_TAN);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_rad);
}

void CCreateArc_Point_Rad_Tan::DrawTemp(BOOL reset)
{
	if(m_iMax == 0) return;
	static CArc cir;
	static CDPoint pt;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	cir.SetOriginPoint(m_centers[m_ii].ptCen);
	cir.SetRadius(m_rad);
	cir.SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
	cir.DisplaySub(m_pView,COLOR_RULER_GRAY,LINETYPE_CONTINUOS);
	if(!reset)
	{
		m_ii = CIRCULATE_0(m_ii,m_iMax);
		cir.SetOriginPoint(m_centers[m_ii].ptCen);
		cir.SetRadius(m_rad);
		cir.SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
		cir.DisplaySub(m_pView,COLOR_RULER_GRAY,LINETYPE_CONTINUOS);
	}
	glFlush();

	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
}

bool CCreateArc_Point_Rad_Tan::ReDraw(int mode)
{
	DrawTemp(TRUE);
	return true;
}

bool CCreateArc_Point_Rad_Tan::Escape(int mode)
{
	bool rt;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 1)
		{
			m_rad = g_GetDefaultValue(ARC_RAD_TAN);
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(0),(PVOID)&m_rad);
		}
		else if(m_iLBtnCount == 2)
		{
			if(m_pFind1st)
			{
				m_pFind1st->SetSelected(FALSE);
//				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_pFind1st = NULL;
			}
		}
		else if(m_iLBtnCount == 3)
		{
			if(m_pFind1st)
			{
				m_pFind2nd->SetSelected(FALSE);
//				m_pFind2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_pFind2nd = NULL;
			}
			if(m_iMax > 0)
			{
				DrawTemp(TRUE);
			}
		}
		m_iLBtnCount--;
		if(m_iLBtnCount > 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));

		m_bIsRulerFlag = FALSE;
	}
	else if(mode == RT_ZOOM_ESC)
	{
		if(m_iLBtnCount >= 0)
		{
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
	}

	if(m_iLBtnCount >= 0)
		rt = true;
	else
		rt = false;
	return rt;
}



void CCreateArc_Point_Rad_Tan::Add()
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


void CCreateArc_Point_Rad_Tan::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

BOOL CCreateArc_Point_Rad_Tan::SetInput(UINT nChar,LPCTSTR str)
{
 	if(m_iLBtnCount == 0)
	{
		m_rad = 0;
		if(str == NULL) 
		{
			m_rad = g_GetDefaultValue(ARC_RAD_TAN);
		}
		else if(IsNumeric(str,m_rad,TRUE))
		{
			g_SetDefaultValue(ARC_RAD_TAN,m_rad);
		}
		if(m_rad > 0)
		{
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			if(m_mode != ARC_2PR_TAN)
				ThreadResume();
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_LARGEZERO);
	}
	else
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	}
	return TRUE;
}

void CCreateArc_Point_Rad_Tan::OnLButtonDown(UINT nFlags, CPoint point)
{
	int snap = FIND_NEAR;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 1:
		{
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_pt1st.CopyFrom(ptPick);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}break;
		case 2:
		{
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_pt2nd.CopyFrom(ptPick);
			m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);

			std::vector<CDPoint> centers;
			Calculate2Tangent(m_rad,NULL,NULL,m_pt1st,m_pt2nd,centers);
			m_iMax = centers.size();
			ARC_CEN_2A arc;
			double sa,ea;
			ArcInfo info;
			for(int i=0; i < m_iMax; i++)
			{
				memset(&arc,0,sizeof(ARC_CEN_2A));
				arc.ptCen = centers[i];
				sa = centers[i].Angle(m_pt1st);
				ea = centers[i].Angle(m_pt2nd);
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
			if(m_centers.size() > 0)
			{
				DrawTemp(TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				ThreadSuspend();
			}
			else
			{
				SendMessageCommand(MSG_ERROR,IDS_ERR_RAD_SMALL);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_rad);
			}
		}break;
		case 3:
		{
			DrawTemp(TRUE);
			Add();
			ThreadResume();
			return;
		}break;
	}
}

void CCreateArc_Point_Rad_Tan::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 0)
				SetInput(NULL,NULL);
			else if(m_iLBtnCount == 3)
				DrawTemp();
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

