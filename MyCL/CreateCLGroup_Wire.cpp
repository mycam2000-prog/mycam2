#include "StdAfx.h"
#include "../mydraw/PolyLine.h"
#include "../mydraw/lwPolyLine.h"
#include "../mydraw/spline_nurbs.h"
#include "../mydraw/ellipse.h"
#include "../mydraw/global_draw.h"
#include "../mydraw/insert.h"

#include "CreateCLGroup_wire.h"
#include "global_wire.h"
#include "resource.h"

CCreateCLGroup_Wire::CCreateCLGroup_Wire(void)
{
	m_bClose = true;
	m_pDrawStart = m_pDrawEnd = NULL;
	m_pSelArr = m_pDraw2nd = NULL;
	m_NoSel = 0;
	m_pInforOrg = NULL;
	m_modeAdd = AUTOCUT_SQC;
	m_nColSkip = NONE_SKIP_CHAIN;
	m_b4Axis = m_bBoth = m_bProcess4axis = FALSE;
	m_pGroup = m_pOrigin = m_p4AxisCl = NULL;
	m_pHiArrow = NULL;
	m_pHiArrow_old = NULL;
	m_bDraw_ArrowOn = true;
	m_pCircle = NULL;
}

CCreateCLGroup_Wire::~CCreateCLGroup_Wire(void)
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
	CDraw * pDraw;
	for(int i=0; i < m_arrChain.GetCount(); i++)
	{
		pDraw = (CDraw*)m_arrChain[i];
		pDraw->ClearSelect();
	}
	m_arrChain.RemoveAll();
	ClearOverLap_Array();

	if(m_pCircle)
	{
		m_pCircle->glPlotEntity_Direct(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
		delete m_pCircle;
	}
	m_NoSel = 0;
	if(m_pGroup)
		delete m_pGroup;
	if(m_pOrigin)
		delete m_pOrigin;
	if(m_p4AxisCl)
		delete m_p4AxisCl;

	m_pGroup = m_pOrigin = m_p4AxisCl = NULL;

}

void CCreateCLGroup_Wire::ClearOverLap_Array()
{
	CDraw * pDraw;
	for(int i=0; i < m_arrOverLap.GetCount(); i++)
	{
		pDraw = (CDraw*)m_arrOverLap[i];
		pDraw->ClearSelect();
	}
	m_arrOverLap.RemoveAll();
}

void CCreateCLGroup_Wire::Set_Selected_OverLap_Array()
{
	CDraw * pDraw;
	for(int i=0; i < m_arrOverLap.GetCount(); i++)
	{
		pDraw = (CDraw*)m_arrOverLap[i];
		pDraw->SetSelected();
	}
//	m_arrOverLap.RemoveAll();
}

BOOL CCreateCLGroup_Wire::Make4Axis(double tol,CCl_Group * pGxy,CCl_Group * pGuv)
{
	BOOL rt;
	rt = pGxy->Make4Axis(pGuv,tol,TRUE);
	if(rt == TRUE)
	{
		m_bProcess4axis = FALSE;
		pGxy->SetAxis(AXIS_4);
		pGxy->SetUVElement_4Axis(0);
		pGxy->SetSelected(false);
//		pGxy->Remove_CallList();
		pGxy->SetDisplayDirty();
		pGxy->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGxy->GetColorRGB());
		CString str;
		int zz = str.Find(_T("*"));
		if(pGxy->GetConditionName().Find(_T("*")) == 0)
			DrawEjectPin_Arrow(pGxy->GetHomeStartPoint(),pGxy->GetAt(NO_ARROW_ELE));
	}
	return rt;
}

