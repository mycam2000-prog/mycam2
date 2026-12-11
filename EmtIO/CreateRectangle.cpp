#include "StdAfx.h"
#include "resource.h"

#include "..\mydraw\ellipse.h"
#include "..\mydraw\polyline.h"
#include "matrix44.h"
#include "CreateRectangle.h"


//////////////////////////////////////////////////////////
////// Rectangle corner
///////////////////////////////////////////////////////
CCreateRectangle::CCreateRectangle(void)
{
	Initial();
}


CCreateRectangle::~CCreateRectangle(void)
{
	CString str= _T("**Rectangle_2Point-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreateRectangle::CCreateRectangle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	//LogWrite(_T("CCreateRectangle"),_T("Start"));
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	FindThreadStart(0);
	Initial();
}


void CCreateRectangle::Initial()
{

	CString str= _T("**Rectangle_2Point-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
//	m_bRbutton_tool = TRUE;
	SetCreateMessage(0,IDS_MESSAGE_0);
	SetCreateMessage(1,IDS_MESSAGE_1);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
}
/*
	if(g_isRectPolygon() == TRUE)
	{
		CDraw * pDraw;
		CDraw * myrect;
		myrect = new CMyRect(m_pView,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);
		pDraw = m_pDArray->GetAt(GetACtiveLayer())->GetHead()->AddNew(&myrect);
		pDraw->glPlotEntity(m_hdcView,m_hglrc,m_pView,pDraw->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(pDraw);
	}
	else
	{
		CLine * pLine;
		CDPoint pt[5];
		pt[0].x = m_pt1st.x - (m_pt2nd.x / 2);
		pt[0].y = m_pt1st.y + (m_pt2nd.y / 2);
		pt[1].x = m_pt1st.x + (m_pt2nd.x / 2);
		pt[1].y = m_pt1st.y + (m_pt2nd.y / 2);
		pt[2].x = m_pt1st.x + (m_pt2nd.x / 2);
		pt[2].y = m_pt1st.y - (m_pt2nd.y / 2);
		pt[3].x = m_pt1st.x - (m_pt2nd.x / 2);
		pt[3].y = m_pt1st.y - (m_pt2nd.y / 2);
		pt[4] = pt[0];

		CDrawLinkProperty * pGrp;
		pGrp = m_pDArray->CreateCDrawLinkProperty();
		m_pView->bDrawCallList = true;
		for(int i=0; i < 4; i++)
		{
			pLine = new CLine(m_pView,pt[i],pt[i+1]);
			m_pDArray->GetAt(pLine->GetLayer())->GetHead()->Add(pLine);
 			pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
			pGrp->GetHead()->AddUndo(pLine);
		}
		m_pDArray->m_pUndo->SaveUndo(pGrp);
	}

*/

void CCreateRectangle::Add(CDPoint ptang)
{
	CDPoint ptCen;
	ptCen.x = (m_pt1st.x + m_pt2nd.x) / 2;
	ptCen.y = (m_pt1st.y + m_pt2nd.y) / 2;
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();
#ifdef _WIRE_
	CLinePoint * pPoint;
	pPoint = new CLinePoint(m_pView,ptCen);
	((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
	pPoint->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	pGrp->GetHead()->AddUndo(pPoint);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pPoint);
#endif
	if(g_isRectPolygon() == TRUE)
	{
		double wdt,hg;
		wdt = fabs((m_pt1st.x - m_pt2nd.x));
		hg = fabs((m_pt1st.y - m_pt2nd.y));
		CDraw * myrect;
		myrect = new CMyRect(m_pView,ptCen,wdt,hg,0);
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(myrect);
		myrect->glPlotEntity(m_hdcView,m_hglrc,m_pView,myrect->GetColorRGB());
		pGrp->GetHead()->AddUndo(myrect);
		m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	}
	else
	{
		CDPoint ptCen;
		ptCen.x = (m_pt1st.x + m_pt2nd.x) / 2;
		ptCen.y = (m_pt1st.y + m_pt2nd.y) / 2;
		double wdt,ht;
		wdt = fabs((m_pt1st.x - m_pt2nd.x));
		ht = fabs((m_pt1st.y - m_pt2nd.y));
		CLine * pLine;
		CDPoint pt[5];
		pt[0].x = ptCen.x - (wdt / 2);
		pt[0].y = ptCen.y + (ht / 2);
		pt[1].x = ptCen.x + (wdt / 2);
		pt[1].y = ptCen.y + (ht / 2);
		pt[2].x = ptCen.x + (wdt / 2);
		pt[2].y = ptCen.y - (ht / 2);
		pt[3].x = ptCen.x - (wdt / 2);
		pt[3].y = ptCen.y - (ht / 2);
		pt[4] = pt[0];

		for(int i=0; i < 4; i++)
		{
			pLine = new CLine(m_pView,pt[i],pt[i+1]);
			m_pDArray->GetAt(pLine->GetLayer())->GetHead()->Add(pLine);
 			pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
			pGrp->GetHead()->AddUndo(pLine);
		}
		m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
	m_pFind1st = NULL;
	m_iLBtnCount = 0;
}

bool CCreateRectangle::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount == 1)
	{
		DrawScaleRect(0,m_pt1st,m_pt1st,TRUE);
		rt = true;
	}
	return rt;
}

void CCreateRectangle::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(m_iLBtnCount == 1)
	{
		g_SendMessageGL_VIEW(RULER_OFF,NULL);
		CDPoint pt;
		pt = point;
		pt = pt.Screen2Real(m_pView);
		DrawScaleRect(0,m_pt1st,pt);
	}
	m_ptLastCursor = point;
}

void CCreateRectangle::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
	if(rt == PICK_OK)
		ProcessInput(ptPick,NULL);
	return;
}

void CCreateRectangle::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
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
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			DrawScaleRect(0,m_pt1st,m_pt1st,TRUE);
			Sleep(10);
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				if(m_absInc == INPUT_MODE_INC)
				{
					pt.x += m_pt1st.x;
					pt.y += m_pt1st.y;
				}
				else if(m_absInc == INPUT_MODE_ANG)
				{
					pt = m_pt1st.Rotate(pt.x*PI_RAD,pt.y);
				}
				m_snap2nd = FIND_NONE;
				CDPoint pttemp;
				pttemp = m_ptCurrentCursor;
				pttemp = pttemp.Screen2Real(m_pView);
				DrawScaleRect(0,m_pt1st,pttemp,TRUE);
				g_SendMessageGL_VIEW(RULER_ON,NULL);
			}
			else
			{
				m_snap2nd = m_pView->snap;
				CDPoint pttemp;
				pttemp = m_ptCurrentCursor;
				pttemp = pttemp.Screen2Real(m_pView);
				DrawScaleRect(0,m_pt1st,pttemp,TRUE);
//				DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
			}

			m_pt2nd = pt;
			SendMessageCommand(MSG_POINT,MSG_INFO_MINUS_PROMPT,(PVOID)&m_pt2nd);
			Add(pt);
			g_SendMessageGL_VIEW(RULER_ON,NULL);
		}break;
	}
}

BOOL CCreateRectangle::SetInput(UINT nChar,LPCTSTR str)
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
			if(IsNumeric(str,x))
			{
				ProcessInput(CDPoint(x,x),NULL,TRUE);
			}
			else if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
			else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

