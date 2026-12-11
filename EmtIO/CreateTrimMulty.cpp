#include "StdAfx.h"
#include "CreateTrimMulty.h"

#include "..\mydraw\arc.h"
#include "..\mydraw\circle.h"
#include "..\mydraw\line.h"
#include "..\mydraw\polyline.h"
#include "..\mydraw\lwpolyline.h"
#include "..\mydraw\spline_nurbs.h"
#include "resource.h"

CCreateTrimMulty::CCreateTrimMulty(void)
{
}

CCreateTrimMulty::CCreateTrimMulty(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateTrimMulty"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	SetType(mode);
	SetMessageNo(mode);
	m_bAll = FALSE;
	m_pFind2nd = NULL;
	m_pFind1st = NULL;
	SetSnapModeTemp(FALSE);
	FindThreadStart(MY_LINE|MY_ARC|MY_CIRCLE);
}

void CCreateTrimMulty::SetMessageNo(int mode)
{
	CString str;
	switch(mode)
	{
		case TRIM_OUT:
			SetCreateMessage(1,IDS_MESSAGE_42);
			str= _T("**CCreateTrimMulty-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		break;
		case TRIM_IN:
			SetCreateMessage(1,IDS_MESSAGE_43);
			str= _T("**CCreateTrimMulty-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		break;
	}
			SetCreateMessage(0,IDS_MESSAGE_186);
	SetCreateMessage(2,IDS_MESSAGE_51);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}


CCreateTrimMulty::~CCreateTrimMulty(void)
{
	CString str;
	str= _T("**CCreateTrimMulty-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateTrimMulty::SetType(int type)
{
	m_mode = type;
	switch(m_mode)
	{
		case TRIM_JOIN:
		case TRIM_COPY: 
		case TRIM_ONE: 
			m_mask = MY_LINE + MY_ARC; break;
		case TRIM_TWO: 
			m_mask = MY_LINE + MY_CIRCLE + MY_ARC; break;
		case TRIM_OUT:
		case TRIM_IN: 
			m_mask = SEL_ENT_TRIM;break;
	}
}

void CCreateTrimMulty::SelectZoomEntity(UINT nFlags, CPoint point,CPtrList * pList)
{
		if(m_ZoomCnt == 0)
		{
				m_ZoomCnt ++;
				m_pt1st = point;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
				DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
				::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
				SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_22);
//				g_SendMessageGL_VIEW(RULER_ON,NULL);
		}
		else if((m_bZoom) && (m_ZoomCnt == 1))
		{
			m_bZoom = FALSE;
			m_ZoomCnt = 0;
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
			m_pDArray->FindItemRectAll(m_pView,m_pt1st,m_pt2nd,MY_LINE|MY_ARC|MY_CIRCLE,nFlags,pList);
//			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,NULL);
//			SetSelectMode(SEL_MODE_INDI);

			if(GetSelectMode() == SEL_MODE_COLOR)
			{
				POSITION pos,posDel;
				pos = pList->GetHeadPosition();
				CDraw * pDraw;
				int cnt = m_Arrcolor.GetCount();
				int color;
				bool bSel;
				while (pos != NULL)
				{
					posDel = pos;
					pDraw = (CDraw*)pList->GetNext(pos);
					bSel = false;
					for(int i=0; i < cnt; i++)
					{
						color = (int)m_Arrcolor.GetAt(i);
						if(pDraw->GetColorNo() == color)
						{
							bSel = true;
							break;
						}
					}
					if(bSel == false)
					{
						pList->RemoveAt(posDel);
						pDraw->SetSelected(false);
					}	 
/*					if(pDraw->GetColorNo() != m_color)
					{
						m_Arr.RemoveAt(posDel);
						pDraw->SetSelected(false);
					}	 
*/
				}
			}
//			m_pDArray->Render(GLWIREFRAME);
//			RedrawArray();EMT_REDRAW
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
}


bool CCreateTrimMulty::SelectEntity(UINT nFlags, CPoint point,CPtrList * pList)
{
	if((nFlags & MK_CONTROL) > 0)
		return false;
	bool rt=false;
	CDraw * pDraw;
	CDPoint pt;
	pt = point;
	pt = pt.Screen2Real(m_pView);
	pDraw =	FindItem(FIND_NEAR,point,m_ptPick,m_cnt,MY_LINE|MY_CIRCLE|MY_ARC);
//	pDraw = m_pDArray->FindItem(FIND_NEAR,g_GetDrawItemMask(),m_pView,pt,ptPick,&m_Arrmulti);
	if(pDraw)
	{
		rt = true;
		pList->AddHead(pDraw);
	}
	else if((m_cnt == -2) || (m_cnt == -3))
	{
		rt = true;
	}
	return rt;
}

BOOL CCreateTrimMulty::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL)
	{
		if(m_iLBtnCount == 0)
		{
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
		else if(m_iLBtnCount == 1)
		{
			RemoveAll_Arr(&m_Arr);
			RemoveAll_Arr(&m_ArrTrim);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		}
			return TRUE;
	}
	else if(m_bZoom == FALSE)
	{
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
			return FALSE;
		}
	}
	return TRUE;
}

void CCreateTrimMulty::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	if(IsFinishSelect() == FALSE)
		CCreateSelect::OnLButtonDown(nFlags,point);
	else if(m_iLBtnCount == 1)
	{
		CDraw * pDraw;
		pDraw = GetThreadFind(m_pt2nd);
		if(pDraw)
		{
			DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
			m_ArrTrim.AddHead(pDraw);
			ProcessInput(0,m_pt2nd,NULL,FALSE);
			m_ArrTrim.RemoveAll();
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	}
}

void CCreateTrimMulty::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_Arr.GetCount() == 0)
				m_bAll = TRUE;
			else
				m_bAll = FALSE;
			SetFinishSelect(TRUE);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			m_pFind1st = m_pFind2nd = NULL;
			RemoveAll_Arr(&m_Arr);
			RemoveAll_Arr(&m_ArrTrim);
			m_ArrTrim.RemoveAll();
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}
bool CCreateTrimMulty::Escape(int mode)
{
	bool rt = false;
	if(mode == RT_ESC)
	{
		switch(m_iLBtnCount)
		{
			case 0:
			{
				RemoveAll_Arr(&m_Arr);
				m_pFind1st = m_pFind2nd = NULL;
				rt = false;
			}break;
			case 1:
			{
				RemoveAll_Arr(&m_Arr);
				RemoveAll_Arr(&m_ArrTrim);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				rt = true;
			}break;
		}
	}
	return rt;
}

