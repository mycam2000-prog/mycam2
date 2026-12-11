#include "StdAfx.h"

#include "..\mydraw\global_draw.h"
#include "..\mydraw\circle.h"
#include "..\mydraw\Arc.h"
#include "CreateArc.h"

#include "resource.h"
CCreateArc::CCreateArc(void)
{
	CString str = _T("**CCreateArc-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	Initial();
	m_rad = 0.;
}

CCreateArc::CCreateArc(int type)
{
	CString str = _T("**CCreateArc-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSet();
	SetType(type);
	Initial();
	m_rad = 0.;
}

CCreateArc::CCreateArc(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int type)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	SetType(type);
	FindThreadStart();
	Initial();
	m_rad = 0.;
}

void CCreateArc::Initial()
{
//	m_bRbutton_tool = TRUE;
	if(GetMode() == ARC_CEN)
	{
		CString str = _T("**Arc - Center Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_2);
		SetCreateMessage(1,IDS_MESSAGE_4);
		SetCreateMessage(2,IDS_MESSAGE_0);
		SetCreateMessage(3,IDS_MESSAGE_1);
	}
	else if(GetMode() == ARC_3P)
	{
		m_bdirccw = true;
		CString str = _T("**Arc - 3points - Start");
		SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
		SetCreateMessage(0,IDS_MESSAGE_0);
		SetCreateMessage(1,IDS_MESSAGE_1);
		SetCreateMessage(2,IDS_MESSAGE_62);
	}
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
//	if(m_hMod)
//	{
//		_dist =(lpfnprocdist)GetProcAddress(m_hMod,"Dist");
//	}
}



CCreateArc::~CCreateArc(void)
{
	CString str = _T("**CCreateArc-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

bool CCreateArc::ReDraw(int mode)
{
	bool rt=false;
	if((m_mode == ARC_CEN) && (m_iLBtnCount == 3))
	{
		DrawRuler(m_pt1st,m_pt2nd,m_pt3rd,TRUE);
		rt = true;
	}
	else if((m_mode == ARC_3P) && (m_iLBtnCount == 2))
	{
		CDPoint ptCen;
		GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,ptCen,m_rad);
		DrawRuler(ptCen,m_pt1st,m_pt3rd,TRUE);
		rt = true;
	}
	return rt;
}

bool CCreateArc::Escape(int mode)
{
	bool rt=true;
	switch(mode)
	{
		case RT_WHILL:
		{
			if((m_mode == ARC_CEN) && (m_iLBtnCount == 3))
			{
				DrawRuler(m_pt1st,m_pt2nd,m_pt3rd,TRUE);
			}
			else if((m_mode == ARC_3P) && (m_iLBtnCount == 2))
			{
				CDPoint ptCen;
				GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,ptCen,m_rad);
				DrawRuler(ptCen,m_pt1st,m_pt3rd,TRUE);
			}
		}break;
		case RT_ESC:
		{
			if((m_mode == ARC_3P) && (m_iLBtnCount == 2))
			{
				CDPoint ptCen;
				GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,ptCen,m_rad);
				DrawRuler(ptCen,m_pt1st,m_pt3rd,TRUE);
				rt = false;
			}
			else if(m_iLBtnCount > 0)
			{
				DrawRuler(m_pt1st,m_pt2nd,m_pt3rd,TRUE);
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				rt = false;
		}break;
		case RT_ZOOM_ESC:
		{
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
	return rt;
}



void CCreateArc::Add()
{
	CDraw * arc;
	if(GetMode() == ARC_3P)
	{
		arc = new CArc(m_pView,m_ptCen,m_rad,m_angStart,m_angEnd);
		if(arc->IsPtOn(m_pt2nd) == FALSE)
		{
			((CArc*)arc)->ReverseDir();
		}
		if(arc->GetDir() == DIR_CW)
		{
			arc->SwapData();
		}

		arc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,arc->GetColorRGB());
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(arc);
		m_pDArray->m_pUndo->SaveUndo(arc);
		return;
	}
	if(m_rad > ZERO)
	{
		arc = new CArc(m_pView,m_ptCen,m_rad,m_angStart,m_angEnd);
		arc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,arc->GetColorRGB());
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(arc);
		m_pDArray->m_pUndo->SaveUndo(arc);
		m_rad = 0.;
	}
	m_pFind1st = NULL;
	m_iLBtnCount = 0;
}


void CCreateArc::SetType(int type)
{
	m_mode = type;
	switch(m_mode)
	{
		case ARC_CEN:m_bIsRulerFlag = true;break;
		case ARC_3P:m_bIsRulerFlag = false;break;
	}

}
void CCreateArc::DrawRuler(CDPoint ptCnt, CDPoint ptS, CDPoint ptE, BOOL reset)
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
//  glDrawBuffer(GL_FRONT);
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
//	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

//	glPopMatrix();
//	glMatrixMode(GL_PROJECTION);
//	glPopMatrix();

	glColor3ub(128, 128, 128);

		static CDPoint lastptS(ptS);
		static CDPoint lastCp(ptCnt);
		static CDPoint lastptE(ptE);
		if(reset) 
		{
			lastptS = ptS;
			lastptE = ptE;
			lastCp = ptCnt;
		}
		double rad,angS,angE,angM;
		rad = g_dist(lastCp.x,lastCp.y,lastptS.x,lastptS.y);
		angS = g_vector(lastCp.x,lastCp.y,lastptS.x,lastptS.y);
		angE = g_vector(lastCp.x,lastCp.y,lastptE.x,lastptE.y);
		angM = g_vector(lastCp.x,lastCp.y,m_pt2nd.x,m_pt2nd.y);
		CArc arc(lastCp,rad,angS,angE);
		if(arc.IsPtOn(m_pt2nd) == TRUE)
//		if(angE >= angM)
			DrawArc03Screen(lastCp,rad,angS,angE,RGB(192,192,192));
		else
			DrawArc03Screen(lastCp,rad,angE,angS,RGB(192,192,192));
//			DrawArc03Screen(lastCp,rad,angS,angE,RGB(192,192,192));
		if(!reset)
		{
			rad = g_dist(ptCnt.x,ptCnt.y,ptS.x,ptS.y);
			angS = g_vector(ptCnt.x,ptCnt.y,ptS.x,ptS.y);
			angE = g_vector(ptCnt.x,ptCnt.y,ptE.x,ptE.y);
			angM = g_vector(ptCnt.x,ptCnt.y,m_pt2nd.x,m_pt2nd.y);
			GetBetweenAng(angS,angM,angE);
		CArc arc(ptCnt,rad,angS,angE);
		if(arc.IsPtOn(m_pt2nd) == TRUE)
//			if(angE >= angM)
			{
				DrawArc03Screen(ptCnt,rad,angS,angE,RGB(192,192,192));
				m_bdirccw = true;
			}
			else
			{
				DrawArc03Screen(ptCnt,rad,angE,angS,RGB(192,192,192));
				m_bdirccw = false;
			}
//			DrawArc03Screen(ptCnt,rad,angS,angE,RGB(192,192,192));
		}
	glFlush();

	// restore all the drawing modes
//	glPopAttrib();
	glDrawBuffer(GL_BACK);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
	lastptS = ptS;
	lastptE = ptE;
	lastCp = ptCnt;
}

double CCreateArc::GetBetweenAng(double sa,double ea,double ang2)
{
	double ang;
	ang = ea - ang2;
//	if(ang < 0.)
//		ang = ang + PI + PI;
TRACE(_T("CCreateArc::GetBetweenAng %0.3f\n"),ang);
	return ang;
}

void CCreateArc::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if((m_mode == ARC_CEN) && (m_iLBtnCount == 3))
	{
		m_pt3rd = point;
		m_pt3rd = m_pt3rd.Screen2Real(m_pView);
		DrawRuler(m_pt1st,m_pt2nd,m_pt3rd);
	}
	else if((m_mode == ARC_3P) && (m_iLBtnCount == 2))
	{
		CDPoint ptCen;
		m_pt3rd = point;
		m_pt3rd = m_pt3rd.Screen2Real(m_pView);
		GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,ptCen,m_rad);
		DrawRuler(ptCen,m_pt1st,m_pt3rd);
	}
	m_ptLastCursor = point;
}

