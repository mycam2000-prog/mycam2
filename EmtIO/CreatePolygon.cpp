#include "StdAfx.h"
#include "CreatePolygon.h"

#include "..\mydraw\ellipse.h"
#include "..\mydraw\polyline.h"
#include "resource.h"

CCreatePolygon::CCreatePolygon(void)
{
}


CCreatePolygon::~CCreatePolygon(void)
{
	CString str= _T("**CCreatePolygon-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreatePolygon::CCreatePolygon(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreatePolygon"),_T("Start"));
	CString str= _T("**CCreatePolygon-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
}

void CCreatePolygon::Add(CDPoint ptang)
{
	CDraw * pDraw = NULL;
	if((m_pt2nd.x < ZERO) || (m_pt2nd.y < ZERO))
	{
		::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
		return;
	}

	if(m_mode == MY_JANG_TAN)
		pDraw = new CMyJangTan(m_pView,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);
	else if(m_mode == MY_JANG_INT)
		pDraw = new CMyJangInt(m_pView,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);
	else
		pDraw = new CMyJangLift(m_pView,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);

	CLinePoint * pPoint;
	pPoint = new CLinePoint(m_pView,m_pt1st);
	((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
	pPoint->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();
	pGrp->GetHead()->AddUndo(pPoint);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pPoint);

	pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

	pDraw->SetRect();
	::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(0));
	m_pFind1st = NULL;
	m_iLBtnCount = 0;
}

void CCreatePolygon::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	m_ptLastCursor = point;
}

void CCreatePolygon::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int snap;
	if((nFlags & MK_CONTROL) > 0)
		snap = 0;
	else
		snap = m_pView->snap;
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw=NULL;
	pDraw =	FindItem(snap,pt,ptPick,cnt,g_GetDrawItemMask());
	if(cnt < 0)
		PostFind(cnt,pDraw);
	else
		ProcessInput(ptPick,pDraw);
	return;
}

void CCreatePolygon::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(bKeyIn)
				m_snap1st = FIND_NONE;
			else
				m_snap1st = m_pView->snap;
			m_pt1st = pt;
			m_iLBtnCount = 1;
			::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				m_pt2nd = pt;
				m_iLBtnCount++;
				::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				m_pt2nd.x = fabs(m_pt1st.x - pt.x) * 2.;
				m_pt2nd.y = fabs(m_pt1st.y - pt.y) * 2.;
				Add(CDPoint(0,0));
				m_iLBtnCount = 0;
				::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			pt.x = g_d2r(pt.x);
			Add(pt);
			m_bIsRulerFlag = false;
			m_iLBtnCount = 0;
		}break;
	}
}

BOOL CCreatePolygon::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
				else
					::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			if(IsNumeric_XY(str,x,y,FALSE))
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 2:
		{
			if(IsNumeric(str,x))
			{
				ProcessInput(CDPoint(x,x),NULL,TRUE);
			}
			else if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				::SendMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

bool CCreatePolygon::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
		if(m_iLBtnCount >= 0)
			rt = true;
		else
			rt = false;
	}
	return rt;
}
////////////////////////////////////////////////////////////////
//// 원의 내,외접 다각형
////////////////////////////////////////////////////////////////
CCreatePolygonCircle::CCreatePolygonCircle(void)
{
}