void CCreateCLGroup_Wire::DrawEjectPin_Arrow(CDPoint ptBase, CCl_Ele * pXY)
{
	double ang;
	CDPoint ptMove,ptp,ptm;
	CDraw * pbtm;
	CDPoint pt,ptuv;
	pbtm = pXY->GetElement();
	pt = pbtm->GetPoint();
	ptuv = pXY->GetElement4()->GetPoint();

	ptMove = pXY->GetElement()->GetNearPoint(ptuv);
	if(pt.Length(ptMove) < ZERO)
	{
		pbtm = pXY->GetNext()->GetElement();
		pt = pbtm->GetPoint();
		ptuv = pXY->GetNext()->GetElement4()->GetPoint();
	}
	ang = pt.Angle(ptuv);
	ptMove = pbtm->GetMiddlePoint();
	ptp = ptMove.Rotate(ang-PI_HARF,LNG_MOVE_WIDTH);
	ptm = ptMove.Rotate(ang+PI_HARF,LNG_MOVE_WIDTH);
	if(ptBase.Length(ptp) > ptBase.Length(ptm))
		ptMove = ptp;
	else
		ptMove = ptm;

	ptMove = ptMove.Rotate(ang,LNG_ARROW);

	CInsert * ins;
	ins = new CInsert();
	CDrawLinkProperty * pBlock;
	pBlock = m_pDArray->FindBlockHandle(NO_EJECTOR_PIN);
	ASSERT(pBlock);
	ins->SetBlockHeader(pBlock->GetBlockHeader());
	ins->SetBlockHandle(NO_EJECTOR_PIN);
	ins->SetBlock(pBlock);
	ins->SetMovePoint(ptMove.x,ptMove.y,ptMove.z,1,1,1,ang,true);
	ins->SetRect();
	ins->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
	m_pDArray->GetAt(NO_LAYER_ARROW)->GetHead()->Add(ins);
}



BOOL CCreateCLGroup_Wire::FinishProcess_4Axis(CCl_Group ** pxy,CCl_Group ** puv)
{
	BOOL rt;
	rt = Make4Axis(GetTolerance4Axis(),pxy[0],puv[0]);
	if(rt == FALSE)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_10);
	delete puv[0];
	puv[0] = NULL;
	return rt;
}

void CCreateCLGroup_Wire::Make_Cl_Group(CCl_Group ** pGrp,CPtrArray * pArr)
{
TRACE(_T("[Make_Cl_Group] Cl_Group.Size()=%d\n"),pArr->GetCount());
	pGrp[0] = new CCl_Group();
	if(m_nCutMode == COPY_CUT)
		pGrp[0]->GetCondition()->CopyData(m_pOrigin->GetCondition());
	else
		pGrp[0]->GetCondition()->SetData(m_pInforOrg);

	pGrp[0]->SetHomeStartPoint(m_ptStart);
	pGrp[0]->SetCutType(CLOSE_CUT);
	pGrp[0]->GetCondition()->SetAppCode_to_MainCnd(g_IsFirstCnd_Approach());

	GetFirstAndEndCloseCut(pGrp[0],m_ptStart,m_pDraw2nd);
	pArr->InsertAt(0,m_pDrawStart);
	pArr->Add(m_pDrawEnd);
	pGrp[0]->AddCPtrArray(pArr);

	pArr->RemoveAt(pArr->GetCount()-1);
	pArr->RemoveAt(0);
#ifdef _DEBUG
		CDraw * pDraw;
		for(int i=0; i < pArr->GetCount(); i++)
		{
			pDraw = (CDraw*)pArr->GetAt(i);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(255,0,0));
		}
#endif
	delete m_pDrawStart;
	delete m_pDrawEnd;
	m_pDrawStart = m_pDrawEnd  = NULL;

	pGrp[0]->CreateAll_Condition();
	DisplayCL_Offset(pGrp[0]);
	m_pDraw2nd->ClearSelect();
	ClearAllSelected(&m_ArrSel);
	ClearAllSelected(&m_arrChain);
//	pGrp[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),pGrp[0]->GetColorRGB());

}

