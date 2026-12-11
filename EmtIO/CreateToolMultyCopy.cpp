#include "StdAfx.h"
#include "../interface/vc/messagedef.h"

#include "CreateToolMultyCopy.h"
#include "../mydraw/rapid2linedlg.h"
#include "WaterJetArray.h"


CCreateToolMultyCopy::CCreateToolMultyCopy(void)
{
}

CCreateToolMultyCopy::CCreateToolMultyCopy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	CString str= _T("**CCreateToolMultyCopy-Start");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_nCutMode = mode;
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	InitSetCreateMessage();
	m_pFind1st = NULL;
}

CCreateToolMultyCopy::~CCreateToolMultyCopy(void)
{
	if(m_pFind1st)
	{
		m_pFind1st->ClearSelect();
		m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CCreateToolCopy-End");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
}

void CCreateToolMultyCopy::InitSetCreateMessage()
{
	CString str;
	m_pGroup = NULL;
	m_noSelGrp = 0;
	m_ZoomCnt = 0;
	m_iLBtnCount = 0;
	m_bDel = FALSE;
	switch(m_nCutMode)
	{
		case MULTI_COPY:
		{
			str = _T("**Copy-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_118);
			SetCreateMessage(1,IDS_MESSAGE_149);
			SetCreateMessage(2,IDS_MESSAGE_23);
			SetCreateMessage(3,IDS_MESSAGE_24);
			SetCreateMessage(4,IDS_MESSAGE_59);
			SetCreateMessage(5,IDS_MESSAGE_103);
			SetCreateMessage(6,IDS_MESSAGE_104);
			SetCreateMessage(7,IDS_MESSAGE_105);
			SetCreateMessage(8,IDS_MESSAGE_106);
			SetCreateMessage(9,IDS_MESSAGE_107);
			m_nMsg = IDS_MESSAGE_118;
		}break;
		case MULTI_ARRAY_POLAR:
		{
			str = _T("**Array-Polar-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_118);
			SetCreateMessage(1,IDS_MESSAGE_149);
			SetCreateMessage(2,IDS_MESSAGE_2);
			SetCreateMessage(3,IDS_MESSAGE_31);
		}break;
		case MULTI_ARRAY:
		{
			str = _T("**Array-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_118);
			SetCreateMessage(1,IDS_MESSAGE_149);
			SetCreateMessage(2,IDS_MESSAGE_29);
			SetCreateMessage(3,IDS_MESSAGE_30);
		}break;
		case BOX_ARRAY:
		{
			str = _T("**Box-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_118);
			SetCreateMessage(1,IDS_MESSAGE_149);
			SetCreateMessage(2,IDS_MESSAGE_29);
			SetCreateMessage(3,IDS_MESSAGE_30);
		}break;
		case MULTI_ROTATE:
		{
			str = _T("**Rotate-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_118);
			SetCreateMessage(1,IDS_MESSAGE_149);
			SetCreateMessage(2,IDS_MESSAGE_2);
			SetCreateMessage(3,IDS_MESSAGE_12);
			SetCreateMessage(4,IDS_MESSAGE_27);
		}break;
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateToolMultyCopy::OnLButtonDown(UINT nFlags, CPoint point)
{
 	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
 	switch(m_iLBtnCount)
	{
		case 0:
			Select(nFlags,point); 
			m_iLBtnCount++;
			break;
		case 1:
		{
			Select(nFlags,point); 
			if(m_nCutMode == BOX_ARRAY)
			{
				if((nFlags & MK_SHIFT) > 0)
				{
					CDraw * pDraw;
					pDraw =	FindItem(FIND_NEAR,point,ptPick,m_cnt,m_itemmask);
					if(pDraw->GetSelected() == TRUE)
					{
						pDraw->SetSelected(FALSE);
						pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
						Add_RemoveAtArr(&m_Arr,pDraw);
					}
					m_ZoomCnt = 0;
				}
				else
				{
					m_pDArray->FindItemRect(m_pView,m_pt1st,ptReal,m_itemmask,nFlags,&m_Arr);
					RedrawArray();
				}
			}
//			m_iLBtnCount = 0;
		}break;
		case 2:
		{
			int snap,cnt;
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = m_pView->snap;
			CDraw * pDraw=NULL;
			pDraw =	FindItem(snap,point,ptPick,cnt,g_GetDrawItemMask());
			ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			if(cnt >= 0)
			{
				m_pt1st = ptPick;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
		}break;
		case 3:
		{
			int snap,cnt;
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = m_pView->snap;
			CDraw * pDraw=NULL;


			pDraw =	FindItem(snap,point,ptPick,cnt,g_GetDrawItemMask());
			ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			if(cnt >= 0)
			{
				Add(ptPick,m_pt1st);
			}
		}break;
		case 4:
		{
			if(m_nCutMode == MULTI_ROTATE)
			{
					m_bDel = FALSE;
					Add(m_pt1st,m_pt2nd);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
}


void CCreateToolMultyCopy::Add(CDPoint pt1,CDPoint pt2)
{
	switch(m_nCutMode)
	{
		case MULTI_ROTATE:
			Rotate(&m_ListGroup,pt1,pt2.x);
		break;
		case MULTI_COPY:
			Copy(&m_ListGroup,pt1.x-pt2.x,pt1.y-pt2.y);
		break;
		case MULTI_ARRAY_POLAR:
		{
			Array_Polar(&m_ListGroup,&m_Arr,pt1,(int)pt2.x,pt2.y);
		}break;
		case MULTI_ARRAY:
		case BOX_ARRAY:
		{
			Array(&m_ListGroup,&m_Arr,(int)pt2.x,pt2.y,(int)pt1.x,pt1.y);
		}break;
	}
}
void CCreateToolMultyCopy::OnRButtonDown(UINT nFlags, CPoint point)
{
 	switch(m_iLBtnCount)
	{
		case 0:
		case 2:
		case 3:
			{
				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			}break;
		case 4:
			{
				if(m_nCutMode == MULTI_ROTATE)
				{
					m_bDel = TRUE;
					Add(m_pt1st,m_pt2nd);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}break;
		case 1:
			if(m_ZoomCnt == 1)
			{
				DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
				g_SendMessageGL_VIEW(RULER_ON,NULL);
				m_ZoomCnt = 0;
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				if(m_nCutMode == BOX_ARRAY)
				{
					CWaterJetArray dlg(&m_ListGroup,&m_Arr);
					if(dlg.DoModal() == IDOK)
					{
						m_pt1st.x = dlg.m_noArr_x;
						m_pt1st.y = dlg.m_width;
						m_pt2nd.x = dlg.m_noArr_y;
						m_pt2nd.y = dlg.m_height;
						Add(m_pt2nd,m_pt1st);
					}
				}
				else
				{
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
		break;
	}
}

BOOL CCreateToolMultyCopy::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_GROUP);
		return FALSE;
	}

	switch(m_nCutMode)
	{
		case MULTI_ROTATE:
		{
			if(m_iLBtnCount == 2)
			{
				if(IsNumeric_XY(str,m_pt1st.x,m_pt1st.y,TRUE))
				{
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				}
			}
			else if(m_iLBtnCount == 3)
			{
				if(IsNumeric_XY(str,m_pt2nd.x,m_pt2nd.y,FALSE))
				{
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				}
			}
			else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
		}break;
		case MULTI_ARRAY_POLAR:
		{
			if(m_iLBtnCount == 2)
			{
				if(IsNumeric_XY(str,m_pt1st.x,m_pt1st.y,TRUE))
				{
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				}
			}
			else if(m_iLBtnCount == 3)
			{
				if(IsNumeric_XY(str,m_pt2nd.x,m_pt2nd.y,FALSE))
				{
					Add(m_pt1st,m_pt2nd);
				}
			}
		}break;
		case MULTI_COPY:
		{
			if(m_iLBtnCount == 2)
			{
				if(IsNumeric_XY(str,m_pt1st.x,m_pt1st.y,TRUE))
				{
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				}
			}
			else if(m_iLBtnCount == 3)
			{
				if(IsNumeric_XY(str,m_pt2nd.x,m_pt2nd.y,TRUE))
				{
					m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					Add(m_pt2nd,m_pt1st);
				}
			}
		}	break;
		case MULTI_ARRAY:
		{
			if(m_iLBtnCount == 2)
			{
				if(IsNumeric_XY(str,m_pt1st.x,m_pt1st.y,FALSE))
				{
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				}
			}
			else if(m_iLBtnCount == 3)
			{
				if(IsNumeric_XY(str,m_pt2nd.x,m_pt2nd.y,FALSE))
				{
					m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
					Add(m_pt2nd,m_pt1st);
				}
			}
		}break;
	}
	return TRUE;
}

void CCreateToolMultyCopy::Rotate(CPtrList	* pListGroup,CDPoint ptCen,double ang)
{
	CCl_Group * pAdd, * pNew;
	POSITION pos;
	pos = pListGroup->GetHeadPosition();
	ang = g_d2r(ang);
/*
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);

	glPushMatrix();
  glDrawBuffer(GL_FRONT);
*/
	while (pos != NULL)
	{
		pAdd = (CCl_Group*)pListGroup->GetNext(pos);
		if(m_bDel == TRUE)
		{
			pAdd->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_HIDDEN);
			pAdd->SetSelected(false);
			pAdd->Remove_CallList(TRUE);
			pAdd->Rotate(ptCen.x,ptCen.y,ang,TRUE);
			pAdd->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_NORMAL);
		}
		else
		{
			pNew = new CCl_Group(pAdd,NULL);
			pNew->Rotate(ptCen.x,ptCen.y,ang,TRUE);
			pAdd->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_NORMAL);
			m_pDArray->GetAtCL(GetLayer())->Add(pNew);
		}
	}
/*	glFlush();

	// restore all the drawing modes
	glDrawBuffer(GL_BACK);
	glPopMatrix();

	wglMakeCurrent(oldhDC, oldhglRC);
*/
}

void CCreateToolMultyCopy::Copy(CPtrList	* pListGroup,double mx,double my)
{
	CCl_Group * pAdd, * pNew;
	POSITION pos;
	pos = pListGroup->GetHeadPosition();
	while (pos != NULL)
	{
		pAdd = (CCl_Group*)pListGroup->GetNext(pos);
		pNew = new CCl_Group(pAdd,NULL);
		pNew->Move(mx,my,TRUE);
		pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
		m_pDArray->GetAtCL(GetLayer())->Add(pNew);
	}
}

void CCreateToolMultyCopy::Array_Polar(CPtrList	* pListGroup,CPtrList	* pListDraw,CDPoint ptCen,int cnt,double ang)
{
	CCl_Group * pAdd, * pNew;
	m_iLBtnCount = 0;
	POSITION pos;
	double angInc = 0;
	ang = ang * PI / 180.;
/*  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
  glDrawBuffer(GL_BACK);
*/	for(int i=1; i < cnt; i++)
	{
		angInc = ang * i;
		pos = pListGroup->GetHeadPosition();
		while (pos != NULL)
		{
			pAdd = (CCl_Group*)pListGroup->GetNext(pos);
			pNew = new CCl_Group(pAdd,NULL);
			pNew->Rotate(ptCen.x,ptCen.y,angInc,TRUE);
//			pNew->DisplaySub(2,m_pView,COLOR_NORMAL);
			pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
			m_pDArray->GetAtCL(GetLayer())->Add(pNew);
		}
	}
/*	glFlush();
	wglMakeCurrent(oldhDC, oldhglRC);
*/
}

void CCreateToolMultyCopy::Array(CPtrList	* pListGroup,CPtrList	* pListDraw,int cntx,double mx,int cnty,double my)
{
	CCl_Group * pAdd, * pNew;
	int nstart = 1;
	double bx,by;
	POSITION pos;
#ifdef _WATERJET
	CDraw * pDraw,* pDrawNew;
	for(int j=0; j < cntx; j++)
	{
		bx = j * mx;
		for(int i=nstart; i < cnty; i++)
		{
			pos = pListGroup->GetHeadPosition();
			while (pos != NULL)
			{
				by = i * my;
				pAdd = (CCl_Group*)pListGroup->GetNext(pos);
				pNew = new CCl_Group(pAdd,NULL);
				pNew->Move(bx,by,TRUE);
				pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
				m_pDArray->GetAtCL(GetLayer())->Add(pNew);
			}
			pos = pListDraw->GetHeadPosition();
			while (pos != NULL)
			{
				by = i * my;
				pDraw = (CDraw*)pListGroup->GetNext(pos);
				pDrawNew = pDraw->CreateEle();
				pDrawNew->Move(bx,by,TRUE);
				pDrawNew->MoveRect(bx,by,0);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDrawNew);
			}
			nstart = 0;
		}
		nstart = 0;
	}
#else
	for(int j=0; j < cnty; j++)
	{
		by = j * my;
		for(int i=nstart; i < cntx; i++)
		{
			pos = pListGroup->GetHeadPosition();
			while (pos != NULL)
			{
				bx = i * mx;
				pAdd = (CCl_Group*)pListGroup->GetNext(pos);
				pNew = new CCl_Group(pAdd,NULL);
				pNew->Move(bx,by,TRUE);
				pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
				m_pDArray->GetAtCL(GetLayer())->Add(pNew);
			}
			nstart = 0;
		}
		nstart = 0;
	}
#endif
}

/*
CCl_Group * CCreateToolMultyCopy::AddArray(short bAdd,CCl_Group * pGp)
{
	CCl_Group * pSel = NULL;
	int size = m_ptrArr->GetSize();
	switch(bAdd)
	{
		case 0: // 모두 지우고 pGp만 선택
		{
			for(int i = 0; i < size; i++)
			{
				pSel = (CCl_Group*)m_ptrArr->GetAt(i);
				pSel->UnSelected();
 				pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			}
			m_ptrArr->RemoveAll();
			pGp->SetSelected(true);
			pGp->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			m_ptrArr->Add(pGp);
		}break;
		case 1: // shift 키 무조건 추가
		{
			pSel = m_pGpFirst;
			m_pGpTail = pGp;
			while(pSel != m_pGpTail)
			{
				if(pSel->GetSelected() == false)
				{
					pSel->SetSelected(true);
					pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_ptrArr->Add(pSel);
				}
				pSel = pSel->m_pNext;
			}
			if(m_pGpTail->GetSelected() == false)
			{
				m_pGpTail->SetSelected(true);
				m_pGpTail->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_ptrArr->Add(m_pGpTail);
			}
			m_pGpFirst = NULL;
		}break;
	}
return pSel;
}



void CCreateToolMultyCopy::Add(UINT nFlags, CCl_Group * pSel)
{
	ASSERT(pSel);
	if(nFlags == MK_LBUTTON)
	{
		AddArray(0,pSel);
		m_pGpTail = NULL;
		m_pGpFirst = pSel;
	}
	else if((nFlags & MK_SHIFT) > 0)
	{
		if(((nFlags & MK_CONTROL) != 0) || (m_pGpFirst == NULL))
		{
			pSel->SetSelected(true);
			pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			m_ptrArr->Add(pSel);
			m_pGpFirst = pSel;
			return;
		}

		ASSERT(m_pList);
		int nStart,nEnd;
		nStart = m_pList->GetAtNo(m_pGpFirst);
		nEnd = m_pList->GetAtNo(pSel);
		if(nStart > nEnd)
		{
			CCl_Group * temp;
			temp = m_pGpFirst;
			m_pGpFirst = pSel;
			m_pGpTail = temp;
		}
		else
		{
			m_pGpTail = pSel;
		}
		AddArray(1,m_pGpTail);
	}
	else if((nFlags & MK_CONTROL) > 0)
	{
		int nArr = m_ptrArr->GetSize();
		if(nArr > 0)
		{
			for(int i = 0; i < nArr; i++)
			{
				CCl_Group * ptemp;
				ptemp = (CCl_Group*)m_ptrArr->GetAt(i);
				if(ptemp == pSel)
				{
					pSel->UnSelected();
					pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_ptrArr->RemoveAt(i);
					m_pGpFirst = NULL;
					return;
				}
			}
			m_ptrArr->Add(pSel);
		}
		else
				m_ptrArr->Add(pSel);
		pSel->SetSelected(true);
		pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pGpFirst = pSel;
	}
}


void CCreateToolMultyCopy::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 0)
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	else if(m_iLBtnCount == 1)
	{
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
	}
	else if((m_iLBtnCount == 2) || (m_iLBtnCount == 3))
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
		}
	}

}

*/
//////////////////////////////////////////////////////////////////////////////////
// 급속 이송을 직선으로 바꾼다
/////////////////////////////////////////////////////////////////////////////////
CRapid2Line::CRapid2Line(void)
{
}

CRapid2Line::CRapid2Line(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**CRapid2Line-Start");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_pDArray = pArr;
	m_pMainWnd = pMainWnd;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	SetCreateMessage(0,IDS_MESSAGE_0);
	SetCreateMessage(1,IDS_MESSAGE_263);
	SetCreateMessage(2,IDS_MESSAGE_264);
}

CRapid2Line::~CRapid2Line(void)
{
	CString str= _T("**CRapid2Line-End");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
}

bool CRapid2Line::LoadDlg()
{
	bool rt = true;
	m_pList = m_pDArray->GetAtCL(m_pView->layer);
	m_pGrp = m_pList->GetAt(0);
	if(m_pGrp == NULL)
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
			return false;
	}
		
	ASSERT(m_pGrp);
	int size = m_pGrp->m_pArrRapidPoint->GetSize();
	if(size > 0)
	{
		CCl_Ele * pEle;
		pEle = (CCl_Ele*)m_pGrp->m_pArrRapidPoint->GetAt(size-1);
		memcpy(m_ele.GetProperty(),pEle->GetProperty(),sizeof(CLSTYLE));
	}
	m_iLBtnCount = 0;
	CRapid2LineDlg dlg(&m_ele);
	if(dlg.DoModal() == IDOK)
	{
		m_ele.Str2Condition(NULL);
		m_bSel = dlg.m_bSelStart;
		if(m_bSel == FALSE)
		{
			m_pList->SetRepleaceRapidData(&m_ele);
			g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		}
		else
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
	}
	return rt;
}
void CRapid2Line::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			int snap;
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = m_pView->snap;
			CDPoint ptPick;
			CCl_Ele * pEle;
			m_pList = FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				if(m_pGroupSel[0] == NULL)
				{
					if(m_noSelGrp == 0)
					{
						m_noSelGrp = 0;
						m_pt1st = m_pList->GetLinkHomeStartPoint();
					}
	/*				else if(m_noSelGrp == 1)
					{
						m_noSelGrp = 1;
						m_pt1st = pEle->GetXYPoint();
					}
	*/
					else
					{
						pEle = m_pList->GetAtRapid(0);
						if(ptPick.Length(pEle->GetXYPoint(FALSE)) < ptPick.Length(pEle->GetXYPoint()))
						{
							m_noSelGrp = 1;
							m_pt1st = pEle->GetXYPoint(FALSE);
						}
						else
						{
							m_noSelGrp = 1;
							m_pt1st = pEle->GetXYPoint();
						}
					}
					m_iLBtnCount++;
				}
				else 	if(m_pGroupSel[0]->RemoveAtRapid(m_noSelGrp,ptPick))
				{
				}
			}
			else
			{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
			}

/*
			pDraw =	FindItem(snap,point,ptPick,cnt,g_GetDrawItemMask());
			if(cnt >= 0)
			{
				m_pt1st = ptPick;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
*/
		}break;
		case 1:
		{
			m_pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				m_pGroup = m_pGroupSel[0];
				m_iLBtnCount++;
				m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			CClLinkList * pList;
			pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				m_pGroupSel[0]->glBlinking(GetViewHDC(),GetViewHGLRC());
				if(m_pList == pList)
				{
					m_pGrp = m_pGroupSel[0];
					CCl_Group * pGrp = m_pGroup;
					while((pGrp != NULL) && (pGrp != m_pGrp))
					{
						pGrp = pGrp->m_pNext;
						if(pGrp == NULL)
						{
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_GROUP);
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
							return;
						}
					}
					m_pList->SetRepleaceRapidData(&m_ele,m_pGroup,m_pGrp,&m_pt1st);
					g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_GROUP);
				}
			}
		}break;
	}
}

void CRapid2Line::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
//			if(m_iLBtnCount == 1)
//				SetInput(NULL,NULL);
//			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

