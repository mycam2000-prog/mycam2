#include "StdAfx.h"
#include "global_wire.h"
#include "ClInsert_Delete.h"
#include "Insertcommand.h"
#include "WireChangeBreak.h"
#include "Resource.h"

#include "../mydraw/global_draw.h"

CClInsert::CClInsert(int mode)
{
	CString str= _T("**CClInsert-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage(mode);
}

CClInsert::~CClInsert(void)
{
	InitEleArr();
	CString str= _T("**CClInsert-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClInsert::InitSetCreateMessage(int mode)
{
	m_bExtent = true;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_str.Empty();
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_259);
	SetCreateMessage(2,IDS_MESSAGE_CL_273);
	m_mode = mode;
	if(m_mode == INS_BLOCK_CMD)
		m_iLBtnCount = 2;
	else
		m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CClInsert::Insert(CDPoint pt)
{
}

BOOL CClInsert::SetInput(UINT nChar,LPCTSTR str)
{ 
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 1)
	{
		double x,y;
		if(m_mode == INS_BLOCK)
		{
			if(IsNumeric(str,x) == TRUE)
			{
				InsertBlock(m_pGroupSel[0],x);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
		}
		else if(m_mode == INS_BLOCK_CMD)
		{
			if(IsNumeric_XY(str,x,y,TRUE))
			{
				Insert(m_pGroupSel[0],CDPoint(x,y));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
		}
	}
	else	if(m_mode == INS_BLOCK_CMD)
	{
		m_str = str;
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
	return TRUE;
}

void CClInsert::InsertBlock(CCl_Group * pGrp,double lng)
{
		CCl_Ele * pAdd,* pNew;
		CDPoint pt;
		for(int i = 0; i < NO_SEL_MAX; i++)
		{
			pAdd = m_pEleSel[i];
			if(pAdd)
			{
				if(lng > 0)
					pt = pAdd->GetPointLength(lng,TRUE);
				else
					pt = pAdd->GetPointLength(fabs(lng),FALSE);
				if(pAdd != NULL)
				{
					pNew = new CCl_Ele(pAdd);
					pNew->SetXYPoint(pt,FALSE);
					int col = pAdd->GetColorNo();
					pNew->SetColor(pGrp->GetColor());
					pAdd->Insert(pNew);
				}
				break;
			}
		}
		pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		pGrp->SetUVElement();
		pGrp->Remove_CallList();
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGrp->GetColor());

		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
#ifdef _DEBUG
		pGrp->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
		pGrp->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
		pGrp = NULL;
}

void CClInsert::Insert(CCl_Group * pGrp,CDPoint pt)
{
	CCl_Ele *pNew;
	BOOL brt = FALSE;
	double edm,feed,add,ang;
	edm = feed = add = ang = 9999.;
	pGrp->GetCondition()->SetStr2Condition(m_str,edm,feed,add,ang);
	for(int i = 0; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] != NULL)
		{
			pNew = new CCl_Ele(m_pEleSel[i]);
			pNew->SetXYPoint(pt,FALSE);
			int col = m_pEleSel[i]->GetColorNo();
			pNew->SetColor(pGrp->GetColor());
			m_pEleSel[i]->Insert(pNew);
			if(m_mode == INS_BLOCK)
				break;
			else if(m_mode == INS_BLOCK_CMD)
			{
				m_pEleSel[i]->SetCommendString(&m_str);
				pNew->SetChangeConditionAfter(9999.,edm,feed,add,ang);
				break;
			}
		}
	}
	pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
	pGrp->SetUVElement();
	pGrp->JoinUVElement();
	pGrp->SetDisplayDirty();
	pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGrp->GetColorRGB());

	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
#ifdef _DEBUG
	pGrp->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
	pGrp->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
}

void CClInsert::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			ResetCondition();
			if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				if(m_pGroupSel[0])
				{
					if(m_pEleSel[0])
					{
						m_pEleSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(128,128,128));
					}
				}
				if(m_mode == INS_ELE)
					m_iLBtnCount++;
				else
				{
					Insert(m_pGroupSel[0],ptPick);
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 1: 
		{
			int snap;
			if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) >= 1))
				snap = FIND_NONE;
			else
				snap = m_pView->snap;
			m_pFind1st =	FindItem(snap,point,m_pt1st,m_cnt,g_GetDrawItemMask());
			if(m_cnt >= 0)
			{
				Insert(m_pGroupSel[0],m_pt1st);
			}
		}break;
		case 2: 
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
		break;
	}
}

