#include "StdAfx.h"
#include "CreateWireOpenCut.h"

#include "../mydraw/globalset_draw.h"
#include "../mydraw/polyline.h"
#include "../mydraw/insert.h"

#include "wiresetdlg.h"
#include "Global_wire.h"

#include "Resource.h"

#define NO_1st_NONE 0 // 처음 요소가 선,원호
#define NO_1st_PNT 1  // 첫 요소 점
#define NO_1st_DIR 2

#define NO_FIRST_SEL 0
#define NO_DIR_PATH 1
#define NO_2nd_ELE 2
#define NO_1st_ELE 3
#define NO_LAST_PT 4
#define NO_FIN_PCS 5
#define NO_ST_4AXIS_1ST 6
#define NO_ST_4AXIS_2ND 8
CCreateWireOpenCut::CCreateWireOpenCut()
{
	CString str= _T("**CCreaterWireOpenCut-Start");
 	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_iLBtnCount = 0;
	InitSetCreateMessage();
	if(LoadParameter() == FALSE)
		g_SendMessage_VIEW(WIRE_DONE_BREAK,NULL);
}

CCreateWireOpenCut::CCreateWireOpenCut(int type)
{
	CString str= _T("**CCreaterWireOpenCut-Start");
 	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_iLBtnCount = 0;
	InitSetCreateMessage();
	if(type == AXIS_4_O)
		m_b4Axis = TRUE;
	else
		m_b4Axis = FALSE;
	if(LoadParameter() == FALSE)
		g_SendMessage_VIEW(WIRE_DONE_BREAK,NULL);
}

CCreateWireOpenCut::~CCreateWireOpenCut(void)
{
	if(m_pFind1st)
	{
		m_pFind1st->ClearSelect();
		m_pFind1st->PlotEntity(m_pView,GetViewHDC(),m_pFind1st->GetColor());
	}
//	if(m_pPtEnd)
//	{
//		m_pPtEnd->SetSelected(false);
//    m_pPtEnd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pPtEnd->GetColorRGB());
//	}
	if(m_pGroup)
	{
		delete m_pGroup;
		m_pGroup = NULL;
	}
	CString str = _T("**CreateWire-End");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
	//LogWrite(_T("CCreateWireOpen"),_T("End"));
}

void CCreateWireOpenCut::InitSetCreateMessage()
{
	SetCreateMessage(NO_FIRST_SEL,IDS_MESSAGE_CL_15);
	SetCreateMessage(1,IDS_MESSAGE_CL_19);
	SetCreateMessage(2,IDS_MESSAGE_CL_180);
	SetCreateMessage(3,IDS_MESSAGE_CL_265);
	SetCreateMessage(4,IDS_MESSAGE_CL_83);
	SetCreateMessage(5,IDS_MESSAGE_CL_64);
	SetCreateMessage(NO_ST_4AXIS_1ST,IDS_MESSAGE_CL_7);
	SetCreateMessage(NO_ST_4AXIS_2ND,IDS_MESSAGE_CL_8);
	m_pGroup = NULL;
	m_b1stpt = false;
	SetThreadBit(MY_POINT|MY_LINE|MY_ARC);
	FindThreadStart();
}

BOOL CCreateWireOpenCut::LoadParameter()
{
	BOOL rt = FALSE;
	if(m_pInforOrg == NULL)
	{
		m_pInforOrg = new CWireSetInfor();
	}
	CWireSetDlg dlg(m_pInforOrg,NULL,m_sName,0,OPEN_CUT);
	if(dlg.DoModal() == IDOK)
	{
		m_z1 = dlg.m_Ht_Z1;
		m_z2 = dlg.m_Ht_Z2;
		m_z5 = dlg.m_Ht_Z5;
		m_htPd = dlg.m_dHt_PD;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		rt = TRUE;
	}
	else
		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
	return rt;
}


