#include "StdAfx.h"
#include "CreateSelect.h"

#include "resource.h"
#include "Global_wire.h"
#include "../mydraw/Global_draw.h"

CCreateSelectWire::CCreateSelectWire(void)
{
	m_bSel = m_bIsDone = FALSE;
	m_ZoomCnt = 0;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_20);
	SetCreateMessage(1,IDS_MESSAGE_CL_21);
	SetCreateMessage(2,IDS_MESSAGE_CL_22);
}


CCreateSelectWire::~CCreateSelectWire(void)
{
}

bool CCreateSelectWire::Escape(int mode)
{
	return CCreateWire::Escape(mode);
}
void CCreateSelectWire::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	switch(m_iLBtnCount)
	{
		case SEL_MODE_INDI:
		{
			if(m_bZoom || (GetSelectMode() == SEL_MODE_WINDOW))
			{
 				m_bZoom = TRUE;
//				g_SendMessageGL_VIEW(RULER_OFF,NULL);
				SelectZoom(nFlags,pt);
//				m_bZoom = FALSE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
 				if(SelectSingle(nFlags,pt) == false)
				{
					m_bZoom = TRUE;
					SelectZoom(nFlags,pt);
				}
		}break;
		case SEL_MODE_CHAIN:  // chain 선택
		{
			int cnt;
			CDPoint ptPick;
			m_pFind1st =	FindItem(FIND_NEAR,pt,ptPick,cnt,g_GetDrawItemMask());
			if(m_pFind1st)
			{
				m_pt1st = m_pFind1st->NearPoint(&ptPick,cnt);
				m_pFind1st->SetSelected();
				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(SEL_COLOR_MSG-1));
				m_iLBtnCount = SEL_MODE_CHAIN_NEXT;
			}
		}break;
		case SEL_MODE_CHAIN_NEXT:  // chain 선택에서 두번째
		{
			int cnt;
			CDPoint ptPick;
			m_pSel=NULL;
			m_pSel =	FindItem(FIND_NEAR,pt,ptPick,cnt,g_GetDrawItemMask());
			if(m_pSel)
			{
				m_pt2nd = m_pSel->NearPoint(&ptPick,cnt);
				m_pSel->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				m_pDArray->ChainSelect(&m_pt1st,&m_pt2nd,m_pFind1st,m_pSel,&m_Arr);
				m_iLBtnCount = SEL_MODE_CHAIN;
				SetSelectMode(SEL_MODE_CHAIN);
			}
		}break;
		case SEL_MODE_COLOR:  // color 선택
		{
			int cnt;
			CDPoint ptPick;
			m_pSel=NULL;
			m_pSel =	FindItem(FIND_NEAR,pt,ptPick,cnt,g_GetDrawItemMask());
			if(m_pSel)
			{
				m_pSel->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				m_bZoom = TRUE;
				m_color.Add((int*)m_pSel->GetColorNo());
//				m_iLBtnCount = 0;
//				m_color = m_pSel->GetColorNo();
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}
		break;
		case SEL_MODE_NEXTPCS:
		{
			m_iLBtnCount = 0;
		}break;
		case SEL_MODE_NEXT_NEXTPCS:
		{
		}	break;
	}
	SendMessageSelCount();
	return;
}

void CCreateSelectWire::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw=NULL;
	if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
	{
		switch(m_iLBtnCount)
		{
			case SEL_MODE_INDI:
			{
				if((m_bZoom) && (m_ZoomCnt == 1))
				{
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
					m_bZoom = FALSE;
					g_SendMessage_VIEW(RULER_ON,NULL);
				}
				else if(m_Arr.GetSize() > 0)
					m_bIsDone = TRUE;
				else
		 			g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
			}break;
			case SEL_MODE_COLOR:
			{
				m_iLBtnCount = 0;
				m_bZoom = FALSE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}break;
			case SEL_MODE_CHAIN:
			{
					m_bIsDone = TRUE;
			}break;
			case SEL_MODE_CHAIN_NEXT:  // chain 선택에서 두번째
			{
				m_pDArray->ChainSelect(&m_pt1st,NULL,m_pFind1st,NULL,&m_Arr);
				SetSelectMode(SEL_MODE_CHAIN);
			}break;
			case SEL_MODE_NEXTPCS:
			{
				m_bSel = FALSE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}break;
			case SEL_MODE_NEXT_NEXTPCS:
			{
//					DrawRuler(m_pt1st,m_ptCurrentCursor,TRUE);
	 			g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
			}break;
		}
	}
	return;
}


