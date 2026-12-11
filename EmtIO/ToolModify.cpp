#include "StdAfx.h"

#include "..\mydraw\drawlinkarray.h"
#include "..\mydraw\cllinklist.h"

#include "../mydraw/globalset_draw.h"

#include "Resource.h"
#include "rapiddlg.h"
#include "PropertyRapidDlg.h"


#include "ToolModify.h"

CToolModify::CToolModify(void)
{
	m_pList = NULL;
	m_pGroup = NULL;
	ResetCondition();
}


CToolModify::~CToolModify(void)
{
//	InitEleArr();
	m_pDArray->ClearAllFlag();
	for(int i =0; i < m_noSelGrp; i++)
	{
		if(m_pGroupSel[i])
		{
			m_pGroupSel[i]->SetSelected(false);
			m_pGroupSel[i]->ClearAll_EleSel();
			m_pGroupSel[i]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			m_pGroupSel[i] = NULL;
		}
	}
	m_noSelGrp = 0;
	RemoveAll_Group(&m_ListGroup);
	m_pGroup = NULL;
	InitEleArr();
}

void CToolModify::RemoveAll_Group(CPtrList * pList)
{
	if(pList==NULL)
		pList = &m_Arr;

	CCl_Group * pGroup;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos = pList->GetHeadPosition();
	while(pos != NULL)
	{
		pGroup = (CCl_Group*)pList->GetNext(pos);
		pGroup->ClearSelect();
		pGroup->DefineDisplay();
	}
	pList->RemoveAll();

	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}

void CToolModify::Remove_Group(CPtrList * pSrc,CPtrList * pList)
{
	CCl_Group * pGroup;
	POSITION pos,posdel;
	pos = pSrc->GetHeadPosition();
	int i=0;
	while(pos != NULL)
	{
		posdel = pos;
		pGroup = (CCl_Group*)pSrc->GetNext(pos);
		if(pGroup->GetSelected() == TRUE)
		{
			Remove_List(pList,pGroup);
			i++;
		}
	}
	CString str,str1;
	str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_126);
	str.Format(str1,i,pList->GetSize());
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
}

void CToolModify::Remove_List(CPtrList * pList,CCl_Group * pDel)
{
	CCl_Group * pGroup;
	HDC oldhDC = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(GetViewHDC(), GetViewHGLRC());

	glDrawBuffer(GL_FRONT);
	POSITION pos,posdel;
	pos = pList->GetHeadPosition();
	while(pos != NULL)
	{
		posdel = pos;
		pGroup = (CCl_Group*)pList->GetNext(pos);
		if(pDel == pGroup)
		{
			pList->RemoveAt(posdel);
			pGroup->ClearSelect();
			pGroup->DefineDisplay();
		}
	}
	glFlush();
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldhDC, oldhglRC);
}


CCl_Ele * CToolModify::GetAr_FirstSelect_Ele()
{
	CCl_Ele * pEle;
	pEle = NULL;
	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(m_pEleSel[i])
		{
			pEle = m_pEleSel[i];
			break;
		}
	}
	return pEle;
}

void CToolModify::InitEleArr()
{
	ResetCondition();
}

void CToolModify::ResetCondition()
{
	m_noSelGrp = 0;
	for(int i =0; i < NO_SEL_MAX; i++)
		m_pGroupSel[i] = NULL;
	for(int i =0; i < NO_SEL_MAX; i++)
		m_pEleSel[i] = NULL;
}

bool CToolModify::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
			m_iLBtnCount--;
			m_bIsRulerFlag = FALSE;
		if(m_iLBtnCount >= 0)
		{
			if(m_iLBtnCount >= 0)
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			rt = true;
		}
		else
			rt = false;
	}
	return rt;
}

void CToolModify::OnRButtonDown(UINT nFlags, CPoint point)
{
	 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}

int CToolModify::FindIPunchBirdgeCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	int noSel = 0;
	CDPoint ptTemp;
	iMask |= MY_POINT;
	noSel = m_pDArray->FindPunchBridgeCL(snap,iMask,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	if(noSel == 0)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	return noSel;
}

