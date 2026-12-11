#include "StdAfx.h"

#include "..\mydraw\drawlinkarray.h"

#include "..\mydraw\arc.h"
#include "..\mydraw\circle.h"
#include "..\mydraw\line.h"
#include "..\mydraw\polyline.h"
#include "..\mydraw\lwpolyline.h"
#include "..\mydraw\spline_nurbs.h"
#include "CreateTrim.h"

#include "resource.h"

CCreateTrim::CCreateTrim(void)
{
}

CCreateTrim::CCreateTrim(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateTrim"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	SetType(mode);
	SetMessageNo(mode);
	m_pFind2nd = NULL;
	m_pFind1st = NULL;
}

void CCreateTrim::SetMessageNo(int mode)
{
	CString str;
	switch(mode)
	{
		case TRIM_JOIN:
		{
			SetCreateMessage(0,IDS_MESSAGE_9);
			SetCreateMessage(1,IDS_MESSAGE_10);
			str = _T("**Join-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		}break;
		case TRIM_ONE:
		{
			SetCreateMessage(0,IDS_MESSAGE_34);
			SetCreateMessage(1,IDS_MESSAGE_35);
			str = _T("**Trim_One-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		}break;
		case TRIM_TWO:
		{
			SetCreateMessage(0,IDS_MESSAGE_55);
			SetCreateMessage(1,IDS_MESSAGE_56);
			SetCreateMessage(2,IDS_MESSAGE_35);
			str= _T("**Trim_Two-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		}break;
		case TRIM_OUT:
			SetCreateMessage(0,IDS_MESSAGE_42);
			str= _T("**Trim_Out-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		break;
		case TRIM_IN:
			SetCreateMessage(0,IDS_MESSAGE_43);
			str= _T("**Trim_In-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		break;
		case TRIM_IN_REMAIN:
			SetCreateMessage(0,IDS_MESSAGE_43);
			str= _T("**Trim_In-Remain-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		break;
		case TRIM_COPY:
			SetCreateMessage(1,IDS_MESSAGE_55);
			SetCreateMessage(2,IDS_MESSAGE_56);
			SetCreateMessage(0,IDS_MESSAGE_112);
			str= _T("**Trim_In-copy-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		break;
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}

CCreateTrim::~CCreateTrim(void)
{
		CString str= _T("**Trim-End");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateTrim::SetType(int type)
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

void CCreateTrim::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
	 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}
void CCreateTrim::OnLButtonDown(UINT nFlags, CPoint point)
{ 
		CDPoint ptPick;
		int cnt;
		CDraw * pDraw;
		if(m_iLBtnCount == 0)
		{
			if(m_mode == TRIM_JOIN)
				pDraw =	FindItem(FIND_NEAR,point,ptPick,cnt,m_mask);
			else if(m_mode == TRIM_ONE)
			{
				pDraw =	FindItem(FIND_NEAR,point,ptPick,cnt,SEL_ENT_TRIM);
			}
			else
				pDraw =	FindItem(FIND_NEAR,point,ptPick,cnt,SEL_ENT_TRIM);
		}
		else
		{
			pDraw =	FindItem(FIND_NEAR,point,ptPick,cnt,m_mask);
			if(pDraw == m_pFind1st)
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
				return;
			}
		}

		if(pDraw)
		{
			pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
			ProcessInput(nFlags,ptPick,pDraw,FALSE);
		}
	return;
}

bool CCreateTrim::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 1)
		{
			if(m_pFind1st)
			{
				m_pFind1st->ClearSelect();
				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			}
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		}
		else
			rt = false;
	}
	return rt;
}

void CCreateTrim::ProcessInput(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn,BOOL Rbtn)
{
	switch(m_mode)
	{
		case TRIM_ONE:
		{
			if((m_iLBtnCount == 0) && (Rbtn == FALSE))
			{
				m_iLBtnCount++;
				m_pFind1st = pDraw;
				m_pFind1st->SetSelected(FLAG_SELECT);
				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
					if(m_pFind1st != pDraw)
						ProcessTrimOne(nFlags,pt,pDraw,bKeyIn);
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
			}
		}break;
		case TRIM_COPY:
		{
			if(m_iLBtnCount == 0)
			{
				m_iLBtnCount++;
				m_pSel = pDraw;
				m_pSel->SetSelected(FLAG_SELECT);
				m_pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_pt3rd = pt;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else if(m_iLBtnCount == 1)
			{
				if(m_pSel != pDraw)
				{
					m_iLBtnCount++;
					m_pt1st = pt;
					m_pFind1st = pDraw;
					m_pFind1st->SetSelected(FLAG_SELECT);
					m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
			}
			else if(m_iLBtnCount == 2)
			{
				if((m_pFind1st != pDraw) && (m_pSel != pDraw))
				{
					m_iLBtnCount = 1;
					m_pt2nd = pt;
					m_pFind2nd = pDraw;
					m_pFind2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					ProcessTrimCopy(nFlags,m_pt3rd,m_pSel,bKeyIn);
					m_pFind1st->SetSelected(FALSE);
					m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_pFind1st = NULL;
					m_pFind2nd = NULL;
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
			}
		}break;
		case TRIM_TWO:
		{
			if((m_iLBtnCount == 0) && (Rbtn == FALSE))
			{
				m_iLBtnCount++;
				m_pFind1st = pDraw;
				m_pFind1st->SetSelected(FLAG_SELECT);
				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_pt1st = pt;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else if((m_iLBtnCount == 1) && (Rbtn == FALSE))
			{
					m_iLBtnCount++;
					m_pt2nd = pt;
					m_pFind2nd = pDraw;
					m_pFind2nd->SetSelected(FLAG_SELECT);
					m_pFind2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				if((m_pFind1st != pDraw) && (m_pFind2nd != pDraw))
				{
						ProcessTrimTwo(nFlags,pt,pDraw,bKeyIn);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
			}
		}break;
		case TRIM_OUT:
		{
			ProcessTrimOut(nFlags,pt,pDraw,bKeyIn);
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case TRIM_IN_REMAIN:
		{
			ProcessTrimInRemain(nFlags,pt,pDraw,bKeyIn);
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case TRIM_IN:
		{
			ProcessTrimIn(nFlags,pt,pDraw,bKeyIn);
//			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case TRIM_JOIN:
		{
			if(m_iLBtnCount == 0)
			{
				m_pFind1st = pDraw;
//				m_pFind1st->SetSelected();
//				m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColor(0));
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
			else
				if(ProcessTrimJoin(nFlags,pt,pDraw,bKeyIn) == true)
				{
					m_iLBtnCount = 0;
					m_pFind1st = NULL;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
		}break;
	}
}

BOOL CCreateTrim::SplitArc(double ba1, double ba2, double ta1, double ta2, double pa1)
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

bool CCreateTrim::ProcessTrimJoin(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	bool rt = false;
	if(m_pFind1st->GetShapeType() == pDraw->GetShapeType())
	{
		CDPoint ptInt;
		ELEMENT ele;
		int i;
		i = m_pFind1st->Intersection(pDraw,pt,ptInt,ele);
		if(i == 0)
		{
			if(m_pFind1st->GetShapeType() == ENT_LINE)
			{
				double lng;
				i = m_pFind1st->GetPerpendicular(pt,pt,lng);
				if(lng < ZERO)
				{
					double lngMax = 0;
					CDPoint ptOrg,ptTar,pt1st,pt2nd;
					for(int i=0; i < 2; i++)
					{
						ptOrg = m_pFind1st->GetPoint(i);
						ptTar = pDraw->GetPoint();
						lng = ptOrg.Length(ptTar);
						if(lng > lngMax)
						{
							lngMax = lng;
							pt1st = ptOrg;
							pt2nd = ptTar;
						}
						ptTar = pDraw->GetPoint(FALSE);
						lng = ptOrg.Length(ptTar);
						if(lng > lngMax)
						{
							lngMax = lng;
							pt1st = ptOrg;
							pt2nd = ptTar;
						}
					}
					CDraw * pLine;
					m_pFind1st->SetSelected(FALSE);
					pLine = m_pFind1st->CreateEle();
					pLine->SetPoint(pt1st);
					pLine->SetPoint(pt2nd,FALSE);
					m_pUndo = m_pDArray->m_pUndo->SaveUndo(pLine);
					m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
					m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
					m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
					m_pUndo->GetHead()->AddUndoDelete(pDraw);
					pLine->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
					m_pDArray->GetAt(pLine->GetLayer())->GetHead()->Add(pLine);
					rt = true;
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTAN);
			}
			else if(m_pFind1st->GetShapeType() == ENT_ARC)
			{
				double lng;
				double lngMax = 0;
				CDPoint ptOrg,ptTar,pt1st,pt2nd;
				CDPoint pt1,pt2;
				pt1 = m_pFind1st->GetOriginPoint();
				pt2 = pDraw->GetOriginPoint();
				double r1 = ((CArc*)m_pFind1st)->GetRadius();
				double r2 = ((CArc*)pDraw)->GetRadius();
				if((pt1.Length(pt2) < ZERO) && fabs(r1-r2) < ZERO)
				{
					for(int i=0; i < 2; i++)
					{
						ptOrg = m_pFind1st->GetPoint(i);
						ptTar = pDraw->GetPoint();
						lng = ptOrg.Length(ptTar);
						if(lng > lngMax)
						{
							lngMax = lng;
							pt1st = ptOrg;
							pt2nd = ptTar;
						}
						ptTar = pDraw->GetPoint(FALSE);
						lng = ptOrg.Length(ptTar);
						if(lng > lngMax)
						{
							lngMax = lng;
							pt1st = ptOrg;
							pt2nd = ptTar;
						}
					}
					CDraw * pArc;
					m_pFind1st->SetSelected(FALSE);
					pArc = m_pFind1st->CreateEle();
					if(m_pFind1st->GetPoint().Length(pt1st) < m_pFind1st->GetPoint(FALSE).Length(pt1st))
					{
						pArc->SetPoint(pt2nd,FALSE);
					}
					else
					{
						pArc->SetPoint(pt2nd);
					}
					m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
					m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
					m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
					m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
					m_pUndo->GetHead()->AddUndoDelete(pDraw);
					pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
					m_pDArray->GetAt(pArc->GetLayer())->GetHead()->Add(pArc);
					rt = true;
				}
			}
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTAN);
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTAN);
	return rt;
}
void CCreateTrim::ProcessTrimOne(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	if((pDraw->GetShapeTypeBits() & (MY_LINE + MY_ARC)) > 0)
	{
		CDPoint ptInt;
		ELEMENT ele;
		int i;
		i = m_pFind1st->Intersection(pDraw,pt,ptInt,ele);
		if(i > 0)
		{
				CDrawLinkProperty * pGrp;
				CDraw * pNew;
				pNew = pDraw->CreateEle();
				if(pNew->GetPoint().Length(ptInt) < pNew->GetPoint().Length(pt))
					pNew->SetPoint(ptInt);
				else if(pNew->GetPoint(FALSE).Length(ptInt) < pNew->GetPoint(FALSE).Length(pt))
					pNew->SetPoint(ptInt,FALSE);
				else if(pNew->GetPoint().Length(ptInt) < pNew->GetPoint(FALSE).Length(ptInt))
					pNew->SetPoint(ptInt);
				else
					pNew->SetPoint(ptInt,FALSE);

				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColor());
				m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
				pGrp = m_pDArray->m_pUndo->SaveUndo(pNew);
				m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
				pGrp->GetHead()->AddUndoDelete(pDraw);
//			}
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
	}
}

void CCreateTrim::ProcessTrimTwo(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	if((pDraw->GetShapeTypeBits() & (MY_LINE | MY_CIRCLE | MY_ARC)) > 0)
	{
		CDPoint ptTrim1,ptTrim2;
		ELEMENT ele;
		double dist1,dist2;
		m_pFind1st->Intersection(pDraw,m_pt1st,ptTrim1,ele);
		m_pFind2nd->Intersection(pDraw,m_pt2nd,ptTrim2,ele);
		CDraw * pNew = NULL;
		m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
		switch(pDraw->GetShapeType())
		{
			case ENT_LINE:
			{
				pNew = NULL;
				dist1 = ptTrim1.Length(ptTrim2);
				dist2 = pt.Length(ptTrim1) + pt.Length(ptTrim2);
				if(fabs(dist1-dist2) <= ZERO)
				{ //선택 지점이 경계안에 있을때
					pNew = pDraw->CreateEle();
					pNew->SetPoint(ptTrim1);
					pNew->SetPoint(ptTrim2,FALSE);
				}
				else
				{
					if(pDraw->GetPoint().Length(ptTrim1) < pDraw->GetPoint().Length(ptTrim2))
					{ //선택 지점이 자를 요소의 시작점과 가까울때
						if(pDraw->GetPoint().Length(ptTrim1) > ZERO)
						{
							pNew = pDraw->CreateEle();
							pNew->SetPoint(ptTrim1,FALSE);
							pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
							m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
							m_pUndo->GetHead()->AddUndo(pNew);
						}
						if(pDraw->GetPoint(FALSE).Length(ptTrim2) > ZERO)
						{
							pNew = pDraw->CreateEle();
							pNew->SetPoint(ptTrim2,TRUE);
						}
						else
							pNew = NULL;
					}
					else
					{ //선택 지점이 자를 요소의 시작점과 멀때
						if(pDraw->GetPoint().Length(ptTrim2) > ZERO)
						{
							pNew = pDraw->CreateEle();
							pNew->SetPoint(ptTrim2,FALSE);
							pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
							m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
							m_pUndo->GetHead()->AddUndo(pNew);
						}
						if(pDraw->GetPoint(FALSE).Length(ptTrim1) > ZERO)
						{
							pNew = pDraw->CreateEle();
							pNew->SetPoint(ptTrim1,TRUE);
						}
						else
							pNew = NULL;
					}
				}
			}break;
			case ENT_CIRCLE:
			{
				double ang1,aints,ainte;
				aints = pDraw->GetOriginPoint().Angle(ptTrim1);
				ainte = pDraw->GetOriginPoint().Angle(ptTrim2);
				ang1 = pDraw->GetOriginPoint().Angle(pt);
				pNew = new CArc(pDraw->GetColorNo(),pDraw->GetLayer(),pDraw->GetOriginPoint(),((CCircle*)pDraw)->GetRadius(),aints,ainte);
				if(pNew->IsPtOn(pt) == FALSE)
				{
					((CArc*)pNew)->SwapAngleOnly();
				}
			}break;
			case ENT_ARC:
			{
				pNew = NULL;
				double ang1,aints,ainte;
				aints = pDraw->GetOriginPoint().Angle(ptTrim1);
				ainte = pDraw->GetOriginPoint().Angle(ptTrim2);
				ang1 = pDraw->GetOriginPoint().Angle(pt);
#ifdef _DEBUG
				ptTrim1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
				ptTrim2.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
#endif
				if(SplitArc(((CArc*)pDraw)->GetAngleStart(),((CArc*)pDraw)->GetAngleEnd(),aints,ainte,ang1))
				{
					pNew = pDraw->CreateEle();
					((CArc*)pNew)->SetAngle(ptTrim.x,FALSE);
					m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
					pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
					m_pUndo = m_pDArray->m_pUndo->SaveUndo(pNew);

					pNew = pDraw->CreateEle();
					((CArc*)pNew)->SetAngle(ptTrim.y);
				}
				else
				{
					pNew = pDraw->CreateEle();
					((CArc*)pNew)->SetAngle(ptTrim.x,ptTrim.y);
				}
			}break;
		}

		if(pNew)
		{
			pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
			m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
			m_pUndo->GetHead()->AddUndo(pNew);
		}

		m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(pDraw);
		m_pUndo->GetHead()->AddUndoDelete(pDraw);
	}
}

void CCreateTrim::ProcessTrimCopy(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	if((pDraw->GetShapeTypeBits() & (MY_LINE + MY_CIRCLE + MY_ARC)) > 0)
	{
		CDPoint ptTrim1,ptTrim2;
		ELEMENT ele;
		if(m_pFind1st->Intersection(pDraw,m_pt1st,ptTrim1,ele) == 0)
			return;
		if(m_pFind2nd->Intersection(pDraw,m_pt2nd,ptTrim2,ele) == 0)
			return;

		CDraw * pNew;
		pNew = NULL;
		m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		switch(pDraw->GetShapeType())
		{
			case ENT_LINE:
			{
				pNew = pDraw->CreateEle();
				pNew->SetPoint(ptTrim1);
				pNew->SetPoint(ptTrim2,FALSE);
				if(pt.Length(ptTrim1) > pt.Length(ptTrim2))
				{ 
					((CLine*)pNew)->SwapData();
				}
			}break;
			case ENT_ARC:
			{
			}break;
		}

		if(pNew)
		{
			pNew->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pNew->GetColorRGB());
			m_pDArray->GetAt(pNew->GetLayer())->GetHead()->Add(pNew);
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pNew);
		}
	}
}



void CCreateTrim::ProcessTrimOut(UINT nFlags,CDPoint pt,CDraw * pTrim,BOOL bKeyIn)
{
	BOOL b1st,b2nd;
	CDPoint pt1st,pt2nd;
	CDraw * pEle;

	pEle = NULL;
	m_pDArray->TrimNear(pTrim,pt,b1st,b2nd,pt1st,pt2nd);
	if(b1st && b2nd)
	{
		CDrawLinkProperty * pUndo;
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
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
			case ENT_ARC:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				double ang2 = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang2,ang);
				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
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
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
		}
	}
	else if(b1st)
	{
		CDrawLinkProperty * pUndo;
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
				if(fabs(angInt-angDir) < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint());
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint(FALSE));

				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
			case ENT_ARC:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(((CArc*)pTrim)->GetAngleStart(),ang);
				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
		}
	}
	else if(b2nd)
	{
		CDrawLinkProperty * pUndo;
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
//				double bang = g_BetweenAng(angInt,angDir);
				if(fabs(angInt-angDir) < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint());
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint(FALSE));

				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
			case ENT_ARC:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang,((CArc*)pTrim)->GetAngleEnd());
				pEle->SetRect();
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
		}
	}
}

void CCreateTrim::ProcessTrimInRemain(UINT nFlags,CDPoint pt,CDraw * pTrim,BOOL bKeyIn)
{
	BOOL b1st,b2nd;
	CDPoint pt1st,pt2nd;
	CDraw * pEle;

	pEle = NULL;
	m_pDArray->TrimNear(pTrim,pt,b1st,b2nd,pt1st,pt2nd);
	if(b1st && b2nd)
	{
		CDrawLinkProperty * pUndo;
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
				pEle->SetLayer(m_pView->layer);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
			}break;
			case ENT_ARC:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				double ang2 = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang2,ang);
				pEle->SetRect();
				pEle->SetLayer(m_pView->layer);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
			}break;
			case ENT_CIRCLE:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				double ang2 = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = new CArc(pTrim->GetColorNo(),m_pView->layer,pTrim->GetLineType(),pTrim->GetLineWidth(),pTrim->GetCenterPoint(),pTrim->GetRadius(),ang2,ang);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
			}break;
		}
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
			pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
	}
	else if(b1st)
	{
		CDrawLinkProperty * pUndo;
#ifdef _DEBUG
		pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
#endif
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				double angInt = pTrim->GetAngle();
				double angDir = pt.Angle(pt1st);
				if(fabs(angInt-angDir) < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint());
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint(FALSE));
			}break;
			case ENT_ARC:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt1st);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(((CArc*)pTrim)->GetAngleStart(),ang);
			}break;
		}
		pEle->SetRect();
		pEle->SetLayer(m_pView->layer);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
	}
	else if(b2nd)
	{
		CDrawLinkProperty * pUndo;
#ifdef _DEBUG
		pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
#endif
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				double angInt = pTrim->GetAngle();
				double angDir = pt.Angle(pt2nd);
//				double bang = g_BetweenAng(angInt,angDir);
				if(fabs(angInt-angDir) < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint());
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint(FALSE));

			}break;
			case ENT_ARC:
			{
				double ang = pTrim->GetCenterPoint().Angle(pt2nd);
				pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang,((CArc*)pTrim)->GetAngleEnd());
			}break;
		}
		pEle->SetRect();
		pEle->SetLayer(m_pView->layer);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
	}
}

