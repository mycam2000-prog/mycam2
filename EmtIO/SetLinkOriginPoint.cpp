#include "StdAfx.h"
#include "SetLinkOriginPoint.h"

#include "resource.h"

/////////////////////////////////////////////////////////////
/////CSetLinkOriginPoint
////////////////////////////////////////////////////////////
CSetLinkOriginPoint::CSetLinkOriginPoint(void)
{
}


CSetLinkOriginPoint::~CSetLinkOriginPoint(void)
{
	CString str= _T("**CSetLinkOriginPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


CSetLinkOriginPoint::CSetLinkOriginPoint(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str= _T("**CSetLinkOriginPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
//	m_bRbutton_tool = BAR_SNAP;
	SetCreateMessage(0,IDS_MESSAGE_148);
	SetCreateMessage(1,IDS_MESSAGE_0);
	FindThreadStart();
	GetThread()->SuspendThread();
	m_iLBtnCount = 0;
	GetMessageStr(MSG_COMMAND_LAYER,IDS_MESSAGE_148,m_pView->layer);
//	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CSetLinkOriginPoint::OnLButtonDown(UINT nFlags, CPoint pt)
{
 	if(m_iLBtnCount == 0)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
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
			m_pMainWnd->RedrawWindow(NULL, NULL,RDW_INVALIDATE );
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
				GetThread()->ResumeThread();
			}
		}break;
	  case 1:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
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
}


CSetLinkOriginPoint_UCS::~CSetLinkOriginPoint_UCS(void)
{
	CString str= _T("**CSetLinkOriginPoint_UCS-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


CSetLinkOriginPoint_UCS::CSetLinkOriginPoint_UCS(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str= _T("**CSetLinkOriginPoint_UCS-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_layer = m_pView->layer;
	m_dia = g_GetWireDiameter();
//	m_bRbutton_tool = BAR_SNAP;
//	SetCreateMessage(0,IDS_MESSAGE_148);
	FindThreadStart();
	SetCreateMessage(0,IDS_MESSAGE_62);
	SetCreateMessage(1,IDS_MESSAGE_178);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//	GetMessageStr(MSG_COMMAND_LAYER,IDS_MESSAGE_148,);
//	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CSetLinkOriginPoint_UCS::OnLButtonDown(UINT nFlags, CPoint pt)
{
	CDPoint ptPick;
	int cnt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(IsPointSnap() == TRUE)
			{
				m_pt1st = GetThreadPoint();
				SetPointSnap(FALSE);
				DrawSnapPoint();
			}
			else
			{
				m_pt1st = pt;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
			}
				CString str;
				str.Format(_T("%0.3f"),m_dia);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
				m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
/*			if((nFlags & MK_CONTROL) > 0)
				m_snap = 0;
			else
				m_snap = m_pView->snap;
			CDraw * pDraw;
			pDraw =	FindItem(m_snap,pt,ptPick,cnt,g_GetDrawItemMask());
			if(cnt < 0)
				PostFind(cnt,pDraw);
			else
			{
				m_pFind1st = pDraw;
				m_pt1st = ptPick;
				m_iLBtnCount++;
//				GetMessageStr(MSG_COMMAND_DEFAULT,IDS_MESSAGE_178,m_lng);
				CString str;
				str.Format(_T("%0.3f"),m_dia);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&str);
				m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//				ProcessInput(ptPick,pDraw);
			}
*/
		}break;
		case 1:
		{
			ptPick = pt;
			ptPick = ptPick.Screen2Real(m_pView);
			ProcessInput(m_pt1st,ptPick);
	 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}break;
	}
	return;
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
			m_lng = m_dia / 2.;
			CDPoint ptPer;
			switch(m_pFind1st->GetShapeType())
			{
				case ENT_LINE:
				{
					ptPer = m_pFind1st->GetNearPoint(ptDir);
					ang = ptPer.Angle(ptDir);
					m_ptOrg = ptOrg.Rotate(ang,m_lng);
				}break;
			}
		}break;
		default:
		{
			double rad = m_dia / 2.;
			m_lng = sqrt((rad*rad) + (rad*rad));
			ang = ptOrg.Angle(ptDir);
			if((ang > 0.) && (ang < (PI/2)))
			{
				m_ptOrg = ptOrg.Rotate(angstep,m_lng);
			}
			else if((ang > (PI/2)) && (ang < PI))
			{
				m_ptOrg = ptOrg.Rotate(PI - angstep,m_lng);
			}
			else if((ang > PI) && (ang < (PI/2)+PI))
			{
				m_ptOrg = ptOrg.Rotate(PI + angstep,m_lng);
			}
			else
			{
				m_ptOrg = ptOrg.Rotate(PI + PI - angstep,m_lng);
			}
		}break;
	}
	m_ptOrg.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);

	m_pDArray->GetAt(m_layer)->GetHeadCL()->MoveLinkHomeStartPoint(m_ptOrg);
	m_pDArray->GetAt(m_layer)->GetHeadCL()->SetRect();
	m_pDArray->GetAt(m_layer)->SetOriginPoint(m_ptOrg);
	m_pView->Origin_X = m_ptOrg.x;
	m_pView->Origin_Y = m_ptOrg.y;
	m_pMainWnd->RedrawWindow(NULL, NULL,RDW_INVALIDATE );
}


bool CSetLinkOriginPoint_UCS::Escape(int mode)
{
	bool rt = false;
	if(mode != RT_ESC)
		rt = true;
	return rt;
}