bool CCreateRectangle::Escape(int mode)
{
	bool rt=false;
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount == 0)
				rt = false;
			else
			{
				CDPoint pt;
				pt = m_ptCurrentCursor;
				pt = pt.Screen2Real(m_pView);
				DrawScaleRect(0,m_pt1st,pt,TRUE);
				g_SendMessageGL_VIEW(RULER_ON,NULL);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(--m_iLBtnCount));
				rt = true;
			}
		}break;
		case RT_ZOOM:
			if(m_iLBtnCount == 1)
			{
				CDPoint pt;
				pt = m_ptCurrentCursor;
				pt = pt.Screen2Real(m_pView);
				DrawScaleRect(0,m_pt1st,pt,TRUE);
				g_SendMessageGL_VIEW(RULER_ON,NULL);
			}
			break;
		case RT_ZOOM_ESC:
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			if(m_iLBtnCount == 1)
			{
				CDPoint pt;
				pt = m_ptCurrentCursor;
				pt = pt.Screen2Real(m_pView);
				DrawScaleRect(0,m_pt1st,pt,TRUE);
				g_SendMessageGL_VIEW(RULER_OFF,NULL);
			}
			rt = true;
		break;
	}
	return rt;
}

//////////////////////////////////////////////////////////
////// Rectangle center
///////////////////////////////////////////////////////

CCreateRectangle_Center::CCreateRectangle_Center(void)
{
	Initial();
}


CCreateRectangle_Center::~CCreateRectangle_Center(void)
{
	CString str= _T("**Rectangle_Center-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreateRectangle_Center::CCreateRectangle_Center(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_hdcView = pMainWnd->GetDC()->GetSafeHdc();
	InitSet();
	FindThreadStart();
	Initial();
//	::SendMessage(m_hwndView, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&GetMessageStr(MSG_COMMAND,GetCreateMessage(0)));
}

void CCreateRectangle_Center::Initial()
{
	CString str= _T("**Rectangle_Center-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SetCreateMessage(0,IDS_MESSAGE_2);
	SetCreateMessage(1,IDS_MESSAGE_38);
	SetCreateMessage(2,IDS_MESSAGE_12);
//		SetCommandWnd(m_pDArray->GetCommandHWND());
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
//	m_bRbutton_tool = TRUE;
}

void CCreateRectangle_Center::Add(CDPoint ptang)
{
//	pDraw = new CMyRect(m_pView,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();
#ifdef _WIRE_
	CLinePoint * pPoint;
	pPoint = new CLinePoint(m_pView,m_pt1st);
	((CLinePoint*)pPoint)->SetRad(g_GetSizePoint()/2.);
	pPoint->glPlotEntity(m_hdcView,m_hglrc,m_pView,pPoint->GetColorRGB());
	pGrp->GetHead()->AddUndo(pPoint);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pPoint);
#endif
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
  glDrawBuffer(GL_FRONT);
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);

	CLine * pLine;
	CDPoint pt[5];
	pt[0].x = m_pt1st.x - (m_pt2nd.x / 2);
	pt[0].y = m_pt1st.y + (m_pt2nd.y / 2);
	pt[1].x = m_pt1st.x + (m_pt2nd.x / 2);
	pt[1].y = m_pt1st.y + (m_pt2nd.y / 2);
	pt[2].x = m_pt1st.x + (m_pt2nd.x / 2);
	pt[2].y = m_pt1st.y - (m_pt2nd.y / 2);
	pt[3].x = m_pt1st.x - (m_pt2nd.x / 2);
	pt[3].y = m_pt1st.y - (m_pt2nd.y / 2);
	pt[4] = pt[0];

	for(int i=0; i < 4; i++)
	{
		pLine = new CLine(m_pView,pt[i],pt[i+1]);
		pLine->Rotate(m_pt1st,ptang.x);
		pLine->SetRect();
		pLine->Display(m_pView,pLine->GetColorRGB());
		m_pDArray->GetAt(pLine->GetLayer())->GetHead()->Add(pLine);
		pGrp->GetHead()->AddUndo(pLine);
	}
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);

	glFlush();

	// restore all the drawing modes
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();

	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
 m_pFind1st = NULL;
}

void CCreateRectangle_Center::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

void CCreateRectangle_Center::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
	if(rt == PICK_OK)
		ProcessInput(ptPick,NULL);
	return;
}

void CCreateRectangle_Center::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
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
			m_pt1st.SetDrawStyle(POINT_USUAL);
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),COLOR_TEMP_PICK);
			m_iLBtnCount = 1;
			m_stDefault = g_GetDefaultChar(RECT_CEN);
			SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
			IsNumeric_XY_Quite(m_stDefault,m_width,m_height,FALSE);

//			m_pFind1st = NULL;
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				g_SetDefaultChar(RECT_CEN,m_stDefault.GetBuffer());
				m_pt2nd = pt;
				m_iLBtnCount++;
				m_ang = g_GetDefaultValue(RECT_ANG);
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_ang);
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				m_pt2nd.x = fabs(m_pt1st.x - pt.x) * 2.;
				m_pt2nd.y = fabs(m_pt1st.y - pt.y) * 2.;
				g_SetDefaultValue_XY(RECT_CEN,m_pt2nd.x,m_pt2nd.y);
				SendMessageCommand(MSG_POINT,MSG_INFO_MINUS_PROMPT,(PVOID)&m_pt2nd);
				Add(CDPoint(0,0));
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			g_SetDefaultValue(RECT_ANG,pt.x);
			pt.x = g_d2r(pt.x);
			Add(pt);
			m_bIsRulerFlag = false;
			m_iLBtnCount = 0;
		}break;
	}
}

BOOL CCreateRectangle_Center::SetInput(UINT nChar,LPCTSTR str)
{
	double x,y;
//	if(str.IsEmpty()) return FALSE;
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(str == NULL) return FALSE;
			if(IsNumeric_XY(str,x,y,TRUE))
					ProcessInput(CDPoint(x,y),NULL,TRUE);
				else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			if(str == NULL)
			{
				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&m_stDefault);
				if(IsNumeric_XY(m_stDefault,m_width,m_height,FALSE) == TRUE)
				{
					ProcessInput(CDPoint(m_width,m_height),NULL,true);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}
			else
			{
				if(IsNumeric_XY(str,x,y,FALSE))
				{
					m_stDefault = str;
					m_width = x;
					m_height = y;
					ProcessInput(CDPoint(x,y),NULL,TRUE);
				}
			}
		}break;
	  case 2:
		{
			if(str == NULL)
			{
				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&m_strAng);
				ProcessInput(CDPoint(m_ang,m_ang),NULL,TRUE);
			}
			else if(IsNumeric(str,x,true))
			{
				m_strAng = str;
				m_ang = x;
				ProcessInput(CDPoint(x,x),NULL,TRUE);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

void CCreateRectangle_Center:: OnRButtonDown(UINT nFlags, CPoint point)
{
	switch(m_iLBtnCount)
	{
		case 1:
		{
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&m_stDefault);
			if(IsNumeric_XY(m_stDefault,m_width,m_height,FALSE) == TRUE)
			{
				ProcessInput(CDPoint(m_width,m_height),NULL,true);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 2:
		{
			SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&m_strAng);
			ProcessInput(CDPoint(m_ang,m_ang),NULL,TRUE);
		}break;
	}
}

bool CCreateRectangle_Center::Escape(int mode)
{
	bool rt;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		m_bIsRulerFlag = FALSE;
	}
	if(m_iLBtnCount >= 0)
	{
//		m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),COLOR_TEMP_PICK);
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		rt = true;
	}
	else
		rt = false;
	return rt;
}