CClLinkList * CToolModify::FindItemRealCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	CClLinkList * pList;
	CDPoint ptTemp;
	iMask |= MY_POINT;
	pList = m_pDArray->FindItemCL(snap,iMask,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	if(pList)
	{
		if(m_pList)
		{
			if(m_pList != pList)
			{
				ResetCondition();
				noFindEnt = 0;
			}
		}
		else
			m_pList = pList;
	}
	if(pList == NULL)
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	return pList;
}

void CToolModify::DrawSel(CPtrList	* pListGroup)
{
	POSITION pos;
	pos = pListGroup->GetHeadPosition();
	CCl_Group * pDraw;
 	int cnt = 1;
	while (pos != NULL)
	{
		pDraw = (CCl_Group*)pListGroup->GetNext(pos);
		if(pDraw->GetSelected() == FALSE)
		{
			pDraw->SetSelected(true);
			pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		}
	}
}

int CToolModify::FindItemRectCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle,UINT nFlags,CPtrList	* pListGroup)
{
	int cnt;
	cnt = m_pDArray->FindItemRectCL(m_pView,m_pt1st,m_pt2nd,m_itemmask,nFlags,pListGroup);
	CString str,str1;
	str1.LoadString(g_hInstanceEmt,IDS_MESSAGE_121);
	str.Format(str1,cnt,pListGroup->GetSize());
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&str);
	return cnt;
}
CClLinkList * CToolModify::FindItemRealCLRapid(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle)
{
	CClLinkList * pList;
	CDPoint ptTemp;
	pList = m_pDArray->FindItemCLRapid(snap,iMask,m_pView,pt,ptPick,pClGroup,pEle,noFindEnt);
	return pList;
}

///////////////////////////////////////////////////////////////////////////
// CCL_InsertRapidPoint  가공경로에 급속 이송점을 삽입 합니다
//////////////////////////////////////////////////////////////////////////
CCL_InsertRapidPoint::CCL_InsertRapidPoint()
{
	m_mode = 0;
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage(m_mode);
}

CCL_InsertRapidPoint::CCL_InsertRapidPoint(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CCL_InsertRapidPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage(m_mode);
}


CCL_InsertRapidPoint::~CCL_InsertRapidPoint()
{
	m_pGroup = NULL;
	m_pEle = NULL;
	CString str= _T("**CCL_InsertRapidPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCL_InsertRapidPoint::InitSetCreateMessage(int mode)
{
	m_bFind  = true;
	m_nCurSel = 0;
	m_pGroup = NULL;
	m_pEle = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_75);
	SetCreateMessage(1,IDS_MESSAGE_74);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCL_InsertRapidPoint::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_pList = FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(m_pList)
			{
				m_pGroup = m_pGroupSel[0];
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			int snap;
			if((nFlags & MK_CONTROL) > 0)
				snap = 0;
			else
				snap = m_pView->snap;

			CDraw * pDraw;
			int cnt;
			pDraw =	FindItem(snap,point,ptPick,cnt,g_GetDrawItemMask(),NULL);
			if(cnt < 0)
				PostFind(cnt,pDraw);
			else
			{
				Add(ptPick.x,ptPick.y);
			}

		}break;

	}
}

