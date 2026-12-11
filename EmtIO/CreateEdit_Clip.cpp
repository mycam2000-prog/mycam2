#include "StdAfx.h"
#include "CreateEdit_Clip.h"

#include "resource.h"

CCreate_Clip_Copy::CCreate_Clip_Copy(void)
{
	InitialCopy();
	SetType(_COPY);
	m_bSave = true;
}

CCreate_Clip_Copy::CCreate_Clip_Copy(int mode,bool bSave)
{
	SetType(mode);
	InitialCopy();
}

CCreate_Clip_Copy::CCreate_Clip_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr,CPtrList * pClipBoard)
//CCreate_Clip_Copy::CCreate_Clip_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave)
{
	CString str = _T("**CCreate_Clip_Copy-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	if(!pClipBoard) return;
	m_pClipList = pClipBoard;
//	m_bSave = bSave;
//	SetType(mode);
	InitSet();
	InitialCopy();
}


CCreate_Clip_Copy::~CCreate_Clip_Copy(void)
{
//	RemoveRuler();
	m_ptOld = m_ptCurrentCursor;
	m_ptOld = m_ptOld.Screen2Real(m_pView);
	m_ptOld -= m_pt1st;
	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
/*	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		m_pLast = (CDraw*)m_Arr.GetNext(pos);
		m_pLast->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pLast->GetColor());
	}
*/

	CString str = _T("**CCreate_Clip_Copy-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	DrawRuler(0,m_ptCurrentCursor);
}

void CCreate_Clip_Copy::InitialCopy()
{
	CString str = _T("**Edit_Copy-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	m_bCtrl = m_bCtrl_1st = true;
	m_dRotate = 0;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_23);
/*	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_23);
	SetCreateMessage(4,IDS_MESSAGE_24);
	SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_109);
*/
	//	m_bRbutton_tool = BAR_SELECT;
	m_ZoomCnt = 0;
	m_bSel = false;
	m_bIsDone = FALSE;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	m_ngenList = 0;
	g_SetSnapMode(FALSE);
	FindThreadStart();
}

void CCreate_Clip_Copy::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;

	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnLButtonDown(nFlags,point);
	else if(m_iLBtnCount == 1)
	{
		rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
		if(rt == PICK_OK)
		{
			DoCopy(ptPick);
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			return;			// PENDING/MULTI/FAIL -> 상태 유지
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	}
}

void CCreate_Clip_Copy::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
 		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_Arr.GetSize() == 0)
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			else
			{
				SetFinishSelect(TRUE);
				g_SetSnapMode(TRUE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}
	}
	return;
}

BOOL CCreate_Clip_Copy::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	if(m_iLBtnCount == 1)
	{
		double x,y;
		if(IsNumeric_XY(str,x,y,TRUE))
		{
			DoCopy(CDPoint(x,y));
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	return TRUE;
}

void CCreate_Clip_Copy::DoCopy(CDPoint ptCen)
{
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	CDraw * pDraw,* pNew;
	POSITION pos = m_Arr.GetHeadPosition();
	int cnt = 0;
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		pDraw->ClearSelect();
		pNew = pDraw->CreateEle();
		ASSERT(pNew);
		if(pNew->GetShapeType() == ENT_INSERT)
		{
			CDrawLinkGroup * pDelGroup = new CDrawLinkGroup();
			CDrawLinkGroup *pGrpAdd = new CDrawLinkGroup();
			pNew->Explode(pGrpAdd,pDelGroup);
			CDraw * pExp,* pHead;
			pHead = pGrpAdd->GetHead();
			while(pHead)
			{
				pExp = pHead;
				pHead = pHead->m_pNext;
				pExp->m_pPre = pExp->m_pNext = NULL;
				pExp->Move(-ptCen.x,-ptCen.y);
				pExp->MoveRect(-ptCen.x,-ptCen.y,0);
				m_pClipList->AddTail(pExp);
			}
			pGrpAdd->m_pHead = NULL;
			pDelGroup->m_pArr->RemoveAll();

			delete pDelGroup;
			delete pGrpAdd;
			delete pNew;
		}
		else if(pNew->GetShapeType() != ENT_DIMENSION)
		{
			pNew->Move(-ptCen.x,-ptCen.y);
			pNew->MoveRect(-ptCen.x,-ptCen.y,0);
			m_pClipList->AddTail(pNew);
		}
		cnt++;
	}
	glFlush();
	glDrawBuffer(GL_BACK);
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);
	CString str;
	str.Format(_T("Saved %d Elements in ClipBoard"),cnt);
	SendMessageCommand(MSG_INFO,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

///////////////////////////////////////////////////////////////////
///// Paste
//////////////////////////////////////////////////////////////////
CCreate_Clip_Paste::CCreate_Clip_Paste(void)
{
}

CCreate_Clip_Paste::CCreate_Clip_Paste(int mode,bool bSave)
{
}

CCreate_Clip_Paste::CCreate_Clip_Paste(CWnd * pMainWnd,CDrawLinkArray * pArr,CPtrList * pClipBoard)
//CCreate_Clip_Paste::CCreate_Clip_Paste(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave)
{
	//LogWrite(_T("CCreateEditArray"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_pClipList = pClipBoard;
	InitSet();
	InitialCopy();
	if((m_pClipList == NULL) || (m_pClipList->GetCount() == 0))
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTHING);
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
}


