#include "StdAfx.h"
#include "../mydraw/mymtext.h"
#include "../mydraw/spline_nurbs.h"
#include "../mydraw/drawpattern.h"

#include "ElementInfo.h"
#include "resource.h"
#include "LangApply.h"

CElementInfo::CElementInfo(void)
{
}

CElementInfo::CElementInfo(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("ElementInfo");
	SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	g_SetSnapMode(FALSE);
	FindThreadStart();

	m_pDArray->ClearAllFlag();
	m_pFind1st = NULL;
	SetCreateMessage(0,IDS_MESSAGE_7);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}


CElementInfo::~CElementInfo(void)
{
	//LogWrite(_T("CElementInfo"),_T("End"));
}

void CElementInfo::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
			g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
	}
}
bool CElementInfo::ReDraw(int mode)
{ //m_pSel
	if(m_pSel)
		m_pSel->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	return true;
}

void CElementInfo::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

void CElementInfo::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw;
	CDPoint ptPick;
	int noFind;
//	pDraw = FindItem(FIND_NEAR,point,ptPick,noFind,g_GetDrawItemMask(),NULL);
	pDraw = GetThreadEle();
	if(pDraw)
	{
		CString str;
		CDPoint ptOrg = m_pDArray->GetAt(m_pView->layer)->GetOriginPoint();
		str = pDraw->GetMessageInfo(ptOrg,0);
		::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)str.GetBuffer());
#ifdef _DEBUG
		str.Format(_T("Block size lb(%0.3f,%0.3f),rt(%0.3f,**%d** Visible = %d Select = %d)"),pDraw->GetExtrusion()[0],
			pDraw->GetExtrusion()[1],pDraw->GetExtrusion()[2],pDraw->GetRect()->top,pDraw->IsVisible(),pDraw->GetSelected());
		::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)str.GetBuffer());
#endif
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
}

//////////////////////////////////////////////////////
//// 두 점 길이 계산 
///////////////////////////////////////////////////////
CMeasureLength::CMeasureLength(void)
{
}

CMeasureLength::CMeasureLength(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**CMeasureLength-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_pDArray->ClearAllFlag();
	m_pFind1st = NULL;
	InitSet();
	FindThreadStart();
	SetCreateMessage(0,IDS_MESSAGE_108);
	SetCreateMessage(1,IDS_MESSAGE_53);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CMeasureLength::~CMeasureLength(void)
{
	CString str= _T("**CMeasureLength-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	GetThread()->SuspendThread();
//	Sleep(500);
}

void CMeasureLength::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	m_ptLastCursor = point;
}
void CMeasureLength::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	switch(m_iLBtnCount)
	{
		case 0:
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_iLBtnCount++;
			m_pt1st.CopyFrom(ptPick);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		break;
		case 1:
		{
			rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
			if(rt != PICK_OK) break;			// PENDING/MULTI/FAIL -> 상태 유지
			m_pt2nd.CopyFrom(ptPick);
			m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));

			CString str,strinfo;
			str = EmtLoadString(IDS_MESSAGE_270);
			double dx,dy,dz,lng,ang;
			dx = fabs(m_pt1st.x - m_pt2nd.x);
			dy = fabs(m_pt1st.y - m_pt2nd.y);
			dz = fabs(m_pt1st.z - m_pt2nd.z);
			lng = m_pt1st.Length(m_pt2nd);
			ang = m_pt1st.Angle(m_pt2nd) * PI_DEG;
		  double dBB = (ang	- int(ang)) * 60;
			strinfo.Format(str,dx,dy,dz,lng,ang,(int)ang,int(dBB),(dBB-int(dBB)) * 60);
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strinfo.GetBuffer());
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
	return;
}

//////////////////////////////////////////////////////
//// 두 직선 길이 계산 
///////////////////////////////////////////////////////
CMeasureLineLength::CMeasureLineLength(void)
{
}

CMeasureLineLength::CMeasureLineLength(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**CMeasureLineLength-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_pDArray->ClearAllFlag();
	m_pFind1st = NULL;
	InitSet();
	g_SetSnapMode(FALSE);
	FindThreadStart(MY_LINE);

	SetCreateMessage(0,IDS_MESSAGE_80);
	SetCreateMessage(1,IDS_MESSAGE_113);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}