//////////////////////////////////////////////////////////
////// 전개도 원뿔
///////////////////////////////////////////////////////

CCreatePlabar_Fg_Cone::CCreatePlabar_Fg_Cone(void)
{
	Initial();
	m_mode = UNFOLD_CONE;
}


CCreatePlabar_Fg_Cone::~CCreatePlabar_Fg_Cone(void)
{
	RemoveAllPoint();
	CString str= _T("**CCreatePlabar_Fg_Cone-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

CCreatePlabar_Fg_Cone::CCreatePlabar_Fg_Cone(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_mode = mode;
	m_hdcView = pMainWnd->GetDC()->GetSafeHdc();
	InitSet();
	Initial();
//	::SendMessage(m_hwndView, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&GetMessageStr(MSG_COMMAND,GetCreateMessage(0)));
}

void CCreatePlabar_Fg_Cone::Initial()
{
	CString str= _T("**CCreatePlabar_Fg_Cone-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	switch(m_mode)
	{
		case UNFOLD_CONE:
		{
			SetCreateMessage(1,IDS_MESSAGE_163);
			SetCreateMessage(2,IDS_MESSAGE_47);
			SetCreateMessage(0,IDS_MESSAGE_2);
			m_iLBtnCount = 1;
		}break;
		case UNFOLD_ELLIPSE:
		{
			SetCreateMessage(0,IDS_MESSAGE_164);
			SetCreateMessage(1,IDS_MESSAGE_168);
			SetCreateMessage(2,IDS_MESSAGE_47);
			m_iLBtnCount = 0;
		}break;
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//	m_bRbutton_tool = TRUE;
}

void CCreatePlabar_Fg_Cone::RemoveAllPoint()
{
	CDPoint * ptDel;
	int size = m_arrbtm.GetSize();
	for(int i =0; i < size; i++)
	{
		ptDel = (CDPoint*)m_arrbtm[i];
		delete ptDel;
	}
	m_arrbtm.RemoveAll();
	size = m_arrtop.GetSize();
	for(int i =0; i < size; i++)
	{
		ptDel = (CDPoint*)m_arrtop[i];
		delete ptDel;
	}
	m_arrtop.RemoveAll();
}


void CCreatePlabar_Fg_Cone::Make_Cone()
{
	CArc * pArc,* pArc1;
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	double theta,rad1st,radsum,lg1st,lghypotenuse,lng;
	m_dia1st /= 2.;
	m_dia2nd /= 2.;
	lng = fabs(m_dia1st - m_dia2nd);
	lghypotenuse = sqrt((m_height * m_height) + (lng * lng)); // 빗변

//	rad1st = (m_dia1st * m_height) / lng;
//	radsum = m_height + rad1st;

	rad1st = (m_dia2nd * lghypotenuse) / lng;
	radsum = lghypotenuse + rad1st;


	lg1st = 2 * m_dia1st * PI; // 
	theta = (lg1st / radsum) / 2;
	if(m_dia1st != 0)
	{
		pArc = new CArc(GetColor(),GetACtiveLayer(),CDPoint(0,0),rad1st,-theta,theta,DIR_CCW);
	}
	pArc1 = new CArc(GetColor(),GetACtiveLayer(),CDPoint(0,0),radsum,-theta,theta,DIR_CCW);

	CDPoint ptMove,pt1;
	ptMove = pArc1->GetMiddlePoint();
	pArc->Move(-ptMove.x,-ptMove.y,0);
	pArc1->Move(-ptMove.x,-ptMove.y,0);
	pArc->Rotate(CDPoint(0,0),-(PI/2.));
	pArc1->Rotate(CDPoint(0,0),-(PI/2.));
	pArc->SetRect();
	pArc1->SetRect();

	CLine * pLine;
	ptMove = pArc->GetPoint();
	pt1 = pArc1->GetPoint();
	pLine = new CLine(GetColor(),GetACtiveLayer(),ptMove,pt1);
	pGrp->GetHead()->Add(pLine);
	pGrp->GetHead()->AddUndo(pLine);

	ptMove = pArc->GetPoint(FALSE);
	pt1 = pArc1->GetPoint(FALSE);
	pLine = new CLine(GetColor(),GetACtiveLayer(),ptMove,pt1);
	pGrp->GetHead()->Add(pLine);
	pGrp->GetHead()->AddUndo(pLine);

	pGrp->GetHead()->Add(pArc);
	pGrp->GetHead()->Add(pArc1);
	pGrp->GetHead()->AddUndo(pArc);
	pGrp->GetHead()->AddUndo(pArc1);

	pGrp->GetHead()->Move(m_pView->Origin_X,m_pView->Origin_Y);
//	pGrp->GetHead()->Rotate(CDPoint(0,0),-ang-(PI/2));
//	pGrp->GetHead()->Rotate(CDPoint(m_pView->Origin_X,m_pView->Origin_Y),-ang-(PI/2));
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Append(pGrp->GetHead());
	pGrp->GetHead()->glPlotEntity(m_hdcView,m_hglrc,m_pView,0);
	pGrp->GetHead()->m_pHead = NULL;
	pGrp->GetHead()->m_pTail = NULL;

}
void CCreatePlabar_Fg_Cone::SplitArcAndArc(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr)
{
	int no,nodec;
	double angxy,anguv,abx,abu,ang1,ang2,temp;
	angxy	= g_GetTolerance(((CArc*)pbottom)->GetRadius(),0.1);
	anguv = g_GetTolerance(((CArc*)pTop)->GetRadius(),0.1);
	abx = ((CArc*)pbottom)->GetBetweenAng();
	abx /= angxy;
	abu = ((CArc*)pTop)->GetBetweenAng();
	abu /= anguv;
	if(abx > abu)
		no = int(abx) + 1;
	else
		no = int(abu) + 1;
	nodec = no;
	no = 2;
	ang1 = ((CArc*)pbottom)->GetBetweenAng() / no;
	ang2 = ((CArc*)pTop)->GetBetweenAng() / no;
	double angBtm = 0;
	double angtop = 0.;
	CDPoint * ptAdd,*ptEnd,ptTemp;
	for(int i=0; i < no; i++)
	{
		angBtm += ang1;
		angtop += ang2;   
		nodec--;
		ptTemp = ((CArc*)pbottom)->GetPointAngleInc(angBtm,temp);
		ptAdd = new CDPoint(ptTemp);
		ptAdd->m_color = COL_ARC;
		ptAdd->m_rad = (double)nodec;
		m_arrbtm.Add(ptAdd);
		ptTemp = ((CArc*)pTop)->GetPointAngleInc(angtop,temp);
		ptEnd = new CDPoint(ptTemp);
		ptEnd->z = m_height;
		ptEnd->m_color = COL_ARC;
		ptEnd->m_rad = (double)nodec;
		m_arrtop.Add(ptEnd);
	}
//평면도 상에 두점을 연결
	ptAdd->m_color = COL_END | COL_ARC;
	ptEnd->m_color = COL_END | COL_ARC;
//	pLine = new CLine(*ptAdd,*ptEnd);
//	pLine->SetColor(COLOR_RED);
//	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
//	pGrp->GetHead()->AddUndo(pLine);
}

void CCreatePlabar_Fg_Cone::Join_Unfold_Bottom_Top(CDrawLinkProperty * pGrp,CPtrArray * pBottom,CPtrArray * pTop)
{
	CLine * pLine;
	int size = pBottom->GetSize();
	CDPoint *ptStart,*ptEnd;
	ptStart = ((CDPoint*)pBottom->GetAt(0));
	ptEnd = ((CDPoint*)pTop->GetAt(0));
	pLine = new CLine(m_pView->color,m_pView->layer,*ptStart,*ptEnd);
	pGrp->GetHead()->Add(pLine);
//	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
//	pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
	pGrp->GetHead()->AddUndo(pLine);

	ptStart = ((CDPoint*)pBottom->GetAt(size-1));
	ptEnd = ((CDPoint*)pTop->GetAt(size-1));
	pLine = new CLine(m_pView->color,m_pView->layer,*ptStart,*ptEnd);
	pGrp->GetHead()->Add(pLine);
//	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
//	pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
	pGrp->GetHead()->AddUndo(pLine);
/*
	CDPoint *ptStart,*ptEnd;
	for(int j=0; j < size; j++)
	{
		ptStart = ((CDPoint*)pBottom->GetAt(j));
		if(ptStart->m_rad == 0)
		{
			ptEnd = ((CDPoint*)pTop->GetAt(j));
			pLine = new CLine(m_pView->color,m_pView->layer,*ptStart,*ptEnd);
			m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
			pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
			pGrp->GetHead()->AddUndo(pLine);
		}
	}
*/
}

CArc * CCreatePlabar_Fg_Cone::Join_Unfold(CDrawLinkProperty * pGrp,CPtrArray * pArr)
{
	CArc * pArc,* pArcPick;
	int size = pArr->GetSize();
	bool bFirst = true;
	CDPoint *ptStart,*ptEnd,* ptMid;
	CDPoint ptCen;
	double rad;
	int i = 0;
	for(int j=0; j < (size-2); j++)
	{
		ptStart = ((CDPoint*)pArr->GetAt(j));
		ptMid = ((CDPoint*)pArr->GetAt(j+1));
		ptEnd = ((CDPoint*)pArr->GetAt(j+2));

		GetCenptRad(*ptStart,*ptMid,*ptEnd,ptCen,rad);
		pArc = new CArc(m_pView->color,m_pView->layer,ptCen,rad,*ptStart,*ptEnd);
		rad = pArc->GetBetweenAng();
		if(rad > PI)
			pArc->ReverseDir();
//		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pArc);
		pGrp->GetHead()->Add(pArc);
//		pArc->glPlotEntity(m_hdcView,m_hglrc,m_pView,pArc->GetColorRGB());
		pGrp->GetHead()->AddUndo(pArc);
		j++;
		if(i == 16)
		{
			pArcPick = pArc;
			rad = pArcPick->GetLength();
		}
		i++;
	}
	return pArcPick;
}

void CCreatePlabar_Fg_Cone::Make_Ellipse()
{
	CEllipse * pEllup,* pEllBottom;
	pEllBottom = new CEllipse(0,1,1,1,CDPoint(0,0),CDPoint(m_BottomX,m_BottomY),0,0,0,0);
  pEllup = new CEllipse(0,1,1,1,CDPoint(0,0),CDPoint(m_dia1st,m_dia2nd),0,0,0,0);
	int n1,n2;
	n1 = pEllup->GetPolyLine()->GetSize();
	n2 = pEllBottom->GetPolyLine()->GetSize();
	if(n1 != n2)
	{
		return;
	}
	CDraw *p1st,*p2nd;
	CDraw * pArc1,* pArc2;
	CDPoint * ptAdd,* ptEnd;
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	int i,j,node;
	double ang;
////////////////////////////////////
// 타원 시작 요소와 중심이 달라 중간점을 얻어 추가
	p1st = ((CPolyLine*)pEllBottom->GetPolyLine())->GetAt(0);
	pArc1 = p1st->CreateEle();
	ptAdd = new CDPoint(pArc1->GetMiddlePoint());
	ang = pArc1->GetOriginPoint().Angle(*ptAdd);
	((CArc*)pArc1)->SetAngleStart(ang);
	ptAdd->m_color = COL_BEGIN;
	ptAdd->m_rad = 0;
	ptAdd->z = 0;
	m_arrbtm.Add(ptAdd);

	p1st = ((CPolyLine*)pEllup->GetPolyLine())->GetAt(0);
	pArc2 = p1st->CreateEle();
	ptEnd = new CDPoint(pArc2->GetMiddlePoint());
	ang = pArc2->GetOriginPoint().Angle(*ptEnd);
	((CArc*)pArc2)->SetAngleStart(ang);
	ptEnd->z = m_height;
	ptEnd->m_color = COL_BEGIN;
	ptEnd->m_rad = 0;
	m_arrtop.Add(ptEnd);
	SplitArcAndArc(pGrp,pArc1,pArc2,NULL);
	delete pArc1;
	delete pArc2;
/////////////////////////////////////////
	for(i=1;i<n1;i++)
	{
		p1st =  ((CPolyLine*)pEllup->GetPolyLine())->GetAt(i);
		p2nd =  ((CPolyLine*)pEllBottom->GetPolyLine())->GetAt(i);
		SplitArcAndArc(pGrp,((CPolyLine*)pEllBottom->GetPolyLine())->GetAt(i),((CPolyLine*)pEllup->GetPolyLine())->GetAt(i),NULL);
	}
////////////////////////////////////
// 타원 시작 요소와 중심이 달라 중간점을 얻어 추가

	p1st = ((CPolyLine*)pEllBottom->GetPolyLine())->GetAt(0);
	pArc1 = p1st->CreateEle();
	ang = pArc1->GetOriginPoint().Angle(pArc1->GetMiddlePoint());
	((CArc*)pArc1)->SetAngleEnd(ang);

	p1st = ((CPolyLine*)pEllup->GetPolyLine())->GetAt(0);
	pArc2 = p1st->CreateEle();
	ang = pArc2->GetOriginPoint().Angle(pArc2->GetMiddlePoint());
	((CArc*)pArc2)->SetAngleEnd(ang);
	SplitArcAndArc(pGrp,pArc1,pArc2,NULL);
	delete pArc1;
	delete pArc2;

	/////////////////////////////////////////

	CDPoint * ptStart,* ptEle,ptTemp;
	double mx,my,mz;
	CMatrix44 * pMat;
	pMat = new CMatrix44();
	pMat->identity();
	ptStart = (CDPoint*)m_arrbtm[0];
	ptEnd = (CDPoint*)m_arrtop[0];
	ang = ptStart->Angle(*ptEnd);
	pMat->accumRotateX(-(PI/2));
	pMat->accumRotateZ(-ang);
	pMat->accumTranslate(-ptStart->x,-ptStart->y,-ptStart->z);
	int size = m_arrbtm.GetSize();
//X축으로 -90도 회전 시킨다
	for(i=0; i < size; i++)
	{
		ptEle = (CDPoint*)m_arrbtm[i];
		*ptEle = pMat->operator*(*ptEle);
		ptEle = (CDPoint*)m_arrtop[i];
		*ptEle = pMat->operator*(*ptEle);
//		memcpy(ptEle,&ptTemp,sizeof(CDPoint));
	}

	for(i=0; i < size-1;)
	{
		pMat->identity();
		mx = ((CDPoint*)m_arrbtm[i])->x;
		my = ((CDPoint*)m_arrbtm[i])->y;
		mz = ((CDPoint*)m_arrbtm[i])->z;
// 0번째의 위치만큼 이동한후 0,1의 각도만큼
		ang = ((CDPoint*)m_arrbtm[i])->Angle(*(CDPoint*)m_arrtop[i]);
		pMat->accumRotateZ(PI/2);
		pMat->accumRotateZ(-ang);
		pMat->accumTranslate(-mx,-my,-mz);
		node = i;
		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}
		double angxz; // xz평면 각도
		angxz = g_vector(((CDPoint*)m_arrbtm[node])->x,((CDPoint*)m_arrbtm[node])->z,((CDPoint*)m_arrbtm[node+1])->x,((CDPoint*)m_arrbtm[node+1])->z);

		pMat->identity();
		pMat->accumTranslate(mx,my,mz);
		pMat->accumRotateZ(ang);
		pMat->accumRotateZ(-PI/2);
		pMat->accumRotateY(angxz);
		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}

		i++;
		mx = ((CDPoint*)m_arrbtm[i])->x;
		my = ((CDPoint*)m_arrbtm[i])->y;
		mz = ((CDPoint*)m_arrbtm[i])->z;
// 삼각형 2번째에서 첫번째 각도
		ang = ((CDPoint*)m_arrbtm[i])->Angle(*(CDPoint*)m_arrtop[i-1]);
		pMat->identity();
		pMat->accumRotateZ(PI/2);
		pMat->accumRotateZ(-ang);
		pMat->accumTranslate(-mx,-my,-mz);
		node = i;

		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}

		angxz = g_vector(((CDPoint*)m_arrbtm[node])->x,((CDPoint*)m_arrbtm[node])->z,((CDPoint*)m_arrtop[node])->x,((CDPoint*)m_arrtop[node])->z);
		pMat->identity();
		pMat->accumTranslate(mx,my,mz);
		pMat->accumRotateZ(ang);
		pMat->accumRotateZ(-(PI/2));
		pMat->accumRotateY(angxz);
		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}
	}// 변환 행렬(for)
///////////////////
	CArc * pArcMove;
	pArcMove = Join_Unfold(pGrp,&m_arrbtm);
	Join_Unfold(pGrp,&m_arrtop);
///// 마지막 연결
	Join_Unfold_Bottom_Top(pGrp,&m_arrbtm,&m_arrtop);

///// 이동
	CDPoint ptCen = pArcMove->GetMiddlePoint();
	ang = pArcMove->GetCenterPoint().Angle(ptCen);
	pGrp->GetHead()->Move(m_pView->Origin_X-ptCen.x,m_pView->Origin_Y-ptCen.y);
//	pGrp->GetHead()->Rotate(CDPoint(0,0),-ang-(PI/2));
	pGrp->GetHead()->Rotate(CDPoint(m_pView->Origin_X,m_pView->Origin_Y),-ang-(PI/2));
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Append(pGrp->GetHead());
	pGrp->GetHead()->glPlotEntity(m_hdcView,m_hglrc,m_pView,0);
	pGrp->GetHead()->m_pHead = NULL;
	pGrp->GetHead()->m_pTail = NULL;
/////////////////////////////////
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	RemoveAllPoint();
	delete pMat;
	delete pEllup;
	delete pEllBottom;
}

