#include "StdAfx.h"
#include "global_wire.h"
#include "../mydraw/global_draw.h"
#include "../mydraw/globalset_draw.h"

#include "CreateWireTrace.h"

#include "Resource.h"

CCreateWireTrace::CCreateWireTrace(void)
{
	CString str= _T("**CCreateWireTrace-Start");
 	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_pGroup = NULL;
	m_pClAdd = NULL;
	m_bAddTail = m_bAppend = FALSE;
	m_pt1st.SetDrawStyle(POINT_USUAL);
	m_pt2nd.SetDrawStyle(POINT_USUAL);
	SetCreateMessage(0,IDS_MESSAGE_CL_136);
	SetCreateMessage(1,IDS_MESSAGE_CL_135);
	SetCreateMessage(2,IDS_MESSAGE_CL_64);
	m_pInforOrg = new CWireSetInfor();
	g_GetWireCondition()->Copy_Condition(m_pInforOrg);
//	m_inwFileName = g_GetArrCharName(NO_INW_FILENAME);
	m_pInforOrg->SetCuttingNo(1);
	m_pInforOrg->SetMachineNo(0);
	m_pInforOrg->SetMatrialNo(4);
	m_pInforOrg->SetThickNo(9);
	m_pEleLast = NULL;
	CGlobalSet_Draw clcreate;
	m_pGroup = clcreate.CreateCl_Group();
	m_pGroup->GetCondition()->SetData(m_pInforOrg);
	ASSERT(m_pGroup);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CCreateWireTrace::~CCreateWireTrace(void)
{
	delete m_pInforOrg;
	m_pInforOrg = NULL;
	if(m_pGroup)
	{
		if(m_bAppend == FALSE)
		{
			delete m_pGroup;
			m_pGroup = NULL;
		}
	}
	CString str = _T("**CCreateWireTrace-End");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}
/*
void CCreateWireTrace::OnLButtonDblClk(UINT nFlags, CPoint point)
{
 	switch(m_iLBtnCount)
	{
		case 1:
		case 2:
		{
			CCl_Ele * pRvs;
			pRvs = new CCl_Ele(m_pDrawAdd);
			pRvs->GetElement()->SwapData();
			pRvs->SetMoveType();
			m_ptLast = pRvs->GetXYPoint();
			m_pGroup->Add(pRvs);
			pRvs->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_pDrawAdd = pRvs;
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}

}
*/
void CCreateWireTrace::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	int cnt,dir;
	CDPoint ptPick,ptReal;
	int color = m_pGroup->GetColor();

 	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pFind1st =  FindItem(FIND_NEAREST,point,ptPick,cnt,MY_POINT);
			if(m_pFind1st)
			{
				m_ptLast = m_pFind1st->GetStartPoint();
				m_pGroup->SetHomeStartPoint(m_ptLast);
				m_ptLast.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				CClLinkList * pList = NULL;
				ptReal = point;
				ptReal = ptReal.Screen2Real(m_pView);
				CCl_Group * pGroupSel[NO_SEL_MAX];
				CCl_Ele * pEleSel[NO_SEL_MAX];
				pList =  FindItemCL(ptPick,pGroupSel,pEleSel);
				if(pList)
				{
					CCl_Ele * pArr[NO_SEL_MAX];
					delete m_pGroup;
					m_pGroup = pGroupSel[0];
					m_iLBtnCount = 2;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
					double tol;
					int no = m_pGroup->FindItemOrigin(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
					m_pClAdd = m_pGroup->GetTail();
//					m_pClAdd = pArr[0];
					m_ptLast = m_pClAdd->GetXYPoint();
					m_ptLast.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					m_pEleLast = m_pClAdd;
					if(m_pEleLast->m_pNext == NULL)
						m_bAddTail = TRUE;
					m_bAppend = TRUE;
					m_pEleLast->glBlinking(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				}
			}
		}break;
		case 1:
		{
			m_pDraw2nd =  FindItem(FIND_NEAREST,point,ptPick,cnt,MY_LINE|MY_ARC);
			if(m_pDraw2nd)
			{
				CDPoint ptNear;
				ptNear = m_pDraw2nd->NearPoint(&ptPick,dir);
				ptNear.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);

				m_pClAdd = new CCl_Ele(m_pDraw2nd);
				CDPoint ptst = m_pClAdd->GetXYPoint(FALSE);
				CDPoint ptend = m_pClAdd->GetXYPoint();
				if(ptNear.Length(ptend) < ptNear.Length(ptst))
					m_pClAdd->GetElement()->SwapData();
				m_pClAdd->SetMoveType();
				m_ptLast = m_pClAdd->FarPoint(&ptNear,dir);
				m_pClAdd->SetColor(color);
				m_pClAdd->SetColorOrigin(m_pClAdd->GetColorNo());
				m_pGroup->Add(m_pClAdd);
				m_pEleLast = m_pClAdd;

				m_pDraw2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
				m_pClAdd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_iLBtnCount++;
			}
		}break;
		case 2:
		{
			m_pDraw2nd =  FindItem(FIND_NEAREST,point,ptPick,cnt,MY_LINE|MY_ARC);
			if(m_pDraw2nd)
			{
				CDPoint ptNear,ptst,ptend;
				ptst = m_pDraw2nd->GetPoint();
				ptend = m_pDraw2nd->GetPoint(FALSE);
				if((m_ptLast.Length(ptst) < ZERO) && ((nFlags & MK_SHIFT) == 0))
				{
					m_pClAdd = new CCl_Ele(m_pDraw2nd);
					m_pClAdd->SetMoveType();
					m_pClAdd->SetColor(color);
					m_pClAdd->SetColorOrigin(m_pClAdd->GetColorNo());
					m_ptLast = ptend;
				}
				else if((m_ptLast.Length(ptend) < ZERO) && ((nFlags & MK_SHIFT) == 0))
				{
					m_pClAdd = new CCl_Ele(m_pDraw2nd);
					m_pClAdd->GetElement()->SwapData();
					m_pClAdd->SetMoveType();
					m_pClAdd->SetColor(color);
					m_pClAdd->SetColorOrigin(m_pClAdd->GetColorNo());
					m_ptLast = ptst;
				}
				else
				{ // ¶³¾îÁ³À»¶§
					ptNear = m_pDraw2nd->NearPoint(&ptPick,dir);
					m_pClAdd = new CCl_Ele(m_ptLast,ptNear);
					if((nFlags & MK_SHIFT) > 0)
					{
						m_pClAdd->SetMoveRapidType();
						m_pClAdd->SetColor(COLOR_WHITE);
						m_pClAdd->SetColorOrigin(m_pClAdd->GetColorNo());
					}
					m_ptLast = ptNear;
				}
//				m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				if(m_bAppend == TRUE)
					m_pGroup->InsertAfter(m_pEleLast,m_pClAdd);
				else
					m_pGroup->Add(m_pClAdd);
				m_pEleLast = m_pClAdd;
				m_pDraw2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
				m_pClAdd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 3:
		{
			m_pFind1st =  FindItem(FIND_NEAREST,point,ptPick,cnt,MY_POINT);
			if(m_pFind1st)
			{
				m_ptLast = m_pFind1st->GetStartPoint();
				m_pGroup->SetHomeEndPoint(m_ptLast);
				m_ptLast.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				ResetCondition();
//				m_pGroup->CreateAll_Condition();
				m_pDArray->GetAtCL(GetLayer())->Add(m_pGroup,AUTOCUT_SQC);
				if(m_pDArray->GetAtCL(GetLayer())->GetSize() == 1)
					m_pDArray->GetAtCL(GetLayer())->SetLinkHomeStartPoint(m_pGroup->GetHomeStartPoint());
//				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
				m_pGroup = NULL;
		 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
			}
		}break;
	}
}

BOOL CCreateWireTrace::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str == NULL) return FALSE;
	CString szcmd;
	szcmd = str;
	szcmd.MakeUpper();
	if(szcmd == "D")
	{
 		switch(m_iLBtnCount)
		{
			case 0:
		 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);break;
			case 1:
			{
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			case 2:
			{
				if(m_pClAdd)
				{
					m_pGroup->ExtractAt(m_pClAdd);
					m_ptLast = m_pClAdd->GetXYPoint(FALSE);
					m_pClAdd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
					m_pClAdd->GetElement()->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pClAdd->GetElement()->GetColor());
					delete m_pClAdd;
					m_pClAdd = m_pGroup->GetTail();
					m_pEleLast = m_pClAdd;
					m_ptLast = m_pClAdd->GetXYPoint();
					m_ptLast.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					if(m_pClAdd == NULL)
						m_iLBtnCount = 1;
					ResetCondition();
			 		g_SendMessage_VIEW(EMT_REDRAW,NULL);break;
//					ReDraw();
				}
			}break;
		}
	}
	else if(szcmd != "RE")
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_UNKNOWN);
	}
	return TRUE;
}
void CCreateWireTrace::ResetCondition()
{
		m_pGroup->CreateAll_Condition();
		m_pGroup->Remove_CallList(TRUE);
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColor());
		DisplayCL_Offset(m_pGroup);
}

