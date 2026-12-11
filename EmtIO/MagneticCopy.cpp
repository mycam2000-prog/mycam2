#include "StdAfx.h"
#include "resource.h"
#include "LangApply.h"
#include "MagneticCopy.h"
#include "..\mydraw\drawlinkarray.h"

#define NO_LAYER 2

CMagneticCopy::CMagneticCopy(void)
{
}

CMagneticCopy::CMagneticCopy(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**CMagneticCopy-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pSelArrange = m_pDArray->GetAt(NO_LAYER);
	m_pView = m_pDArray->GetViewProperty();
	m_pDArray->ClearAllFlag();
	InitSet();
	Initial();
}

CMagneticCopy::~CMagneticCopy(void)
{
	CString str = _T("**CMagneticCopy-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if(m_pChoicePoly != NULL)
		DrawRuler(0,m_pt2nd,TRUE);
}
void CMagneticCopy::Initial()
{
	m_gap = LNG_ATTACH/m_pView->ZoomLevel;
	m_iLBtnCount = 0;
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	m_bAxis_One = FALSE;
	m_pBase = m_p1stMove = NULL;
	SetCreateMessage(0,IDS_MESSAGE_191);
	SetCreateMessage(1,IDS_MESSAGE_144);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}
void CMagneticCopy::SetCenterPoint()
{
	ASSERT(m_pChoicePoly);
	double x1,x2,y1,y2;
	x2 = -DBL_MAX;
	x1 = DBL_MAX;
	y2 = -DBL_MAX;
	y1 = DBL_MAX;

	x1 = __min(x1, m_pChoicePoly->GetRect()->left);
	x2 = __max(x2, m_pChoicePoly->GetRect()->right);
	y1 = __min(y1, m_pChoicePoly->GetRect()->bottom);
	y2 = __max(y2, m_pChoicePoly->GetRect()->top);

	m_lng_search = 100;
	m_ptCenCl.x = (x1 + x2) / 2;
	m_ptCenCl.y = (y1 + y2) / 2;
	m_ptLB.x = x1 - m_lng_search;
	m_ptLB.y = y1 - m_lng_search;
	m_ptRT.x = x2 + m_lng_search;
	m_ptRT.y = y2 + m_lng_search;
	m_lngx = fabs(x2-x1) / 2;
	m_lngy = fabs(y2-y1) / 2;
	g_Get_Matrix_identity();
}

bool CMagneticCopy::ReDraw(int mode)
{
//	m_pt2nd = m_ptCurrentCursor;
//	m_pt1st = m_pt2nd.Screen2Real(m_pView);
//	DrawRuler_Arrange();
	DrawRuler(0,m_pt2nd,TRUE);
	return true;
}

void CMagneticCopy::PrintAngleMessage(int mode)
{
	CString str,str1;
	switch(mode)
	{
		case 0:
		{
			str1 = EmtLoadString(IDS_MESSAGE_190);
			str.Format(str1,m_ang * 180 / PI);
		}break;
/*		case 1:
		{
			int tcnt = m_pSelLinkList->GetWaterTotalAmount();
			int cnt = m_pSelLinkList->GetWaterAmount();
			str1.LoadString(IDS_MESSAGE_178);
			str.Format(str1,tcnt,cnt);
		}break;
*/
	}
	g_SendMessageCommand(MSG_INFO,0,&str);
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CMagneticCopy::Rotate_F1()
{
	m_ang += PI_HARF;
	if(m_ang > (PI+PI)) m_ang -= (PI+PI);
	else if(m_ang < -(PI+PI)) m_ang += (PI+PI);
	Calculate_Matrix_Translate(m_pt2nd,PI_HARF,FALSE,FALSE);
}

void CMagneticCopy::Rotate_F2()
{
	CString str;
	m_Mirror_X ^= 1;
	Calculate_Matrix_Translate(m_pt2nd,0,TRUE,FALSE);
	str.Format(_T("X-Axis mirror %s"),m_Mirror_X ? _T("On") : _T("Off"));
	g_SendMessageCommand(MSG_INFO,0,&str);
}

void CMagneticCopy::Rotate_F3()
{
	CString str;
	m_Mirror_Y ^= 1;
	Calculate_Matrix_Translate(m_pt2nd,0,FALSE,TRUE);
	str.Format(_T("Y-Axis mirror %s"),m_Mirror_Y ? _T("On") : _T("Off"));
	g_SendMessageCommand(MSG_INFO,0,&str);
}


void CMagneticCopy::OnKeyDown(UINT nChar)
{
	switch(nChar)
	{
		case VK_F1:  
		{
			DrawRuler(0,m_pt2nd,TRUE);
			Rotate_F1();
			DrawRuler(0,m_pt2nd,TRUE);
			PrintAngleMessage(MSG_ROTATE);
		}break;
		case VK_F2:
		{
/*
			CString str;
			m_bAxis_One ^= 1;
			str.Format(_T("Follow only one element %s"),m_bAxis_One ? _T("On") : _T("Off"));
			g_SendMessageCommand(MSG_INFO,0,&str);
*/
			if((m_pBase == NULL) || (m_p1stMove == NULL)) return;
//			if(m_p1stMove->GetNext() == NULL) return;
#ifdef _DEBUG
//		m_p1stMove->GetPoint(FALSE).glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,128,0));
//		m_ptCenCl.glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(255,0,0));
#endif
			CDPoint ptOrg,ptOrgNext,ptBase,p1,p2;
			CDraw * pBase,* pMove,* pMoveNext;
			double a1,a2,a3,t1;
			double bs,be,ms,me;
			BOOL rt = FALSE;
			int no;
			pBase = m_pBase;
			pMove = m_p1stMove;
			pBase->IsPerpendicular(m_p1stMove,ptBase,t1,no);
			ptOrgNext = ptBase;
			ptOrg	= ptBase;

			if(no == NEARPOINT_CENTER)
			{
				if(m_p1stMove->GetPre() == NULL)
				{ // 처음 요소
					pMove = m_pChoicePoly->GetTail();
					pMoveNext = 	m_p1stMove->GetNext();
				}
				else if(m_p1stMove->GetNext() == NULL)
				{
					pMove = m_p1stMove->GetPre();
					pMoveNext = 	m_pChoicePoly->GetHead();
				}
				else
				{
					pMove = m_p1stMove->GetPre();
					pMoveNext = 	m_p1stMove->GetNext();
				}
//				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_181);
//				return;
			}
			else
			{
				if(pMove == m_pChoicePoly->GetHead())
				{
					if(ptOrg.Length(pMove->GetPoint()) < (ptOrg.Length(pMove->GetPoint(FALSE))))
					{
						pMoveNext = pMove;
						pMove = m_pChoicePoly->GetTail();
					}
					else
						pMoveNext = pMove->GetNext();
				}
				else
					pMoveNext = pMove->GetNext();
			}
			ptOrg = pMove->GetPoint(FALSE);
			ptOrgNext = pMoveNext->GetPoint();
	#ifdef _DEBUG
//					pMove->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//					ptOrg.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,255,0));
//					pMoveNext->glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,0,255));
//					ptOrgNext.glPlotEntity(g_GetHDC(), g_GetHGLRC(),g_GetVIEW(),RGB(0,0,255));
	#endif
			rt = TRUE;
			a3 = 0.;
			bs = ptBase.Angle(pBase->GetPoint());
			be = ptBase.Angle(pBase->GetPoint(FALSE));
			if((pMove->GetShapeType() == ENT_LINE) && (pMoveNext->GetShapeType() == ENT_LINE))
			{
				ms = ptOrg.Angle(pMove->GetPoint());
				me = ptOrgNext.Angle(pMoveNext->GetPoint(FALSE));
				a1 = GetAngleBetweenSmall(bs,ms,me);
				a2 = GetAngleBetweenSmall(be,ms,me);
				if(fabs(a1) < fabs(a2))
					a3 = a1; 
				else 
					a3 = a2;
			}
			else if(pMove->GetShapeType() == ENT_LINE)
			{
				ms = ptOrg.Angle(pMove->GetPoint());
				a1 = GetAngleBetweenSmall(bs,ms,ms);
				a2 = GetAngleBetweenSmall(be,ms,ms);
				if(fabs(a1) < fabs(a2))
					a3 = a1; 
				else 
					a3 = a2;
			}
			else if(pMoveNext->GetShapeType() == ENT_LINE)
			{
				me = ptOrgNext.Angle(pMoveNext->GetPoint(FALSE));
				a1 = GetAngleBetweenSmall(bs,me,me);
				a2 = GetAngleBetweenSmall(be,me,me);
				if(fabs(a1) < fabs(a2))
					a3 = a1; 
				else 
					a3 = a2;
			}
			else
				rt = FALSE;

			if(rt == TRUE)
			{
				DrawRuler(0,m_pt2nd,TRUE);
				Calculate_Matrix_Translate(m_pt2nd,a3,FALSE,FALSE);
				CDPoint ptCenMove = m_pChoicePoly->GetRectTranslate(p1,p2,m_lngx,m_lngy);
				m_lngx /= 2.;
				m_lngy /= 2.;
				DrawRuler(0,m_pt2nd,TRUE);
				m_ang += a3;
				PrintAngleMessage(0);
/*
				CString str;
				str.Format(_T("Rotated %0.3f"),a3*180/PI);
				g_SendMessageCommand(MSG_INFO,0,&str);
*/
			}
			else
			{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NONE_LINE);
			}
		}break;
		case VK_F5:  
		{
				DrawRuler(0,m_pt2nd,TRUE);
				Rotate_F2();
				DrawRuler(0,m_pt2nd,TRUE);
		}break;
		case VK_F6:  
		{				DrawRuler(0,m_pt2nd,TRUE);
				Rotate_F3();
				DrawRuler(0,m_pt2nd,TRUE);
		}break;
		case VK_F4:  
		{
/*			if(m_bAttach == TRUE)
			{
				DrawRuler(0,m_pt2nd,TRUE);
				Rotate_F4();
				DrawRuler(0,m_pt2nd,TRUE);
				PrintAngleMessage(MSG_ROTATE);
			}
*/
		}break;
	}
}

BOOL CMagneticCopy::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) > 0))
	{
		double ang;
		CDPoint ptl,ptr;
	//	m_pt2nd = m_ptCurrentCursor;
//		m_pt2nd = m_pt2nd.Screen2Real(m_pView);
		DrawRuler(0,m_pt2nd,TRUE);
		if(((nFlags & MK_CONTROL) > 0) && ((nFlags & MK_SHIFT) > 0))
		{
			ang = 0.1;
		}
		else if((nFlags & MK_SHIFT) > 0)
		{
			ang = 1.;
		}
		else if((nFlags & MK_CONTROL) > 0)
			ang = 10.;

		if(zDelta > 0)
			ang = PI / 180*ang;
		else
			ang = -PI / 180*ang;
		m_ang += ang;

		if(m_ang > (PI+PI)) m_ang -= (PI+PI);
		else if(m_ang < -(PI+PI)) m_ang += (PI+PI);

		Calculate_Matrix_Translate(m_pt2nd,ang,FALSE,FALSE);
		CDPoint ptCenMove = m_pChoicePoly->GetRectTranslate(ptl,ptr,m_lngx,m_lngy);
		m_lngx /= 2.;
		m_lngy /= 2.;
		DrawRuler(0,m_pt2nd,TRUE);
		PrintAngleMessage(0);
	}
	else
		m_gap = LNG_ATTACH/m_pView->ZoomLevel;

	return TRUE;
}

