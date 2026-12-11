#include "StdAfx.h"
#include "Cl_Copy.h"

#include "Resource.h"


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
				if((nFlags & MK_SHIFT) > 0)
				{
					if(m_pGroupSel[0]->GetSelected() == true)
					{
						Remove_List(&m_ListGroup,m_pGroupSel[0]);
						ResetCondition();
						CString str,str1;
						str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_126);
						str.Format(str1,1,m_ListGroup.GetSize());
						SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
					}
				}
				else
				{
					if(m_pGroupSel[0]->GetSelected() == false)
					{
						m_ListGroup.AddTail(m_pGroupSel[0]);
						CString str,str1;
						str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_121);
						str.Format(str1,1,m_ListGroup.GetSize());
						SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
						m_pGroupSel[0]->SetSelected(true);
						m_pGroupSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
						ResetCondition();
					}
				}
			}
			else
			{
					rt = false;
					m_pt1st = ptReal;
					DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
					::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
//					g_SendMessageGL_VIEW(RULER_OFF,NULL);
					m_ZoomCnt = 1;
					SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_22);
			}

		}break;
		case 1:
		{
			rt = true;
			m_pt2nd = ptReal;
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			m_ZoomCnt = 0;
			if((nFlags & MK_SHIFT) > 0)
			{
				CPtrList list;
				if(FindItemRectCL(FIND_NEAR,SEL_ENT_FILLET,m_pt1st,m_pt2nd,m_noSelGrp,m_pGroupSel,m_pEleSel,nFlags,&list) > 0)
					Remove_Group(&list,&m_ListGroup);
			}
			else
			{
				if(FindItemRectCL(FIND_NEAR,SEL_ENT_FILLET,m_pt1st,m_pt2nd,m_noSelGrp,m_pGroupSel,m_pEleSel,nFlags,&m_ListGroup) > 0)
					DrawSel(&m_ListGroup);
			}
			SendMessageCommand(MSG_COMMAND,m_nMsg);
		}break;
	}
	return rt;
}

void CCl_Multi_Select::OnMouseMove(UINT nFlags, CPoint point)
{
	if(m_ZoomCnt == 1)
	{
			g_SendMessageGL_VIEW(RULER_OFF,NULL);
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd);
	}
}





///////////////////////////////////////////////////////////////////
//// 가공 조건 복사
//////////////////////////////////////////////////////////////////
CCl_Copy::CCl_Copy(void)
{
}
CCl_Copy::CCl_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CCl_Copy-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	InitSetCreateMessage(m_mode);
	m_pGroup = NULL;
}


CCl_Copy::~CCl_Copy(void)
{
	CString str= _T("**CCl_Copy-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if(m_ZoomCnt == 1)
		DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
}

void CCl_Copy::InitSetCreateMessage(int mode)
{
	m_iLBtnCount = 0;
	m_ZoomCnt = 0;
	CString str;
	SetCreateMessage(0,IDS_MESSAGE_78);
	SetCreateMessage(1,IDS_MESSAGE_79);
	m_nMsg = IDS_MESSAGE_79;
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCl_Copy::OnLButtonDown(UINT nFlags, CPoint point)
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
		}break;
	}
}

void CCl_Copy::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw=NULL;
	switch(m_iLBtnCount)
	{
		case 0:
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		break;
		case 1:
		{
			if(m_ListGroup.GetCount() == 0)
				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			else
				ChangeCondition(&m_ListGroup);
		}break;
		case 2:
		{
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			g_SendMessageGL_VIEW(RULER_ON,NULL);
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

void CCl_Copy::ChangeCondition(CPtrList	* pListGroup)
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
}

CCl_Delete::CCl_Delete(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CCl_Delete-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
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
	SetCreateMessage(0,IDS_MESSAGE_66);
	SetCreateMessage(1,IDS_MESSAGE_127);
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
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
	else
	{
		if(m_ListGroup.GetCount() > 0)
			Remove(&m_ListGroup);
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
}


//////////////////////////////////////////////////////////////
//창을 이용해서 선택
////////////////////////////////////////////////////////////
CCl_Exchange_Bridge::CCl_Exchange_Bridge(void)
{
}

CCl_Exchange_Bridge::CCl_Exchange_Bridge(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CCl_Exchange_Bridge-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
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
	SetCreateMessage(0,IDS_MESSAGE_181);
	SetCreateMessage(1,IDS_MESSAGE_182);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CCl_Exchange_Bridge::OnRButtonDown(UINT nFlags, CPoint point)
{
	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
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
							g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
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
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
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