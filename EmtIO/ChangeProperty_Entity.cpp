#include "StdAfx.h"

#include "../mydraw/lwpolyline.h"
#include "ChangeDrawPropertyDlg.h"
#include "ChangeProperty_Entity.h"

CChangeProperty_Entity::CChangeProperty_Entity(void)
{
}

CChangeProperty_Entity::CChangeProperty_Entity(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CChangeProperty_Entity-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_mode = mode;
	InitSet();
	Initial();
	FindThreadStart();
	g_SetSnapMode(FALSE);
}


CChangeProperty_Entity::~CChangeProperty_Entity(void)
{
	CString str = _T("**CChangeProperty_Entity-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CChangeProperty_Entity::Initial()
{
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	switch(m_mode)
	{
		case _PRT_COLOR:
		case _PRT_LTYPE:
		case _PRT_LAYER:
		{
			SetCreateMessage(0,IDS_MESSAGE_20);
			SetCreateMessage(1,IDS_MESSAGE_21);
			SetCreateMessage(2,IDS_MESSAGE_22);
			SetCreateMessage(3,IDS_MESSAGE_23);
			SetCreateMessage(4,IDS_MESSAGE_24);
		}break;
	}
//	m_bRbutton_tool = BAR_SELECT;
	m_iLBtnCount = 0;
//	LoadDlg();
}

void CChangeProperty_Entity::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(m_bChain)
	{
		CDPoint ptPick;
		int cnt;
		m_pFind1st =	GetThreadEle();
		if(m_pFind1st)
		{
			m_Arr.RemoveAll();
			g_pDArray->ChainSelectAll(2,NULL,NULL,m_pFind1st,m_pSel,&m_Arr,m_bChain);
			Do();
			m_pFind1st = NULL;
		}
	}
	else
		CCreateSelect::OnLButtonDown(nFlags,point);
	return;
}

void CChangeProperty_Entity::Do()
{
	bool rt = 0;
	CDraw * pDraw,* pPreDraw;
	CDraw * pPoly;
	CDPoint ptOld,ptHead;
	m_pUndo = m_pDArray->m_pUndo->SaveUndo();
	POSITION pos;
	pos = m_Arr.GetHeadPosition();
	pPreDraw = (CDraw*)m_Arr.GetHead();

	pPreDraw->ClearSelect();
	if(pPreDraw->Extract() == false)
	{
		m_pDArray->GetAt(pPreDraw->GetLayer())->GetHead()->Extract(pPreDraw);
	}
	m_pUndo->GetHead()->AddUndoDelete(pPreDraw);
	ptHead = pPreDraw->GetPoint();
	pPoly = new CLWPolyLine(pPreDraw);
	ptOld = pPreDraw->GetPoint(FALSE);
	int size = m_Arr.GetCount();
	m_Arr.GetNext(pos);
	while (pos != NULL)
	{
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		pDraw->ClearSelect();
		if(pDraw->Extract() == false)
		{
			m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
		}
		ptOld = ((CLWPolyLine*)pPoly)->AddVertexOld(pDraw,&ptOld);
		m_pUndo->GetHead()->AddUndoDelete(pDraw);
	}
	((CLWPolyLine*)pPoly)->AddVertexPoint(&ptOld);

	if(ptHead.Length(ptOld) < ZERO)
		((CLWPolyLine*)pPoly)->SetClosed(TRUE);

	((CLWPolyLine*)pPoly)->SetSize();
	pPoly->SetRect();
	pPoly->SetLayer(GetLayer());
	if(m_bColor == TRUE)
		pPoly->SetColor(m_nColor,true);

	pPoly->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pPoly->GetColorRGB());
	pPoly->glDefineBlinked(GetViewHDC(),GetViewHGLRC());

	m_pDArray->GetAt(pPoly->GetLayer())->GetHead()->Add(pPoly);
	m_pUndo->GetHead()->AddUndo(pPoly);
	::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, 0);
	m_Arr.RemoveAll();
}

BOOL CChangeProperty_Entity::SetInput(UINT nChar,LPCTSTR str)
{
	if(IsFinishSelect() == TRUE)
		ChangeProperty();
	else
	{
		CCreateSelect::SetInput(nChar,str);
	}
	return TRUE;
}
void CChangeProperty_Entity::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnRButtonDown(nFlags,point);
	if(IsFinishSelect() == TRUE)
	{
		ChangeProperty();
		SetFinishSelect(FALSE);
	}
	return;
}

void CChangeProperty_Entity::LoadDlg()
{
	CChangeDrawPropertyDlg dlg(m_pDArray,g_GetIniArray());
	if(dlg.DoModal() == IDOK)
	{
		m_nColor = dlg.m_nColor;
		m_bChain = dlg.m_bChain;
		m_bColor = TRUE;
		SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
		m_bDone = TRUE;
	}
	else
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}

void CChangeProperty_Entity::ChangeProperty()
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);

  glDrawBuffer(GL_FRONT);
	if(m_Arr.GetCount() > 0)
	{
		if(m_bChain == TRUE)
			Do();
		else
		{
			CDraw * pDraw;
			POSITION pos;
			pos = m_Arr.GetHeadPosition();
			COLORREF col = CadColor[m_nColor];
//			glColor3ub(GetRValue(col), GetGValue(col), GetBValue(col));
			while (pos != NULL)
			{
				pDraw = (CDraw*)m_Arr.GetAt(pos);
				pDraw->SetSelected(FALSE);
				if(m_bColor == TRUE)
				{
					pDraw->SetColor(m_nColor,true);
					pDraw->SetDisplayDirty();
					pDraw->Display(m_pView,col,pDraw->GetLineType());
				}
				m_Arr.GetNext(pos);
			}  //while
			m_Arr.RemoveAll();
		}
	}
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