void CMagneticCopy::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	switch(m_iLBtnCount)
	{
		case 0:
		{
			CDraw * pDraw;
			CDPoint pt;
			pt = point;
			pt = pt.Screen2Real(m_pView);
			pDraw =	FindItem(FIND_NEAR,point,m_ptPick,m_cnt,MY_POLYLINE|MY_LWPOLYLINE);
			if(pDraw)
			{
				m_pChoicePoly = new CPolyLine();
				m_pChoicePoly->Duplicate(pDraw);
				SetCenterPoint();
				Calculate_Matrix_Translate(CDPoint(0,0),m_ang,m_Mirror_X,m_Mirror_Y);
				m_ptCenCl.x = m_ptCenCl.y = 0.;
				m_pChoicePoly->SetRect();
				DrawRuler(0,CDPoint(50,50),TRUE);
				FindThreadStart();
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			DrawRuler(0,m_pt2nd,TRUE);
			Add(m_pt2nd);
		}break;
	}
}
void CMagneticCopy::OnMouseMove(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;

	CDPoint ptNear;
	m_pt1st = point;
	m_pt1st = m_pt1st.Screen2Real(m_pView);
	m_pt2nd = m_pt1st;
//	Calculate_Matrix_Translate(m_pt2nd,0,FALSE,FALSE);
	DrawRuler(nFlags,m_pt2nd);
	if((m_bAttach == TRUE) && ((nFlags & MK_CONTROL) == 0))
	{
		MoveNear(nFlags,m_pt2nd);
	}
	else
		m_bAttachMove = FALSE;
	m_ptPrevious = m_ptLastCursor = point;
}