BOOL CCreateArc::SetInput(UINT nChar,LPCTSTR str)
{
//	if(str.IsEmpty()) return FALSE;
	double x,y;
 	if((m_iLBtnCount == 1) && (GetMode() == ARC_CEN))
	{
		if(str == NULL)
			ProcessInput(CDPoint(m_rad,m_rad),NULL,TRUE);
		else if(IsNumeric(str,x,true))
		{
			ProcessInput(CDPoint(x,x),NULL,TRUE);
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
 	else if((m_iLBtnCount == 2) && (GetMode() == ARC_3P))
	{
		double rad;
		if(str == NULL) return FALSE;
		if(IsNumeric(str,rad,TRUE))
		{
			int no;
			MyPoint p1,p2;
			p1.x = m_pt1st.x;
			p1.y = m_pt1st.y;
			p1.z = m_pt1st.z;

			p2.x = m_pt2nd.x;
			p2.y = m_pt2nd.y;
			p2.z = m_pt2nd.z;
			no = g_Int_C2C(p1,rad,p2,rad,p1,p2);
			if(no > 0)
			{
				GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,m_ptCen,m_rad);
				DrawRuler(m_ptCen,m_pt1st,m_pt3rd,TRUE);
				m_rad = rad;
				m_ptCen.x = p1.x;
				m_ptCen.y = p1.y;
				m_ptCen.z = p1.z;
				m_angStart = m_ptCen.Angle(m_pt1st);
				m_angEnd = m_ptCen.Angle(m_pt2nd);
				Add();
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_TOOSHORT);
			}
		}
		else if(IsNumeric_XY(str,x,y,TRUE))
		{
				ProcessInput(CDPoint(x,y),NULL,TRUE);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
		{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}
	}
	else
	{
		if(str == NULL) return FALSE;
		if(IsNumeric_XY(str,x,y,TRUE))
		{
				ProcessInput(CDPoint(x,y),NULL,TRUE);
		}
	}
	return TRUE;
}

void CCreateArc::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 1)
				SetInput(NULL,NULL);
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

