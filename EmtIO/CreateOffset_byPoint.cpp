#include "StdAfx.h"
#include "CreateOffset_byPoint.h"

#include "resource.h"

CCreateOffset_byPoint::CCreateOffset_byPoint(void)
{
}

CCreateOffset_byPoint::CCreateOffset_byPoint(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**CCreateOffset_byPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pUndo = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_7);
	SetCreateMessage(1,IDS_MESSAGE_169);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	FindThreadStart(MY_LINE|MY_ARC|MY_CIRCLE);
	g_SetSnapMode(FALSE);
}

CCreateOffset_byPoint::~CCreateOffset_byPoint(void)
{
	CString str= _T("**CCreateOffset_byPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateOffset_byPoint::OnLButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
			{
				g_SetSnapMode(TRUE);
				SetItemMask(MY_LINE|MY_ARC|MY_CIRCLE|MY_POINT);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		case 1:
		{
			rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
			if(rtpick != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
			Add(m_pFind1st,ptPick);
			g_SetSnapMode(FALSE);
			SetItemMask(MY_LINE|MY_ARC|MY_CIRCLE);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}

void CCreateOffset_byPoint::Add(CDraw * pDraw ,CDPoint pt)
{
	double lng;
	CDPoint ptnear;
	pDraw->GetPerpendicular(pt,ptnear,lng);
	CDraw * pEle;
	pEle = pDraw->Offset(pt,lng);
	pEle->SetRect();
	pEle->SetColor(m_pView->color);
	m_pDArray->GetAt(pEle->GetLayer())->GetHead()->Add(pEle);
	pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
	m_pDArray->m_pUndo->SaveUndo(pEle);		
}

void CCreateOffset_byPoint::OnRButtonDown(UINT nFlags, CPoint point)
{
}
bool CCreateOffset_byPoint::Escape(int mode)
{
	return false;
}