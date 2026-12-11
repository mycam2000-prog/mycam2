#include "StdAfx.h"
#include "Rapid2Line.h"
#include "Global_wire.h"
#include "Rapid2LineDlg.h"
#include "resource.h"
//////////////////////////////////////////////////////////////////////////////////
// 급속 이송을 직선으로 바꾼다
/////////////////////////////////////////////////////////////////////////////////
CRapid2Line::CRapid2Line(void)
{
	CString str= _T("**CRapid2Line-Start");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	SetCreateMessage(0,IDS_MESSAGE_CL_0);
	SetCreateMessage(1,IDS_MESSAGE_CL_263);
	SetCreateMessage(2,IDS_MESSAGE_CL_264);
}

CRapid2Line::~CRapid2Line(void)
{
	CString str= _T("**CRapid2Line-End");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
}

bool CRapid2Line::LoadDlg()
{
	bool rt = true;
	m_pList = m_pDArray->GetAtCL(m_pView->layer);
	m_pGrp = m_pList->GetAt(0);
	if(m_pGrp == NULL)
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			return false;
	}
		
	ASSERT(m_pGrp);
	int size = m_pGrp->m_pArrRapidPoint->GetSize();
	if(size > 0)
	{
		CCl_Ele * pEle;
		pEle = (CCl_Ele*)m_pGrp->m_pArrRapidPoint->GetAt(size-1);
		memcpy(m_ele.GetProperty(),pEle->GetProperty(),sizeof(CLSTYLE));
	}
	m_iLBtnCount = 0;
/*	CRapid2LineDlg dlg(&m_ele);
	if(dlg.DoModal() == IDOK)
	{
		m_ele.Str2Condition(NULL);
		m_bSel = dlg.m_bSelStart;
		if(m_bSel == FALSE)
		{
			m_pList->SetRepleaceRapidData(&m_ele);
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}
		else
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}
*/
	return rt;
}
void CRapid2Line::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			int snap;
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = m_pView->snap;
			CDPoint ptPick;
			CCl_Ele * pEle;
			m_pList = FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				if(m_pGroupSel[0] == NULL)
				{
					if(m_noSelGrp == 0)
					{
						m_noSelGrp = 0;
						m_pt1st = m_pList->GetLinkHomeStartPoint();
					}
	/*				else if(m_noSelGrp == 1)
					{
						m_noSelGrp = 1;
						m_pt1st = pEle->GetXYPoint();
					}
	*/
					else
					{
						pEle = m_pList->GetAtRapid(0);
						if(ptPick.Length(pEle->GetXYPoint(FALSE)) < ptPick.Length(pEle->GetXYPoint()))
						{
							m_noSelGrp = 1;
							m_pt1st = pEle->GetXYPoint(FALSE);
						}
						else
						{
							m_noSelGrp = 1;
							m_pt1st = pEle->GetXYPoint();
						}
					}
					m_iLBtnCount++;
				}
				else 	if(m_pGroupSel[0]->RemoveAtRapid(m_noSelGrp,ptPick))
				{
				}
			}
			else
			{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			}

/*
			pDraw =	FindItem(snap,point,ptPick,cnt,g_GetDrawItemMask());
			if(cnt >= 0)
			{
				m_pt1st = ptPick;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
*/
		}break;
		case 1:
		{
			m_pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				m_pGroup = m_pGroupSel[0];
				m_iLBtnCount++;
				m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			CClLinkList * pList;
			pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				m_pGroupSel[0]->glBlinking(GetViewHDC(),GetViewHGLRC());
				if(m_pList == pList)
				{
					m_pGrp = m_pGroupSel[0];
					CCl_Group * pGrp = m_pGroup;
					while((pGrp != NULL) && (pGrp != m_pGrp))
					{
						pGrp = pGrp->m_pNext;
						if(pGrp == NULL)
						{
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_GROUP);
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
							return;
						}
					}
					m_pList->SetRepleaceRapidData(&m_ele,m_pGroup,m_pGrp,&m_pt1st);
					g_SendMessage_VIEW(EMT_REDRAW,NULL);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_GROUP);
				}
			}
		}break;
	}
}

void CRapid2Line::OnRButtonDown(UINT nFlags, CPoint point)
{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
//			if(m_iLBtnCount == 1)
//				SetInput(NULL,NULL);
//			else
		 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
		}
}
