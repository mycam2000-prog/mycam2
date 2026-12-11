#include "StdAfx.h"
#include "ToolModify.h"
#include "ClAddPunchLead.h"

#include "PunchInsDlg.h"
#include "Resource.h"

CClInsertPunchLead::CClInsertPunchLead(void)
{
	InitSetCreateMessage();
}

CClInsertPunchLead::CClInsertPunchLead(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CClInsertPunchLead-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	InitSetCreateMessage();
}

CClInsertPunchLead::~CClInsertPunchLead()
{
	if(m_pGroup)
	{
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CClInsertPunchLead-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClInsertPunchLead::InitSetCreateMessage()
{
	m_pGroup = NULL;
	m_bFirst = TRUE;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_66);
	SetCreateMessage(1,IDS_MESSAGE_81);
	SetCreateMessage(2,IDS_MESSAGE_173);
	SetCreateMessage(3,IDS_MESSAGE_84);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	for(int i =0; i < NO_SEL_MAX; i++)
	{
		m_pEleSel[i] = NULL;
		m_pArr2nd[i] = NULL;
	}
	m_noSelGrp = 0;
}

void CClInsertPunchLead::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	double tol;
	if(m_pGroup)
	{
		switch(m_iLBtnCount)
		{
			case 1:
			{
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
			}break;
			case 4:
			{
				if(m_pGroup->FindItem(FIND_NEAREST,SEL_ENT_FILLET,m_pView,m_pt2,m_ptInt2,tol,m_pArr2nd))
				{
					m_iLBtnCount = 0;
					m_ptInt2.PlotEntity(m_pView,GetViewHDC(),RGB(255,0,0));
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					Done(m_pGroup);
					m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
				}
			}break;
			default:
			{
				CCreateDraw::OnRButtonDown(nFlags,point);
			}
				break;
		}
	}
	else
			CCreateDraw::OnRButtonDown(nFlags,point);
}

BOOL CClInsertPunchLead::LoadDlg(CClLinkList * pList)
{
	BOOL rt;
	CPunchInsDlg dlg(m_pGroup->GetCondition());
	if(dlg.DoModal() == IDOK)
	{
		m_bClickMouse = dlg.m_bClickMouse;
		m_bFirst = FALSE;
		m_dOfflng = dlg.m_dOffLng;
		m_dJoinLng = dlg.m_dJoinLng;
		m_bApply = dlg.m_bApply;
		m_b2ndCnd = dlg.m_b2ndCnd;
		m_sApp2nd = dlg.m_sApp2nd; // 2번째 조건
		m_sApp3rd = dlg.m_sApp3rd;
		m_slngApp2nd = dlg.m_App2Lng;
		m_slngApp3rd = dlg.m_App3Lng;
		m_dPauselng = dlg.m_dPauselng;
		m_nSqcNo = dlg.m_nSqcNo;
		m_sUserSqr = dlg.m_sUserSqr;
		m_nRetract = dlg.m_bRetract;
		m_dlng_bridge = dlg.m_dlng_bridge;
		if(m_bClickMouse == TRUE)
			m_dlng_bridge = 0;
		m_dlng_remain = dlg.m_dlng_remain;
		m_dlng_remainNor = dlg.m_dlng_remainNor;
		m_dlng_normal = dlg.m_lngNormal;
		m_bSameApp = dlg.m_bSameApp;
		m_bStartPoint = dlg.m_bStartPoint;
//		if(m_dlng_remainNor == 0)
//			m_dlng_remainNor = m_dlng_normal;
		m_radHole= dlg.m_RadHole;
		m_bLeave = dlg.m_bLeave;
		m_iLBtnCount++;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_nNoLink = pList->GetAtNo(m_pGroup);
		rt = TRUE;
	}
	else
		rt = FALSE;
	return rt;
}

void CClInsertPunchLead::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	double tol;
	CDraw * pDraw;
	int cnt,snap;
	CClLinkList * pList;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(pList)
			{
				m_pGroup = m_pGroupSel[0];
				if(m_pGroup->GetPathType() == PATH_PUNCH)/* && (m_pGroup->GetAxis() == AXIS_2))*/
				{
//					m_pDArray->get
					m_pGroup->SetSelected(true);
	//				m_bRbutton_tool = TRUE;
					m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					if(LoadDlg(pList) == FALSE)
					{
						m_pGroup->SetSelected(false);
						m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
						m_iLBtnCount = 0;
					}
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_ERR_NOT_PUNCH);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
		}break;
		case 2:
		{
			pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(pList)
			{
				m_pGroup = m_pGroupSel[0];
				if(m_pGroup->GetPathType() == PATH_PUNCH)
				{
//					m_pDArray->get
					m_pGroup->SetSelected(true);
	//				m_bRbutton_tool = TRUE;
					m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_iLBtnCount=1;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					m_nNoLink = pList->GetAtNo(m_pGroup);
				}
			}
		}break;
		case 1:
		{
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = FIND_END;
			pDraw =	FindItem(snap,point,m_pt1,cnt,/*MY_POINT*/g_GetDrawItemMask(),NULL);
			if(cnt >= 0)
			{
				CDPoint ptInt;
				double lng;
				m_pt1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
				memset(m_pEleSel,0,sizeof(m_pEleSel));
				m_pEle1st = m_pGroup->FindItemNear(m_pt1,m_ptInt1,tol,m_pEleSel);
				m_pEle1st->GetData()->GetPerpendicular(m_pt1,ptInt,lng);
				ptInt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
				if(m_dlng_bridge != 0)
				{
					Do(m_dlng_bridge);
				}
				else
				{
					m_iLBtnCount = 3;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
		}break;
		case 3:
		{
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = FIND_END;//m_pView->snap;
			CDPoint ptPick;
			ptPick = point;
			ptPick = ptPick.Screen2Real(m_pView);
			pDraw =	FindItem(snap,point,m_pt2,cnt,/*MY_POINT*/g_GetDrawItemMask(),NULL);
			if(cnt >= 0)
			{
				m_iLBtnCount = 1;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pt2.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
				memset(m_pArr2nd,NULL,sizeof(m_pArr2nd));
				m_pEle2nd = m_pGroup->FindItemNear(m_pt2,m_ptInt2,tol,m_pArr2nd);

				CDPoint pt11,pt12,pt13;
				double lng;
				m_pEle2nd->GetData()->GetPerpendicular(m_pt2,pt13,lng);
				double ang = m_pEle2nd->GetAngle();
				m_dlng_normal = m_pt2.Length(pt13);
				if(m_dlng_remainNor != 0)
				{
					m_dlng_remainNor = m_dlng_normal - m_dOfflng;
				}
				if(m_pEle2nd->GetDiaCompensation() == CODE_DIR_COM_LEFT)
					m_pt2 = pt13.Rotate(ang+(PI/2),m_dlng_normal);
				else
					m_pt2 = pt13.Rotate(ang-(PI/2),m_dlng_normal);
/*
				pt11 = pt13.Rotate(ang+(PI/2),m_dlng_normal);
				pt12 = pt13.Rotate(ang-(PI/2),m_dlng_normal);
				if(m_pt1.Length(pt11) < m_pt1.Length(pt12))
					m_pt2 = pt11;
				else
					m_pt2 = pt12;
*/
//					Do(m_dlng_bridge);
				if(m_pGroup->GetAxis() == AXIS_2)
					Done(m_pGroup);
				else
				{
					Done_4Axis(m_pGroup);
					m_pGroup->SetUVElement_4Axis(0);
				}
				m_pGroup->Remove_CallList();
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
			}
		}break;
	}
}

