#include "StdAfx.h"
#include "CreateCLGroup.h"
#include "../mydraw/globalset_draw.h"
#include "../mydraw/PolyLine.h"
#include "../mydraw/lwPolyLine.h"
#include "../mydraw/spline_nurbs.h"
#include "../mydraw/ellipse.h"

#include "resource.h"

CCreateCLGroup::CCreateCLGroup(void)
{
	m_bClose = true;
	m_pDrawStart = m_pDrawEnd = NULL;
	m_pDraw2nd = NULL;
	m_NoSel = 0;
	m_pInforOrg = NULL;
	m_modeAdd = AUTOCUT_SQC;
}

CCreateCLGroup::~CCreateCLGroup(void)
{
	if(m_pDraw2nd)
	{
		m_pDraw2nd->ClearSelect(TRUE);
		m_pDraw2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pDraw2nd->GetColorRGB());
	}
	if(m_pInforOrg)
		delete m_pInforOrg;
	m_pInforOrg = NULL;
	RemoveFirstAndEnd();
	m_NoSel = 0;
}

void CCreateCLGroup::RemoveFirstAndEnd()
{
	if(m_pDrawStart)
	{
		if((m_pDrawStart->GetShapeTypeBits()) & (MY_LINE|MY_ARC|MY_CIRCLE))
			delete m_pDrawStart;
	}
	if(m_pDrawEnd)
	{
		if((m_pDrawEnd->GetShapeTypeBits()) & (MY_LINE|MY_ARC|MY_CIRCLE))
			delete m_pDrawEnd;
	}
	m_pDrawStart = m_pDrawEnd = NULL;
	m_NoSel = 0;
}


CDraw * CCreateCLGroup::SearchStartElement(CDPoint ptBase,CDPoint & ptInt)
{
	CDraw * pDraw;
	double lng = 1e7;
	pDraw = m_pDArray->FindNear(ptBase,ptInt,lng);
	if(pDraw)
	{
		pDraw->SetSecond();
		pDraw->SetSelected();
	}
	return pDraw;
}