void CClInsert::Reset()
{
	if(m_pEle)
	{
		m_pEle->SetSelect(false);
		m_pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
		m_pEle = NULL;
	}
}
///////////////////////////////////////////////////
//  CClInsertCommand
//////////////////////////////////////////////////
CClInsertCommand::CClInsertCommand(void)
{
	CString str= _T("**CClInsertCommand-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage(m_mode);
	for(int i=0;i<MAX_MACHINE_NO;i++)
		for(int j=0;j<NO_SEL_MAX_1;j++)
			m_strArr[i][j].Empty();
}


CClInsertCommand::~CClInsertCommand(void)
{
	InitEleArr();
	CString str= _T("**CClInsertCommand-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClInsertCommand::InitSetCreateMessage(int mode)
{
	m_bExtent = true;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_259);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CClInsertCommand::Insert(CCl_Group * pGrp,CDPoint pt)
{
		CCl_Ele * pNew;
		for(int i = 0; i < NO_SEL_MAX_1; i++)
		{
			if(m_pEleSel[i] != NULL)
			{
				pNew = new CCl_Ele(m_pEleSel[i]);
				pNew->SetXYPoint(pt,FALSE);
				int col = m_pEleSel[i]->GetColorNo();
				pNew->SetColor(pGrp->GetColor());
				m_pEleSel[i]->Insert(pNew);
				if(m_mode == 1)
					break;
			}
		}
		pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		pGrp->SetUVElement();
		pGrp->JoinUVElement();
		pGrp->Remove_CallList();
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGrp->GetColor());

		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
#ifdef _DEBUG
		pGrp->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
		pGrp->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
		pGrp = NULL;
}

void CClInsertCommand::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			ResetCondition();
			if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				if(m_pGroupSel[0])
				{
					for(int j=0;j<NO_SEL_MAX_1;j++)
					{
						if(m_pEleSel[j])
						{
							if(ptPick.Length(m_pEleSel[j]->GetXYPoint(FALSE)) < ptPick.Length(m_pEleSel[j]->GetXYPoint()))
							{
								m_pEleSel[j] = m_pEleSel[j]->m_pReverse;
							}
						}
					}
					CInsertCommand dlg(m_pEleSel);
					if(dlg.DoModal() == IDOK)
					{
						for(int i=0;i<MAX_MACHINE_NO;i++)
							for(int j=0;j<NO_SEL_MAX_1;j++)
								m_strArr[i][j] = dlg.m_szArr[i][j];

						m_pGroupSel[0]->SetDisplayDirty();
						m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColor());
						m_iLBtnCount++;
					}
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 1:
		{
			ResetCondition();
			if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				if(m_pGroupSel[0])
				{
					for(int j=0;j<NO_SEL_MAX_1;j++)
					{
						if(m_pEleSel[j])
						{
							if(ptPick.Length(m_pEleSel[j]->GetXYPoint(FALSE)) < ptPick.Length(m_pEleSel[j]->GetXYPoint()))
							{
								m_pEleSel[j] = m_pEleSel[j]->m_pReverse;
							}
						}
					}
					for(int i=0; i < NO_SEL_MAX_1; i++)
					{
						if(m_pEleSel[i])
						{
							for(int k=0; k < MAX_MACHINE_NO; k++)
							{
								m_pEleSel[i]->SetMiscString(&m_strArr[k][i],k);
							}
						}
					}
					m_pGroupSel[0]->Remove_CallList();
					m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColor());
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
	}
}

void CClInsertCommand::Reset()
{
	if(m_pEle)
	{
		m_pEle->SetSelect(false);
		m_pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
		m_pEle = NULL;
	}
}

///////////////////////////////////////////////////////////////////////////
// CCutDeleteElement  가공경로의 한 요소를 삭제 합니다
//////////////////////////////////////////////////////////////////////////
CCutDeleteElement::CCutDeleteElement()
{
	CString str= _T("**CCutDeleteElement-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_mode = 0;
	InitSetCreateMessage(m_mode);
}

CCutDeleteElement::~CCutDeleteElement()
{
	InitEleArr();
	CString str= _T("**CCutDeleteElement-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCutDeleteElement::Reset()
{
	if(m_pEle)
	{
		m_pEle->SetSelect(false);
		m_pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
		m_pEle = NULL;
	}
}

void CCutDeleteElement::InitSetCreateMessage(int mode)
{
	m_bExtent = true;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_72);
	SetCreateMessage(1,IDS_MESSAGE_CL_73);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCutDeleteElement::Remove()
{
	if(m_bExtent)
	{
		CCl_Ele * pPre, * pNext;
		ELEMENT ele;
		CDPoint ptInt;
		int i=0;
		while(m_pEleSel[i])
		{
			m_pEle = m_pEleSel[i];
			pPre = m_pEle->m_pReverse;
			pNext = m_pEle->m_pNext;
			while(pPre->GetCLType() != 0)
				pPre = pPre->m_pReverse;
			while(pNext->GetCLType() != 0)
				pNext = pNext->m_pNext;

			if(pPre->GetElement()->Intersection(pNext->GetElement(),pPre->GetXYPoint(),ptInt,ele))
				pPre->SetXYPoint(ptInt);
			else
			{
				m_pEle->SetSelect(false);
				m_pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_INT);
				return;
			}

			if(m_pEle->Extract())
			{
				while(m_pEle->m_pReverse)
					m_pEle = m_pEle->m_pReverse;
			}
			delete m_pEle;
			m_pEleSel[i] =	NULL;
			m_pEle = NULL;
			i++;
		}
	}
	else
	{
		m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SELECTED_CL);
		int i=0;
		while(m_pEleSel[i])
		{
			m_pEle = m_pEleSel[i];
			if((m_pEle == NULL) || (m_pEle->m_pNext == NULL))
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
				return;
			}
			else
			{
				CCl_Ele * pNext,* pPre;
				pPre = m_pEle->m_pReverse;
				pNext = m_pEle->m_pNext;
				if(pNext)
				{
					if((pNext->GetMoveType() == MOVE_LINE) ||
						(pNext->GetMoveType() == MOVE_LINE_RAPID))
					{
						pPre->SetXYPoint(m_pEle->GetXYPoint(),TRUE);
						m_pEle->Extract(false);
						delete m_pEle;
						m_pEle = NULL;
					}
					else
					{
						m_pEle->SetSelect(false);
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_INT);
					}
				}
			}
			m_pEleSel[i] = NULL;
			i++;
		}
	}
	m_pGroupSel[0]->SetUVElement();
	m_pGroupSel[0]->JoinUVElement();
	m_pGroupSel[0]->Remove_CallList();
	m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_MYSELF);