void CCL_InsertRapidPoint::Add(double x,double y)
{
	CCl_Ele * pEle = NULL;
	CDPoint ptStart;
	CPtrArray * pArr;
	if(m_pGroup)
		pArr = m_pGroup->m_pArrRapidPoint;
	else
		pArr = m_pList->m_pArrRapidPoint;

	int size	=	pArr->GetSize();
	if(m_noSelGrp == 0)
	{
		int noCut;
		if(m_pGroup)
		{
			noCut = m_pGroup->GetCondition()->GetCutNoGrid();
			ptStart = m_pGroup->GetAtIndi(noCut-1,-1)->GetXYPoint();
		}
		else
		{
			ptStart = m_pList->GetLinkHomeStartPoint();
		}

		pEle = new CCl_Ele(ptStart,CDPoint(x,y));
		if(size == 0)
		{
			pEle->SetMoveCode(MOVE_LINE_RAPID);
			pEle->SetPause(STR_WIRE_BREAK);
			pEle->SetPauseFront(true);
		}
		else
		{
			CCl_Ele * pRpd;
			pRpd = (CCl_Ele*)pArr->GetAt(0);
			pEle->SetProperty(pRpd,MODE_PROPERTY_BOTH);
			pEle->GetElement()->SetLineType(pRpd->GetElement()->GetLineType());
		}
	}
	else
	{
		CCl_Ele * pRpd;
		if(size == m_noSelGrp)
		{
			pRpd = (CCl_Ele*)pArr->GetAt(m_noSelGrp-1);
			ptStart = pRpd->GetXYPoint();
			pEle = new CCl_Ele(ptStart,CDPoint(x,y));
			pEle->GetElement()->SetLineType(LINETYPE_HIDDEN);
			pEle->SetMoveCode(MOVE_LINE_RAPID);
		}
		else
		{
			pRpd = (CCl_Ele*)pArr->GetAt(m_noSelGrp);
			ptStart = pRpd->GetXYPoint(FALSE);
			pEle = new CCl_Ele(ptStart,CDPoint(x,y));
			pEle->SetProperty(pRpd,MODE_PROPERTY_BOTH);
			pEle->SetMoveCode(MOVE_LINE_RAPID);
			pEle->GetElement()->SetLineType(pRpd->GetElement()->GetLineType());
		}
	}

	if(m_pGroup)
		m_pGroup->AddRapid(m_noSelGrp,pEle);
	else
		m_pList->AddRapid(m_noSelGrp,pEle);
	m_pList->SetRect();
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	m_pMainWnd->RedrawWindow(NULL, NULL,RDW_INVALIDATE );
}

BOOL CCL_InsertRapidPoint::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = TRUE;
	double x,y;
	if(IsNumeric_XY(str,x,y))
	{
		Add(x,y);
	}
	return rt;
}

///////////////////////////////////////////////////////////////////////////
// CClModifyProperty  가공경로를 가공 순서및 이송 방법을 바꾼다
//////////////////////////////////////////////////////////////////////////
CClModifyProperty::CClModifyProperty()
{
	m_mode = 0;
	m_pDArray->ClearAllFlag();
	InitSetCreateMessage(m_mode);
}