void CCreateTrimMulty::ProcessInput_Zoom(CDPoint pt1,CDPoint pt2)
{
	if(m_ArrTrim.GetCount() == 0) return;
	CDPoint ptint,pt11,pt22;
	CDraw * pDraw;
	BOOL rt;
	CLine line[4];
	pt11 = CDPoint(pt2.x,pt1.y);
	pt22 = CDPoint(pt1.x,pt2.y);
	line[0].SetPoint(pt1,TRUE);
	line[0].SetPoint(pt11,FALSE);
	line[1].SetPoint(pt11);
	line[1].SetPoint(pt2,FALSE);
	line[2].SetPoint(pt2);
	line[2].SetPoint(pt22,FALSE);
	line[3].SetPoint(pt22);
	line[3].SetPoint(pt1,FALSE);
//	pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
	BOOL bSel;
	CDrawLinkProperty * pUndo;
	CDraw * pEle;
	switch(m_mode)
	{
		case TRIM_IN:
		case TRIM_OUT:
		{
			pUndo = new CDrawLinkProperty();
			POSITION pos = m_ArrTrim.GetHeadPosition();
			while (pos != NULL)
			{
				pDraw = (CDraw*)m_ArrTrim.GetNext(pos);
				for(int i=0; i< 4; i++)
				{
					rt = line[i].IntersectionBOth(pDraw,pt1,ptint);
					if(rt == TRUE)
						break;
				}
				bSel = pDraw->GetSelected();
				if(m_mode == TRIM_OUT)
					pEle = ProcessTrimOutMulti(pUndo,ptint,pDraw,FALSE);
				else if(TRIM_IN)
					pEle = ProcessTrimInMulti(pUndo,ptint,pDraw,FALSE);
				if(pEle)
				{
					if(bSel == TRUE)
					{
						pEle->SetSelected(TRUE);
						pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
						RemoveAtArr(&m_Arr,pDraw);
						m_Arr.AddTail(pEle);
					}
				}
			}
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			if(pUndo->GetHead()->GetUndoSize() > 0)
				m_pDArray->m_pUndo->SaveUndoGroup(pUndo);
			else
				delete pUndo;
		}break;
/*		case TRIM_IN:
		{
			POSITION pos = m_ArrTrim.GetHeadPosition();
			pDraw = (CDraw*)m_ArrTrim.GetNext(pos);
			ProcessTrimIn(0,ptint,pDraw,FALSE);
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
*/
	}
}

void CCreateTrimMulty::ProcessInput(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn,BOOL Rbtn)
{
	if(m_ArrTrim.GetCount() == 0) return;
	BOOL bSel;
	CDrawLinkProperty * pUndo;
	CDraw * pEle;
	pUndo = new CDrawLinkProperty();
	POSITION pos = m_ArrTrim.GetHeadPosition();
	pDraw = (CDraw*)m_ArrTrim.GetAt(pos);
	bSel = pDraw->GetSelected();
	if(m_mode == TRIM_OUT)
		pEle = ProcessTrimOutMulti(pUndo,pt,pDraw,bKeyIn);
	else
		pEle = ProcessTrimInMulti(pUndo,pt,pDraw,bKeyIn);
	if(pEle)
	{
		if(bSel == TRUE)
		{
			pEle->SetSelected(TRUE);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
			RemoveAtArr(&m_Arr,pDraw);
		}
	}
	else
	{
		pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
		if(bSel == TRUE)
		{
			Sleep(50);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
		}
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOINT);
	}
	if(pUndo->GetHead()->GetUndoSize() > 0)
		m_pDArray->m_pUndo->SaveUndoGroup(pUndo);
	else
		delete pUndo;
}

