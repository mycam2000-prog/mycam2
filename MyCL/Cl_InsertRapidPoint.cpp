#include "StdAfx.h"
#include "Cl_InsertRapidPoint.h"

#include "../mydraw/global_draw.h"
#include "global_wire.h"
#include "resource.h"
/////////////////////////////////////////////////////////////////////////
// CCL_InsertRapidPoint  가공경로에 급속 이송점을 삽입 합니다
/////////////////////////////////////////////////////////////////////////
CCl_InsertRapidPoint::CCl_InsertRapidPoint(void)
{
	CString str= _T("**CCL_InsertRapidPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_mode = 0;
	InitSetCreateMessage(m_mode);
	FindThreadStart();
	SuspendThread();
}


CCl_InsertRapidPoint::~CCl_InsertRapidPoint(void)
{
	m_pGroup = NULL;
	m_pEle = NULL;
	CString str= _T("**CCL_InsertRapidPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CCl_InsertRapidPoint::InitSetCreateMessage(int mode)
{
	m_bFind  = true;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_75);
	SetCreateMessage(1,IDS_MESSAGE_CL_259);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCl_InsertRapidPoint::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pList = FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				m_pGroup = m_pGroupSel[0];
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ResumeThread();
			}
		}break;
		case 1:
		{
			if(IsPointSnap() == TRUE)
			{
				ptPick = GetThreadPoint();
				SetPointSnap(FALSE);
				DrawSnapPoint();
			}
			else
			{
				ptPick = point;
				ptPick = ptPick.Screen2Real(m_pView);
			}
			Add(ptPick.x,ptPick.y);
		}break;

	}
}

void CCl_InsertRapidPoint::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	DrawSnapPoint();
	m_ptLastCursor = point;
	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
}

void CCl_InsertRapidPoint::Add(double x,double y)
{
	CCl_Ele * pEle = NULL;
	CDPoint ptStart;
	CPtrArray * pArr;
	if(m_pGroup)
		pArr = m_pGroup->m_pArrRapidPoint;
	else
		pArr = m_pList->m_pArrRapidPoint;

	int size	=	pArr->GetSize();
	if(m_noSelGrp == 0)
	{
		int noCut;
		if(m_pGroup)
		{
			noCut = m_pGroup->GetCondition()->GetCutNoGrid();
			ptStart = m_pGroup->GetAtIndi(noCut-1,-1)->GetXYPoint();
		}
		else
		{
			ptStart = m_pList->GetLinkHomeStartPoint();
		}

		pEle = new CCl_Ele(ptStart,CDPoint(x,y));
		if(size == 0)
		{
			pEle->SetMoveCode(MOVE_LINE_RAPID);
			pEle->SetPause(STR_WIRE_BREAK);
			pEle->SetPauseFront(true);
		}
		else
		{
			CCl_Ele * pRpd;
			pRpd = (CCl_Ele*)pArr->GetAt(0);
			pEle->SetProperty(pRpd,MODE_PROPERTY_BOTH);
			pEle->GetElement()->SetLineType(pRpd->GetElement()->GetLineType());
		}
	}
	else
	{
		CCl_Ele * pRpd;
		if(size == m_noSelGrp)
		{
			pRpd = (CCl_Ele*)pArr->GetAt(m_noSelGrp-1);
			ptStart = pRpd->GetXYPoint();
			pEle = new CCl_Ele(ptStart,CDPoint(x,y));
			pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);
			pEle->SetMoveCode(MOVE_LINE_RAPID);
		}
		else
		{
			pRpd = (CCl_Ele*)pArr->GetAt(m_noSelGrp);
			ptStart = pRpd->GetXYPoint(FALSE);
			pEle = new CCl_Ele(ptStart,CDPoint(x,y));
			pEle->SetProperty(pRpd,MODE_PROPERTY_BOTH);
			pEle->SetMoveCode(MOVE_LINE_RAPID);
			pEle->GetElement()->SetLineType(pRpd->GetElement()->GetLineType());
		}
	}

	if(m_pGroup)
		m_pGroup->AddRapid(m_noSelGrp,pEle);
	else
		m_pList->AddRapid(m_noSelGrp,pEle);
	m_pList->SetRect();
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	SuspendThread();
	g_SendMessage_VIEW(EMT_REDRAW,NULL);
}

BOOL CCl_InsertRapidPoint::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = TRUE;
	double x,y;
	if(IsNumeric_XY(str,x,y))
	{
		Add(x,y);
	}
	return rt;
}


