#include "StdAfx.h"
#include "CreateBlock.h"

#include "../mydraw/insert.h"
#include "..\mydraw\polyline.h"
#include "BlockInsertDlg.h"
#include "BlockDlg.h"

CCreateBlock::CCreateBlock(void)
{
}
CCreateBlock::CCreateBlock(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateBlockInsert"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	FindThreadStart();
	InitSetCreateMessage();
	ThreadSuspend();

//	LoadDlg();
}



CCreateBlock::~CCreateBlock(void)
{
}

void CCreateBlock::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_65);
	SetCreateMessage(1,IDS_MESSAGE_23);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateBlock::LoadDlg()
{
//	m_pBlock = NULL;
//	m_bOk = false;
	CBlockDlg dlg(m_pDArray);
	if(dlg.DoModal() == IDOK)
	{
/*		m_pBlock = dlg.GetBlock();
		m_bOk = true;
		m_mx = dlg.m_dPosiX;
		m_my = dlg.m_dPosiY;
		m_mz = dlg.m_dPosiZ;
		m_xScale = dlg.m_dScaleX;
		m_yScale = dlg.m_dScaleY;
		m_zScale = dlg.m_dScaleZ;
		m_Rotate = dlg.m_dRotate;
*/
		SetCreateMessage(0,IDS_MESSAGE_0);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
	}
	else
	{
//		m_bOk = false;
	}
}
void CCreateBlock::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
/*	if(m_pBlock == NULL) return;
	CDraw * pIns,* pNewIns;
	pIns = new CInsert();
	((CInsert*)pIns)->SetBlock(m_pBlock);
	((CInsert*)pIns)->SetMovePoint(pt.x,pt.y,1,m_xScale,m_yScale,m_zScale,m_Rotate);
	pIns->SetRect();
	pNewIns = m_pDArray->GetAt(m_pView->layer)->GetHead()->AddNew(&pIns);
	pNewIns->PlotEntity(m_pView,GetViewHDC(),pNewIns->GetColorRGB());
	m_pDArray->m_pUndo->SaveUndo(pNewIns);
*/
}

BOOL CCreateBlock::SetInput(UINT nChar,LPCTSTR str)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(_tcslen(str) > 0)
			{
				m_name = str;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				ThreadResume();
			}
			else
			{
				return FALSE;
			}
		}break;
		case 1:
		{
			double x,y;
			if(IsNumeric_XY(str,x,y,TRUE))
			{
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			}
			else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}


void CCreateBlock::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int snap;
	snap = m_pView->snap;
	int cnt;
	CDraw * pDraw=NULL;
	CDPoint ptPick;
	if(snap > 0)
	{
		pDraw = FindItem(snap,pt,ptPick,cnt,g_GetDrawItemMask());
		if(cnt < 0)
			PostFind(cnt,pDraw);
	}
	else
	{
		ptPick = pt;
		ptPick = ptPick.Screen2Real(m_pView);
	}
	SendMessageCommand(MSG_POINT,0,(PVOID)&ptPick);
	ProcessInput(ptPick,NULL);
	return;
}

void CCreateBlock::OnMouseMove(UINT nFlags, CPoint point)
{
//	ProcessInput(nFlags,pt);
		DrawSnapPoint();
		glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
	return;
}

////////////////////////////////////////////////////////////////
//CCreateBlockInsert
//
////////////////////////////////////////////////////////////////
CCreateBlockInsert::CCreateBlockInsert(void)
{
	m_pBlock = NULL;
}


CCreateBlockInsert::CCreateBlockInsert(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateBlockInsert"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	LoadDlg();
}

CCreateBlockInsert::~CCreateBlockInsert(void)
{
	//LogWrite(_T("CCreateBlockInsert"),_T("End"));
}

void CCreateBlockInsert::LoadDlg()
{
	m_pBlock = NULL;
	m_bOk = false;
	CBlockInsertDlg dlg(m_pDArray);
	if(dlg.DoModal() == IDOK)
	{
		m_pBlock = dlg.GetBlock();
		m_bOk = true;
		m_mx = dlg.m_dPosiX;
		m_my = dlg.m_dPosiY;
		m_mz = dlg.m_dPosiZ;
		m_xScale = dlg.m_dScaleX;
		m_yScale = dlg.m_dScaleY;
		m_zScale = dlg.m_dScaleZ;
		m_Rotate = dlg.m_dRotate;
		SetCreateMessage(0,IDS_MESSAGE_0);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
	}
	else
	{
		m_bOk = false;
	}
}

void CCreateBlockInsert::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	if(m_pBlock == NULL) return;
	CDraw * pIns;
	pIns = new CInsert();
	((CInsert*)pIns)->SetBlock(m_pBlock);
	((CInsert*)pIns)->SetMovePoint(pt.x,pt.y,1,m_xScale,m_yScale,m_zScale,m_Rotate);
	pIns->SetRect();
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pIns);
	pIns->PlotEntity(m_pView,GetViewHDC(),pIns->GetColorRGB());
	m_pDArray->m_pUndo->SaveUndo(pIns);
}

BOOL CCreateBlockInsert::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	double x,y;
	if(IsNumeric_XY(str,x,y,TRUE))
	{
		ProcessInput(CDPoint(x,y),NULL,TRUE);
	}
	else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	return TRUE;
}


void CCreateBlockInsert::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int snap;
	snap = m_pView->snap;
	int cnt;
	CDraw * pDraw=NULL;
	CDPoint ptPick;
	if(snap > 0)
	{
		pDraw = FindItem(snap,pt,ptPick,cnt,g_GetDrawItemMask());
		if(cnt < 0)
			PostFind(cnt,pDraw);
	}
	else
	{
		ptPick = pt;
		ptPick = ptPick.Screen2Real(m_pView);
	}
	SendMessageCommand(MSG_POINT,0,(PVOID)&ptPick);
	ProcessInput(ptPick,NULL);
	return;
}

void CCreateBlockInsert::OnMouseMove(UINT nFlags, CPoint point)
{
//	ProcessInput(nFlags,pt);
	return;
}