BOOL CClInsertPunchLead::Do(double lngBrg)
{
	BOOL rt = FALSE;
	if(CalculateEndPoint_Bridge(m_pGroup,lngBrg/*,tol*/) == TRUE)
	{
		if(m_pGroup->GetAxis() == AXIS_2)
			Done(m_pGroup);
		else
		{
			Done_4Axis(m_pGroup);
			m_pGroup->SetUVElement_4Axis(0);
		}
//		m_pGroup->SetUVElement();
//		m_pGroup->JoinUVElement();
		m_pGroup->Remove_CallList();
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
		m_iLBtnCount = 1;
		if(m_bFirst == TRUE)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		else
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(2));
		m_bFirst = FALSE;
	}
	return rt;
}
BOOL CClInsertPunchLead::CalculateEndPoint_Bridge(CCl_Group * pGroup,double lngbrg/*,double tol*/)
{
	BOOL rt = FALSE;
	CDPoint ptInt;
	double lng,tol;
	lngbrg = 0 - fabs(lngbrg);
	if(lngbrg != 0)
	{
		int i;
		for(i=0; i < NO_SEL_MAX; i++)
		{
			if(m_pEleSel[i] != NULL)
				break;
		}
		m_pEleSel[i]->GetData()->GetPerpendicular(m_pt1,ptInt,lng); 
		lng = m_pEleSel[i]->GetLength(ptInt,TRUE);
		if(lng < fabs(lngbrg))
		{
			if(lng > 0.3)
			{
				lngbrg = 0.3 - lng;
			}
			else
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
			}
		}
		double ang = m_pEleSel[i]->GetAngle();
		ptInt = m_pEleSel[i]->GetPointLength((lng + lngbrg),TRUE);
		switch(m_pEleSel[i]->GetMoveType())
		{
			case MOVE_LINE:
			{
				if(m_pEleSel[i]->GetDiaCompensation() == CODE_DIR_COM_LEFT)
					m_pt2 = ptInt.Rotate(ang+(PI/2),m_dlng_normal);
				else
					m_pt2 = ptInt.Rotate(ang-(PI/2),m_dlng_normal);
			}break;
			case MOVE_ARC_CW:
			{
				ang = m_pEleSel[i]->GetCenterPoint().Angle(ptInt);
				if(m_pEleSel[i]->GetDiaCompensation() == CODE_DIR_COM_LEFT)
					m_pt2 = ptInt.Rotate(ang,m_dlng_normal);
				else
					m_pt2 = ptInt.Rotate(ang,-m_dlng_normal);
			}break;
			case MOVE_ARC_CCW:
			{
				ang = m_pEleSel[i]->GetCenterPoint().Angle(ptInt);
				if(m_pEleSel[i]->GetDiaCompensation() == CODE_DIR_COM_LEFT)
					m_pt2 = ptInt.Rotate(ang,-m_dlng_normal);
				else
					m_pt2 = ptInt.Rotate(ang,m_dlng_normal);
			}break;
		}

		if(pGroup->GetAxis() == AXIS_4)
		{
			CDPoint pt4;
			m_pEleSel[i]->GetData4()->GetPerpendicular(m_pt1,ptInt,lng); 
			lng = m_pEleSel[i]->GetLength4(ptInt,TRUE);
			ptInt = m_pEleSel[i]->GetPointLength((lng + lngbrg),TRUE,AXIS_4);
			switch(m_pEleSel[i]->GetMoveType4())
			{
				case MOVE_LINE:
				{
					if(m_pEleSel[i]->GetDiaCompensation() == CODE_DIR_COM_LEFT)
						pt4 = ptInt.Rotate(ang+(PI/2),m_dlng_normal);
					else
						pt4 = ptInt.Rotate(ang-(PI/2),m_dlng_normal);
				}break;
				case MOVE_ARC_CW:
				{
					ang = m_pEleSel[i]->GetCenterPoint().Angle(ptInt);
					if(m_pEleSel[i]->GetDiaCompensation() == CODE_DIR_COM_LEFT)
						pt4 = ptInt.Rotate(ang,m_dlng_normal);
					else
						pt4 = ptInt.Rotate(ang,-m_dlng_normal);
				}break;
				case MOVE_ARC_CCW:
				{
					ang = m_pEleSel[i]->GetCenterPoint().Angle(ptInt);
					if(m_pEleSel[i]->GetDiaCompensation() == CODE_DIR_COM_LEFT)
						pt4 = ptInt.Rotate(ang,-m_dlng_normal);
					else
						pt4 = ptInt.Rotate(ang,m_dlng_normal);
				}break;
			}
			if(m_pt1.Length(pt4) < m_pt1.Length(m_pt2))
				m_pt2 = pt4;
		}

		memset(m_pArr2nd,NULL,sizeof(m_pArr2nd));
		m_pEle2nd = m_pGroup->FindItemNear(m_pt2,m_ptInt2,tol,m_pArr2nd);
		rt = TRUE;
	}
	return rt;
}