void CMagneticCopy::Add(CDPoint point)
{
	CDraw * pPoly,* pAdd;
	pPoly = m_pChoicePoly->GetHead();
	int color;
	color = m_pChoicePoly->GetColorNo(); 
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->m_pUndo->SaveUndo();
	while(pPoly)
	{
		switch(pPoly->GetShapeType())
		{
			case ENT_LINE:pAdd = new CLine();break;
			case ENT_ARC:pAdd = new CArc();break;
		}
		pAdd->Duplicate(pPoly);
		pAdd->SetLayer(NO_LAYER);
		pAdd->SetRect();
		pAdd->SetColor(color);
		pGrp->GetHead()->AddUndo(pAdd);
		m_pSelArrange->GetHead()->Add(pAdd);
		pPoly = pPoly->m_pNext;
	}
}

void CMagneticCopy::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}
void CMagneticCopy::DrawRuler(UINT nFlags, CDPoint point, BOOL reset)
{
	if(m_pChoicePoly == NULL) return;
	static CDPoint lastPivot(point);
	if(reset)
	{
		lastPivot = point;
	}
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
//	glColor3ub(128, 128, 128);

	double xx,yy;
	xx = lastPivot.x;
	yy = lastPivot.y;
	Calculate_Matrix_Translate(lastPivot,0,FALSE,FALSE);
	m_pChoicePoly->DisplayRuler(m_pView,RGB(0,128,0),lastPivot.x-m_ptCenCl.x,lastPivot.y-m_ptCenCl.y,1,1,0,m_ptCenCl.x,m_ptCenCl.y);
	if(!reset)
	{
		xx = point.x;
		yy = point.y;
		Calculate_Matrix_Translate(point,0,FALSE,FALSE);
		m_pChoicePoly->DisplayRuler(m_pView,RGB(0,128,0),point.x-m_ptCenCl.x,point.y-m_ptCenCl.y,1,1,0,m_ptCenCl.x,m_ptCenCl.y);
	}

//	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	wglMakeCurrent(hDC, hglRC);
	lastPivot = point;
}

