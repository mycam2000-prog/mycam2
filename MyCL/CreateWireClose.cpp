#include "StdAfx.h"


#include "../mydraw/GlobalSet_Draw.h"
#include "../mydraw/circle.h"
#include "../mydraw/polyline.h"
#include "../mydraw/lwpolyline.h"
#include "../mydraw/ellipse.h"
#include "../mydraw/Spline_NURBS.h"
#include "../mydraw/insert.h"

#include "global_wire.h"
#include "wiresetdlg.h"
//#include "../mydraw/wiresetinfor.h"

#include "postprocessor.h"
#include "CreateWireClose.h"

#include "Resource.h"

CCreateWireClose::CCreateWireClose(void)
{
	CString str= _T("**CreateWire-Start");
 	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_nCutMode = COLOR_CUT;
	m_pGroup = NULL;
	m_pt1st.SetDrawStyle(POINT_USUAL);
	m_pt2nd.SetDrawStyle(POINT_USUAL);
	InitSetCreateMessage();
	m_pUnder = NULL;
//	m_pNearEle = NULL;
	m_pEleEnd = m_pPtEnd = NULL;
	SetThreadBit(MY_POINT|MY_CIRCLE,true);
	FindThreadStart();
	return;
}

CCreateWireClose::CCreateWireClose(int nMode)
{
	CString str= _T("**CreateWire-Start");
 	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_pGroup = NULL;
	m_pt1st.SetDrawStyle(POINT_USUAL);
	m_pt2nd.SetDrawStyle(POINT_USUAL);
	m_nCutMode = nMode;
	m_pUnder = NULL;
//	m_pNearEle = NULL;
	m_pEleEnd = m_pPtEnd = NULL;
	if(Load() == FALSE)
	{
		g_SendMessage_VIEW(WIRE_DONE_BREAK,NULL);
		return;
	}
	InitSetCreateMessage();
	SetThreadBit(MY_POINT|MY_CIRCLE,true);
	FindThreadStart();
}


CCreateWireClose::~CCreateWireClose(void)
{
	if(m_pEleEnd)
	{
		m_pEleEnd->SetSelected(false);
		m_pEleEnd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pEleEnd->GetColorRGB());
	}
	if(m_pPtEnd)
	{
		m_pPtEnd->SetSelected(false);
		m_pPtEnd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pPtEnd->GetColorRGB());
	}
	CString str = _T("**CreateWire-End");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

BOOL CCreateWireClose::Load()
{
	BOOL rt = TRUE;
	switch(m_nCutMode)
	{
		case COPY_CUT:
			m_iLBtnCount = PICK_CL_GROUP;
		break;

		default:
//		case CUT_OPEN:
//		case FILE_CUT:
//		case CUT_OPEN_PER:
//			case AXIS_4_C:
		{
			rt = LoadParameter();
			if(rt == TRUE)
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			}
		}break;
	}
	return rt;
}


void CCreateWireClose::MakeWireInfor(int nocut,int nomat,int nothk,CDPoint ptStart,CDPoint ptEnd,CDPoint pt2nd,CDPoint pt3rd,CDraw * pEle2nd,CDraw * pEleEnd)
{
	m_pInforOrg = new CWireSetInfor();
	g_GetWireCondition()->Copy_Condition(GetWireSetInfor());
	GetWireSetInfor()->SetCuttingNo(nocut);
	GetWireSetInfor()->SetMatrialNo(nomat);
	GetWireSetInfor()->SetThickNo(nothk);
//	m_pt1st = pt1st;
//	m_ptEnd = pt1st;
//	m_pDraw2nd = pt1st;
//	m_pEleEnd = pt1st;
	m_pt2nd = pt2nd;
	m_pt3rd = pt3rd;
	pEle2nd->SetSelected(true);
	if(pEleEnd)
	{
		pEleEnd->SetSecond();
		pEleEnd->SetSelected();
	}
	SetParamOpen(ptStart,ptEnd,pEle2nd,pEleEnd);
	pEle2nd->ClearSelect(TRUE);
	if(pEleEnd)
		pEleEnd->ClearSelect(TRUE);
}

BOOL CCreateWireClose::LoadParameter()
{
	BOOL rt = FALSE;
	if(m_pInforOrg == NULL)
	{
		m_pInforOrg = new CWireSetInfor();
	}
	CWireSetDlg dlg(m_pInforOrg,NULL,m_sName,1,CLOSE_CUT);
	if(dlg.DoModal() == IDOK)
	{
		m_z1 = dlg.m_Ht_Z1;
		m_z2 = dlg.m_Ht_Z2;
		m_z5 = dlg.m_Ht_Z5;
		m_htPd = dlg.m_dHt_PD;
		m_bApply = dlg.m_bApply;
		m_bMouse = dlg.m_bMouse;
		m_bPunchPick = FALSE;
		m_pathType = m_pInforOrg->GetTurnType();
		AfxGetApp()->WriteProfileInt(_T("WIRE_DLG"),_T("PUNCH_PICK"),m_bPunchPick);
		rt = TRUE;
	}
	else
		g_SendMessage_VIEW(WIRE_DONE_BREAK,NULL);
	return rt;
}