CClModifyProperty::CClModifyProperty(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	//LogWrite(_T("CCreateWireClose"),_T("Start"));
	CString str= _T("**CClModifyProperty-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_mode = mode;
	InitSetCreateMessage(m_mode);
	m_pGroup = NULL;
}

CClModifyProperty::~CClModifyProperty()
{
	if(m_pGroup)
	{
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**CClModifyProperty-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CClModifyProperty::InitSetCreateMessage(int mode)
{
	m_mode = mode;
	m_iLBtnCount = 0;
	CString str;
	switch(m_mode)
	{
		case WM_MODI_SQC:
			str= _T("**SQc");
			SetCreateMessage(0,IDS_MESSAGE_66);
			SetCreateMessage(1,IDS_MESSAGE_65);break;
		case WM_MODI_CHG:
			str= _T("**Chg");
			SetCreateMessage(0,IDS_MESSAGE_66);
			SetCreateMessage(1,IDS_MESSAGE_65);break;
		case WM_MODI_INS:
			str= _T("**Ins");
			SetCreateMessage(0,IDS_MESSAGE_66);
			SetCreateMessage(1,IDS_MESSAGE_65);break;
		case WM_MODI_COPY:
			str= _T("**Copy");
			SetCreateMessage(0,IDS_MESSAGE_78);
			SetCreateMessage(1,IDS_MESSAGE_79);break;
		case WM_MODI_LINE2RAPID:
			str= _T("**Line2Rapid");
			SetCreateMessage(0,IDS_MESSAGE_66);
			break;
	}
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


void CClModifyProperty::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CClLinkList * pLink;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_pLink=FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				m_pGroup = m_pGroupSel[0];
				m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			if(pLink=FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
			{
				switch(m_mode)
				{
					case WM_MODI_CHG:
					{
						if((m_pLink == pLink) && (m_pGroup != m_pGroupSel[0]))
						{
							UINT no1st,no2nd;
							CCl_Group * p1st,*p2nd;
							p1st = m_pGroup->m_pReverse;
							p2nd = m_pGroupSel[0]->m_pReverse;
							no1st = m_pLink->GetAtNo(m_pGroupSel[0]);
							no2nd = m_pLink->GetAtNo(m_pGroup);
							if(m_pLink->ExtractAt(m_pGroup) == FALSE) return;
							if(m_pLink->ExtractAt(m_pGroupSel[0]) == FALSE) return;
							if(p1st)
							{
								if(p1st == m_pGroupSel[0])
								{
									if(p2nd)
									{
										p2nd->Insert(m_pGroup);
										p2nd = m_pGroup;
									}
									else
										m_pLink->AddHead(m_pGroupSel[0]);
								}else
								
									p1st->Insert(m_pGroupSel[0]);
							}
							else
							{
								m_pLink->AddHead(m_pGroupSel[0]);
							}

							if(p2nd)
							{
								if(p2nd == m_pGroup)
								{
									if(m_pGroup->m_pReverse == NULL)
										m_pGroupSel[0]->Insert(m_pGroup);
									else
										m_pGroup->Insert(m_pGroupSel[0]);
								}
								else
									p2nd->Insert(m_pGroup);
							}
							else
							{
								m_pLink->AddHead(m_pGroup);
							}
							m_iLBtnCount = 0;
							m_pGroup->SetSelected(false);
							RegenSequence(no1st,m_pGroup,true);
							RegenSequence(no2nd,m_pGroupSel[0],true);
							m_pGroupSel[0]->glBlinking(GetViewHDC(),GetViewHGLRC());
							g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
							SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						}
						else
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_NOT_SAME);
						m_pLink->SetCheckTail();
					}break;
					case WM_MODI_INS:
					case WM_MODI_SQC:
					{
						if(m_pLink == pLink)
						{
							if(m_pGroup != m_pGroupSel[0])
							{
								pLink->ExtractAt(m_pGroupSel[0]);
								m_pGroup->Insert(m_pGroupSel[0]);
								RemoveSequence(m_pGroup,false);
								m_pGroup = m_pGroupSel[0];
//								m_pGroup->SetSelected(true);
								m_pGroup->glBlinking(GetViewHDC(),GetViewHGLRC());
			//					ResetCondition();
								g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
								SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
								pLink->SetCheckTail();
							}
							else
								SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
						}
						else
							SendMessageCommand(MSG_ERROR,IDS_MESSAGE_NOT_SAME);
					}break;
					case WM_MODI_COPY:
					{
						m_pGroupSel[0]->glBlinking(GetViewHDC(),GetViewHGLRC());
						m_pGroupSel[0]->SetCondition(m_pGroup->GetCondition());
						m_pGroupSel[0]->CreateAll_Condition();
						Sleep(50);
						m_pGroupSel[0]->Remove_CallList();
						m_pGroupSel[0]->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroupSel[0]->GetColorRGB());
						ResetCondition();
					}break;
				}
			}
			else if(m_mode == WM_MODI_COPY)
			{
				FindItemRectCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel,nFlags,&m_ListGroup);
			}

		}break;
	}
}

///////////////////////////////////////////////////////////////////////////
// CClLine2Rapid  가공경로를 가공 순서및 이송 방법을 바꾼다
//////////////////////////////////////////////////////////////////////////
CClLine2Rapid::CClLine2Rapid()
{
	InitSetCreateMessage();
}

CClLine2Rapid::CClLine2Rapid(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**ClLine2Rapid-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	InitSetCreateMessage();
}

CClLine2Rapid::~CClLine2Rapid()
{
	if(m_pGroup)
	{
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**ClLine2Rapid-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CClLine2Rapid::InitSetCreateMessage()
{
	m_pGroup = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_66);
	SetCreateMessage(1,IDS_MESSAGE_149);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CClLine2Rapid::CheckArr(CCl_Ele ** pArr)
{
	for(int i =0; i < NO_SEL_MAX; i++)
	{
		if(pArr[i])
		{
			pArr[i]->SetSelect(!pArr[i]->IsSelected());
//			Arr[i]->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			pArr[i] = NULL;
		}
	}
}

void CClLine2Rapid::Done(CCl_Group * pGroup,int sqc)
{
	pGroup->ChangeMoveProperty(sqc);
	pGroup->Remove_CallList();
	pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pGroup->GetColorRGB());
#ifdef _DEBUG
			pGroup->PrintMessageIndiData(GetCommandWnd(),WM_USER_MESSAGE_INFO,MSG_INFO);
#endif
}

void CClLine2Rapid::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_pGroup)
	{
		CRapidDlg dlg(m_pGroup->GetCutSize());
//		CPropertyRapidDlg dlg(NULL);
		if(dlg.DoModal() == IDOK)
		{
//			Done(m_pGroup,dlg.m_nCheck);
			m_pGroup = NULL;
		}
	}
}

