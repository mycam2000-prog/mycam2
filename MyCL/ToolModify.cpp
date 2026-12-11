#include "StdAfx.h"

#include "..\mydraw\drawlinkarray.h"
#include "..\mydraw\cllinklist.h"
#include "..\mydraw\cl_group.h"

//#include "../mydraw/globalset_draw.h"

#include "global_wire.h"
#include "Resource.h"
//#include "rapiddlg.h"
//#include "PropertyRapidDlg.h"


#include "ToolModify.h"

CToolModify::CToolModify(void)
{
	m_pList = NULL;
	m_pGroup = NULL;
	ResetCondition();
}


CToolModify::~CToolModify(void)
{
//	InitEleArr();
	m_pDArray->ClearAllFlag();
	for(int i =0; i < m_noSelGrp; i++)
	{
		if(m_pGroupSel[i])
		{
			m_pGroupSel[i]->SetSelected(false);
			m_pGroupSel[i]->ClearAll_EleSel();
			m_pGroupSel[i]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			m_pGroupSel[i] = NULL;
		}
	}
	m_noSelGrp = 0;
	RemoveAll_Group(&m_ListGroup);
	m_pGroup = NULL;
	InitEleArr();
}

void CToolModify::RemoveAll_Group(CPtrList * pList)
{
	if(pList==NULL)
		pList = &m_Arr;

	CCl_Group * pGroup;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos = pList->GetHeadPosition();
	while(pos != NULL)
	{
		pGroup = (CCl_Group*)pList->GetNext(pos);
		pGroup->ClearSelect();
		pGroup->DefineDisplay();
	}
	pList->RemoveAll();

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CToolModify::Add_Group(CPtrList * pSrc,CPtrList * pList)
{
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);

	CCl_Group * pGroup;
	POSITION pos,posdel;
	pos = pSrc->GetHeadPosition();
	int i=0;
	while(pos != NULL)
	{
		posdel = pos;
		pGroup = (CCl_Group*)pSrc->GetNext(pos);
		pGroup->DefineDisplay();
		pList->AddTail(pGroup);
	}
	pSrc->RemoveAll();

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CToolModify::Remove_Group(CPtrList * pSrc,CPtrList * pList)
{
	CCl_Group * pGroup;
	POSITION pos,posdel;
	pos = pSrc->GetHeadPosition();
	int i=0;
	while(pos != NULL)
	{
		posdel = pos;
		pGroup = (CCl_Group*)pSrc->GetNext(pos);
		if(pGroup->IsSelected() == true)
		{
			pGroup->DefineDisplay();
			Remove_List(pList,pGroup);
			i++;
		}
	}
	CString str,str1;
	str1.LoadString(g_hInstanceWire,IDS_MESSAGE_CL_126);
	str.Format(str1,i,pList->GetSize());
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

void CToolModify::Remove_List(CPtrList * pList,CCl_Group * pDel)
{
	CCl_Group * pGroup;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos,posdel;
	pos = pList->GetHeadPosition();
	while(pos != NULL)
	{
		posdel = pos;
		pGroup = (CCl_Group*)pList->GetNext(pos);
		if(pDel == pGroup)
		{
			pList->RemoveAt(posdel);
			pGroup->ClearSelect();
			pGroup->DefineDisplay();
		}
	}
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}


CCl_Ele * CToolModify::GetAr_FirstSelect_Ele()
{
	CCl_Ele * pEle;
	pEle = NULL;
	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i])
		{
			pEle = m_pEleSel[i];
			break;
		}
	}
	return pEle;
}

void CToolModify::InitEleArr()
{
	ResetCondition();
}

void CToolModify::ResetCondition()
{
	m_noSelGrp = 0;
	memset(m_pGroupSel,0,sizeof(m_pGroupSel));
	memset(m_pEleSel,0,sizeof(m_pEleSel));
/*	for(int i =0; i < NO_SEL_MAX; i++)
		m_pGroupSel[i] = NULL;
	for(int i =0; i < NO_SEL_MAX; i++)
		m_pEleSel[i] = NULL;
*/
}
BOOL CToolModify::IsSelectEle()
{
	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] != NULL)
		{
			return TRUE;
		}
	}
	return FALSE;
}
/*
bool CToolModify::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
			m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
		{
			if(m_iLBtnCount >= 0)
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			rt = true;
		}
		else
			rt = false;
	}
	return rt;
}

void CToolModify::OnRButtonDown(UINT nFlags, CPoint point)
{
	g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
}
*/
int CToolModify::FindIPunchBirdgeCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	int noSel = 0;
	CDPoint ptTemp;
	iMask |= MY_POINT;
	noSel = m_pDArray->FindPunchBridgeCL(snap,iMask,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	if(noSel == 0)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	return noSel;
}

CClLinkList * CToolModify::FindItemRealCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	CClLinkList * pList;
	CDPoint ptTemp;
	iMask |= MY_POINT;
	pList = m_pDArray->FindItemCL(snap,iMask,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	if(pList)
	{
		if(m_pList)
		{
			if(m_pList != pList)
			{
				ResetCondition();
				noFindEnt = 0;
			}
		}
		else
			m_pList = pList;
	}
	if(pList == NULL)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	return pList;
}

