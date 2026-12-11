
#include "StdAfx.h"
#include "CreateSelect.h"

#include "resource.h"
#include "LangApply.h"
CCreateSelect::CCreateSelect(void)
{
	m_bSel = m_bIsDone = FALSE;
	m_sel_rad = 0.;
	m_ngenList = 0;
	m_bsnap = FALSE;
	g_SetSnapMode(FALSE);
	SetCreateMessage(SEL_EDIT_DONE,IDS_MESSAGE_27);
}


CCreateSelect::~CCreateSelect(void)
{
	if(m_ngenList != 0)
	  glDeleteLists(m_ngenList,1);
}


void CCreateSelect::SetSnapModeTemp(BOOL rt)
{
	m_bsnap = rt;
	g_SetSnapMode(FALSE);
}

void CCreateSelect::AddColor(int col)
{
	int rt,size;
	CString str,str1;
	size = m_Arrcolor.GetCount();
	for(int i=0; i < size; i++)
	{
		rt = (int)m_Arrcolor.GetAt(i);
		if(rt == col)
		{
			str = EmtLoadString(IDS_MESSAGE_ERR_EXIST);
			str1.Format(str,_T("No color"),col,size);
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str1);
			return;
		}
	}
	str = EmtLoadString(IDS_MESSAGE_ERR_ADDCOL);
	str1.Format(str,_T("No color"),col,size+1);
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str1);
	m_Arrcolor.Add((int*)col);
}	

void CCreateSelect::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	switch(GetSelectMode())
	{
		case SEL_MODE_INDI:
		{
			if((m_bZoom == TRUE) || ((nFlags & MK_CONTROL) > 0))
			{
				SelectZoom(nFlags,pt);
			}
			else if(SelectSingle(nFlags,pt) == false)
			{
				if(m_Arrmulti.GetSize() == 0)
				{
					m_bZoom = FALSE;
					SelectZoom(nFlags,pt);
				}
			}
			SendMessageSelCount();
		}break;
		case SEL_MODE_WINDOW:
		{
			SelectZoom(nFlags,pt);
		}break;
		case SEL_MODE_CHAIN:  // chain 선택
		{
			int cnt;
			CDPoint ptPick;
			if(m_ZoomCnt == 0)
			{
				m_pFind1st =	FindItem(FIND_NEAR,pt,ptPick,cnt,MY_LINE|MY_ARC);
				if(m_pFind1st)
				{
					m_pt1st = m_pFind1st->NearPoint(&ptPick,cnt);
					m_pFind1st->SetSelected();
					m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(SEL_COLOR_MSG-1));
					m_ZoomCnt++;
				}
			}
			else
			{
				m_pSel=NULL;
				m_pSel =	FindItem(FIND_NEAR,pt,ptPick,cnt,MY_LINE|MY_ARC);
				if(m_pSel)
				{
					m_pt2nd = m_pSel->NearPoint(&ptPick,cnt);
					m_pSel->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					g_pDArray->ChainSelect(&m_pt1st,&m_pt2nd,m_pFind1st,m_pSel,&m_Arr);
					ExecSelectMode(SEL_MODE_CHAIN);
					SendMessageSelCount();
					m_ZoomCnt = 0;
				}
			}
		}break;
		case SEL_MODE_COLOR:  // color 선택
		{
			int cnt;
			CDPoint ptPick;
			if(m_ZoomCnt == 0)
			{
				m_pSel=NULL;
				m_pSel =	FindItem(FIND_NEAR,pt,ptPick,cnt,g_GetDrawItemMask());
				if(m_pSel)
				{
					m_pSel->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					AddColor(m_pSel->GetColorNo());
					SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_244);
				}
			}
			else if(m_ZoomCnt == 1)
			{
				SelectZoomColor(nFlags,pt);
			}
			else
			{
				SelectZoomColor(nFlags,pt);
				m_ZoomCnt = 1;
			}
		}
		break;
	}
	return;
}