CMeasureLineLength::~CMeasureLineLength(void)
{
	CString str= _T("**CMeasureLineLength-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CMeasureLineLength::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}
void CMeasureLineLength::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDraw * pDraw;
	CDPoint ptPick;
	int cnt;
	double lng;
	pDraw = GetThreadEle();
	if(pDraw == NULL) return;
	ptPick = GetThreadNearPoint();
	switch(m_iLBtnCount)
	{
		case 0:
			m_pFind1st = pDraw;
			m_pt1st = ptPick;
			m_iLBtnCount++;
			if(m_pFind1st->GetShapeType() != ENT_LINE)
			{
				m_pFind1st->SetSelected(0);
				m_pFind1st = ((CPolyLine*)m_pFind1st)->FindElement(ptPick,ptPick,lng);
			}
			m_pFind1st->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		break;
		case 1:
		{
			CString str,strinfo;
			CDPoint ptInt;
			double lng,ang;
			int iNo;
			ELEMENT ele;
			pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
			if(pDraw->GetShapeType() != ENT_LINE)
			{
				pDraw->SetSelected(0);
				pDraw = ((CPolyLine*)pDraw)->FindElement(ptPick,ptPick,lng);
			}
			pDraw->Intersection(m_pFind1st,ptPick,ptInt,ele);
			iNo = ele.no;
			if(iNo == 0)
			{
				str = EmtLoadString(IDS_MESSAGE_260);
				ptInt = ((CLine*)pDraw)->GetNearPoint(m_pt1st);
				lng = m_pt1st.Length(ptInt);
				ang = m_pt1st.Angle(ptInt) * PI_DEG;
			  double dBB = (ang	- int(ang)) * 60;
				strinfo.Format(str,lng,(int)ang,int(dBB),(dBB-int(dBB)) * 60,ang,m_pt1st.x,m_pt1st.y,ptInt.x,ptInt.y);
			}
			else
			{
				str = EmtLoadString(IDS_MESSAGE_261);
				double ang1 = ptInt.Angle(m_pt1st);
				double ang2 = ptInt.Angle(ptPick);
				ang = m_pFind1st->BetweenAng(ang1,ang2);
				if(ang > PI)
					ang = (PI+PI) - ang;
				ang *= PI_DEG;
				double dBB = (ang	- int(ang)) * 60;
				strinfo.Format(str,ang,(int)ang,int(dBB),(dBB-int(dBB)) * 60,ptInt.x,ptInt.y);
			}
			::SendMessage(GetCommandWnd(), WM_USER_MESSAGE_INFO, MSG_INFO,(LPARAM)strinfo.GetBuffer());
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}

//////////////////////////////////////////////////////
//// 원점을 설정 한다
///////////////////////////////////////////////////////

CSetOriginPoint::CSetOriginPoint(void)
{
}

CSetOriginPoint::CSetOriginPoint(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**CSetOriginPoint-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_pDArray->ClearAllFlag();
	m_pFind1st = NULL;
	InitSet();
	SetCreateMessage(0,IDS_MESSAGE_8);
	FindThreadStart();
	m_ptOrg.x = m_pView->Origin_X;
	m_ptOrg.y = m_pView->Origin_Y;
	SendMessageCommand(MSG_COMMAND_DEFAULT_PNT,GetCreateMessage(0),(PVOID)&m_ptOrg);
}


CSetOriginPoint::~CSetOriginPoint(void)
{
	CString str= _T("**CSetOriginPoint-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}
BOOL CSetOriginPoint::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	m_ArrSnap.RemoveAll();
	return TRUE;
}
void CSetOriginPoint::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}
void CSetOriginPoint::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
	if(rt == PICK_OK)			// PENDING/MULTI/FAIL -> 상태 유지
		ProcessInput(ptPick,NULL);
}

BOOL CSetOriginPoint::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	BOOL rt = IsNumeric_XY(str,x,y,FALSE);
	switch(rt)
	{
		case 1:
			ProcessInput(CDPoint(x,y),NULL,TRUE);
			break;
		case 3:
			x += m_pView->Origin_X;
			y += m_pView->Origin_Y;
			ProcessInput(CDPoint(x,y),NULL,TRUE);
		break;
	}
	return TRUE;
}
void CSetOriginPoint::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	if(bKeyIn == TRUE)
	{
		if(m_absInc == INPUT_MODE_INC)
		{
			pt.x += m_ptOrg.x;
			pt.y += m_ptOrg.y;
		}
		else if(m_absInc == INPUT_MODE_ANG)
		{
			pt = m_ptOrg.Rotate(pt.x*PI_RAD,pt.y);
		}
	}
	m_ptOrg.x = m_pView->Origin_X = pt.x;
	m_ptOrg.y = m_pView->Origin_Y = pt.y;
	m_pDArray->GetAt(m_pView->layer)->SetOriginPoint(pt);
	if(g_isMoveUCSOnly() == FALSE)
		m_pDArray->GetAtCL(m_pView->layer)->MoveLinkHomeStartPoint(pt);
	SendMessageCommand(MSG_COMMAND_DEFAULT_PNT,GetCreateMessage(0),(PVOID)&m_ptOrg);
	DrawSnapPoint_Thread(m_hdcView, m_hglrcThread,CDPoint(0,0,0),false);
	DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
}