BOOL CCreateTrimMulty::SplitArc(double ba1, double ba2, double ta1, double ta2, double pa1)
{
 double bb,tt,pp,nta1,nta2;
 BOOL bsplit;
 if((fabs(ta1-ba1) < 0.0001) && (fabs(ta2-ba2) < 0.0001))
 {
	 ptTrim.x = ba1;
	 ptTrim.y = ba2;
	 return FALSE;
 }
 else if((fabs(ta2-ba1) < 0.0001) && (fabs(ta1-ba2) < 0.0001))
 {
	 ptTrim.x = ba1;
	 ptTrim.y = ba2;
	 return FALSE;
 }

	bb = g_angbt(ba1,ba2);
	tt = g_angbt(ta1,ta2);
	if(tt > PI)
	{
		tt = (2 * PI) - tt;
		g_swap(ta1,ta2,ta1,ta2);  
	}  
	pp = g_angbt(ta1,pa1);
	if((g_angbt(ta1,ba2) > bb) || (g_angbt(ta2,ba2) > bb))
	{
		nta1 = ta1;
		nta2 = ta2; 
		bsplit = FALSE;
	} 
	else  
	{
		nta1 = ta1;
		nta2 = ta2; 
		if(pp < tt) 
		  bsplit = FALSE;
		else bsplit = TRUE;
	}
	if((g_angbt(ta1,ba1) < tt) && (g_angbt(ta1,ba2) < tt))
  {
		g_swap(nta1,nta2,nta1,nta2);  
	 if(g_angbt(ta1,pa1) > tt)
		 bsplit = FALSE;
	 else bsplit = TRUE;
	}  
	ptTrim.x = nta1;
	ptTrim.y = nta2;
	return bsplit;
}

BOOL CCreateTrimMulty::TrimNear(CPtrList* pArrBnd,CDraw * pTrim, CDPoint pt,BOOL& bInt1st,BOOL& bInt2nd,CDPoint& pt1st,CDPoint& pt2nd)
{
	BOOL rt = FALSE;
	CDraw * pEle;
	int intMode = 0;
	double lng = 1e7;
	double lng1st = 1e7;
	double lng2nd = 1e7;
	CDPoint ptInt;
	bInt1st = FALSE;
	bInt2nd = FALSE;
	POSITION pos = pArrBnd->GetHeadPosition();
	while(pos != NULL)
	{
		pEle = (CDraw*)pArrBnd->GetNext(pos);
		switch(pEle->GetShapeType())
		{
			case ENT_POLYLINE:
			{
				CDraw * pSub;
				CDPoint ptNear;
				pSub = ((CPolyLine*)pEle)->FindElement(pt,ptNear,lng);
				if(pSub)
					ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
			}break;
			case ENT_LWPOLYLINE:
			{
				((CLWPolyLine*)pEle)->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
			}break;
			case ENT_SPLINE:
			{
				((CSpline_NURBS*)pEle)->GetPolyLine()->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
			}break;
			case ENT_ELLIPSE:
			{
				CDPoint ptNear;
				((CSpline_NURBS*)pEle)->GetPolyLine()->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
//					if(pSub)
//						ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
			}break;
			case ENT_RECT:
			{
				CDPoint ptNear;
//								pSub = ((CDrawPattern*)pEle)->GetData()->FindElement(pt,ptNear,lng);
//					if(pSub)
//						ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
			}break;
			default:
				ptInt = pTrim->IntersectTrim(pEle,pt,intMode,lng);
				break;
		}
		if((intMode == 1) && (lng < lng1st))
		{  // 트림 요소가 직선일때
			lng1st = lng;
			pt1st = ptInt;
			bInt1st = TRUE;
		}
		else if((intMode == 2) && (lng < lng2nd))
		{  // 트림 요소가 직선일때
			lng2nd = lng;
			pt2nd = ptInt;
			bInt2nd = TRUE;
		}
		else if(intMode == 3)
		{  // // 트림 요소가 직선이고 원이나 원호일때 교점이 두개이고 안을 선택 했을때
			if(lng < lng2nd)
			{
				lng2nd = lng;
				pt2nd = ptInt;
				bInt2nd = TRUE;
			}
			ptInt = pTrim->IntersectTrim(pEle,pt,intMode,lng,FALSE);
			if(lng < lng1st)
			{
				lng1st = lng;
				pt1st = ptInt;
				bInt1st = TRUE;
			}
		}
		else if((intMode == 4) || (intMode == 5))
		{ // 트림 요소가 원일때
onemore:						
			if(lng < lng1st)
			{
				lng1st = lng;
				pt1st = ptInt;
				bInt1st = TRUE;
			}
			lng = pTrim->GetLength() - lng;
			if(lng < lng2nd)
			{
				lng2nd = lng;
				pt2nd = ptInt;
				bInt2nd = TRUE;
			}
			if(intMode == 5)
			{
				ptInt = pTrim->IntersectTrim(pEle,pt,intMode,lng,FALSE);
				intMode = 4;
				goto onemore;
			}
		}
	}
	return rt;
}

