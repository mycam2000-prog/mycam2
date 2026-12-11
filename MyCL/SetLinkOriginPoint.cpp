#include "StdAfx.h"
#include "SetLinkOriginPoint.h"

#include "resource.h"
#include "../mydraw/global_draw.h"
#include "global_wire.h"

/////////////////////////////////////////////////////////////
/////CSetLinkOriginPoint
////////////////////////////////////////////////////////////
CSetLinkOriginPoint::CSetLinkOriginPoint(void)
{
	CString str= _T("**CSetLinkOriginPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SetCreateMessage(0,IDS_MESSAGE_CL_148);
	SetCreateMessage(1,IDS_MESSAGE_CL_0);
	FindThreadStart();
	SuspendThread();
	m_iLBtnCount = 0;
	GetMessageStr(MSG_COMMAND_LAYER,IDS_MESSAGE_CL_148,m_pView->layer);
//	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CSetLinkOriginPoint::~CSetLinkOriginPoint(void)
{
	CString str= _T("**CSetLinkOriginPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CSetLinkOriginPoint::OnRButtonDown(UINT nFlags, CPoint point)
{
 	if(m_iLBtnCount == 0)
	{
		ProcessInput(CDPoint(m_pView->layer,0),NULL,true);
		ResumeThread();
	}
}

void CSetLinkOriginPoint::OnLButtonDown(UINT nFlags, CPoint pt)
{
 	if(m_iLBtnCount == 0)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
	}
	else
	{
		CDPoint ptPick;
/*		int snap;
		if((nFlags & MK_CONTROL) > 0)
			snap = 0;
		else
			snap = m_pView->snap;
		int cnt;
		CDPoint ptPick;
		CDraw * pDraw=NULL;
		pDraw =	FindItem(snap,pt,ptPick,cnt,g_GetDrawItemMask());
		if(cnt < 0)
			PostFind(cnt,pDraw);
		else
			ProcessInput(ptPick,pDraw);
	}
*/
			if(IsPointSnap() == TRUE)
			{
				ptPick = GetThreadPoint();
				SetPointSnap(FALSE);
				DrawSnapPoint();
			}
			else
			{
				ptPick = pt;
				ptPick = ptPick.Screen2Real(m_pView);
			}
			ProcessInput(ptPick,NULL);
	}
	return;
}

void CSetLinkOriginPoint::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
 	switch(m_iLBtnCount)
	{
		case 0: 
		{
			m_layer = (int)pt.x;
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			if(bKeyIn == TRUE)
			{
				CDPoint ptOri;
				ptOri = m_pDArray->GetAt(m_layer)->GetHeadCL()->GetLinkHomeStartPoint();
				if(m_absInc == INPUT_MODE_INC)
				{
					pt.x += ptOri.x;
					pt.y += ptOri.y;
				}
				else if(m_absInc == INPUT_MODE_ANG)
				{
					pt = ptOri.Rotate(pt.x*PI_RAD,pt.y);
				}
			}
			m_pDArray->GetAt(m_layer)->GetHeadCL()->MoveLinkHomeStartPoint(pt);
			m_pDArray->GetAt(m_layer)->GetHeadCL()->SetRect();
//			m_pDArray->GetAt(m_layer)->SetOriginPoint(pt);
//			m_pView->Origin_X = pt.x;
//			m_pView->Origin_Y = pt.y;
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}break;
	}
}

BOOL CSetLinkOriginPoint::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
 	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(str == NULL)
			{
				SendMessageCommand(MSG_INT,MSG_INFO_ADD_PROMPT,(PVOID)&m_pView->layer);
				ProcessInput(CDPoint(m_pView->layer,0),NULL,true);
				GetThread()->ResumeThread();
			}
			else if(IsNumeric(str,x,true))
			{
				ProcessInput(CDPoint(x,x),NULL,TRUE);
				ResumeThread();
			}
		}break;
	  case 1:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

bool CSetLinkOriginPoint::Escape(int mode)
{
	bool rt = false;
	if(mode != RT_ESC)
		rt = true;
	return rt;
}

BOOL CSetLinkOriginPoint::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
TRACE(_T("CCreateLine::OnMouseWheel\n"));
	m_ArrSnap.RemoveAll();
	return TRUE;
}


void CSetLinkOriginPoint::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	DrawSnapPoint();
	m_ptLastCursor = point;
	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
}

