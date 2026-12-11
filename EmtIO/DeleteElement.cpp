#include "StdAfx.h"
#include "DeleteElement.h"

#include "ChangeDrawPropertyDlg.h"
//#include "../mydraw/lwpolyline.h"
#include "../mydraw/polyline.h"
#include "../mydraw/Spline_NURBS.h"

#include "resource.h"

CDeleteElement::CDeleteElement(void)
{
}

CDeleteElement::CDeleteElement(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**DeleteElement-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
	FindThreadStart();
//	g_SetSnapMode(FALSE);
}


CDeleteElement::~CDeleteElement(void)
{
	CString str = _T("**DeleteElement-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CDeleteElement::Initial()
{
	g_pCreateDraw = this;
//	m_pDArray->ClearAllFlag();
	m_itemmask = g_GetDrawItemMask();

	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_23);
	SetCreateMessage(4,IDS_MESSAGE_24);
//	m_bRbutton_tool = BAR_SELECT;
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

BOOL CDeleteElement::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(str == NULL)
	{
		DoDel();
//		NextProcess(0);
	}
	else if(m_iLBtnCount == SEL_MODE_INDI)
	{
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			ExecSelectMode(SEL_MODE_WINDOW);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
	}
	return TRUE;
}

void CDeleteElement::OnRButtonDown(UINT nFlags, CPoint point)
{
	CCreateSelect::OnRButtonDown(nFlags,point);
	if(IsFinishSelect() == TRUE)
	{
		if(DoDel() == false)
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		else
		{
			SetFinishSelect(FALSE);
			g_SetSnapMode(FALSE);
		}
	}
	return;
}

bool CDeleteElement::DoDel()
{
	m_Arr.RemoveAll();
	bool rt = true;
	CDrawLinkProperty * pGrp,*pDelGroup;
	CDPoint ptPick;
	pGrp = m_pDArray->GetAt(1);
	pDelGroup = new CDrawLinkProperty();
	if(m_pDArray->RemoveSelectedAll(pDelGroup) == TRUE)
	{
		::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, 0);
		TRACE("size arr %d\n",pDelGroup->GetHead()->m_pArrDelete->GetSize());
		m_pDArray->m_pUndo->SaveUndoGroup(pDelGroup);
	}
	else
	{
		rt = false;
		delete pDelGroup;
	}

	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	m_pSel = NULL;
  m_pThreadEle = NULL;   // ★
	return rt;
}

///////////////////////////////////////////////////////////////////////
// 작업 영역 설정  View->On_Ini_Hide
// 선택된 영역을 0번 층으로 이동 시키고 Area 플래그 On
////////////////////////////////////////////////////////////////////////
CWorkArea::CWorkArea(void)
{
}

CWorkArea::CWorkArea(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CWorkArea-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
}