CDPoint CCreateCLGroup::GetFirstAndEndCloseCut(CCl_Group * pCl,CDPoint ptStart,CDraw * pFirst)
{
	CDPoint ptTemp,ptE,ptS;
	double lng;
	double angEle;
	int ipath = pCl->GetCondition()->GetTurnType();
	ptS = pFirst->GetPoint();
  ptE = pFirst->GetPoint(FALSE);
	angEle =  ptS.Angle(ptE); // 시작 요소 벡터
	RemoveFirstAndEnd();
/*	if(pCl->GetCondition()->GetPathType() == PATH_PUNCH_JOIN)
	{
		double ang;
		CLine line;
		CDPoint ptInt;
		ELEMENT ele;
		line.SetPoint(ptStart);
		line.SetPoint(ptNear,FALSE);
		ang = fabs(g_GetAngleJoinCutApp());
		if(pCl->GetCondition()->GetTurnType() == TURN_LEFT)
			ang = -ang;
		ang *= PI_RAD;

		line.Rotate(ptStart,ang);
		line.Intersection(pFirst,ptNear,ptNear,ele);
	}
*/	
	switch(pFirst->GetShapeType())
	{
		case ENT_LINE:
		{
			pFirst->IsColseFind(ptStart,m_ptStart,lng);
			m_ptFar = ((CLine*)pFirst)->GetDirectionTool(ipath,ptStart,m_ptStart,m_ptEnd);
			m_pDrawStart = pFirst->CreateEle();
			m_pDrawStart->SetPoint(m_ptStart);
			m_pDrawStart->SetPoint(m_ptFar,FALSE);

			m_pDrawEnd = pFirst->CreateEle();
			m_pDrawEnd->SetPoint(m_ptEnd);
			m_pDrawEnd->SetPoint(m_ptStart,FALSE);
		}break;
		case ENT_ARC:
		{
			pFirst->IsColseFind(ptStart,m_ptStart,lng);
			BOOL bstart = ((CArc*)pFirst)->GetDirectionTool(ipath,ptStart,m_ptStart,m_ptFar,m_ptEnd);
			if(pFirst->GetDir() == bstart)
			{
				m_pDrawStart = pFirst->CreateEle();
				m_pDrawStart->SetPoint(m_ptStart,TRUE);
				m_pDrawEnd = pFirst->CreateEle();
				m_pDrawEnd->SetPoint(m_ptStart,FALSE);
			}
			else
			{
				m_pDrawStart = pFirst->CreateEle();
				m_pDrawStart->SetPoint(m_ptStart,FALSE);
				m_pDrawStart->SwapData();
				m_pDrawEnd = pFirst->CreateEle();
				m_pDrawEnd->SetPoint(m_ptStart,TRUE);
				m_pDrawEnd->SwapData();
			}
		}break;
		case ENT_SPLINE:
		{
			CDraw * pFind;
			CLWPolyLine * pPline;
			CDPoint ptTemp,spt,ept;
			BOOL brvs;
			double l1,l2;
			pPline = ((CSpline_NURBS*)pFirst)->GetPolyLine();
			m_pDrawStart = new CLWPolyLine();
			m_pDrawEnd = new CLWPolyLine();
			m_pDrawStart->SetEntityHeader(pPline->GetHeader());
			m_pDrawEnd->SetEntityHeader(pPline->GetHeader());
			POSITION pos;
			pos = ((CLWPolyLine*)pPline)->NearPointPosition(&ptStart,spt,l1,l2);
			brvs = ((CLWPolyLine*)pPline)->GetDirectionTool(pos,ipath,ptStart,spt,ept);
			if(brvs == TRUE)
			{
				pPline->Divide(&ptStart,ptTemp,(CLWPolyLine *)m_pDrawStart,(CLWPolyLine *)m_pDrawEnd,0.2);
				((CLWPolyLine *)m_pDrawStart)->Reverse();
				((CLWPolyLine *)m_pDrawEnd)->Reverse();
			}

			else
				pPline->Divide(&ptStart,m_ptStart,(CLWPolyLine *)m_pDrawEnd,(CLWPolyLine *)m_pDrawStart,0.2);
			m_ptStart =  m_pDrawStart->GetPoint(TRUE);
			m_ptFar = m_pDrawStart->GetPoint(FALSE);
			m_ptEnd = m_pDrawEnd->GetPoint(TRUE);
		}break;
/*		case ENT_ELLIPSE:
		{
			CDraw * pFind;
			CDraw * pPline;
			pPline = ((CEllipse*)pFirst)->GetPolyLine();
			pFind = ((CPolyLine*)pPline)->FindPerpendicular(ptStart,ptNear,lng);
			ptNear = GetFirstAndEndCloseCut(pCl,ptStart,pFind);
			m_pDrawStart = pFirst;
			m_pDrawEnd = pFind;
			m_ptStart = ptNear;
		}break;
		case ENT_LWPOLYLINE:
		case ENT_POLYLINE:
		{
			CDraw * pFind;
			pFind = ((CPolyLine*)pFirst)->FindPerpendicular(ptStart,ptNear,lng);
			ptNear = GetFirstAndEndCloseCut(pCl,ptStart,pFind);
			m_pDrawStart = pFirst;
			m_pDrawEnd = pFind;
			m_ptStart = ptNear;
		}break;
*/
	}
#ifdef _DEBUG
	m_ptStart.PlotEntity(m_pView,g_hdcView,RGB(255,0,0));
#endif
	return m_ptStart;
}

BOOL CCreateCLGroup::ChainPolygon(int color,CCl_Group * pCl,CDPoint ptPick,CDPoint * ptStart,CDraw * pDraw2nd,BOOL bIn)
{
	BOOL rt = FALSE;
	CPtrList list;
	CPolyLine * pPoly ;
	CDraw * pDraw,* pNew;
	g_pDArray->ChainSelectAll(2,NULL,NULL,pDraw2nd,m_pSel,&list,rt);
	pPoly = new CPolyLine(m_pView);
	POSITION pos;
	pos = list.GetHeadPosition();
	while (pos != NULL)
	{
		pDraw = (CDraw*)list.GetNext(pos);
		pDraw->ClearSelect();
		pNew = pDraw->CreateEle();
		pPoly->AddVertex(pNew);
	}
	double lngNor = 0.2;
	pPoly->Adjust(ptPick);
	pPoly->SetRect();
	pPoly->Explode_InPLine();
	rt = pPoly->IsClosed();
	if(rt == TRUE)
	{
		CDPoint ptPer;
		double lng;
		if(ptStart)
		{
			CDPoint ptCen;
			lng = pPoly->GetArea(ptCen);
#ifdef _DEBUG
			ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
			pPoly->GetPerpendicular(*ptStart,ptPer,lng);
			lng = ptPer.Angle(*ptStart);
			ptPick = ptPick.Rotate(lng,lngNor);
			pPoly->Chain(pCl,ptPick,ptPer);
		}
		else
		{
			lng = pPoly->GetArea(m_pt1st);
#ifdef _DEBUG
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
			CDraw * pPer;
			pPer = pPoly->FindPerpendicular(ptPick,ptPer,lng);
			ptPer = pPer->GetNearPoint(m_pt1st);
			if(pPer->GetShapeType() == ENT_LINE)
			{
				lng = ptPer.Angle(m_pt1st);
				ptPer = pPer->GetNearPoint(ptPick);
				m_pt1st = ptPer.Rotate(lng,lngNor);
			}
			else
			{
				ptPer = pPer->GetNearPoint(ptPick);
				lng = ptPer.Angle(pPer->GetOriginPoint());
				m_pt1st = ptPer.Rotate(lng,lngNor);
			}

			if(pPoly->IsIn(m_pt1st))
			{
				if(bIn != TRUE)
					m_pt1st = ptPer.Rotate(lng+PI,lngNor);
				pCl->PLine2CL(pPoly,&m_pt1st,&ptPer);
			}
			else
			{
				if(bIn == TRUE)
					m_pt1st = ptPer.Rotate(lng+PI,lngNor);
				pCl->PLine2CL(pPoly,&m_pt1st,&ptPer);
			}
		}
	}
	delete pPoly;

	return rt;
}