CCreatePolygonCircle::~CCreatePolygonCircle(void)
{
	//LogWrite(_T("CCreatePolygon"),_T("End"));
	CString str = _T("**CCreatePolygonCircle-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreatePolygonCircle::CCreatePolygonCircle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	CString str;
	str= _T("**CCreatePolygonCircle-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	SetCreateMessage(0,IDS_MESSAGE_85);
	SetCreateMessage(1,IDS_MESSAGE_86);
	SetCreateMessage(2,IDS_MESSAGE_87);
	SetCreateMessage(3,IDS_MESSAGE_3);
	m_mode = -1;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreatePolygonCircle::Add(CDPoint ptCen,double rad)
{
	CDPoint ptS,ptE;
	CDraw * pDraw,* pLine = NULL;
	pDraw = new CPolyLine();
	double dAngle,dCAng;
 	dAngle = (2*PI) / m_noPoly;
	if(m_mode == 1)
	{
		ptS.x = tan(dAngle/2) * rad + ptCen.x;
		ptS.y = ptCen.y - rad;
		dCAng = ptCen.Angle(ptS);
		rad = ptCen.Length(ptS);
		for(int i =0; i < m_noPoly; i++)
		{
			ptE = ptCen.Rotate(dAngle+dCAng,rad);
			pLine = new CLine(ptS,ptE);
			pLine->SetProperty(m_pView);
			((CPolyLine*)pDraw)->AddVertex(pLine);
			ptS = ptE;
			dCAng = ptCen.Angle(ptE);
		}
	}
	else
	{
		ptS = ptCen.Rotate((dAngle/2)-(PI/2),rad);
		dCAng = ptCen.Angle(ptS);
		for(int i =0; i < m_noPoly; i++)
		{
			ptE = ptCen.Rotate(dAngle+dCAng,rad);
			pLine = new CLine(ptS,ptE);
			pLine->SetProperty(m_pView);
			((CPolyLine*)pDraw)->AddVertex(pLine);
			ptS = ptE;
			dCAng = ptCen.Angle(ptE);
		}
	}
	pDraw->SetRect();
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	CLinePoint * pPoint;
	pPoint = new CLinePoint(m_pView,ptCen);
	((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
	pPoint->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	pGrp->GetHead()->AddUndo(pPoint);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pPoint);

	pDraw->SetProperty(m_pView);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pDraw);
	pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
	pGrp->GetHead()->AddUndo(pDraw);
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

	pDraw->SetRect();
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreatePolygonCircle::OnRButtonDown(UINT nFlags, CPoint pt)
{
	if(m_iLBtnCount == 0)
	{
		m_mode = 1;
		m_iLBtnCount++;
		CString str = _T("Out");
		SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,&str);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else
		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
}

void CCreatePolygonCircle::OnLButtonDown(UINT nFlags, CPoint pt)
{
	if(m_iLBtnCount == 0)
	{
		m_mode = 0;
		m_iLBtnCount++;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else if(m_iLBtnCount == 2)
	{
		CDPoint ptPick;
		CDraw * pDraw=NULL;
		pDraw =	GetThreadEle();
		if(pDraw)
			ProcessInput(ptPick,pDraw);
	}
	return;
}

void CCreatePolygonCircle::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

void CCreatePolygonCircle::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
//	CDC * pDC;
//	pDC = m_pMainWnd->GetDC();
	switch(m_iLBtnCount)
	{
		case 1:
		{
			if(bKeyIn)
			{
				m_noPoly = (int)pt.x;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				FindThreadStart(MY_CIRCLE);
				g_SetSnapMode(FALSE);
			}
		}break;
		case 2:
		{
			if(bKeyIn)
			{
				m_pt2nd = pt;
			}
			else
			{
				Add(pDraw->GetCenterPoint(),pDraw->GetRadius());
				m_bIsRulerFlag = false;
			}
		}break;
	}
//	m_pMainWnd->ReleaseDC(pDC);
}

BOOL CCreatePolygonCircle::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_mode = 1;
			m_iLBtnCount++;
			CString str = _T("Out");
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,&str);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	  case 1:
		{
			if(IsNumeric(str,x,true))
				ProcessInput(CDPoint(x,x),NULL,TRUE);
		}break;
	  case 2:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
				ProcessInput(CDPoint(x,y),NULL,TRUE);
		}break;
	}
	return TRUE;
}

bool CCreatePolygonCircle::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
		if(m_iLBtnCount >= 0)
			rt = true;
		else
			rt = false;
	}
	return rt;
}
////////////////////////////////////////////////////////////////
//// Ellipse
////////////////////////////////////////////////////////////////
CCreateEllipse::CCreateEllipse(void)
{
	InitSet();
	Init();
}