BOOL CMagneticCopy::MoveNear(UINT nFlags,CDPoint point)
{
	static DOUBLELNG4 lng_news;
	static CDraw * pFind[4];
	static ELEMENT ele;
	BOOL rt = FALSE;
	BOOL attach = FALSE;
	int type_dir;
	double mx,my;
	memset(m_pFind,0,sizeof(m_pFind));
	lng_news.type = 0;
	lng_news.length[0] = 1.e10;
	lng_news.length[1] = 1.e10;
	lng_news.length[2] = 1.e10;
	lng_news.length[3] = 1.e10;
	memset(pFind,0,sizeof(pFind));

	m_pChoicePoly->SearchNear_Perpendicular_PolyLine_Follow(m_gap,&point,m_pSelArrange->GetHead(),lng_news,pFind);
	CDPoint ptm,pt1,pt2,ptp1,ptp2;
	if(pFind[0])
	{
		CDraw * pFollow[2];
		CDraw * pArray, * pMove;
		memset(pFollow,0,sizeof(pFollow));
		m_bAttachMove |= MoveFirstStep(lng_news.type,pFind[0],pFind[1],ptm,m_ptUcs,pFollow);
		m_pt2nd += ptm;
		Calculate_Matrix_Translate(m_pt2nd,0,FALSE,FALSE);
		ptm.x = ptm.y = 0.;
		DrawRuler(0,m_pt2nd);
		if((nFlags && MK_SHIFT) == TRUE)
			return m_bAttachMove;
	}
	if(pFind[0])
	{
		m_pBase = pFind[0];
		m_p1stMove = pFind[1];
		attach = m_pChoicePoly->Search_Nearest_Follow_Element(m_gap*1.5,m_pBase,m_p1stMove,m_pSelArrange->GetHead(),mx,my);
		if(attach == TRUE)
		{
			m_pt2nd.x += mx;
			m_pt2nd.y += my;
			DrawRuler(0,m_pt2nd);
		}
	}
	return m_bAttachMove | attach;
}