#ifdef _DEBUG
//			int zz = m_pGroupSel[0]->GetCondition()->GetEjectCut_Mode(0);
			m_pGroupSel[0]->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
			m_pGroupSel[0]->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
	m_pGroupSel[0] = NULL;
}


BOOL CCutDeleteElement::SetInput(UINT nChar,LPCTSTR str)
{ 
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 1)
	{
		if(m_pEle)
		{
			if((str == NULL) || (wcscmp(str,_T("y")) == 0) || (wcscmp(str,_T("Y")) == 0))
			{
				Remove();
//				Reset();
				InitEleArr();
			}
		}
		else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		m_iLBtnCount=0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	return TRUE;
}

void CCutDeleteElement::OnRButtonDown(UINT nFlags, CPoint point)
{
	SetInput(NULL,NULL);
}
void CCutDeleteElement::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pList;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	if(m_iLBtnCount != 0)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
		return;
	}
	if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,m_pt1st,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		if((nFlags & MK_CONTROL) > 0)
			m_bExtent = false;
		else
			m_bExtent = true;
		m_pEle = m_pEleSel[0];
		if(m_pEle)
		{
			m_pEle->SetSelect(true);
			m_pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SELECTED_CL);
			m_stDefault = _T("Y/n");
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(1),(PVOID)&m_stDefault);
			m_iLBtnCount++;
		}
	}
	else if(pList = FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		if(m_pGroupSel[0] == NULL)
		{
			if(pList->RemoveAtRapid(m_noSelGrp,ptPick))
			{
				pList->SetRect();
				InitEleArr();
				g_SendMessage_VIEW(EMT_REDRAW,NULL);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}
		else
		{
			if(m_pGroupSel[0]->RemoveAtRapid(m_noSelGrp,ptPick))
			{
				pList->SetRect();
				InitEleArr();
				g_SendMessage_VIEW(EMT_REDRAW,NULL);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}
	}
	else
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
	}
}