void CCreateSelect::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw=NULL;
	if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
	{
		switch(GetSelectMode())
		{
			case SEL_MODE_INDI:
			{
				if(m_bZoom == TRUE)
				{
					SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
					DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
					m_bZoom = FALSE;
					m_ZoomCnt = 0;
					g_SendMessageGL_VIEW(RULER_ON,NULL);
				}
				else if(m_Arr.GetSize() > 0)
				{
					SetFinishSelect(TRUE);
				}
				else
		 			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			}break;
			case SEL_MODE_WINDOW:
			{
				if(m_ZoomCnt == 0)
				{
					if(m_Arr.GetSize() > 0)
						SetFinishSelect(TRUE);
					else
			 			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}
				else if(m_ZoomCnt == 1)
				{
						DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
						m_ZoomCnt = 0;
						SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21);
						g_SendMessageGL_VIEW(RULER_ON,NULL);
				}
			}break;
			case SEL_MODE_COLOR:
			{
				if(m_Arrcolor.GetSize() == 0)
				{
		 			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}
				else if(m_ZoomCnt == 0)
				{
					ThreadSuspend();
					m_ZoomCnt = 1;
					m_bZoom = FALSE;
					SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21);
				}
				else
				{
					ThreadResume();
					m_Arrcolor.RemoveAll();
					m_bIsDone = TRUE;
					m_ZoomCnt = 0;
					m_bZoom = FALSE;
					SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_109);
				}
			}break;
			case SEL_MODE_CHAIN:
			{
				if(m_ZoomCnt == 0)
					m_bIsDone = TRUE;
				else
				{
					g_pDArray->ChainSelect(&m_pt1st,NULL,m_pFind1st,NULL,&m_Arr);
					ExecSelectMode(SEL_MODE_CHAIN);
					m_ZoomCnt = 0;
				}
			}break;
/*			case SEL_MODE_CHAIN_NEXT:  // chain 선택에서 두번째
			{
				g_pDArray->ChainSelect(&m_pt1st,NULL,m_pFind1st,NULL,&m_Arr);
				ExecSelectMode(SEL_MODE_CHAIN);
			}break;
*/
		}
	}
	return;
}


void CCreateSelect::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_bZoom == TRUE)
	{
			g_SendMessageGL_VIEW(RULER_OFF,NULL);
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			BOOL bDownMid;
			if((nFlags & MK_MBUTTON) > 0)
				bDownMid = TRUE;
			else
				bDownMid = FALSE;
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,bDownMid);
	}
}

bool CCreateSelect::SelectSingle(UINT nFlags, CPoint point)
{
	if((nFlags & MK_CONTROL) > 0) return false;
	bool rt=false;
	CDraw * pDraw;
	pDraw = GetThreadEle();
	if(pDraw)
	{
		rt = true;
		m_pFind1st = pDraw;
		pDraw->SetSelected(!pDraw->GetSelected());
		DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
		pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		Add_RemoveAtArr(&m_Arr,pDraw);
	}
	return rt;
}

void CCreateSelect::SetFinishSelect(BOOL rt)
{
	ResetHiLight();
	m_bIsDone = rt;
	m_iLBtnCount = 0;
	g_SetSnapMode(m_bsnap);
}

void CCreateSelect::SelectZoomColor(UINT nFlags, CPoint point)
{
	if(m_bZoom == FALSE)
	{
		m_ZoomCnt++;
		m_bZoom = TRUE;
		m_pt1st = point;
		m_pt1st = m_pt1st.Screen2Real(m_pView);
		DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
		::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
		SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_22);
//				g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
	else
	{
		CPtrList	Arr;
		m_ZoomCnt++;
		m_bZoom = FALSE;
		m_pt2nd = point;
		m_pt2nd = m_pt2nd.Screen2Real(m_pView);
		DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
		::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
		SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_69);
		m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,g_GetDrawItemMask(),nFlags,&Arr);
