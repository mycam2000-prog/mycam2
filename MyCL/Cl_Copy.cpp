#include "StdAfx.h"
#include "Cl_Copy.h"

#include "Resource.h"
#include "global_wire.h"



///////////////////////////////////////////////////////////////////
//// 가공 조건 복사
//////////////////////////////////////////////////////////////////
CCl_Copy_Property::CCl_Copy_Property(void)
{
	CString str= _T("**CCl_Copy-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage(m_mode);
	m_pGroup = NULL;
}


CCl_Copy_Property::~CCl_Copy_Property(void)
{
	CString str= _T("**CCl_Copy-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if(m_ZoomCnt == 1)
		DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
}

void CCl_Copy_Property::InitSetCreateMessage(int mode)
{
	m_iLBtnCount = 0;
	m_ZoomCnt = 0;
	CString str;
	SetCreateMessage(0,IDS_MESSAGE_CL_78);
	SetCreateMessage(1,IDS_MESSAGE_CL_79);
	SetCreateMessage(2,IDS_MESSAGE_CL_277);
	m_nMsg = IDS_MESSAGE_CL_79;
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCl_Copy_Property::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_pList=FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				m_pGroup = m_pGroupSel[0];
				m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			Select(nFlags,point);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
		}break;
	}
}

void CCl_Copy_Property::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw=NULL;
	switch(m_iLBtnCount)
	{
		case 0:
			g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
		break;
		case 1:
		{
			if(m_ListGroup.GetCount() == 0)
				g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
			else
				ChangeCondition(&m_ListGroup);
		}break;
		case 2:
		{
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			g_SendMessage_VIEW(RULER_ON,NULL);
			m_ZoomCnt = 0;
			m_iLBtnCount = 1;
		}
		break;
		case 3:
		{
			ChangeCondition(&m_ListGroup);
		}break;
	}
}

void CCl_Copy_Property::ChangeCondition(CPtrList	* pListGroup)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
	POSITION pos;
	pos = pListGroup->GetHeadPosition();
	CCl_Group * pGrp;
 	int cnt = 1;
	while (pos != NULL)
	{
		pGrp = (CCl_Group*)pListGroup->GetNext(pos);
		if(m_pGroup != pGrp)
		{
			pGrp->DisplayHidden(m_pView,0);
			pGrp->SetCondition(m_pGroup->GetCondition());
			pGrp->CreateAll_Condition();
			pGrp->Remove_CallList();
			glDeleteLists(pGrp->m_ngenOffset,1);
			pGrp->m_ngenOffset = 0;
			pGrp->DisplayOffset(m_pView);
//			DisplayCL_Offset(pGrp);

	//		pDraw->DisplaySub(2,m_pView,pDraw->GetColorRGB());
		}
		pGrp->SetSelected(false);

//		pDraw->DefineDisplay();
//		pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
	}
	glFlush();
	wglMakeCurrent(oldhDC, oldhglRC);

	pos = pListGroup->GetHeadPosition();
	while (pos != NULL)
	{
		pGrp = (CCl_Group*)pListGroup->GetNext(pos);
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGrp->GetColorRGB());
	}
	pListGroup->RemoveAll();
}


//////////////////////////////////////////////////////////////
//창을 이용해서 선택
////////////////////////////////////////////////////////////
CCl_Delete::CCl_Delete(void)
{
	CString str= _T("**CCl_Delete-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage(m_mode);
	m_pGroup = NULL;
}


CCl_Delete::~CCl_Delete(void)
{
	CString str= _T("**CCl_Delete-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if(m_ZoomCnt == 1)
		DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
}

void CCl_Delete::InitSetCreateMessage(int mode)
{
	m_iLBtnCount = 0;
	m_ZoomCnt = 0;
	CString str;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_127);
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCl_Delete::OnLButtonDown(UINT nFlags, CPoint point)
{ 
		Select(nFlags,point);
}

void CCl_Delete::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw=NULL;
	if(m_ZoomCnt == 1)
	{
		DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
		m_ZoomCnt = 0;
		g_SendMessage_VIEW(RULER_ON,NULL);
	}
	else
	{
		if(m_ListGroup.GetCount() > 0)
			Remove(&m_ListGroup);
		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
	}
}
BOOL CCl_Delete::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = FALSE;
	if(str == NULL)
	{
		if(m_ListGroup.GetCount() > 0)
			Remove(&m_ListGroup);
		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
		rt = TRUE;
	}
	return rt;
}