///////////////////////////////////////////////////////////////////////////////////
//CClChangeBreakType
///////////////////////////////////////////////////////////////////////////////////
CClChangeBreakType::CClChangeBreakType(void)
{
	CString str= _T("**CClChangeBreakType-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	CWireChangeBreak dlg;
	if(dlg.DoModal() == IDOK)
	{
		SetMode(dlg.m_nType,dlg.m_bAll);
	}
	else
		g_SendMessage_VIEW(EMT_DONE_BREAK,NULL);
}

CClChangeBreakType::~CClChangeBreakType(void)
{
	InitEleArr();
	CString str= _T("**CClChangeBreakType-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClChangeBreakType::InitSetCreateMessage()
{
	m_pGroup = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_259);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CClChangeBreakType::SetMode(int mode,BOOL bAll)
{
	m_mode = mode;
	m_bAll = bAll;
}

void CClChangeBreakType::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				if(m_pGroupSel[0])
				{
					if(m_bAll == TRUE)
					{
						for(int i=0; i < MAX_MACHINE_NO; i++)
						{
							m_pGroupSel[0]->GetCondition()->SetThreadType(i,m_mode);
//							zzz = m_pGroupSel[0]->GetCondition()->GetThreadType(i);
//							m_pGroupSel[0]->GetCondition()->SetThreadType(i,17);
//							zzz = m_pGroupSel[0]->GetCondition()->GetThreadType(i);
						}
					}
					else
						m_pGroupSel[0]->GetCondition()->SetThreadType(0,m_mode);

					HDC oldhDC = wglGetCurrentDC();
					HGLRC oldhglRC = wglGetCurrentContext();
					wglMakeCurrent(GetViewHDC(),GetViewHGLRC());

					glPushMatrix();
					glDrawBuffer(GL_FRONT);

					if(m_pGroupSel[0]->m_pNext)
					{  //GetCutSizeReal   GetCutSize
						CDPoint pt1,pt2;
						int size = m_pGroupSel[0]->GetCutSizeReal();
						size = m_pGroupSel[0]->GetAtCut_No(size-1);
						pt1 = m_pGroupSel[0]->GetLastIndi(size)->GetXYPoint();
						size = m_pGroupSel[0]->m_pNext->GetAtCut_No(0);
						pt2 = m_pGroupSel[0]->m_pNext->GetStartPoint_Indi(size);
						m_pGroupSel[0]->PlotRapidLine(m_pView,RGB(128,128,128),m_pGroupSel[0]->m_pArrRapidPoint,pt1,pt2);
					}
					glFlush();

					// restore all the drawing modes
					glPopMatrix();

					wglMakeCurrent(oldhDC, oldhglRC);

				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
	}
}

////////////////////////////////////////////////////////////////////////
//CClInsert_Main
// 가공요소 원본 요소에 삽입한다.
////////////////////////////////////////////////////////////////////////
CClInsert_Main::CClInsert_Main()
{
	CString str= _T("**CClInsert_Main-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_str.Empty();
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_259);
	SetCreateMessage(2,IDS_MESSAGE_CL_273);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CClInsert_Main::~CClInsert_Main(void)
{
	InitEleArr();
	CString str= _T("**CClInsert-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

BOOL CClInsert_Main::SetInput(UINT nChar,LPCTSTR str)
{ 
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 1)
	{
		double x,y;
		if(m_mode == INS_BLOCK)
		{
			if(IsNumeric(str,x) == TRUE)
			{
				InsertBlock(m_pGroupSel[0],x);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
		}
		else if(m_mode == INS_BLOCK_CMD)
		{
			if(IsNumeric_XY(str,x,y,TRUE))
			{
				Insert(m_pGroupSel[0],CDPoint(x,y));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_STX_NO);
		}
	}
	else	if(m_mode == INS_BLOCK_CMD)
	{
		m_str = str;
		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
	return TRUE;
}

void CClInsert_Main::InsertBlock(CCl_Group * pGrp,double lng)
{
		CCl_Ele * pAdd,* pNew;
		CDPoint pt;
		for(int i = 0; i < NO_SEL_MAX; i++)
		{
			pAdd = m_pEleSel[i];
			if(pAdd)
			{
				if(lng > 0)
					pt = pAdd->GetPointLength(lng,TRUE);
				else
					pt = pAdd->GetPointLength(fabs(lng),FALSE);
				if(pAdd != NULL)
				{
					pNew = new CCl_Ele(pAdd);
					pNew->SetXYPoint(pt,FALSE);
					int col = pAdd->GetColorNo();
					pNew->SetColor(pGrp->GetColor());
					pAdd->Insert(pNew);
				}
				break;
			}
		}
		pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		pGrp->SetUVElement();
		pGrp->Remove_CallList();
		pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGrp->GetColor());

		m_iLBtnCount = 0;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
#ifdef _DEBUG
		pGrp->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
		pGrp->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
		pGrp = NULL;
}

void CClInsert_Main::Insert(CCl_Group * pGrp,CDPoint pt)
{
	CCl_Ele *pNew;
	BOOL brt = FALSE;
	double edm,feed,add,ang;
	edm = feed = add = ang = 9999.;
	pGrp->GetCondition()->SetStr2Condition(m_str,edm,feed,add,ang);
	for(int i = 0; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i] != NULL)
		{
			pNew = new CCl_Ele(m_pEleSel[i]);
			pNew->SetXYPoint(pt,FALSE);
			int col = m_pEleSel[i]->GetColorNo();
			pNew->SetColor(pGrp->GetColor());
			m_pEleSel[i]->Insert(pNew);
			m_pGroupSel[0]->CreateAll_Condition();
		}
	}
	pt.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
	pGrp->SetUVElement();
	pGrp->JoinUVElement();
	pGrp->SetDisplayDirty();
	pGrp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGrp->GetColorRGB());

	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
#ifdef _DEBUG
	pGrp->PrintMessage(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
	pGrp->PrintMessageIndiData(g_GetWireCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
}

void CClInsert_Main::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			ResetCondition();
			if(m_pDArray->FindItemCL_Origin(FIND_NEAR,MY_LINE|MY_ARC,m_pView,ptReal,ptPick,m_pGroupSel,m_pEleSel,m_noSelGrp))
			{
				if(m_pGroupSel[0])
				{
					Insert(m_pGroupSel[0],ptPick);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
		}break;
		case 1: 
		{
			int snap;
			if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) >= 1))
				snap = FIND_NONE;
			else
				snap = m_pView->snap;
			m_pFind1st =	FindItem(snap,point,m_pt1st,m_cnt,g_GetDrawItemMask());
			if(m_cnt >= 0)
			{
				Insert(m_pGroupSel[0],m_pt1st);
			}
		}break;
		case 2: 
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_SYNTAX);
		break;
	}
}