void CCreateWireClose::InitSetCreateMessage()
{
	m_bSel = false;
	m_bClose  = true;
	m_bProcess4axis = m_bKeyIn = m_bPunchPick = m_bBoth = FALSE;
	CString str;
	m_pEleEnd = NULL;
	m_pPtEnd = NULL;
	m_pGroup = m_pOrigin = m_p4AxisCl = NULL;
	m_pCircle = NULL;
	m_nCutModeOpen = 0;
	m_nEjectMode = 0;
	m_b4Axis = m_bApply = m_bMouse = FALSE;
	CString temp;
	temp =  AfxGetApp()->GetProfileString(_T("settings"), _T("rad_punchland"),_T("10"));
	m_rad_punch = _wtof(temp);
	switch(m_nCutMode)
	{
		case AXIS_4_C:
		{
			str = _T("**Create 4Axis_CloseCUT-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			m_b4Axis = TRUE;
			SetCreateMessage(0,IDS_MESSAGE_CL_82);
			SetCreateMessage(1,IDS_MESSAGE_CL_63);
			if(IsPunchCcut() == true)
				SetCreateMessage(2,IDS_MESSAGE_CL_32);
			else
				SetCreateMessage(2,IDS_MESSAGE_CL_34);

			SetCreateMessage(3,IDS_MESSAGE_CL_83);
			SetCreateMessage(4,IDS_MESSAGE_CL_59);
			SetCreateMessage(5,IDS_MESSAGE_CL_103);
			SetCreateMessage(6,IDS_MESSAGE_CL_105);
			SetCreateMessage(7,IDS_MESSAGE_CL_104);
			SetCreateMessage(8,IDS_MESSAGE_CL_106);
			SetCreateMessage(9,IDS_MESSAGE_CL_107);
			SetCreateMessage(PICK_PUNCH_POSITION,IDS_MESSAGE_CL_108);
			SetCreateMessage(PICK_PUNCH_4AXIS,IDS_MESSAGE_CL_3);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}break;
		case FILE_CUT:
		{
			str = _T("**Create FILE_CUT-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_CL_82);
			SetCreateMessage(1,IDS_MESSAGE_CL_63);
			if(IsPunchCcut() == true)
				SetCreateMessage(2,IDS_MESSAGE_CL_57);
			else
				SetCreateMessage(2,IDS_MESSAGE_CL_35);

			SetCreateMessage(3,IDS_MESSAGE_CL_83);
			SetCreateMessage(4,IDS_MESSAGE_CL_59);
			SetCreateMessage(5,IDS_MESSAGE_CL_103);
			SetCreateMessage(6,IDS_MESSAGE_CL_105);
			SetCreateMessage(7,IDS_MESSAGE_CL_104);
			SetCreateMessage(8,IDS_MESSAGE_CL_106);
			SetCreateMessage(9,IDS_MESSAGE_CL_107);
			SetCreateMessage(PICK_PUNCH_POSITION,IDS_MESSAGE_CL_108);
			SetCreateMessage(PICK_PUNCH_4AXIS,IDS_MESSAGE_CL_3);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		}break;
		case COLOR_CUT:
			str = _T("**Create COLOR_CUT-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_CL_63);
			SetCreateMessage(1,IDS_MESSAGE_CL_57);
			break;
		case COPY_CUT:
			str = _T("**Create COPY_CUT-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_CL_69);
			SetCreateMessage(1,IDS_MESSAGE_CL_63);
			SetCreateMessage(2,IDS_MESSAGE_CL_57);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			break;
		case CUT_OPEN:
		case CUT_OPEN_PER:
		{
			str = _T("**Create OPEN_CUT-Start");
			SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			SetCreateMessage(0,IDS_MESSAGE_CL_82);
			SetCreateMessage(1,IDS_MESSAGE_CL_63);
			SetCreateMessage(2,IDS_MESSAGE_CL_57);
			SetCreateMessage(3,IDS_MESSAGE_CL_83);
			SetCreateMessage(4,IDS_MESSAGE_CL_59);
			SetCreateMessage(5,IDS_MESSAGE_CL_103);
			SetCreateMessage(6,IDS_MESSAGE_CL_104);
			SetCreateMessage(7,IDS_MESSAGE_CL_105);
			SetCreateMessage(8,IDS_MESSAGE_CL_106);
			SetCreateMessage(9,IDS_MESSAGE_CL_107);
			m_bClose = false;
			m_iLBtnCount = OPEN_1ST_ELEMENT;
		}break;
		case CUT_AUTO:
		{
			SetCreateMessage(0,IDS_MESSAGE_CL_63);
			SetCreateMessage(1,IDS_MESSAGE_CL_57);
			SetCreateMessage(2,IDS_MESSAGE_CL_109);
		}break;
	}
}

bool CCreateWireClose::ReDraw(int mode)
{
	if(m_pGroup)
	{
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
	}
	switch(m_iLBtnCount)
	{
		case PICK_POINT:
		{
			if(m_pUnder)
				m_pUnder->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		}break;
		case PICK_PUNCH_POSITION:
		{
			if(m_pCircle)
				m_pCircle->glPlotEntity_Direct(GetViewHDC(),GetViewHGLRC(),m_pView,TEMP_COL_GRAY);
		}break;
		case ELEMENT_OVERLAP:
			DrawChainElement(m_pGroup,m_p4AxisCl);
		break;
		case CHAIN_BREAKED:
		{
			CDPoint ptLast = GetChainTailPoint();
			ptLast.SetDrawStyle(POINT_CIR_TRYANGLE,7);
			ptLast.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,TEMP_COL_CIRCLE);
		}break;
	}
	m_pHiLightDrawn = NULL;	// the front-buffer overlay is gone after a full redraw
	return true;
}

void CCreateWireClose::DrillCut(CDPoint ptCen,CCl_Group * pGrp)
{
	pGrp->SetHomeStartPoint(ptCen);
	pGrp->SetCutType(DRILL_CUT);
	CCl_Ele * pEle;
	pEle = new CCl_Ele(ptCen);
	pGrp->Add(pEle); 
}

double FindNearestAngle(double dAngle, double dStep = 10.0)
{
    // 반올림으로 가장 가까운 배수 찾기
    return floor(dAngle / dStep + 0.5) * dStep;
}


CCl_Group * CCreateWireClose::CircleCut(CDPoint ptCen,CDraw * pCir,CDPoint ptPick)
{
	CCl_Group * pGrp;
	pGrp = new CCl_Group();
	pGrp->GetCondition()->SetData(m_pInforOrg);
	pGrp->SetHomeStartPoint(ptCen);
	pGrp->SetCutType(CIRCLE_CUT);
	pGrp->GetCondition()->SetAppCode_to_MainCnd(g_IsFirstCnd_Approach());
	double angReal = g_wired2r(g_GetAngleCircle());
	BOOL bRvs = FALSE;
	if(ptCen.Length(pCir->GetCenterPoint()) < 0.01)
	{
		if(g_GetAngleCircle() < 0)
		{
			double ang = g_wired2r(g_GetAngleCircle());
			double angPick = ptCen.Angle(ptPick);
			angReal = FindNearestAngle(angPick,fabs(ang));
		}
	}
	else
	{
		if((m_nFlagLbtn & MK_CONTROL) > 0)
			angReal = pCir->GetCenterPoint().Angle(ptPick);
		else
			angReal = pCir->GetCenterPoint().Angle(ptCen);
		if(pCir->GetCenterPoint().Length(ptCen) > pCir->GetRadius())
			bRvs = TRUE;
	}

	int dir;
	if(pGrp->GetCondition()->GetTurnType() == TURN_LEFT)
	{  // 반시계 방향
		if(!bRvs)
			dir = MOVE_ARC_CCW;
		else
			dir = MOVE_ARC_CW;
	}
	else
	{  // 시계 방향
		if(!bRvs)
			dir = MOVE_ARC_CW;
		else
			dir = MOVE_ARC_CCW;
	}

	CCl_Ele * pEle;
	pEle = new CCl_Ele(dir,COLOR_GRAY,pCir->GetCenterPoint(),pCir->GetRadius(),angReal,angReal);
	pEle->GetElement()->GetRect()->bottom = pCir->GetCenterPoint().y - pCir->GetRadius();
	pEle->GetElement()->GetRect()->left = pCir->GetCenterPoint().x - pCir->GetRadius();
	pEle->GetElement()->GetRect()->right = pCir->GetCenterPoint().x + pCir->GetRadius();
	pEle->GetElement()->GetRect()->top = pCir->GetCenterPoint().y + pCir->GetRadius();
	pGrp->Add(pEle); 
	pGrp->CreateAll_Condition();
	return pGrp;
}

BOOL CCreateWireClose::CreateCLDataOpen(CCl_Group * pClGrp,CDPoint ptStart,CDPoint ptEnd,CDraw * pEntFirst,CDraw * pEntEnd,BOOL bChain)
{
	BOOL rt = FALSE;
	CDPoint ptMove,pt,ptScale,ptNear;
	double RotateAng = 0;
	int mode;
	pClGrp->SetHomeStartPoint(ptStart);
	pClGrp->SetHomeEndPoint(ptEnd);
//	pClGrp->SetName(m_sName);
	pClGrp->SetCutType(OPEN_CUT);
	pClGrp->GetCondition()->SetAppCode_to_MainCnd(g_IsFirstCnd_Approach());
	ptNear = pEntFirst->NearPoint(&m_pt2nd,mode);
	if(bChain == TRUE)
 	{
		switch(pEntFirst->GetShapeTypeBits())
		{
			case MY_POLYLINE:
			{
				if(((CPolyLine*)pEntFirst)->IsClosed() == TRUE)
					rt = ((CPolyLine*)pEntFirst)->Chain(pClGrp,m_pt1st,ptNear);
				else
				{
					rt = ((CPolyLine*)pEntFirst)->ChainOpen(pClGrp,m_pt1st,ptStart);
	/*				if(((CPolyLine*)pEntFirst)->IsCloseElement() == TRUE)
						rt = ((CPolyLine*)pEntFirst)->Chain(pClGrp,m_pt1st,ptNear);
					else
						rt = Chain(pClGrp->GetColor(),pClGrp,m_pt1st,pEntFirst);break;
	*/
				}

			}break;
			case MY_INSERT:
				rt = ((CInsert*)pEntFirst)->Chain(pClGrp,m_pView,pEntFirst,m_pt1st,ptNear,&m_ArrSel);break;
			default:
				rt = ChainOpen(pClGrp->GetColor(),pClGrp,ptNear,m_pt2nd,m_pt3rd,pEntFirst,pEntEnd);break;
		}
	}
	else
	{
//		int mode;
// 		pEntFirst->FarPoint(&ptStart,mode);
//		if(mode == 0)
//			pEntFirst->SwapData();

		CCl_Ele * pDrawAdd;
		pDrawAdd = new CCl_Ele(pEntFirst);
		pDrawAdd->SetDiaCompensation(pClGrp->GetCondition()->GetPathType(),TYPE_APPROACH);
		pDrawAdd->SetColor(pClGrp->GetColor());
		pDrawAdd->SetMoveType();
		pClGrp->Add(pDrawAdd);
		rt = TRUE;
	}

	if(pEntFirst)
			pEntFirst->ClearSelect(TRUE);
	if(pEntEnd)
			pEntEnd->ClearSelect(TRUE);
	if(rt == TRUE)
	{
		FinishProcess(pClGrp);
	}
	else if((rt == FALSE) && (m_nCutModeOpen == 2))
	{
///////////////////     Completed to chain
		FinishProcess(pClGrp);
	}
	else if(rt == CL_JOIN_TWO_MORE) // 두요소 이상 연결 되어 있을때
	{
		m_iLBtnCount = 11;
		return rt;
	}
	else
	{
///////////////////     fault to chain
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	}
	return rt;
}

BOOL CCreateWireClose::CreateCLData(CDPoint ptPick,CDPoint ptStart,CCl_Group * pClGrp,CDraw * pEntFirst)
{
	BOOL rt = FALSE;
#if 0
	CDPoint ptMove,pt,ptScale;
	double RotateAng = 0;

	pClGrp->SetHomeStartPoint(ptStart);
//	pClGrp->SetName(m_sName);
	pClGrp->SetCutType(CLOSE_CUT);
	pClGrp->GetCondition()->SetAppCode_to_MainCnd(g_IsFirstCnd_Approach());
//	if((pEntFirst->GetShapeTypeBits() & SEL_ENT_CL_POLYGON) > 0)
//	{
		pEntFirst->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,CadColor[g_Color_Select()],ptMove.x,ptMove.y,ptScale.x,ptScale.y,RotateAng,0,0);
		switch(pEntFirst->GetShapeTypeBits())
		{
			case MY_POINT:
				DrillCut(m_pt1st,pClGrp);
				rt = TRUE;
				break;
			case MY_CIRCLE:
				pClGrp = CircleCut(m_pt1st,pEntFirst,ptPick);
				rt = TRUE;
				break;
			case MY_SPLINE:
			{
				CLWPolyLine * pPloy = ((CSpline_NURBS*)pEntFirst)->GetPolyLine();
				if(pPloy->IsClosedFlag() == TRUE)
					rt = pPloy->Chain(pClGrp,m_pt1st,ptPick);
				else
					rt = Chain(pClGrp->GetColor(),pClGrp,m_pt1st,pEntFirst);
			}break;
			case MY_ELLIPSE:
			{
				CPolyLine * pPloy = ((CEllipse*)pEntFirst)->GetPolyLine();
//				pPloy->SetParentType(ENT_ELLIPSE);
				if(pPloy->IsClosed() == TRUE)
					rt = pPloy->Chain(pClGrp,m_pt1st,ptPick);
				else
				{
					if(pPloy->IsCloseElement() == TRUE)
						rt = pPloy->Chain(pClGrp,m_pt1st,ptPick);
					else
						rt = Chain(pClGrp->GetColor(),pClGrp,m_pt1st,pPloy);
				}
			}break;
			case MY_PATTERN:
				rt = ((CDrawPattern*)pEntFirst)->GetData()->Chain(pClGrp,m_pt1st,ptPick);
				break;
			case MY_POLYLINE:
			{
				if(((CPolyLine*)pEntFirst)->IsClosed() == TRUE)
					rt = ((CPolyLine*)pEntFirst)->Chain(pClGrp,m_pt1st,ptPick);
				else
				{
					if(((CPolyLine*)pEntFirst)->IsCloseElement() == TRUE)
						rt = ((CPolyLine*)pEntFirst)->Chain(pClGrp,m_pt1st,ptPick);
					else
						rt = Chain(pClGrp->GetColor(),pClGrp,m_pt1st,pEntFirst);break;
				}
			}break;
			case MY_LWPOLYLINE:
			{
				if(((CLWPolyLine*)pEntFirst)->IsClosed() == TRUE)
					rt = ((CLWPolyLine*)pEntFirst)->Chain(pClGrp,m_pt1st,ptPick);
				else
					rt = FALSE;
			}break;
			default:
				rt = Chain(GetColorSkip(),pClGrp,m_pt1st,pEntFirst);break;
		}
//	}
//	else if((pEntFirst->GetShapeTypeBits() & SEL_ENT_CL_OPEN) > 0)
//	{
//		pEntFirst->PlotEntity(m_pView,GetViewHDC(),CadColor[g_Color_Select()],ptMove.x,ptMove.y,ptScale.x,ptScale.y,RotateAng,0,0);
//		rt = Chain(pClGrp->GetColor(),pClGrp,m_pt1st,pEntFirst);
//	}
	if(rt == TRUE)
	{
///////////////////     Completed to chain
		m_nEjectMode = pClGrp->IsEjectPin_CutMode();
		pClGrp->GetCondition()->SetEjectMode(m_nEjectMode);

		if((m_nEjectMode == 0) || (m_nCutMode == COPY_CUT))
		{
			FinishProcess(pClGrp);
		}
		else
		{ // 밀핀
 			if(m_nEjectMode == NO_EJECT_A)
			{
				if(m_bApply == TRUE)
					FinishProcess(pClGrp);
				else
				{
					m_nCutMode = COPY_CUT;
					m_bSel = true;
					m_iLBtnCount = 5;
					g_Double2Str(3,m_pGroup->GetCondition()->GetTaperHt(),&m_stDefault);
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				}
			}
			else
			{ // NO_EJECT_B
				if((m_bApply == TRUE) && (m_bMouse == FALSE))
					FinishProcess(pClGrp);
				else if((m_bApply == TRUE) && (m_bMouse == TRUE))
				{
					m_nCutMode = COPY_CUT;
					m_bSel = true;
					m_iLBtnCount = 8;
					g_Double2Str(3,m_pGroup->GetCondition()->GetEjectLength_Land(),&m_stDefault);
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				}
				else
				{
					m_nCutMode = COPY_CUT;
					m_bSel = true;
					m_iLBtnCount = 5;
					m_stDefault.Format(_T("%0.3f"),pClGrp->GetCondition()->GetTaperHt());
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				}
			}
		}
	}
	else if(rt == CL_JOIN_TWO_MORE) // 두요소 이상 연결 되어 있을때
	{
		m_iLBtnCount = ELEMENT_OVERLAP;
		DrawChainElement(m_pGroup,m_p4AxisCl);
	}
	else if(rt == -1)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_JOIN);
		m_iLBtnCount = -1;
		if(m_pGroup->GetSize() > 0)
		{
			CDPoint pt;
			pt = m_pGroup->GetTail()->GetXYPoint();
			g_SendMessage_VIEW(EMT_ZOOM_WINDOW_CEN,&pt);
		}
	}
	else
	{
///////////////////     fault to chain
		m_iLBtnCount = 0;
		if(m_pGroup->GetSize() > 0)
		{
			CDPoint pt;
			pt = m_pGroup->GetTail()->GetXYPoint();
			g_SendMessage_VIEW(EMT_ZOOM_WINDOW_CEN,&pt);
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_JOIN);
		}
		else
			return FALSE;
	}
	if(m_pFind1st)
		m_pFind1st->SetSelected(0);