CDraw * CCreateTrimMulty::ProcessTrimOutMulti(CDrawLinkProperty * pUndo,CDPoint pt,CDraw * pTrim,BOOL bKeyIn)
{
	BOOL b1st,b2nd,bsel,rvs;
	CDPoint pt1st,pt2nd;
	CDraw * pEle = NULL;
	rvs = bsel = FALSE;

	pEle = NULL;
//	m_pDArray->TrimNear(pTrim,pt,b1st,b2nd,pt1st,pt2nd);

	if(m_Arr.GetCount() == 0)
		m_pDArray->TrimNear(pTrim,pt,b1st,b2nd,pt1st,pt2nd);
	else
	{
		TrimNear(&m_Arr,pTrim,pt,b1st,b2nd,pt1st,pt2nd);
		bsel = pTrim->GetSelected();
	}

	if(b1st && b2nd)
	{
		;
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
#ifdef _DEBUG
		pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,128,0));
#endif
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pt2nd);
				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel)
					m_Arr.AddTail(pEle);
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->GetDir() == DIR_CW)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = TRUE;
				}
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				double ang2 = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang2,ang);
				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel)
					m_Arr.AddTail(pEle);
				if(rvs == TRUE)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = FALSE;
				}
			}break;
			case ENT_CIRCLE:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				double ang2 = pTrim->GetCenterPoint().Angle(pt2nd);
//				CDraw * myarc;
				pEle = new CArc(pTrim->GetColorNo(),pTrim->GetLayer(),pTrim->GetLineType(),pTrim->GetLineWidth(),pTrim->GetCenterPoint(),pTrim->GetRadius(),ang2,ang);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
//				pEle = new CArc(pTrim->GetColorNo(),pTrim->GetLayer(),pTrim->GetLineType(),pTrim->GetLineWidth(),pTrim->GetCenterPoint(),pTrim->GetRadius(),ang2,ang);
//				pEle->SetLTypeAndLayer(pTrim);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndo(pEle);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel)
					m_Arr.AddTail(pEle);
			}break;
		}
	}
	else if(b1st)
	{
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
#ifdef _DEBUG
		pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
#endif
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				double angInt = pTrim->GetAngle();
				double angDir = pt.Angle(pt1st);
				double bang = g_BetweenAng(angInt,angDir);
				if(fabs(bang - (PI + PI)) < ZERO_TOL)
					bang = 0.;
				if(fabs(bang) < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint());
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint(FALSE));

				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel)
					m_Arr.AddTail(pEle);
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->GetDir() == DIR_CW)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = TRUE;
				}
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(((CArc*)pTrim)->GetAngleStart(),ang);
				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel)
					m_Arr.AddTail(pEle);
				if(rvs == TRUE)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = FALSE;
				}
			}break;
		}
	}
	else if(b2nd)
	{
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
#ifdef _DEBUG
		pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
#endif
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				double angInt = pTrim->GetAngle();
				double angDir = pt.Angle(pt2nd);
				double bang = g_BetweenAng(angInt,angDir);
				if(fabs(bang - (PI + PI)) < ZERO_TOL)
					bang = 0.;
//				if(fabs(angInt-angDir) < 0.1)
				if(bang < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint());
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint(FALSE));

				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel)
					m_Arr.AddTail(pEle);
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->GetDir() == DIR_CW)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = TRUE;
				}
				double ang = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang,((CArc*)pTrim)->GetAngleEnd());
				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel)
					m_Arr.AddTail(pEle);
				if(rvs == TRUE)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = FALSE;
				}
			}break;
		}
	}
	return pEle;
}

CDraw * CCreateTrimMulty::ProcessTrimInMulti(CDrawLinkProperty * pUndo,CDPoint pt,CDraw * pTrim,BOOL bKeyIn)
{
	BOOL b1st,b2nd,bsel,rvs;
	CDPoint pt1st,pt2nd;
	CDraw * pEle;
	pEle = NULL;
	rvs = bsel = FALSE;
	if(m_Arr.GetCount() == 0)
		m_pDArray->TrimNear(pTrim,pt,b1st,b2nd,pt1st,pt2nd);
	else
	{
		TrimNear(&m_Arr,pTrim,pt,b1st,b2nd,pt1st,pt2nd);
		bsel = pTrim->GetSelected();
	}

	if(b1st && b2nd)
	{
#ifdef _DEBUG
		pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
		pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,128,0));