BOOL CClInsertPunchLead::SetInput(UINT nChar,LPCTSTR str)
{
	if(_tcslen(str) == 0) return FALSE;
	double x;
 	if(m_iLBtnCount == 3)
	{
		if(IsNumeric(str,x,true))
		{
			Do(x);
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	return TRUE;
}


CCl_Ele * CClInsertPunchLead::MakeNewBridge(CCl_Group * pGroup,CDPoint pt1,CDPoint pt2,CCl_Ele * p1st,CCl_Ele * p2nd,double lngoff,double lngjoin)
{
	bool rvs = false;
	CGlobalSet_Draw creele;
	CCl_Ele * pTail,* pHead,* pCopy,* pApp,* pNewBridge;
	CDPoint ptInt,ptInt2,ptEnd;
	ptEnd = pt2;

	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] != NULL)
		{
			m_n1st_1 = i;
			break;
		}
	}
	for(int i =m_n1st_1+1; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] == NULL)
		{
			m_n1st_2 = i;
			break;
		}
	}

	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(m_pArr2nd[i] != NULL)
		{
			m_n2nd_1 = i;
			break;
		}
	}
	for(int i =m_n2nd_1+1; i < NO_SEL_MAX; i++)
	{
		if(m_pArr2nd[i] == NULL)
		{
			m_n2nd_2 = i;
			break;
		}
	}

	if((m_n1st_1 != m_n2nd_1) || (m_n1st_2 != m_n2nd_2))
		return NULL;

	p1st = m_pEleSel[m_n1st_1];
	p2nd = m_pArr2nd[m_n2nd_1];
	double lng;
//	p1st->FindItem(FIND_NEAR,m_pView,FIND_RADIUS,pt1,ptInt,MAX_TOL);
//	p2nd->FindItem(FIND_NEAR,m_pView,FIND_RADIUS,pt2,ptInt2,MAX_TOL);
	p1st->GetData()->GetPerpendicular(pt1,ptInt,lng);
	p2nd->GetData()->GetPerpendicular(pt2,ptInt2,lng);
	if(p1st == p2nd)
	{
		if(p1st->GetData()->GetLength(TRUE,ptInt2) < p1st->GetData()->GetLength(TRUE,ptInt))
			rvs = true;
	}
	else
	{
		if(pGroup->NoFindEle(p1st) > pGroup->NoFindEle(p2nd))
			rvs = true;
	}
	if(rvs)
	{
		pTail = p1st;
		p1st = p2nd;
		p2nd = pTail;
		CDPoint ptTemp;
		ptTemp = pt1;
		pt1 = pt2;
		pt2 = ptTemp;
		ptTemp = ptInt;
		ptInt = ptInt2;
		ptInt2 = ptTemp;
	}
	int no = pGroup->GetCondition()->GetCutNoGrid();
	no--;
	pGroup->GetCondition()->SetApproachCondition(no); // 조건 설정

	pCopy = creele.CreateCl_Ele(p1st);
	pCopy->SetXYPoint(ptInt,FALSE);
	pCopy->SetPropertyCutInfo(no,pGroup->GetCondition());
//	pCopy->SetColor(COLOR_CUTOFF);

	pNewBridge = creele.CreateCl_Ele(pt1);
	pNewBridge->SetPropertyCutInfo(no,pGroup->GetCondition());
	pNewBridge->SetColor(COLOR_CUTOFF);
	pApp = creele.CreateCl_Ele(pt1,ptInt);
	pApp->SetProperty(p1st);
	pApp->SetPropertyCutInfo(no,pGroup->GetCondition());
	pApp->SetApproachType(TYPE_APPROACH);
	pApp->SetShareData(no,POS_APP_INI_CODE,pGroup->GetCondition());
	pApp->FirstProperty(no,pGroup->GetCondition(),pGroup->GetCondition()->IsAppCode_to_MainCnd());
	pApp->SetColor(COLOR_CUTOFF);
	pNewBridge->Add(pApp);
	pCopy->SetPropertyCutInfo(no,pGroup->GetCondition());
	pNewBridge->Add(pCopy);
	if(p1st != p2nd)
	{
		pHead = p1st->m_pNext;
		while((pHead != p2nd) && (pHead != NULL))
		{
			pCopy = creele.CreateCl_Ele(pHead);
			pCopy->SetPropertyCutInfo(no,pGroup->GetCondition());
			pCopy->SetColor(COLOR_CUTOFF);
			pNewBridge->Add(pCopy);
			pHead = pHead->m_pNext;
		}
		if(pHead)
		{
			pCopy = creele.CreateCl_Ele(pHead);
			pCopy->SetPropertyCutInfo(no,pGroup->GetCondition());
			pCopy->SetColor(COLOR_CUTOFF);
			pNewBridge->Add(pCopy);
		}
		else 
			return NULL;
	}
	pCopy->SetXYPoint(ptInt2);
	pCopy->SetColor(COLOR_CUTOFF);
	pTail = creele.CreateCl_Ele(ptInt2,pt2);
	pTail->SetColor(COLOR_CUTOFF);
	pTail->SetPropertyCutInfo(no,pGroup->GetCondition());
	pTail->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
	pTail->SetShareData(no,POS_RCT_CODE,pGroup->GetCondition());
	pTail->SetOffClearance(OFFSET_ZERO);
	pNewBridge->Add(pTail);

	if(m_bApply)
	{  //접근 옵셋
		pCopy = pNewBridge->m_pNext;
		pGroup->OffsetBridge(AXIS_2,pCopy,pTail,pCopy->GetDiaCompensation(),lngoff);
//		pNewBridge->m_pNext->SetXYPoint(pCopy->GetXYPoint(FALSE));
//		pTail->SetXYPoint(pCopy->GetTail()->GetXYPoint(),FALSE);
	}

	if((m_bSameApp == TRUE) && (m_bApply == FALSE))
	{
		int no = pGroup->GetCondition()->GetCutNoGrid()-1;
		int dir = pNewBridge->m_pNext->GetDiaCompensation() - CODE_DIR_COM_CANCEL;
		if(dir == OFFSET_ON)
		{//녹이기 일때는 가공방향으로 한다
			dir	= pGroup->GetCondition()->GetTurnType();
			dir++;
		}
		pGroup->MakeAppBridgeType(no,dir,pNewBridge->m_pNext,pNewBridge->m_pNext->m_pNext);
		pGroup->MakeRetractBridgeType(no,dir,pTail->m_pReverse,pTail);
		pCopy = pTail->m_pReverse;
	}


	if(m_bStartPoint == TRUE) //시작점 출발
	{
		pTail = pGroup->ReverseClEleIndiAt_Origin(pGroup->GetCondition()->GetCutNoGrid()-1,pNewBridge,pTail);
		pNewBridge->SetXYPoint(m_pt1);
	}
		if(m_nRetract == 0)
			pTail->GetPre()->SetPause(STR_STOP_RETRACT);
		else if(m_nRetract == 1)
			pTail->GetPre()->SetPause(STR_WIRE_BREAK);

	if(m_dlng_remain != 0.) // 브릿지 매달기
		pGroup->ReBuildBridge_Remain(pNewBridge,m_dlng_remain,m_dlng_remainNor);

	if(m_dPauselng != 0.)
	{
		AddPauseEle(pGroup,pTail,0,m_dPauselng,m_bStartPoint);
	}

	return pNewBridge;
}