BOOL CCreateCLGroup::Chain(int color,CCl_Group * pCl,CDPoint ptStart,CDraw * pDraw2nd)
{
	BOOL rt=FALSE;
	CDPoint ptNear;
	if(pCl->GetSize() == 0)
	{
		ptNear = GetFirstAndEndCloseCut(pCl,ptStart,pDraw2nd);
		rt = m_pDArray->ChainElement(color,pCl,ptNear,m_ptFar,m_ptEnd,m_pDrawStart,m_pDrawEnd,pDraw2nd,&m_ArrSel);
	}
	else
	{
		CDraw * pEle;
		pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		bool bJoin;
		bJoin = m_pDArray->IsJoinElement(color,pCl,pCl->GetTail()->GetData(),pEle,pCl->GetTail()->GetXYPoint(),1e5);
		if(bJoin == false)
		{
			ClearAllSelected(&m_ArrSel);
			return -1;
		}
		ptNear = pCl->GetAt(pCl->GetSize()-1)->GetXYPoint();

		ClearAllSelected(&m_ArrSel);
		pEle->SetSelected(TRUE);
		rt = m_pDArray->ChainElement(color,pCl,ptNear,m_ptFar,m_ptEnd,NULL,m_pDrawEnd,pDraw2nd,&m_ArrSel,false);
//		pEle->ClearSelect(TRUE);
		m_NoSel = 0;
	}

	if(rt == TRUE)
	{
///////////////////     Completed to chain
		m_pDArray->ClearAllFlag();
		delete m_pDrawStart;
		delete m_pDrawEnd;
		m_pDrawStart = NULL;
		m_pDrawEnd = NULL;
		rt = TRUE;
	}
	else if(rt == CL_JOIN_TWO_MORE)
	{    // 두요소 이상 연결 되어 있을때
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_MULTI_SEL);
		MessageBeep((WORD)1);
		CDraw * pEle,* pTemp;
		REALRECT rect;
		rect.left = DBL_MAX;
		rect.bottom = DBL_MAX;
		rect.right = -DBL_MAX;
		rect.top = -DBL_MAX;
		int size = m_ArrSel.GetSize();
		pEle = (CDraw*)m_ArrSel.GetAt(0);
		pEle->SetSelected(true);
		for(int i=0; i < size; i++)
		{
			pTemp = (CDraw*)m_ArrSel.GetAt(i);
			rect.left = __min(rect.left, pTemp->GetPoint().x);
			rect.left = __min(rect.left, pTemp->GetPoint(FALSE).x);
			rect.right = __max(rect.right, pTemp->GetPoint().x);
			rect.right = __max(rect.right, pTemp->GetPoint(FALSE).x);

			rect.bottom = __min(rect.bottom, pTemp->GetPoint().y);
			rect.bottom = __min(rect.bottom, pTemp->GetPoint(FALSE).y);
			rect.top = __max(rect.top, pTemp->GetPoint().y);
			rect.top = __max(rect.top, pTemp->GetPoint(FALSE).y);
		}
		g_SendMessageGL_VIEW(EMT_ZOOM_WINDOW_RECT,&rect);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
		m_iLBtnCount = 10;
		m_NoSel = 0;
	}
	else
	{
///////////////////     fault to chain
		rt = -1;
	}
	return rt;
}