#endif

		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				if(GetType() == TRIM_IN)
				{
					double a1,a2;
					a1 = pTrim->GetAngle();
					a2 = pt1st.Angle(pt2nd);
//					if(fabs(a1-a2) > 0.1)
//						SwapPoint(pt1st,pt2nd);
					if(pTrim->GetPoint().Length(pt1st) > ZERO)
					{
						pEle = ((CLine*)pTrim)->CopyAndRepleace(pTrim->GetPoint(),pt1st);
						pEle->SetRect();
						m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
						pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
						pUndo->GetHead()->AddUndo(pEle);
						if(bsel == TRUE)
							m_Arr.AddTail(pEle);
					}

					if(pTrim->GetPoint(FALSE).Length(pt2nd) > ZERO)
					{
						pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint(FALSE));
						pEle->SetRect();
						m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
						pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
						pUndo->GetHead()->AddUndo(pEle);
						if(bsel == TRUE)
							m_Arr.AddTail(pEle);
					}
				}
				else
				{

					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pt1st);
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
					pUndo->GetHead()->AddUndo(pEle);
					if(bsel == TRUE)
						m_Arr.AddTail(pEle);
				}
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->GetDir() == DIR_CW)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = TRUE;
				}
				bool btrim = false;
				double ang = pTrim->GetCenterPoint().Angle(pt2nd);
				if(((CArc*)pTrim)->IsPtOnTrim(pt2nd,TRIM_TOL) == TRUE)
				{
					if(fabs(ang-((CArc*)pTrim)->GetAngleStart()) > ZERO)
					{
						btrim = true;
						pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(((CArc*)pTrim)->GetAngleStart(),ang);
						pEle->SetRect();
						m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
						pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
						pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
						pUndo->GetHead()->AddUndo(pEle);
						if(bsel == TRUE)
							m_Arr.AddTail(pEle);
					}
				}
				if(((CArc*)pTrim)->IsPtOnTrim(pt1st,TRIM_TOL) == TRUE)
				{
					ang = pTrim->GetCenterPoint().Angle(pt1st);
					if(fabs(ang-((CArc*)pTrim)->GetAngleEnd()) > ZERO)
					{
						if(btrim == false)
							pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
						btrim = true;
						pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang,((CArc*)pTrim)->GetAngleEnd());
						pEle->SetRect();
						m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
						pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
						pUndo->GetHead()->AddUndo(pEle);
						if(bsel == TRUE)
							m_Arr.AddTail(pEle);
/*						if(pUndo == NULL)
							pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
						else
							pUndo->GetHead()->AddUndo(pEle);
*/
					}
				}
				if(rvs == TRUE)
				{
					((CArc*)pTrim)->SwapAngle();
					rvs = FALSE;
				}
				if(btrim == true)
				{
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
					pUndo->GetHead()->AddUndoDelete(pTrim);
				}
			}break;
			case ENT_CIRCLE:
			{
				pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				double ang2 = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = new CArc(pTrim->GetColorNo(),pTrim->GetLayer(),pTrim->GetLineType(),pTrim->GetLineWidth(),pTrim->GetCenterPoint(),pTrim->GetRadius(),ang,ang2);
//				pEle->SetLTypeAndLayer(pTrim);

				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo->GetHead()->AddUndo(pEle);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel == TRUE)
					m_Arr.AddTail(pEle);
			}break;
		}
	}
	else if(b1st == TRUE)
	{
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				double angInt = pTrim->GetAngle();
				double angDir = pt.Angle(pt1st);
				double bang = g_BetweenAng(angInt,angDir);
				if(fabs(bang - (PI + PI)) < ZERO_TOL)
					bang = 0.;
				if(fabs(bang) < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint(FALSE));
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint());
				if(pEle)
				{
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->SetRect();
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel == TRUE)
					m_Arr.AddTail(pEle);
				}
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->IsPtOnTrim(pt1st,TRIM_TOL) == TRUE)
				{
					if(((CArc*)pTrim)->GetDir() == DIR_CW)
					{
						((CArc*)pTrim)->SwapAngle();
						rvs = TRUE;
					}
					double ang = pTrim->GetCenterPoint().Angle(pt1st);
					pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang,((CArc*)pTrim)->GetAngleEnd());
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pUndo->GetHead()->AddUndo(pEle);
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
					pUndo->GetHead()->AddUndoDelete(pTrim);
					if(bsel == TRUE)
						m_Arr.AddTail(pEle);
					if(rvs == TRUE)
					{
						((CArc*)pTrim)->SwapAngle();
						rvs = FALSE;
					}
				}
			}break;
		}
		if(pEle)
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		else
			pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pTrim->GetColorRGB());
	}
	else if(b2nd == TRUE)
	{
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				double angInt = pTrim->GetAngle();
				double angDir = pt.Angle(pt2nd);
				double bang = g_BetweenAng(angInt,angDir);
				if(fabs(bang - (PI + PI)) < ZERO_TOL)
					bang = 0.;
				if(fabs(bang) < 0.1)
						pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint(FALSE));
					else
						pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint());
				if(pEle)
				{
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pUndo->GetHead()->AddUndo(pEle);
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
					pUndo->GetHead()->AddUndoDelete(pTrim);
					if(bsel == TRUE)
						m_Arr.AddTail(pEle);
				}
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->IsPtOnTrim(pt2nd,TRIM_TOL) == TRUE)
				{
					if(((CArc*)pTrim)->GetDir() == DIR_CW)
					{
						((CArc*)pTrim)->SwapAngle();
						rvs = TRUE;
					}
					double ang = pTrim->GetCenterPoint().Angle(pt2nd);
					pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(((CArc*)pTrim)->GetAngleStart(),ang);
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pUndo->GetHead()->AddUndo(pEle);
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
					pUndo->GetHead()->AddUndoDelete(pTrim); // 반드시 extract후 실행
					if(bsel == TRUE)
						m_Arr.AddTail(pEle);
					if(rvs == TRUE)
					{
						((CArc*)pTrim)->SwapAngle();
						rvs = FALSE;
					}
				}
			}break;
		}
		if(pEle)
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		else
			pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pTrim->GetColorRGB());
	}
	return pEle;
}