CCl_Ele * CClInsertPunchLead::MakeNewBridge_4Axis(CCl_Group * pGroup,CDPoint pt1,CDPoint pt2,CCl_Ele * p1st,CCl_Ele * p2nd,double lngoff,double lngjoin)
{
	bool rvs = false;
	CGlobalSet_Draw creele;
	CCl_Ele * pTail,* pHead,* pCopy,* pApp,* pNewBridge;
	CDPoint ptInt,ptInt2,ptEnd;
	ptEnd = pt2;

	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] != NULL)
		{
			m_n1st_1 = i;
			break;
		}
	}
	for(int i =m_n1st_1+1; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] == NULL)
		{
			m_n1st_2 = i;
			break;
		}
	}

	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(m_pArr2nd[i] != NULL)
		{
			m_n2nd_1 = i;
			break;
		}
	}
	for(int i =m_n2nd_1+1; i < NO_SEL_MAX; i++)
	{
		if(m_pArr2nd[i] == NULL)
		{
			m_n2nd_2 = i;
			break;
		}
	}

	if((m_n1st_1 != m_n2nd_1) || (m_n1st_2 != m_n2nd_2))
		return NULL;

	p1st = m_pEleSel[m_n1st_1];
	p2nd = m_pArr2nd[m_n2nd_1];
	double lng;
//	p1st->FindItem(FIND_NEAR,m_pView,FIND_RADIUS,pt1,ptInt,MAX_TOL);
//	p2nd->FindItem(FIND_NEAR,m_pView,FIND_RADIUS,pt2,ptInt2,MAX_TOL);
	CDPoint pt4_1,pt4_2;
	p1st->GetData()->GetPerpendicular(pt1,ptInt,lng);
	p1st->GetData4()->GetPerpendicular(pt1,pt4_1,lng);
	p2nd->GetData()->GetPerpendicular(pt2,ptInt2,lng);
	p2nd->GetData4()->GetPerpendicular(pt2,pt4_2,lng);
	if(p1st == p2nd)
	{
		if(p1st->GetData()->GetLength(TRUE,ptInt2) < p1st->GetData()->GetLength(TRUE,ptInt))
			rvs = true;
	}
	else
	{
		if(pGroup->NoFindEle(p1st) > pGroup->NoFindEle(p2nd))
			rvs = true;
	}
	if(rvs)
	{
		pTail = p1st;
		p1st = p2nd;
		p2nd = pTail;

		CDPoint ptTemp;
		ptTemp = pt1;
		pt1 = pt2;
		pt2 = ptTemp;

		ptTemp = ptInt;
		ptInt = ptInt2;
		ptInt2 = ptTemp;

		ptTemp = pt4_1;
		pt4_1 = pt4_2;
		pt4_2 = ptTemp;
	}
	int no = pGroup->GetCondition()->GetCutNoGrid();
	no--;
	pGroup->GetCondition()->SetApproachCondition(no); // 조건 설정
	pCopy = creele.CreateCl_Ele(p1st);
	pCopy->SetXYPoint(ptInt,FALSE);
	pCopy->SetXYPoint4(pt4_1,FALSE);
	pCopy->SetPropertyCutInfo(no,pGroup->GetCondition());
//	pCopy->SetColor(COLOR_CUTOFF);

	pNewBridge = creele.CreateCl_Ele(pt1);
	pNewBridge->Add4Axis(pt1);
	pNewBridge->SetPropertyCutInfo(no,pGroup->GetCondition());
	pNewBridge->SetColor(COLOR_CUTOFF);
	pApp = creele.CreateCl_Ele(pt1,ptInt);
	pApp->Add4Axis(pt1,pt4_1);
	pApp->SetProperty(p1st);
	pApp->SetPropertyCutInfo(no,pGroup->GetCondition());
	pApp->SetApproachType(TYPE_APPROACH);
	pApp->SetShareData(no,POS_APP_INI_CODE,pGroup->GetCondition());
	pApp->FirstProperty(no,pGroup->GetCondition(),pGroup->GetCondition()->IsAppCode_to_MainCnd());
	pApp->SetColor(COLOR_CUTOFF);
	pNewBridge->Add(pApp);
	pNewBridge->Add(pCopy);
	if(p1st != p2nd)
	{
		pHead = p1st->m_pNext;
		while((pHead != p2nd) && (pHead != NULL))
		{
			pCopy = creele.CreateCl_Ele(pHead);
			pCopy->SetPropertyCutInfo(no,pGroup->GetCondition());
			pCopy->SetColor(COLOR_CUTOFF);
			pNewBridge->Add(pCopy);
			pHead = pHead->m_pNext;
		}
		if(pHead)
		{
			pCopy = creele.CreateCl_Ele(pHead);
			pCopy->SetPropertyCutInfo(no,pGroup->GetCondition());
			pCopy->SetColor(COLOR_CUTOFF);
			pNewBridge->Add(pCopy);
		}
		else 
			return NULL;
	}
	pCopy->SetXYPoint(ptInt2);
	pCopy->SetXYPoint4(pt4_2);
	pCopy->SetColor(COLOR_CUTOFF);
	pTail = creele.CreateCl_Ele(ptInt2,pt2);
	pTail->Add4Axis(pt4_2,pt2);
	pTail->SetColor(COLOR_CUTOFF);
	pTail->SetPropertyCutInfo(no,pGroup->GetCondition());
	pTail->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);
	pTail->SetShareData(no,POS_RCT_CODE,pGroup->GetCondition());
	pTail->SetOffClearance(OFFSET_ZERO);
	pNewBridge->Add(pTail);

	if(m_bApply)
	{  //접근 옵셋
		pCopy = pNewBridge->m_pNext;
		pGroup->OffsetBridge(AXIS_2,pCopy,pTail,pCopy->GetDiaCompensation(),lngoff);
		if(pGroup->GetAxis() == AXIS_4)
			pGroup->OffsetBridge(AXIS_4,pCopy,pTail,pCopy->GetDiaCompensation(),lngoff);
//		pNewBridge->m_pNext->SetXYPoint(pCopy->GetXYPoint(FALSE));
//		pTail->SetXYPoint(pCopy->GetTail()->GetXYPoint(),FALSE);
	}

	if((m_bSameApp == TRUE) && (m_bApply == FALSE))
	{
		int no = pGroup->GetCondition()->GetCutNoGrid()-1;
		int dir = pNewBridge->m_pNext->GetDiaCompensation() - CODE_DIR_COM_CANCEL;
		if(dir == OFFSET_ON)
		{//녹이기 일때는 가공방향으로 한다
			dir	= pGroup->GetCondition()->GetTurnType();
			dir++;
		}
		pGroup->MakeAppBridgeType(no,dir,pNewBridge->m_pNext,pNewBridge->m_pNext->m_pNext);
		pGroup->MakeRetractBridgeType(no,dir,pTail->m_pReverse,pTail);
		pCopy = pTail->m_pReverse;
	}


	if(m_bStartPoint == TRUE) //시작점 출발
	{
		pTail = pGroup->ReverseClEleIndiAt_Origin(pGroup->GetCondition()->GetCutNoGrid()-1,pNewBridge,pTail);
		pNewBridge->SetXYPoint(m_pt1);
		pNewBridge->SetXYPoint4(m_pt1);
	}
		if(m_nRetract == 0)
			pTail->GetPre()->SetPause(STR_STOP_RETRACT);
		else if(m_nRetract == 1)
			pTail->GetPre()->SetPause(STR_WIRE_BREAK);

	if(m_dlng_remain != 0.) // 브릿지 매달기
		pGroup->ReBuildBridge_Remain(pNewBridge,m_dlng_remain,m_dlng_remainNor);

	if(m_dPauselng != 0.)
	{
		AddPauseEle(pGroup,pTail,0,m_dPauselng,m_bStartPoint);
	}

	return pNewBridge;
}