void CCreateCLGroup_Wire::Make_Cl_Group_Open(int type,CCl_Group ** pGrp,CPtrArray * pArr)
{
TRACE(_T("[Make_Cl_Group] Cl_Group.Size()=%d\n"),pArr->GetCount());
	pGrp[0] = new CCl_Group();
	pGrp[0]->GetCondition()->SetData(m_pInforOrg);

	pGrp[0]->SetHomeStartPoint(m_ptStart);
	pGrp[0]->SetHomeEndPoint(m_ptEnd);
	pGrp[0]->SetCutType(type);
	pGrp[0]->GetCondition()->SetAppCode_to_MainCnd(g_IsFirstCnd_Approach());
	pGrp[0]->AddCPtrArray(pArr);
#ifdef _DEBUG
		CDraw * pDraw;
		for(int i=0; i < pArr->GetCount(); i++)
		{
			pDraw = (CDraw*)pArr->GetAt(i);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(255,0,0));
		}
#endif
	pGrp[0]->CreateAll_Condition();
	DisplayCL_Offset(pGrp[0]);
//	m_pFind1st->ClearSelect();
//	m_pFind2nd->ClearSelect();
	ClearAllSelected(&m_ArrSel);
	ClearAllSelected(&m_arrChain);

}


void CCreateCLGroup_Wire::Decide_Finish_Open(int type)
{
	if(m_b4Axis == TRUE)
	{
		if(m_bProcess4axis == TRUE)
		{
			Make_Cl_Group_Open(type,&m_p4AxisCl,&m_arrChain);
			FinishProcess_4Axis(&m_pGroup,&m_p4AxisCl);
			FinishProcess(m_pGroup);
			m_pGroup = m_p4AxisCl = NULL;
			m_iLBtnCount = PICK_POINT;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
		else
		{
			Make_Cl_Group_Open(type,&m_pGroup,&m_arrChain);
			m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),m_pGroup->GetColorRGB());
			m_bProcess4axis = TRUE;
		}
	}
	else
	{
			Make_Cl_Group_Open(type,&m_pGroup,&m_arrChain);
			m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),m_pGroup->GetColorRGB());
			if(((type == OPEN_CUT) || (type == OPEN_CUT_NONE_START)) 
				&& ((m_pGroup->GetCondition()->GetPathType() == PATH_ONE_WAY) 
				|| (m_pGroup->GetCondition()->GetPathType() == PATH_AUTO_ONE)))
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_OPEN_ONEWAY);
			FinishProcess(m_pGroup);
			m_pGroup = NULL;
			if(m_pFind1st)
				m_pFind1st->ClearSelect();
			m_pFind1st = NULL;
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}


void CCreateCLGroup_Wire::Decide_Finish_Circle(CCl_Group * pGrp)
{
	if(m_b4Axis == TRUE)
	{
		if(m_bProcess4axis == TRUE)
		{
			FinishProcess_4Axis(&m_pGroup,&m_p4AxisCl);
			FinishProcess(m_pGroup);
			m_pGroup = m_p4AxisCl = NULL;
			m_iLBtnCount = PICK_POINT;
			SetThreadBit(MY_POINT|MY_CIRCLE,true);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}
		else
		{
			m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),m_pGroup->GetColorRGB());
			m_iLBtnCount = PICK_PUNCH_4AXIS;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_bProcess4axis = TRUE;
		}
	}
	else
	{
			m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),m_pGroup->GetColorRGB());
			FinishProcess(m_pGroup);
			m_pGroup = NULL;
			SetThreadBit(MY_POINT|MY_CIRCLE,true);
			m_iLBtnCount = PICK_POINT;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
	}
}