void CCreateWireOpenCut::OnLButtonDown(UINT nFlags, CPoint pt)
{ 
	int cnt;
	CDPoint ptPick;
	switch(m_iLBtnCount)
	{
		case CHAIN_BREAKED:
		{
			if(Join_TwoBreakElement(pt) == true)
			{
				if(ReStartChain(NULL,NULL) == CL_JOIN_DONE)
					Decide_Finish_Open(m_nCutMode);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case NO_FIRST_SEL:
		{
			m_pFind1st =  GetThreadEle();//FindItem(FIND_NEAR,pt,ptPick,cnt,SEL_ENT_CL_OPEN | MY_POINT);
			if(m_pFind1st)
			{
				if((m_pFind1st->GetShapeType() == ENT_POINT) || (m_pFind1st->GetShapeType() == ENT_CIRCLE))
				{
					m_iLBtnCount = NO_1st_ELE;
					m_b1stpt = true;
					m_nCutMode = OPEN_CUT;
					m_pt1st = m_pFind1st->GetPoint();
					m_ptStart = m_pt1st;
					m_ptEnd = m_pt1st;
					m_pt_st_search = m_pt1st;
					m_pt_end_search = m_pt_st_search;
					m_ptStart.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
				}
				else
				{
					m_nCutMode = OPEN_CUT_NONE_START;
					m_iLBtnCount = NO_DIR_PATH;
					m_pFind1st->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					ptPick = GetThreadNearPoint();
					m_pt_st_search = m_pFind1st->GetNear_Point_StorEnd(ptPick);
					m_pt_end_search = m_pt_st_search;
					m_ptStart = m_pt_st_search;
					m_ptEnd = m_pt_st_search;
					if(m_pFind1st->IsNear_Point_StorEnd(m_pt_st_search) == NEAR_END)
						m_pFind1st->SwapData();
#ifdef _DEBUG
m_pt_st_search.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
					DrawDirectionArrow(m_pFind1st,ptPick);
				}
				SetThreadBit(MY_LINE|MY_ARC);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case NO_1st_ELE:
		{
#ifdef _DEBUG
m_pt_st_search.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
//			m_pFind1st =  FindItem(FIND_NEAR,pt,ptPick,cnt,SEL_ENT_CL_OPEN);
			m_pFind1st =  GetThreadEle();
			if(m_pFind1st)
			{
				m_pFind1st->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				ptPick = GetThreadNearPoint();
				m_pt_st_search = m_pFind1st->GetNear_Point_StorEnd(ptPick);
				if(m_pFind1st->IsNear_Point_StorEnd(m_pt_st_search) == NEAR_END)
					m_pFind1st->SwapData();
//m_ptStart을 기준으로 가까운 쪽으로 offset방향을 정한다.
				if(g_isOpenCom_Auto() == TRUE)
					GetCondition()->AdjustOFfsetDir_Taper(m_pFind1st->OffsetSide(m_ptStart));
				DrawDirectionArrow(m_pFind1st,m_pt_st_search);

#ifdef _DEBUG
m_pt_st_search.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
				m_iLBtnCount = NO_DIR_PATH;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				SetThreadBit(MY_LINE|MY_ARC);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case NO_ST_4AXIS_1ST:
		{
			m_pFind1st =  GetThreadEle();
			if(m_pFind1st)
			{
				m_pFind1st->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				ptPick = GetThreadNearPoint();
				m_pt_st_search = m_pFind1st->GetNear_Point_StorEnd(ptPick);
				if(m_pFind1st->IsNear_Point_StorEnd(m_pt_st_search) == NEAR_END)
					m_pFind1st->SwapData();
				DrawDirectionArrow(m_pFind1st,m_pt_st_search);
				m_iLBtnCount = NO_ST_4AXIS_2ND;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case NO_ST_4AXIS_2ND:
		{
			int rt;
			m_pDraw2nd =  GetThreadEle();
//			m_pDraw2nd =  FindItem(FIND_NEAR,pt,ptPick,cnt,SEL_ENT_CL_OPEN);
			if(m_pDraw2nd)
			{
				ptPick = GetThreadNearPoint();
				m_pt_end_search = m_pDraw2nd->GetNear_Point_StorEnd(ptPick,FALSE);
				if(m_pDraw2nd->IsNear_Point_StorEnd(m_pt_end_search) == NEAR_START)
					m_pDraw2nd->SwapData();
				if(ReStartChain(&m_pt_st_search,&m_pt_end_search,m_pFind1st) == CL_JOIN_DONE)
				{
					Decide_Finish_Open(OPEN_CUT);
					SetThreadBit(MY_POINT);
					m_iLBtnCount = NO_FIRST_SEL;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case NO_DIR_PATH:
		{
			if((nFlags & MK_CONTROL) > 0)
			{
				int diroff;
				RemoveDrawDirectionArrow(m_pFind1st,m_ptPick);
				m_ptPick = pt;
				m_ptPick = m_ptPick.Screen2Real(m_pView);
//				m_ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,63,255));
				diroff = SetDiaCompensation(m_ptPick,m_pFind1st);
				GetCondition()->AdjustOFfsetDir_Taper(diroff);
				DrawDirectionArrow(m_pFind1st,m_ptPick);
			}
			else
			{
				m_pDraw2nd =  GetThreadEle();
				if(m_pDraw2nd)
				{
					m_pDraw2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
					ptPick = GetThreadNearPoint();
					m_pt_end_search = m_pDraw2nd->GetNear_Point_StorEnd(ptPick,FALSE);
					if(m_pDraw2nd->IsNear_Point_StorEnd(m_pt_end_search) == NEAR_START)
						m_pDraw2nd->SwapData();
					m_iLBtnCount = NO_FIN_PCS;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					SetThreadBit(MY_POINT);
#ifdef _DEBUG
m_pt_end_search.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
#endif
				}
			}
		}break;
		case NO_2nd_ELE:
		{
			int rt;
			m_pDraw2nd =  GetThreadEle();
			if(m_pDraw2nd)
			{
				ptPick = GetThreadNearPoint();
				m_pt_end_search = m_pDraw2nd->GetNear_Point_StorEnd(ptPick,FALSE);
				if(m_pDraw2nd->IsNear_Point_StorEnd(m_pt_end_search) == NEAR_START)
					m_pDraw2nd->SwapData();
				if(m_bProcess4axis == TRUE)
				{
					if(ReStartChain(&m_pt_st_search,&m_pt_end_search,m_pFind1st) == CL_JOIN_DONE)
					{
						Decide_Finish_Open(OPEN_CUT);
						SetThreadBit(MY_POINT);
					}
				}
				else
					SetThreadBit(MY_POINT);
		}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case NO_LAST_PT:
		{
			m_pDraw2nd =  GetThreadEle();
			if(m_pDraw2nd)
			{
				m_pDraw2nd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				ptPick = GetThreadNearPoint();
				m_pt3rd = m_pDraw2nd->GetNear_Point_StorEnd(ptPick,FALSE);

				m_pt3rd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,63,255));
				m_iLBtnCount = NO_FIN_PCS;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				SetThreadBit(MY_POINT);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case NO_FIN_PCS:
		{
			int rt;
			m_pFind3rd =  GetThreadEle();
			if(m_pFind3rd)
			{
				ptPick = GetThreadNearPoint();
				if(m_pDraw2nd->IsNear_Point_StorEnd(ptPick) == NEAR_START)
					m_pDraw2nd->SwapData();

				m_ptEnd = m_pFind3rd->GetPoint();
				m_pFind3rd->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				m_pFind3rd = NULL;
				if(ReStartChain(&m_pt_st_search,&m_pt_end_search,m_pFind1st) == CL_JOIN_DONE)
				{
					Decide_Finish_Open(OPEN_CUT);
					if(m_bProcess4axis == TRUE)
					{
						SetThreadBit(MY_LINE|MY_ARC);
						m_iLBtnCount = NO_ST_4AXIS_1ST;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(NO_ST_4AXIS_1ST));
					}
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case ELEMENT_OVERLAP:
		{
			int cnt;
			CDPoint ptReal;
			ptReal = pt;
			if(FindArray(&m_ArrSel,ptReal,cnt))
				m_NoSel = cnt;
			else
				m_NoSel = NextVal(m_NoSel);
			DrawChainElement(m_pGroup,NULL);
			m_pDraw2nd = (CDraw*)m_ArrSel.GetAt(m_NoSel);
			SendMessageCommand(MSG_COMMAND,IDS_MESSAGE_CL_275);
		}break;
/*		case PICK_PUNCH_4AXIS:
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
					Search_Start_EndPoint(m_pDraw2nd,m_ptStart);
					if(ReStartChain(&m_pt_st_search,&m_pt_end_search) == CL_JOIN_DONE)
					{
						Decide_Finish();
					}
				}
			}
		}break;*/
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
	return;
}

void CCreateWireOpenCut::OnMouseMove(UINT nFlags, CPoint point)
{
	static CDPoint ptPick;
	 m_ptCurrentCursor = point;
	if((nFlags & MK_MBUTTON) > 0)
	{ 
		DrawChainElement(m_pGroup,NULL);
	}
	if(m_b1stpt == true)
		m_ptStart.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	DrawHiLight();
	if(m_pFind1st)
		m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	if(m_pFind2nd)
		m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
/*	if(m_pHiLightEle)
	{
		ptPick = point;
		ptPick = ptPick.Screen2Real(m_pView);
		if(m_pHiLightEle->IsNear_Point_StorEnd(ptPick) == NEAR_END)
			m_pHiLightEle->SwapData();
		ptPick = m_pHiLightEle->GetNear_Point_StorEnd(ptPick);
		DrawDirectionArrow(m_pHiLightEle,ptPick);
	}
	*/
}

BOOL CCreateWireOpenCut::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	DrawChainElement(m_pGroup,NULL);
	if(m_b1stpt == true)
		m_ptStart.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	return TRUE;
}

int CCreateWireOpenCut::MakeClGroup(CDPoint * pts,CDPoint * pte)
{
	int rt;
	rt = ReStartChain(pts,pte);
	if(pts && pte)
	{
		if(rt == CL_JOIN_DONE)
			Decide_Finish_Open(m_nCutMode);
	}
	else
	{
		Decide_Finish_Open(m_nCutMode);
		rt = CL_JOIN_DONE;
	}
	return rt;
}
void CCreateWireOpenCut::OnRButtonDown(UINT nFlags, CPoint pt)
{
	int rt;
	CDraw * pDraw=NULL;
	if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
	{
		switch(m_iLBtnCount)
		{
			case ELEMENT_OVERLAP:
			case NO_FIN_PCS:
			{
				pDraw = (CDraw*)m_ArrSel.GetAt(m_NoSel);
				ClearAllSelected(&m_ArrSel);
				pDraw->SetSelected();
				m_arrChain.Add(pDraw);
				m_arrOverLap.Add(pDraw);
//				rt = ReStartChain(&m_pt_st_search,&m_pt_end_search,m_pFind1st);
#ifdef _DEBUG
				pDraw->GetPoint(FALSE).glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
				rt = ReStartChain(&pDraw->GetPoint(FALSE),&m_pt_end_search,NULL);
				if(rt == CL_JOIN_DONE)
				{
					Decide_Finish_Open(m_nCutMode);
					m_b1stpt = false;
				}
			}break;
			case NO_DIR_PATH:
			{
				rt = ReStartChain(&m_pt_st_search,NULL,m_pFind1st);
				Decide_Finish_Open(m_nCutMode);
				m_b1stpt = false;
			}break;
			case NO_2nd_ELE:
				break;
			case NO_LAST_PT:
			{
			}break;
			default:
				g_SendMessage_VIEW(WIRE_DONE_BREAK,NULL);
			break;
		}
	}
}

bool CCreateWireOpenCut::Escape(int mode)
{
	bool rt=true;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount == ELEMENT_OVERLAP)
			{
				m_iLBtnCount = 0;
				ClearAllSelected(&m_ArrSel);
				RemoveAll_PointData(&m_Arr);
			}
			else if(m_iLBtnCount == NO_DIR_PATH)
			{
				RemoveDrawDirectionArrow(m_pFind1st,m_ptPick);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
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

bool CCreateWireOpenCut::ReDraw(int mode)
{
	if(m_iLBtnCount == NO_DIR_PATH)
		DrawDirectionArrow(m_pFind1st,m_ptPick);
	if(m_iLBtnCount == ELEMENT_OVERLAP)
		DrawChainElement(m_pGroup,NULL);
	if(m_iLBtnCount == CHAIN_BREAKED)
	{
		CDPoint ptLast = GetChainTailPoint();
		ptLast.SetDrawStyle(POINT_CIR_TRYANGLE,7);
		ptLast.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,TEMP_COL_CIRCLE);
	}
	if(m_pFind1st)
		m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	if(m_pFind2nd)
		m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
	if(m_pGroup)
	{
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
	}

	return false;
}


int CCreateWireOpenCut::SetDiaCompensation(CDPoint ptBase,CDraw * pDraw1st)
{
	int diroff = OFFSET_ON;
	switch(pDraw1st->GetShapeType())
	{
		case ENT_LINE:
		{
			double ang = pDraw1st->GetAngle();
			CDPoint pl,pr;
			pl = pDraw1st->GetPoint().Rotate(ang + PI_HARF,1.);
			pr = pDraw1st->GetPoint().Rotate(ang - PI_HARF,1.);
			if(ptBase.Length(pl) < ptBase.Length(pr))
				diroff = OFFSET_LEFT;
			else
				diroff = OFFSET_RIGHT;
		}break;
		case ENT_ARC:
		{
			BOOL more_small;
			if(((CArc*)pDraw1st)->GetCenterPoint().Length(ptBase) < ((CArc*)pDraw1st)->GetRadius())
				more_small = TRUE; else more_small = FALSE;
			if(((CArc*)pDraw1st)->GetDir() == DIR_CCW)
			{
				if(more_small == TRUE)
					diroff = OFFSET_LEFT;
				else
				diroff = OFFSET_RIGHT;
			}
			else
			{
				if(more_small == TRUE)
					diroff = OFFSET_RIGHT;
				else
					diroff = OFFSET_LEFT;
			}
		}break;
	}
	return diroff;
}


BOOL CCreateWireOpenCut::SetInput(UINT nChar,LPCTSTR str)
{
	if((str == NULL) || (wcscmp(str,_T("w")) == 0) || (wcscmp(str,_T("W")) == 0))
	{
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
		m_bZoom = TRUE;
	}
	return TRUE;
}