void CCreatePlabar_Fg_Cone::Add(CDPoint ptCen)
{
//	pDraw = new CMyRect(m_pView,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);

	if(m_mode == UNFOLD_CONE)
	{
		Make_Cone();
		m_iLBtnCount = 1;
	}
	else
	{
		Make_Ellipse();
		RemoveAllPoint();
		m_iLBtnCount = 0;
	}

	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	m_pFind1st = NULL;
/*
	int const step = 64;
	CDPoint ptarr[step],ptc,pts;
	int i,j,node;
	double ang = PI;
	double mx,my,mz;
	double angStep = (PI*2 / step) * 2;
	for(i=0; i < step;)
	{
		ptarr[i].x = 50*cos(ang);
		ptarr[i].y = 50*sin(ang);
		ptarr[i].z = 0;
		i++;
		ptarr[i].x = 25*cos(ang) + 10;
		ptarr[i].y = 25*sin(ang);
		ptarr[i].z = 70;
		i++;
		ang += angStep;
	}
	CMatrix44 * pMat;
	pMat = new CMatrix44();
	pMat->identity();
	pts = ptarr[0];
	pMat->accumRotateX(-(PI/2));
	pMat->accumTranslate(-pts.x,-pts.y,-pts.z);
	for(i=0; i < step; i++)
	{
		ptarr[i] = pMat->operator*(ptarr[i]);
	}
	for(i=0; i < step;)
	{
		pMat->identity();
		mx = ptarr[i].x;
		my = ptarr[i].y;
		mz = ptarr[i].z;
		ang = ptarr[i].Angle(ptarr[i+1]);
		pMat->accumRotateZ(PI/2);
		pMat->accumRotateZ(-ang);
		pMat->accumTranslate(-mx,-my,-mz);
		node = i;
		for(j=node; j < step; j++)
			ptarr[j] = pMat->operator*(ptarr[j]);
		double angxz = g_vector(ptarr[node].x,ptarr[node].z,ptarr[node+2].x,ptarr[node+2].z);

		pMat->identity();
		pMat->accumTranslate(mx,my,mz);
		pMat->accumRotateZ(ang);
		pMat->accumRotateZ(-PI/2);
		pMat->accumRotateY(angxz);
		for(j=node; j < step; j++)
			ptarr[j] = pMat->operator*(ptarr[j]);

		i += 2;
		mx = ptarr[i].x;
		my = ptarr[i].y;
		mz = ptarr[i].z;
		pMat->identity();
		ang = ptarr[i].Angle(ptarr[i-1]);
		pMat->accumRotateZ(PI/2);
		pMat->accumRotateZ(-ang);
		pMat->accumTranslate(-mx,-my,-mz);
		node = i;

		for(j=node; j < step; j++)
			ptarr[j] = pMat->operator*(ptarr[j]);

		angxz = g_vector(ptarr[node].x,ptarr[node].z,ptarr[node+1].x,ptarr[node+1].z);
		pMat->identity();
		pMat->accumTranslate(mx,my,mz);
		pMat->accumRotateZ(ang);
		pMat->accumRotateZ(-(PI/2));
		pMat->accumRotateY(angxz);
		for(j=node; j < step; j++)
			ptarr[j] = pMat->operator*(ptarr[j]);
	}
	CLine * pLine;
	for(j=0; j < (step-2); j++)
	{
		ptarr[j].z = 0;
		ptarr[j+2].z = 0;
		pLine = new CLine(0,1,ptarr[j],ptarr[j+2]);
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
		pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
		pGrp->GetHead()->AddUndo(pLine);
	}
	m_pDArray->m_pUndo->SaveUndo(pGrp);
*/
}