void CCreateTrim::ProcessTrimIn(UINT nFlags,CDPoint pt,CDraw * pTrim,BOOL bKeyIn)
{
	BOOL b1st,b2nd;
	CDPoint pt1st,pt2nd;
	CDraw * pEle;
	pEle = NULL;
	m_pDArray->TrimNear(pTrim,pt,b1st,b2nd,pt1st,pt2nd);
	if(b1st && b2nd)
	{
		CDrawLinkProperty * pUndo = NULL;
#ifdef _DEBUG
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
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pTrim->GetPoint(),pt1st);
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
					pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);

					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint(FALSE));
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
					pUndo->GetHead()->AddUndo(pEle);
				}
				else
				{
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pt1st);
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
					pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				}
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
			case ENT_ARC:
			{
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
						pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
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
						if(pUndo == NULL)
							pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
						else
							pUndo->GetHead()->AddUndo(pEle);
					}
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
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
		}
	}
	else if(b1st == TRUE)
	{
		CDrawLinkProperty * pUndo;
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
				double angInt = pTrim->GetAngle();
				double angDir = pt.Angle(pt1st);
				if(fabs(angInt-angDir) < 0.1)
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint(FALSE));
				else
					pEle = ((CLine*)pTrim)->CopyAndRepleace(pt1st,pTrim->GetPoint());
				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
				pEle->SetRect();
				pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);

				m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
				pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->IsPtOnTrim(pt1st,TRIM_TOL) == TRUE)
				{
					double ang = pTrim->GetCenterPoint().Angle(pt1st);
					pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(ang,((CArc*)pTrim)->GetAngleEnd());
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
					pUndo->GetHead()->AddUndoDelete(pTrim);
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
		CDrawLinkProperty * pUndo;
		pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		switch(pTrim->GetShapeType())
		{
			case ENT_LINE:
			{
					double angInt = pTrim->GetAngle();
					double angDir = pt.Angle(pt2nd);
					if(fabs(angInt-angDir) < 0.1)
						pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint(FALSE));
					else
						pEle = ((CLine*)pTrim)->CopyAndRepleace(pt2nd,pTrim->GetPoint());
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);

					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
					pUndo->GetHead()->AddUndoDelete(pTrim);
			}break;
			case ENT_ARC:
			{
				if(((CArc*)pTrim)->IsPtOnTrim(pt2nd,TRIM_TOL) == TRUE)
				{
					double ang = pTrim->GetCenterPoint().Angle(pt2nd);
					pEle = ((CArc*)pTrim)->CopyAndRepleaceAngle(((CArc*)pTrim)->GetAngleStart(),ang);
					pEle->SetRect();
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Add(pEle);
					pUndo = m_pDArray->m_pUndo->SaveUndo(pEle);
					m_pDArray->GetAt(pTrim->GetLayer())->GetHead()->Extract(pTrim);
					pUndo->GetHead()->AddUndoDelete(pTrim); // 반드시 extract후 실행
				}
			}break;
		}
		if(pEle)
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		else
			pTrim->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pTrim->GetColorRGB());
	}
}