void CCreateCLGroup_Wire::Draw_Circle_boundary(CDPoint ptCen,double rad)
{
	if(m_pCircle)
		m_pCircle->glPlotEntity_Direct(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
	else
		m_pCircle = new CCircle(ptCen,rad);
	m_rad_punch = rad;
	m_pCircle->SetRadius(fabs(m_rad_punch));
	m_pCircle->glPlotEntity_Direct(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(128,128,128));
	SendMessageCommand(MSG_DOUBLE,IDS_MESSAGE_CL_4,(PVOID)&m_rad_punch);
}


void CCreateCLGroup_Wire::Decide_Finish()
{
	if(m_b4Axis == TRUE)
	{
		if(m_bProcess4axis == TRUE)
		{
			Make_Cl_Group(&m_p4AxisCl,&m_arrChain);
			FinishProcess_4Axis(&m_pGroup,&m_p4AxisCl);
			FinishProcess(m_pGroup);
			m_pGroup = m_p4AxisCl = NULL;
			m_iLBtnCount = PICK_POINT;
			ClearOverLap_Array();
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			SetThreadBit(MY_POINT|MY_CIRCLE,true);
		}
		else
		{
			Make_Cl_Group(&m_pGroup,&m_arrChain);
			m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),m_pGroup->GetColorRGB());
			Set_Selected_OverLap_Array();
			m_iLBtnCount = PICK_PUNCH_4AXIS;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_bProcess4axis = TRUE;
		}
	}
	else
	{
			Make_Cl_Group(&m_pGroup,&m_arrChain);
			m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),m_pGroup->GetColorRGB());
			FinishProcess(m_pGroup);
			if((m_pGroup->GetCondition()->GetPathType() == PATH_PUNCH) && (m_bPunchPick == TRUE))
				{
					m_bDraw_ArrowOn = false;
					m_iLBtnCount = PICK_PUNCH_POSITION;
					m_ptCen = m_pGroup->GetAt(0)->GetXYPoint(FALSE);
					Draw_Circle_boundary(m_ptCen,m_rad_punch);
					SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(PICK_PUNCH_POSITION),(PVOID)&m_rad_punch);
				}
			else
			{
				m_pGroup = NULL;
				ClearOverLap_Array();
				m_iLBtnCount = PICK_POINT;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
				SetThreadBit(MY_POINT|MY_CIRCLE,true);
			}
	}
}


void CCreateCLGroup_Wire::FinishProcess(CCl_Group * pGrp)
{
	BOOL rt;
	if(m_nCutMode == CUT_OPEN_PER)
	{
		CCl_Ele * pEle;
		CDPoint pt;
		pEle = pGrp->GetHead();
		pt = pEle->GetElement()->GetNearPoint(pGrp->GetHomeStartPoint());
		pEle->SetXYPoint(pt,FALSE);
		pEle = pGrp->GetTail();
		pt = pEle->GetElement()->GetNearPoint(pGrp->GetHomeEndPoint());
		pEle->SetXYPoint(pt);
	}

	if(m_pDArray->GetAtCL(GetLayer())->GetSize() == 0)
	{
		if(g_isAutoChange_Origin() == TRUE)
		{
			CDPoint pt;
			pt = pGrp->GetHomeStartPoint();
			m_pView->Origin_X = pt.x;
			m_pView->Origin_Y = pt.y;
			m_pDArray->GetAt(m_pView->layer)->SetOriginPoint(pt);
			m_pDArray->GetAtCL(m_pView->layer)->MoveLinkHomeStartPoint(pt);
			SendMessageCommand(MSG_COMMAND_DEFAULT_PNT,GetCreateMessage(0),(PVOID)&pt);
			g_SendMessage_VIEW(EMT_REDRAW,NULL);
		}
	}

	m_pDArray->GetAtCL(GetLayer())->Add(pGrp,m_modeAdd);
	if(m_pDArray->GetAtCL(GetLayer())->GetSize() == 1)
		m_pDArray->GetAtCL(GetLayer())->SetLinkHomeStartPoint(pGrp->GetHomeStartPoint());
#ifdef _DEBUG
//	pGrp->PrintMessage(GetCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
//	pGrp->PrintMessageIndiData(GetCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
}

void CCreateCLGroup_Wire::RemoveFirstAndEnd()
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


CDraw * CCreateCLGroup_Wire::SearchStartElement(CDPoint ptBase,CDPoint & ptInt)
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

