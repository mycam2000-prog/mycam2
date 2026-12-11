#include "StdAfx.h"
#include "EditDivide.h"

#include "../mydraw/line.h"

#include "resource.h"

/////////////////////////////////////////////////////////////
//  ³ª´©±â
/////////////////////////////////////////////////////////////
CEditDivide::CEditDivide(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**CEditDivide-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
}
CEditDivide::~CEditDivide(void)
{
	CString str = _T("**CEditDivide-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CEditDivide::Initial()
{
	g_pCreateDraw = this;
 	m_pDArray->ClearAllFlag();
	m_iDiv = 0;
	m_iLBtnCount = 0;
	FindThreadStart(MY_LINE|MY_ARC|MY_CIRCLE);
	ThreadSuspend();
	SetCreateMessage(0,IDS_MESSAGE_179);
	SetCreateMessage(1,IDS_MESSAGE_7);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

BOOL CEditDivide::SetInput(UINT nChar,LPCTSTR str)
{
	CDPoint pt;
	double dd;
	if(m_iLBtnCount == 0)
	{
		if(IsNumeric(str,dd,true))
		{
			m_iDiv = (int)dd;
			if(m_iDiv > 1)
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				ThreadResume();
			}
		}
	}
	return TRUE;
}

void CEditDivide::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

void CEditDivide::OnLButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}	break;
		case 1:
		{
			CDPoint ptPick;
			m_pFind1st = GetThreadEle();
			if(m_pFind1st)
				Do();
		}break;
	}
}

void CEditDivide::Do()
{
	CDraw * pNew;
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();
	CDPoint pt1,pt2;
	COLORREF colref = m_pFind1st->GetColor();
	int col = m_pFind1st->GetColorNo();
	switch(m_pFind1st->GetShapeType())
	{
		case ENT_LINE:
		{
			double lng = m_pFind1st->GetLength() / m_iDiv;
			double ang = ((CLine*)m_pFind1st)->GetAngle();
			pt1 = m_pFind1st->GetOriginPoint();
			pt1.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
			for(int i=0; i < m_iDiv; i++)
			{
				pt2 = pt1.Rotate(ang,lng);
				pt2.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
				pNew = new CLine(col,m_pView->layer,pt1,pt2);
				pNew->glPlotEntity(m_hdcView,m_hglrc,m_pView,colref);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pNew);
				pGrp->GetHead()->AddUndo(pNew);
				pt1 = pt2;
			}
			m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
			pGrp->GetHead()->AddUndoDelete(m_pFind1st);
		}break;
		case ENT_CIRCLE:
		case ENT_ARC:
		{

			double dDivAngle;
			double dAng,rad;
			int dir;
			if(m_pFind1st->GetShapeType() == ENT_CIRCLE)
			{
				dDivAngle = (PI + PI) / m_iDiv;
				dAng = 0.;
				dir = DIR_CCW;
			}
			else
			{
				dDivAngle = ((CArc*)m_pFind1st)->GetBetweenAng() / m_iDiv;
				dAng = ((CArc*)m_pFind1st)->GetAngleStart();
				dir = ((CArc*)m_pFind1st)->GetDir();
			}
			rad = m_pFind1st->GetRadius();
			CDPoint ptAng,ptCen;
			ptCen = m_pFind1st->GetOriginPoint();
			pt1 = ptCen.Rotate(dAng,rad);
			pt1.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
			double sa,ea;
			for(int i = 1; i <= m_iDiv; i++)
			{
				pt2 = ptCen.Rotate((i*dDivAngle+dAng),rad);
				pt2.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(0,255,0));
				sa = ptCen.Angle(pt1);
				ea = ptCen.Angle(pt2);
				pNew = new CArc(col,m_pView->layer,ptCen,rad,sa,ea,dir);
				pNew->glPlotEntity(m_hdcView,m_hglrc,m_pView,colref);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pNew);
				pGrp->GetHead()->AddUndo(pNew);
				pt1 = pt2;
			}
			m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
			pGrp->GetHead()->AddUndoDelete(m_pFind1st);
		}break;
	}
}