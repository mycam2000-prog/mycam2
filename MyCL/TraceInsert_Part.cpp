#include "StdAfx.h"

#include "global_wire.h"
#include "Resource.h"

#include "TraceInsert_Part.h"


CTraceInsert_Part::CTraceInsert_Part(BOOL bArray)
{
	CString str = _T("**CTraceInsert_Part-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_bArray = bArray;
}


CTraceInsert_Part::~CTraceInsert_Part(void)
{
	m_List.RemoveAll();
	m_pt1st.SetDrawStyle(POINT_USUAL);
	CString str = _T("**CTraceInsert_Part-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CTraceInsert_Part::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	m_pAddStart = m_pEle1st = m_pEle2nd = NULL;
	SetCreateMessage(0,IDS_MESSAGE_CL_111);
	SetCreateMessage(1,IDS_MESSAGE_CL_112);
	SetCreateMessage(2,IDS_MESSAGE_CL_23);
	SetCreateMessage(3,IDS_MESSAGE_CL_24);
	SetCreateMessage(4,IDS_MESSAGE_CL_100);
	SetCreateMessage(5,IDS_MESSAGE_CL_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
//	CString str = _T("**CutPropertyChange-InitSetCreateMessage()");
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CTraceInsert_Part::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	int cnt;
	CCl_Ele * pArr[NO_SEL_MAX];
	CClLinkList * pList = NULL;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	m_pAddStart = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(pList)
			{
				double tol;
				m_pGroup = pList->GetAt(0);
				m_no1st = m_pGroup->FindItemOrigin(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
				m_pEle1st = pArr[0];
				m_pEle1st->glBlinking(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(pList)
			{
				if(m_pGroup == pList->GetAt(0))
				{
					double tol;
					int no = m_pGroup->FindItemOrigin(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
					m_pEle2nd = pArr[0];
					m_pEle2nd->glBlinking(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
					CCl_Ele * p1st;
					if(no > m_no1st)
					{
						p1st = m_pEle1st;
						while(p1st)
						{
							m_List.AddTail(p1st);
							if(p1st == m_pEle2nd)
								break;
							p1st = p1st->m_pNext;
						}
					}
					else
					{
						p1st = m_pEle1st;
						while(p1st)
						{
							m_List.AddTail(p1st);
							if(p1st == m_pEle2nd)
								break;
							p1st = p1st->m_pReverse;
						}
					}
					m_iLBtnCount++;
					DrawRuler(FALSE,FALSE);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
		}break;
		case 2:
		{
			int cnt;
			m_pFind1st =  FindItem(FIND_END,point,ptPick,cnt,MY_MASK_ALL);
			if(m_pFind1st)
			{
				m_pt1st = ptPick;
				m_pt1st.SetDrawStyle(POINT_DIAMOND);
				DrawRuler(TRUE,FALSE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 3:
		{
			int cnt;
			m_pFind2nd =  FindItem(FIND_END,point,ptPick,cnt,MY_MASK_ALL);
			if(m_pFind1st)
			{
				m_pt2nd = ptPick;
				m_pt2nd.SetDrawStyle(POINT_DIAMOND);
				DrawRuler(TRUE,TRUE);
				m_lng_x = m_pt2nd.x - m_pt1st.x;
				m_lng_y = m_pt2nd.y - m_pt1st.y;
				if(m_bArray == FALSE)
				{
/*					CCl_Ele * pEle;
					ptstart = ((CCl_Ele*)m_List.GetHead())->GetElement()->GetPoint();
					ptstart = ptstart.Move(m_lng_x,m_lng_y);
					ptend = m_pGroup->GetTail()->GetXYPoint();
					pEle = new CCl_Ele(ptend,ptstart);
					pEle->SetMoveCode(MOVE_LINE_RAPID);
					m_pGroup->AddTail(pEle,0,0);
*/
					m_pAddStart = m_pGroup->GetTail();
					AddCopy(m_lng_x,m_lng_y);
					ResetCondition();
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
}

void CTraceInsert_Part::ResetCondition()
{
	m_pGroup->CreateAll_Condition();
	m_pGroup->Remove_CallList(TRUE);
	m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColor());
	DisplayCL_Offset(m_pGroup);
}

void CTraceInsert_Part::AddCopy(double x,double y)
{
	CCl_Ele * pEle,* pNew;
	CDPoint ptstart,ptend;
	ptstart = ((CCl_Ele*)m_List.GetHead())->GetElement()->GetPoint();
	ptstart = ptstart.Move(x,y);
	ptend = m_pGroup->GetTail()->GetXYPoint();
	pEle = new CCl_Ele(ptend,ptstart);
	pEle->SetMoveCode(MOVE_LINE_RAPID);
	m_pGroup->Add(pEle);
	POSITION pos;
	pos = m_List.GetHeadPosition();
	while(pos != NULL)
	{
		pEle = (CCl_Ele*)m_List.GetNext(pos);
		m_pGroup->AddTail(pEle,x,y);

	}
}

void CTraceInsert_Part::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
}

BOOL CTraceInsert_Part::SetInput(UINT nChar,LPCTSTR str)
{
	if(m_pAddStart)
	{
		CString szcmd;
		szcmd = str;
		szcmd.MakeUpper();
		if(szcmd == "D")
		{
			m_pGroup->RemoveAt2End(m_pAddStart->GetNext());
			ResetCondition();
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
			m_pAddStart = NULL;
		}
	}
	return TRUE;
}
void CTraceInsert_Part::DrawRuler(BOOL b1st,BOOL b2nd)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	POSITION pos;
	CCl_Ele * pEle;
	pos = m_List.GetHeadPosition();
	while(pos != NULL)
	{
		pEle = (CCl_Ele*)m_List.GetNext(pos);
		pEle->Display(m_pView,RGB(255,0,0));
	}
	if(b1st == TRUE)
		m_pt1st.Display(m_pView,RGB(255,0,0));
	if(b2nd == TRUE)
		m_pt2nd.Display(m_pView,RGB(0,255,0));

	glDrawBuffer(GL_BACK);
	wglMakeCurrent(hDC, hglRC);
}
bool CTraceInsert_Part::ReDraw(int mode)
{
	switch(m_iLBtnCount)
	{
		case 2:	DrawRuler(FALSE,FALSE); break;
		case 3:	DrawRuler(TRUE,FALSE); break;
		case 4:
		case 5:	DrawRuler(TRUE,TRUE); break;
	}
		
	return true;
}

bool CTraceInsert_Part::Escape(int mode)
{
	bool rt = true;
	switch(m_iLBtnCount)
	{
		case 0:
		case 1:
		case 2:
			rt = false;break;
		case 3:
		{
			m_iLBtnCount--;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
	}
	return rt;
}

void CTraceInsert_Part::OnKeyDown(UINT nChar)
{
	switch(nChar)
	{
		case VK_F1:   //VK_ADD: // +
		{
		}break;
		case VK_F2:  // VK_SUBTRACT: // -
		{
		}break;
		case VK_PRIOR: // pgUp
		{
		}break;
		case VK_NEXT: // pgDn
		{
		}break;
		case VK_SPACE:
		{ 
		}break;
		case VK_HOME:
		{
		}break;
		case VK_END:
		{
		}break;
		case VK_UP:
		{
		}break;
		case VK_DOWN:
		{
		}break;
	}
}

///////////////////////////////////////////////////////////
// CTraceInsert_Pitch
////////////////////////////////////////////////////////
CTraceInsert_Pitch::CTraceInsert_Pitch(BOOL bArray)
{
	CString str = _T("**CTraceInsert_Pitch-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_bArray = bArray;
}


CTraceInsert_Pitch::~CTraceInsert_Pitch(void)
{
	m_List.RemoveAll();
	m_pt1st.SetDrawStyle(POINT_USUAL);
	CString str = _T("**CTraceInsert_Pitch-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CTraceInsert_Pitch::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	m_pAddStart = m_pEle1st = m_pEle2nd = NULL;
	SetCreateMessage(0,IDS_MESSAGE_CL_111);
	SetCreateMessage(1,IDS_MESSAGE_CL_119);
	SetCreateMessage(2,IDS_MESSAGE_CL_112);
	SetCreateMessage(3,IDS_MESSAGE_CL_119);
	SetCreateMessage(4,IDS_MESSAGE_CL_23);
	SetCreateMessage(6,IDS_MESSAGE_CL_100);
	SetCreateMessage(7,IDS_MESSAGE_CL_101);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
//	CString str = _T("**CutPropertyChange-InitSetCreateMessage()");
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CTraceInsert_Pitch::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	int cnt;
	CCl_Ele * pArr[NO_SEL_MAX];
	CClLinkList * pList = NULL;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(pList)
			{
				double tol;
				m_pGroup = pList->GetAt(0);
				m_pAddStart = NULL;
				m_no1st = m_pGroup->FindItemOrigin(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
				m_pEle1st = pArr[0];
				m_pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
//				m_pEle1st->glBlinking(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(pList)
			{
				if(m_pGroup == pList->GetAt(0))
				{
					m_pt2nd = ptReal; 
					double tol;
					m_no2nd = m_pGroup->FindItemOrigin(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
					m_pEle2nd = pArr[0];
					m_pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
		}break;
		case 4:
		{
			int cnt;
			m_pFind1st =  FindItem(FIND_END,point,ptPick,cnt,MY_MASK_ALL);
			if(m_pFind1st)
			{
				m_pt1st = ptPick;
				m_pt1st.SetDrawStyle(POINT_DIAMOND);
				DrawRuler(TRUE,FALSE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 5:
		{
			if(FindItem(FIND_END,point,ptPick,cnt,MY_MASK_ALL))
			{
				m_pt2nd = ptPick;
				m_pt2nd.SetDrawStyle(POINT_DIAMOND);
				DrawRuler(TRUE,TRUE);
				m_lng_x = m_pt2nd.x - m_pt1st.x;
				m_lng_y = m_pt2nd.y - m_pt1st.y;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 6:
		{
			FindItem(FIND_NONE,point,ptPick,cnt,MY_MASK_ALL);
			double x,y;
			x = fabs(ptPick.x - m_pt1st.x);
			y = fabs(ptPick.y - m_pt1st.y);
			m_pAddStart = m_pGroup->GetTail();
			ExecArray(x,y);
			m_pEle1st = m_pEle2nd = NULL;
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_List.RemoveAll();
		}break;
	}
}

void CTraceInsert_Pitch::ExecArray(double x,double y)
{
	double fx,fy;
	if(fabs(x) > fabs(y))
	{
		fx = fabs(m_lng_x);
		m_nopitch = (x + fx / 2.) / fx;
		for(int i=1; i <= m_nopitch; i++)
		{
			x = m_lng_x * i;
			AddCopy( x,0);
		}
		ResetCondition();
	}
	else
	{
		fy = fabs(m_lng_y);
		m_nopitch = (y + fy / 2.) / fy;
		for(int i=1; i <= m_nopitch; i++)
		{
			y = m_lng_y * i;
			AddCopy( 0,y);
		}
		ResetCondition();
	}
}

void CTraceInsert_Pitch::GetElement(CDPoint ptReal)
{
	CCl_Ele * pArr[NO_SEL_MAX];
	double tol;
	CDPoint ptPick;
	CCl_Ele * p1st;
	if(m_no2nd > m_no1st)
	{
		p1st = m_pEle1st;
		while(p1st)
		{
			m_List.AddTail(p1st);
			if(p1st == m_pEle2nd)
				break;
			p1st = p1st->m_pNext;
		}
	}
	else
	{
		p1st = m_pEle1st;
		while(p1st)
		{
			m_List.AddTail(p1st);
			if(p1st == m_pEle2nd)
				break;
			p1st = p1st->m_pReverse;
		}
	}
}

void CTraceInsert_Pitch::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	switch(m_iLBtnCount)
	{
		case 1:
		case 2:
		{
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 3:
		{
			GetElement(m_pt2nd);
			DrawRuler(FALSE,FALSE); 
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}
void CTraceInsert_Pitch::ResetCondition()
{
	m_pGroup->CreateAll_Condition();
	m_pGroup->Remove_CallList(TRUE);
	m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColor());
	DisplayCL_Offset(m_pGroup);
}

void CTraceInsert_Pitch::AddCopy(double x,double y)
{
	CCl_Ele * pEle,* pNew;
	CDPoint ptstart,ptend;
	ptstart = ((CCl_Ele*)m_List.GetHead())->GetElement()->GetPoint();
	ptstart = ptstart.Move(x,y);
	ptend = m_pGroup->GetTail()->GetXYPoint();
	pEle = new CCl_Ele(ptend,ptstart);
	pEle->SetMoveCode(MOVE_LINE_RAPID);
	m_pGroup->Add(pEle);
	POSITION pos;
	pos = m_List.GetHeadPosition();
	while(pos != NULL)
	{
		pEle = (CCl_Ele*)m_List.GetNext(pos);
		m_pGroup->AddTail(pEle,x,y);
	}
}

BOOL CTraceInsert_Pitch::SetInput(UINT nChar,LPCTSTR str)
{
	if(m_pAddStart)
	{
		CString szcmd;
		szcmd = str;
		szcmd.MakeUpper();
		if(szcmd == "D")
		{
			m_pGroup->RemoveAt2End(m_pAddStart->GetNext());
			ResetCondition();
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
			m_pAddStart = NULL;
		}
	}
	return TRUE;
}
void CTraceInsert_Pitch::DrawRuler(BOOL b1st,BOOL b2nd)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);
	POSITION pos;
	CCl_Ele * pEle;
	pos = m_List.GetHeadPosition();
	while(pos != NULL)
	{
		pEle = (CCl_Ele*)m_List.GetNext(pos);
		pEle->Display(m_pView,RGB(255,0,0));
	}
	if(b1st == TRUE)
		m_pt1st.Display(m_pView,RGB(255,0,0));
	if(b2nd == TRUE)
		m_pt2nd.Display(m_pView,RGB(0,255,0));

	glDrawBuffer(GL_BACK);
	wglMakeCurrent(hDC, hglRC);
}
bool CTraceInsert_Pitch::ReDraw(int mode)
{
	if(m_pEle1st)
		m_pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	if(m_pEle2nd)
		m_pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	switch(m_iLBtnCount)
	{
		case 2:
		case 3:
		case 4:
		{
			DrawRuler(FALSE,FALSE); 
		}break;
		case 5:
			DrawRuler(TRUE,FALSE);break ;
		case 6:	DrawRuler(TRUE,TRUE); break;
	}
		
	return true;
}

bool CTraceInsert_Pitch::Escape(int mode)
{
/*	bool rt = true;
	switch(m_iLBtnCount)
	{
		case 0:
		case 1:
		case 2:
			rt = false;break;
		case 3:
		case 4:
		{
			m_iLBtnCount--;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
	}
	return rt;
*/
	return false;
}

CCl_Ele * CTraceInsert_Pitch::MoveFor_BackWard(BOOL bForward,CCl_Ele * pMove)
{
	CCl_Ele * pAfter;
	pAfter = pMove;
	if(bForward == FALSE)
	{
		if(pMove->m_pReverse != NULL)
		{
			pAfter = pMove->m_pReverse;
		}
	}
	else
	{
		if(pMove->m_pNext != NULL)
		{
			pAfter = pMove->m_pNext;
		}
	}
	pAfter->glBlinking(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
	return pAfter;
}

void CTraceInsert_Pitch::OnKeyDown(UINT nChar)
{
	switch(nChar)
	{
		case VK_HOME:
		{
		}break;
		case VK_END:
		{
		}break;
		case VK_UP:
		{
			if(m_iLBtnCount == 1)
			{
				m_pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEle1st->GetColor());
				m_pEle1st = MoveFor_BackWard(TRUE,m_pEle1st);
				m_no1st++;
				m_pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			}
			else if(m_iLBtnCount == 3)
			{
				m_pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEle2nd->GetColor());
				m_pEle2nd = MoveFor_BackWard(TRUE,m_pEle2nd);
				m_pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
				m_no2nd++;
			}
		}break;
		case VK_DOWN:
		{
			if(m_iLBtnCount == 1)
			{
				m_no1st--;
				m_pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEle1st->GetColor());
				m_pEle1st = MoveFor_BackWard(FALSE,m_pEle1st);
				m_pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			}
			else if(m_iLBtnCount == 3)
			{
				m_no2nd--;
				m_pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEle2nd->GetColor());
				m_pEle2nd = MoveFor_BackWard(FALSE,m_pEle2nd);
				m_pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			}
		}break;
	}
}
