#include "StdAfx.h"
//#include "..\mydraw\drawlinkarray.h"
//#include "..\mydraw\cl_group.h"
#include "..\mydraw\cllinklist.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\ellipse.h"
#include "..\mydraw\polyline.h"
//#include "GlueDlg.h"

#include "Edit_Explode.h"

#include "resource.h"

CEdit_Explode::CEdit_Explode(void)
{
	Initial();
}

CEdit_Explode::CEdit_Explode(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	Initial();
	FindThreadStart(MY_POLYLINE | MY_LWPOLYLINE | MY_ELLIPSE | MY_INSERT | MY_SPLINE | MY_PATTERN);
}

CEdit_Explode::~CEdit_Explode(void)
{
	if(m_ZoomCnt == 1)
		DrawScaleRect(0,m_ptPreviouPoint,m_ptCurrentCursor,TRUE); //ZOOM_RECT//

	RemoveAll_PointData(&m_Arr);
	m_pFind1st = NULL;
	CString str= _T("**Explode-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CEdit_Explode::Initial()
{
	CString str= _T("**Explode-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->ClearAllFlag();
	m_itemmask = MY_POLYLINE | MY_LWPOLYLINE | MY_ELLIPSE | MY_INSERT | MY_SPLINE | MY_PATTERN;
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_44);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CEdit_Explode::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnRButtonDown(nFlags,point);

	if(IsFinishSelect() == TRUE)
	{
		if(m_Arr.GetCount() > 0) 
			DoExplode();
 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
	return;
}

void CEdit_Explode::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnLButtonDown(nFlags,point);
}

void CEdit_Explode::DoExplode()
{
	int cnt;
	CDrawLinkProperty * pGrp,*pDelGroup,* pGrpAdd;
	CDPoint ptPick;
	CDraw * pEle,* pExplode;
	pGrp = m_pDArray->GetAtNo(0);
	pDelGroup = new CDrawLinkProperty();
	pGrpAdd = new CDrawLinkProperty();
//	pDelGroup = m_pDArray->m_pUndo->SaveUndo();
	cnt = 0;
	while(pGrp)
	{
		if(pGrp->IsDraw() && pGrp->IsSelected())
		{
			pEle = pGrp->GetHead()->GetHead();
			while(pEle)
			{
				if(pEle->GetSelected())
				{  // 다음 요소가 선택 되었다. 
					pExplode = pEle;
					pEle = pEle->m_pNext;
					pGrp->GetHead()->Extract(pExplode);
					pExplode->SetSelected(false);
					pExplode->Explode(pGrpAdd->GetHead(),pDelGroup->GetHead());
					pDelGroup->GetHead()->AddUndoDelete(pExplode);
				}
				else
				{
					pEle = pEle->m_pNext;
				}
			}
			ExplodeElementDraw(GetViewHDC(),GetViewHGLRC(),pGrpAdd->GetHead());
			pGrp->GetHead()->AddGroup(cnt,pGrpAdd->GetHead());
		}
		cnt++;
		pGrp = pGrp->m_pNext;
	}

	if(pDelGroup->GetHead()->m_pArrDelete->GetSize() > 0)
	{
		TRACE("size arr %d\n",pDelGroup->GetHead()->m_pArrDelete->GetSize());
		m_pDArray->m_pUndo->SaveUndoGroup(pDelGroup);
	}
	else
	{
		delete pDelGroup;
		pDelGroup = NULL;
	}

	delete pGrpAdd;
	m_Arr.RemoveAll();
	::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, 0);
	SendMessageCommand(MSG_DONE,-1);
}

#if 0
void CEdit_Explode::DoExplode()
{
	int cnt;
	CDrawLinkProperty * pGrp,*pDelGroup,* pGrpAdd;
	CDPoint ptPick;
	CDraw * pEle,* pExplode;
	pGrp = m_pDArray->GetAtNo(0);
	pDelGroup = new CDrawLinkProperty();
	pGrpAdd = new CDrawLinkProperty();
//	pDelGroup = m_pDArray->m_pUndo->SaveUndo();
	cnt = 0;
	while(pGrp)
	{
		if(pGrp->IsDraw() && pGrp->IsSelected())
		{
			pEle = pGrp->GetHead()->GetHead();
			while(pEle)
			{
				if(pEle->GetSelected())
				{  // 다음 요소가 선택 되었다. 
					pExplode = pEle;
					pEle = pEle->m_pNext;
					pGrp->GetHead()->Extract(pExplode);
					pExplode->SetSelected(false);
					pExplode->Explode(pGrpAdd->GetHead(),pDelGroup->GetHead());
					pDelGroup->GetHead()->AddUndoDelete(pExplode);
				}
				else
				{
					pEle = pEle->m_pNext;
				}
			}
			ExplodeElementDraw(GetViewHDC(),GetViewHGLRC(),pGrpAdd->GetHead());
			pGrp->GetHead()->AddGroup(cnt,pGrpAdd->GetHead());
		}
		cnt++;
		pGrp = pGrp->m_pNext;
	}

	if(pDelGroup->GetHead()->m_pArrDelete->GetSize() > 0)
	{
		TRACE("size arr %d\n",pDelGroup->GetHead()->m_pArrDelete->GetSize());
		m_pDArray->m_pUndo->SaveUndo(pDelGroup);
	}
	else
	{
		delete pDelGroup;
		pDelGroup = NULL;
	}

	delete pGrpAdd;
	m_Arr.RemoveAll();
	::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, 0);
	SendMessageCommand(MSG_DONE,-1);
}
#endif