BOOL CClLine2Rapid::SetInput(UINT nChar,LPCTSTR str)
{
	OnRButtonDown(0,CPoint(0,0));
	return TRUE;
}

void CClLine2Rapid::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	double tol;
	if(m_pGroup)
	{
		m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,m_pEleSel);
		CheckArr(m_pEleSel);
	}
	else if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		m_pGroup = m_pGroupSel[0];
		m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,m_pEleSel);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		CheckArr(m_pEleSel);
	}
}

///////////////////////////////////////////////////////////////////////////
// PropertyRapid  급속이송 정보를 바꾼다
//////////////////////////////////////////////////////////////////////////
PropertyRapid::PropertyRapid()
{
	InitSetCreateMessage();
}

PropertyRapid::PropertyRapid(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**PropertyRapid-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	InitSetCreateMessage();
}

PropertyRapid::~PropertyRapid()
{
	if(m_pGroup)
	{
		m_pGroup->SetSelected(false);
		m_pGroup->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	}
	CString str= _T("**PropertyRapid-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void PropertyRapid::InitSetCreateMessage()
{
	m_pGroup = NULL;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_66);
	SetCreateMessage(1,IDS_MESSAGE_149);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

/*
void PropertyRapid::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_pGroup)
	{
		CPropertyRapidDlg dlg(NULL);
		if(dlg.DoModal() == IDOK)
		{
//			Done(m_pGroup,dlg.m_nCheck);
			m_pGroup = NULL;
		}
	}
}
*/

BOOL PropertyRapid::SetInput(UINT nChar,LPCTSTR str)
{
	OnRButtonDown(0,CPoint(0,0));
	return TRUE;
}

void PropertyRapid::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
	double tol;
	if(m_pGroup)
	{
		m_pGroup->FindItem(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,tol,m_pEleSel);
	}
	else if(FindItemRealCLRapid(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		int cnt;
		m_pGroup = m_pGroupSel[0];
		cnt = m_pGroup->FindRapidPoint(FIND_NEAR,SEL_ENT_CL_OPEN,m_pView,ptReal,ptPick,m_pEleSel);
		if((cnt >= 0) && (m_pEleSel[0] != NULL))
		{
			CPropertyRapidDlg dlg(0,m_pEleSel);
			if(dlg.DoModal() == IDOK)
			{
/*				if(dlg.m_nBreak == 1)
				{
					int size = m_pGroup->m_pArrRapidPoint->GetSize();
					if(size > (cnt+1))
					{
						CCl_Ele * pEle;
						for(int i = (cnt+1); i < size; i++)
						{
							pEle = (CCl_Ele*)m_pGroup->m_pArrRapidPoint->GetAt(i);
							pEle->SetMoveCode(MOVE_LINE_RAPID);
						}
					}
				}
*/
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
				m_pGroup = NULL;
			}
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}
		else
		{
			m_pGroup = NULL;
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}
	}
	else if(FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel))
	{
		m_pGroup = m_pGroupSel[0];
		if(m_pEleSel[0] != NULL)
		{
			CPropertyRapidDlg dlg(1,m_pEleSel);
			if(dlg.DoModal() == IDOK)
			{
/*				if(dlg.m_nBreak == 1)
				{
					int size = m_pGroup->m_pArrRapidPoint->GetSize();
					if(size > (cnt+1))
					{
						CCl_Ele * pEle;
						for(int i = (cnt+1); i < size; i++)
						{
							pEle = (CCl_Ele*)m_pGroup->m_pArrRapidPoint->GetAt(i);
							pEle->SetMoveCode(MOVE_LINE_RAPID);
						}
					}
				}
*/
				m_pGroup->Remove_CallList();
				m_pGroup->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pGroup->GetColorRGB());
				m_pGroup = NULL;
			}
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}
		else
		{
			m_pGroup = NULL;
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}
	}
}