CCreate_Clip_Paste::~CCreate_Clip_Paste(void)
{
//	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);

	CString str = _T("**CCreate_Clip_Paste-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);

}

void CCreate_Clip_Paste::InitialCopy()
{
	CString str = _T("**CCreate_Clip_Paste-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	g_pCreateDraw = this;
	m_pDArray->ClearAllFlag();
	m_bCtrl = m_bCtrl_1st = true;
	m_dRotate = 0;
	SetCreateMessage(0,IDS_MESSAGE_20);
	SetCreateMessage(1,IDS_MESSAGE_21);
	SetCreateMessage(2,IDS_MESSAGE_22);
	SetCreateMessage(3,IDS_MESSAGE_23);
	SetCreateMessage(4,IDS_MESSAGE_24);
	SetCreateMessage(SEL_COLOR_MSG,IDS_MESSAGE_109);
//	m_bRbutton_tool = BAR_SELECT;
	m_ZoomCnt = 0;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	m_ngenList = 0;
	m_rect = GetRect();
	m_bfirst = true;
	FindThreadStart();
	g_SetSnapMode(TRUE);
}

void CCreate_Clip_Paste::OnRButtonDown(UINT nFlags, CPoint point)
{
	Escape();
	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}
void CCreate_Clip_Paste::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDPoint ptPick;
		CDraw*  pEnt = NULL;
		PICK_RESULT rt;
		rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
		if(rt != PICK_OK) return;			// PENDING/MULTI/FAIL -> 상태 유지
		DoCopy(ptPick);
/*
		CDraw * pDraw=NULL;
		CDPoint ptPick;
		pDraw =	FindItem(snap,point,ptPick,m_cnt,g_GetDrawItemMask());
		if(m_cnt >= 0)
			DoCopy(ptPick);
*/
	}
	return;
}

bool CCreate_Clip_Paste::ReDraw(int mode)
{
	CDPoint ptCen;
	ptCen = m_ptCurrentCursor;
	ptCen = ptCen.Screen2Real(m_pView);
	DrawRuler(ptCen,TRUE);
	return true;
}

bool CCreate_Clip_Paste::Escape(int mode)
{
	CDPoint ptCen;
	ptCen = m_ptCurrentCursor;
	ptCen = ptCen.Screen2Real(m_pView);
	DrawRuler(ptCen,TRUE);
	return false;
}

BOOL CCreate_Clip_Paste::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = TRUE;
	if(str != NULL)
	{
		double x,y;
		if(IsNumeric_XY(str,x,y,TRUE))
		{
			CDPoint pt;
			pt.x = x;pt.y=y;
			DoCopy(pt);
		}
	}
	else rt = FALSE;
	return rt;
}

REALRECT CCreate_Clip_Paste::GetRect()
{
	REALRECT rect;
	rect.bottom = rect.left = DBL_MAX;
	rect.right = rect.top = -DBL_MAX;
	CDraw * pDraw;
	POSITION pos = m_pClipList->GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_pClipList->GetNext(pos);
		rect.top = __max(rect.top, pDraw->GetRect()->top);
		rect.left = __min(rect.left, pDraw->GetRect()->left);
		rect.bottom = __min(rect.bottom, pDraw->GetRect()->bottom);
		rect.right = __max(rect.right, pDraw->GetRect()->right);
	}
	return rect;
}

void CCreate_Clip_Paste::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	CDPoint ptCen;
	ptCen = point;
	ptCen = ptCen.Screen2Real(m_pView);
	if(m_bfirst == true)
	{
		DrawRuler(ptCen,TRUE);
		m_bfirst = false;
	}
	else
		DrawRuler(ptCen);
}


void CCreate_Clip_Paste::Drawrect(COLORREF rgbcolor, double mx, double my)
{

	CDPoint ptlt,ptrb;
	ptlt = CDPoint(m_rect.left,m_rect.top);
	ptrb = CDPoint(m_rect.right,m_rect.bottom);
 glLineWidth(1);  
	glColor3ub(GetRValue(rgbcolor), GetGValue(rgbcolor), GetBValue(rgbcolor));
	glBegin(GL_LINE_STRIP);
		glVertex2d(ptlt.x + mx, ptlt.y + my);
		glVertex2d(ptrb.x + mx, ptlt.y + my);
		glVertex2d(ptrb.x + mx, ptrb.y + my);
		glVertex2d(ptlt.x + mx, ptrb.y + my);
		glVertex2d(ptlt.x + mx, ptlt.y + my);
   glEnd();
}


void CCreate_Clip_Paste::DrawRuler(CDPoint pivot ,BOOL reset)
{
	static CDPoint lastPivot(pivot);
	if(reset)
		lastPivot = pivot;

  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	Drawrect(RGB(128,128,128),lastPivot.x,lastPivot.y);
  if(!reset)
		Drawrect(RGB(128,128,128),pivot.x,pivot.y);

	glFlush();
	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();

	lastPivot = pivot;
}

void CCreate_Clip_Paste::DoCopy(CDPoint pt)
{
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
	glDrawBuffer(GL_FRONT);

	CDraw * pDraw,* pNew;
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();
	int layer = m_pView->layer;


	int cnt = 0;
	POSITION pos = m_pClipList->GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_pClipList->GetNext(pos);
		pDraw->ClearSelect();
		pNew = pDraw->CreateEle();
		pNew->SetLayer(layer);
		pNew->Move(pt);
		pNew->SetRect();
		pNew->Display(m_pView,pNew->GetColorRGB());
		m_pDArray->GetAt(layer)->GetHead()->Add(pNew);
		pGrp->GetHead()->AddUndo(pNew);
		cnt++;
	}
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	glFlush();
	glPopMatrix();
	wglMakeCurrent(oldhDC, oldhglRC);

	CString str;
	str.Format(_T("Saved %d Elements in ClipBoard"),cnt);
	SendMessageCommand(MSG_INFO,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