//////////////////////////////////////////////////////////////
//창을 이용해서 선택
////////////////////////////////////////////////////////////
CCl_Exchange_Bridge::CCl_Exchange_Bridge(void)
{
	CString str= _T("**CCl_Exchange_Bridge-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage(m_mode);
	m_pGroup = NULL;
}

CCl_Exchange_Bridge::~CCl_Exchange_Bridge(void)
{
	CString str= _T("**CCl_Exchange_Bridge-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCl_Exchange_Bridge::InitSetCreateMessage(int mode)
{
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_181);
	SetCreateMessage(1,IDS_MESSAGE_CL_182);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CCl_Exchange_Bridge::OnRButtonDown(UINT nFlags, CPoint point)
{
	g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
}
void CCl_Exchange_Bridge::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_no1st = FindIPunchBirdgeCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_no1st > 0)
			{
				m_pGroup = m_pGroupSel[0];
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pGroup->glBlinking_Indi(GetViewHDC(),GetViewHGLRC(),m_pView,m_no1st,0);
			}
		}break;
		case 1:
		{
			m_no2nd = FindIPunchBirdgeCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_no2nd > 0)
			{
				if(m_pGroup == m_pGroupSel[0])
				{
					 if(m_no1st != m_no2nd)
					 {
							m_pGroup->glBlinking_Indi(GetViewHDC(),GetViewHGLRC(),m_pView,m_no2nd,0);
							Sleep(50);
							m_pGroup->glBlinking_Indi(GetViewHDC(),GetViewHGLRC(),m_pView,m_no2nd,CadColor[COLOR_YELLOW]);
							Change(m_no1st,m_no2nd);
							m_iLBtnCount = 0;
							m_no1st = m_no2nd = 0;
							g_SendMessage_VIEW(EMT_REDRAW,NULL);
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					 }
					 else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_SAME_BRG);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_DIFFERENT);
			}
			ResetCondition();
		}break;
	}
}

int CCl_Exchange_Bridge::Change(int src,int dest)
{
	int size = m_pGroup->GetCutSizeReal();
	size--;
	CCl_Ele * p1st,* p2nd;
	p1st = (CCl_Ele*)m_pGroup->m_pArrIndiEle->GetAt(src);
	p2nd = (CCl_Ele*)m_pGroup->m_pArrIndiEle->GetAt(dest);
	CCl_Ele * pAdd,*pPause;
	int tar = -1;
	if(src == size)
	{
		tar = dest;
		m_pGroup->RemovePauseElement(src);
	}
	else if(dest == size)
	{
		tar = src;
		m_pGroup->RemovePauseElement(dest);
	}

	double lng = m_pGroup->GetCondition()->GetPauseLength();
	if(tar > -1)
	{
		if(fabs(lng) > ZERO)
		{
			CDPoint pt;
			pPause = m_pGroup->Find_App_Retract_Ele(tar,TYPE_RETRACT);
			pPause = pPause->GetPre();
			pt = pPause->GetPointLength(lng,FALSE);
//			pAdd = new CCl_Ele(pPause);
			pAdd = new CCl_Ele(pPause,pt,pPause->GetXYPoint());
//			pAdd->SetXYPoint(pt,FALSE);
			pAdd->SetPause(pPause->GetPause());
			pAdd->SetColor(pPause->GetColorNo());
			pPause->Insert(pAdd);

			pPause->SetCLType(INSERT_STOP_PAUSE);
			pPause->SetPause(STR_STOP_PAUSE);
			pPause->SetShareData(0,POS_PAUSE_ELE,m_pGroup->GetCondition());
		}
		m_pGroup->Remove_CallList(FALSE);
		g_SendMessage_VIEW(EMT_REDRAW,NULL);
	}

	if(src < dest)
	{
		m_pGroup->m_pArrIndiEle->RemoveAt(dest);
		m_pGroup->m_pArrIndiEle->RemoveAt(src);
		m_pGroup->m_pArrIndiEle->InsertAt(src,p2nd);
		m_pGroup->m_pArrIndiEle->InsertAt(dest,p1st);
	}
	else
	{
		m_pGroup->m_pArrIndiEle->RemoveAt(src);
		m_pGroup->m_pArrIndiEle->RemoveAt(dest);
		m_pGroup->m_pArrIndiEle->InsertAt(dest,p1st);
		m_pGroup->m_pArrIndiEle->InsertAt(src,p2nd);
	}
 return 0;
}

#if 0
int CCl_Exchange_Bridge::Change(int src,int dest)
{
	int size,cn,consize,no1st,no2nd;
	CCl_Ele * pArr[10];
	cn = m_pGroup->GetCondition()->GetPunchBridgeNo();
	size = m_pGroup->GetCutSizeReal();
	consize = m_pGroup->GetCondition()->GetCutNoGrid()-1;
	if(src == dest) return src;
	if(src < (cn * consize))
	{ // 펀치 가공
		if(dest < (cn * consize))
		{
			no1st = src / consize;
			no2nd = dest / consize;
			for(int i=0; i < consize; i++)
			{
				pArr[i] = (CCl_Ele*)m_pGroup->m_pArrIndiEle->GetAt(no2nd * consize);
				m_pGroup->m_pArrIndiEle->RemoveAt(no2nd * consize);
			}
			if(no2nd > no1st)
				no1st++;
			cn = no1st * consize;
			for(int i=0; i < consize; i++)
			{
				m_pGroup->m_pArrIndiEle->InsertAt(cn+i,pArr[i]);
			}
			return (src + consize);
		}
	}
	else
	{
		if(dest >= (cn * consize))
		{
			pArr[0] = (CCl_Ele*)m_pGroup->m_pArrIndiEle->GetAt(dest);
			m_pGroup->m_pArrIndiEle->RemoveAt(dest);
			if(dest > src)
				src++;
			m_pGroup->m_pArrIndiEle->InsertAt(src,pArr[0]);
			return src;
		}
	}
	return src;
}
#endif