//////////////////////////////////////////////////////////////////////
//////// Extend
////////////////////////////////////////////////////////////////////

CCreateExtendMulty::CCreateExtendMulty(void)
{
}

CCreateExtendMulty::CCreateExtendMulty(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateTrim"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	SetMessageNo();
	m_bAll = FALSE;
	m_pFind2nd = NULL;
	m_pFind1st = NULL;
}

void CCreateExtendMulty::SetMessageNo()
{
	CString str;
	SetCreateMessage(0,IDS_MESSAGE_186);
	SetCreateMessage(1,IDS_MESSAGE_139);
	SetCreateMessage(2,IDS_MESSAGE_51);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
	str= _T("**CCreateExtendMulty-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}


CCreateExtendMulty::~CCreateExtendMulty(void)
{
	CString str;
	str= _T("**CCreateExtendMulty-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateExtendMulty::SelectZoomEntity(UINT nFlags, CPoint point,CPtrList * pList)
{
		if(m_ZoomCnt == 0)
		{
				m_ZoomCnt ++;
				m_pt1st = point;
				m_pt1st = m_pt1st.Screen2Real(m_pView);
				DrawScaleRect(nFlags,m_pt1st,m_pt1st,TRUE);
				::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,FALSE);
				SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_22);
//				g_SendMessageGL_VIEW(RULER_ON,NULL);
		}
		else if((m_bZoom) && (m_ZoomCnt == 1))
		{
			m_bZoom = FALSE;
			m_ZoomCnt = 0;
			m_pt2nd = point;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawScaleRect(nFlags,m_pt1st,m_pt2nd,TRUE);
			::SendMessage(m_hwndView, WM_USER_MESSAGE, DRAW_RULER,TRUE);
			m_pDArray->FindItemRectAll(m_pView,m_pt1st,m_pt2nd,MY_LINE|MY_ARC,nFlags,pList);
//			m_pDArray->FindItemRect(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,NULL);
//			SetSelectMode(SEL_MODE_INDI);

			if(GetSelectMode() == SEL_MODE_COLOR)
			{
				POSITION pos,posDel;
				pos = pList->GetHeadPosition();
				CDraw * pDraw;
				int cnt = m_Arrcolor.GetCount();
				int color;
				bool bSel;
				while (pos != NULL)
				{
					posDel = pos;
					pDraw = (CDraw*)pList->GetNext(pos);
					bSel = false;
					for(int i=0; i < cnt; i++)
					{
						color = (int)m_Arrcolor.GetAt(i);
						if(pDraw->GetColorNo() == color)
						{
							bSel = true;
							break;
						}
					}
					if(bSel == false)
					{
						pList->RemoveAt(posDel);
						pDraw->SetSelected(false);
					}	 
/*					if(pDraw->GetColorNo() != m_color)
					{
						m_Arr.RemoveAt(posDel);
						pDraw->SetSelected(false);
					}	 
*/
				}
			}
//			m_pDArray->Render(GLWIREFRAME);
//			RedrawArray();EMT_REDRAW
		g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
		g_SendMessageGL_VIEW(RULER_ON,NULL);
	}
}


bool CCreateExtendMulty::SelectEntity(UINT nFlags, CPoint point,CPtrList * pList)
{
	if((nFlags & MK_CONTROL) > 0)
		return false;
	bool rt=false;
	CDraw * pDraw;
	CDPoint pt;
	pt = point;
	pt = pt.Screen2Real(m_pView);
	pDraw =	FindItem(FIND_NEAR,point,m_ptPick,m_cnt,MY_LINE|MY_ARC);
//	pDraw = m_pDArray->FindItem(FIND_NEAR,g_GetDrawItemMask(),m_pView,pt,ptPick,&m_Arrmulti);
	if(pDraw)
	{
		rt = true;
		pList->AddHead(pDraw);
	}
	else if((m_cnt == -2) || (m_cnt == -3))
	{
		rt = true;
	}
	return rt;
}

BOOL CCreateExtendMulty::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL)
	{
		if(m_iLBtnCount == 0)
		{
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
		else if(m_iLBtnCount == 1)
		{
			RemoveAll_Arr(&m_Arr);
			RemoveAll_Arr(&m_ArrTrim);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		}
			return TRUE;
	}
	else if(m_bZoom == FALSE)
	{
		if((wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			m_bZoom = TRUE;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
			return FALSE;
		}
	}
	return TRUE;
}

void CCreateExtendMulty::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_bZoom || (GetSelectMode() == SEL_MODE_WINDOW) || ((nFlags & MK_CONTROL) > 0))
			{
				m_bZoom = TRUE;
				SelectZoom(nFlags,point);
				return;
			}
			else
			{
				if(SelectSingle(nFlags,point) == false)
				{
					m_bZoom = TRUE;
					SelectZoom(nFlags,point);
					return;
				}
			}
		}break;
		case 1:
		{
			if(m_bZoom == TRUE)
			{
				SelectZoomEntity(nFlags,point,&m_ArrTrim);
				ProcessInput_Zoom(m_pt1st,m_pt2nd);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_bZoom = FALSE;
				m_ArrTrim.RemoveAll();
			}
			else
			{
				if(SelectEntity(nFlags,point,&m_ArrTrim) == false)
				{
					SelectZoomEntity(nFlags,point,&m_ArrTrim);
					m_bZoom = TRUE;
				}
				else
				{
					m_bZoom = FALSE;
					m_pt2nd = m_ptPick;
					ProcessInput(0,m_pt2nd,NULL,FALSE);
					m_ArrTrim.RemoveAll();
				}
			}
		}break;
	}
}
void CCreateExtendMulty::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			if(m_Arr.GetCount() == 0)
				m_bAll = TRUE;
			else
				m_bAll = FALSE;
			m_bZoom = FALSE;
		}break;
		case 1:
		{
			m_pFind1st = m_pFind2nd = NULL;
			RemoveAll_Arr(&m_Arr);
			RemoveAll_Arr(&m_ArrTrim);
			m_ArrTrim.RemoveAll();
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}
bool CCreateExtendMulty::Escape(int mode)
{
	bool rt = false;
	if(mode == RT_ESC)
	{
		switch(m_iLBtnCount)
		{
			case 0:
			{
				if(m_bZoom == TRUE)
				{
					m_pt2nd = m_ptCurrentCursor;
					m_pt2nd = m_pt2nd.Screen2Real(m_pView);
					DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
					g_SendMessageGL_VIEW(RULER_ON,NULL);
				}
				m_pFind1st = m_pFind2nd = NULL;
				rt = false;
			}break;
			case 1:
			{
				if(m_bZoom == TRUE)
				{
					m_pt2nd = m_ptCurrentCursor;
					m_pt2nd = m_pt2nd.Screen2Real(m_pView);
					DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
					g_SendMessageGL_VIEW(RULER_ON,NULL);
					m_bZoom = FALSE;
				}
				RemoveAll_Arr(&m_ArrTrim);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				rt = true;
			}break;
		}
	}
	return rt;
}