//////////////////////////////////////////////////////////
//// Extend
////////////////////////////////////////////////////////
CCreateExtend::CCreateExtend(void)
{
}

CCreateExtend::CCreateExtend(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateTrim"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pFind2nd = NULL;
	m_pFind1st = NULL;

	CString str;
	SetCreateMessage(0,IDS_MESSAGE_112);
	SetCreateMessage(1,IDS_MESSAGE_97);
	str = _T("**CCreateExtend-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CCreateExtend::~CCreateExtend(void)
{
		CString str= _T("**CCreateExtend-End");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateExtend::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 1:
		{
			if(m_pFind1st->GetShapeType() == ENT_LINE)
			{
				double ang = ((CLine*)m_pFind1st)->GetAngle();
				CDPoint pt21 = m_pFind1st->GetOriginPoint().Rotate(ang,1e10);
				CDPoint pt22 = m_pFind1st->GetOriginPoint().Rotate(ang,-1e10);
				MyELEMENT ele;
				g_DetectLine2In(m_pView->ViewLeft,m_pView->ViewBottom,m_pView->ViewRight,m_pView->ViewTop,
					pt21.x,pt21.y,pt22.x,pt22.y,ele);
				CDraw * pDraw;

				pDraw = m_pFind1st->CreateEle();
				pDraw->SetPoint(CDPoint(ele.ptStart.x,ele.ptStart.y),TRUE);
				pDraw->SetPoint(CDPoint(ele.ptEnd.x,ele.ptEnd.y),FALSE);

				m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Extract(m_pFind1st);
				m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo = m_pDArray->m_pUndo->SaveUndo(pDraw);
				m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
				m_pFind1st = NULL;
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
	}
}
void CCreateExtend::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
		CDPoint ptPick;
		int cnt;
		if(m_iLBtnCount == 0)
		{
			m_pFind1st = FindItem(FIND_NEAR,pt,m_pt1st,cnt,MY_LINE+MY_ARC);
			if(m_pFind1st)
			{
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				if(m_pFind1st->GetPoint(TRUE).Length(m_pt1st) < m_pFind1st->GetPoint(FALSE).Length(m_pt1st))
					m_modeExt = 0;
				else
					m_modeExt = 1;
				m_pFind1st->SetSelected(TRUE);
				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			}
		}
		else
		{
			int snap;
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = m_pView->snap;
			snap = 0;
			m_pFind2nd =	FindItem(snap,pt,ptPick,cnt,MY_LINE+MY_ARC);
			if((m_pFind2nd) || (snap == 0))
			{
				ProcessInput(ptPick,m_pFind1st,FALSE);
				m_pFind1st = NULL;
			}
		}
	return;
}

bool CCreateExtend::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 1)
		{
			m_pFind1st->ClearSelect();
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColorRGB());
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			rt = false;
	}
	return rt;
}