#endif
	return rt;
}

void CCreateWireClose::DrawSpecialElement(CPoint pt)
{
	CDraw * pEle;
	int size =m_ArrSel.GetSize();
	if(size > 0)
	{
		pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
//		pEle->PlotEntity(m_pView,GetViewHDC(),RGB(255,0,0));
	}
}

void CCreateWireClose::RePosition_Punch(CCl_Group * pGrp,double lng)
{
		m_lng_punchland = lng;
		CString temp;
		g_DoubleToStr(3,m_lng_punchland,&temp);
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
		SendMessageCommand(MSG_DOUBLE,IDS_MESSAGE_CL_5,(PVOID)&m_lng_punchland);
		pGrp->glBlinking(GetViewHDC(),GetViewHGLRC());
		pGrp->GetCondition()->SetPunchExtLength(m_pGroup->GetCutType(),m_lng_punchland);
		pGrp->CreateAll_Condition(TRUE,NULL);
		pGrp->SetSelected(false);
		pGrp->Remove_CallList();
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGrp->GetColorRGB());
		DisplayCL_Offset(m_pGroup);
		SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&temp);
}

void CCreateWireClose::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	int cnt;
	CDPoint ptPick;
	CString str;
	switch(m_iLBtnCount)
	{
		case PICK_POINT:
		{
			if(IsTRUEING(nFlags,MK_SHIFT) == TRUE)
			{
					m_pt1st = pt;
					m_pt1st = m_pt1st.Screen2Real(m_pView);
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
					m_ptStart = m_pt1st;
					m_ptEnd = m_pt1st;
					m_iLBtnCount=PICK_1ST_ELEMENT;
					SetThreadBit(SEL_ENT_CL_COLOSE_SECOND);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
					break;
			}
			else
			{
				m_pFind1st =  GetThreadEle();//FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_POINT|MY_CIRCLE);
				if(m_pFind1st)
				{
					switch(m_pFind1st->GetShapeType())
					{
						case ENT_CIRCLE:
						{
							if(IsTRUEING(nFlags,MK_CONTROL) == TRUE)
								m_pt1st = m_pFind1st->GetCenterPoint();
							else
							{
								m_pt1st = pt;
								m_pt1st = m_pt1st.Screen2Real(m_pView);
								m_pGroup = CircleCut(m_pFind1st->GetOriginPoint(),m_pFind1st,m_pt1st);
								Decide_Finish_Circle(m_pGroup);
								m_pGroup = NULL;
								SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
								m_iLBtnCount = PICK_POINT;
								return;
							}
						}break;
						case ENT_POINT:
						{
							m_pt1st = m_pFind1st->GetPoint();
						}break;
					}
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
					m_ptStart = m_pt1st;
					m_ptEnd = m_pt1st;
					m_iLBtnCount=PICK_1ST_ELEMENT;
					SetThreadBit(SEL_ENT_CL_COLOSE_SECOND);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
				}
				else
					SendMessageCommand(MSG_ERROR,GetCreateMessage(2));
			}
		}break;
		case PICK_CL_GROUP:
		{
			CDPoint ptPick,ptReal;
			ptReal = pt;
			ptReal = ptReal.Screen2Real(m_pView);
			int no;
			CCl_Group  *pArrGroup[NO_SEL_MAX];
			CCl_Ele  *pArrEle[NO_SEL_MAX];
			memset(pArrGroup,0,sizeof(pArrGroup));
			memset(pArrEle,0,sizeof(pArrEle));
			if(m_pDArray->FindItemCL(FIND_NEAREST,SEL_ENT_FILLET,m_pView,ptReal,ptPick,pArrGroup,pArrEle,no))
			{
				m_pOrigin = pArrGroup[0];
				m_pOrigin->glBlinking(GetViewHDC(),GetViewHGLRC());
				m_pOrigin->SetSelected(false);
				m_bSel = true;
				no = m_pOrigin->GetCondition()->GetTurnType();
				SetTurnType(no);
				m_iLBtnCount = PICK_POINT;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
//				m_pInforOrg = new CWireSetInfor();
//				m_pInforOrg->SetCuttingNo(m_pOrigin->GetCondition()->GetCutNoGrid());
//				m_pOrigin->GetCondition()->ReleaceData(m_pInforOrg);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			}break;
		case PICK_1ST_ELEMENT:
		{
			m_pDraw2nd =  GetThreadEle();//FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_SECOND);
			if(m_pDraw2nd == NULL) return;
			DrawHiLight_Thread(m_hdcView,m_hglrcThread,NULL);

			if((IsTRUEING(nFlags,MK_SHIFT) == TRUE) && (IsTRUEING(nFlags,MK_CONTROL) == TRUE))
			{ // 색 지정
				m_pDraw2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				SetColorSkip(m_pDraw2nd->GetColorNo());
				str.LoadStringW(g_hInstanceWire,IDS_MESSAGE_CL_6);
				str.Format(str,m_pDraw2nd->GetColorNo());
				MessageBeep((WORD)-1);
				SendMessageCommand(MSG_INFO, MSG_INFO_ADD_PROMPT,(PVOID)&str);
				m_pDraw2nd = NULL;
				return;
			}
				 //폐곡선
//					m_pNearEle = NULL;
			if(((MK_CONTROL & nFlags) > 0) && (m_bPunchPick == FALSE))	
				m_bPunchPick = TRUE;
			if(((MK_SHIFT & nFlags) > 0) && (m_b4Axis == FALSE))
				m_b4Axis = TRUE;
			m_bBoth = m_bPunchPick & m_b4Axis;
			if(m_pDraw2nd->GetShapeType() == ENT_CIRCLE)
			{
				m_pGroup = CircleCut(m_pt1st,m_pDraw2nd,m_pt1st);
				Decide_Finish_Circle(m_pGroup);
			}
			else
			{
				m_pDraw2nd->SetSelected();
				m_pDArray->ClearAllFlag();
				m_nFlagLbtn = nFlags;
				Search_Start_EndPoint(m_pDraw2nd,m_ptStart);
				if(ReStartChain(&m_pt_st_search,&m_pt_end_search) == CL_JOIN_DONE)
				{
					Decide_Finish();
					if(m_bProcess4axis == TRUE)
						SetThreadBit(SEL_ENT_CL_COLOSE_SECOND);
					m_pHiLightDrawn = NULL;
					m_pHiLightEle = NULL;
				}
			}
		}break;
		case PICK_PUNCH_4AXIS:
		{
			if((IsTRUEING(nFlags,MK_SHIFT) == TRUE) && (IsTRUEING(nFlags,MK_CONTROL) == TRUE))
			{
				m_pDraw2nd = GetThreadEle();// FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_START| MY_LINE);
				if(m_pDraw2nd)
				{
					m_pDraw2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					SetColorSkip(m_pDraw2nd->GetColorNo());
					str.LoadStringW(g_hInstanceWire,IDS_MESSAGE_CL_6);
					str.Format(str,m_pDraw2nd->GetColorNo());
					SendMessageCommand(MSG_INFO, MSG_INFO_ADD_PROMPT,(PVOID)&str);
					MessageBeep((WORD)-1);
					m_pDraw2nd = NULL;
				}
			}
			else
			{
				CDPoint ptReal,ptPunch,ptNear;
				ptReal = pt;
				ptReal = ptReal.Screen2Real(m_pView);
				m_pDraw2nd = GetThreadEle();// FindItem(FIND_NEAREST,pt,ptPunch,cnt,MY_LINE|MY_ARC);
				if(m_pDraw2nd != NULL)
				{
					if(m_pDraw2nd->GetShapeType() == ENT_CIRCLE)
					{
						m_p4AxisCl = CircleCut(m_pt1st,m_pDraw2nd,m_pt1st);
						Decide_Finish_Circle(m_p4AxisCl);
					}
					else
					{
						m_pDraw2nd->SetSelected();
						Search_Start_EndPoint(m_pDraw2nd,m_ptStart);
						if(ReStartChain(&m_pt_st_search,&m_pt_end_search) == CL_JOIN_DONE)
						{
							Decide_Finish();
						}
					}
				}
			}
		}break;
		case PICK_PUNCH_POSITION:
		{
			CDraw *  pPunch;
			CDPoint ptReal,ptPunch;
			ptReal = pt;
			ptReal = ptReal.Screen2Real(m_pView);
			pPunch =  GetThreadEle();//FindItem(FIND_NEAREST,pt,ptPunch,cnt,MY_LINE|MY_ARC|MY_CIRCLE);
			if(pPunch != NULL)
			{
				double tol;
				m_pGroup->OnLength(GetThreadNearPoint(),tol);
				tol = tol - m_pGroup->GetLength();
				RePosition_Punch(m_pGroup,tol);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 5:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
			break;
		case 6:
		{
			CDraw * pTemp;
			pTemp = FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_LINE);
			if(pTemp)
			{
				CDPoint ptInt;
				double lngs,lnge;
				pTemp->IsPtOnLine(m_pt1st,ptInt,lngs);
				lnge = m_pGroup->GetAt(0)->GetXYPoint(FALSE).Length(m_pt1st);
				m_lgTan =lnge - lngs;
				g_Double2Str(3,m_pGroup->GetCondition()->GetTaperEndHt(),&m_stDefault);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
			}
		}break;
		case 8:
		{
			CDraw * pTemp;
			pTemp = FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_LINE);
			if(pTemp)
			{
				CDPoint ptInt;
				double lngs,lnge;
				pTemp->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				pTemp->IsPtOnLine(m_pt1st,ptInt,lngs);
				m_pGroup->GetAt(2)->IsPtOnLine(m_pt1st,ptInt,lnge);
				m_lgTan =lnge - lngs;
				m_pGroup->GetCondition()->SetEjectLength_Land(m_lgTan);
				if((m_bApply == TRUE) && (m_bMouse == TRUE))
				{
					FinishProcess(m_pGroup);
					g_SendMessage_VIEW(RULER_ON,NULL);
					return;
				}
				else
				{
					g_Double2Str(3,m_pGroup->GetCondition()->GetEjectLandClearance(),&m_stDefault);
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
				}
			}
		}break;
		case 9:
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case ELEMENT_OVERLAP:
		{
			int cnt;
			CDPoint ptReal;
			ptReal = pt;
			if(FindArray(&m_ArrSel,ptReal,cnt))
			{
				m_NoSel = cnt;
				DrawChainElement(m_pGroup,m_p4AxisCl);
			}
			else
			{
				m_NoSel = NextVal(m_NoSel);
				DrawChainElement(m_pGroup,m_p4AxisCl);
			}
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_275);
		}break;
		case 11:
		{
			BOOL rt;
			rt = ChainOpen(m_pGroup->GetColor(),m_pGroup,m_pt1st,m_pt2nd,m_pt3rd,NULL,m_pEleEnd);
			if(rt == 1)
			{
				FinishProcess(m_pGroup);
				g_SendMessage_VIEW(RULER_ON,NULL);
				return;
			}
			else if(rt == 0)
			{
				m_iLBtnCount = 0;
				CDPoint pt;
				pt = m_pGroup->GetTail()->GetXYPoint();
				g_SendMessage_VIEW(EMT_ZOOM_WINDOW_CEN,&pt);
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_JOIN);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
				g_SendMessage_VIEW(RULER_ON,NULL);
				return;
			}
			else if(rt == -1)
			{
				m_iLBtnCount = -1;
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_JOIN);
			}
		}break;
		case CHAIN_BREAKED:
		{
			if(Join_TwoBreakElement(pt) == true)
			{
				if(ReStartChain(NULL,NULL) == CL_JOIN_DONE)
					Decide_Finish();
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
	}
}

