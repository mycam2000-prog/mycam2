#include "StdAfx.h"
#include "resource.h"

#include "../mydraw/GlobalSet_Draw.h"
#include "CreateText.h"

#include "InputTextDlg.h"
#include "..\mydraw\dimension.h"
#include "..\mydraw\mytext.h"
//#include "global.h"

CCreateText::CCreateText(void)
{
	Initial();
}

CCreateText::CCreateText(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreateText"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_mode = mode;
	InitSet();
	Initial();
}


CCreateText::~CCreateText(void)
{
	CString str= _T("**Text-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateText::Initial()
{
	CString str= _T("**Text-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_2);
	SetCreateMessage(1,IDS_MESSAGE_47);
	SetCreateMessage(2,IDS_MESSAGE_12);
	SetCreateMessage(3,IDS_MESSAGE_48);
	if(m_mode == MODE_TEXT_MODEFY)
		SetCreateMessage(0,IDS_MESSAGE_119);
	else
		FindThreadStart();
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
	m_bFirst = true;
	m_height = g_GetHeightText();
	m_ang = 0;
}

void CCreateText::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(bKeyIn)
			{
				m_pt1st = pt;
				m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				LoadDlg();
			}
//			m_pFind1st = NULL;
		}break;
/*		case 1:
		{
			if(bKeyIn)
			{
				m_height = pt.x;
			}
			else
			{
				m_height = fabs(m_pt1st.y - pt.y);
			}

			g_SetValueArr(g_ini_HT_TEXT,m_height);

			m_iLBtnCount++;
			m_ang = g_GetDefaultValue(TXT_ANG);
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_ang);
		}break;
		case 2:
		{
			if(bKeyIn)
			{
				m_ang = pt.x;
				m_ang *= PI_RAD;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				m_ang = m_pt1st.Angle(pt);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				wsprintf(m_angch,_T("%0.3f"),m_ang*PI_DEG);
			}
			g_SetDefaultChar(TXT_ANG,m_angch);
			LoadDlg();
		}break;
		default:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);break;
*/
	}
//	m_pMainWnd->ReleaseDC(pDC);
}