void CCreateExtend::ProcessInput(CDPoint pt,CDraw * pSel,BOOL bKeyIn)
{
	CDraw * pDraw;
	CDPoint ptint;
	double lng;
	pSel->IsPtOnLine(pt,ptint,lng);
	pDraw = pSel->CreateEle();
	if(pt.Length(pDraw->GetPoint()) < pt.Length(pDraw->GetPoint(FALSE)))
		pDraw->SetPoint(ptint,TRUE);
	else
		pDraw->SetPoint(ptint,FALSE);

	ptint.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	pSel->SetSelected(FALSE);
	pSel->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_HIDDEN);
	m_pDArray->GetAt(pSel->GetLayer())->GetHead()->Extract(pSel);
	m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Add(pDraw);
	pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
	m_pUndo = m_pDArray->m_pUndo->SaveUndo(pDraw);
	m_pUndo->GetHead()->AddUndoDelete(pSel);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}
BOOL CCreateExtend::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 1)
	{
		double x,y;
		if(IsNumeric_XY(str,x,y,TRUE))
			ProcessInput(CDPoint(x,y),m_pFind1st,FALSE);
	}
	return TRUE;
}

//////////////////////////////////////////////////////////
//// Arc2Circle
////////////////////////////////////////////////////////
CCreateArc2Circle::CCreateArc2Circle(void)
{
}