void CClInsertPunchLead::AddPauseEle(CCl_Group * pGroup,CCl_Ele * pPause,int no,double lngPause,BOOL bStart)
{
	if(pPause == NULL)
		pPause  = pGroup->GetAtIndi(no,-1);
	pPause = pPause->GetPre();
	double lng = pPause->GetLength();
	lngPause = fabs(lngPause);
	if(lngPause < lng)
	{
		CDPoint pt;
//		if(bStart == TRUE)
//			pt = pTail->GetPointLength(lngPause,TRUE);
//		else
			pt = pPause->GetXYPoint();
			pt = pPause->GetPoint(pt,lngPause,FALSE);
		CCl_Ele * pAdd;
		pAdd = new CCl_Ele(pPause);
		pAdd->SetXYPoint(pt,FALSE);
		if(pGroup->Is4AxisCut() == TRUE)
		{
			pt = pPause->GetXYPoint4();
			pt = pPause->GetPoint4(pt,lngPause,FALSE);
			pAdd->SetXYPoint4(pt,FALSE);
		}
		pPause->SetPause(STR_STOP_PAUSE);
		pPause->SetShareData(0,POS_PAUSE_ELE,pGroup->GetCondition());
		pPause->Insert(pAdd);
	}
	else
	{
		pPause->m_pReverse->SetPause(STR_STOP_PAUSE);
		pPause->m_pReverse->SetShareData(0,POS_PAUSE_ELE,pGroup->GetCondition());
	}
	pPause->SetProperty_PauseStr(pGroup->GetCondition());
}

void CClInsertPunchLead::Done(CCl_Group * pGroup)
{
	CDPoint ptInt,ptInt2,pt1,pt2;
	CDPoint ptTemp,ptTempInt;
	CCl_Ele * pTail,* pHead,* pCopy,* pAdd,* pNewBridge;
	CCl_Ele * pOrgTail[NO_CUT_GRID],* pOrgHead[NO_CUT_GRID];
	int org_cnt = pGroup->GetCondition()->GetCutNoGrid(); //->GetCutSizeReal();
	
	for(int i =0; i < org_cnt; i++)
	{
		pOrgHead[i] = pGroup->GetAtIndi(i,0);
		pOrgTail[i] = pGroup->GetAtIndi(i,-1);
	}

	CGlobalSet_Draw creele;
	pGroup->SetSelected(false);
	CPtrArray ArrIndiEle;
	double lng;
	pNewBridge = MakeNewBridge(pGroup,m_pt1,m_pt2,m_pEleSel[0],m_pArr2nd[0],m_dOfflng,m_dJoinLng);

	if(pNewBridge == NULL)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_NOT_TOOL);
		return;
	}
	int size,cnt;
	CCl_Ele * p1st,* p2nd,* pDel,* pApp;
	cnt = 0;
	int nFindEle[1024];
	memset(nFindEle,-1,sizeof(nFindEle));
	for(int i =m_n1st_1; i < m_n1st_2; i++)
		nFindEle[i] = pGroup->FindElement(m_pEleSel[i]);
	for(int i =m_n1st_1; i < m_n1st_2; i++)
	{
		if(m_pEleSel[i] == m_pArr2nd[i])
		{
			p1st = m_pEleSel[i];
			m_pEleSel[i]->GetData()->GetPerpendicular(m_pt1,ptInt,lng);
			m_pArr2nd[i]->GetData()->GetPerpendicular(m_pt2,ptInt2,lng);
			if(m_pEleSel[i]->GetData()->GetLength(TRUE,ptInt2) < m_pEleSel[i]->GetData()->GetLength(TRUE,ptInt))
			{
				pt1 = m_pt2;
				pt2 = m_pt1;
				ptTempInt = ptInt;
				ptInt = ptInt2;
				ptInt2 = ptTempInt;
			}
			else
			{
				pt1 = m_pt1;
				pt2 = m_pt2;
			}
			pTail = creele.CreateCl_Ele(ptInt,pt1);
			pTail->SetProperty(m_pEleSel[i]);
			pTail->SetApproachType(TYPE_RETRACT);
			pTail->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);

			pCopy = creele.CreateCl_Ele(m_pEleSel[i]);
			pCopy->m_pNext = m_pEleSel[i]->m_pNext;
			m_pEleSel[i]->m_pNext = NULL;
			m_pEleSel[i]->Insert(pTail);
			pHead = creele.CreateCl_Ele(pt2);
			pAdd = creele.CreateCl_Ele(pt2,ptInt2);
			pAdd->SetProperty(pCopy);
			pAdd->SetApproachType(TYPE_APPROACH);
			pCopy->SetXYPoint(ptInt2,FALSE);
			pHead->Add(pAdd);
			pAdd->Add(pCopy);
		}
		else
		{
			int no1st,no2nd;
			no1st = pGroup->NoFindEle(m_pEleSel[i]);
			no2nd = pGroup->NoFindEle(m_pArr2nd[i]);
			if(no1st < no2nd)
			{
				p1st = m_pEleSel[i];
				p2nd = m_pArr2nd[i];
				pt1 = m_pt1;
				pt2 = m_pt2;
			}
			else
			{
				p1st = m_pArr2nd[i];
				p2nd = m_pEleSel[i];
				pt1 = m_pt2;
				pt2 = m_pt1;
			}
			p1st->GetData()->GetPerpendicular(pt1,ptInt,lng);
			p2nd->GetData()->GetPerpendicular(pt2,ptInt2,lng);
			p1st->SetXYPoint(ptInt);
			pTail = creele.CreateCl_Ele(ptInt,pt1);
			pTail->SetProperty(p1st);
			pTail->SetApproachType(TYPE_RETRACT);
			pTail->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);

			pDel = p1st->m_pNext;
			p1st->m_pNext = NULL;
			p1st->Insert(pTail);

			p2nd->m_pReverse = NULL;
			pHead = creele.CreateCl_Ele(pt2);
			pAdd = creele.CreateCl_Ele(pt2,ptInt2);
			pAdd->SetApproachType(TYPE_APPROACH);
			pAdd->SetProperty(p2nd);
			p2nd->SetXYPoint(ptInt2,FALSE);
			pHead->Add(pAdd);
			pHead->Add(p2nd);