void CClInsert_Main::Reset()
{
	if(m_pEle)
	{
		m_pEle->SetSelect(false);
		m_pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
		m_pEle = NULL;
	}
}


////////////////////////////////////////////////////////////////////////
//CClDelete_Main
// 가공요소 원본 요소에 삽입한다.
////////////////////////////////////////////////////////////////////////
CClDelete_Main::CClDelete_Main()
{
	CString str= _T("**CClInsert_Main-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_str.Empty();
	SetCreateMessage(0,IDS_MESSAGE_CL_66);
	SetCreateMessage(1,IDS_MESSAGE_CL_73);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CClDelete_Main::~CClDelete_Main(void)
{
	InitEleArr();
	CString str= _T("**CClInsert-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClDelete_Main::OnRButtonDown(UINT nFlags, CPoint point)
{ 
}

BOOL CClDelete_Main::Verify_JoinCondition(CCl_Ele * pEle)
{
	CCl_Ele * pNext;
	pNext = pEle->GetNext();
	if(pNext == NULL) return FALSE;
	if(pEle->GetMoveType() !=  pNext->GetMoveType()) return FALSE;
	if(pEle->GetElement()->GetShapeType() == ENT_ARC)
	{
		if(fabs(pEle->GetElement()->GetRadius() - pNext->GetElement()->GetRadius())  > ZERO_SAME)
			return FALSE;
		if(pEle->GetElement()->GetCenterPoint().Length(pNext->GetElement()->GetCenterPoint())  > ZERO_SAME)
			return FALSE;
	}
	else if(fabs(pEle->GetAngle() - pNext->GetAngle()) > ZERO_SAME)
		return FALSE;

	return TRUE;
}

void CClDelete_Main::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	ResetCondition();
	if(m_pDArray->FindItemCL_Origin(FIND_NEAR,MY_LINE|MY_ARC,m_pView,ptReal,ptPick,m_pGroupSel,m_pEleSel,m_noSelGrp))
	{
		if(m_pEleSel[0])
		{
			m_pEle = (ptPick.Length(m_pEleSel[0]->GetElement()->GetPoint(FALSE)) < 
				ptPick.Length(m_pEleSel[0]->GetElement()->GetPoint())) ? m_pEleSel[0] : m_pEleSel[0]->GetPre();
			if(m_pEle)
			{
				if(Verify_JoinCondition(m_pEle))
				{
					CCl_Ele * pDel;
					pDel = m_pGroupSel[0]->ExtractAt(m_pEle->GetNext());
					m_pEle->SetXYPoint(pDel->GetXYPoint());
					m_pGroupSel[0]->CreateAll_Condition();
					m_pGroupSel[0]->SetDisplayDirty();
					m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColorRGB());
					g_SendMessage_VIEW(EMT_REDRAW,NULL);
					delete pDel;
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_DIFFERENT);
			}
		}
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_NOTFOUND);
}

void CClDelete_Main::Reset()
{
	if(m_pEle)
	{
		m_pEle->SetSelect(false);
		m_pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_SEL_CL);
		m_pEle = NULL;
	}
}