CCreateEllipse::~CCreateEllipse(void)
{
	CString str= _T("**Ellipse-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	if(m_iLBtnCount > 0)
		m_pt1st.PlotEntity(GetViewProperty(),GetViewHDC(),RGB(0,0,0));
}

CCreateEllipse::CCreateEllipse(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateEllipse"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
//	InitSet();
	Init();
	FindThreadStart();
}

void CCreateEllipse::Init()
{
	CString str= _T("**Ellipse-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_2);
	SetCreateMessage(1,IDS_MESSAGE_50);
	SetCreateMessage(2,IDS_MESSAGE_12);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}

void CCreateEllipse::Add(CDPoint ptang)
{
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	CLinePoint * pPoint;
	pPoint = new CLinePoint(m_pView,m_pt1st);
	((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
	pPoint->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	pGrp->GetHead()->AddUndo(pPoint);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pPoint);

	CDraw *ellipe  = NULL;
	ellipe = new CEllipse (m_pView,m_pt1st,m_pt2nd,0,0,0,ptang.x);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(ellipe);
	ellipe->SetRect();
	ellipe->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,ellipe->GetColorRGB());
	pGrp->GetHead()->AddUndo(ellipe);
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	m_pFind1st = NULL;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateEllipse::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	m_ptLastCursor = point;
}

void CCreateEllipse::OnLButtonDown(UINT nFlags, CPoint point)
{
	rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
	if(rtpick != PICK_OK) return;			// PENDING/MULTI/FAIL -> 상태 유지
	ProcessInput(ptPick,NULL);
	return;
}

void CCreateEllipse::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
//	CDC * pDC;
//	pDC = m_pMainWnd->GetDC();
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(bKeyIn)
				m_snap1st = FIND_NONE;
			else
				m_snap1st = m_pView->snap;

			m_pt1st.CopyFrom(pt);
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			ThreadSuspend();
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				m_pt2nd = pt;
				if((m_pt2nd.x < ZERO) || (m_pt2nd.y < ZERO))
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
					return;
				}
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				m_pt2nd.x = fabs(m_pt1st.x - pt.x) * 2.;
				m_pt2nd.y = fabs(m_pt1st.y - pt.y) * 2.;
				if((m_pt2nd.x < ZERO) || (m_pt2nd.y < ZERO))
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
					return;
				}
				Add(CDPoint(0,0));
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadResume();
			}
			m_pt1st.PlotEntity(GetViewProperty(),GetViewHDC(),RGB(0,0,0));
		}break;
		case 2:
		{
			pt.x = g_d2r(pt.x);
			Add(pt);
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			ThreadResume();
		}break;
	}
}

BOOL CCreateEllipse::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	double x,y;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			if(IsNumeric_XY(str,x,y,FALSE))
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 2:
		{
			if(IsNumeric(str,x,true))
				ProcessInput(CDPoint(x,x),NULL,TRUE);
		}break;
	}
	return TRUE;
}

bool CCreateEllipse::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
		if(m_iLBtnCount >= 0)
			rt = true;
		else
			rt = false;
	}
	return rt;
}


////////////////////////////////////////////////////////////////
//// CCreateJanggongTangent
////////////////////////////////////////////////////////////////
CCreateJanggongTangent::CCreateJanggongTangent(void)
{
	InitSet();
	Init();
}