/////////////////////////////////
// 폐곡선에서 시작 요소를 수직하게 분할해서 두 요소로 생성 한다.
///////////////////////////////
CDPoint CCreateCLGroup_Wire::GetFirstAndEndCloseCut(CCl_Group * pCl,CDPoint ptStart,CDraw * pFirst)
{
	const double lng_min = 0.205;
	double lng,tlng;
	CDPoint ptTemp;
	ptTemp = pFirst->GetNearPoint(ptStart);
	if(m_pt_st_search.Length(pFirst->GetPoint()) < m_pt_st_search.Length(pFirst->GetPoint(FALSE)))
		pFirst->SwapData();

	tlng = pFirst->GetLength();
	lng = pFirst->GetLength(TRUE,ptTemp);
	if((lng < lng_min) || (fabs(tlng - lng) < lng_min))
		ptTemp = pFirst->GetMiddlePoint();
	else if(pFirst->IsPtOn(ptTemp) == FALSE)
		ptTemp = pFirst->GetMiddlePoint();

	m_pDrawStart = pFirst->CreateEle();
	m_pDrawStart->SetPoint(ptTemp,TRUE);
	m_pDrawEnd = pFirst->CreateEle();
	m_pDrawEnd->SetPoint(ptTemp,FALSE);
#ifdef _DEBUG
		m_pDrawStart->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
		m_pDrawEnd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,255,0));
#endif

	m_pDrawStart->SetRect();
	m_pDrawEnd->SetRect();
	return ptTemp;
}

BOOL CCreateCLGroup_Wire::ChainPolygon(int color,CCl_Group * pCl,CDPoint ptPick,CDPoint * ptStart,CDraw * pDraw2nd,BOOL bIn)
{
	BOOL rt = FALSE;
	CPtrList list;
	CPolyLine * pPoly ;
	CDraw * pDraw,* pNew;
	m_pDArray->ChainSelectAll(2,NULL,NULL,pDraw2nd,m_pSel,&list,rt);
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

void CCreateCLGroup_Wire::ZoomExtend(CPtrArray * pArr)
{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_MULTI_SEL);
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
			pTemp = (CDraw*)pArr->GetAt(i);
			rect.left = __min(rect.left, pTemp->GetPoint().x);
			rect.left = __min(rect.left, pTemp->GetPoint(FALSE).x);
			rect.right = __max(rect.right, pTemp->GetPoint().x);
			rect.right = __max(rect.right, pTemp->GetPoint(FALSE).x);

			rect.bottom = __min(rect.bottom, pTemp->GetPoint().y);
			rect.bottom = __min(rect.bottom, pTemp->GetPoint(FALSE).y);
			rect.top = __max(rect.top, pTemp->GetPoint().y);
			rect.top = __max(rect.top, pTemp->GetPoint(FALSE).y);
		}
		g_SendMessage_VIEW(EMT_ZOOM_WINDOW_RECT,&rect);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
}

bool CCreateCLGroup_Wire::IsPunchCcut()
{
	return (GetCondition()->GetPathType() == PATH_PUNCH) ? true : false;
}

bool CCreateCLGroup_Wire::JoinTwoElement(CDraw * pTail,CDraw * pSel,CDPoint &ptInt)
{
	bool rt = false;
	ELEMENT ele;
	double lng;
	int no;
	no = pTail->Intersection(pSel,pTail->GetPoint(FALSE),ptInt,ele);
	if(ele.no > 0) rt = true;
	return rt;
}