void CCreatePlabar_Fg_Cone::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	m_ptLastCursor = point;
}

void CCreatePlabar_Fg_Cone::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int snap;
	if((nFlags & MK_CONTROL) > 0)
		snap = 0;
	else
		snap = m_pView->snap;
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw;
	pDraw =	FindItem(snap,pt,ptPick,cnt,g_GetDrawItemMask());
	if(cnt < 0)
		PostFind(cnt,pDraw);
	else
		ProcessInput(ptPick,pDraw);
	return;
}

void CCreatePlabar_Fg_Cone::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
 	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				g_SetDefaultChar(RECT_CEN,m_stDefault.GetBuffer());
				m_pt2nd = pt;
				m_iLBtnCount++;
				m_height = g_GetDefaultValue(RECT_ANG);
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_height);
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			g_SetDefaultValue(RECT_ANG,pt.x);
			m_bIsRulerFlag = false;
			Add(pt);
		}break;
	}
}

BOOL CCreatePlabar_Fg_Cone::SetInput(UINT nChar,LPCTSTR str)
{
	switch(m_iLBtnCount)
	{
	  case 0:
		{
			if(str != NULL)
			{
				if(IsNumeric_XY(str,m_BottomX,m_BottomY,FALSE))
						ProcessInput(CDPoint(m_BottomX,m_BottomY),NULL,TRUE);
					else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	  case 1:
		{
			if(str == NULL)
			{
				if(m_mode == UNFOLD_CONE)
				{
					SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&m_stDefault);
					ProcessInput(CDPoint(m_dia1st,m_dia2nd),NULL,true);
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			}
			else
			{
				if(IsNumeric_XY(str,m_dia1st,m_dia2nd,FALSE))
				{
					m_stDefault = str;
					ProcessInput(CDPoint(m_dia1st,m_dia2nd),NULL,TRUE);
				}
			}
		}break;
	  case 2:
		{
			if(str == NULL)
			{
				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_ADD_PROMPT,(PVOID)&m_strAng);
				ProcessInput(CDPoint(m_height,m_height),NULL,TRUE);
			}
			else if(IsNumeric(str,m_height,true))
			{
				m_strAng = str;
				ProcessInput(CDPoint(m_height,0),NULL,TRUE);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
	}
	return TRUE;
}

bool CCreatePlabar_Fg_Cone::Escape(int mode)
{
	bool rt;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		m_bIsRulerFlag = FALSE;
	}
	if(m_iLBtnCount >= 0)
	{
//		m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),COLOR_TEMP_PICK);
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		rt = true;
	}
	else
		rt = false;
	return rt;
}


//////////////////////////////////////////////////////////
////// 전개도 다각형
///////////////////////////////////////////////////////
CCreateUnFold_Fg_PolyGon::CCreateUnFold_Fg_PolyGon(void)
{
	Initial();
}

CCreateUnFold_Fg_PolyGon::CCreateUnFold_Fg_PolyGon(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	m_hdcView = pMainWnd->GetDC()->GetSafeHdc();
	InitSet();
	Initial();
//	::SendMessage(m_hwndView, WM_USER_MESSAGE_INFO, MSG_COMMAND,(LPARAM)&GetMessageStr(MSG_COMMAND,GetCreateMessage(0)));
}

CCreateUnFold_Fg_PolyGon::~CCreateUnFold_Fg_PolyGon(void)
{
	RemoveAllPoint();
	CString str= _T("**CCreateUnFold_Fg_PolyGon-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateUnFold_Fg_PolyGon::RemoveAllPoint()
{
	CDPoint * ptDel;
	int size = m_arrbtm.GetSize();
	for(int i =0; i < size; i++)
	{
		ptDel = (CDPoint*)m_arrbtm[i];
		delete ptDel;
	}
	m_arrbtm.RemoveAll();
	size = m_arrtop.GetSize();
	for(int i =0; i < size; i++)
	{
		ptDel = (CDPoint*)m_arrtop[i];
		delete ptDel;
	}
	m_arrtop.RemoveAll();
}

void CCreateUnFold_Fg_PolyGon::Initial()
{
	CString str= _T("**CCreateUnFold_Fg_PolyGon-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SetCreateMessage(0,IDS_MESSAGE_132);
	SetCreateMessage(1,IDS_MESSAGE_133);
	SetCreateMessage(2,IDS_MESSAGE_134);
	m_pPoly1st = m_pPoly2nd = NULL;
//		SetCommandWnd(m_pDArray->GetCommandHWND());
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
//	m_bRbutton_tool = TRUE;
}

void CCreateUnFold_Fg_PolyGon::SplitLineAndArc(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr)
{
	int no,nodec;
	double anguv,abu,lnginc,ang2,temp;
	CDPoint * ptAdd,*ptEnd,ptTemp;
	CLine * pLine;

	anguv = g_GetTolerance(((CArc*)pTop)->GetRadius(),0.5);
	abu = ((CArc*)pTop)->GetBetweenAng();
	abu /= anguv;
	nodec = no = int(abu) + 1;
	ang2 = ((CArc*)pTop)->GetBetweenAng() / no;
	lnginc =((CLine*)pbottom)->GetLength() / no;
	double angtop = 0.;
	double lngbtm = 0.;
	for(int i=0; i < no; i++)
	{
		angtop += ang2;
		lngbtm += lnginc;
		nodec--;
		ptTemp = ((CLine*)pbottom)->GetPointLength(lngbtm);
		ptAdd = new CDPoint(ptTemp);
		ptAdd->m_color = COL_LINEARC;
		ptAdd->m_rad = (double)nodec;
		m_arrbtm.Add(ptAdd);
		ptTemp = ((CArc*)pTop)->GetPointAngleInc(angtop,temp);
		ptEnd = new CDPoint(ptTemp);
		ptEnd->z = m_height;
		ptEnd->m_color = COL_ARCLINE;
		ptEnd->m_rad = (double)nodec;
		m_arrtop.Add(ptEnd);
	}
//평면도 상에 두점을 연결
	ptAdd->m_color = COL_END | COL_LINE;
	ptEnd->m_color = COL_END | COL_ARC;
	pLine = new CLine(*ptAdd,*ptEnd);
	pLine->SetColor(COLOR_RED);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
	pGrp->GetHead()->AddUndo(pLine);
}

void CCreateUnFold_Fg_PolyGon::SplitArcAndLine(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr)
{
	int no,nodec;
	double anguv,abu,lnginc,ang2,temp;
	CDPoint * ptAdd,*ptEnd,ptTemp;
	CLine * pLine;

	anguv = g_GetTolerance(((CArc*)pbottom)->GetRadius(),0.5);
	abu = ((CArc*)pbottom)->GetBetweenAng();
	abu /= anguv;
	nodec = no = int(abu) + 1;
	ang2 = ((CArc*)pbottom)->GetBetweenAng() / no;
	lnginc =((CLine*)pTop)->GetLength() / no;
	double angtop = 0.;
	double lngbtm = 0.;
	for(int i=0; i < no; i++)
	{
		angtop += ang2;
		lngbtm += lnginc;
		nodec--;
		ptTemp = ((CArc*)pbottom)->GetPointAngleInc(angtop,temp);
		ptEnd = new CDPoint(ptTemp);
		ptEnd->m_color = COL_ARCLINE;
		ptEnd->m_rad = (double)nodec;
		m_arrbtm.Add(ptEnd);
		ptTemp = ((CLine*)pTop)->GetPointLength(lngbtm);
		ptAdd = new CDPoint(ptTemp);
		ptAdd->z = m_height;
		ptAdd->m_color = COL_LINEARC;
		ptAdd->m_rad = (double)nodec;
		m_arrtop.Add(ptAdd);
	}
//평면도 상에 두점을 연결
	ptAdd->m_color = COL_END | COL_LINE;
	ptEnd->m_color = COL_END | COL_ARC;
	pLine = new CLine(*ptAdd,*ptEnd);
	pLine->SetColor(COLOR_RED);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
	pGrp->GetHead()->AddUndo(pLine);
}

void CCreateUnFold_Fg_PolyGon::SplitArcAndArc(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr)
{
	int no,nodec;
	double angxy,anguv,abx,abu,ang1,ang2,temp;
	angxy	= g_GetTolerance(((CArc*)pbottom)->GetRadius(),0.1);
	anguv = g_GetTolerance(((CArc*)pTop)->GetRadius(),0.1);
	abx = ((CArc*)pbottom)->GetBetweenAng();
	abx /= angxy;
	abu = ((CArc*)pTop)->GetBetweenAng();
	abu /= anguv;
	if(abx > abu)
		no = int(abx) + 1;
	else
		no = int(abu) + 1;
	nodec = no;
	ang1 = ((CArc*)pbottom)->GetBetweenAng() / no;
	ang2 = ((CArc*)pTop)->GetBetweenAng() / no;
	double angBtm = 0;
	double angtop = 0.;
	CDPoint * ptAdd,*ptEnd,ptTemp;
	for(int i=0; i < no; i++)
	{
		angBtm += ang1;
		angtop += ang2;   
		nodec--;
		ptTemp = ((CArc*)pbottom)->GetPointAngleInc(angBtm,temp);
		ptAdd = new CDPoint(ptTemp);
		ptAdd->m_color = COL_ARC;
		ptAdd->m_rad = (double)nodec;
		m_arrbtm.Add(ptAdd);
		ptTemp = ((CArc*)pTop)->GetPointAngleInc(angtop,temp);
		ptEnd = new CDPoint(ptTemp);
		ptEnd->z = m_height;
		ptEnd->m_color = COL_ARC;
		ptEnd->m_rad = (double)nodec;
		m_arrtop.Add(ptEnd);
	}
//평면도 상에 두점을 연결
	ptAdd->m_color = COL_END | COL_ARC;
	ptEnd->m_color = COL_END | COL_ARC;
//	pLine = new CLine(*ptAdd,*ptEnd);
//	pLine->SetColor(COLOR_RED);
//	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
//	pGrp->GetHead()->AddUndo(pLine);
}
void CCreateUnFold_Fg_PolyGon::Add(CDPoint ptCen)
{
//	pDraw = new CMyRect(m_pView,m_pt1st,m_pt2nd.x,m_pt2nd.y,ptang.x);
	int n1,n2;
	n1 = ((CPolyLine*)m_pPoly1st)->GetSize();
	n2 = ((CPolyLine*)m_pPoly2nd)->GetSize();
	if(n1 != n2)
	{
		return;
	}
	CLine * pLine;
	CDraw *p1st,*p2nd;
	CDPoint * ptAdd,* ptEnd;
	CDrawLinkProperty * pGrp;
	pGrp = m_pDArray->CreateCDrawLinkProperty();

	int i,j,node;
	ptAdd = new CDPoint(((CPolyLine*)m_pPoly1st)->GetAt(0)->GetPoint(TRUE));
	ptAdd->m_color = COL_BEGIN;
	ptAdd->m_rad = 0;
	m_arrbtm.Add(ptAdd);
	ptEnd = new CDPoint(((CPolyLine*)m_pPoly2nd)->GetAt(0)->GetPoint(TRUE));
	ptEnd->z = m_height;
	ptEnd->m_color = COL_BEGIN;
	ptEnd->m_rad = 0;
	m_arrtop.Add(ptEnd);
	pLine = new CLine(*ptAdd,*ptEnd);
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
	pGrp->GetHead()->AddUndo(pLine);
	for(i=0;i<n1;i++)
	{
		p1st =  ((CPolyLine*)m_pPoly1st)->GetAt(i);
		p2nd =  ((CPolyLine*)m_pPoly2nd)->GetAt(i);
		if(p1st->GetShapeType() == p2nd->GetShapeType())
		{
			if(p1st->GetShapeType() == ENT_LINE)
			{
				ptAdd = new CDPoint(((CPolyLine*)m_pPoly1st)->GetAt(i)->GetPoint(FALSE));
				ptAdd->m_color = COL_END | COL_LINE;
				ptAdd->m_rad = 0;
				m_arrbtm.Add(ptAdd);
				ptEnd = new CDPoint(((CPolyLine*)m_pPoly2nd)->GetAt(i)->GetPoint(FALSE));
				ptEnd->z = m_height;
				ptEnd->m_rad = 0;
				ptEnd->m_color = COL_END | COL_LINE;
				m_arrtop.Add(ptEnd);
//평면도 상에 두점을 연결
//				pLine = new CLine(*ptAdd,*ptEnd);
//				m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
				pGrp->GetHead()->AddUndo(pLine);
			}
			else
			{
				SplitArcAndArc(pGrp,((CPolyLine*)m_pPoly1st)->GetAt(i),((CPolyLine*)m_pPoly2nd)->GetAt(i),NULL);
			}
		}
		else
		{
			if(p1st->GetShapeType() == ENT_LINE)
				SplitLineAndArc(pGrp,((CPolyLine*)m_pPoly1st)->GetAt(i),((CPolyLine*)m_pPoly2nd)->GetAt(i),NULL);
			else
				SplitArcAndLine(pGrp,((CPolyLine*)m_pPoly1st)->GetAt(i),((CPolyLine*)m_pPoly2nd)->GetAt(i),NULL);
		}
	}
	CDPoint * ptStart,* ptEle,ptTemp;
	double mx,my,mz,ang;
	CMatrix44 * pMat;
	pMat = new CMatrix44();
	pMat->identity();
	ptStart = (CDPoint*)m_arrbtm[0];
	ptEnd = (CDPoint*)m_arrtop[0];
	ang = ptStart->Angle(*ptEnd);
	pMat->accumRotateX(-(PI/2));
	pMat->accumRotateZ(-ang);
	pMat->accumTranslate(-ptStart->x,-ptStart->y,-ptStart->z);
	int size = m_arrbtm.GetSize();
//X축으로 -90도 회전 시킨다
	for(i=0; i < size; i++)
	{
		ptEle = (CDPoint*)m_arrbtm[i];
		*ptEle = pMat->operator*(*ptEle);
		ptEle = (CDPoint*)m_arrtop[i];
		*ptEle = pMat->operator*(*ptEle);
//		memcpy(ptEle,&ptTemp,sizeof(CDPoint));
	}

	for(i=0; i < size-1;)
	{
		pMat->identity();
		mx = ((CDPoint*)m_arrbtm[i])->x;
		my = ((CDPoint*)m_arrbtm[i])->y;
		mz = ((CDPoint*)m_arrbtm[i])->z;
// 0번째의 위치만큼 이동한후 0,1의 각도만큼
		ang = ((CDPoint*)m_arrbtm[i])->Angle(*(CDPoint*)m_arrtop[i]);
		pMat->accumRotateZ(PI/2);
		pMat->accumRotateZ(-ang);
		pMat->accumTranslate(-mx,-my,-mz);
		node = i;
		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}
		double angxz; // xz평면 각도
		angxz = g_vector(((CDPoint*)m_arrbtm[node])->x,((CDPoint*)m_arrbtm[node])->z,((CDPoint*)m_arrbtm[node+1])->x,((CDPoint*)m_arrbtm[node+1])->z);

		pMat->identity();
		pMat->accumTranslate(mx,my,mz);
		pMat->accumRotateZ(ang);
		pMat->accumRotateZ(-PI/2);
		pMat->accumRotateY(angxz);
		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}

		i++;
		mx = ((CDPoint*)m_arrbtm[i])->x;
		my = ((CDPoint*)m_arrbtm[i])->y;
		mz = ((CDPoint*)m_arrbtm[i])->z;
// 삼각형 2번째에서 첫번째 각도
		ang = ((CDPoint*)m_arrbtm[i])->Angle(*(CDPoint*)m_arrtop[i-1]);
		pMat->identity();
		pMat->accumRotateZ(PI/2);
		pMat->accumRotateZ(-ang);
		pMat->accumTranslate(-mx,-my,-mz);
		node = i;

		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}

		angxz = g_vector(((CDPoint*)m_arrbtm[node])->x,((CDPoint*)m_arrbtm[node])->z,((CDPoint*)m_arrtop[node])->x,((CDPoint*)m_arrtop[node])->z);
		pMat->identity();
		pMat->accumTranslate(mx,my,mz);
		pMat->accumRotateZ(ang);
		pMat->accumRotateZ(-(PI/2));
		pMat->accumRotateY(angxz);
		for(j=node; j < size; j++)
		{
			ptEle = (CDPoint*)m_arrbtm[j];
			*ptEle = pMat->operator*(*ptEle);
			ptEle = (CDPoint*)m_arrtop[j];
			*ptEle = pMat->operator*(*ptEle);
		}
	}// 변환 행렬(for)
///////////////////
	Join_Unfold(pGrp,&m_arrbtm);
	Join_Unfold(pGrp,&m_arrtop);
///// 마지막 연결
//	Join_Unfold_Bottom_Top(pGrp,&m_arrbtm,&m_arrtop);
/////////////////////////////////
	m_pDArray->m_pUndo->SaveUndoGroup(pGrp);
	RemoveAllPoint();
	delete pMat;
}

void CCreateUnFold_Fg_PolyGon::Join_Unfold_Bottom_Top(CDrawLinkProperty * pGrp,CPtrArray * pBottom,CPtrArray * pTop)
{
	CLine * pLine;
	int size = pBottom->GetSize();
	CDPoint *ptStart,*ptEnd;
	for(int j=0; j < size; j++)
	{
		ptStart = ((CDPoint*)pBottom->GetAt(j));
		if(ptStart->m_rad == 0)
		{
			ptEnd = ((CDPoint*)pTop->GetAt(j));
			pLine = new CLine(0,1,*ptStart,*ptEnd);
			pLine->SetColor(COLOR_GREEN);
			m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
			pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
			pGrp->GetHead()->AddUndo(pLine);
		}
	}
}
void CCreateUnFold_Fg_PolyGon::Join_Unfold(CDrawLinkProperty * pGrp,CPtrArray * pArr)
{
	CLine * pLine;
	int size = pArr->GetSize();
	bool bFirst = true;
	CDPoint *pt1st,*pt2nd,*pt3rd,*ptStart,*ptEnd;
	for(int j=0; j < (size-1); j++)
	{
		ptStart = ((CDPoint*)pArr->GetAt(j));
		ptEnd = ((CDPoint*)pArr->GetAt(j+1));
/*
		if(((ptStart->m_color & (COL_BEGIN | COL_END)) > 0) && ((j & 1) == 0))
		{//시작과 끝점 연결
			ptJoin = ((CDPoint*)m_arr[j+1]);
			pLine = new CLine(0,1,*ptStart,*ptJoin);
			pLine->SetColor(COLOR_GREEN);
			m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
			pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
			pGrp->GetHead()->AddUndo(pLine);
		}
*/
		if((ptStart->m_rad > 1) && (bFirst == true))
		{
			bFirst = false;
			int nMid = (int)(ptStart->m_rad / 2);
			pt1st = ((CDPoint*)pArr->GetAt(j-1));
			pt2nd = ((CDPoint*)pArr->GetAt(j+nMid));
			pt3rd = ((CDPoint*)pArr->GetAt((int)(ptStart->m_rad + j)));
		}
		else if((ptStart->m_rad == 0) && (bFirst == false))
		{
			bFirst = true;
/*
			switch(pt2nd->m_color)
			{
				case COL_LINE:
				case COL_LINEARC:
				{
					pLine = new CLine(1,m_pView->layer,*pt1st,*pt3rd);
					m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
					pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
					pGrp->GetHead()->AddUndo(pLine);
				}break;
				case COL_ARC:
				case COL_ARCLINE:
				{
					CDPoint ptCen;
					double rad;
					GetCenptRad(*pt1st,*pt2nd,*pt3rd,ptCen,rad);
					pArc = new CArc(1,m_pView->layer,ptCen,rad,*pt1st,*pt3rd);
					rad = pArc->GetBetweenAng();
					if(rad > PI)
						pArc->ReverseDir();
					m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pArc);
					pArc->glPlotEntity(m_hdcView,m_hglrc,m_pView,pArc->GetColorRGB());
					pGrp->GetHead()->AddUndo(pArc);
				}break;
				default:break;
			}
*/
		}

		pLine = new CLine(m_pView->color,m_pView->layer,*ptStart,*ptEnd);
		m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
		pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
		pGrp->GetHead()->AddUndo(pLine);
	}
}

void CCreateUnFold_Fg_PolyGon::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	m_ptLastCursor = point;
}

void CCreateUnFold_Fg_PolyGon::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw;
	pDraw =	FindItem(FIND_NEAR,pt,ptPick,cnt,MY_POLYLINE);
	if(pDraw)
	{
		if(m_iLBtnCount == 0)
		{
			m_pPoly1st = pDraw;
			pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else if(m_iLBtnCount == 1)
		{
			m_pPoly2nd = pDraw;
			pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}
	}
	return;
}

BOOL CCreateUnFold_Fg_PolyGon::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	if(m_iLBtnCount == 2)
	{
		if(IsNumeric(str,m_height))
		{
			Add(CDPoint(0,0));
			m_strAng = str;
			m_iLBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	return TRUE;
}

bool CCreateUnFold_Fg_PolyGon::Escape(int mode)
{
	bool rt;
	if(mode == RT_ESC)
	{
		m_iLBtnCount--;
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		m_bIsRulerFlag = FALSE;
	}
	if(m_iLBtnCount >= 0)
	{
//		m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),COLOR_TEMP_PICK);
		if(m_iLBtnCount >= 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		rt = true;
	}
	else
		rt = false;
	return rt;
}