//			delete pDel;
		}

		pTail->SetProperty(pOrgTail[i],MODE_PROPERTY_ONLY);
		pTail->SetApproachType(TYPE_RETRACT);
		pHead->SetProperty(pOrgHead[i],MODE_PROPERTY_ONLY);
		pHead->m_pNext->SetProperty(pOrgHead[i],MODE_PROPERTY_ONLY);
		pHead->m_pNext->SetProperty(pHead->m_pNext->m_pNext,MODE_PROPERTY_NONE);
		pHead->m_pNext->SetMoveType(MOVE_LINE,TRUE);
		pHead->m_pNext->SetOffClearance(OFFSET_ZERO);
		pHead->m_pNext->SetApproachType(TYPE_APPROACH);
//////////////////////
		if((m_bSameApp == TRUE) && (m_bApply == FALSE))
		{
			int dir = pTail->m_pReverse->GetDiaCompensation() - CODE_DIR_COM_CANCEL;
			if(dir == OFFSET_ON)
			{
				dir	= pGroup->GetCondition()->GetTurnType();
				dir++;
			}
			pGroup->MakeRetractBridgeType(i,dir,pTail->m_pReverse,pTail);
		}
//////////////////////
		size = ArrIndiEle.GetSize();
		if(cnt&1)
		{
			ArrIndiEle.Add(pGroup->GetAtIndi(nFindEle[i],0));
			ArrIndiEle.InsertAt(cnt++,pHead);
			size = ArrIndiEle.GetSize();
		}
		else
		{
			ArrIndiEle.InsertAt(cnt,pGroup->GetAtIndi(nFindEle[i],0));
			ArrIndiEle.Add(pHead);
			size = ArrIndiEle.GetSize();
			cnt++;
		}
		if(m_bApply)
		{  //접근 옵셋
			CDPoint pts,pte;
			pHead->m_pNext->m_pNext->Put(m_dJoinLng,TRUE,TRUE,pGroup->GetAxis());
			pHead->m_pNext->m_pNext->Offset(m_dOfflng,pts,pte);
			pHead->m_pNext->m_pNext->Repleace(pts,TRUE);
			CCl_Ele * pTemp;
			pTemp = p1st->Put(m_dJoinLng,FALSE,TRUE,pGroup->GetAxis());
			pTemp->Offset(m_dOfflng,pts,pte);
			pTemp->Repleace(pte,FALSE);
		}
		if((m_bSameApp == TRUE) && (m_bApply == FALSE))
		{
			int dir = pHead->m_pNext->GetDiaCompensation() - CODE_DIR_COM_CANCEL;
			if(dir == OFFSET_ON)
			{
				dir	= pGroup->GetCondition()->GetTurnType();
				dir++;
			}
			pGroup->MakeAppBridgeType(i,dir,pHead->m_pNext,pHead->m_pNext->m_pNext);
		}
// 접근 조건을 복사한다
		pHead->m_pNext->SetShareData(i,POS_APP_INI_CODE,pGroup->GetCondition());
		if(i == m_n1st_1)
			pApp = pHead;
	}  // for

	if(m_radHole > 0)
	{
		CCl_Ele * pTemp,* pAir;
		pTemp = pGroup->GetAtIndi(nFindEle[0],0)->GetTail();
		pAir = pTemp->AddCircle(m_radHole,-1,false);
//		pTemp->SetPause(0);
//		pAir->SetPause(STR_WIRE_BREAK);
	}

	size = pGroup->m_pArrIndiEle->GetSize();
	for(int k =m_n1st_1; k < m_n1st_2; k++)
	{
		pGroup->m_pArrIndiEle->RemoveAt(nFindEle[0]);
	}
	int noIns,noAdd;
	size = ArrIndiEle.GetSize();
	for(int i =0; i < size; i++)
	{
		pAdd = (CCl_Ele*)ArrIndiEle.GetAt(i);
		noAdd = i+nFindEle[0];
		pGroup->m_pArrIndiEle->InsertAt(noAdd,pAdd);
//		pGroup->CreateLeadAppFillet(noAdd);
//		pGroup->CreateLeadRctFillet(noAdd);
	}
/*
	if(m_dAppHole != 0)
		pNewBridge->AddCircle(fabs(m_dAppHole));
	if(m_dRecHole != 0)
		pNewBridge->AddCircle(fabs(m_dRecHole));
*/
	noIns = (noAdd + 1) - (size / 2);
	size = pGroup->m_pArrIndiEle->GetSize();
	pGroup->RemovePauseElement(size-1);
	pGroup->m_pArrIndiEle->Add(pNewBridge);
	size = pGroup->m_pArrIndiEle->GetSize();
	size--;
//	pGroup->m_pArrIndiEle->InsertAt(nobrg,pNewBridge);

	if(m_b2ndCnd == TRUE)
	{ // 2,3차 진입 조건을 추가한다
		 if(pGroup->GetCondition()->GetAppendCondition() == NO_APP_1ST)
				pGroup->CreateNextCondition(noIns); 
		 else if(pGroup->GetCondition()->GetAppendCondition() == NO_APP_2ND)
				pGroup->CreateNextCondition(noIns+1); 
		 if(pGroup->GetCondition()->GetAppendCondition() == NO_APP_CUTOFF)
				pGroup->CreateNextCondition(pGroup->m_pArrIndiEle->GetSize()-1); 
	}

//	pTemp->SetPause(STR_WIRE_BREAK);
	pGroup->SetBridgeNumberIncrease(m_bStartPoint);
// 접근 조건을 복사한다
	SetCutSequence(pGroup);
	ZeroMemory(m_pEleSel,sizeof(m_pEleSel));
	ZeroMemory(m_pArr2nd,sizeof(m_pArr2nd));
	m_noSelGrp = 0;