void CCreateExtendMulty::ProcessInput_Zoom(CDPoint pt1,CDPoint pt2)
{
	if(m_ArrTrim.GetCount() == 0) return;
	CDPoint ptint,pt11,pt22;
	CDraw * pDraw;
	BOOL rt;
	CLine line[4];
	pt11 = CDPoint(pt2.x,pt1.y);
	pt22 = CDPoint(pt1.x,pt2.y);
	line[0].SetPoint(pt1,TRUE);
	line[0].SetPoint(pt11,FALSE);
	line[1].SetPoint(pt11);
	line[1].SetPoint(pt2,FALSE);
	line[2].SetPoint(pt2);
	line[2].SetPoint(pt22,FALSE);
	line[3].SetPoint(pt22);
	line[3].SetPoint(pt1,FALSE);
//	pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
	BOOL bSel;
	CDrawLinkProperty * pUndo;
	CDraw * pEle;
		pUndo = new CDrawLinkProperty();
		POSITION pos = m_ArrTrim.GetHeadPosition();
		while (pos != NULL)
		{
			pDraw = (CDraw*)m_ArrTrim.GetNext(pos);
			for(int i=0; i< 4; i++)
			{
				rt = line[i].IntersectionBOth(pDraw,pt1,ptint);
				if(rt == TRUE)
					break;
			}
			bSel = pDraw->GetSelected();
			pEle = ProcessExtendMulti(pUndo,ptint,pDraw,FALSE);
			if(pEle)
			{
				if(bSel == TRUE)
				{
					pEle->SetSelected(TRUE);
					pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
					RemoveAtArr(&m_Arr,pDraw);
					m_Arr.AddTail(pEle);
				}
			}
		}
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		if(pUndo->GetHead()->GetUndoSize() > 0)
			m_pDArray->m_pUndo->SaveUndoGroup(pUndo);
		else
			delete pUndo;
/*		case TRIM_IN:
		{
			POSITION pos = m_ArrTrim.GetHeadPosition();
			pDraw = (CDraw*)m_ArrTrim.GetNext(pos);
			ProcessTrimIn(0,ptint,pDraw,FALSE);
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
*/
}