CCreateJanggongTangent::~CCreateJanggongTangent(void)
{
	//LogWrite(_T("CCreateJanggongTangent"),_T("End"));
	CString str= _T("**Pattern_Round-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreateJanggongTangent::CCreateJanggongTangent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateJanggongTangent"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;

	InitSet();
	Init();
	FindThreadStart();
}

void CCreateJanggongTangent::Init()
{
	CString str= _T("**Pattern_Round-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	m_bRbutton_tool = TRUE;
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_2);
	SetCreateMessage(1,IDS_MESSAGE_38);
	SetCreateMessage(2,IDS_MESSAGE_12);
//	SetCommandWnd(m_pDArray->GetCommandHWND());
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateJanggongTangent::SetData(CDrawLinkProperty * pGrp ,CDPoint ptCen,double wd,double ht,double rot)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
  glDrawBuffer(GL_FRONT);
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);

	int col = m_pView->color;
	int ltype = m_pView->linetype;

	CDraw * pDraw;
	CDPoint ptOrg = CDPoint(0,0,0);
	CDPoint pt1 = CDPoint((ht  - wd)/2, 0);
	CDPoint pt2 = CDPoint((wd - ht)/2 , 0);
	CDPoint pt11,pt12,pt21,pt22;
	pt11 = pt1 + CDPoint(0,ht/2);
	pt11 = pt11.Rotate(ptOrg,rot);
	pt11 += ptCen; //GetOriginPoint();
	pt12 = pt2 + CDPoint(0,ht/2);
	pt12 = pt12.Rotate(ptOrg,rot);
	pt12 += ptCen; //GetOriginPoint();
	pDraw = new CLine(col,GetLayer(),ltype,1,pt12,pt11);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	pt21 = pt1 + CDPoint(0,-ht/2);
	pt21 = pt21.Rotate(ptOrg,rot);
	pt21 += ptCen;
	pt22 = pt2 + CDPoint(0,-ht/2);
	pt22 = pt22.Rotate(ptOrg,rot);
	pt22 += ptCen;
	pDraw = new CLine(col,GetLayer(),ltype,1,pt22,pt21);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	double ang = pt11.Angle(pt21);
	double rad = ht/2;
	CDPoint ptCen1 = pt11.Rotate(ang,rad);
	pDraw = new CArc(col,GetLayer(),ltype,1,ptCen1,rad,ang+PI,ang);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	ang = pt12.Angle(pt22);
	rad = ht/2;
	ptCen1 = pt12.Rotate(ang,rad);
	pDraw = new CArc(col,GetLayer(),ltype,1,ptCen1,rad,ang,ang+PI);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
}


void CCreateJanggongTangent::Add(CDPoint ptang)
{
//	pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	CLinePoint * pPoint;
	pPoint = new CLinePoint(m_pView,m_pt1st);
	((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
	pPoint->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	pGrp->GetHead()->AddUndo(pPoint);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pPoint);

	CDraw * pDraw = NULL;
	SetData(pGrp,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);

	m_pFind1st = NULL;
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateJanggongTangent::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = m_ptLastCursor =point;
}

void CCreateJanggongTangent::OnLButtonDown(UINT nFlags, CPoint point)
{
	rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
	if(rtpick != PICK_OK) return;			// PENDING/MULTI/FAIL -> 상태 유지
	ProcessInput(ptPick,NULL);
	return;
}

void CCreateJanggongTangent::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
//	CDC * pDC;
//	pDC = m_pMainWnd->GetDC();
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(bKeyIn)
				m_snap1st = FIND_NONE;
			else
				m_snap1st = m_pView->snap;
			m_pt1st = pt;
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			ThreadSuspend();
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				m_pt2nd = pt;
				if((m_pt2nd.x < ZERO) || (m_pt2nd.y < ZERO))
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
					break;//return;
				}
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				m_pt2nd.x = fabs(m_pt1st.x - pt.x) * 2.;
				m_pt2nd.y = fabs(m_pt1st.y - pt.y) * 2.;
				if((m_pt2nd.x < ZERO) || (m_pt2nd.y < ZERO))
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
					break;//return;
				}
				Add(CDPoint(0,0));
				m_iLBtnCount = 0;
//						pt.plotEntityScreen(m_pView,pDC,COLOR_SEL);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadResume();
			}
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
		}break;
		case 2:
		{
			pt.x = g_d2r(pt.x);
			Add(pt);
			m_bIsRulerFlag = false;
			m_iLBtnCount = 0;
			ThreadResume();
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
//	m_pMainWnd->ReleaseDC(pDC);
}