void CCreateWireClose::Search_Start_EndPoint(CDraw * p1st,CDPoint pthome)
{
	int ipath;
	CDPoint pt,ptdir,ptst;
	double ang;
	ipath = GetTurnType();
	pt = p1st->GetNearPoint(pthome);
#ifdef _DEBUG
	pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
	if(p1st->IsPtOn(pt) == FALSE)
		pt = p1st->GetMiddlePoint();
#ifdef _DEBUG
	pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
	ang = pthome.Angle(pt);
	if(ipath == TURN_LEFT)
		ptdir = pt.Rotate(ang+(PI/2.),0.01);
	else
		ptdir = pt.Rotate(ang-(PI/2.),0.01);

	ptst = p1st->GetPoint();
	if(ptst.Length(ptdir) < ptst.Length(pt))
	{
		m_pt_st_search = ptst;
		m_pt_end_search = p1st->GetPoint(FALSE);
		p1st->SwapData();
	}
	else
	{
		m_pt_st_search = p1st->GetPoint(FALSE);
		m_pt_end_search = ptst;
	}
#ifdef _DEBUG
	m_pt_st_search.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	m_pt_end_search.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
#endif
}
#if 0
void CCreateWireClose::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	int cnt;
	CDPoint ptPick;
	CString str;
	switch(m_iLBtnCount)
	{
		case PICK_POINT:
		{
			if(m_pUnder)
			{
				delete m_pUnder;
				m_pUnder = NULL;
			}
			if((m_nCutMode == COPY_CUT) && (m_bSel == false))
			{
				CDPoint ptPick,ptReal;
				ptReal = pt;
				ptReal = ptReal.Screen2Real(m_pView);
				int no;
				CCl_Group  *pArrGroup[NO_SEL_MAX];
				CCl_Ele  *pArrEle[NO_SEL_MAX];
				memset(pArrGroup,0,sizeof(pArrGroup));
				memset(pArrEle,0,sizeof(pArrEle));
				if(m_pDArray->FindItemCL(FIND_NEAREST,SEL_ENT_FILLET,m_pView,ptReal,ptPick,pArrGroup,pArrEle,no))
				{
					m_pOrigin = pArrGroup[0];
					m_pOrigin->glBlinking(GetViewHDC(),GetViewHGLRC());
					m_pOrigin->SetSelected(false);
					m_bSel = true;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
//					m_pInforOrg = new CWireSetInfor();
//					m_pInforOrg->Copy_Condition(m_pOrigin->GetCondition());
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			} // copy_cut
			else
			{
				if((nFlags & MK_SHIFT) > 0)
				{
					m_pt1st = pt;
					m_pt1st = m_pt1st.Screen2Real(m_pView);
					m_pt1st.x = ROUNDING(m_pt1st.x,0);
					m_pt1st.y = ROUNDING(m_pt1st.y,0);
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);

					m_iLBtnCount=PICK_1ST_ELEMENT;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
				}
				else if((nFlags & MK_CONTROL) > 0)
				{
					m_pFind1st =  FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_CIRCLE);
					if(m_pFind1st)
					{
						m_iLBtnCount++;
						m_pt1st = m_pFind1st->GetCenterPoint();
						m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
						SendMessageCommand(MSG_POINT,0,(PVOID)&m_pt1st);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
					}
				}
				else
				{
					unsigned int zz = SEL_ENT_CL_COLOSE_START;
					m_pFind1st =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_START);
					if(m_pFind1st)
					{
						if(m_pFind1st->GetShapeType() == ENT_CIRCLE)
						{
//							if(m_pFind1st->IsLTypeContinuos() == true)
//							{
								m_pt1st = m_pFind1st->GetCenterPoint();
								SetParam(m_pFind1st,ptPick);
								SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
//							}
//							else
//								SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_CONTINOUS);
						}
						else
						{
							m_iLBtnCount++;
							if(m_pFind1st->GetStartPoint().Length(ptPick) <  m_pFind1st->GetEndPoint().Length(ptPick))
								m_pt1st = m_pFind1st->GetStartPoint();
							else
								m_pt1st = m_pFind1st->GetEndPoint();
							m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
/*							CDPoint ptInt;
							m_pNearEle = SearchStartElement(m_pt1st,ptInt);
							if(m_pNearEle)
							{
								m_pNearEle->SetSelected(FALSE);
								m_pNearEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
							}
*/
						}
					}
				} // else 
			}
		}break;
		case PICK_1ST_ELEMENT:
		{
			m_pDraw2nd =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_SECOND | MY_SPLINE);
			if((IsTRUEING(nFlags,MK_SHIFT) == TRUE) && (IsTRUEING(nFlags,MK_CONTROL) == TRUE))
			{
				m_pDraw2nd =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_START| MY_LINE);
				if(m_pDraw2nd)
				{
					m_pDraw2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					SetColorSkip(m_pDraw2nd->GetColorNo());
					str.LoadStringW(g_hInstanceWire,IDS_MESSAGE_CL_6);
					str.Format(str,m_pDraw2nd->GetColorNo());
					MessageBeep((WORD)-1);
					SendMessageCommand(MSG_INFO, MSG_INFO_ADD_PROMPT,(PVOID)&str);
					m_pDraw2nd = NULL;
				}
				break;
			}
			if(m_pDraw2nd)
			{
				if(m_pDraw2nd->GetShapeType() == ENT_POLYLINE)
				{
					m_iLBtnCount++;
					if(((CPolyLine*)m_pDraw2nd)->IsClosed())
					{
						m_iLBtnCount++;
					}
					else
					{
						m_pDraw2nd = NULL;
						return;
					}
				}
				else if(m_pDraw2nd->GetShapeType() == ENT_LWPOLYLINE)
				{
					m_iLBtnCount++;
					if(((CLWPolyLine*)m_pDraw2nd)->IsClosedFlag() == TRUE)
					{
						m_iLBtnCount++;
					}
					else
					{
						m_pDraw2nd = NULL;
						return;
					}
				}
				else if(m_pDraw2nd->GetShapeType() == ENT_SPLINE)
				{
					m_iLBtnCount++;
				}

				if(m_bClose == false)
				{//개곡선
					m_pDraw2nd->SetSelected(true);
					if(m_pDraw2nd->GetStartPoint().Length(ptPick) <  m_pDraw2nd->GetEndPoint().Length(ptPick))
						m_pt2nd = m_pDraw2nd->GetStartPoint();
					else
						m_pt2nd = m_pDraw2nd->GetEndPoint();

					m_pDraw2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,63,255));
					m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
				}
				else
				{ //폐곡선
//					m_pNearEle = NULL;
					if(((MK_CONTROL & nFlags) > 0) && (m_bPunchPick == FALSE))	
						m_bPunchPick = TRUE;
					if(((MK_SHIFT & nFlags) > 0) && (m_b4Axis == FALSE))
						m_b4Axis = TRUE;
					m_bBoth = m_bPunchPick & m_b4Axis;
					m_pDraw2nd->SetSecond();
					m_pDraw2nd->SetSelected();
					m_pDArray->ClearAllFlag();
					m_nFlagLbtn = nFlags;

					if(SetParam(m_pDraw2nd,ptPick) == TRUE)
					{
						if((m_b4Axis == TRUE) && (m_bBoth == FALSE))
						{
							m_iLBtnCount = PICK_PUNCH_4AXIS;
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
							m_p4AxisCl = m_pDArray->GetAtCL(GetLayer())->GetTail();
							m_bProcess4axis = TRUE;
							m_pGroup = NULL;
						}
					}
					else
					{
						if(m_iLBtnCount == ELEMENT_OVERLAP)
						{
							SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_275);
						}
						else
						{
							m_iLBtnCount = 0;
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						}
					}
				}
			}
			else
			{
				if(cnt == -1)
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			}
		}break;
		case PICK_PUNCH_4AXIS:
		{
			if((IsTRUEING(nFlags,MK_SHIFT) == TRUE) && (IsTRUEING(nFlags,MK_CONTROL) == TRUE))
			{
				m_pDraw2nd =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_START| MY_LINE);
				if(m_pDraw2nd)
				{
					m_pDraw2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					SetColorSkip(m_pDraw2nd->GetColorNo());
					str.LoadStringW(g_hInstanceWire,IDS_MESSAGE_CL_6);
					str.Format(str,m_pDraw2nd->GetColorNo());
					SendMessageCommand(MSG_INFO, MSG_INFO_ADD_PROMPT,(PVOID)&str);
					MessageBeep((WORD)-1);
					m_pDraw2nd = NULL;
				}
			}
			else
			{
				CDPoint ptReal,ptPunch,ptNear;
				ptReal = pt;
				ptReal = ptReal.Screen2Real(m_pView);
				m_pDraw2nd =  FindItem(FIND_NEAREST,pt,ptPunch,cnt,MY_LINE|MY_ARC);
				if(m_pDraw2nd != NULL)
				{
					m_pDraw2nd->SetSelected();
					if(SetParam_4Axis(m_pDraw2nd,m_pt1st) == TRUE)
					{
						m_pGroup = m_pDArray->GetAtCL(GetLayer())->GetTail();
						m_pDArray->GetAtCL(GetLayer())->ExtractAt(m_pGroup);
						FinishProcess_4Axis(&m_p4AxisCl,&m_pGroup);
						m_p4AxisCl = NULL;
						m_iLBtnCount = PICK_POINT;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
				}
			}
		}break;
		case PICK_PUNCH_POSITION:
		{
			CDraw *  pPunch;
			CDPoint ptReal,ptPunch;
			ptReal = pt;
			ptReal = ptReal.Screen2Real(m_pView);
			pPunch =  FindItem(FIND_NEAREST,pt,ptPunch,cnt,MY_LINE|MY_ARC|MY_CIRCLE);
			if(pPunch != NULL)
			{
				double tol;
				m_pGroup->OnLength(ptPunch,tol);
				tol = tol - m_pGroup->GetLength();
				RePosition_Punch(m_pGroup,tol);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 2:
		{
			m_pEleEnd =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_OPEN_2ND);
			if(m_pEleEnd)
			{
				if(m_pEleEnd->GetShapeType() == ENT_POINT)
				{
					m_ptEnd = m_pEleEnd->GetOriginPoint();
					SetParamOpen(m_pt1st,m_ptEnd,m_pDraw2nd,NULL);
				}
				else
				{
					m_pEleEnd->SetSelected(true);
					if(m_pEleEnd->GetStartPoint().Length(ptPick) <  m_pEleEnd->GetEndPoint().Length(ptPick))
						m_pt3rd = m_pEleEnd->GetStartPoint();
					else
						m_pt3rd = m_pEleEnd->GetEndPoint();
					m_iLBtnCount++;
					m_pEleEnd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,63,255));
					m_pt3rd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
					m_pEleEnd->SetSecond();
					m_pEleEnd->SetSelected();
					m_pDArray->ClearAllFlag();
					SendMessageCommand(MSG_POINT,0,(PVOID)&ptPick);
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 3:
		{
			if((nFlags & MK_SHIFT) > 0)
			{
				m_ptEnd = pt;
				m_ptEnd = m_pt1st.Screen2Real(m_pView);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
			}
			else if((nFlags & MK_CONTROL) > 0)
			{
				m_pPtEnd =  FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_CIRCLE);
				if(m_pPtEnd)
				{
					m_ptEnd = m_pPtEnd->GetCenterPoint();
					SendMessageCommand(MSG_POINT,0,(PVOID)&m_ptEnd);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
				}
			}
			else
			{
				m_pPtEnd =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_START);
				if(m_pPtEnd)
				{
					BOOL rt;
					m_ptEnd = m_pPtEnd->GetPoint();
					if(m_pDraw2nd == m_pEleEnd)
					{
						m_pEleEnd = NULL;
						rt = SetParamOpen(m_pt1st,m_ptEnd,m_pDraw2nd,NULL,FALSE);
					}
					else
						rt = SetParamOpen(m_pt1st,m_ptEnd,m_pDraw2nd,m_pEleEnd);
					if(rt == 1)
					{
						if(m_pEleEnd)
							m_pEleEnd->SetSecond(false);
					}
				}
			}
		}break;
		case 4:
		{
			m_pDraw2nd = FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_LINE|MY_ARC);
			if(m_pDraw2nd)
			{
					m_pDraw2nd->SetSelected(true);
				if(ptPick.Length(m_pDraw2nd->GetPoint(TRUE)) < ptPick.Length(m_pDraw2nd->GetPoint(FALSE)))
				{
					m_pt1st = m_pDraw2nd->GetPoint(TRUE);
					m_pt2nd = m_pt1st;
					m_ptEnd = m_pDraw2nd->GetPoint(FALSE);
				}
				else
				{
					m_pt1st = m_pDraw2nd->GetPoint(FALSE);
					m_pt2nd = m_pt1st;
					m_ptEnd = m_pDraw2nd->GetPoint(TRUE);
				}
				SetParamOpen(m_pt1st,m_ptEnd,m_pDraw2nd,NULL);
				m_iLBtnCount = 0;
			}
		}break;
		case 5:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
			break;
		case 6:
		{
			CDraw * pTemp;
			pTemp = FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_LINE);
			if(pTemp)
			{
				CDPoint ptInt;
				double lngs,lnge;
				pTemp->IsPtOnLine(m_pt1st,ptInt,lngs);
				lnge = m_pGroup->GetAt(0)->GetXYPoint(FALSE).Length(m_pt1st);
				m_lgTan =lnge - lngs;
				g_Double2Str(3,m_pGroup->GetCondition()->GetTaperEndHt(),&m_stDefault);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
			}
		}break;
		case 8:
		{
			CDraw * pTemp;
			pTemp = FindItem(FIND_NEAREST,pt,ptPick,cnt,MY_LINE);
			if(pTemp)
			{
				CDPoint ptInt;
				double lngs,lnge;
				pTemp->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				pTemp->IsPtOnLine(m_pt1st,ptInt,lngs);
				m_pGroup->GetAt(2)->IsPtOnLine(m_pt1st,ptInt,lnge);
				m_lgTan =lnge - lngs;
				m_pGroup->GetCondition()->SetEjectLength_Land(m_lgTan);
				if((m_bApply == TRUE) && (m_bMouse == TRUE))
				{
					FinishProcess(m_pGroup);
					g_SendMessage_VIEW(RULER_ON,NULL);
					return;
				}
				else
				{
					g_Double2Str(3,m_pGroup->GetCondition()->GetEjectLandClearance(),&m_stDefault);
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
				}
			}
		}break;
		case 9:
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case ELEMENT_OVERLAP:
		{
			int cnt;
			CDPoint ptReal;
			ptReal = pt;
			if(FindArray(&m_ArrSel,ptReal,cnt))
			{
				m_NoSel = cnt;
				DrawChainElement(m_pGroup,m_p4AxisCl);
			}
			else
			{
				m_NoSel = NextVal(m_NoSel);
				DrawChainElement(m_pGroup,m_p4AxisCl);
			}
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_275);
		}break;
		case 11:
		{
			BOOL rt;
			rt = ChainOpen(m_pGroup->GetColor(),m_pGroup,m_pt1st,m_pt2nd,m_pt3rd,NULL,m_pEleEnd);
			if(rt == 1)
			{
				FinishProcess(m_pGroup);
				g_SendMessage_VIEW(RULER_ON,NULL);
				return;
			}
			else if(rt == 0)
			{
				m_iLBtnCount = 0;
				CDPoint pt;
				pt = m_pGroup->GetTail()->GetXYPoint();
				g_SendMessage_VIEW(EMT_ZOOM_WINDOW_CEN,&pt);
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_JOIN);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
				g_SendMessage_VIEW(RULER_ON,NULL);
				return;
			}
			else if(rt == -1)
			{
				m_iLBtnCount = -1;
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_NOT_JOIN);
			}
		}break;
		case -1:
		{
			CDraw * pDraw;
			pDraw =  FindItem(FIND_NEAREST,pt,ptPick,cnt,SEL_ENT_CL_COLOSE_SECOND);
			if(pDraw)
			{
				BOOL rt;
				m_NoSel = 0;
				m_ArrSel.RemoveAll();
				m_ArrSel.Add(pDraw);
				rt = Chain(m_pGroup->GetColor(),m_pGroup,m_pt1st,pDraw);
				if(rt == TRUE)
				{
					FinishProcess(m_pGroup);
					g_SendMessage_VIEW(RULER_ON,NULL);
					return;
				}
				else if(rt == 0)
				{
					ClearAllSelected(&m_ArrSel);
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
	}
}
#endif



BOOL CCreateWireClose::SetParamOpen(CDPoint ptStart,CDPoint ptEnd,CDraw * pDraw1st,CDraw * pDraw2nd,BOOL bChain)
{
	m_pGroup = LoadParam();
	int diroff = OFFSET_ON;
	double lngoff;
	double lng;

	CDPoint ptFar;
	int mode;
	ptFar = pDraw1st->FarPoint(&ptStart,mode);
	if(mode == 0)
		pDraw1st->SwapData();
	if(g_isOpenCom_Auto() == TRUE)
	{
		if(pDraw1st->GetShapeType() == ENT_LINE)
		{
			CDraw * pOff;
 			if(m_pGroup->GetCondition()->GetOffsetDir(0) != OFFSET_ON)
			{
				if(m_pt2nd.Length(pDraw1st->GetPoint()) > m_pt2nd.Length(pDraw1st->GetPoint(FALSE)))
					((CLine*)pDraw1st)->SwapData();
				lng = ptStart.Length(pDraw1st->GetPoint());
				pOff = ((CLine*)pDraw1st)->Offset(0.5);
				lngoff = ptStart.Length(pOff->GetPoint());
				if(lng < lngoff)
					diroff = OFFSET_RIGHT;
				else
					diroff = OFFSET_LEFT;
				delete pOff;
			}
		}
		else
		{
			if(m_pGroup->GetCondition()->GetOffsetDir(0) != OFFSET_ON)
			{
				if(m_pt2nd.Length(pDraw1st->GetPoint()) > m_pt2nd.Length(pDraw1st->GetPoint(FALSE)))
					((CArc*)pDraw1st)->SwapData();
				double rad = ((CArc*)pDraw1st)->GetRadius();
				((CArc*)pDraw1st)->Offset(ptStart,0.1,lngoff);
				if(rad < lngoff)
				{
					if(((CArc*)pDraw1st)->GetDir() == DIR_CW)
						diroff = OFFSET_LEFT;
					else
						diroff = OFFSET_RIGHT;
				}
				else
				{
					if(((CArc*)pDraw1st)->GetDir() == DIR_CW)
						diroff = OFFSET_RIGHT;
					else
						diroff = OFFSET_LEFT;
				}
			}
		}
		m_pGroup->GetCondition()->AdjustOFfsetDir_Taper(diroff);
	}
	BOOL rt = CreateCLDataOpen(m_pGroup,ptStart,ptEnd,pDraw1st,pDraw2nd,bChain);
	return rt;
}

BOOL CCreateWireClose::SetParam(CDraw * p2nd,CDPoint ptPick)
{
	BOOL rt;
	if(m_pGroup == NULL)
		m_pGroup = LoadParam();
	ASSERT(m_pGroup);
	rt = ProcessInput(m_pGroup,p2nd,ptPick,FALSE,FALSE);
/*	if(rt == FALSE)
	{
		delete m_pGroup;
		m_pGroup = NULL;;
	}
*/
	return rt;
}

BOOL CCreateWireClose::SetParam_4Axis(CDraw * p2nd,CDPoint ptPick)
{
	BOOL rt;
	if(m_pGroup == NULL)
		m_pGroup = LoadParam();
	ASSERT(m_pGroup);
	if(m_bBoth == TRUE)
	{
		m_pGroup->SetCondition(m_p4AxisCl->GetCondition());
		m_bPunchPick = FALSE;
	}
	rt = ProcessInput(m_pGroup,p2nd,ptPick,FALSE,FALSE);
	if(m_bBoth == TRUE)	m_bPunchPick = TRUE;
/*	if(rt == FALSE)
	{
		delete m_pGroup;
		m_pGroup = NULL;;
	}
*/
	return rt;
}

CCl_Group * CCreateWireClose::LoadParam()
{
	CGlobalSet_Draw clcreate;
	CCl_Group * pClGrp; 
	pClGrp = clcreate.CreateCl_Group();
	switch(m_nCutMode)
	{
		case FILE_CUT:
		case CUT_OPEN_PER:
		case CUT_OPEN:
		{
				pClGrp->GetCondition()->SetData(m_pInforOrg);
		}break;
		case COLOR_CUT:
		{
			CString strColor;
			if(m_pFind1st == NULL)
				strColor.Format(_T("%d.cnd"),1);
			else
				strColor.Format(_T("%d.cnd"),m_pFind1st->GetColorNo());

//			m_sName = m_pWireInfor->FileLoad(strColor,FALSE,m_nVersion);
//			pClGrp->SetCondition(NULL);
		}break;
		case COPY_CUT:
		{
				pClGrp->SetCondition(m_pOrigin->GetCondition());
//				pClGrp->m_ArrSqc.Copy(m_pGroup->m_ArrSqc);
		}break;
	}
	return pClGrp;
}

BOOL CCreateWireClose::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	DrawChainElement(m_pGroup,m_p4AxisCl);
	return TRUE;
}