#if 0
BOOL CMagneticCopy::MoveNear(CDPoint point)
{
	static DOUBLELNG4 lng_news;
	static CDraw * pFind[4];
	static ELEMENT ele;
	BOOL rt = FALSE;
	BOOL attach = FALSE;
	int type,type_dir;
	double lng;
	memset(m_pFind,0,sizeof(m_pFind));
	CDraw * pBase,* p1stMove;
		CClLinkList * pListCur;
		lng_news.type = 0;
		lng_news.length[0] = 1.e10;
		lng_news.length[1] = 1.e10;
		lng_news.length[2] = 1.e10;
		lng_news.length[3] = 1.e10;
		memset(pFind,0,sizeof(pFind));

		m_pChoicePoly->SearchNear_Perpendicular_PolyLine_Follow(m_gap,&point,m_pSelArrange->GetHead(),lng_news,pFind);
		CDPoint ptm,pt1,pt2,ptp1,ptp2;
		if(pFind[0])
		{
			CDraw * pFollow[2];
			CDraw * pArray, * pMove;
			memset(pFollow,0,sizeof(pFollow));
			m_bAttachMove |= MoveFirstStep(lng_news.type,pFind[0],pFind[1],ptm,m_ptUcs,pFollow);
			m_pt2nd += ptm;
			Calculate_Matrix_Translate(m_pt2nd,0,FALSE,FALSE);
			ptm.x = ptm.y = 0.;
			DrawRuler(0,m_pt2nd);
			if(m_bAxis_One == TRUE)
				return m_bAttachMove;
			type = lng_news.type;
			lng_news.type = 0;
			lng_news.length[0] = 1.e10;
			lng_news.length[1] = 1.e10;
			lng_news.length[2] = 1.e10;
			lng_news.length[3] = 1.e10;
//			memset(pFind,0,sizeof(pFind));
			pFind[0]->IsPerpendicular(pFind[1],ptm,lng,type_dir);
			if((type_dir == NEARPOINT_CENTER) && (pFind[1]->GetShapeType() == ENT_LINE))
			{ // 직선이 이동하고 원
				pFind[2] = pFind[1];
				pFind[3] = pFind[0];
			}
			else
			{
				pFind[2] = pFind[0];
				pFind[3] = pFind[1];
			}
			pFind[0] = NULL;
			pFind[1] = NULL;

	TRACE(_T("1st time = %d\n"),lng_news.type);
		pBase = pFind[2];
		p1stMove = pFind[3];
		attach = m_pChoicePoly->SearchNear_Perpendicular_PolyLine_Follow(m_gap,&point,m_pSelArrange->GetHead(),lng_news,pFind);
	}
	m_bAttachMove |= attach;
	if(attach == TRUE)
	{
#ifdef _DEBUG
	if(pFind[0])
		pFind[0]->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,255,0));
	if(pFind[1])
		pFind[1]->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,0,255));
		pBase->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(128,0,0));
		p1stMove->glPlotEntity(m_hdcView, m_hglrc,m_pView,RGB(0,128,0));