BOOL CCreateJanggongTangent::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	double x,y;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			if(IsNumeric_XY(str,x,y,FALSE))
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 2:
		{
			if(IsNumeric(str,x,true))
				ProcessInput(CDPoint(x,x),NULL,TRUE);
		}break;
	}
	return TRUE;
}

bool CCreateJanggongTangent::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		if(mode == RT_ESC)
			m_iLBtnCount--;
		else if(m_iLBtnCount == 1)
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);

		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
		if(m_iLBtnCount >= 0)
			rt = true;
		else
			rt = false;
	}
	return rt;
}
////////////////////////////////////////////////////////////////
//// CCreateJanggongInt_Lift   or Intersection
////////////////////////////////////////////////////////////////
CCreateJanggongInt_Lift::CCreateJanggongInt_Lift(void)
{
	SetType(MY_JANG_INT);
	Init();
}

CCreateJanggongInt_Lift::~CCreateJanggongInt_Lift(void)
{
	//LogWrite(_T("CCreateJanggongInt_Lift"),_T("End"));m_mode
	if(m_mode == MY_JANG_LIFT)
	{
		CString str= _T("**Pattern_Lift-End");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	}
	else
	{
		CString str= _T("**Pattern_int-End");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	}
	if(m_iLBtnCount > 0)
		m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
}

CCreateJanggongInt_Lift::CCreateJanggongInt_Lift(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	//LogWrite(_T("CCreateJanggongInt_Lift"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_hdcView = pMainWnd->GetDC()->GetSafeHdc();
	InitSet();
	Init();
	SetType(mode);
	if(mode == MY_JANG_LIFT)
	{
		CString str= _T("**Pattern_Lift-Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	}
	else
	{
		CString str= _T("**Pattern_Int-Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	}
	FindThreadStart();
}

CCreateJanggongInt_Lift::CCreateJanggongInt_Lift(int mode)
{
	//LogWrite(_T("CCreateJanggongInt_Lift"),_T("Start"));
	SetType(mode);
	Init();
}

void CCreateJanggongInt_Lift::Init()
{
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_2);
	SetCreateMessage(1,IDS_MESSAGE_46);
	SetCreateMessage(2,IDS_MESSAGE_12);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateJanggongInt_Lift::SetData_Lift(CDrawLinkProperty * pGrp ,CDPoint ptCen,double wd,double ht,double rot)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
  glDrawBuffer(GL_FRONT);
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);

	int col = m_pView->color;
	int ltype = m_pView->linetype;

	CDraw * pDraw;
	CDPoint ptOrg = CDPoint(0,0,0);
	double dwidth = sqrt((wd*wd)-(ht*ht));
	CDPoint pt1 = CDPoint(dwidth, 0);
	CDPoint pt2 = CDPoint(-dwidth , 0);

	CDPoint pt11,pt12,pt13,pt14;
	pt11 = pt1 + CDPoint(0,-ht);
	pt11 = pt11.Rotate(ptOrg,rot);
	pt11 += ptCen;

	pt12 = pt2 + CDPoint(0,-ht);
	pt12 = pt12.Rotate(ptOrg,rot);
	pt12 += ptCen;
	pDraw = new CLine(col,GetLayer(),ltype,1,pt12,pt11);
	pDraw->SetRect();
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	pDraw = new CArc(col,GetLayer(),ltype,1,ptCen,wd,pt11,pt12);
	pDraw->SetRect();
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);


	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
}

void CCreateJanggongInt_Lift::SetData_Int(CDrawLinkProperty * pGrp ,CDPoint ptCen,double wd,double ht,double rot)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
  glDrawBuffer(GL_FRONT);
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);

	int col = m_pView->color;
	int ltype = m_pView->linetype;

	CDraw * pDraw;
	CDPoint ptOrg = CDPoint(0,0,0);
	double dwidth = sqrt((wd*wd)-(ht*ht));
	CDPoint pt1 = CDPoint(dwidth, 0);
	CDPoint pt2 = CDPoint(-dwidth , 0);

	CDPoint pt11,pt12,pt13,pt14;
	pt11 = pt1 + CDPoint(0,ht);
	pt11 = pt11.Rotate(ptOrg,rot);
	pt11 += ptCen;

	pt12 = pt2 + CDPoint(0,ht);
	pt12 = pt12.Rotate(ptOrg,rot);
	pt12 += ptCen;
	pDraw = new CLine(col,GetLayer(),ltype,1,pt11,pt12);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	pt13 = pt1 + CDPoint(0,-ht);
	pt13 = pt13.Rotate(ptOrg,rot);
	pt13 += ptCen;

	pt14 = pt2 + CDPoint(0,-ht);
	pt14 = pt14.Rotate(ptOrg,rot);
	pt14 += ptCen;
	pDraw = new CLine(col,GetLayer(),ltype,1,pt14,pt13);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	pDraw = new CArc(col,GetLayer(),ltype,1,ptCen,wd,pt13,pt11);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	pDraw = new CArc(col,GetLayer(),ltype,1,ptCen,wd,pt12,pt14);
	pDraw->Display(m_pView,pDraw->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
	pGrp->GetHead()->AddUndo(pDraw);

	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
}