void CCreateArc::ProcessCenRad(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	int oldBtnCount;
	oldBtnCount = m_iLBtnCount;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_iLBtnCount++;
			m_pt1st = pt;
			m_ptScreen1st = m_pt1st.Real2Screen(m_pView);
			m_pt1st.PlotEntity(m_pView,GetViewHDC(),RGB(255,0,0));
			m_rad = g_GetDefaultValue(ARC_RAD);
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(1),(PVOID)&m_rad);
		}break;
		case 1:
		{
			if(bKeyIn)
			{
				m_rad = pt.x;
			}
			else
			{
				m_pt2nd = pt;
				m_rad = m_pt1st.Length(m_pt2nd);
				m_ptScreen2nd = m_pt2nd.Real2Screen(m_pView);
				m_iLBtnCount++;
				DrawRuler(m_pt1st,m_pt2nd,m_ptScreen2nd,TRUE);
				m_pt2nd.PlotEntity(m_pView,GetViewHDC(),RGB(255,0,0));
			}
			if(m_rad > 0)
			{
				m_iLBtnCount++;
				g_SetDefaultValue(ARC_RAD,m_rad);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 2:
		{
			m_pt2nd = pt;
			double ang = m_pt1st.Angle(m_pt2nd);
			m_pt2nd = m_pt1st.Rotate(ang,m_rad);
			m_ptScreen2nd = m_pt2nd.Real2Screen(m_pView);
			m_pt2nd.PlotEntity(m_pView,GetViewHDC(),RGB(255,0,0));
			DrawRuler(m_pt1st,m_pt2nd,m_ptScreen2nd,TRUE);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 3:
		{
			m_pt3rd = pt;
			DrawRuler(m_pt1st,m_pt2nd,m_pt3rd,TRUE);
			m_angStart = m_pt1st.Angle(m_pt2nd);
			m_angEnd = m_pt1st.Angle(m_pt3rd);
			m_ptCen = m_pt1st;
			Add();
			m_rad = 0;
			m_iLBtnCount = oldBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}

void CCreateArc::ProcessPPP(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	int oldBtnCount;
	oldBtnCount = m_iLBtnCount;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_iLBtnCount++;
			m_pt1st = pt;
//			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 1:
		{
			m_pt2nd = pt;
//			m_pt2nd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			m_iLBtnCount++;
			CDPoint ptCen;
			GetCenptRad(m_pt1st,m_pt2nd,m_pt2nd,ptCen,m_rad);
			DrawRuler(ptCen,m_pt1st,m_pt2nd,TRUE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
		case 2:
		{
	//		DrawRuler(ptCen,m_pt1st,m_pt2nd,TRUE);
			m_pt3rd = pt;
//			m_pt3rd.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
			GetCenptRad(m_pt1st,m_pt2nd,m_pt3rd,m_ptCen,m_rad);
			m_angStart = m_ptCen.Angle(m_pt1st);
			m_angEnd = m_ptCen.Angle(m_pt3rd);
			CDPoint pttmp,ptcen;
			pttmp = m_ptLastCursor;
			pttmp = pttmp.Screen2Real(m_pView);
			GetCenptRad(m_pt1st,m_pt2nd,pttmp,ptcen,m_rad);


			DrawRuler(ptcen,m_pt1st,pttmp,TRUE);
			Add();
#ifdef _DEBUG
			pttmp.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
#endif
			m_rad = 0;
			m_iLBtnCount = oldBtnCount = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}break;
	}
}

void CCreateArc::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDPoint ptPick;
	CDraw*  pEnt = NULL;
	PICK_RESULT rt;
	rt = AcquirePoint(nFlags, point, ptPick, &pEnt, FALSE, MK_CONTROL);
	if(rt == PICK_OK)			// PENDING/MULTI/FAIL -> 상태 유지
		ProcessInput(ptPick,NULL);

	m_ArrSnap.RemoveAll();
	m_ptCurrentCursor = point;
}

void CCreateArc::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	if(m_mode == ARC_CEN)
		ProcessCenRad(pt,pDraw,bKeyIn);
	else if(m_mode == ARC_3P)
		ProcessPPP(pt,pDraw,bKeyIn);
}


////////////////////////////////////////////////////////////////
//두점을 접하며 반지름을 알때 
// 선택요소 = 원,선,점
//////////////////////////////////////////////////////////////
CCreateArc_TanTanRad::CCreateArc_TanTanRad(void)
{
	CString str = _T("**CCreateArc_TanTanRad-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pDArray = NULL;
//	Initial(TRUE);
	m_rad = 0.;
}

CCreateArc_TanTanRad::CCreateArc_TanTanRad(int type)
{
	CString str = _T("**CCreateArc_TanTanRad-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSet();
	Initial(TRUE);
}

CCreateArc_TanTanRad::CCreateArc_TanTanRad(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int type)
{
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	InitSet();
	SetType(type);
	Initial(TRUE);
}

CCreateArc_TanTanRad::~CCreateArc_TanTanRad(void)
{
//	DrawTemp(TRUE);
	CString str = _T("**CCreateArc_TanTanRad-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateArc_TanTanRad::Initial(BOOL bAll)
{
	Clear();
	m_iMax = m_ii = 0;
	m_iLBtnCount = 1;

	CString str = _T("**CCreateArc_TanTanRad-Start");
 	SetCreateMessage(0,IDS_MESSAGE_4);
	SetCreateMessage(1,IDS_MESSAGE_171);
	SetCreateMessage(2,IDS_MESSAGE_172);
		
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	SetCreateMessage(3,IDS_MESSAGE_159);
	m_rad = g_GetDefaultValue(ARC_RAD_TAN);
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_rad);
}

void CCreateArc_TanTanRad::DrawTemp(BOOL reset)
{
	if(m_iMax == 0) return;
	static CArc cir;
	static CDPoint pt;
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
	glPushMatrix();
  glDrawBuffer(GL_FRONT_AND_BACK);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_COPY);
	m_pt1st.Display(m_pView,COLOR_TEMP_PICK,LINETYPE_CONTINUOS);
	glLogicOp(GL_XOR);
	cir.SetOriginPoint(m_centers[m_ii].ptCen);
	cir.SetRadius(m_rad);
	cir.SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
	cir.DisplaySub(m_pView,RGB(128,128,128),LINETYPE_CONTINUOS);
	if(!reset)
	{
		m_ii = CIRCULATE_0(m_ii,m_iMax);
		cir.SetOriginPoint(m_centers[m_ii].ptCen);
		cir.SetRadius(m_rad);
		cir.SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
		cir.DisplaySub(m_pView,RGB(128,128,128),LINETYPE_CONTINUOS);
	}
	glFlush();

	glDrawBuffer(GL_BACK);
	glLogicOp(GL_COPY);
	glDisable(GL_COLOR_LOGIC_OP);
	glPopMatrix();

	wglMakeCurrent(hDC, hglRC);
	g_LeaveGLFront();
}

bool CCreateArc_TanTanRad::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount == 3)
	{
		DrawTemp(TRUE);
		rt = true;
	}
	return rt;
}

bool CCreateArc_TanTanRad::Escape(int mode)
{
	bool rt;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount == 1)
		{
			m_rad = g_GetDefaultValue(ARC_RAD_TAN);
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(0),(PVOID)&m_rad);
		}
		else if(m_iLBtnCount == 2)
		{
			if(m_pFind1st)
			{
				SetSelectThread(NULL);
				m_pFind1st->SetSelected(FALSE);
				m_pFind1st = NULL;
			}
		}
		else if(m_iLBtnCount == 3)
		{
			if(m_pFind1st)
			{
				SetSelectThread(NULL);
				m_pFind2nd->SetSelected(FALSE);
				m_pFind2nd = NULL;
			}
			if(m_iMax > 0)
			{
				DrawTemp(TRUE);
			}
		}
		m_iLBtnCount--;
		if(m_iLBtnCount > 0)
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));

		m_bIsRulerFlag = FALSE;
	}
	else if(mode == RT_ZOOM_ESC)
	{
		if(m_iLBtnCount >= 0)
		{
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
	}

	if(m_iLBtnCount >= 0)
		rt = true;
	else
		rt = false;
	return rt;
}