void CCreateWireClose::OnMouseMove(UINT nFlags, CPoint point)
{
 m_ptCurrentCursor = point;
/*
	static double ang,appang;
	if((nFlags & MK_MBUTTON) > 0)
		DrawChainElement(m_pGroup,m_p4AxisCl);
	if(m_iLBtnCount == 0)
	{
		m_pt1st = GetThreadNearPoint();
	}

	if(m_iLBtnCount != ELEMENT_OVERLAP)
	{
		DrawDirectionArrowOn(m_pt1st);
		DrawHiLight();
	}
	if(m_iLBtnCount == 0)
	{
		CDPoint pttmp;
		pttmp = m_ptLastCursor;
		pttmp = pttmp.Screen2Real(m_pView);
		if((m_pHiLightEle) && (m_pHiLightEle->GetShapeType() == ENT_CIRCLE))
		{
			ang = m_pHiLightEle->GetCenterPoint().Angle(pttmp);
			appang = FindNearestAngle(ang,(PI/4.));
			if(fabs(m_angCircleApp - appang) > 0.01)
			{
				int dir = GetCondition()->GetTurnType();
				HDC oldhDC = wglGetCurrentDC();
				HGLRC oldhglRC = wglGetCurrentContext();
				if(wglMakeCurrent(GetViewHDC(), GetViewHGLRC()))
				{
					if(m_pHiLightEle)
					{
						glDrawBuffer(GL_FRONT);
						glEnable(GL_COLOR_LOGIC_OP);
						glLogicOp(GL_COPY);
						((CCircle*)m_pHiLightEle)->RemoveDrawOffsetArrowOn(dir,m_angCircleApp,m_pView,0);
						m_angCircleApp = appang;
//					((CCircle*)m_pHiLightEle)->RemoveDrawOffsetArrowOn(dir,m_angCircleApp,m_pView,(dir == TURN_LEFT) ? COLOR_LEFT_OFFSET :  COLOR_RIGHT_OFFSET);
						glFlush();
						glDisable(GL_COLOR_LOGIC_OP);
						glDrawBuffer(GL_BACK);
					}
				}
				wglMakeCurrent(oldhDC, oldhglRC);
				m_pHiLightDrawn = NULL;
			}
		}
	}
*/
 m_ptLastCursor = point;
}