void CCreateSelectWire::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if((m_bZoom) && (m_ZoomCnt == 1))
	{
			g_SendMessage_VIEW(RULER_OFF,NULL);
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

bool CCreateSelectWire::SelectSingle(UINT nFlags, CPoint point)
{
	if((nFlags & MK_CONTROL) > 0) return false;
	bool rt=false;
	CDraw * pDraw;
	CDPoint pt;
	pt = point;
	pt = pt.Screen2Real(m_pView);
	pDraw =	FindItem(FIND_NEAR,point,m_ptPick,m_cnt,m_itemmask);
//	pDraw = m_pDArray->FindItem(FIND_NEAR,g_GetDrawItemMask(),m_pView,pt,ptPick,&m_Arrmulti);
	if(pDraw)
	{
		rt = true;
		if(m_iLBtnCount == 0)
			m_pFind1st = pDraw;
		else
			m_pFind2nd = pDraw;
		if(nFlags == MK_LBUTTON)
		{
			if(pDraw->GetSelected() == FALSE)
			{
				pDraw->SetSelected(TRUE);
				pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				Add_RemoveAtArr(&m_Arr,pDraw);
			}
		}
		else if(((nFlags & MK_SHIFT) > 0) && ((nFlags & MK_CONTROL) > 0))
		{
			if(pDraw->GetSelected() == TRUE)
			{
				pDraw->SetSelected(FALSE);
				pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				Add_RemoveAtArr(&m_Arr,pDraw);
			}
		}
		else if((nFlags & MK_SHIFT) > 0)
		{
				BOOL bChain = FALSE;
				m_pDArray->ChainSelectAll(2,NULL,NULL,m_pFind1st,m_pSel,&m_Arr,bChain);
				return rt;
		}
	}
	else if((m_cnt == -2) || (m_cnt == -3))
	{
		rt = true;
	}
	return rt;
}

void CCreateSelectWire::SetFinishSelect(BOOL rt)
{
	m_bIsDone = rt;
	if(rt == FALSE)
		m_iLBtnCount = 0;
}

void CCreateSelectWire::SelectZoom(UINT nFlags, CPoint point)
{
		if(m_ZoomCnt == 0)
		{
				m_ZoomCnt ++;
				m_pt1st = point;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
				DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
				::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
				SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_22);
//				g_SendMessageGL_VIEW(RULER_ON,NULL);
		}
		else if((m_bZoom) && (m_ZoomCnt == 1))
		{
			CPtrList	Arr;
			m_bZoom = FALSE;
			m_ZoomCnt = 0;
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,&Arr);
//			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,NULL);
			if(GetSelectMode() == SEL_MODE_COLOR)
			{
				POSITION pos,posDel;
				pos = Arr.GetHeadPosition();
				CDraw * pDraw;
				int cnt = m_color.GetCount();
				int color;
				bool bSel;
				while (pos != NULL)
				{
					posDel = pos;
					pDraw = (CDraw*)Arr.GetNext(pos);
					bSel = false;
					for(int i=0; i < cnt; i++)
					{
						color = (int)m_color.GetAt(i);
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
					m_Arr.AddTail(pDraw);
				}
			}
//			m_pDArray->Render(GLWIREFRAME);
//			RedrawArray();EMT_REDRAW
		g_SendMessage_VIEW(EMT_REDRAW,NULL);
		g_SendMessage_VIEW(RULER_ON,NULL);
	}
}

void CCreateSelectWire::SendMessageSelCount()
{
		CString str,str1;
		str1.LoadString(g_hInstanceWire,IDS_MESSAGE_CL_126);
		str.Format(str1,m_Arr.GetSize(),m_cntSel);
		SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

BOOL CCreateSelectWire::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) 
		return FALSE;
	if(m_iLBtnCount == 0)
	{
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
	}
	return TRUE;
}