void CCreateArc_TanTanRad::Add()
{
	CArc * pArc;
	pArc = new CArc();
	pArc->SetOriginPoint(m_centers[m_ii].ptCen);
	pArc->SetRadius(m_rad);
	pArc->SetAngle(m_centers[m_ii].sa,m_centers[m_ii].ea);
	pArc->SetDir(DIR_CCW);
	pArc->SetColor(m_pView->color);
	pArc->SetLayer(m_pView->layer);
	pArc->SetRect();
	pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
	m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);
	m_pDArray->m_pUndo->SaveUndo(pArc);
	m_iLBtnCount = 1;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	m_iMax = m_ii = 0;
	Clear();
	m_iLBtnCount = 0;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	Clear();
	Initial(FALSE);
}


void CCreateArc_TanTanRad::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

BOOL CCreateArc_TanTanRad::SetInput(UINT nChar,LPCTSTR str)
{
 	if(m_iLBtnCount == 0)
	{
		m_rad = 0;
		if(str == NULL) 
		{
			m_rad = g_GetDefaultValue(ARC_RAD_TAN);
		}
		else if(IsNumeric(str,m_rad,TRUE))
		{
			g_SetDefaultValue(ARC_RAD_TAN,m_rad);
		}
		if(m_rad > 0)
		{
			FindThreadStart(MY_ARC|MY_CIRCLE);
			g_SetSnapMode(FALSE);
			m_iLBtnCount++;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_LARGEZERO);
	}
	else
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	}
	return TRUE;
}