#endif
		if(MoveFollowToOrigin(lng_news.type,pFind[0],pFind[1],pBase,p1stMove,ptm) == TRUE)
		{
			m_pt2nd += ptm;
			DrawRuler(0,m_pt2nd);
		}
	}
	return m_bAttachMove;
}
#endif
///////////////////////////////////////////////////////////////////////
////
////
//////////////////////////////////////////////////////////////////////
CMagneticVerify::CMagneticVerify(void)
{
}

CMagneticVerify::CMagneticVerify(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str = _T("**CMagneticVerify-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_pGroup = m_pDArray->GetAt(NO_LAYER)->GetHead();;
	m_pDArray->ClearAllFlag();
	InitSet();
	Exec();
	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
//	ReDraw();
}

CMagneticVerify::~CMagneticVerify(void)
{
	CDraw * pDraw;
	POSITION pos;
	pos = m_List.GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_List.GetNext(pos);
		pDraw->ClearSelect(TRUE);
	}

	CString str = _T("**CMagneticVerify-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CMagneticVerify::CheckCrossPoint(CDPoint * ip, CDraw * pCur,CDraw * pNext)
{
	BOOL rt,rt1;
	rt = pCur->IsPtCrossOn(*ip);
	rt1 = pNext->IsPtCrossOn(*ip);
	if(rt && rt1)
	{
		if(pCur->GetSelected() == FALSE)
		{
			pCur->SetSelected(TRUE);
			m_List.AddTail(pCur);
		}
		if(pNext->GetSelected() == FALSE)
		{
			pNext->SetSelected(TRUE);
			m_List.AddTail(pNext);
		}
	}
}

void CMagneticVerify::Exec()
{
	CDraw * pCur,* pNext;
	CDPoint pt,ip;
	ELEMENT ele;
	double lngc,lngn,lng;
	int no;
	int cnt = 0;
	pCur = m_pGroup->GetHead();
	if(pCur == NULL)
	{
		CString str;
		str = EmtLoadString(IDS_MESSAGE_147);
		g_SendMessageCommand(MSG_INFO,0,&str);
		MessageBeep((WORD)-1);
		return;
	}
	while(pCur->m_pNext)
	{
		lngc = pCur->GetLength();
		pNext = pCur->m_pNext;
		while(pNext)
		{
			no = pCur->Intersection(pNext,pt,ip,ele);
			if(no == 1)
			{
				if((pCur->GetShapeType() == ENT_LINE) && (pNext->GetShapeType() == ENT_LINE))
				{
					CheckCrossPoint(&ip,pCur,pNext);
				}
			}
			else if(no == 2)
			{
				CheckCrossPoint(&ele.Strp,pCur,pNext);
				CheckCrossPoint(&ele.Endp,pCur,pNext);
			}
			cnt++;
			pNext = pNext->m_pNext;
		}
		pCur = pCur->m_pNext;
	}
	CString str,str1;
	str1 = EmtLoadString(IDS_MESSAGE_245);
	str.Format(str1,m_List.GetCount());
	g_SendMessageCommand(MSG_INFO,0,&str);
}

bool CMagneticVerify::ReDraw(int mode)
{
	CDraw * pDraw;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

//	glEnable(GL_COLOR_LOGIC_OP);
//	glLogicOp(GL_COPY);
	POSITION pos;
	pos = m_List.GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_List.GetNext(pos);
		pDraw->DisplaySub(m_pView,RGB(255,0,0));
	}
	glFlush();
//	glDisable(GL_COLOR_LOGIC_OP);
	wglMakeCurrent(hDC, hglRC);
	return true;
}