void CEdit_Explode::ExplodeElementDraw(HDC hdc, HGLRC hRC,CDrawLinkGroup * pGrp)
{
	CDraw * pDraw;
	pDraw = pGrp->GetAt(0);
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_BACK);
	while(pDraw)
	{
		pDraw->SetSelected(FALSE);
		pDraw->Display(m_pView,pDraw->GetColorRGB(),pDraw->GetLineType());
		pDraw = pDraw->m_pNext;
	}

//	glFlush();
//	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

BOOL CEdit_Explode::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 0)
	{
		if(str == NULL)
		{
			int cnt = m_Arr.GetCount();
			if(cnt > 0) DoExplode();
		}
		else if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////////
//// PolyLine2Circle
/////////////////////////////////////////////////////////////////////
CPolyLine2Circle::CPolyLine2Circle(void)
{
	Initial();
}

CPolyLine2Circle::CPolyLine2Circle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	m_itemmask = MY_POLYLINE | MY_ELLIPSE;
	Initial();
}

CPolyLine2Circle::~CPolyLine2Circle(void)
{
	if(m_ZoomCnt == 1)
		DrawScaleRect(0,m_ptPreviouPoint,m_ptCurrentCursor,TRUE); //ZOOM_RECT//

	RemoveAll_PointData(&m_Arr);
	m_pFind1st = NULL;
	CString str= _T("**CPolyLine2Circle-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CPolyLine2Circle::Initial()
{
	CString str= _T("**CPolyLine2Circle-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->ClearAllFlag();
	m_ZoomCnt = 0;
	m_bSel = TRUE;
	m_bIsDone = FALSE;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_44);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CPolyLine2Circle::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 0)
	{
		if(g_isRButton_Enter() == TRUE)
		{
			CDraw * pDraw=NULL;
			if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
			{
				if(m_bZoom == TRUE)
				{
					Escape(RT_ESC);
				}
				else
				{
					int cnt = m_Arr.GetCount();
					if(cnt > 0)
						Make();
					else
		 				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}
			}
			else
 				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
		else
			::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
	}
	else if(m_bIsDone)
	{
		int cnt = m_Arr.GetCount();
		if(cnt > 0) Make();
	}
	else
	{
		m_bSel = FALSE;
		m_iLBtnCount = 3;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	return;
}

void CPolyLine2Circle::OnLButtonDown(UINT nFlags, CPoint point)
{
	CCreateEditArray::OnLButtonDown(nFlags,point);
}

void CPolyLine2Circle::Make()
{
	int cnt;
	CDrawLinkProperty * pGrpAdd;
	CDPoint ptPick;
	CDraw * pEle,* pCir;
	pGrpAdd = new CDrawLinkProperty();
//	pDelGroup = m_pDArray->m_pUndo->SaveUndo();
	cnt = 0;
	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		pEle = (CDraw*)m_Arr.GetNext(pos);
		pEle->ClearSelect();
		switch(pEle->GetShapeType())
		{
			case ENT_POLYLINE:
			{
				pCir = ((CPolyLine*)pEle)->MakeCircle();
			}break;
			case ENT_ELLIPSE:
			{
				pCir = ((CEllipse*)pEle)->MakeCircle();
			}break;
		}
		if(pCir)
		{
			pCir->SetColor(m_pView->color);
			pCir->SetLayer(m_pView->layer);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pCir);
			pGrpAdd->GetHead()->AddUndo(pCir);
			cnt++;
		}
	}
	if(cnt > 0)
	{
		m_pDArray->m_pUndo->SaveUndoGroup(pGrpAdd);
	}
	else
		delete pGrpAdd;
	m_Arr.RemoveAll();
	::SendMessage(g_hwnd_Gl_View, WM_USER_RULER, EMT_REDRAW, 0);
	SendMessageCommand(MSG_DONE,-1);
}

void CPolyLine2Circle::ExplodeElementDraw(HDC hdc, HGLRC hRC,CDrawLinkGroup * pGrp)
{
	CDraw * pDraw;
	pDraw = pGrp->GetAt(0);
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_BACK);
	while(pDraw)
	{
		pDraw->Display(m_pView,pDraw->GetColorRGB(),pDraw->GetLineType());
		pDraw = pDraw->m_pNext;
	}

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

BOOL CPolyLine2Circle::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 0)
	{
		if(str == NULL)
		{
			int cnt = m_Arr.GetCount();
			if(cnt > 0) Make();
		}
		else if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
	}
	return TRUE;
}


// 12/12/24 dll에서 다이어로그 부르기
//AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	CLayerDlg dlg;
//	if(dlg.DoModal() == IDOK)
//	{
//	}