void CCreateArc_TanTanRad::GetAngleTan_Tan(double rad,CDraw * p1st,CDraw * p2nd,std::vector<CDPoint>& centers)
{
	m_iMax = centers.size();
	if(m_iMax == 0)
	{
		m_iLBtnCount = 0;
		ThreadSuspend();
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
	}
	ARC_CEN_2A arc;
	double sa,ea,lng;
	ArcInfo info;
	m_centers.clear();
	CCircle c1;
	int no;
	CDPoint ptc1,ptc2;
	for(int i=0; i < m_iMax; i++)
	{
		memset(&arc,0,sizeof(ARC_CEN_2A));
		arc.ptCen = centers[i];
		c1.SetOriginPoint(arc.ptCen);
		c1.SetRadius(rad);
		ptc1 = c1.Intersect(p1st,m_pt1st,no,lng);
		ptc2 = c1.Intersect(p2nd,m_pt2nd,no,lng);
#ifdef _DEBUG
//		c1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,255,0));
//		ptc1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
//		ptc2.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
#endif
		sa = centers[i].Angle(ptc1);
		ea = centers[i].Angle(ptc2);
		arc.sa = sa;
		arc.ea = ea;
		info = GetShorterArc(centers[i],m_rad,sa,ea);
		arc.dir = TRUE;
		if(info.ccw == FALSE)
		{

			arc.sa = ea;
			arc.ea = sa;
		}
		m_centers.push_back(arc);
	}
}

void CCreateArc_TanTanRad::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int snap = FIND_NEAR;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 1:
		{
			m_pFind1st =	GetThreadFind(m_pt1st);
			if(m_pFind1st)
			{
				m_pFind1st->SetSelected(FALSE);
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 2:
		{
			m_pFind2nd =	GetThreadFind(m_pt2nd);
			if(m_pFind2nd)
			{
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				std::vector<CDPoint> centers;
				centers.clear();
				Calculate2Tangent(m_rad,m_pFind1st,m_pFind2nd,m_pt1st,m_pt2nd,centers);
				if(centers.size() == 0)
				{
					SendMessageCommand(MSG_ERROR,IDS_ERR_RAD_SMALL);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_rad);
				}
				else
				{
					GetAngleTan_Tan(m_rad,m_pFind1st,m_pFind2nd,centers);
					DrawTemp(TRUE);
				}
			}
		}break;
		case 3:
		{
			Add();
		}break;
	}
}