CCreateArc2Circle::CCreateArc2Circle(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateTrim"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pFind1st = NULL;

	CString str;
	SetCreateMessage(0,IDS_MESSAGE_98);
	str = _T("**CCreateArc2Circle-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CCreateArc2Circle::~CCreateArc2Circle(void)
{
	CString str= _T("**CCreateArc2Circle-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateArc2Circle::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	CDPoint ptPick;
	int cnt;
	CDraw * pDraw;
	m_pFind1st = FindItem(FIND_NEAR,pt,m_pt1st,cnt,MY_ARC);
	if(m_pFind1st)
	{
		pDraw = new CCircle(m_pView,((CArc*)m_pFind1st)->GetOriginPoint(),((CArc*)m_pFind1st)->GetRadius());
		pDraw->SetProperty(m_pView);
		m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_HIDDEN);
		m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Add(pDraw);
		m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
		pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
		m_pUndo = m_pDArray->m_pUndo->SaveUndo(pDraw);
		m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
	}
	return;
}

bool CCreateArc2Circle::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		rt = false;
	}
	return rt;
}

//////////////////////////////////////////////////////////
//// Spline2Arc
////////////////////////////////////////////////////////
CCreateSpline2Arc::CCreateSpline2Arc(void)
{
}

CCreateSpline2Arc::CCreateSpline2Arc(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateTrim"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pFind1st = NULL;

	CString str;
	SetCreateMessage(0,IDS_MESSAGE_177);
	str = _T("**CCreateSpline2Arc-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CCreateSpline2Arc::~CCreateSpline2Arc(void)
{
	CString str= _T("**CCreateSpline2Arc-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateSpline2Arc::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	CDPoint ptPick;
	int cnt;
	CArc * pArc;
	m_pFind1st = FindItem(FIND_NEAR,pt,m_pt1st,cnt,MY_SPLINE);
	if(m_pFind1st)
	{
		CDPoint pt1,pt2,pt3,ptcen;
		double rad;
		pt1 = ((CSpline_NURBS*)m_pFind1st)->GetPoint();
		pt2 = ((CSpline_NURBS*)m_pFind1st)->GetMiddlePoint();
		pt3 = ((CSpline_NURBS*)m_pFind1st)->GetPoint(FALSE);
		g_GetCen_3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,ptcen.x,ptcen.y,rad);
//		GetCenptRad(
		pArc = new CArc(GetColor(),GetLayer(),ptcen,rad,pt1,pt3);
		double a1,a2,a3;
		a3 = ptcen.Angle(pt2);
		a1 = pArc->GetBetweenAng();
		a2 = pArc->GetBetweenAng(a3);
		if(a2 > a1)
		{
			pArc->SwapAngleOnly();
			pArc->SetRect();
		}
		pArc->SetProperty(m_pView);
		m_pDArray->GetAt(pArc->GetLayer())->GetHead()->Add(pArc);
		pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(pArc);
	}
	return;
}

bool CCreateSpline2Arc::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		rt = false;
	}
	return rt;
}