void CToolModify::DrawSel(CPtrList	* pListGroup)
{
	POSITION pos;
	pos = pListGroup->GetHeadPosition();
	CCl_Group * pDraw;
 	int cnt = 1;
	while (pos != NULL)
	{
		pDraw = (CCl_Group*)pListGroup->GetNext(pos);
/*		if(pDraw->GetSelected() == FALSE)
		{
			pDraw->SetSelected(true);
			pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		}
*/
		pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
}

/*void CToolModify::OnMouseMove(UINT nFlags, CPoint point)
{
	DrawSnapPoint();
	m_ptCurrentCursor = m_ptLastCursor = point;
	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
}
*/
int CToolModify::FindItemRectCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle,UINT nFlags,CPtrList	* pListGroup)
{
	int cnt;
	cnt = m_pDArray->FindItemRectCL(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,pListGroup);
	CString str,str1;
	str1.LoadString(g_hInstanceWire,IDS_MESSAGE_CL_121);
	str.Format(str1,cnt,pListGroup->GetSize());
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
	return cnt;
}
CClLinkList * CToolModify::FindItemRealCLRapid(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	CClLinkList * pList;
	CDPoint ptTemp;
	pList = m_pDArray->FindItemCLRapid(snap,iMask,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	return pList;
}


/////////////////////////////////////////////////////////////////
//CCl_Multi_Select
////////////////////////////////////////////////////////////////
CCl_Multi_Select::CCl_Multi_Select(void)
{
	CString str= _T("**CCl_Multi_Select-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_ZoomCnt = 0;
}
CCl_Multi_Select::~CCl_Multi_Select(void)
{
	CString str= _T("**CCl_Multi_Select-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if(m_ZoomCnt == 1)
		DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
}

void CCl_Multi_Select::Remove(CPtrList	* pListGroup)
{
	POSITION pos;
	pos = pListGroup->GetHeadPosition();
	CCl_Group * pGrp;
 	int cnt = 1;
	while (pos != NULL)
	{
		pGrp = (CCl_Group*)pListGroup->GetNext(pos);
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
		m_pDArray->RemoveAtCL(pGrp);
	}
	pListGroup->RemoveAll();
	m_pList = m_pDArray->GetAtCL(m_pView->layer);
	if(m_pList != NULL)
	{
		pGrp = m_pList->GetAt(0);
		RemoveSequence(pGrp,false);
	}
}

bool CCl_Multi_Select::Escape(int mode)
{
	bool rt = false;
	if(m_ZoomCnt == 1)
	{
		DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
		SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
		g_SendMessage_VIEW(RULER_ON,NULL);
		m_ZoomCnt = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_ZoomCnt));
		rt = true;
	}
	else
		rt = false;

		return rt;
}

void CCl_Multi_Select::OnRButtonDown(UINT nFlags, CPoint point)
{
}

bool CCl_Multi_Select::Select(UINT nFlags, CPoint point)
{ 
	bool rt = true;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_ZoomCnt)
	{
		case 0:
		{
			if(m_pList=FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				rt = true;
				if(m_pGroupSel[0]->IsSelected() == true)
				{
					m_pGroupSel[0]->SetSelected(false);
					Remove_List(&m_ListGroup,m_pGroupSel[0]);
					ResetCondition();
					CString str,str1;
					str1.LoadString(g_hInstanceWire,IDS_MESSAGE_CL_126);
					str.Format(str1,1,m_ListGroup.GetSize());
					SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
				}
				else
				{
					m_ListGroup.AddTail(m_pGroupSel[0]);
					CString str,str1;
					str1.LoadString(g_hInstanceWire,IDS_MESSAGE_CL_126);
					str.Format(str1,1,m_ListGroup.GetSize());
					SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
					m_pGroupSel[0]->SetSelected(true);
					m_pGroupSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					ResetCondition();
				}
			}
			else
			{
					rt = false;
					m_pt1st = ptReal;
					DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
					m_ZoomCnt = 1;
//					::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
					g_SendMessage_VIEW(RULER_OFF,NULL);
					SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_22);
			}

		}break;
		case 1:
		{
			rt = true;
			m_pt2nd = ptReal;
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			m_ZoomCnt = 0;
			if((nFlags & MK_CONTROL) > 0)
			{
				CPtrList list;
				if(FindItemRectCL(FIND_NEAR,SEL_ENT_FILLET,m_pt1st,m_pt2nd,m_noSelGrp,m_pGroupSel,m_pEleSel,nFlags,&list) > 0)
				{
				if((nFlags & MK_SHIFT) > 0)
					Remove_Group(&list,&m_ListGroup);
				else
					Add_Group(&list,&m_ListGroup);
				}
			}
			else
			{
				if(FindItemRectCL(FIND_NEAR,SEL_ENT_FILLET,m_pt1st,m_pt2nd,m_noSelGrp,m_pGroupSel,m_pEleSel,nFlags,&m_ListGroup) > 0)
					DrawSel(&m_ListGroup);
			}
			CString str,str1;
			str1.LoadString(g_hInstanceWire,IDS_MESSAGE_CL_126);
			str.Format(str1,1,m_ListGroup.GetSize());
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
			g_SendMessage_VIEW(RULER_ON,NULL);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//			SendMessageCommand(MSG_COMMAND,m_nMsg);
		}break;
	}
	return rt;
}

void CCl_Multi_Select::OnMouseMove(UINT nFlags, CPoint point)
{
	if(m_ZoomCnt == 1)
	{
			g_SendMessage_VIEW(RULER_OFF,NULL);
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd);
	}
}