ComboType CCreateArc_TanTanRad::GetCombo(const TanElem& a, const TanElem& b)
{
    // 순서 무관하게 판별하려고 두 타입을 정렬해서 본다
    int t0 = a.type, t1 = b.type;
    if (t0 > t1) 
		{
			int tmp = t0; t0 = t1; t1 = tmp; 
			CDPoint pttmp;
			pttmp = m_pt1st;
			m_pt1st = m_pt2nd;
			m_pt2nd = pttmp;
		}  // t0 <= t1

    if (t0 == TAN_POINT  && t1 == TAN_POINT)  return COMBO_PP;
    if (t0 == TAN_POINT  && t1 == TAN_LINE)   return COMBO_PL;
    if (t0 == TAN_POINT  && t1 == TAN_CIRCLE) return COMBO_PC;
    if (t0 == TAN_LINE   && t1 == TAN_LINE)   return COMBO_LL;
    if (t0 == TAN_LINE   && t1 == TAN_CIRCLE) return COMBO_LC;
    if (t0 == TAN_CIRCLE && t1 == TAN_CIRCLE) return COMBO_CC;
    return COMBO_UNKNOWN;
}


void CCreateArc_TanTanRad::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 0)
				SetInput(NULL,NULL);
			else if(m_iLBtnCount == 3)
			{
//				m_ii = CIRCULATE_0(m_ii,m_iMax);
				DrawTemp();
			}
			else
		 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}


void CCreateArc_TanTanRad::Calculate2Tangent(double rad,CDraw * p1st,CDraw * p2nd,CDPoint pt1st,CDPoint pt2nd,std::vector<CDPoint>& centers)
{
	TanElem E0,E1;
	if(p1st == NULL)
		E0 = TanElem::Point(pt1st);
	else
	{
		switch(p1st->GetShapeType())
		{
			case ENT_POINT:
				E0 = TanElem::Point(p1st->GetPoint());break;
			case ENT_LINE:
				E0 = TanElem::Line(p1st->GetPoint(),p1st->GetPoint(FALSE));break;
			case ENT_ARC:
			case ENT_CIRCLE:
				E0 = TanElem::Circle(p1st->GetOriginPoint(),p1st->GetRadius());break;
		}
	}
	if(p2nd == NULL)
		E1 = TanElem::Point(pt2nd);
	else
	{
		switch(p2nd->GetShapeType())
		{
			case ENT_POINT:
				E1 = TanElem::Point(p2nd->GetPoint());break;
			case ENT_LINE:
				E1 = TanElem::Line(p2nd->GetPoint(),p2nd->GetPoint(FALSE));break;
			case ENT_ARC:
			case ENT_CIRCLE:
				E1 = TanElem::Circle(p2nd->GetOriginPoint(),p2nd->GetRadius());break;
		}
	}
	GetCombo(E0, E1);
	SolveCenterTwoElemRadiusSorted(E0,E1,rad,pt1st,pt2nd,centers);

/*	switch (GetCombo(E0, E1)) 
	{
		case COMBO_PP:
						SolveCenterTwoElemRadiusSorted(E0,E1,m_rad,m_pt2nd,m_pt1st,m_centers);break;
		case COMBO_PL:
						SolveCenterTwoElemRadiusSorted(TanElem::Point(m_pFind1st->GetPoint()),
											 TanElem::Line(m_pFind2nd->GetPoint(),m_pFind2nd->GetPoint(FALSE)),
											 m_rad,m_pt2nd,m_pt1st,m_centers);break;
		case COMBO_LL:
						SolveCenterTwoElemRadiusSorted(E0,E1,m_rad,m_pt2nd,m_pt1st,m_centers);break;
		case COMBO_LC:
			SolveCenterTwoElemRadiusSorted(TanElem::Line(m_pFind1st->GetPoint(),m_pFind1st->GetPoint(FALSE)),
															 TanElem::Circle(m_pFind2nd->GetPoint(),m_pFind2nd->GetRadius()),
															 m_rad,m_pt1st,m_pt2nd,m_centers);break;
		case COMBO_CC:
						SolveCenterTwoElemRadiusSorted(TanElem::Circle(m_pFind1st->GetPoint(),m_pFind1st->GetRadius()),
											 TanElem::Circle(m_pFind2nd->GetPoint(),m_pFind2nd->GetRadius()),
											 m_rad,m_pt1st,m_pt2nd,m_centers);break;
	}
*/
}
