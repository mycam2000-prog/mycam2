// CutPropertyChange.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CutPropertyChange.h"
#include "Resource.h"

#include "../mydraw/Global_Draw.h"
#include "../mydraw/Globalset_Draw.h"
#include "../mydraw/LWPolyLine.h"

#include "PunchInsDlg.h"
#include "wiresetdlg.h"
#include "global_wire.h"

#include "cornerinsertdlg.h"
#include "4axisdlg.h"
#include "ConditionDlg.h"
#include "EjectPindlg.h"
// CCutPropertyChange

CCutPropertyChange::CCutPropertyChange()
{
//	m_pDArray->ClearAllFlag();
	m_pInforOrg = NULL;
	CString str = _T("**CutPropertyChange-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_nCurSel = 0;
}

CCutPropertyChange::~CCutPropertyChange()
{
/*	if(m_pGroupSel[m_nCurSel])
	{
		m_pGroupSel[m_nCurSel]->SetSelected(false);
		m_pGroupSel[m_nCurSel]->PlotEntity(m_pView,GetViewHDC(),COLOR_NORMAL);
	}
*/
	if(m_pInforOrg)
		delete m_pInforOrg;

	CString str = _T("**CutPropertyChange-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCutPropertyChange::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_106);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
//	CString str = _T("**CutPropertyChange-InitSetCreateMessage()");
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

/*
void CCutPropertyChange::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_pGroupSel[m_nCurSel])
	{
		m_pGroupSel[m_nCurSel]->SetSelected(false);
		m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
		m_nCurSel++;
		if(m_nCurSel >= m_noSelGrp)
			m_nCurSel = 0;
		m_pGroupSel[m_nCurSel]->SetSelected(true);
		m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
	}
}
*/

void CCutPropertyChange::AdjustBridge(int no)
{
		CCl_Ele * pTail;
		CDPoint ptEnd,ptLast,ptMove;
		pTail = m_pGroup->GetAtIndi(no,-1);
		pTail = pTail->GetPre();
		ptLast = pTail->GetXYPoint();
		ptEnd = pTail->GetPointLength(-m_lng,FALSE);
		ptMove = ptEnd - ptLast;
		pTail->SetXYPoint(ptEnd);

		pTail = pTail->GetNext();
		if((fabs(m_lngNor) > ZERO) || (no == m_lngMain))
			pTail->Move(ptMove.x,ptMove.y,0);
		else
		{
			pTail->GetElement()->SetPoint(ptEnd);
			pTail->GetElementXY()->SetPoint(ptEnd);
			pTail->GetElementUV()->SetPoint(ptEnd);
		}
		m_pGroup->Remove_CallList(FALSE);
		InitEleArr();
		m_noSelGrp = 0;
		g_SendMessage_VIEW(EMT_REDRAW,NULL);
//		g_SendMessage_VIEW(EMT_REDRAW,NULL);
}

BOOL CCutPropertyChange::LoadDlgBridge(int no)
{
	BOOL rt = FALSE;
	CPunchInsDlg dlg(m_pGroup->GetCondition());
	if(dlg.DoModal() == IDOK)
	{
		rt = TRUE;
		m_lngdlg = m_pGroup->GetCondition()->GetLengthBridge();
		m_lngNor = dlg.m_dlng_remainNor;
		m_lng = dlg.m_dlng_remain;
		if(fabs(m_lng) > ZERO)
			AdjustBridge(no);
	}
	return rt;
}

void CCutPropertyChange::ChangeProperty(CClLinkList * pList)
{
//				m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
	m_pGroupSel[0]->GetCondition()->RemoveWire_Condition();
	m_pGroupSel[0]->GetCondition()->SetData(m_pInforOrg);
	m_pGroupSel[0]->GetCondition()->SetAppCode_to_MainCnd(g_IsFirstCnd_Approach());

	BOOL rt = TRUE;
	if(m_pGroupSel[m_nCurSel]->Is4AxisCut() == TRUE)
		rt = m_pGroupSel[m_nCurSel]->ChangeCondition();
	else
		rt = m_pGroupSel[m_nCurSel]->CreateAll_Condition();
	if(rt == FALSE)
	{
		CDPoint pt;
		pt = m_pGroupSel[0]->GetLastErrorPoint();
		MessageBeep((WORD)-1);
		g_SendMessage_VIEW(EMT_ZOOM_WINDOW_CEN,&pt);
	}
	m_pGroupSel[0]->SetDisplayDirty();
	m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColorRGB());
	DisplayCL_Offset(m_pGroupSel[0]);
	if(m_pGroupSel[0]->GetCondition()->GetPathType() == PATH_PUNCH)
	{
		int cnt = pList->GetAtNo(m_pGroupSel[0]);
		RegenSequence(cnt,m_pGroupSel[0]);
	}
#ifdef _DEBUG
//			int zz = m_pGroupSel[0]->GetCondition()->GetEjectCut_Mode(0);
	m_pGroupSel[0]->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
	m_pGroupSel[0]->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
		m_pGroupSel[0]->SetSelected(false);
}
BOOL CCutPropertyChange::LoadDlgMain(CClLinkList * pList)
{
	BOOL rt = TRUE;
	CString str = m_pGroupSel[0]->GetConditionName();
	if(m_pInforOrg == NULL)
	{
		m_pInforOrg = new CWireSetInfor();
	}
	CWireSetDlg dlg(m_pInforOrg,m_pGroupSel[0]->GetCondition(),str,0,CLOSE_CUT);
	if(dlg.DoModal() == IDOK)
	{
		if(m_pGroupSel[0]->GetCondition()->GetEjectMode() == NO_EJECT_NO)
		{
			ChangeProperty(pList);
		}
		else
			rt = FALSE;
	}
	return rt;
}

void CCutPropertyChange::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pList = NULL;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_noSelGrp == 0)
			{
				pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
		#ifdef _DEBUG
				int cnt;
				cnt = m_pDArray->GetAtNoCL(pList);
				TRACE("CCutPropertyChange::OnLButtonDown No = %d\n",cnt);
		#endif
			}
			else if(m_noSelGrp > 1)
			{
				CString str = m_pGroupSel[m_nCurSel]->GetConditionName();
				if(m_pInforOrg == NULL)
				{
					m_pInforOrg = new CWireSetInfor();
				}
				CWireSetDlg dlg(m_pInforOrg,m_pGroupSel[m_nCurSel]->GetCondition(),str,0,CLOSE_CUT);
				if(dlg.DoModal() == IDOK)
				{
					if(m_pGroupSel[m_nCurSel]->GetCondition()->GetEjectMode() == NO_EJECT_NO)
					{
						m_pGroupSel[m_nCurSel]->GetCondition()->SetAppCode_to_MainCnd(g_IsFirstCnd_Approach());
						m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
						if(m_pGroupSel[m_nCurSel]->Is4AxisCut() == TRUE)
							m_pGroupSel[m_nCurSel]->ChangeCondition();
						else
							m_pGroupSel[m_nCurSel]->CreateAll_Condition();
						m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColor());
					}
					else
					{
						m_iLBtnCount++;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}

		#ifdef _DEBUG
					m_pGroupSel[m_nCurSel]->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
					m_pGroupSel[m_nCurSel]->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
		#endif
				}
		//		m_pGroupSel[m_nCurSel]->PlotEntity(m_pView,GetViewHDC(),COLOR_NORMAL);
				m_noSelGrp = 0;
				m_nCurSel = 0;
				for(int i =0; i < NO_SEL_MAX; i++)
				{
					m_pGroupSel[i] = NULL;
				}
				return;
			}

			if(m_noSelGrp == 0)
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
			else if(m_noSelGrp == 1)
			{
				if(m_pGroupSel[0]->GetPathType() == PATH_PUNCH)
				{
					int noBrg = m_pGroupSel[0]->GetCondition()->GetPunchBridgeNo();
					int noGrid = m_pGroupSel[0]->GetCondition()->GetCutNoGrid() - 1;
					m_lngMain = (noBrg * noGrid);
					int noCl = m_pGroupSel[0]->Cl2CutNo(m_pEleSel);
					if(noCl >= m_lngMain)
					{
						if(m_pGroup == NULL)
						{
							m_pGroup = m_pGroupSel[0];
							if(LoadDlgBridge(noCl) == FALSE)
							{
								ResetCondition();
								m_pGroup = NULL;
							}
						}
						else if(m_pGroup == m_pGroupSel[0])
						{
							AdjustBridge(noCl);
						}
						else
						{
							m_pGroup = m_pGroupSel[0];
							if(LoadDlgBridge(noCl) == FALSE)
							{
								ResetCondition();
								m_pGroup = NULL;
							}
						}
					}
					else
					{
						LoadDlgMain(pList);
						m_pGroupSel[0]->SetSelected(false);
						m_noSelGrp = 0;
						m_nCurSel = 0;
						m_pGroupSel[m_noSelGrp] = NULL;
					}
				}
		/*		else if(m_pGroup->GetCondition()->GetEjectMode() != NO_EJECT_NO)
				{
					CEjectPinDlg dlg(m_pGroup->GetCondition());
					if(dlg.DoModal() == IDOK)
					{
						m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
						m_pGroup->CreateAll_Condition();
						m_pGroup->Remove_CallList(FALSE);
						m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColor());
						g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
					}
				}
		*/
				else
				{
						if(LoadDlgMain(pList) == FALSE)
						{
							m_iLBtnCount++;
				//			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
							g_Double2Str(3,m_pGroupSel[0]->GetCondition()->GetEjectLength_Land(),&m_stDefault);
							SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
						}
						else
						{
							if(((m_pGroupSel[0]->GetCutType() == OPEN_CUT) 
								|| (m_pGroupSel[0]->GetCutType() == OPEN_CUT_NONE_START)) 
								&& ((m_pGroupSel[0]->GetCondition()->GetPathType() == PATH_ONE_WAY) 
								|| (m_pGroupSel[0]->GetCondition()->GetPathType() == PATH_AUTO_ONE)))
								SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_OPEN_ONEWAY);
						}
						m_pGroupSel[0]->SetSelected(false);
						m_noSelGrp = 0;
						m_nCurSel = 0;
						m_pGroupSel[m_noSelGrp] = NULL;
				}
			}
			else
			{
				m_pGroupSel[0]->SetSelected(true);
				m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
			}
		}break;
		case 1:
		{
			int cnt;
			double lng;
			CDraw * pDraw,* pBase;
			pDraw =	FindItem(FIND_NEAR,point,ptPick,cnt,MY_LINE);
			if(pDraw)
			{
				pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				pBase = m_pGroupSel[0]->GetAt(2)->GetElement();
				pDraw->Intersect(pBase,pBase->GetPoint(),cnt,lng);
				if(cnt == 0)
				{
					pDraw->GetPerpendicular(pBase->GetPoint(),ptPick,lng);
					m_pInforOrg->SetEjectLength_Land(lng);
					m_pGroupSel[0]->GetCondition()->SetEjectLength_Land(lng);
					ChangeProperty(pList);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
		}break;
	}
	g_SendMessage_VIEW(RULER_ON,NULL);
}

