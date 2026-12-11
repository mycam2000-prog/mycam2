#include "StdAfx.h"
#include "ChangeCircle_Property.h"
#include "ChangeDrawPropertyDlg.h"

#include "global.h"
#include "../mydraw/circle.h"
#include "resource.h"

///////////////////////////////////////////////////////////////////////
// 작업 영역 설정  View->On_Ini_Hide
// 선택된 영역을 0번 층으로 이동 시키고 Area 플래그 On
////////////////////////////////////////////////////////////////////////
CChangeCircle_Property::CChangeCircle_Property(void)
{
}

CChangeCircle_Property::CChangeCircle_Property(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CChangeCircleProperty-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_mode = mode;
	InitSet();
	Initial();
	FindThreadStart(MY_CIRCLE);
}


CChangeCircle_Property::~CChangeCircle_Property(void)
{
	CString str = _T("**CChangeCircleProperty-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CChangeCircle_Property::Initial()
{
	g_pCreateDraw = this;
 	m_pDArray->ClearAllFlag();
	m_iLBtnCount = 0;
	switch(m_mode)
	{
		case _CIR_RAD:
			SetCreateMessage(6,IDS_MESSAGE_3); 
			SetCreateMessage(5,IDS_MESSAGE_123);
		break;
		case _CIR_COL:
			SetCreateMessage(6,IDS_MESSAGE_124);
			SetCreateMessage(5,IDS_MESSAGE_123);
			LoadDlg();
		break;
	}
	m_iLBtnCount = 5;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_23);
	SetCreateMessage(4,IDS_MESSAGE_24);
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CChangeCircle_Property::LoadDlg()
{
	CChangeDrawPropertyDlg dlg(m_pDArray,g_GetIniArray());
	if(dlg.DoModal() == IDOK)
	{
		m_nColor = dlg.m_nColor;
		SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
	}
	else
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}


void CChangeCircle_Property::ChangeRadius(double inc)
{
		HDC oldhDC = wglGetCurrentDC();
		HGLRC oldhglRC = wglGetCurrentContext();
		wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
		glDrawBuffer(GL_FRONT);

		CDrawLinkProperty * pGrp,* pDel;
		pGrp = m_pDArray->CreateCDrawLinkProperty();

		POSITION pos;
		pos = m_Arr.GetHeadPosition();
		CDraw * pDraw,* pNew;
 		int cnt = 1;
		double rad = m_dia / 2;
		while (pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			pDraw->ClearSelect();
			pDraw->DisplaySub(m_pView,0);
			pDel = m_pDArray->GetAt(pDraw->GetLayer());
			pDel->GetHead()->Extract(pDraw);
			pGrp->GetHead()->AddUndoDelete(pDraw);

			pNew = pDraw->CreateEle();

			switch(m_mode)
			{
				case _CIR_RAD:
					((CCircle*)pNew)->SetRadius(inc/2.);
				break;
				case _CIR_COL:
					pNew->SetColor((int)inc);
				break;
			}

			pNew->Display(m_pView,pNew->GetColor(),pNew->GetLineType());
			pDel->GetHead()->Add(pNew);
			pGrp->GetHead()->AddUndo(pNew);
		}
		m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
		glFlush();

//		glDrawBuffer(GL_BACK);
		wglMakeCurrent(oldhDC, oldhglRC);
		m_Arr.RemoveAll();
}

void CChangeCircle_Property::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	int cnt;
	CDPoint ptPick;
	switch(m_iLBtnCount)
	{
		case 0:
		case 1:
		{
			CCreateSelect::OnLButtonDown(nFlags,point);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 5:
		{
			m_pFind1st =	GetThreadEle();
			if(m_pFind1st)
			{
//				m_pFind1st->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				SetSelect_Rad(((CCircle*)m_pFind1st)->GetRadius()); 
				m_dia = ((CCircle*)m_pFind1st)->GetRadius() * 2;
				CString str,strtb;
				strtb.LoadString(g_hInstanceEmt,IDS_MESSAGE_89);
				str.Format(strtb,m_dia);
				SendMessageCommand(MSG_INFO,MSG_INFO_ADD_PROMPT,(PVOID)&str);
				if(m_mode == _CIR_COL)
				{
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
					m_iLBtnCount = 6;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
		}break;
		case 6:	SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);break;
	}
}
void CChangeCircle_Property::OnRButtonDown(UINT nFlags, CPoint point)
{
	CCreateSelect::OnRButtonDown(nFlags,point);
	if(IsFinishSelect() == TRUE)
	{
		switch(m_mode)
		{
			case _CIR_COL:ChangeProperty(m_mode,m_nColor);break;
			case _CIR_RAD:ChangeRadius(m_inc);break;
		}
		if(m_pFind1st)
		{
			m_pFind1st->ClearSelect();
			m_pFind1st = NULL;
		}
		m_iLBtnCount = 5;
		SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_dia);
	}
	return;
}


BOOL CChangeCircle_Property::SetInput(UINT nChar,LPCTSTR str)
{
	if(str != NULL)
	{
		switch(m_iLBtnCount)
		{
			case 6:
			if(IsNumeric(str,m_inc,true))
			{
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			break;
		}
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	return TRUE;
}

void CChangeCircle_Property::ChangeProperty(int mode,int No)
{
	if(m_Arr.GetCount() == 0) return;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	glDrawBuffer(GL_FRONT);

		CDraw * pDraw;
		POSITION pos;
		pos = m_Arr.GetHeadPosition();
		while (pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetAt(pos);
			pDraw->SetSelected(FALSE);
			if(mode == _CIR_COL)
				pDraw->SetColor(No);
			else
				pDraw->SetLineType(No);
			pDraw->SetDisplayDirty();
			pDraw->Display(m_pView,pDraw->GetColorRGB());
			m_Arr.GetNext(pos);
		}  //while
		glFlush();

		glDrawBuffer(GL_BACK);
		wglMakeCurrent(oldhDC, oldhglRC);
		m_Arr.RemoveAll();
}

void CChangeCircle_Property::ChangeLayer(int no)
{
	if(m_Arr.GetCount() > 0)
	{
		CDraw * pDraw,* pNew;
		m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		POSITION pos;
		pos = m_Arr.GetHeadPosition();
		while (pos != NULL)
		{
			pDraw = (CDraw*)m_Arr.GetNext(pos);
			if(pDraw->Extract() == false)
			{
				m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
			}
			pNew = pDraw->CreateEle();
			pNew->SetLayer(no);
			pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
			m_pDArray->GetAt(no)->GetHead()->Add(pNew);
			m_pUndo->GetHead()->AddUndo(pNew);
			m_pUndo->GetHead()->AddUndoDelete(pDraw);
		}  //while
	}
}
