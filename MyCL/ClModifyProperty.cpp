#include "StdAfx.h"
#include "ClModifyProperty.h"

#include "global_wire.h"
#include "resource.h"

CClModifyProperty::CClModifyProperty(int mode)
{
	CString str= _T("**CClModifyProperty-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_mode = mode;
	InitSetCreateMessage(m_mode);
	m_pGroup = NULL;
}


CClModifyProperty::~CClModifyProperty(void)
{
	if(m_pGroup)
	{
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CClModifyProperty-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClModifyProperty::InitSetCreateMessage(int mode)
{
	m_mode = mode;
	m_iLBtnCount = 0;
	CString str;
	switch(m_mode)
	{
		case WM_MODI_SQC:
			str= _T("**SQc");
			SetCreateMessage(0,IDS_MESSAGE_CL_278);
			SetCreateMessage(1,IDS_MESSAGE_CL_279);break;
		case WM_MODI_CHG:
		case WM_MODI_END:
			str= _T("**Chg");
			SetCreateMessage(0,IDS_MESSAGE_CL_66);
			SetCreateMessage(1,IDS_MESSAGE_CL_65);break;
		case WM_MODI_INS:
			str= _T("**Ins");
			SetCreateMessage(0,IDS_MESSAGE_CL_66);
			SetCreateMessage(1,IDS_MESSAGE_CL_65);break;
		case WM_MODI_COPY:
			str= _T("**Copy");
			SetCreateMessage(0,IDS_MESSAGE_CL_78);
			SetCreateMessage(1,IDS_MESSAGE_CL_79);break;
		case WM_MODI_LINE2RAPID:
			str= _T("**Line2Rapid");
			SetCreateMessage(0,IDS_MESSAGE_CL_66);
			break;
	}
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CClModifyProperty::OnRButtonDown(UINT nFlags, CPoint pt)
{
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	m_pGroup = 0;
}


void CClModifyProperty::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pLink;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_pLink=FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				m_pGroup = m_pGroupSel[0];
				if(m_mode == WM_MODI_SQC)
				{
					m_pGroup->SetSelected(true);
					m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColorRGB());
				}
				else if(m_mode == WM_MODI_END)
				{
					if(m_pLink->GetSize() > 1)
					{
						if(m_pLink->GetTail() != m_pGroup)
						{
							CCl_Group * pNext = m_pGroup->GetNext();
							m_pLink->ExtractAt(m_pGroup);
							m_pLink->Add(m_pGroup);
							m_pLink->ReCallNumber(pNext);
							g_SendMessage_VIEW(EMT_REDRAW,NULL);
							break;
						}
					}
				}
				else
					m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			if(pLink=FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				switch(m_mode)
				{
					case WM_MODI_CHG:
					{
						if((m_pLink == pLink) && (m_pGroup != m_pGroupSel[0]))
						{
							UINT no1st,no2nd;
							CCl_Group * p1st,*p2nd;
							p1st = m_pGroup->m_pReverse;
							p2nd = m_pGroupSel[0]->m_pReverse;
							no1st = m_pLink->GetAtNo(m_pGroupSel[0]);
							no2nd = m_pLink->GetAtNo(m_pGroup);
							if(m_pLink->ExtractAt(m_pGroup) == FALSE) return;
							if(m_pLink->ExtractAt(m_pGroupSel[0]) == FALSE) return;
							if(p1st)
							{
								if(p1st == m_pGroupSel[0])
								{
									if(p2nd)
									{
										p2nd->Insert(m_pGroup);
										p2nd = m_pGroup;
									}
									else
										m_pLink->AddHead(m_pGroupSel[0]);
								}else
								
									p1st->Insert(m_pGroupSel[0]);
							}
							else
							{
								m_pLink->AddHead(m_pGroupSel[0]);
							}

							if(p2nd)
							{
								if(p2nd == m_pGroup)
								{
									if(m_pGroup->m_pReverse == NULL)
										m_pGroupSel[0]->Insert(m_pGroup);
									else
										m_pGroup->Insert(m_pGroupSel[0]);
								}
								else
									p2nd->Insert(m_pGroup);
							}
							else
							{
								m_pLink->AddHead(m_pGroup);
							}
							m_iLBtnCount = 0;
							m_pGroup->SetSelected(false);
							RegenSequence(no1st,m_pGroup,true);
							RegenSequence(no2nd,m_pGroupSel[0],true);
							m_pGroupSel[0]->glBlinking(GetViewHDC(),GetViewHGLRC());
							g_SendMessage_VIEW(EMT_REDRAW,NULL);
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						}
						else
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_SAME);
						m_pLink->SetCheckTail();
					}break;
					case WM_MODI_INS:
					case WM_MODI_SQC:
					{
						if(m_pLink == pLink)
						{
							if(m_pGroup != m_pGroupSel[0])
							{
								pLink->ExtractAt(m_pGroupSel[0]);
								m_pGroup->Insert(m_pGroupSel[0]);
								RemoveSequence(m_pGroup,false);
								if(m_mode == WM_MODI_SQC)
								{
									m_pGroup->SetSelected(false);
									m_pGroup = m_pGroupSel[0];
									m_pGroup->SetSelected(true);
								}
								else
								{
									m_pGroup = m_pGroupSel[0];
									m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
								}
			//					ResetCondition();
								g_SendMessage_VIEW(EMT_REDRAW,NULL);
								SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
								pLink->SetCheckTail();
							}
							else
								SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SAME_ELE);
						}
						else
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_SAME);
					}break;
					case WM_MODI_COPY:
					{
						m_pGroupSel[0]->glBlinking(GetViewHDC(),GetViewHGLRC());
						m_pGroupSel[0]->SetCondition(m_pGroup->GetCondition());
						m_pGroupSel[0]->CreateAll_Condition();
						Sleep(50);
						m_pGroupSel[0]->Remove_CallList();
						m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColorRGB());
						ResetCondition();
					}break;
				}
			}
			else if(m_mode == WM_MODI_COPY)
			{
				FindItemRectCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel,nFlags,&m_ListGroup);
			}

		}break;
	}
}
///////////////////////////////////////////////
//CCl_AutoZOOMIN
//
/////////////////////////////////////////////
CCl_AutoZOOMIN::CCl_AutoZOOMIN()
{
	CString str= _T("**CCl_AutoZOOMIN-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage(m_mode);
	m_pGroup = NULL;
}


CCl_AutoZOOMIN::~CCl_AutoZOOMIN(void)
{
	if(m_pGroup)
	{
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CCl_AutoZOOMIN-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCl_AutoZOOMIN::InitSetCreateMessage(int mode)
{
	m_mode = mode;
	m_iLBtnCount = 0;
	CString str;
	SetCreateMessage(0,IDS_MESSAGE_CL_280);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCl_AutoZOOMIN::OnRButtonDown(UINT nFlags, CPoint pt)
{
	if(nFlags & MK_CONTROL)
	{
		if(m_pGroup == NULL) return;
		m_pGroup = m_pGroup->GetNext();
		if(m_pGroup)
		{
			ExecZoom(m_pGroup->GetRect());
		}
	}
	else
		g_SendMessage_VIEW(EMT_ZOOM_WINDOW_PRE,NULL);
}


void CCl_AutoZOOMIN::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pLink;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	if(m_pLink=FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		REALRECT * rect;
		if(nFlags & MK_CONTROL)
		{
			rect = m_pLink->GetRect();
			ExecZoom(rect);
		}
		else
		{
			m_pGroup = m_pGroupSel[0];
			if(m_pGroup)
			{
				rect	 = m_pGroup->GetRect();
				ExecZoom(rect);
			}
		}
	}
}

void CCl_AutoZOOMIN::ExecZoom(REALRECT * rect)
{
	g_SendMessage_VIEW(EMT_ZOOM_WINDOW_RECT,(PVOID)rect);
}