bool CCreateCLGroup_Wire::Join_TwoBreakElement(CPoint pt)
{
	bool rt;
	CDraw * pDraw,* pTail;
	CDPoint ptInt,ptPick;
	int cnt;
	pDraw =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_SECOND);
	if(pDraw)
	{
		if(m_arrChain.GetCount() == 0)
			pTail = m_pDraw2nd;
		else
			pTail = (CDraw*)m_arrChain[m_arrChain.GetCount()-1];
		rt = JoinTwoElement(pTail,pDraw,ptInt);
		if(rt == true)
		{
			ptInt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));

			if(ptInt.Length(pTail->GetPoint()) < ptInt.Length(pTail->GetPoint(FALSE)))
				pTail->SetPoint(ptInt,TRUE);
			else
				pTail->SetPoint(ptInt,FALSE);

			if(ptInt.Length(pDraw->GetPoint()) < ptInt.Length(pDraw->GetPoint(FALSE)))
				pDraw->SetPoint(ptInt,TRUE);
			else
				pDraw->SetPoint(ptInt,FALSE);

			if(m_arrChain.GetCount() == 0)
				m_pt_st_search = ptInt;
			else if(pDraw == m_pDraw2nd)
				m_pt_end_search = ptInt;

			if(pDraw == m_pDraw2nd)
				pDraw->ClearSelect();
			pDraw->SetDisplayDirty();
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			if(pDraw == m_pDraw2nd)
				pDraw->SetSelected();

			pTail->ClearSelect();
			pTail->SetDisplayDirty();
			pTail->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pTail->GetColorRGB());
			pTail->SetSelected();
		}
	}
	return rt;
}

int CCreateCLGroup_Wire::ReStartChain(CDPoint * pts,CDPoint * pte,CDraw * pEle1st)
{
	int rt;
	CDPoint ptRestart,ptEnd;
	if(pts == NULL)
		ptRestart = GetChainTailPoint();
	else
		ptRestart = *pts;

	if(pte == NULL)
		ptEnd = m_pt_end_search;
	else
		ptEnd = *pte;

	rt = m_pDArray->ChainElement_Wire(true,GetColorSkip(),ptRestart,ptEnd,pEle1st,m_pDraw2nd,&m_ArrSel,&m_arrChain);
	switch(rt)
	{
		case CL_JOIN_TWO_MORE:
		{
			ZoomExtend(&m_ArrSel);
			m_iLBtnCount = ELEMENT_OVERLAP;
			m_NoSel = 0;
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_275);
		}break;
		case CL_JOIN_BREAK:
		{
			if(pte)
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_JOIN);
				int size;
				CDPoint pt;
				size = m_arrChain.GetCount();
				if(size == 0)
					pt = m_pt_st_search;
				else
				{
					m_NoSel = 0;
					CDraw * pDraw;
					pDraw = (CDraw*)m_arrChain[size-1];
					pt = pDraw->GetPoint(FALSE);
				}
				g_SendMessage_VIEW(EMT_ZOOM_WINDOW_CEN,&pt);
			}
			m_iLBtnCount = CHAIN_BREAKED;
		}break;
	}
	return rt;
}


BOOL CCreateCLGroup_Wire::Chain(int colskip,CCl_Group * pCl,CDPoint ptStart,CDraw * pDraw2nd)
{
	BOOL rt=FALSE;
	CDPoint ptNear;
	int color = pCl->GetColor();
	if(pCl->GetSize() == 0)
	{
		ptNear = GetFirstAndEndCloseCut(pCl,ptStart,pDraw2nd);
		rt = m_pDArray->ChainElement(colskip,pCl,ptNear,m_ptFar,m_ptEnd,m_pDrawStart,m_pDrawEnd,pDraw2nd,&m_ArrSel);
	}
	else
	{
		CDraw * pEle;
		pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		bool bJoin;
		bJoin = m_pDArray->IsJoinElement(colskip,pCl,pCl->GetTail()->GetElement(),pEle,pCl->GetTail()->GetXYPoint(),1e5);
		if(bJoin == false)
		{
			ClearAllSelected(&m_ArrSel);
			return -1;
		}
		ptNear = pCl->GetAt(pCl->GetSize()-1)->GetXYPoint();

		ClearAllSelected(&m_ArrSel);
		pEle->SetSelected(TRUE);
		rt = m_pDArray->ChainElement(colskip,pCl,ptNear,m_ptFar,m_ptEnd,NULL,m_pDrawEnd,pDraw2nd,&m_ArrSel,false);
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
		ZoomExtend(&m_ArrSel);
		m_iLBtnCount = ELEMENT_OVERLAP;
		m_NoSel = 0;
	}
	else
	{
///////////////////     fault to chain
		rt = -1;
	}
	return rt;
}