void CCreateJanggongInt_Lift::Add(CDPoint ptang)

{
	CLinePoint * pPoint;
	pPoint = new CLinePoint(m_pView,m_pt1st);
	((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
	pPoint->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();
	pGrp->GetHead()->AddUndo(pPoint);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pPoint);
	if(m_mode == MY_JANG_INT)
		SetData_Int(pGrp,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);
	else
		SetData_Lift(pGrp,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);

	m_pFind1st = NULL;
	m_iLBtnCount = 0;

//	pDraw->SetRect();
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

void CCreateJanggongInt_Lift::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	m_ptLastCursor = point;
}

void CCreateJanggongInt_Lift::OnLButtonDown(UINT nFlags, CPoint point)
{
	rtpick = AcquirePoint(nFlags, point, ptPick, &pEntPick, FALSE, MK_CONTROL);
	if(rtpick != PICK_OK) return;			// PENDING/MULTI/FAIL -> 상태 유지
	ProcessInput(ptPick,NULL);
	return;
}

void CCreateJanggongInt_Lift::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
//	CDC * pDC;
//	pDC = m_pMainWnd->GetDC();
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(bKeyIn)
				m_snap1st = FIND_NONE;
			else
				m_snap1st = m_pView->snap;
			m_pt1st = pt;
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			ThreadSuspend();
//			m_pFind1st = NULL;
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				m_pt2nd = pt;
				if((m_pt2nd.x < ZERO) || (m_pt2nd.y < ZERO))
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
					break;//return;
				}
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				m_pt2nd.x = fabs(m_pt1st.x - pt.x);
				m_pt2nd.y = fabs(m_pt1st.y - pt.y);
				if((m_pt2nd.x < ZERO) || (m_pt2nd.y < ZERO))
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
					break;//return;
				}
				Add(CDPoint(0,0));
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadResume();
			}
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,0));
		}break;
		case 2:
		{
			pt.x = g_d2r(pt.x);
			Add(pt);
			m_bIsRulerFlag = false;
			m_iLBtnCount = 0;
			ThreadResume();
		}break;
	}
}

BOOL CCreateJanggongInt_Lift::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
	if(str == NULL) return FALSE;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			if(IsNumeric_XY(str,x,y,FALSE))
				ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 2:
		{
			if(IsNumeric(str,x,true))
				ProcessInput(CDPoint(x,x),NULL,TRUE);
		}break;
	}
	return TRUE;
}

bool CCreateJanggongInt_Lift::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		m_bIsRulerFlag = FALSE;
		if(m_iLBtnCount >= 0)
			rt = true;
		else
			rt = false;
	}
	return rt;
}