BOOL CCreateCLGroup::ChainOpen(int color,CCl_Group * pCl,CDPoint ptNear,CDPoint ptStart,CDPoint ptEnd,CDraw * pDraw1st,CDraw * pDraw2nd)
{
	BOOL rt=FALSE;
	CDPoint ptFar;
	int mode;
	if(pCl->GetSize() == 0)
	{
		ASSERT(pDraw1st);
 		ptFar = pDraw1st->FarPoint(&ptStart,mode);
		if(mode == 0)
			pDraw1st->SwapData();

		if(pDraw2nd)
		{
			m_ptEnd = pDraw2nd->FarPoint(&ptEnd,mode);
			if(mode == 1)
				pDraw2nd->SwapData();
			rt = m_pDArray->ChainElement(color,pCl,ptNear,ptFar,m_ptEnd,pDraw1st,pDraw2nd,NULL,&m_ArrSel);
		}
		else
		{
			rt = m_pDArray->ChainElement(color,pCl,ptNear,ptFar,m_ptEnd,pDraw1st,NULL,NULL,&m_ArrSel);
		}
	}
	else
	{
		CDraw * pEle;
		pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		bool bJoin;
		bJoin = m_pDArray->IsJoinElement(color,pCl,pCl->GetTail()->GetData(),pEle,pCl->GetTail()->GetXYPoint(),1e5);
		if(bJoin == false)
			return -1;
		ptNear = pCl->GetAt(pCl->GetSize()-1)->GetXYPoint();

		ClearAllSelected(&m_ArrSel);
		pEle->SetSelected(TRUE);
		rt = m_pDArray->ChainElement(color,pCl,ptNear,ptStart,ptEnd,pDraw1st,pDraw2nd,NULL,&m_ArrSel,false);
//		pEle->ClearSelect(TRUE);
		m_NoSel = 0;
	}



	if(rt == TRUE)
	{
///////////////////     Completed to chain
		if(pDraw2nd)
			pDraw2nd->SetSelected(false);
		m_pDArray->ClearAllFlag();
		rt = TRUE;
	}
	else if(rt == CL_JOIN_TWO_MORE)
	{
		rt = CL_JOIN_TWO_MORE;  // 두요소 이상 연결 되어 있을때
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_MULTI_SEL);
		MessageBeep((WORD)1);
		CDraw * pEle,* pTemp;
		REALRECT rect;
		rect.left = DBL_MAX;
		rect.bottom = DBL_MAX;
		rect.right = -DBL_MAX;
		rect.top = -DBL_MAX;
		int size = m_ArrSel.GetSize();
		pEle = (CDraw*)m_ArrSel.GetAt(0);
		pEle->SetSelected(true);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
		for(int i=0; i < size; i++)
		{
			pTemp = (CDraw*)m_ArrSel.GetAt(i);
			rect.left = __min(rect.left, pTemp->GetPoint().x);
			rect.left = __min(rect.left, pTemp->GetPoint(FALSE).x);
			rect.right = __max(rect.right, pTemp->GetPoint().x);
			rect.right = __max(rect.right, pTemp->GetPoint(FALSE).x);

			rect.bottom = __min(rect.bottom, pTemp->GetPoint().y);
			rect.bottom = __min(rect.bottom, pTemp->GetPoint(FALSE).y);
			rect.top = __max(rect.top, pTemp->GetPoint().y);
			rect.top = __max(rect.top, pTemp->GetPoint(FALSE).y);
		}
		g_SendMessageGL_VIEW(EMT_ZOOM_WINDOW_RECT,&rect);
		m_iLBtnCount = 11;
		m_NoSel = 0;
	}
	else
	{
///////////////////     fault to chain
		rt = FALSE;
	}
	return rt;
}

void CCreateCLGroup::ClConvert(CCl_Group * pCl)
{
/*		CDraw * pEle;
		CWinApp *pApp = AfxGetApp();
		CString str = pApp->GetProfileString(_T("GLUE_SET"),_T("LENGTH"),_T("3."));
		CString stGlueOn = pApp->GetProfileString(_T("GLUE_SET"),_T("ON"),_T("M50"));
		CString stGlueOff = pApp->GetProfileString(_T("GLUE_SET"),_T("OFF"),_T("M60"));

		double lng = fabs(_wtof(str));
		if(lng > 0)
		{
			CDPoint pt;
			pEle = pCl->GetEntityData()->SplitEnt(lng,pt);
			if(pEle)
			{
				CDraw * pAdd;
				pAdd = pEle->CreateEle();
				pEle->SetStringMisc(stGlueOff);
				if(pEle->Add(pAdd,pt) == FALSE)
					pCl->GetEntityData()->SetTail(pAdd);
			}
		}
		else
		{
			pEle = pCl->GetEntityData()->m_pTail;
			pEle->SetStringMisc(stGlueOff);
		}
		pCl->GetEntityData()->SetTable(&m_pDArray->m_Table);
//		m_pDArray->GetAtCL(m_pView->layer)->Add(pCl);
*/
}