//////////////////////////////////////////////
//
/////////////////////////////////////////////
/////////////////////////////////////////////////////////////
/////CSetLinkOriginPoint_UCS
////////////////////////////////////////////////////////////
CSetLinkOriginPoint_UCS::CSetLinkOriginPoint_UCS(void)
{
	CString str= _T("**CSetLinkOriginPoint_UCS-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_layer = m_pView->layer;
	m_dia = g_GetWireDiameter() / 2.;
//	m_bRbutton_tool = BAR_SNAP;
//	SetCreateMessage(0,IDS_MESSAGE_CL_148);
	FindThreadStart();
	SetCreateMessage(0,IDS_MESSAGE_CL_62);
	SetCreateMessage(1,IDS_MESSAGE_CL_11);
	SetCreateMessage(2,IDS_MESSAGE_CL_178);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CSetLinkOriginPoint_UCS::~CSetLinkOriginPoint_UCS(void)
{
	CString str= _T("**CSetLinkOriginPoint_UCS-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

BOOL CSetLinkOriginPoint_UCS::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	BOOL rt = TRUE;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(IsNumeric_XY(str,x,y,FALSE) == TRUE)
			{
				m_pt1st.x = x;
				m_pt1st.y = y;
				m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
				SuspendThread();
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
		}break;
		case 1:
		{
			if(str == NULL)
			{
				CString str;
				str.Format(_T("%0.3f"),m_dia);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
			}
			else if((_tcschr(str, _T(',')) != NULL) && (IsNumeric_XY(str,x,y,FALSE) == TRUE))
			{
				m_ptOrg.x = m_pt1st.x + x;
				m_ptOrg.y = m_pt1st.y + y;
				SetOriginPoint(m_pt1st,m_ptOrg);
		 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
			}
			else if(IsNumeric(str,m_dia))
			{
				CString str;
				str.Format(_T("%0.3f"),m_dia);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
			}
		}break;
	}
	return rt;
}

void CSetLinkOriginPoint_UCS::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 1)
	{
		CString str;
		str.Format(_T("%0.3f"),m_dia);
		m_iLBtnCount++;
		SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
}

void CSetLinkOriginPoint_UCS::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			CDraw*  pEnt = NULL;
			PICK_RESULT rt;
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			m_pt1st.CopyFrom(ptPick);
			SuspendThread();
			CString str;
			str.Format(_T("%0.3f"),m_dia);
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
		}break;
		case 2:
		{
			ptPick = point;
			ptPick = ptPick.Screen2Real(m_pView);
			ProcessInput(m_pt1st,ptPick);
	 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
		}break;
	}
}

BOOL CSetLinkOriginPoint_UCS::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
TRACE(_T("CCreateLine::OnMouseWheel\n"));
	m_ArrSnap.RemoveAll();
	return TRUE;
}


void CSetLinkOriginPoint_UCS::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	DrawSnapPoint();
	m_ptLastCursor = point;
	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
}
void CSetLinkOriginPoint_UCS::ProcessInput(CDPoint ptOrg,CDPoint ptDir)
{
	double ang;
	double angstep = (PI/4);
	switch(m_snap)
	{
		case FIND_MID:
		{
			CDPoint ptPer;
			switch(m_pFind1st->GetShapeType())
			{
				case ENT_LINE:
				{
					ptPer = m_pFind1st->GetNearPoint(ptDir);
					ang = ptPer.Angle(ptDir);
					m_ptOrg = ptOrg.Rotate(ang,m_dia);
				}break;
			}
		}break;
		default:
		{
			double lng;
			lng = sqrt((m_dia*m_dia) + (m_dia*m_dia));
			ang = ptOrg.Angle(ptDir);
			if((ang > 0.) && (ang < (PI/2)))
			{
				m_ptOrg = ptOrg.Rotate(angstep,lng);
			}
			else if((ang > (PI/2)) && (ang < PI))
			{
				m_ptOrg = ptOrg.Rotate(PI - angstep,lng);
			}
			else if((ang > PI) && (ang < (PI/2)+PI))
			{
				m_ptOrg = ptOrg.Rotate(PI + angstep,lng);
			}
			else
			{
				m_ptOrg = ptOrg.Rotate(PI + PI - angstep,lng);
			}
		}break;
	}
	SetOriginPoint(m_pt1st,m_ptOrg);
}

void  CSetLinkOriginPoint_UCS::SetOriginPoint (CDPoint ptOrg,CDPoint ptCL)
{
	ptOrg.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
	m_pDArray->GetAt(m_layer)->GetHeadCL()->MoveLinkHomeStartPoint(ptCL);
	m_pDArray->GetAt(m_layer)->GetHeadCL()->SetRect();
	m_pDArray->GetAt(m_layer)->SetOriginPoint(ptCL);
	m_pView->Origin_X = ptCL.x;
	m_pView->Origin_Y = ptCL.y;
	g_SendMessage_VIEW(EMT_REDRAW,NULL);
}

bool CSetLinkOriginPoint_UCS::Escape(int mode)
{
	bool rt = false;
	if(mode != RT_ESC)
		rt = true;
	return rt;
}