CWorkArea::~CWorkArea(void)
{
	CString str = _T("**CWorkArea-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CWorkArea::Initial()
{
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	if(m_pDArray->IsWorkArea() == TRUE)
		SetCreateMessage(0,IDS_MESSAGE_111);
	else
		SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_23);
	SetCreateMessage(4,IDS_MESSAGE_24);
//	m_bRbutton_tool = BAR_SELECT;
	m_bZoom = TRUE;
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

BOOL CWorkArea::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL)
	{
		if(m_Arr.GetSize() == 0)
		{
			m_pDArray->ReStoreWorkArea();
			m_pDArray->SetWorkArea(FALSE);
			m_pView->Viewable = FALSE;
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_ZOOM_EXT, (LPARAM)&m_ptLastCursor);
		}
		else
		{
			CDrawLinkProperty * pGrp;
			CDrawLinkGroup * pGrpAdd;
			POSITION pos;
			CDraw * pDraw;
			if(m_pDArray->IsWorkArea() == FALSE)
			{
 				pGrpAdd = m_pDArray->GetAt(0)->GetHead();
				pos = m_Arr.GetHeadPosition();
				while (pos != NULL)
				{
					pDraw = (CDraw*)m_Arr.GetAt(pos);
					pDraw->SetSelected(false);
					pGrp = m_pDArray->GetAt(pDraw->GetLayer());
					pGrp->GetHead()->Extract(pDraw);
					pGrpAdd->Add(pDraw);
					m_Arr.GetNext(pos);
				}  //while
			}
			else
			{
 				pGrpAdd = m_pDArray->GetAt(0,true)->GetHead();
				pDraw = pGrpAdd->m_pHead;
				m_Arr.RemoveAll();
				while (pDraw)
				{
					pDraw->SetSelected(pDraw->GetSelected() ^ 1);
					if(pDraw->GetSelected() == TRUE)
						m_Arr.AddTail(pDraw);
					pDraw = pDraw->m_pNext;
				}  //while
				pos = m_Arr.GetHeadPosition();
				while (pos != NULL)
				{
					pDraw = (CDraw*)m_Arr.GetAt(pos);
					pDraw->SetSelected(false);
					pGrpAdd->Extract(pDraw);
					pGrp = m_pDArray->GetAt(pDraw->GetLayer(),true);
					pGrp->GetHead()->Add(pDraw);
					m_Arr.GetNext(pos);
				}  //while
			}
			m_Arr.RemoveAll();
			m_pView->Viewable = TRUE;
			m_pDArray->SetWorkArea(TRUE);
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_ZOOM_EXT, (LPARAM)&m_ptLastCursor);
		}
	}
	else
	{
		if((str == NULL) || (wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////////////
// 
// 선택된 영역을 치수및 문자를 숨긴다
////////////////////////////////////////////////////////////////////////
CHiddenDimText::CHiddenDimText(void)
{
}

CHiddenDimText::CHiddenDimText(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	CString str = _T("**CHiddenDimText-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	Initial();
}


CHiddenDimText::~CHiddenDimText(void)
{
	m_pView->itemmask = m_maskOld;
	CString str = _T("**CHiddenDimText-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CHiddenDimText::Initial()
{
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	if(m_pDArray->IsWorkArea() == TRUE)
		SetCreateMessage(0,IDS_MESSAGE_111);
	else
		SetCreateMessage(0,IDS_MESSAGE_20);

//	m_bRbutton_tool = BAR_SELECT;
	m_maskOld = g_GetDrawItemMask();
	m_pView->itemmask = 0xffffff9f;
	m_itemmask = MY_DIM | MY_TEXT;
	m_bAll = false;
	SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_20);
}

BOOL CHiddenDimText::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL)
	{
		if(m_Arr.GetSize() > 0)
		{
			m_bAll = false;
			POSITION pos;
			pos = m_Arr.GetHeadPosition();
			CDraw * pDraw;
			while (pos != NULL)
			{
				pDraw = (CDraw*)m_Arr.GetNext(pos);
				pDraw->SetSelected(false);
				pDraw->SetVisible(2);
//				m_Arr.GetNext(pos);
			}  //while
			m_Arr.RemoveAll();
			::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, (LPARAM)&m_ptLastCursor);
		} 
		else
		{
// 			g_GetDrawItemMask() = m_OldMask;
			if(m_bAll == false)
			{
				m_bAll = true;
				m_pDArray->SetVisible();
				::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, (LPARAM)&m_ptLastCursor);
			}
		}
	} // count
	else
	{
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			ExecSelectMode(SEL_MODE_WINDOW);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_21);
		}
		else 
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	}
	return TRUE;
}

///////////////////////////////////////////////////////
// 요소를 PolyLine으로 생선한다.
/////////////////////////////////////////////////////
CCreatePolyEdit::CCreatePolyEdit(void)
{
	m_List.RemoveAll();
}