//			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,&Arr);
//			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,NULL);

		POSITION pos,posDel;
		pos = Arr.GetHeadPosition();
		CDraw * pDraw;
		int cnt = m_Arrcolor.GetCount();
		int color;
		bool bSel;
		while (pos != NULL)
		{
			posDel = pos;
			pDraw = (CDraw*)Arr.GetNext(pos);
			bSel = false;
			for(int i=0; i < cnt; i++)
			{
				color = (int)m_Arrcolor.GetAt(i);
				if(pDraw->GetColorNo() == color)
				{
					Arr.RemoveAt(posDel);
					m_Arr.AddTail(pDraw);
					bSel = true;
					break;
				}
			}
			if(bSel == false)
			{
				Arr.RemoveAt(posDel);
				pDraw->SetSelected(false);
			}	 
		}
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
}

void CCreateSelect::SelectZoom(UINT nFlags, CPoint point)
{
		if(m_bZoom == FALSE)
		{
			ThreadSuspend();
			m_ZoomCnt = 1;
			m_bZoom = TRUE;
			m_pt1st = point;
			m_pt1st = m_pt1st.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
			::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_22);
		}
		else
		{
			ThreadResume();
			CPtrList	Arr;
			m_bZoom = FALSE;
			m_ZoomCnt = 0;
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_69);
//			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,g_GetDrawItemMask(),nFlags,&Arr);
			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,&Arr);
			if(GetSelectMode() == SEL_MODE_COLOR)
			{
				POSITION pos,posDel;
				pos = Arr.GetHeadPosition();
				CDraw * pDraw;
				int cnt = m_Arrcolor.GetCount();
				int color;
				bool bSel;
				while (pos != NULL)
				{
					posDel = pos;
					pDraw = (CDraw*)Arr.GetNext(pos);
					bSel = false;
					for(int i=0; i < cnt; i++)
					{
						color = (int)m_Arrcolor.GetAt(i);
						if(pDraw->GetColorNo() == color)
						{
							Arr.RemoveAt(posDel);
							m_Arr.AddTail(pDraw);
							bSel = true;
							break;
						}
					}
					if(bSel == false)
					{
						Arr.RemoveAt(posDel);
						pDraw->SetSelected(false);
					}	 
				}
			}
			else
			{
				POSITION pos,posDel;
				pos = Arr.GetHeadPosition();
				CDraw * pDraw;
				while (pos != NULL)
				{
					posDel = pos;
					pDraw = (CDraw*)Arr.GetNext(pos);
					Arr.RemoveAt(posDel);
					if(GetSelect_Rad() > 0)
					{
						if((pDraw->GetShapeType() == ENT_CIRCLE) && (fabs(pDraw->GetRadius() - GetSelect_Rad()) < 1e-10))
							m_Arr.AddTail(pDraw);
						else
							pDraw->ClearSelect();
					}
					else
						m_Arr.AddTail(pDraw);
				}
			}
	//			m_pDArray->Render(GLWIREFRAME);
	//			RedrawArray();EMT_REDRAW
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
}

void CCreateSelect::SendMessageSelCount()
{
		CString str,str1;
		str1 = EmtLoadString(IDS_MESSAGE_121);
		str.Format(str1,m_Arr.GetSize(),m_cntSel);
		SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

BOOL CCreateSelect::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL)  
	{
		MessageBeep((WORD)-1);
		return FALSE;
	}
/*	if(str == NULL) 
	{
		if(m_iLBtnCount == SEL_MODE_CHAIN_NEXT)
		{
			g_pDArray->ChainSelect(&m_pt1st,&m_pt2nd,m_pFind1st,NULL,&m_Arr);
			ExecSelectMode(SEL_MODE_CHAIN);
		}
	}
	else if(m_iLBtnCount == 0)
	{
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			ExecSelectMode(SEL_MODE_WINDOW);
//			g_SetSelectMode(SEL_MODE_WINDOW);
//			m_bZoom = TRUE;
//			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
	}
*/
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
			ExecSelectMode(SEL_MODE_WINDOW);
	return TRUE;
}