////////////////////////////////////////////////////////////
//  2015 03/22
//  요소를 자릅니다
//
/////////////////////////////////////////////////////////////

CCreateBreak::CCreateBreak(void)
{
}

CCreateBreak::CCreateBreak(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateTrim"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_mask = MY_LINE | MY_CIRCLE | MY_ARC | MY_LWPOLYLINE | MY_POLYLINE;
	m_mode = mode;
	SetMessageNo();
	m_pFind2nd = NULL;
	m_pFind1st = NULL;
}

void CCreateBreak::SetMessageNo()
{
	CString str;
	SetCreateMessage(0,IDS_MESSAGE_99);
	SetCreateMessage(1,IDS_MESSAGE_100);
	str = _T("**CCreateBreak-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_iLBtnCount = m_mode;

	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CCreateBreak::~CCreateBreak(void)
{
		CString str= _T("****CCreateBreak-Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CCreateBreak::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	CDPoint ptPick;
	int cnt;
	if(m_iLBtnCount == 0)
	{
		int snap;
		if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) >= 1))
			snap = FIND_NONE;
		else
			snap = m_pView->snap;
		m_pFind1st = FindItem(snap,pt,m_pt1st,cnt,g_GetDrawItemMask());
		if(m_pFind1st || (cnt >= 0))
		{
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}
	}
	else
	{
		m_pFind2nd =	FindItem(FIND_NEAR,pt,ptPick,cnt, m_mask);
		if(m_pFind2nd)
		{
			CDPoint ptint;
			double lng;
			CDraw * pDraw;
			short col;
			if(m_pFind2nd->IsPtOnLine(ptPick,ptint,lng))
			{
				if((m_pFind2nd->GetColorNo() == COLOR_RED) || (m_pFind2nd->GetColorNo() == 10))
						col = COLOR_YELLOW;
					else
						col = COLOR_RED;
				if(m_mode == 0)
					ptint = m_pt1st;
				ptint.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
				m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				m_pDArray->GetAt(m_pFind2nd->GetLayer())->GetHead()->Extract(m_pFind2nd);
				switch(m_pFind2nd->GetShapeType())
				{
					case ENT_ARC:
					case ENT_LINE:
					{
						CDrawLinkProperty * pGrp;
						pGrp = new CDrawLinkProperty();
						pDraw = m_pFind2nd->CreateEle();
						pDraw->SetPoint(ptint,FALSE);
						pDraw->SetColor(col);
						m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Add(pDraw);
						pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
						pGrp->GetHead()->AddUndo(pDraw);

						pDraw = m_pFind2nd->CreateEle();
						pDraw->SetPoint(ptint,TRUE);
						m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Add(pDraw);
						pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
						pGrp->GetHead()->AddUndo(pDraw);
						m_pDArray->m_pUndo->SaveUndo(pGrp);
						pGrp->GetHead()->AddUndoDelete(m_pFind2nd);
					}break;
					case ENT_CIRCLE:
					{
						pDraw = new CArc(m_pFind2nd->GetColorNo(),m_pFind2nd->GetLayer(),m_pFind2nd->GetOriginPoint(),m_pFind2nd->GetRadius(),ptint,ptint);
						m_pDArray->GetAt(pDraw->GetLayer())->GetHead()->Add(pDraw);
						pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
						m_pUndo = m_pDArray->m_pUndo->SaveUndo(pDraw);
						m_pUndo->GetHead()->AddUndoDelete(m_pFind2nd);
					}break;
					case ENT_LWPOLYLINE:
					{
						CLWPolyLine * p1,* p2;
						p1 = new CLWPolyLine();
						p2 = new CLWPolyLine();
						p1->SetEntityHeader(m_pFind2nd->GetHeader());
						p2->SetEntityHeader(m_pFind2nd->GetHeader());
						p1->SetColor(col);
						((CLWPolyLine*)m_pFind2nd)->Divide(&ptPick,ptint,p1,p2,0.2);
						m_pDArray->GetAt(p1->GetLayer())->GetHead()->Add(p1);
						m_pDArray->GetAt(p2->GetLayer())->GetHead()->Add(p2);
						p1->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,p1->GetColorRGB());
						p2->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,p2->GetColorRGB());
						ptint.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
						m_pUndo = m_pDArray->m_pUndo->SaveUndo(p1);
						m_pUndo = m_pDArray->m_pUndo->SaveUndo(p2);
						m_pUndo->GetHead()->AddUndoDelete(m_pFind2nd);
					}break;
				}
			}
			else
			{
				ptint.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
				SendMessageCommand(MSG_ERROR,IDS_ERR_OUT_BND);
			}
			m_pFind2nd = NULL;
		}
	}
	return;
}

bool CCreateBreak::Escape(int mode)
{
	bool rt = true;
	if(mode == RT_ESC)
		rt = false;
/*
	bool rt = true;
	if(m_iLBtnCount == 1)
	{
		m_pt1st.PlotEntity(m_pView,GetViewHDC(),COLOR_HIDDEN);
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
		rt = false;
*/
	return rt;
}

BOOL CCreateBreak::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	if(m_iLBtnCount == 0)
	{
		double x,y;
		if(IsNumeric_XY(str,x,y,TRUE))
		{
			m_pt1st.x = x;
			m_pt1st.y = y;
			m_pt1st.PlotEntity(m_pView,GetViewHDC(),RGB(0,255,0));
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	return TRUE;
}