BOOL CCreateWireClose::ProcessInput(CCl_Group * pClGrp,CDraw * p2nd,CDPoint pt,BOOL bKeyIn,BOOL Rbtn)
{

	BOOL rt;
	rt = CreateCLData(pt,m_pt1st,pClGrp,p2nd);
	if(rt == TRUE)
	{
		if(m_pFind1st)
		{
			m_pFind1st->ClearSelect();
		}
		p2nd->ClearSelect();

		m_pDArray->ClearAllFlag();
		m_pFind1st = NULL;
		m_pDraw2nd = p2nd = NULL;
		m_pGroup = NULL;
	}
	else
		rt = FALSE;
	return rt;
}

void CCreateWireClose::NextProcess(CDPoint pt)
{
	double x;
	switch(m_iLBtnCount)
	{
		case 1:
		{
			if(m_bClose == true)
			{
				CDraw * pDraw;
				CDPoint ptInt;
				m_pt1st = pt;
				pDraw = SearchStartElement(m_pt1st,ptInt);
//				if(m_pNearEle)
				if(pDraw)
				{
					pDraw->SetSelected(TRUE);
					SetParam(pDraw,ptInt);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			}
		}break;
		case 2:
		{
			if(m_bClose == false)
			{
				m_nCutModeOpen = 2;
				m_pt1st = pt;
				m_ptEnd = pt;
				SetParamOpen(m_pt1st,m_ptEnd,m_pDraw2nd,NULL);
			}
		}break;
		case 3:
		{
			if(m_bClose == false)
			{
				m_nCutModeOpen = 2;
				m_pt1st = pt;
				m_ptEnd = pt;
				SetParamOpen(m_pt1st,m_pt1st,m_pDraw2nd,m_pEleEnd);
			}
		}break;
		case 5:
		{
			IsNumeric(m_stDefault,x,true);
			m_pGroup->GetCondition()->SetTaperHt(x);
			m_stDefault.Format(_T("%0.3f"),m_pGroup->GetCondition()->GetEjectAngle_0());
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
		}break;
		case 6:
		{
			if(IsNumeric(m_stDefault,x,true))
			{
				if(fabs(x) == 0)
				{
					CString temp;
					temp = _T("It must be greater than zero");
					SendMessageCommand(MSG_ERROR,-1,(PVOID)&temp);
					break;
				}
				x = ROUNDING(x,3);
				m_pGroup->GetCondition()->SetEjectAngle_0(x);
				if(m_nEjectMode == 1)
					FinishProcess(m_pGroup);
				else
				{
					m_iLBtnCount++;
					g_Double2Str(3,m_pGroup->GetCondition()->GetEjectLength_Land(),&m_stDefault);
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
				}
			}
		}break;
		case 7:
		{
			if(IsNumeric(m_stDefault,m_dTaperEnd,true))
			{
				m_pGroup->GetCondition()->SetTaperEndHt(m_dTaperEnd);
				double ht = m_pGroup->GetCondition()->GetTaperHt() - m_dTaperEnd;

				if(fabs(ht) <= ZERO)
				{
					CString temp;
					temp = _T("The same height");
					SendMessageCommand(MSG_ERROR,-1,(PVOID)&temp);
					break;
				}
				ht = m_lgTan / ht;
				ht = atan(ht);
				ht *= PI_DEG;
				if(m_pGroup->GetCondition()->GetTurnType() == TURN_RIGHT)
					ht = 0 - ht;
				ht = ROUNDING(ht,3);
				CString temp;
				temp.Format(_T("Angle = %0.3f"),ht);
				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&temp);
				m_pGroup->GetCondition()->SetEjectAngle_0(ht);
				if(m_nEjectMode == 1)
				{
					FinishProcess(m_pGroup);
				}
				else
				{
					m_stDefault.Format(_T("%0.3f"),m_pGroup->GetCondition()->GetEjectLength_Land());
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
				}
			}
		}break;
		case 8:
		{
			if(IsNumeric(m_stDefault,m_lgTan,true))
			{
				if(m_lgTan == 0)
				{
					CString temp;
					temp = _T("It must be greater than zero");
					SendMessageCommand(MSG_ERROR,-1,(PVOID)&temp);
					break;
				}
				m_pGroup->GetCondition()->SetEjectLength_Land(-m_lgTan);
				FinishProcess(m_pGroup);
			}
		}break;
		case 9:
		case 10:
		case 11:
		{
			CDraw * pEle;
			int size = m_ArrSel.GetSize();
			pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,63,255));
			m_NoSel++;
			if(m_NoSel == m_ArrSel.GetSize())
				m_NoSel = 0;
			pEle = (CDraw*)m_ArrSel.GetAt(m_NoSel);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
		}break;
	}
}