void CCreateText::LoadDlg()
{
	CInputTextDlg dlg((CMyText*)m_pSel,m_height,m_ang,m_ptMouse,g_pCWnd);
	if(dlg.DoModal() == IDOK)
	{
		CString str = dlg.m_szText;
		m_height = dlg.m_ht;
		if(m_height <= 0)
			m_height = 5.;
		m_ang = dlg.m_ang;
		switch(dlg.m_Align)
		{
			case 0:	m_Align = TJ_BOTTOMLEFT;break;
			case 1:	m_Align = TJ_BOTTOMCENTER;break;
			case 2:	m_Align = TJ_BOTTOMRIGHT;break;
		}

		if(m_mode == MODE_TEXT_CREATE)
		{
			CString str1,str2;
			int nCnt=str.Find(_T("\n"));
			do
			{
				if(nCnt > 0)
				{
					str1 = str.Left(nCnt-1);
					str2 = str.Mid(nCnt+1);
					str = str2;
					Add((LPCTSTR)str1);
				}
				else
				{
					Add((LPCTSTR)str);
					break;
				}
				nCnt=str.Find(_T("\n"));
			}while(str.GetLength() >0);
		}
		else
		{
			((CMyText*)m_pSel)->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
			((CMyText*)m_pSel)->SetSecondAlignmentPoint(m_pt1st);
			((CMyText*)m_pSel)->SetHeight(m_height);
			((CMyText*)m_pSel)->SetRotationAngle(m_ang);
			((CMyText*)m_pSel)->SetJustification(m_Align);
			
			m_pSel->SetDisplayDirty();
			((CMyText*)m_pSel)->SetText(GetViewHDC(),m_pView,str.GetBuffer());
			((CMyText*)m_pSel)->glPlotEntity(m_hdcView,m_hglrc,m_pView,m_pSel->GetColorRGB());
			((CMyText*)m_pSel)->SetRect();
		}
	}
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}
void CCreateText::Add(LPCTSTR str)
{
	CDraw * pDraw;
	pDraw = new CMyText(m_pView->color,m_pView->layer);
	pDraw->SetOriginPoint(m_pt1st);
	((CMyText*)pDraw)->SetSecondAlignmentPoint(m_pt1st);
	((CMyText*)pDraw)->SetHeight(m_height);
	((CMyText*)pDraw)->SetRotationAngle(m_ang*PI_DEG);
	((CMyText*)pDraw)->SetWidthFactor(0.8);
	((CMyText*)pDraw)->SetJustification(m_Align);

	((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,str);
	pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
//	pDraw->SetRect();

	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
	m_pDArray->m_pUndo->SaveUndo(pDraw);
	m_pt1st = m_pt1st.Rotate(m_ang-(PI/2),m_height*1.3);
}

void CCreateText::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
	  case 0:
		{
	 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}break;
/*		case 1:
		{
			ProcessInput(CDPoint(m_height,m_height),NULL,TRUE);
		}break;
		case 2:
		{
			ProcessInput(CDPoint(m_ang,m_ang),NULL,TRUE);
		}break;
*/
	}
}
BOOL CCreateText::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = TRUE;
	double x,y;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		if(str == NULL)
		{
//			SendMessageCommand(MSG_COMMAND_DEFAULT,0,(PVOID)&m_height);
			ProcessInput(CDPoint(m_height,m_height),NULL,TRUE);
		}
		else
		{
			if(IsNumeric(str,x,true))
				ProcessInput(CDPoint(x,x),NULL,TRUE);
		}break;
	  case 2:
		{
			if(str == NULL)
			{
				ProcessInput(CDPoint(m_ang,m_ang),NULL,TRUE);
			}
			else
			{
				ZeroMemory(m_angch,sizeof(m_angch));
				_tcscpy(m_angch, str);
				if(IsNumeric(str,x,true))
					ProcessInput(CDPoint(x,x),NULL,TRUE);
			}
		}break;
	  case 3:
		{
			if(wcslen(str) > 0)
			{
				CDraw * pDraw;
				pDraw = new CMyText(m_pView->color,m_pView->layer);   // single-line text
				pDraw->SetOriginPoint(m_pt1st);
				((CMyText*)pDraw)->SetSecondAlignmentPoint(m_pt1st);
				((CMyText*)pDraw)->SetHeight(m_height);
				((CMyText*)pDraw)->SetRotationAngle(m_ang*PI_DEG);
				((CMyText*)pDraw)->SetWidthFactor(0.8);

				((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
				pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
				pDraw->SetRect();

				m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
				m_pDArray->m_pUndo->SaveUndo(pDraw);
			}
			m_pt1st = m_pt1st.Rotate(m_ang-(PI/2),m_height*1.3);
			g_SetDefaultChar(TXT_ANG,m_angch);
		}break;
	}
	return rt;
}

void CCreateText::OnMouseMove(UINT nFlags, CPoint point)
{
	if(m_mode == MODE_TEXT_CREATE)
	{
		m_ptCurrentCursor = point;
		DrawSnapPoint();
		m_ptLastCursor = point;
		glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
	}
}

void CCreateText::OnLButtonDown(UINT nFlags, CPoint pt)
{
	CDPoint ptPick;
/*	int snap;
	if((nFlags & MK_CONTROL) > 0)
		snap = 0;
	else
		snap = m_pView->snap;
	int cnt;
	CDraw * pDraw=NULL;
	if(m_mode == 1)
	{
		pDraw =	FindItem(snap,pt,ptPick,cnt,g_GetDrawItemMask());
		if(cnt < 0)
			PostFind(cnt,pDraw);
		else
			ProcessInput(ptPick,pDraw);
	}
	else
	{
		m_pSel =	FindItem(FIND_NEAR,pt,ptPick,cnt,MY_TEXT);
		if(m_pSel)
		{
			m_height = ((CMyText*)m_pSel)->GetHeight();
			m_ang = ((CMyText*)m_pSel)->GetAngle();
			LoadDlg();
		}
	}
*/
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_mode == MODE_TEXT_MODEFY)
			{
				int cnt;
				CDraw * pDraw=NULL;
				m_pSel =	FindItem(FIND_NEAR,pt,ptPick,cnt,MY_TEXT);
				if(m_pSel)
				{
					m_height = ((CMyText*)m_pSel)->GetHeight();
					m_ang = ((CMyText*)m_pSel)->GetAngle();
					LoadDlg();
				}
			}
			else
			{
				if(IsPointSnap() == TRUE)
				{
					m_pt1st = GetThreadPoint();
					SetPointSnap(FALSE);
					DrawSnapPoint();
				}
				else
				{
					ptPick = pt;
					m_pt1st = ptPick.Screen2Real(m_pView);
				}
				m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
				LoadDlg();
			}
		}break;
	}

	return;
}