int CCreateCLGroup_Wire::NextVal(int nCur)
{
    return (nCur + 1) % m_ArrSel.GetSize();  // 0 ~ m_ArrSel.GetSize()-1까지
//	return 	(nCur % 5) + 1  // 1 ~ m_ArrSel.GetSize()까지
}

void CCreateCLGroup_Wire::DrawDirectionArrow(CDraw * pStart,CDPoint ptPick)
{ 
	if(pStart == NULL) return;
	int dir = GetCondition()->GetOffsetDir(0);
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
  glDrawBuffer(GL_FRONT);
//		pStart->DrawFilledTriangle(ptPick,m_pView,RGB(255,0,0),TRUE);
		pStart->DrawOffsetArrow(dir,ptPick,m_pView,(dir == OFFSET_LEFT) ? COLOR_LEFT_OFFSET :  COLOR_RIGHT_OFFSET);

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
#ifdef _DEBUG
ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
}

static double FindNearestAngle(double dAngle, double dStep = 10.0)
{
    // 반올림으로 가장 가까운 배수 찾기
    return floor(dAngle / dStep + 0.5) * dStep;
}

void CCreateCLGroup_Wire::DrawDirectionArrowOn(CDPoint ptPick)
{ 
	return;
	CDraw * pStart = m_pHiLightEle;
	static double ang,appang;
	if((pStart == m_pHiLightDrawn) || (m_bDraw_ArrowOn == false))
	{
//TRACE(_T("(pStart == m_pHiLightDrawn)\n"));
			return;
	}
	int dir = GetCondition()->GetTurnType();
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	if(wglMakeCurrent(GetViewHDC(), GetViewHGLRC()))
	{
		glDrawBuffer(GL_FRONT);
		glEnable(GL_COLOR_LOGIC_OP);
		glLogicOp(GL_XOR);

		if(m_pHiLightDrawn)
		{
			m_pHiLightDrawn->DrawOffsetArrowOn(dir,ptPick,m_pView,(dir == TURN_LEFT) ? COLOR_LEFT_OFFSET :  COLOR_RIGHT_OFFSET);
			m_pHiLightDrawn->SetCl_StartPoint(FALSE);
		}

		if(pStart)
		{
			if(m_iLBtnCount == PICK_POINT)
			{
				if(pStart->GetShapeType() == ENT_CIRCLE)
				{
					ang = pStart->GetCenterPoint().Angle(ptPick);
					m_angCircleApp = FindNearestAngle(ang,(PI/4.));
					pStart->SetCl_StartPoint(TRUE);
				}
			}
			pStart->DrawOffsetArrowOn(dir,ptPick,m_pView,(dir == TURN_LEFT) ? COLOR_LEFT_OFFSET :  COLOR_RIGHT_OFFSET);
		}

		glFlush();
		glDisable(GL_COLOR_LOGIC_OP);
		glDrawBuffer(GL_BACK);
	}
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CCreateCLGroup_Wire::RemoveDrawDirectionArrow(CDraw * pStart,CDPoint ptPick)
{ 
	int dir = GetCondition()->GetOffsetDir(0);
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
  glDrawBuffer(GL_FRONT);
//		pStart->DrawFilledTriangle(ptPick,m_pView,RGB(255,0,0),TRUE);
	pStart->DrawOffsetArrow(dir,ptPick,m_pView,0);

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

CDPoint CCreateCLGroup_Wire::GetChainTailPoint()
{
	CDPoint ptLast;
	CDraw * pEle;
	int cnt = m_arrChain.GetCount();
	if(cnt == 0) return m_pt_st_search;
	pEle = (CDraw*)m_arrChain[cnt-1];
	ptLast = pEle->GetPoint(FALSE);
	return ptLast;
}
void CCreateCLGroup_Wire::DrawChainElement(CCl_Group * pGrp,CCl_Group * p4Grp)
{
	int size = m_ArrSel.GetSize();
	if(size == 0) return;
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());
  glDrawBuffer(GL_FRONT);

	CDraw * pEle;
	CDPoint ptLast = GetChainTailPoint();
	for(int i = 0; i < size; i++)
	{
		pEle = (CDraw*)m_ArrSel.GetAt(i);
		DrawChainElementIndi(ptLast,pEle,RGB(0,128,0));
	}
	pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
	DrawChainElementIndi(ptLast,pEle,RGB(255,0,0));
	ptLast.SetDrawStyle(POINT_CIR_TRYANGLE,7);
	ptLast.Display(m_pView,RGB(255,255,255));
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}


void CCreateCLGroup_Wire::DrawChainElementIndi(CDPoint pt,CDraw * pEle,COLORREF rgb)
{
	pEle->DisplaySub(m_pView,rgb,pEle->GetLineType());
	switch(pEle->GetShapeType())
	{
		case ENT_LINE:
		{
			if(((CLine*)pEle)->IsNear_Point_StorEnd(pt) == NEAR_START)
				((CLine*)pEle)->DisplayArrow(m_pView,rgb,FALSE);
			else
				((CLine*)pEle)->DisplayArrow(m_pView,rgb,TRUE);
		}break;
		case ENT_ARC:
		{
			if(((CArc*)pEle)->IsNear_Point_StorEnd(pt) == NEAR_START)
				((CArc*)pEle)->DisplayArrow(m_pView,rgb,FALSE);
			else
				((CArc*)pEle)->DisplayArrow(m_pView,rgb,TRUE);
		}break;
	}
}


BOOL CCreateCLGroup_Wire::ChainOpen(int color,CCl_Group * pCl,CDPoint ptNear,CDPoint ptStart,CDPoint ptEnd,CDraw * pDraw1st,CDraw * pDraw2nd)
{
	BOOL rt=FALSE;
	CDPoint ptFar;
	if(pCl->GetSize() == 0)
	{
		ASSERT(pDraw1st);
 		ptFar = pDraw1st->GetPoint(FALSE);

		if(pDraw1st == pDraw2nd)
		{
			CCl_Ele* pDrawAdd;
			pDrawAdd = new CCl_Ele(pDraw1st);
			pDrawAdd->SetDiaCompensation(pCl->GetCondition()->GetPathType(),TYPE_APPROACH);
			pDrawAdd->SetColor(color);
			pDrawAdd->SetColorOrigin(pDraw1st->GetColorNo());
			pDrawAdd->SetMoveType();
//			ptOld = pDraw1st->GetPoint(FALSE);
//			ptOld = pDrawAdd->FarPoint(&ptStart,Gtype);
			pCl->Add(pDrawAdd);
			rt = TRUE;
		}
		else
		{
			rt = m_pDArray->ChainElement(color,pCl,ptStart,ptFar,ptEnd,pDraw1st,pDraw2nd,NULL,&m_ArrSel);
		}
	}
	else
	{
		CDraw * pEle;
		pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		bool bJoin;
		bJoin = m_pDArray->IsJoinElement(color,pCl,pCl->GetTail()->GetElement(),pEle,pCl->GetTail()->GetXYPoint(),1e5);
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
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_MULTI_SEL);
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
		g_SendMessage_VIEW(EMT_ZOOM_WINDOW_RECT,&rect);
		m_iLBtnCount = ELEMENT_OVERLAP;
		m_NoSel = 0;
	}
	else
	{
///////////////////     fault to chain
		rt = FALSE;
	}
	return rt;
}

void CCreateCLGroup_Wire::ClConvert(CCl_Group * pCl)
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