void CCreateWireClose::Reposion_Punch_Done()
{
	if(m_pCircle)
	{
		m_pCircle->glPlotEntity_Direct(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
		delete m_pCircle;
		m_pCircle = NULL;
	}
	RePosition_Punch(m_pGroup,m_lng_punchland);
	if(m_bBoth == TRUE)
	{
		m_p4AxisCl = m_pDArray->GetAtCL(GetLayer())->GetTail();
		m_iLBtnCount = PICK_PUNCH_4AXIS;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
	{
		m_iLBtnCount = PICK_POINT;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(PICK_1ST_ELEMENT));
	}
	m_pGroup = NULL;
}

void CCreateWireClose::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw=NULL;
	switch(m_iLBtnCount)
	{
		case PICK_1ST_ELEMENT:
		{
			CDPoint ptInt;
			m_pDraw2nd = SearchStartElement(m_ptStart,ptInt);
			if(m_pDraw2nd)
			{
				if(m_pDraw2nd->GetShapeType() == ENT_CIRCLE)
				{
					m_pGroup = CircleCut(m_pt1st,m_pDraw2nd,m_pt1st);
					Decide_Finish_Circle(m_pGroup);
				}
				else
				{
					Search_Start_EndPoint(m_pDraw2nd,m_ptStart);
					if(ReStartChain(&m_pt_st_search,&m_pt_end_search) == CL_JOIN_DONE)
					{
						Decide_Finish();
					}
				}
			}
		}break;
		case PICK_PUNCH_POSITION:
			Reposion_Punch_Done();
			m_bDraw_ArrowOn = true;
		break;
		case ELEMENT_OVERLAP:
		{
			CDraw * pDraw;
			pDraw = (CDraw*)m_ArrSel.GetAt(m_NoSel);
			ClearAllSelected(&m_ArrSel);
			pDraw->SetSelected();
			m_arrChain.Add(pDraw);
			m_arrOverLap.Add(pDraw);
			if(ReStartChain(&pDraw->GetPoint(FALSE),NULL) == CL_JOIN_DONE)
			{
				Decide_Finish();
/*
				Make_Cl_Group(&m_pGroup,&m_arrChain);
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),m_pGroup->GetColorRGB());
				if((m_b4Axis == TRUE) && (m_bBoth == FALSE))
				{
					m_iLBtnCount = PICK_PUNCH_4AXIS;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					m_bProcess4axis = TRUE;
				}
				else
				{
					FinishProcess(m_pGroup);
					m_pGroup = NULL;
					m_iLBtnCount = PICK_POINT;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
*/
			}
		}break;
		default:
		{
			if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
			{
				if(m_iLBtnCount == 0)
				{
					if(m_nCutMode == COPY_CUT)
					{
						if(m_bSel == true)
						{
							m_bSel = false;
							m_pGroup = NULL;
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
						}
						else
				 			g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
					}
					else
			 			g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
				}
			}
		}break;
	}
}

BOOL CCreateWireClose::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
 	switch(m_iLBtnCount)
	{
		case PICK_PUNCH_POSITION:
		{
			if(m_pGroup)
			{
				if(str != NULL)
				{
					double lng = g_Str2Double(3,str);
					if(lng > 0)
					{
						Draw_Circle_boundary(m_ptCen,lng);
						AfxGetApp()->WriteProfileString(_T("settings"), _T("rad_punchland"),str);
					}
					else
					{
						RePosition_Punch(m_pGroup,lng);
					}
				}
			}
		}break;
		case 0:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
			{
				m_pt1st.x = x;
				m_pt1st.y = y;
				m_pt1st.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			}
		}break;
		case 1:
		{
			if((str == NULL) && (m_bClose == true))
			{
				CDraw * pDraw;
				CDPoint ptInt;
				pDraw = SearchStartElement(m_pt1st,ptInt);
				if(pDraw)
				{
					SetParam(pDraw,ptInt);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			}
		}break;
		case 5:
		{
			if(str == NULL)
			{
				IsNumeric(m_stDefault,x,true);
				m_pGroup->GetCondition()->SetTaperHt(x);
				g_Double2Str(3,m_pGroup->GetCondition()->GetTaperEndHt(),&m_stDefault);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
			}
			else if(IsNumeric(str,x,true))
			{
				m_pGroup->GetCondition()->SetTaperHt(x);
				g_Double2Str(3,m_pGroup->GetCondition()->GetTaperEndHt(),&m_stDefault);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
			}
			x /= 2;
			m_pGroup->GetCondition()->SetEDMHt(x);
		}break;
		case 7:
		{
			if(str == NULL)
				str = m_stDefault;
			if(IsNumeric(str,x,true))
			{
				if(fabs(x) == 0)
				{
					CString temp;
					temp = _T("It must be greater than zero");
					SendMessageCommand(MSG_ERROR,-1,(PVOID)&temp);
					break;
				}
				x = ROUNDING(x,3);
				m_pGroup->GetCondition()->SetEjectAngle_0(x);
				if(m_nEjectMode == NO_EJECT_A)
					FinishProcess(m_pGroup);
				else
				{
					g_Double2Str(3,m_pGroup->GetCondition()->GetEjectLength_Land(),&m_stDefault);
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
				}
			}
		}break;
		case 6:
		{
			if(str == NULL)
				str = m_stDefault;
			if(IsNumeric(str,m_dTaperEnd,true))
			{
				m_pGroup->GetCondition()->SetTaperEndHt(m_dTaperEnd);
				double ht = m_pGroup->GetCondition()->GetTaperHt() - m_dTaperEnd;

				if(fabs(ht) <= ZERO)
				{
					CString temp;
					temp = _T("The same height");
					SendMessageCommand(MSG_ERROR,-1,(PVOID)&temp);
					break;
				}
				g_Double2Str(3,m_pGroup->GetCondition()->GetEjectAngle_0(),&m_stDefault);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
			}
		}break;
		case 8:
		{
			if(str == NULL)
				str = m_stDefault;
			if(IsNumeric(str,m_lgTan,true))
			{
				if(m_lgTan == 0)
				{
					CString temp;
					temp = _T("It must be greater than zero");
					SendMessageCommand(MSG_ERROR,-1,(PVOID)&temp);
					break;
				}
				m_pGroup->GetCondition()->SetEjectLength_Land(m_lgTan);
				g_Double2Str(3,m_pGroup->GetCondition()->GetEjectLandClearance(),&m_stDefault);
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(++m_iLBtnCount),(PVOID)&m_stDefault);
//				FinishProcess(m_pGroup);
			}
		}break;
		case 9:
		{
			double lg;
			if(str == NULL)
				str = m_stDefault;
			if(IsNumeric(str,lg,true))
			{
				m_pGroup->GetCondition()->SetEjectLandClearance(lg);
				FinishProcess(m_pGroup);
			}
		}break;
	}
	return TRUE;
}

