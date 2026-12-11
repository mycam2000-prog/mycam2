#include "StdAfx.h"
#include "resource.h"
#include "createdraw.h"

#include "..\mydraw\line.h"
#include "CreateChamfer.h"


CCreateChamfer::CCreateChamfer(void)
{
}

CCreateChamfer::CCreateChamfer(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateChamfer"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
	m_pUndo = NULL;
	m_bTrim = true;
	m_modeOffset = 0;
}


CCreateChamfer::~CCreateChamfer(void)
{
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CHAMFER"),m_stDefault);
	CString str = _T("**Chamfer-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CCreateChamfer::Initial()
{
	CString str = _T("**Chamfer-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	CWinApp *pApp = AfxGetApp();
	m_stDefault = g_GetDefaultChar(CHAM_DIST);
	IsNumeric_XY_Quite(m_stDefault,m_offlng,m_offlng2,FALSE);
	SetCreateMessage(0,IDS_MESSAGE_37);
	SetCreateMessage(1,IDS_MESSAGE_9);
	SetCreateMessage(2,IDS_MESSAGE_10);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
}
void CCreateChamfer::ChamferL2L(CDraw * p1st,CDPoint pt1st,CDraw * p2nd,CDPoint pt2nd)
{
	CDPoint ptNew1,ptNew2;
	int rt;
	ELEMENT ele;
	double lng;
	CDPoint ptInt,pt1,pt2,pt;
	p1st->IsPtOnLine(pt1st,pt1,lng);
	p2nd->IsPtOnLine(pt2nd,pt2,lng);
	rt = p1st->Intersection(p2nd,pt1,ptInt,ele);
	if(rt)
	{
		CDraw * pDraw;
		double l2 = pt1.Length(p1st->GetPoint());
		double l1 = ptInt.Length(p1st->GetPoint());
		double ang1 = ptInt.Angle(pt1);
		pDraw = p1st->CreateEle();
		if(l1 > l2)
		{
			double d3 = pDraw->GetPoint().Angle(pDraw->GetPoint(FALSE));
			ptNew1 = ptInt.Rotate(ang1,m_offlng);
			if(fabs(ang1-d3) > 0.01)
				pDraw->SetPoint(ptNew1,FALSE);
			else
				pDraw->SetPoint(ptNew1);
		}
		else
		{
			ptNew1 = ptInt.Rotate(ang1,m_offlng);
			pDraw->SetPoint(ptNew1);
		}
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
		m_pUndo = m_pDArray->m_pUndo->SaveUndo(pDraw);

		m_pDArray->GetAt(p1st->GetLayer())->GetHead()->Extract(p1st);
		m_pDArray->GetAt(p2nd->GetLayer())->GetHead()->Extract(p2nd);
		m_pUndo->GetHead()->AddUndoDelete(p1st);
		m_pUndo->GetHead()->AddUndoDelete(p2nd);
		p1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		p2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);

		pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
		l2 = p2nd->GetPoint().Length(pt2);
		l1 = ptInt.Length(p2nd->GetPoint());
		ang1 = ptInt.Angle(pt2);
		pDraw = p2nd->CreateEle();
		if(l1 > l2)
		{
			double d3 = pDraw->GetPoint().Angle(pDraw->GetPoint(FALSE));
			ptNew2 = ptInt.Rotate(ang1,m_offlng);
			if(fabs(ang1-d3) > 0.01)
				pDraw->SetPoint(ptNew2,FALSE);
			else
				pDraw->SetPoint(ptNew2);
		}
		else
		{
			ptNew2 = ptInt.Rotate(ang1,m_offlng2);
			pDraw->SetPoint(ptNew2);
		}
		pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
		m_pUndo->GetHead()->AddUndo(pDraw);

		pDraw = new CLine(m_pView,ptNew1,ptNew2);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
		m_pUndo->GetHead()->AddUndo(pDraw);
		pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
	return;
}
void CCreateChamfer::Add()
{
	ChamferL2L(m_pFind1st,m_pt1st,m_pFind2nd,m_pt2nd);
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
}

void CCreateChamfer::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_offlng = pt.x;
			m_offlng2 = pt.y;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			g_SetSnapMode(FALSE);
			FindThreadStart(MY_LINE);
		}break;
		case 1:
		{
			m_pFind1st = pDraw;
			m_pFind1st->SetSelected(FLAG_SELECT);
			m_pt1st = pt;
			m_ptScreen1st = m_ptCurrentCursor;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}break;
		case 2:
		{
			m_pt2nd = pt;
			m_pFind2nd = pDraw;
			Add();
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}

void CCreateChamfer::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			switch(m_iLBtnCount)
			{
				case 0:
						SetInput(NULL,NULL);
				break;
				case 1:
					m_iLBtnCount--;
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				break;
				case 2:
					m_iLBtnCount--;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				break;
			}
		}
	}}
void CCreateChamfer::OnLButtonDown(UINT nFlags, CPoint point)
{
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw = NULL;
	switch(m_iLBtnCount)
	{
		case 1:
		{
			pDraw =	GetThreadFind(ptPick);
			if(pDraw)
				ProcessInput(ptPick,pDraw);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		case 2:
		{
			pDraw =	GetThreadFind(ptPick);
			if(pDraw)
			{
				if(pDraw != m_pFind1st)
				{
					DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
					ProcessInput(ptPick,pDraw);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		default: SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);break;
	}
	return;
}

BOOL CCreateChamfer::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	if(m_iLBtnCount == 0)
	{
		if(str == NULL)
		{
			IsNumeric_XY(m_stDefault,x,y,FALSE);
			ProcessInput(CDPoint(x,y),NULL,true);
		}
		else if(IsNumeric(str,x))
		{
			m_stDefault = str;
			g_SetDefaultChar(CHAM_DIST,m_stDefault.GetBuffer());
			ProcessInput(CDPoint(x,x),NULL,true);
		}
		else if(IsNumeric_XY(str,x,y,FALSE))
		{
			m_stDefault = str;
			g_SetDefaultChar(CHAM_DIST,m_stDefault.GetBuffer());
			ProcessInput(CDPoint(x,y),NULL,true);
		}
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	return TRUE;
}

bool CCreateChamfer::Escape(int mode)
{
	bool rt=false;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount > 0)
		{
			m_iLBtnCount--;
			if(m_iLBtnCount == 0)
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
			else
			{
				if(m_pFind1st)
				{
					m_pFind1st->ClearSelect();
					m_pFind1st->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor(0));
					m_pFind1st = NULL;
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			rt = true;
		}
	}
	return rt;
}