void CCreateWireTrace::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick;
	CDraw * pDraw=NULL;
	if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
	{
 		switch(m_iLBtnCount)
		{
			case 2:
			{
				if(m_bAppend == TRUE)
				{
					ResetCondition();
					m_pGroup = NULL;
		 			g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
				}
				else
				{
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					m_iLBtnCount++;
				}
			}break;
		}
	}
}
void CCreateWireTrace::DrawTrace()
{
	if(m_pGroup)
	{
		HDC oldhDC = wglGetCurrentDC();
		HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(GetViewHDC(),GetViewHGLRC());

		glPushMatrix();
		glDrawBuffer(GL_FRONT);
	//	glDrawBuffer(GL_BACK);
		CCl_Ele * pEle;
		pEle = m_pGroup->GetAt(0);
		while(pEle)
		{
			pEle->GetElement()->DisplaySub(m_pView,RGB(0,255,0),pEle->GetElement()->GetLineType());
			pEle = pEle->m_pNext;
		}

		// restore all the drawing modes
		glFlush();
		glDrawBuffer(GL_BACK);
	//	glDrawBuffer(GL_FRONT);
		glPopMatrix();

		wglMakeCurrent(oldhDC, oldhglRC);
	}
}

bool CCreateWireTrace::ReDraw(int mode)
{
	bool rt=true;
	if(m_pClAdd)
	{
		DrawTrace();
		m_pClAdd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
//		m_pDrawAdd->PlotArrow(m_pView,GetViewHDC(),RGB(255,0,0),NULL,NULL);
	}
	return rt;
}