#ifdef _DEBUG
//			pGroup->PrintMessageIndiData(g_hwndCommand,WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
}

void CClInsertPunchLead::Done_4Axis(CCl_Group * pGroup)
{
	CDPoint ptInt,ptInt2,pt1,pt2;
	CDPoint ptTemp,ptTempInt;
	CCl_Ele * pTail,* pHead,* pCopy,* pAdd,* pNewBridge;
	CCl_Ele * pOrgTail[NO_CUT_GRID],* pOrgHead[NO_CUT_GRID];
	int org_cnt = pGroup->GetCondition()->GetCutNoGrid(); //->GetCutSizeReal();
	
	for(int i =0; i < org_cnt; i++)
	{
		pOrgHead[i] = pGroup->GetAtIndi(i,0);
		pOrgTail[i] = pGroup->GetAtIndi(i,-1);
	}

	CGlobalSet_Draw creele;
	pGroup->SetSelected(false);
	CPtrArray ArrIndiEle;
	double lng;
	pNewBridge = MakeNewBridge_4Axis(pGroup,m_pt1,m_pt2,m_pEleSel[0],m_pArr2nd[0],m_dOfflng,m_dJoinLng);

	if(pNewBridge == NULL)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_NOT_TOOL);
		return;
	}
	int size,cnt;
	CCl_Ele * p1st,* p2nd,* pDel,* pApp;
	cnt = 0;
	CDPoint pt4_1,pt4_2;
	int nFindEle[1024];
	memset(nFindEle,-1,sizeof(nFindEle));
	for(int i =m_n1st_1; i < m_n1st_2; i++)
		nFindEle[i] = pGroup->FindElement(m_pEleSel[i]);
	for(int i =m_n1st_1; i < m_n1st_2; i++)
	{
		if(m_pEleSel[i] == m_pArr2nd[i])
		{
			p1st = m_pEleSel[i];
			m_pEleSel[i]->GetData()->GetPerpendicular(m_pt1,ptInt,lng);
			m_pEleSel[i]->GetData4()->GetPerpendicular(m_pt1,pt4_1,lng);
			m_pArr2nd[i]->GetData()->GetPerpendicular(m_pt2,ptInt2,lng);
			m_pArr2nd[i]->GetData4()->GetPerpendicular(m_pt2,pt4_2,lng);
			if(m_pEleSel[i]->GetData()->GetLength(TRUE,ptInt2) < m_pEleSel[i]->GetData()->GetLength(TRUE,ptInt))
			{
				pt1 = m_pt2;
				pt2 = m_pt1;
				ptTempInt = ptInt;
				ptInt = ptInt2;
				ptInt2 = ptTempInt;

				ptTempInt = pt4_1;
				pt4_1 = pt4_2;
				pt4_2 = ptTempInt;
			}
			else
			{
				pt1 = m_pt1;
				pt2 = m_pt2;
			}
			CDPoint ptInt4;
			pTail = creele.CreateCl_Ele(ptInt,pt1);
			pTail->Add4Axis(pt4_1,pt1);
/*	pCopy->SetXYPoint4(ptInt4,FALSE);
	pCopy->SetColor(COLOR_CUTOFF);
	pTail = creele.CreateCl_Ele(ptInt2,pt2);
	pTail->Add4Axis(pt2,ptInt4);
*/
			pTail->SetProperty(m_pEleSel[i]);
			pTail->SetApproachType(TYPE_RETRACT);
			pTail->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);

			pCopy = creele.CreateCl_Ele(m_pEleSel[i]);
			pCopy->SetXYPoint(ptInt2,FALSE);
			pCopy->SetXYPoint4(pt4_2,FALSE);
			pCopy->m_pNext = m_pEleSel[i]->m_pNext;
			m_pEleSel[i]->m_pNext = NULL;
			m_pEleSel[i]->Insert(pTail);

			pHead = creele.CreateCl_Ele(pt2);
			pHead->Add4Axis(pt2);
			pAdd = creele.CreateCl_Ele(pt2,ptInt2);
			pAdd->Add4Axis(pt2,pt4_2);
			pAdd->SetProperty(pCopy);
			pAdd->SetApproachType(TYPE_APPROACH);
			pHead->Add(pAdd);
			pAdd->Add(pCopy);
		}
		else
		{
			int no1st,no2nd;
			no1st = pGroup->NoFindEle(m_pEleSel[i]);
			no2nd = pGroup->NoFindEle(m_pArr2nd[i]);
			if(no1st < no2nd)
			{
				p1st = m_pEleSel[i];
				p2nd = m_pArr2nd[i];
				pt1 = m_pt1;
				pt2 = m_pt2;
			}
			else
			{
				p1st = m_pArr2nd[i];
				p2nd = m_pEleSel[i];
				pt1 = m_pt2;
				pt2 = m_pt1;
			}
			p1st->GetData()->GetPerpendicular(pt1,ptInt,lng);
			p1st->GetData4()->GetPerpendicular(pt1,pt4_1,lng);
			p2nd->GetData()->GetPerpendicular(pt2,ptInt2,lng);
			p2nd->GetData4()->GetPerpendicular(pt2,pt4_2,lng);
			p1st->SetXYPoint(ptInt);
			p1st->SetXYPoint4(pt4_1);
			pTail = creele.CreateCl_Ele(ptInt,pt1);
			pTail->Add4Axis(pt4_1,pt1);
			pTail->SetProperty(p1st);
			pTail->SetApproachType(TYPE_RETRACT);
			pTail->SetDiaCompensation(CODE_DIR_COM_CANCEL,TYPE_RETRACT);

			pDel = p1st->m_pNext;
			p1st->m_pNext = NULL;
			p1st->Insert(pTail);

			p2nd->m_pReverse = NULL;
			pHead = creele.CreateCl_Ele(pt2);
			pHead->Add4Axis(pt2);
			pAdd = creele.CreateCl_Ele(pt2,ptInt2);
			pAdd->Add4Axis(pt2,pt4_2);
			pAdd->SetApproachType(TYPE_APPROACH);
			pAdd->SetProperty(p2nd);
			p2nd->SetXYPoint(ptInt2,FALSE);
			p2nd->SetXYPoint4(pt4_2,FALSE);
			pHead->Add(pAdd);
			pHead->Add(p2nd);
//			delete pDel;
		}

		pTail->SetProperty(pOrgTail[i],MODE_PROPERTY_ONLY);
		pTail->SetApproachType(TYPE_RETRACT);
		pHead->SetProperty(pOrgHead[i],MODE_PROPERTY_ONLY);
		pHead->m_pNext->SetProperty(pOrgHead[i],MODE_PROPERTY_ONLY);
		pHead->m_pNext->SetProperty(pHead->m_pNext->m_pNext,MODE_PROPERTY_NONE);
		pHead->m_pNext->SetMoveType(MOVE_LINE,TRUE);
		pHead->m_pNext->SetOffClearance(OFFSET_ZERO);
		pHead->m_pNext->SetApproachType(TYPE_APPROACH);