void CCreateExtendMulty::ProcessInput(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn,BOOL Rbtn)
{
	if(m_ArrTrim.GetCount() == 0) return;
	BOOL bSel;
	CDrawLinkProperty * pUndo;
	CDraw * pEle;
	pUndo = new CDrawLinkProperty();
	POSITION pos = m_ArrTrim.GetHeadPosition();
	pDraw = (CDraw*)m_ArrTrim.GetAt(pos);
	bSel = pDraw->GetSelected();
	pEle = ProcessExtendMulti(pUndo,pt,pDraw,bKeyIn);
	if(pEle)
	{
		if(bSel == TRUE)
		{
			pEle->SetSelected(TRUE);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
			RemoveAtArr(&m_Arr,pDraw);
		}
	}
	else
	{
		pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
		if(bSel == TRUE)
		{
			Sleep(50);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
		}
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOINT);
	}
	if(pUndo->GetHead()->GetUndoSize() > 0)
		m_pDArray->m_pUndo->SaveUndoGroup(pUndo);
	else
		delete pUndo;
}


BOOL CCreateExtendMulty::ExtendNear(CPtrList* pArrBnd,CDraw * pTrim, CDPoint pt,BOOL& bInt1st,CDPoint& pt1st)
{
	BOOL rt = FALSE;
	CDraw * pEle;
	int intMode = 0;
	double lng = 1e7;
	double lng1st = 1e7;
	CDPoint ptInt;
	bInt1st = FALSE;
	POSITION pos = pArrBnd->GetHeadPosition();
	double ang;
	switch(pTrim->GetShapeType())
	{
		case ENT_ARC:
		{
			if(pt.Length(pTrim->GetPoint(TRUE)) < pt.Length(pTrim->GetPoint(FALSE)))
			{
				ang = pTrim->GetAngle(TRUE);
				bInt1st = TRUE;
			}
			else
			{
				ang = pTrim->GetAngle(FALSE);
				bInt1st = FALSE;
			}
		}break;
		case ENT_LINE:
		{
			if(pt.Length(pTrim->GetPoint(TRUE)) < pt.Length(pTrim->GetPoint(FALSE)))
			{
				ang = pTrim->GetAngle(FALSE);
				bInt1st = TRUE;
			}
			else
			{
				ang = pTrim->GetAngle(TRUE);
				bInt1st = FALSE;
			}
		}break;
	}
	while(pos != NULL)
	{
		pEle = (CDraw*)pArrBnd->GetNext(pos);
		switch(pEle->GetShapeType())
		{
			case ENT_POLYLINE:
			{
				CDraw * pSub;
				CDPoint ptNear;
				pSub = ((CPolyLine*)pEle)->FindElement(pt,ptNear,lng);
				if(pSub)
					ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
			}break;
			case ENT_LWPOLYLINE:
			{
				((CLWPolyLine*)pEle)->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
			}break;
			case ENT_SPLINE:
			{
				((CSpline_NURBS*)pEle)->GetPolyLine()->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
			}break;
			case ENT_ELLIPSE:
			{
				CDPoint ptNear;
				((CSpline_NURBS*)pEle)->GetPolyLine()->IntersectTrim(pTrim,pt,ptInt,lng,intMode);
//					if(pSub)
//						ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
			}break;
			case ENT_RECT:
			{
				CDPoint ptNear;
//								pSub = ((CDrawPattern*)pEle)->GetData()->FindElement(pt,ptNear,lng);
//					if(pSub)
//						ptInt = pTrim->IntersectTrim(pSub,pt,intMode,lng);
			}break;
			default:
				intMode = pTrim->IntersectExtend(bInt1st,ang,pEle,pt,ptInt,lng);
				break;
		}
		if(intMode == TRUE)
		{  // 트림 요소가 직선일때
			if(lng < lng1st)
			{
				lng1st = lng;
				pt1st = ptInt;
				rt = TRUE;
			}
		}
	}
	rt += bInt1st << 1;
	return rt;
}


CDraw * CCreateExtendMulty::ProcessExtendMulti(CDrawLinkProperty * pUndo,CDPoint pt,CDraw * pTrim,BOOL bKeyIn)
{
	BOOL rt,b1st,bsel;
	CDPoint pt1st,pt2nd;
	CDraw * pEle;
	pEle = NULL;
	bsel = FALSE;
	if(m_Arr.GetCount() == 0)
		rt = m_pDArray->ExtendNear(pTrim,pt,b1st,pt1st);
	else
	{
		rt = ExtendNear(&m_Arr,pTrim,pt,b1st,pt1st);
		bsel = pTrim->GetSelected();
	}

	if((rt & 0x1) == TRUE)
	{
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				if(b1st == TRUE)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint(FALSE));
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint());
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->SetRect();
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel == TRUE)
					m_Arr.AddTail(pEle);
			}break;
			case ENT_ARC:
			{
				BOOL bst = rt & 2;
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				if(bst == 2)
					pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang,((CArc*)pTrim)->GetAngleEnd());
				else
					pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(((CArc*)pTrim)->GetAngleStart(),ang);
					pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pUndo->GetHead()->AddUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
				if(bsel == TRUE)
					m_Arr.AddTail(pEle);
			}break;
		}
		if(pEle)
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		else
			pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pTrim->GetColorRGB());
	}
	return pEle;
}