CCreatePolyEdit::CCreatePolyEdit(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateChamfer"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
//	m_itemmask = MY_LINE | MY_ARC | MY_POLYLINE | MY_SPLINE;
	Initial();
	m_pUndo = NULL;
	CString str = _T("**CCreatePolyEdit-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);

}


CCreatePolyEdit::~CCreatePolyEdit(void)
{
	m_List.RemoveAll();
	CString str = _T("**CCreatePolyEdit-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CCreatePolyEdit::Initial()
{
	m_List.RemoveAll();
	SetCreateMessage(0,IDS_MESSAGE_58);
	SetCreateMessage(1,IDS_MESSAGE_83);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	FindThreadStart(MY_ARC|MY_LINE);
//	ExecSelectMode(SEL_MODE_INDI);
}

void CCreatePolyEdit::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
 		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == SEL_MODE_CHAIN)
			{
				Do();
				Clear();
			}
			else if(m_bZoom)
			{
				m_bZoom = FALSE;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			}
			else
 				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
	::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SELECT);
	return;
}
void CCreatePolyEdit::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_pFind1st =	GetThreadEle();
	if(m_pFind1st)
	{
		BOOL bChain = FALSE;
		CDPoint pt1,pt2;
		pt1 = m_pFind1st->GetPoint(TRUE);
		pt2 = m_pFind1st->GetPoint(FALSE);
		if(m_ptPick.Length(pt2) < m_ptPick.Length(pt1))
			m_pFind1st->SwapData();
		g_pDArray->ChainSelectAll(2,NULL,NULL,m_pFind1st,m_pSel,&m_List,bChain);

		Do();
		Clear();
	}
	return;
}

bool CCreatePolyEdit::Escape(int mode)
{
	bool rt=false;
//	RemoveRuler();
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
					m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_pFind1st = NULL;
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			rt = true;
		}
	}
	else rt = true;
	return rt;
}

/*
void CCreatePolyEdit::Do()
{
	bool rt = 0;
	CDraw * pDraw,* pPreDraw;
	CDraw * pPoly;
	CDPoint ptOld,ptHead;
	m_pUndo = m_pDArray->m_pUndo->SaveUndo();
	POSITION pos;
	pos = m_List.GetHeadPosition();
	pPreDraw = (CDraw*)m_List.GetHead();

	pPreDraw->ClearSelect();
	if(pPreDraw->Extract() == false)
	{
		m_pDArray->GetAt(pPreDraw->GetLayer())->GetHead()->Extract(pPreDraw);
	}
	m_pUndo->GetHead()->AddUndoDelete(pPreDraw);
	ptHead = pPreDraw->GetPoint();
	pPoly = new CLWPolyLine(pPreDraw);
	ptOld = pPreDraw->GetPoint(FALSE);
	int size = m_List.GetCount();
	m_List.GetNext(pos);
	while (pos != NULL)
	{
		pDraw = (CDraw*)m_List.GetNext(pos);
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
	pPoly->SetColor(GetColor());
	pPoly->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pPoly->GetColorRGB());
	pPoly->glDefineBlinked(GetViewHDC(),GetViewHGLRC());

	m_pDArray->GetAt(pPoly->GetLayer())->GetHead()->Add(pPoly);
	m_pUndo->GetHead()->AddUndo(pPoly);
	::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, 0);
	m_List.RemoveAll();
}
*/

void CCreatePolyEdit::Do()
{
	bool rt = 0;
	CDraw * pDraw,* pNew;
	CDraw * pPoly;
	pPoly = new CPolyLine(m_pView);
	m_pUndo = m_pDArray->m_pUndo->SaveUndo();
	POSITION pos;
	pos = m_List.GetHeadPosition();
	pDraw = (CDraw*)m_List.GetHead();
	int size = m_List.GetCount();
	while (pos != NULL)
	{
		pDraw = (CDraw*)m_List.GetNext(pos);
		pDraw->ClearSelect();
		if(pDraw->Extract() == false)
		{
			m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
		}
		pNew = pDraw->CreateEle();
		((CPolyLine*)pPoly)->AddVertex(pNew);
		m_pUndo->GetHead()->AddUndoDelete(pDraw);
	}
	((CPolyLine*)pPoly)->Adjust(m_pt1st);
	pPoly->SetRect();

	pPoly->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pPoly->GetColorRGB());
	pPoly->glDefineBlinked(GetViewHDC(),GetViewHGLRC());

	m_pDArray->GetAt(pPoly->GetLayer())->GetHead()->Add(pPoly);
	m_pUndo->GetHead()->AddUndo(pPoly);
	::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, 0);
	m_List.RemoveAll();
}