//////////////////////
/*		if((m_bSameApp == TRUE) && (m_bApply == FALSE))
		{
			int dir = pTail->m_pReverse->GetDiaCompensation() - CODE_DIR_COM_CANCEL;
			if(dir == OFFSET_ON)
			{
				dir	= pGroup->GetCondition()->GetTurnType();
				dir++;
			}
			pGroup->MakeRetractBridgeType(i,dir,pTail->m_pReverse,pTail);
		}
*/
		//////////////////////
		size = ArrIndiEle.GetSize();
		if(cnt&1)
		{
			ArrIndiEle.Add(pGroup->GetAtIndi(nFindEle[i],0));
			ArrIndiEle.InsertAt(cnt++,pHead);
			size = ArrIndiEle.GetSize();
		}
		else
		{
			ArrIndiEle.InsertAt(cnt,pGroup->GetAtIndi(nFindEle[i],0));
			ArrIndiEle.Add(pHead);
			size = ArrIndiEle.GetSize();
			cnt++;
		}
		if(m_bApply)
		{  //접근 옵셋
			CDPoint pts,pte;
			CCl_Ele * pTemp;
			pHead->m_pNext->m_pNext->Put(m_dJoinLng,TRUE,TRUE,pGroup->GetAxis());
			pHead->m_pNext->m_pNext->Offset(m_dOfflng,pts,pte);
			pHead->m_pNext->m_pNext->Repleace(pts,TRUE);
			pHead->m_pNext->m_pNext->Offset4(m_dOfflng,pts,pte);
			pHead->m_pNext->m_pNext->Repleace(pts,TRUE,AXIS_4);

			pTemp = p1st->Put(m_dJoinLng,FALSE,TRUE,pGroup->GetAxis());
			pTemp->Offset(m_dOfflng,pts,pte);
			pTemp->Repleace(pte,FALSE);
			pTemp->Offset4(m_dOfflng,pts,pte);
			pTemp->Repleace(pte,FALSE,AXIS_4);
		}
/*		if((m_bSameApp == TRUE) && (m_bApply == FALSE))
		{
			int dir = pHead->m_pNext->GetDiaCompensation() - CODE_DIR_COM_CANCEL;
			if(dir == OFFSET_ON)
			{
				dir	= pGroup->GetCondition()->GetTurnType();
				dir++;
			}
			pGroup->MakeAppBridgeType(i,dir,pHead->m_pNext,pHead->m_pNext->m_pNext);
		}
*/
		// 접근 조건을 복사한다
		pHead->m_pNext->SetShareData(i,POS_APP_INI_CODE,pGroup->GetCondition());
		if(i == m_n1st_1)
			pApp = pHead;
	}  // for

	if(m_radHole > 0)
	{
		CCl_Ele * pTemp,* pAir;
		pTemp = pGroup->GetAtIndi(nFindEle[0],0)->GetTail();
		if(pGroup->GetAxis() == AXIS_2)
			pAir = pTemp->AddCircle(m_radHole,-1,false);
		else
			pAir = pTemp->AddCircle4(m_radHole,-1,false);
//		pTemp->SetPause(0);
//		pAir->SetPause(STR_WIRE_BREAK);
	}
	size = pGroup->m_pArrIndiEle->GetSize();
	for(int k =m_n1st_1; k < m_n1st_2; k++)
	{
		pGroup->m_pArrIndiEle->RemoveAt(nFindEle[0]);
	}
	int noIns,noAdd;
	size = ArrIndiEle.GetSize();
	for(int i =0; i < size; i++)
	{
		pAdd = (CCl_Ele*)ArrIndiEle.GetAt(i);
		noAdd = i+nFindEle[0];
		pGroup->m_pArrIndiEle->InsertAt(noAdd,pAdd);
	}

	noIns = (noAdd + 1) - (size / 2);
	size = pGroup->m_pArrIndiEle->GetSize();
	pGroup->RemovePauseElement(size-1);
	pGroup->m_pArrIndiEle->Add(pNewBridge);
	size = pGroup->m_pArrIndiEle->GetSize();
	size--;
//	pGroup->m_pArrIndiEle->InsertAt(nobrg,pNewBridge);

	if(m_b2ndCnd == TRUE)
	{ // 2,3차 진입 조건을 추가한다
		 if(pGroup->GetCondition()->GetAppendCondition() == NO_APP_1ST)
				pGroup->CreateNextCondition(noIns); 
		 else if(pGroup->GetCondition()->GetAppendCondition() == NO_APP_2ND)
				pGroup->CreateNextCondition(noIns+1); 
		 if(pGroup->GetCondition()->GetAppendCondition() == NO_APP_CUTOFF)
				pGroup->CreateNextCondition(pGroup->m_pArrIndiEle->GetSize()-1); 
	}

//	pTemp->SetPause(STR_WIRE_BREAK);
	pGroup->SetBridgeNumberIncrease(m_bStartPoint);
// 접근 조건을 복사한다
	SetCutSequence(pGroup);
	ZeroMemory(m_pEleSel,sizeof(m_pEleSel));
	ZeroMemory(m_pArr2nd,sizeof(m_pArr2nd));
	m_noSelGrp = 0;

#ifdef _DEBUG
//			pGroup->PrintMessageIndiData(g_hwndCommand,WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
}

bool CClInsertPunchLead::Escape(int mode)
{
	bool rt;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		m_bIsRulerFlag = FALSE;
		if(m_iLBtnCount == 0)
		{
			m_pGroup = NULL;
			m_pGroupSel[0]->SetSelected(false);
			m_pGroupSel[0]->ClearAll_EleSel();
			m_pGroupSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			m_pGroupSel[0] = NULL;
		}
	}

	if(m_iLBtnCount >= 0)
	{
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));

		rt = true;
	}
	else
		rt = false;
	return rt;
}

void CClInsertPunchLead::SetCutSequence(CCl_Group * pGroup)
{
	pGroup->SetCutSequence(m_nSqcNo+10,m_sUserSqr,m_bLeave);
	pGroup->SetUVElement();
	pGroup->JoinUVElement();
	pGroup->SetRect();
	DisplayCL_Offset(pGroup);
	RegenSequence(m_nNoLink,pGroup);
}