BOOL CCutPropertyChange::SetInput(UINT nChar,LPCTSTR str)
{
	if(m_iLBtnCount == 1)
	{
		double lng;
		if(str == NULL)
			str = m_stDefault;
		if(IsNumeric(str,lng,true))
		{
			m_pInforOrg->SetEjectLength_Land(lng);
			ChangeProperty(NULL);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
		::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
	}
	else
		::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////
// CCreate4Axis  4축 가공경로를 생성 합니다
/////////////////////////////////////////////////////////////////////////

CCreate4Axis::CCreate4Axis()
{
	CString str = _T("**CCreate4Axis-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage();
	m_nCurSel = 0;
	m_tol = GetTolerance4Axis();
	C4axisDlg dlg(0,0,0,m_tol);
	if(dlg.DoModal())
	{
		InitSetCreateMessage();
		m_dAbove = dlg.m_dAbove ;
		m_dBelow = dlg.m_dBelow ;
		m_dThick = dlg.m_dThick ;
		m_tol = dlg.m_dTol;
		m_bSamePt = dlg.m_bSamePt;
		if(m_dThick <= 0)
			m_dThick = 50;
	}
}

CCreate4Axis::~CCreate4Axis()
{
	if(m_pGrp1st)
	{
		m_pGrp1st->SetSelected(false);
		m_pGrp1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	if(m_pGrp2nd)
	{
		m_pGrp2nd->SetSelected(false);
		m_pGrp2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str = _T("**CCreate4Axis-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

bool CCreate4Axis::Escape(int mode)
{
	bool rt=false;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		m_bIsRulerFlag = FALSE;
		switch(m_iLBtnCount)
		{
			case 0:
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pGrp1st->SetSelected(false);
				m_pGrp1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				rt = true;
			}break;
			case 1:
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pGrp2nd->SetSelected(false);
				m_pGrp2nd->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				rt = true;
			}break;
		}
	}
	return rt;
}

void CCreate4Axis::InitSetCreateMessage()
{
	m_pGrp1st = m_pGrp2nd = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_196);
	SetCreateMessage(1,IDS_MESSAGE_CL_197);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

/*
void CCreate4Axis::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_pGroupSel[m_nCurSel])
	{
		m_pGroupSel[m_nCurSel]->SetSelected(false);
		m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
		m_nCurSel++;
		if(m_nCurSel >= m_noSelGrp)
			m_nCurSel = 0;
		m_pGroupSel[m_nCurSel]->SetSelected(true);
		m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
	}
}
*/
void CCreate4Axis::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	g_SendMessage_VIEW(RULER_OFF,NULL);
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_CL_ELE,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
	if(pList == NULL)
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
#ifdef _DEBUG
		int cnt;
		cnt = m_pDArray->GetAtNoCL(pList);
		TRACE("CCutPropertyChange::OnLButtonDown No = %d\n",cnt);
#endif
		switch(m_iLBtnCount)
		{
			case 0:
				if(pList)
				{
					m_pGrp1st = m_pGroupSel[0];
					m_pGrp1st->SetSelected(true);
					m_pGrp1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_noSelGrp = 0;
					m_nCurSel = 0;
					m_pGroupSel[0] = NULL;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				}
			break;
			case 1:
				if(pList)
				{
					m_pGrp2nd = m_pGroupSel[0];
					if(m_pGrp1st != m_pGrp2nd)
					{
						m_noSelGrp = 0;
						m_nCurSel = 0;
						m_pGroupSel[0] = NULL;
						if(m_pGrp1st->Make4Axis(m_pGrp2nd,m_tol,m_bSamePt) == true)
						{
							m_pGrp1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
							pList->RemoveAt(m_pGrp2nd);
							m_pGrp1st->SetAxis(AXIS_4);
							m_pGrp1st->SetUVElement_4Axis(0);
							m_pGrp1st->SetSelected(false);
							m_pGrp1st->Remove_CallList();
							m_pGrp1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGrp1st->GetColorRGB());
							m_iLBtnCount = 0;
							RemoveSequence(m_pGrp1st->m_pNext,false);
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
							m_pGrp1st = m_pGrp2nd = NULL;
						}
					}
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SAME_ELE);
				}
			break;
		}
	g_SendMessage_VIEW(RULER_ON,NULL);
}

bool CCreate4Axis::Make4Axis()
{ 
	bool rt = false;
	if(m_pGrp1st->GetCutSize() == m_pGrp2nd->GetCutSize())
	{
		m_pGrp2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
		int cnt;
		cnt = m_pGrp1st->GetCutSize();
		CCl_Ele * pBase,* pAxis;
		for(int i = 0; i < cnt; i++)
		{
			if(m_pGrp1st->GetSizeIndi(i) != m_pGrp2nd->GetSizeIndi(i))
			{
				return false;
			}
		}
		m_pGrp1st->SetAxis(AXIS_4);
		m_pGrp1st->SetTolerance(m_tol);
		double htang,htpdt;
		htang = m_pGrp1st->GetCondition()->GetTaperHt();
		htpdt = m_pGrp1st->GetCondition()->GetTaperEndHt();
		for(int i = 0; i < cnt; i++)
		{
			pBase = m_pGrp1st->GetAtIndi(i,0);
			pAxis = m_pGrp2nd->GetAtIndi(i,0);
			while(pBase)
			{
				pBase->Set_Z_Position(htang);
				pAxis->Set_Z_Position(htpdt);
				pBase->Add4Axis(pAxis,m_tol);
				pBase = pBase->GetNext();
				pAxis = pAxis->GetNext();
			}
		}
		if(m_bSamePt == TRUE)
		{
			CDPoint ptHome,ptMove;
			CCl_Ele * pApp,* pRct,* pHead;
			ptHome = m_pGrp1st->GetHomeStartPoint();
			CDPoint ptx,ptu;
			for(int i = 0; i < cnt; i++)
			{
				pApp = m_pGrp1st->Find_App_Retract_Ele(i,TYPE_APPROACH);
				ASSERT(pApp);
				ptx = pApp->GetXYPoint(FALSE);
				ptu = pApp->GetXYPoint4(FALSE);
				if(ptx.Length(ptu) > ZERO)
				{
					double lx,lu;
					lx = ptx.Length(ptHome);
					lu = ptu.Length(ptHome);
					if(lx < lu)
					{
						ptMove = ptx - ptu;
						ptx.z = ptu.z;
						pApp->RepleaceOne(ptx,TRUE,AXIS_4);
						pHead = m_pGrp1st->GetAtIndi(i,0);
						while(pHead != pApp)
						{
							pHead->MoveUV(ptMove.x,ptMove.y);
							pHead = pHead->GetNext();
						}
					}
					else
					{
						ptMove = ptu - ptx;
						ptu.z = ptx.z;
						pApp->RepleaceOne(ptu,TRUE,AXIS_2);
//						pApp->MoveXY(ptMove.x,ptMove.y);
						pHead = m_pGrp1st->GetAtIndi(i,0);
						while(pHead != pApp)
						{
							pHead->MoveXY(ptMove.x,ptMove.y);

							pHead = pHead->GetNext();
						}
					}
				}
				pRct = m_pGrp1st->Find_App_Retract_Ele(i,TYPE_RETRACT);
				ptx = pRct->GetXYPoint();
				ptu = pRct->GetXYPoint4();
				if(ptx.Length(ptu) > ZERO)
				{
					double lx,lu;
					lx = ptx.Length(ptHome);
					lu = ptu.Length(ptHome);
					if(lx < lu)
					{
						ptMove = ptx - ptu;
						ptx.z = ptu.z;
						pRct->RepleaceOne(ptx,FALSE,AXIS_4);
						pRct = pRct->GetNext();
						while(pRct)
						{
							pRct->MoveUV(ptMove.x,ptMove.y);
							pRct = pRct->GetNext();
						}
					}
					else
					{
						ptMove = ptu - ptx;
						ptu.z = ptx.z;
						pRct->RepleaceOne(ptu,FALSE,AXIS_2);
						pRct = pRct->GetNext();
						while(pRct)
						{
							pRct->MoveXY(ptMove.x,ptMove.y);
							pRct = pRct->GetNext();
						}
					}
				}
			} //for
		} // bsame
	}
	return true;
}


///////////////////////////////////////////////////////////////////////////
// CCutDelete  가공경로를 삭제 합니다
//////////////////////////////////////////////////////////////////////////
CCutDelete::CCutDelete()
{
	m_mode = 0;
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage(m_mode);
	m_ptrArr = new CPtrArray();
}

CCutDelete::CCutDelete(int mode)
{
	CString str= _T("**CL_Delete-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray->ClearAllFlag();
	m_mode = mode;
	InitSetCreateMessage(m_mode);
	m_ptrArr = new CPtrArray();
}

CCutDelete::~CCutDelete()
{
	CCl_Group * pGroup;
	CDPoint pt;
	int n = m_ptrArr->GetSize();
	for(int i = 0; i < n; i++)
	{
		pGroup = (CCl_Group*)m_ptrArr->GetAt(i);
		pGroup->SetSelected(false);
		pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	m_ptrArr->RemoveAll();
	delete m_ptrArr;
	CString str= _T("**CL_Delete-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCutDelete::InitCondition()
{
	CCl_Group * pGp;
	pGp = m_pGpFirst;
	while(pGp && (pGp != m_pGpTail))
	{
		pGp->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		pGp = pGp->m_pNext;
	}
	InitSetCreateMessage(m_mode);
}


void CCutDelete::InitSetCreateMessage(int mode)
{
	m_nCurSel = 0;
	m_pGpFirst =  m_pGpTail = NULL;
	m_iLBtnCount = 0;
	if(mode == WIRE_CLEARALL)
	{
		SetCreateMessage(0,IDS_MESSAGE_CL_67);
		SetCreateMessage(1,IDS_MESSAGE_CL_68);
	}
	else
	{
		SetCreateMessage(0,IDS_MESSAGE_CL_66);
		SetCreateMessage(1,IDS_MESSAGE_CL_117);
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCutDelete::Add(UINT nFlags, CCl_Group * pSel)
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

CCl_Group * CCutDelete::AddArray(short bAdd,CCl_Group * pGp)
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
				if(pSel->IsSelected() == false)
				{
					pSel->SetSelected(true);
					pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_ptrArr->Add(pSel);
				}
				pSel = pSel->m_pNext;
			}
			if(m_pGpTail->IsSelected() == false)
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

void CCutDelete::RemoveAll()
{
	m_pDArray->RemoveAll_CL();
//	g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
//	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
//	g_SendMessageGL_VIEW(RULER_ON,NULL);
}

void CCutDelete::Remove()
{
	CCl_Group * pDel = NULL;
	int size = m_ptrArr->GetSize();
	for(int i = 0 ; i < size; i++)
	{
		pDel = (CCl_Group*)m_ptrArr->GetAt(i);
		pDel->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
		m_pList->RemoveAt(pDel);
	}
	m_ptrArr->RemoveAll();
	if(m_pList)
	{
		pDel = m_pList->GetAt(0);
		if(pDel)
			RemoveSequence(pDel,false);
		m_pList->SetRect();
	}



//	RegenSequence(0,pDel,false);
}

void CCutDelete::OnRButtonDown(UINT nFlags, CPoint point)
{ 
 	int size = m_ptrArr->GetSize();
	if((size == 0) && (m_mode != WIRE_CLEARALL))
 		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
	else
		SetInput(NULL,NULL);
}

void CCutDelete::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_mode == WIRE_CLEARALL)
		return;
	CClLinkList * pList;
 	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
 	if(m_noSelGrp == 0)
	{
		pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET|MY_ELLIPSE|MY_LWPOLYLINE|MY_POLYLINE,
							ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
	}
	else if(m_noSelGrp > 1)
	{
		Add(nFlags,m_pGroupSel[m_nCurSel]);
		ResetCondition();
		return;
	}

	if(m_noSelGrp >= 1)
	{
		m_noSelGrp = 0;
		m_nCurSel = 0;
		Add(nFlags,m_pGroupSel[0]);
		m_pGroupSel[m_noSelGrp] = NULL;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
	}
}


BOOL CCutDelete::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if((str == NULL) || (wcscmp(str,_T("y")) == 0) || (wcscmp(str,_T("Y")) == 0))
	{
		if(m_mode == WIRE_CLEARALL)
				RemoveAll();
		else
			Remove();
		g_SendMessage_VIEW(EMT_REDRAW,NULL);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		if(m_mode == WIRE_CLEARALL)
			g_SendMessage_VIEW(WIRE_DONE_BREAK,NULL);
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
	return TRUE;
}


/////////////////////////////////////////////////////
/////가공 경로의 한 요소의 속성을 수정 한다
///////////////////////////////////////////////////
CCutPropertyChange_Indi::CCutPropertyChange_Indi()
{
	CString str = _T("**CutPropertyChange_Indi-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_nCurSel = 0;
	m_pGroup = NULL;
}

CCutPropertyChange_Indi::~CCutPropertyChange_Indi()
{
//	InitEleArr();
	if(m_pGroup)
		m_pGroup->ClearAll_EleSel_Base();

	m_pGroup = NULL;
	CString str = _T("**CutPropertyChange_Indi-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCutPropertyChange_Indi::InitSetCreateMessage()
{
	m_CurEle = NULL;
	m_bShow = false;
	m_count = 0;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}
/*
void CCutPropertyChange_Indi::ResetCheck()
{
	for(int i=0;i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i])
			m_pEleSel[i]->SetSelect(false);
	}
	if(m_pGroup)
	{
		m_pGroup->ClearAll_EleSel();
		m_pGroup->SetSelected(false);
		m_pGroup->PlotEntity(m_pView,GetViewHDC(),COLOR_NORMAL);
	}
}
*/
BOOL CCutPropertyChange_Indi::SetInput(UINT nChar,LPCTSTR str)
{
	OnRButtonDown(0,CPoint(0,0));
	return TRUE;
}
void CCutPropertyChange_Indi::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_pGroup)
	{
		CConditionDlg dlg(NULL,m_pGroup,m_count);
		if(dlg.DoModal() == IDOK)
		{
			int col = dlg.m_noCol;
			CCl_Ele * pEle,* pTail;
			CString str;
			for(int i = 0; i < m_pGroup->GetCutSize(); i++)
			{
				if((m_pGroup->GetCondition()->IsTaperCut(i) == FALSE) && (dlg.m_nMode == 0))
				{
					m_pGroup->GetCondition()->SetGridTaperAngle(i,0);
					m_pGroup->GetCondition()->SetGridTaperDir(i,RIGHT_TAPER_CONE);
				}
				pEle = m_pGroup->Find_App_Retract_Ele(i,TYPE_APPROACH);
				pTail = m_pGroup->Find_App_Retract_Ele(i,TYPE_RETRACT);
				while(pEle != pTail)
				{
					if(dlg.m_nMode == 0)
						pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);
					if(pEle->IsSelected())
					{
						str = dlg.m_str[i];
						pEle->SetProperty(dlg.m_nMode,str);
						pEle->SetSelect(false);
						pEle->SetColor(col);
					}
					pEle = pEle->m_pNext;
				}
			}
			m_pGroup->SetUVElement(false);
			m_pGroup->JoinUVElement();
#ifdef _DEBUG
			m_pGroup->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
		}
		else
			m_pGroup->ClearAll_EleSel();

		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
		m_pGroup->Remove_CallList();
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
		InitEleArr();
		m_pGroup = NULL;
	}
}


void CCutPropertyChange_Indi::CheckAnglePosition(CCl_Group * pGroup,BOOL bFirst,BOOL bContinu,CCl_Ele ** pArrEle)
{
	CDPoint pt;
	if(bFirst && bContinu)
	{
		CCl_Ele * pEle;

		for(int i = 0; i < pGroup->GetCondition()->GetCuttingNo(); i++)
		{
			if(m_pEleSel[i] != NULL)
			{
				if(pGroup->GetCondition()->GetGridCutModeDir(i) == PATH_MODE_REVERSE)
				{  // 역방향
					pEle = pArrEle[i];
					do
					{
						pEle->SetSelect(true);
						pEle->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
						pEle = pEle->m_pNext;
						if(pEle == NULL)
							pEle = pGroup->GetAtIndi(i,0);
					}
					while(pEle != m_pEleSel[i]);
						pEle->SetSelect(true);
					pEle->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				}
				else
				{  // 순방향
					pEle = m_pEleSel[i];
					do
					{
						pEle->SetSelect(true);
						pEle->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
						pEle = pEle->m_pNext;
						if(pEle == NULL)
							pEle = pGroup->GetAtIndi(i,0);
					}
					while(pEle != pArrEle[i]);
						pEle->SetSelect(true);
					pEle->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				}
			}
		}
	}
	else
	{
		for(int i=0;i < NO_SEL_MAX; i++)
			m_pEleSel[i] = pArrEle[i];
		unsigned int count;
		for(int i = 0; i < pGroup->GetCondition()->GetCuttingNo(); i++)
		{
			if(m_pEleSel[i] != NULL)
			{
				count = 1 << i;
				if((count & m_count) == FALSE)
					m_count += count;
				m_pEleSel[i]->SetSelect(true);
				m_pEleSel[i]->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				if(m_pEleSel[i]->GetCLType() == INSERT_STOP_PAUSE)
				{
					m_pEleSel[i]->m_pNext->SetSelect(true);
					m_pEleSel[i]->m_pNext->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				}
			}
		}
	}
}

void CCutPropertyChange_Indi::DrawElement(float wd,CDraw * pDraw)
{
	CDPoint pt1,pt2;
	glLineWidth(wd);
	switch(pDraw->GetShapeType())
	{
		case ENT_LINE:
		{
			pt1 = pDraw->GetPoint();
			pt2 = pDraw->GetPoint(FALSE);
			glBegin(GL_LINES);
				glVertex3d(pt1.x,pt1.y, pt1.z);
				glVertex3d(pt2.x,pt2.y, pt2.z);
			glEnd();
		}break;
		case ENT_ARC:
		{
			pt1 = ((CArc*)pDraw)->GetCenterPoint();
			int dir = ((CArc*)pDraw)->GetDir();
			double rad = ((CArc*)pDraw)->GetRadius();
			double sa = ((CArc*)pDraw)->GetAngleStart();
			double ea = ((CArc*)pDraw)->GetAngleEnd();
			((CArc*)pDraw)->DisplayArc(NULL,dir,pt1,rad,sa,ea);
		}break;
	}
}

void CCutPropertyChange_Indi::DrawRuler(CCl_Group * pGroup, BOOL reset)
{
	static CCl_Group * lastPivot(pGroup);
	CCl_Ele * pEle;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);
//	glLogicOp(GL_XOR);
	glDisable(GL_LINE_STIPPLE);

	glColor3ub(255, 0, 0);
	int cnt = pGroup->GetCutSizeReal();
	int noAdd = 0;
	for(int i =0; i < cnt; i++)
	{
		pEle = m_pGroup->GetAtIndi(i,0);
		while(pEle)
		{
			if(pEle->IsSelected())
				DrawElement(1.,pEle->GetElement());
			pEle = pEle->GetNext();
		}
	}
	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	glDisable(GL_LINE_STIPPLE);
	wglMakeCurrent(hDC, hglRC);
}
bool CCutPropertyChange_Indi::ReDraw(int mode)
{
	if(m_pGroup)
	{
		DrawRuler(m_pGroup,TRUE);
//		m_CurEle->glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
	}

/*
	CCl_Ele * pEle;
	if(m_pGroup)
	{
		int cnt = m_pGroup->GetCutSizeReal();
		int noAdd = 0;
		for(int i =0; i < cnt; i++)
		{
			pEle = m_pGroup->GetAtIndi(i,0);
			while(pEle)
			{
				if(pEle->IsSelected() == true)
				{
					pEle->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
				}
				pEle = pEle->m_pNext;
			}
		}
	}
*/
	/*
	for(int i=0;i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] != NULL)
			m_pEleSel[i]->glPlotEntity(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
	}
*/
	return false;
}

void CCutPropertyChange_Indi::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	CCl_Ele * pArr[NO_SEL_MAX];
	CCl_Ele * pEle;
	CLine line;
	CArc arc;
	memset(pArr,0,sizeof(pArr));

	if(m_pGroup == NULL)
	{
		if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
		{ 
			m_pGroup = m_pGroupSel[0];
			if(m_bShow)
			{
				if(m_pGroup->GetCondition()->IsEjectPin_CutMode() == 0)
				{
					CDPoint ptOrg = m_pDArray->GetAt(m_pView->layer)->GetOriginPoint();
					m_CurEle = pEle = GetAr_FirstSelect_Ele();
					switch(pEle->GetMoveType())
					{
						case MOVE_LWPLINE:
						{
							double lng;
							int rt;
							rt = ((CLWPolyLine*)pEle->GetElement())->FindElement(ptReal,ptPick,lng,line,arc);
							pEle->GetInforPrintMessage(g_GetWireCommandWnd(),&ptOrg,FALSE);			
							if(rt == 1)
							{
								line.PrintMessage(g_GetWireCommandWnd(),&ptOrg);
//								line.glBlinking(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
							}
							else if(rt == 2)
							{
								arc.glPlotEntity(m_hdcView,m_hglrc,m_pView,RGB(255,0,0));
								arc.PrintMessage(g_GetWireCommandWnd(),&ptOrg);
								Sleep(100);
								arc.glPlotEntity(m_hdcView,m_hglrc,m_pView,pEle->GetColorRGB());
							}
						}break;
						default:
						{
							pEle->glBlinking(m_hdcView,m_hglrc,m_pView,COLOR_SEL_CL_INDI);
							pEle->GetInforPrintMessage(g_GetWireCommandWnd(),&ptOrg);			
						}break;
					}
				}
				else
				{
					CEjectPinDlg dlg(m_pGroup->GetCondition(),NULL);
					if(dlg.DoModal() == IDOK)
					{
						m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
						m_pGroup->CreateAll_Condition();
						m_pGroup->Remove_CallList(FALSE);
						m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColor());
						g_SendMessage_VIEW(EMT_REDRAW,NULL);
					}
				}
				m_pGroup = NULL;
				InitEleArr();
			}
			else
			{
				double tol;
				int noOrg;
				m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
/*				noOrg = m_pGroup->FindItemOrigin(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
				if(m_pGroup->IsCloseFirstElement(noOrg) == true)
				{
				}
*/				CheckAnglePosition(m_pGroup,TRUE,FALSE,pArr);
			}
		}
		else if(pList = FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
		{
			if(m_pGroupSel[0] != NULL)
			{
				m_count = 0;
				CConditionDlg dlg(NULL,m_pGroup,m_count);
				if(dlg.DoModal() == IDOK)
				{
					if(dlg.m_nMode == 4)
					{
						CCl_Ele * pRpd;
						pRpd = (CCl_Ele*)m_pGroupSel[0]->m_pArrRapidPoint->GetAt(m_noSelGrp);
						pRpd->SetPause(STR_WIRE_BREAK);
						if(m_pGroupSel[0]->m_pArrRapidPoint->GetSize() > m_noSelGrp)
						{
							pRpd = (CCl_Ele*)m_pGroupSel[0]->m_pArrRapidPoint->GetAt(m_noSelGrp+1);
							pRpd->SetMoveCode(MOVE_LINE_RAPID);
						}
						g_SendMessage_VIEW(EMT_REDRAW,NULL);
					}
				}
			}
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	}
	else
	{
			double tol;
			if(m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr))
			{
/*				int noOrg;
				noOrg = m_pGroup->FindItemOrigin(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr);
				if(m_pGroup->IsCloseFirstElement(noOrg) == true)
				{
				}
*/
				CheckAnglePosition(m_pGroup,TRUE,(nFlags&MK_SHIFT),pArr);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	}
}


///////////////////////////////////////////////////////////////////////////
// CCreateCornerCtrl  가공경로의 한 코너를 파다
//////////////////////////////////////////////////////////////////////////
CCreateCornerCtrl::CCreateCornerCtrl()
{
	CString str = _T("**CCreateCornerCtrl-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_mode = 0;
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage(m_mode);
}


CCreateCornerCtrl::~CCreateCornerCtrl()
{
	CString str = _T("**CCreateCornerCtrl-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	InitEleArr();
//	m_pGroup = NULL;
//	m_pEle = NULL;
}

void CCreateCornerCtrl::InitSetCreateMessage(int mode)
{
	InitEleArr();
	m_mode = mode;
	m_bFirst = m_bExtent = true;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_74);
	SetCreateMessage(2,IDS_MESSAGE_CL_77);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateCornerCtrl::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	InitSetCreateMessage(0);
}

void CCreateCornerCtrl::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				m_pGroup = m_pGroupSel[0];
				CCornerInsertDlg dlg(m_pGroup->GetCutSize());
				if(dlg.DoModal() == IDOK)
				{
					m_mode = dlg.m_noType;
					m_bSplit = dlg.m_bSplit;
					for(int i=0;i<NO_MAX_ARR;i++)
						m_strArr[i] = dlg.m_strArr[i];

					if(m_mode == DIG_OFFSET)
						SetCreateMessage(1,IDS_MESSAGE_CL_76);
				}
				else
					return;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			if(m_pList = FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				m_pGroup = m_pGroupSel[0];
				if(m_mode != DIG_OFFSET)
				{
					m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
					Do(m_mode,ptPick);
					m_pGroup->Remove_CallList();
					m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
					InitEleArr();
					m_pList->SetRect();
				}
				else
				{
					m_ptPick1st = ptPick;
					ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
		}	break;
		case 2:
		{
			CCl_Ele * pArr[NO_SEL_MAX];
			for(int i=0;i < NO_SEL_MAX; i++)
				pArr[i] = NULL;
			double tol;
			if(m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr))
			{
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
				ptPick.PlotEntity(m_pView,GetViewHDC(),RGB(255,0,0));
				Do(m_mode,ptPick,pArr);
				m_iLBtnCount = 1;
				InitEleArr();
				m_pGroup->Remove_CallList();
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColor());
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				m_pList->SetRect();
			}
			else
			{
			}
		}break;
	}
}

void CCreateCornerCtrl::Do(short int mode,CDPoint ptPick,CCl_Ele ** pArr)
{
	CGlobalSet_Draw clcreate;
	CCl_Ele	*pNew,* pEle;
	int cnt = m_pGroup->m_pArrIndiEle->GetSize();
	double rad,srad;
	int dir;
	for(int i=0;i<cnt; i++)
	{
		BOOL bStart;
		pEle = m_pEleSel[i];
		dir = m_pGroup->GetCondition()->GetOffsetDir(i); // 진행방향'
		if(g_StrSlash2double(m_strArr[i],rad,srad) == FALSE)
		{
			rad = 0.02;srad = 0.;
		}
		if((pEle == NULL) || ((rad == 0) && (mode != DIG_TEXT))) continue;
		if(mode != DIG_OFFSET)
		{
			if(pEle->IsStartPoint(ptPick) == true)
			{
				if(pEle->m_pReverse)
					pEle = pEle->m_pReverse;
				bStart = TRUE;
			}
			else
				bStart = FALSE;
		}

		switch(mode)
		{
			case DIG_STRIP:
			{
				if((pEle->GetMoveType() == MOVE_ARC_CCW) || (pEle->GetMoveType() == MOVE_ARC_CW))
				{
					double dtol,drad,xrad;
					if(m_pGroup->GetCondition()->GetControlCornerRad(&m_strArr[i],dtol,drad,xrad))
					{
						pEle = m_pEleSel[i];
						if((pEle->GetRadius() >= drad) && (pEle->GetRadius() <= xrad))
						{
							double incrad;
							CCl_Ele * pPre,* pNext;
							pPre = pEle->m_pReverse;
							pNext = pEle->m_pNext;
							incrad = m_pGroup->StripRad(pEle,m_pGroup->GetCondition()->GetOffsetDir(i),pEle->GetRadius(),dtol);
							pPre->Fillet_Replace(pNext,pEle,COLOR_STRIP,incrad);
						}
					}
				}
			}break;
			case DIG_ROUND:
			{
				pNew = pEle->EdgeUnderCut_Hole(pEle->m_pNext,COLOR_UNDEL_OMOK,fabs(rad),dir,-150,150,0.3);
				if(pNew)
				{
					pEle->Insert(pNew);
					if(srad > 0)
					{
						CCl_Ele * pElepre, * pEle2nd;
						pElepre = pEle->Fillet(pEle->m_pNext,COLOR_UNDEL_OMOK,srad,dir,-179.,179,FALSE);
						pEle->Insert(pElepre);
						pEle2nd = pNew->Fillet(pNew->m_pNext,COLOR_UNDEL_OMOK,srad,dir,-179.,179,FALSE);
						pNew->Insert(pEle2nd);
						pEle = pEle2nd;
					}
					else
					{
						pEle = pNew;
					}
				}
			}break;
			case DIG_RECT:
			{
				CCl_Ele * pEleBefore;
				pNew = pEle->RectanglePick(pEle->m_pNext,COLOR_UNDEL_OMOK,dir,fabs(rad),srad,-150,150,&pEleBefore,bStart);
				if(pNew)
				{
					pEleBefore->SetPause(0);
					pEle->Insert(pEleBefore);
					pEleBefore->Insert(pNew);
				}
			}break;
			case DIG_RECT45:
			{
				CCl_Ele * pEleBefore[2];
				pNew = pEle->Rectangle45(pEle->m_pNext,COLOR_UNDEL_OMOK,dir,fabs(rad),srad,-150,150,pEleBefore);
				if(pNew)
				{
					pEle->Insert(pEleBefore[0]);
					pEleBefore[0]->Insert(pEleBefore[1]);
					pEleBefore[1]->Insert(pNew);
				}
			}break;
			case DIG_PERPENDI:
			{
				pNew = pEle->CircleQuadrant_3(pEle->m_pNext,COLOR_UNDEL_OMOK,fabs(rad),dir,-150,150,TRUE);
				if(pNew)
				{
					pEle->Insert(pNew);
				}
			}break;
			case DIG_FILLET:
			{
				pNew = pEle->Fillet(pEle->m_pNext,COLOR_UNDEL_OMOK,fabs(rad),dir,-150,150,TRUE);
				if(pNew)
				{
					pEle->Insert(pNew);
				}
			}break;
			case DIG_TRY:
			{
				CCl_Ele * pEleBefore;
				pNew = pEle->Triangle(pEle->m_pNext,COLOR_UNDEL_OMOK,dir,rad,srad,-150,150,&pEleBefore);
				if(pNew)
				{
					pEle->Insert(pEleBefore);
					pEleBefore->Insert(pNew);
				}
			}break;
			case DIG_TEXT:
				pEle->SetMiscString(&m_strArr[i],0);break;
			case DIG_OFFSET:
			{
				if(m_bSplit)
				{
					if(g_StrSlash2double(m_strArr[i],rad,srad) == FALSE)
					{
						rad = 0.3;srad = 0.;
					}
					CCl_Ele * p1st,* p2nd;
					CDPoint pt2;
					// 시작 요소를 두개로 분리 한다
//					p1st = NULL;
//					m_pEleSel[i]->Duplicate(&p1st);
					p1st = new CCl_Ele(m_pEleSel[i]);
					p1st->SetXYPoint(m_ptPick1st,FALSE);
					m_pEleSel[i]->Insert(p1st);
					if(m_pEleSel[i] == pArr[i])
					{
						pArr[i] = p1st;
					}
					// 끝 요소를 두개로 분리 한다
					p2nd = new CCl_Ele(pArr[i]);
					p2nd->SetXYPoint(ptPick,FALSE);
					pArr[i]->Insert(p2nd);

					m_pGroup->Offset_Local_Area(i,p1st,pArr[i],rad,TRUE);
					// 시작점을 srad 만큼 이동 시킨다
					pt2 = p1st->GetPoint(p1st->GetPoint(),srad);
					p1st->SetXYPoint(pt2,FALSE);
					// 두 요소를 연결 시킬 요소를 삽입한다
					p1st = new CCl_Ele(m_ptPick1st,pt2);
					p1st->CopyProperty(m_pEleSel[i]);
					m_pEleSel[i]->Insert(p1st);
					// 끝점을 srad 만큼 이동 시킨다
					pt2 = pArr[i]->GetPoint(pArr[i]->GetPoint(FALSE),srad,FALSE);
					pArr[i]->SetXYPoint(pt2);
					// 두 요소를 연결 시킬 요소를 삽입한다
					p1st = new CCl_Ele(pt2,ptPick);
					p1st->CopyProperty(pArr[i]);
					pArr[i]->Insert(p1st);
				}
				else
				{
					m_pGroup->Offset_Local_Area(i,m_pEleSel[i],pArr[i],rad,TRUE);
					m_pEleSel[i]->m_pReverse->SetXYPoint(m_pEleSel[i]->GetPoint());
					pArr[i]->m_pNext->SetXYPoint(pArr[i]->GetPoint(FALSE),FALSE);
				}
			}break;
		}
	}
	m_pGroup->SetUVElement();
	m_pGroup->JoinUVElement();
#ifdef _DEBUG
	m_pGroup->PrintMessageIndiData(g_hwndCommand,WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
	g_SendMessage_VIEW(EMT_REDRAW,NULL);
	if(m_pGroup)
		m_pGroup->SetRect();
}


///////////////////////////////////////////////////////////////////////////
// CReversePath  가공경로의 방향을 반대로 바꾼다 
//////////////////////////////////////////////////////////////////////////
CReversePath::CReversePath(int mode)
{
	m_mode = mode;
	CString str= _T("**CReversePath-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CReversePath::~CReversePath()
{
	CString str= _T("**CReversePath-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CReversePath::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
	if(pList)
	{
//		m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
//		Sleep(100);
		if(m_pGroupSel[0]->GetCondition()->GetPunchBridgeNo() > 1)
			m_pGroupSel[0]->CreateAll_Condition(1,NULL);
		m_pGroupSel[0]->ReverseClEle();
		m_pGroupSel[0]->GetCondition()->ReverseCondition();
//		m_pGroupSel[0]->ReverseClEleIndiAll();
		m_pGroupSel[0]->CreateAll_Condition(1,NULL);
		m_pGroupSel[0]->SetDisplayDirty();
		m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColorRGB());
		g_SendMessage_VIEW(EMT_REDRAW,NULL);
	}
}





/////////////////////////////////////////////////////
/////가공 경로의 시작점을 변경 합니다
///////////////////////////////////////////////////
CChangeLeadPoint::CChangeLeadPoint()
{
	CString str= _T("**CChangeLeadPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_nCurSel = 0;
	m_pGroup = NULL;
}

CChangeLeadPoint::~CChangeLeadPoint()
{
	if(m_pGroup)
	{
		m_pGroup->ClearAll_EleSel();
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CChangeLeadPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CChangeLeadPoint::InitSetCreateMessage()
{
	m_bShow = false;
	m_count = 0;
	m_iLBtnCount = 0;
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_CL_276);
	SetCreateMessage(1,IDS_MESSAGE_CL_184);
	SetCreateMessage(2,IDS_MESSAGE_CL_84);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CChangeLeadPoint::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	CCl_Ele * pArr[NO_SEL_MAX];
	for(int i=0;i < NO_SEL_MAX; i++)
		pArr[i] = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{//pGroup->Remove_CallList;
			if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				m_pGroup = m_pGroupSel[0];
				if(m_pGroup->GetPathType() == PATH_PUNCH)
				{
						Exec(false,ptPick);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
/*					m_sizeBrg = m_pGroup->GetCondition()->GetPunchBridgeNo();
					if(m_noBridge == 0)
					{
						Exec(false,ptPick);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
					{
						m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
					}
*/
				}
				else
					SendMessageCommand(IDS_MESSAGE_CL_ERR_NOTFOUND,IDS_MESSAGE_CL_NOT_PUNCH);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 1:
		{
			m_noBridge = m_pGroup->FindBridge(m_pView,ptReal);
			if(m_noBridge >= 0)
			{
				m_pBrgChg = m_pGroup->GetAtBridge(m_noBridge);
				m_pGroup->glBlinking_Indi(GetViewHDC(),GetViewHGLRC(),m_pView,0,m_pBrgChg->GetNext());
				int sqc = m_pBrgChg->GetBridgeSequence();
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 2:
		{
			int snap;
			((nFlags & MK_CONTROL) > 0) ? snap = 0 : snap = m_pView->snap;
			int cnt;
			CDPoint ptPick;
			CDraw * pDraw;
			pDraw =	FindItem(snap,point,ptPick,cnt,g_GetDrawItemMask());
			if(cnt > 0)
			{
			}
		}break;
	}
}

void CChangeLeadPoint::Exec(bool bchgNor,CDPoint ptPick)
{
	CString rctlng;
	CDPoint ptInt;
	CCl_Ele  * pEle;
	double tol;
	pEle = m_pGroup->OnLength(ptPick,tol);
	if(pEle)
	{
		if(bchgNor)
		{
			double tolNor;
			CDPoint ptNor;
			if(pEle->IsPtOnLine(ptPick,ptNor,tolNor))
				m_pGroup->GetCondition()->SetRctNorLength(0,tolNor);
		}

		tol = tol - m_pGroup->GetLength();

		m_pGroup->GetCondition()->SetPunchExtLength(m_pGroup->GetCutType(),tol);
		InitEleArr();
		m_pGroup->CreateAll_Condition(TRUE,&ptPick);
		m_pGroup->SetSelected(false);
		m_pGroup->Remove_CallList();
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
		DisplayCL_Offset(m_pGroup);
		m_noSelGrp = 0;
		m_nCurSel = 0;
		m_pGroupSel[m_noSelGrp] = NULL;
		InitSetCreateMessage();
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
}

BOOL CChangeLeadPoint::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 1)
	{
		double x,y;
		if(IsNumeric_XY(str,x,y,TRUE))
		{
			Exec(false,CDPoint(x,y));
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
	return TRUE;
}

/////////////////////////////////////////////////////
/////가공 경로의 시작점을 변경 합니다
///////////////////////////////////////////////////
CChangeStartPoint::CChangeStartPoint()
{
	CString str= _T("**CChangeStartPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	m_nCurSel = 0;
	m_pGroup = NULL;
	FindThreadStart();
	SuspendThread();
}

CChangeStartPoint::~CChangeStartPoint()
{
	if(m_pGroup)
	{
		m_pGroup->ClearAll_EleSel();
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CChangeStartPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CChangeStartPoint::InitSetCreateMessage()
{
	m_bShow = false;
	m_count = 0;
	m_iLBtnCount = 0;
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_70);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CChangeStartPoint::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	CDPoint ptPick,ptReal;
	CCl_Ele * pArr[NO_SEL_MAX];
	for(int i=0;i < NO_SEL_MAX; i++)
		pArr[i] = NULL;

	switch(m_iLBtnCount)
	{
		case 0:
		{
			ptReal = point;
			ptReal = ptReal.Screen2Real(m_pView);
			FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pGroupSel[0])
			{
				m_pGroup = m_pGroupSel[0];
				if(m_pGroup->GetAxis() == AXIS_2)
				{
					m_iLBtnCount++;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					m_pGroup->SetSelected(true);
					m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					ResumeThread();
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ONLY_2AXIS);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 1:
		{
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			SetStartPt(ptPick);
			m_pGroup = NULL;
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));

		}break;
	}
	return;
/*
	{
		if(IsPointSnap() == TRUE)
		{
			ptPick = GetThreadPoint();
			SetPointSnap(FALSE);
			DrawSnapPoint();
		}
		else
		{
			ptPick = point;
			ptPick = ptPick.Screen2Real(m_pView);
		}
		CCl_Ele * pEle,*pNew;
		pEle = m_pGroup->GetAtIndi(0,0);
		CDPoint ptOrigin;
		ptOrigin = pEle->GetXYPoint();
		m_pGroup->SetStartPoint(ptPick);
		m_pGroup->SetSelected(false);

		pNew = new CCl_Ele(ptPick,ptOrigin);
		pNew->SetProperty(pEle,MODE_PROPERTY_ONLY);

		pNew->SetDiaCompensation(CODE_DIR_COM_CANCEL);
		pNew->SetDirTaper(CODE_DIR_TAPER_OFF);
		pNew->SetMoveType(MOVE_LINE);
		pEle->Insert(pNew);

		m_pGroup->SetUVElement();
		m_pGroup->Remove_CallList();
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_pGroup = NULL;
//			m_pMainWnd->RedrawWindow(NULL, NULL,RDW_INVALIDATE );
	}
*/
}

void CChangeStartPoint::SetStartPt(CDPoint pt)
{
	if(m_pGroup)
	{
		m_pGroup->SetStartPoint(pt);
		m_pGroup->SetSelected(false);
		m_pGroup->SetDisplayDirty();
		m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
	}
}

BOOL CChangeStartPoint::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 1)
	{
		double x,y;
		if(IsNumeric_XY(str,x,y,TRUE))
		{
			SetStartPt(CDPoint(x,y));
			m_pGroup = NULL;
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//			m_pMainWnd->RedrawWindow(NULL, NULL,RDW_INVALIDATE );
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
	return TRUE;
}

#if 0


/////////////////////////////////////////////////////
/////가공 경로에 블록을 삽입합니다
///////////////////////////////////////////////////
CInsertBlock::CInsertBlock()
{
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage();
	m_nCurSel = 0;
	m_pGroup = NULL;
}

CInsertBlock::CInsertBlock(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage();
	m_nCurSel = 0;
	m_pGroup = NULL;
}

CInsertBlock::~CInsertBlock()
{
	if(m_pGroup)
	{
		m_pGroup->ClearAll_EleSel();
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
}

void CInsertBlock::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	m_ptPick.SetDrawStyle(POINT_CIRCLE);
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_71);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CInsertBlock::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);

	if(m_pGroup == NULL)
	{
		if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
		{
			m_pGroup = m_pGroupSel[0];
			m_ptPick = m_pEleSel[0]->GetNearPoint(ptPick);
			m_ptPick.PlotEntity(m_pView,GetViewHDC(),RGB(255,0,0));
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pGroup->SetSelected(true);
			m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	}
	else
	{
		double tol;
		CCl_Ele * pArr[NO_SEL_MAX];
		if(m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,pArr))
		{
			CCl_Ele * pIns;
			pIns = new CCl_Ele(pArr[0]);
			pIns->SetXYPoint(ptPick,FALSE);
			pArr[0]->Insert(pIns);
			m_pGroup->SetSelected(false);
			ptPick.SetDrawStyle(POINT_CIRCLE);
			m_pGroup->Remove_CallList();
			m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
			ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pGroup = NULL;
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	}
}

BOOL CInsertBlock::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 1)
	{
		double lng;
		if(IsNumeric(str,lng))
		{
			CCl_Ele * pEle = m_pEleSel[0];
			CCl_Ele * pIns;
			CDPoint pt;
			if(lng > 0)
			{
				if(pEle->IsStartPoint(m_ptPick) == false)
				{
					if(pEle->m_pNext)
						pEle = pEle->m_pNext;
				}
				pIns = new CCl_Ele(pEle);
				pt = pIns->GetPoint(m_ptPick,lng,TRUE);
				pIns->SetXYPoint(pt,FALSE);
				pEle->Insert(pIns);
				pt.SetDrawStyle(POINT_CIRCLE);
				pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			}
			else if( lng < 0)
			{
				if(pEle->IsStartPoint(m_ptPick) == true)
				{
					if(pEle->m_pReverse)
						pEle = pEle->m_pReverse;
				}
				pIns = new CCl_Ele(pEle);
				pt = pIns->GetPoint(m_ptPick,fabs(lng),FALSE);
				pIns->SetXYPoint(pt,FALSE);
				pEle->Insert(pIns);
				pt.SetDrawStyle(POINT_CIRCLE);
				pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);

			m_pGroup->SetSelected(false);
			m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
	return TRUE;
}


/////////////////////////////////////////////////////////////////////////
// CAngle_EjectPin  밀핀 타잎의 각도를 삽입한다
/////////////////////////////////////////////////////////////////////////

CAngle_EjectPin::CAngle_EjectPin()
{
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage();
	m_nCurSel = 0;
}

CAngle_EjectPin::CAngle_EjectPin(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str = _T("**CAngle_EjectPin-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	m_nCurSel = 0;
	CEjectPinDlg dlg(NULL,NULL);
	if(dlg.DoModal())
	{
		InitSetCreateMessage();
		m_dAngle[0] = m_dAngle[4] = dlg.m_dApp;
		m_dAngle[1] = dlg.m_dLeft ;
		m_dAngle[2] = dlg.m_dButtom;
//		m_dAngle[3] = dlg.m_dRight ;
	}
}

CAngle_EjectPin::~CAngle_EjectPin()
{
/*	if(m_pGroupSel[m_nCurSel])
	{
		m_pGroupSel[m_nCurSel]->SetSelected(false);
		m_pGroupSel[m_nCurSel]->PlotEntity(m_pView,GetViewHDC(),COLOR_NORMAL);
	}
*/
	CCl_Group * pGroup;
	int n = m_ptrArr->GetSize();
	for(int i = 0; i < n; i++)
	{
		pGroup = (CCl_Group*)m_ptrArr->GetAt(i);
		pGroup->SetSelected(false);
		pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	m_ptrArr->RemoveAll();
	delete m_ptrArr;
	CString str = _T("**CAngle_EjectPin-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CAngle_EjectPin::InitSetCreateMessage()
{
	m_ptrArr = new CPtrArray();
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_196);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CAngle_EjectPin::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_mode == WIRE_CLEARALL)
		return;
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
 	if(m_noSelGrp == 0)
		pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
	else if(m_noSelGrp > 1)
	{
		Add(nFlags,m_pGroupSel[m_nCurSel]);
		ResetCondition();
		return;
	}

	if(m_noSelGrp == 0)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	else if(m_noSelGrp == 1)
	{
		m_noSelGrp = 0;
		m_nCurSel = 0;
		Add(nFlags,m_pGroupSel[0]);
		m_pGroupSel[m_noSelGrp] = NULL;
	}
	else
	{
		m_pGroupSel[0]->SetSelected(true);
		m_pGroupSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
}

/*void CAngle_EjectPin::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
	if(pList)
	{
#ifdef _DEBUG
		int cnt;
		cnt = m_pDArray->GetAtNoCL(pList);
		TRACE("CCutPropertyChange::OnLButtonDown No = %d\n",cnt);
#endif
//		m_pGroupSel[0]->PlotEntity(m_pView,GetViewHDC(),COLOR_SEL_CL);
		ChangleAngle(m_pGroupSel[0]);
//		m_pGroupSel[0]->PlotEntity(m_pView,GetViewHDC(),COLOR_MYSELF);
		m_noSelGrp = 0;
		m_nCurSel = 0;
		m_pGroupSel[0] = NULL;
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
}
*/
bool CAngle_EjectPin::ChangleAngle(CCl_Group * pCl)
{ 
	bool rt = false;
	int size = pCl->GetSize();
	if((pCl->GetCutType() == CLOSE_CUT) && (size == 5))
	{
		double angtaper;
		int cnt = pCl->m_pArrIndiEle->GetSize();
		CCl_Ele * pEle;
		for(int i=0; i < cnt; i++)
		{
			pCl->GetCondition()->SetGridTaperDir(i,RIGHT_TAPER_CONE);
			int dirmode = pCl->GetCondition()->GetGridCutModeDir(i);
			angtaper = m_dAngle[0];
			if(dirmode != PATH_MODE_FOREWAD)
			{
				if(m_dAngle[0] != 0)
					angtaper = -m_dAngle[0];
			}

			pCl->GetCondition()->SetGridTaperAngle(i,angtaper);
			pEle = pCl->GetAtIndi(i,0);
			while(pEle)
			{
				if(pEle->GetApproachType() > 0)
					break;
				pEle = pEle->m_pNext;
			}

			pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);

			angtaper = m_dAngle[0];
			if(dirmode != PATH_MODE_FOREWAD)
			{
				if(m_dAngle[0] != 0)
					angtaper = -m_dAngle[0];
			}

			pEle->SetTaperAngle(angtaper);
			pEle = pEle->m_pNext;
			int j = 0;
			double angOld = pEle->GetAngle(TRUE);
			double ang;
			while(pEle)
			{
				if(pEle->GetApproachType() > 0)
					break;

				pEle->SetDirTaper(CODE_DIR_TAP_RIGHT);

				ang = pEle->GetAngle(TRUE);
				if(fabs(ang-angOld) > ZERO)
				{
					j++;
					angOld = ang;
				}
				angtaper = m_dAngle[j];
				if(dirmode != PATH_MODE_FOREWAD)
				{
					if(m_dAngle[j] != 0)
						angtaper = -m_dAngle[j];
				}
				pEle->SetTaperAngle(angtaper);
				pEle = pEle->m_pNext;
			}
		}
		rt = true;
#ifdef _DEBUG
	pCl->PrintMessage(GetCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
	pCl->PrintMessageIndiData(GetCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
	}
	return rt;
}

void CAngle_EjectPin::Apply()
{
	CCl_Group * pGroup = NULL;
	int size = m_ptrArr->GetSize();
	for(int i = 0 ; i < size; i++)
	{
		pGroup = (CCl_Group*)m_ptrArr->GetAt(i);
		ChangleAngle(pGroup);
		pGroup->SetSelected(false);
//		m_pList->RemoveAt(pGroup);
	}
	pGroup->SetUVElement(false);
	pGroup->JoinUVElement();
	pGroup->Remove_CallList();
	pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGroup->GetColorRGB());
	m_ptrArr->RemoveAll();
}

BOOL CAngle_EjectPin::SetInput(UINT nChar,LPCTSTR str)
{
	Apply();
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(1));
	return TRUE;
}

void CAngle_EjectPin::Add(UINT nFlags, CCl_Group * pSel)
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

CCl_Group * CAngle_EjectPin::AddArray(short bAdd,CCl_Group * pGp)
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

///////////////////////////////////////////////////////////////////////////
// CCutDelete  가공경로 길이 계산
//////////////////////////////////////////////////////////////////////////
CCutLength::CCutLength()
{
	m_mode = 0;
	m_pDArray->ClearAllFlag();
	m_ptrArr = new CPtrArray();
}

CCutLength::CCutLength(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	CString str= _T("**CCutLength-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	m_mode = mode;
	m_ptrArr = new CPtrArray();
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}

CCutLength::~CCutLength()
{
	CCl_Group * pGroup;
	CDPoint pt;
	int n = m_ptrArr->GetSize();
	for(int i = 0; i < n; i++)
	{
		pGroup = (CCl_Group*)m_ptrArr->GetAt(i);
		pGroup->SetSelected(false);
		pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	m_ptrArr->RemoveAll();
	delete m_ptrArr;
	CString str= _T("**CCutLength-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCutLength::InitCondition()
{
	CCl_Group * pGp;
	pGp = m_pGpFirst;
	while(pGp && (pGp != m_pGpTail))
	{
		pGp->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		pGp = pGp->m_pNext;
	}
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCutLength::ResetCondition()
{
	m_noSelGrp = 0;
	for(int i =0; i < NO_SEL_MAX; i++)
	{
		m_pGroupSel[i] = NULL;
		m_pEleSel[i] = NULL;
	}
}


void CCutLength::Add(UINT nFlags, CCl_Group * pSel)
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

CCl_Group * CCutLength::AddArray(short bAdd,CCl_Group * pGp)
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


void CCutLength::Print()
{
	double lngall_cl,lngall_draw,id_cl,id_draw;
	lngall_cl = m_pDArray->GetLengthCL(LNG_CL);
	lngall_draw = m_pDArray->GetLengthCL(LNG_DRAW);
	CCl_Group * pSel = NULL;
	id_cl = id_draw = 0;

	id_cl += m_pGroupSel[0]->GetLengthIndi(1,0);
	id_draw += m_pGroupSel[0]->GetLength();

	int no = m_pDArray->GetAtNoCL(m_pList);
	CString str,szmsg;
	str.LoadString(g_hInstanceEmt,IDS_MESSAGE_CL_115);
	szmsg.Format(str,no,id_draw,lngall_draw);
	::SendMessage(GetCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)szmsg.GetBuffer());
	str.LoadString(g_hInstanceEmt,IDS_MESSAGE_CL_116);
	szmsg.Format(str,id_cl,lngall_cl);
	::SendMessage(GetCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO,(LPARAM)szmsg.GetBuffer());

	m_pGroupSel[0]->SetSelected(false);
	m_pGroupSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
}

/*
void CCutDelete::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_mode == WIRE_CLEARALL)
		return;
	if(m_noSelGrp > 0)
	{
		m_pGroupSel[m_nCurSel]->SetSelected(false);
		m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
		m_nCurSel++;
		if(m_nCurSel >= m_noSelGrp)
			m_nCurSel = 0;
		m_pGroupSel[m_nCurSel]->SetSelected(true);
		m_pGroupSel[m_nCurSel]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_NORMAL);
	}
}
*/ 
void CCutLength::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_mode == WIRE_CLEARALL)
		return;
	 m_pList = NULL;
 	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	m_pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
	if(m_pGroupSel[0])
	{
		m_pGroupSel[0]->SetSelected(true);
		m_pGroupSel[0]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		Sleep(100);
		Print();
	}
}


BOOL CCutLength::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	return TRUE;
}

#endif