bool CCreateWireClose::Escape(int mode)
{
	bool rt=true;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount > 0)
			{
				if(m_iLBtnCount == ELEMENT_OVERLAP)
				{
					m_iLBtnCount = 0;
					ClearAllSelected(&m_ArrSel);
					RemoveAll_PointData(&m_Arr);
//					m_pDArray->ClearAllFlag();
					if(m_bProcess4axis == TRUE)
						m_p4AxisCl = NULL;
				}
				else if(m_iLBtnCount == 5)
				{
					m_bSel = false;
					m_iLBtnCount = 1;
				}
				else if(m_iLBtnCount == PICK_PUNCH_POSITION)
				{
					m_pGroup = NULL;
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
				}
				else if (m_iLBtnCount == PICK_PUNCH_4AXIS)
				{
					if(m_b4Axis == TRUE)
					{
						if(m_pGroup)
						{
							delete m_pGroup;
							m_pGroup = NULL;
						}
						if(m_p4AxisCl)
						{
							delete m_p4AxisCl;
							m_p4AxisCl = NULL;
						}
					}
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
				}
				else
					m_iLBtnCount--;

//				if(m_iLBtnCount == 5)
//					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				if(m_iLBtnCount == 0)
				{
					m_bSel = false;
					SetThreadBit(MY_POINT|MY_CIRCLE,true);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount+1));
				}
				else
				{
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				}
				rt = true;
			}
			else
				rt = false;
		}break;
		case RT_WHILL:
		{
			OnMouseWheel(0,0,CPoint(0,0));
		}break;
	}
	return rt;
}

////////////////////////////////////////////////////////////////////////////////
////// glue 경로를 생성한다
//////////////////////////////////////////////////////////////////////////
CDefineMachine::CDefineMachine(void)
{
	InitSetCreateMessage();
	m_iLBtnCount = 0;
	m_pFind1st = NULL;
	m_pDraw2nd = NULL;
//	SetMode(WIRE_MACH_SET);
}

CDefineMachine::CDefineMachine(int mode)
{
	//LogWrite(_T("CCreateGlueOpen"),_T("Start"));
	InitSetCreateMessage();
	m_iLBtnCount = 0;
	m_pFind1st = NULL;
	m_pDraw2nd = NULL;
	SetMode(mode);
}

CDefineMachine::~CDefineMachine(void)
{
	if(m_pFind1st)
	{
		m_pFind1st->ClearSelect();
		m_pFind1st->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor());
	}
	if(m_pDraw2nd)
	{
		m_pDraw2nd->ClearSelect();
		m_pDraw2nd->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor());
	}
	//LogWrite(_T("CCreateGlueOpen"),_T("End"));
}

void CDefineMachine::InitSetCreateMessage()
{
	SetCreateMessage(0,IDS_MESSAGE_CL_58);
	SetCreateMessage(1,IDS_MESSAGE_CL_16);
}

void CDefineMachine::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	if(GetMode() != 0) return;
	int cnt;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			CDPoint ptPick;
			m_pFind1st =  FindItem(SEL_ENT_CL_OPEN,pt,ptPick,cnt,g_GetDrawItemMask());
			if(m_pFind1st)
			{
				m_iLBtnCount++;
				if(m_pFind1st->GetStartPoint().Length(ptPick) <  m_pFind1st->GetEndPoint().Length(ptPick))
					m_pt1st = m_pFind1st->GetStartPoint();
				else
					m_pt1st = m_pFind1st->GetEndPoint();

				m_pFind1st->SetFirst();
				m_pFind1st->SetSelected();
				m_pFind1st->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor());
				SendMessageCommand(MSG_POINT,0,(PVOID)&m_pt1st);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			}
		}break;
		case 1:
		{
			CDPoint ptPick;
			m_pDraw2nd =  m_pDArray->FindItem(m_pView->snap,SEL_ENT_CL_OPEN,m_pView,pt,ptPick,&m_Arrmulti,m_nMaxGap,NULL);
			if(m_pDraw2nd)
			{
				if(m_pDraw2nd->GetStartPoint().Length(ptPick) <  m_pDraw2nd->GetEndPoint().Length(ptPick))
					m_pt2nd = m_pDraw2nd->GetStartPoint();
				else
					m_pt2nd = m_pDraw2nd->GetEndPoint();
				m_pDraw2nd->SetSecond();
				m_pDraw2nd->SetSelected();
				m_pDraw2nd->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor());
				Sleep(100);
				m_pDArray->ClearAllFlag();
				SendMessageCommand(MSG_POINT,0,(PVOID)&m_pt2nd);

				BOOL rt;
				CCl_Group * pClGrp; 
				pClGrp = new CCl_Group();
				pClGrp->SetColor(COLOR_BLUE);
/////////////////////////  clconvert
//				rt = Chain(pClGrp,m_pt1st,m_pt2nd,m_pFind1st,m_pDraw2nd);

				rt = m_pDArray->ChainElement(COLOR_BLUE,pClGrp,m_pt1st,m_pt1st,m_pt2nd,m_pFind1st,m_pDraw2nd,NULL,&m_ArrSel);
				if(rt == TRUE)
				{
			///////////////////     Completed to chain
					pClGrp->SetHomeStartPoint(m_pt1st);
					ClConvert(pClGrp);
					m_iLBtnCount = 0;
					pClGrp->PlotEntity(m_pView,GetViewHDC(),COLOR_MYSELF);
					SendMessageCommand(MSG_DONE,IDS_MESSAGE_CL_61);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else if(rt == CL_JOIN_TWO_MORE) // 두요소 이상 연결 되어 있을때
					m_iLBtnCount = 2;
				else
				{
			///////////////////     fault to chain
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
				}

				m_pFind1st->ClearSelect();
				m_pDraw2nd->ClearSelect();
//				m_pFind1st->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor());
//				m_pDraw2nd->PlotEntity(m_pView,GetViewHDC(),m_pDraw2nd->GetColor());
				m_pFind1st = NULL;
				m_pDraw2nd = NULL;
			}
			else
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			}
		}break;
		case 2:
		{
		}break;
	}
}


void CDefineMachine::ProcessClearAll()
{
	g_SendMessage_VIEW(EMT_REDRAW);
}

/*	CDrawLinkGroup * pClGrp; 
	m_pFind1st = pDraw;
	m_pFind1st->SetFirst();
	m_pFind1st->SetSelected();
	pClGrp = Chain(WIRE_CLOSE,m_pFind1st,pt,NULL,pt);
	pClGrp->PlotEntity(m_pView,GetViewHDC(),pClGrp->GetColor());
	ClConvert(pClGrp);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
*/


void CDefineMachine::ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL Rbtn)
{
}

BOOL CDefineMachine::SetInput(UINT nChar,LPCTSTR str)
{
 	if(m_mode == WIRE_CLEARALL)
	{
		if((str == NULL) || (wcscmp(str,_T("y")) == 0) || (wcscmp(str,_T("Y")) == 0))
			ProcessClearAll();
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	}
	else
	{
		if((str == NULL) || (wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
		{
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
			m_bZoom = TRUE;
		}
	}
	return TRUE;
}
BOOL CDefineMachine::SetMode(int type)
{
	BOOL rt = TRUE;
	m_mode = type;
	switch(m_mode)
	{
		case GLUE_SET: SetGlueProperty();break;
		case WIRE_MACH_SET:
		{
			CString str =_T("Post files(*.pst)|*.pst||");
			CString ext = _T(".pst");
			CString szdefault = g_GetArrCharName(NO_INW_POSTNAME);
			CFileDialog dlg(TRUE,ext,szdefault,OFN_OVERWRITEPROMPT ,str, NULL);
			if (dlg.DoModal() == IDOK)
			{
				szdefault = dlg.GetPathName();
				g_SetArrCharName(NO_INW_POSTNAME,szdefault.GetBuffer());
				AfxGetApp()->WriteProfileString(_T("POST"), _T("MachName"),szdefault);
				CPostProcessor post(WIRE_SAVE);
				post.SetMachine(g_pCWnd->GetSafeHwnd(),szdefault);			}
		}break;
		case WIRE_SAVE:
		{
			CPostProcessor post(WIRE_SAVE);
			CString szdefault = AfxGetApp()->GetProfileString(_T("POST"), _T("MachName"),_T("mycam"));
			rt = post.SetMachine(g_pCWnd->GetSafeHwnd(),szdefault);
			if(rt == TRUE)
			{
				post.PostExec();
			}
		}break;
		case WIRE_CLEARALL:
		{
			SetCreateMessage(0,IDS_MESSAGE_CL_67);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		}break;
	}
	return rt;
}

void CDefineMachine::SetGlueProperty()
{
}

void CDefineMachine::SaveNC(CString stfile)
{
	CStdioFile Outputfile;
	CFileException FileExc;
	UINT nOpenFlags;
	nOpenFlags = CFile::modeWrite | CFile::modeCreate;
	if(!Outputfile.Open(stfile, nOpenFlags, &FileExc))
	{
		FileExc.ReportError();
		return;
	}
	else
	{
	}
	Outputfile.Close();
}


