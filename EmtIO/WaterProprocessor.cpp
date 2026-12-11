#include "StdAfx.h"
#include "WaterProprocessor.h"
#include "Resource.h"

#include "arrangdlg.h"
#include "../mydraw/polyline.h"
#include "global.h"
#define LNG_ATTACH 70.

CWaterProprocessor::CWaterProprocessor(void)
{
}
CWaterProprocessor::CWaterProprocessor(CWnd * pMainWnd,CDrawLinkArray * pArr,BOOL bLoadDlg)
{
	m_pMainWnd = pMainWnd;
	m_bLoadDlg = bLoadDlg;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pDArray->ClearAllFlag();
	m_pChoiceGrp = NULL;
	m_pSelArrange = NULL;
	m_pSelLinkList = NULL;
	InitSetCreateMessage();
	m_bIsExit = false;
	m_bAdd = false;
//	::SetCursor(LoadCursor(NULL, MAKEINTRESOURCE(IDC_CROSS)));

}


CWaterProprocessor::~CWaterProprocessor(void)
{
	if(m_pChoiceGrp != NULL)
		delete m_pChoiceGrp;
	RemoveAll_Group(&m_ListGroup);
//	m_pDArray->SetWorkArea(FALSE);
//	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
	g_Delete_Matrix(m_pMat);
}

void CWaterProprocessor::InitSetCreateMessage()
{
	m_ang = 0.;
	m_margin = g_Get_Water_Margin();
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_273);
	SetCreateMessage(1,IDS_MESSAGE_12);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));

	m_pMat = g_New_Matrix();
	g_Get_Matrix_identity();
	m_Mirror_X = m_Mirror_Y = FALSE;
//	SelectGroup();
//	m_pDArray->GetAt(0)->GetHeadCL()->RemoveAll();
//	m_pDArray->GetAt(0)->GetHead()->RemoveAll();

}

void CWaterProprocessor::SetLink(CClLinkList * pLink)
{
	m_pChoiceGrp = pLink;
	ASSERT(m_pChoiceGrp);
	SetCenterPoint();
	m_pSelArrange = m_pDArray->GetCurrentArrange_Link();
	m_pChoiceGrp->glPlotHidden(GetViewHDC(),GetViewHGLRC(),m_pView,0);
	m_pSelArrange->ExtractAt_ArrangeLink(m_pChoiceGrp);
	g_SendMessageGL_VIEW(EMT_REDRAW,NULL);

	g_Get_Matrix_identity();
	g_Get_Matrix_accumtranslate(-m_ptCenCl.x,-m_ptCenCl.y,0);
	m_pChoiceGrp->Translate(0,0,1,1,0,0,0);
	g_Get_Matrix_identity();
	m_ptCenCl.x = m_ptCenCl.y = 0.;
	m_pChoiceGrp->SetRectWater();
	MakeOutLine();
}

void CWaterProprocessor::MakeOutLine()
{
	ASSERT(m_pChoiceGrp);
	m_pChoiceGrp->GetLargeAndBlanking(m_margin);
}

BOOL CWaterProprocessor::Make(int no)
{
	BOOL rt;
	m_pSelLinkList = m_pDArray->GetAtProductCL(no);
	if(m_pSelLinkList->GetSize() > 0)
	{
		ASSERT(m_pSelLinkList);
		m_pChoiceGrp = new CClLinkList(m_pSelLinkList);
		ASSERT(m_pChoiceGrp);

		MakeOutLine();
		SetCenterPoint();
		g_Get_Matrix_identity();
//		g_Get_Matrix_accumrotateZ(m_ang);
		g_Get_Matrix_accumtranslate(-m_ptCenCl.x,-m_ptCenCl.y,0);
		m_pChoiceGrp->Translate(0,0,1,1,0,0,0,m_Mirror_X,m_Mirror_Y);
		g_Get_Matrix_identity();
		m_ptCenCl.x = m_ptCenCl.y = 0.;
		m_pChoiceGrp->SetRectWater();
		rt = TRUE;
	}
	else
	{
		m_pChoiceGrp = NULL;
		rt = FALSE;
	}
	return rt;
}

void CWaterProprocessor::SelectGroup()
{
	if(m_pChoiceGrp)
	{
		DrawRuler(0,m_pt2nd,TRUE);
		delete m_pChoiceGrp;
		m_pChoiceGrp = NULL;
	}
	if(m_bLoadDlg == TRUE)
	{
		CArrangDlg dlg;
		dlg.SetDrawLinkArray(m_pDArray);
		if(dlg.DoModal() == IDOK)
		{
			m_margin = dlg.m_dmargin;
			m_Selgrp = dlg.m_selGrp;
			int selarg = dlg.m_selArg;
			m_pSelArrange = m_pDArray->GetArrangeLinkProperty(selarg-1);
			m_pSelArrange->MakeBoundaryPoly(m_margin);
			m_pDArray->SetCurrentArrange_Link(m_pSelArrange);
			m_bWork = TRUE;
			m_pDArray->SetWorkArea(m_bWork);
			g_SendMessageGL_VIEW(SAVE_WINDOW,NULL);
			g_SendMessageGL_VIEW(EMT_REDRAW,NULL);
			if(m_Selgrp > 0)
			{
				m_Selgrp--;
				if(Make(m_Selgrp) == TRUE)
				{
			//
					m_ang = 0;
					m_bAdd = true;
					DrawMatrial();
					DrawRuler(0,CDPoint(1500,700),TRUE);
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
					g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
				}
			}
			else
			{
					g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
			}
		}
		else
		{
				g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
	{
		m_iLBtnCount = 1;
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
}

void CWaterProprocessor::DrawMatrial()
{
	CDraw * pLine;
	CDrawLinkGroup * pGrp;
	m_pSelArrange = m_pDArray->GetCurrentArrange_Link();
	pGrp = m_pSelArrange->GetHead();
	if(pGrp->GetSize() == 0)
	{
		double x,y;
		x = g_Get_Water_Matirial_X();
		y = g_Get_Water_Matirial_Y();
		CDPoint pt1,pt2;
		pt1 = CDPoint(0,0);
		pt2 = CDPoint(x,0);
		pLine = new CLine(7,0,pt1,pt2);
		pGrp->Add(pLine);

		pt1 = CDPoint(x,y);
		pLine = new CLine(7,0,pt2,pt1);
		pGrp->Add(pLine);

		pt2 = CDPoint(0,y);
		pLine = new CLine(7,0,pt2,pt1);
		pGrp->Add(pLine);

		pt1 = CDPoint(0,0);
		pLine = new CLine(7,0,pt1,pt2);
		pGrp->Add(pLine);
	}
}

void CWaterProprocessor::AddOutLine(double margin,CDPoint ptlb,CDPoint ptrt,int vec_x,int vec_y)
{
}

void CWaterProprocessor::PrintAngleMessage(int mode)
{
	CString str,str1;
	switch(mode)
	{
		case 0:
		{
			str1.LoadString(IDS_MESSAGE_177);
			str.Format(str1,m_ang * 180 / PI);
		}break;
		case 1:
		{
			int tcnt = m_pSelLinkList->GetWaterTotalAmount();
			int cnt = m_pSelLinkList->GetWaterAmount();
			str1.LoadString(IDS_MESSAGE_178);
			str.Format(str1,tcnt,cnt);
		}break;
	}
	g_SendMessageCommand(MSG_INFO,0,&str);
//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}
BOOL CWaterProprocessor::SetInput(UINT nChar,LPCTSTR str)
{
	BOOL rt = TRUE;
	CDPoint ptl,ptr;
	if(m_iLBtnCount == 0)
	{
		double ang;
		if(IsNumeric(str,ang) == TRUE)
		{
			m_pt2nd = m_ptCurrentCursor;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			DrawRuler(0,m_pt2nd,TRUE);
			m_ang = g_d2r(ang);
			Calculate_Matrix(m_pt2nd);
			CDPoint ptCenMove = m_pChoiceGrp->GetRectTranslate(ptl,ptr,m_lngx,m_lngy);
			m_lngx /= 2.;
			m_lngy /= 2.;
			DrawRuler(0,m_pt2nd,TRUE);
			PrintAngleMessage(0);
		}
		else
		{
			CString temp;
			temp = str;
			if((temp == _T("MX")) || (temp == _T("mx")))
			{
				DrawRuler(0,m_pt2nd,TRUE);
				m_Mirror_X ^= 1;
				DrawRuler(0,m_pt2nd,TRUE);
			}
			else if((temp == _T("MY")) || (temp == _T("my")))
			{
				DrawRuler(0,m_pt2nd,TRUE);
				m_Mirror_Y ^= 1;
				DrawRuler(0,m_pt2nd,TRUE);
			}
		}
	}
	return rt;
}

BOOL CWaterProprocessor::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	if(((nFlags & MK_CONTROL) > 0) || ((nFlags & MK_SHIFT) > 0))
	{
		double ang;
		CDPoint ptl,ptr;
	//	m_pt2nd = m_ptCurrentCursor;
//		m_pt2nd = m_pt2nd.Screen2Real(m_pView);
		DrawRuler(0,m_pt2nd,TRUE);
		if(((nFlags & MK_CONTROL) > 0) && ((nFlags & MK_SHIFT) > 0))
		{
			ang = 1.;
		}
		else if((nFlags & MK_SHIFT) > 0)
		{
			ang = 5.;
		}
		else if((nFlags & MK_CONTROL) > 0)
			ang = 15.;

		if(zDelta > 0)
			m_ang += PI/180*ang;
		else
			m_ang -= PI/180*ang;

		if(m_ang > (PI+PI)) m_ang -= (PI+PI);
		else if(m_ang < -(PI+PI)) m_ang += (PI+PI);

		Calculate_Matrix(m_pt2nd);
		CDPoint ptCenMove = m_pChoiceGrp->GetRectTranslate(ptl,ptr,m_lngx,m_lngy);
		m_lngx /= 2.;
		m_lngy /= 2.;
		DrawRuler(0,m_pt2nd,TRUE);
		PrintAngleMessage(0);
	}
	return TRUE;
}
bool CWaterProprocessor::ReDraw(int mode)
{
TRACE("CWaterProprocessor::ReDraw\n");
//	m_pt2nd = m_ptCurrentCursor;
//	m_pt1st = m_pt2nd.Screen2Real(m_pView);
	DrawRuler_Arrange();
	DrawRuler(0,m_pt2nd,TRUE);
	return true;
}

bool CWaterProprocessor::Escape(int mode)
{
	bool rt = true;
	switch(mode)
	{
		case RT_ESC:
		{
/*			if(m_bAdd == true)
			{
				m_bAdd = false;
				SelectGroup();
			}
			else
*/			{
				rt = false;
				CDPoint pt = m_ptCurrentCursor;
				pt = m_ptCurrentCursor;
				pt = pt.Screen2Real(m_pView);
				DrawRuler(0,pt,TRUE);
				m_iLBtnCount = 0;
				m_ListGroup.RemoveAll();
			}
		}break;
		case RT_RETURN:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						g_SendMessageGL_VIEW(RULER_ON,NULL);
					}
				}
				else
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case RT_ZOOM:
		{
			if(m_iLBtnCount == 0)
			{
				if(m_bZoom)
				{
					m_bZoom = FALSE;
					if(m_ZoomCnt == 1)
					{
						m_ZoomCnt = 0;
						DrawScaleRect(0,m_pt1st,m_pt2nd,TRUE);
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
						g_SendMessageGL_VIEW(RULER_ON,NULL);
					}
				}
			}
		}break;
	}
	return rt;
}
void CWaterProprocessor::SetCenterPoint()
{
	ASSERT(m_pChoiceGrp);
	CCl_Group * pCl;
	pCl = m_pChoiceGrp->GetAt(0);
	double x1,x2,y1,y2;
	x2 = -DBL_MAX;
	x1 = DBL_MAX;
	y2 = -DBL_MAX;
	y1 = DBL_MAX;
	CPolyLine * pPoly;
	while(pCl != NULL)
	{
		pPoly = pCl->GetProductOffsetPoly();
		if(pPoly)
		{
			x1 = __min(x1, pPoly->GetRect()->left);
			x2 = __max(x2, pPoly->GetRect()->right);
			y1 = __min(y1, pPoly->GetRect()->bottom);
			y2 = __max(y2, pPoly->GetRect()->top);
		}
		pCl = pCl->m_pNext;
	}
	m_lng_search = 100;
	m_ptCenCl.x = (x1 + x2) / 2;
	m_ptCenCl.y = (y1 + y2) / 2;
	m_ptLB.x = x1 - m_lng_search;
	m_ptLB.y = y1 - m_lng_search;
	m_ptRT.x = x2 + m_lng_search;
	m_ptRT.y = y2 + m_lng_search;
	m_lngx = fabs(x2-x1) / 2;
	m_lngy = fabs(y2-y1) / 2;
	g_Get_Matrix_identity();
}

BOOL CWaterProprocessor::MakeCL(int nFlags,CDPoint ptCur)
{
	CClLinkList * pHeadCL;
	CDPoint ptOrg;
	ptOrg.x =  -m_ptCenCl.x;
	ptOrg.y =  -m_ptCenCl.y;
	int cnt = m_pSelArrange->GetSizeArrange();
	pHeadCL = m_pSelArrange->GetHeadCL();
//	m_pChoiceGrp->Translate(0,0,1,1,0,0,0);
	CDPoint ptEdge;
	int vec_x,vec_y;
	double lng_x,lng_y;
	BOOL rt;
/*	if((nFlags & MK_CONTROL) > 0)
		rt = m_pSelArrange->Search_Left_Hori_Verti(m_lng_search,m_pChoiceGrp,ptCur);
	else
*/
	rt = m_pSelArrange->IsNearPoint(nFlags,m_pChoiceGrp,ptCur,m_ang,vec_x,vec_y,lng_x,lng_y,ptEdge);	
	if(rt == FALSE)
	{
		Add(ptCur);
		m_pSelLinkList->IncreaseWaterAmount();
		PrintAngleMessage(1);
		m_pChoiceGrp = NULL;
		int tcnt = m_pSelLinkList->GetWaterTotalAmount();
		int cnt = m_pSelLinkList->GetWaterAmount();
		if(tcnt == cnt)
		{
			DrawRuler(nFlags,m_pt2nd,TRUE);
			SelectGroup();
		}
		else
		{
			Make(m_Selgrp);
			DrawRuler(0,m_pt2nd,TRUE);
			m_bAdd = true;
		}
	}
	else
		DrawRuler(nFlags,m_pt2nd,TRUE);
	return rt;
}

void CWaterProprocessor::Add(CDPoint & ptCur)
{
	int vec_x,vec_y;
	double lng_x,lng_y;
	m_pChoiceGrp->Translate(0,0,1,1,0,0,0,m_Mirror_X,m_Mirror_Y);
	g_Get_Matrix_identity();
	m_pChoiceGrp->glPlotEntity(m_hdcView, m_hglrc,m_pView);
	m_pChoiceGrp->SetRectWater();
	SetCenterPoint();
	CCl_Group * pGrp = m_pSelArrange->IsRectIn(m_pChoiceGrp,m_ptCenCl,ptCur,vec_x,vec_y,lng_x,lng_y);
	if(pGrp == NULL)
		m_pSelArrange->AddWaterLinkList(m_pChoiceGrp);
	else
	{
		CClLinkList * pSel = m_pSelArrange->GetAtArrangeGroup(pGrp);
		m_pSelArrange->Add_BeforeInsert_Arrange(pSel,m_pChoiceGrp);
	}
	DrawRuler_Arrange();
}

void CWaterProprocessor::Calculate_Matrix(CDPoint point)
{
		g_Get_Matrix_identity();
		g_Get_Matrix_accumtranslate(point.x,point.y,0);
		if(m_Mirror_X == TRUE)
			g_Get_Matrix_accummirror_X();
		if(m_Mirror_Y == TRUE)
			g_Get_Matrix_accummirror_Y();
		g_Get_Matrix_accumrotateZ(m_ang);
		g_Get_Matrix_accumtranslate(-m_ptCenCl.x,-m_ptCenCl.y,0);
}

void CWaterProprocessor::DrawRuler_Arrange()
{
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);
	glEnable(GL_COLOR_LOGIC_OP);

	g_Get_Matrix_identity();
	m_pSelArrange->DisplayBoundary_Ruler(m_pView,0);

	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	wglMakeCurrent(hDC, hglRC);

}
void CWaterProprocessor::DrawRuler(UINT nFlags, CDPoint point, BOOL reset)
{
	if(m_pChoiceGrp == NULL) return;
	static CDPoint lastPivot(point);
	if(reset)
	{
		lastPivot = point;
	}
  HDC hDC = wglGetCurrentDC();
  HGLRC hglRC = wglGetCurrentContext();
	wglMakeCurrent(m_hdcView, m_hglrc);
	// set drawing mode to front-buffer, etc
  glDrawBuffer(GL_FRONT);

	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);
	glColor3ub(128, 128, 128);

	double xx,yy;
	xx = lastPivot.x;
	yy = lastPivot.y;
	Calculate_Matrix(lastPivot);
	m_pChoiceGrp->DisplayRuler(0,m_pView,RGB(128,128,128),lastPivot.x-m_ptCenCl.x,lastPivot.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
	m_pChoiceGrp->DisplayBoundary_Ruler(m_pView,RGB(0,128,0),lastPivot.x-m_ptCenCl.x,lastPivot.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
/*
	glColor3ub(128,128,128);
	glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
  	glVertex3d(xx-(m_lngx+m_lng_search),yy+m_lngy+m_lng_search,0);
  	glVertex3d(xx-(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy+(m_lngy+m_lng_search),0);
	glEnd();
*/
	if(!reset)
	{
		xx = point.x;
		yy = point.y;
		Calculate_Matrix(point);
		m_pChoiceGrp->DisplayRuler(0,m_pView,RGB(128,128,128),point.x-m_ptCenCl.x,point.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
		m_pChoiceGrp->DisplayBoundary_Ruler(m_pView,RGB(0,128,0),point.x-m_ptCenCl.x,point.y-m_ptCenCl.y,1,1,m_ang,m_ptCenCl.x,m_ptCenCl.y);
/*
		glColor3ub(128,128,128);
		glBegin(GL_LINE_LOOP);		//LINE_STRIP So that it will be common for Open and Closed Curves
  	glVertex3d(xx-(m_lngx+m_lng_search),yy+m_lngy+m_lng_search,0);
  	glVertex3d(xx-(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy-(m_lngy+m_lng_search),0);
  	glVertex3d(xx+(m_lngx+m_lng_search),yy+(m_lngy+m_lng_search),0);
		glEnd();
*/
	}

//	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	wglMakeCurrent(hDC, hglRC);
	lastPivot = point;
}
void CWaterProprocessor::OnMouseMove(UINT nFlags, CPoint point)
{
//TRACE("CWaterProprocessor::OnMouseMove\n");
	CDPoint ptNear;
	m_bAttach = FALSE;
	m_ptCurrentCursor = point;
	m_pt1st = point;
	m_pt1st = m_pt1st.Screen2Real(m_pView);
	m_pt2nd = m_pt1st;
	Calculate_Matrix(m_pt2nd);
	m_bAttach = m_pSelArrange->Search_Realtime_NEWS(LNG_ATTACH/m_pView->ZoomLevel,m_pChoiceGrp,&m_pt2nd,m_org_news,ptNear);
	if(m_bAttach == TRUE)
	{
		m_pt2nd += ptNear;
	}
	DrawRuler(nFlags,m_pt2nd);
}

void CWaterProprocessor::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	m_ptCurrentCursor = point;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_bAttach == FALSE)
			{
				m_pt2nd = point;
				m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			}
			DrawRuler(0,m_pt2nd,TRUE);
			MakeCL(nFlags,m_pt2nd);
		}break;
		case 1:
		{
			CDPoint ptPick,ptReal;
			ptReal = point;
			ptReal = ptReal.Screen2Real(m_pView);
			CClLinkList * pList = NULL;
			pList =  FindItemRealCL(FIND_NEAR,SEL_ENT_FILLET,ptReal,ptPick,m_noSelGrp,m_pGroupSel,m_pEleSel);
			if(pList)
			{
				SetLink(pList);
				InitEleArr(); // m_pGroupSel을 초기화 한다.
				DrawRuler(0,CDPoint(1500,700),TRUE);
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));				
			}
			else
				SendMessageCommand(IDS_MESSAGE_ERR_NOTFOUND,IDS_MESSAGE_NO_CLOSE);
			m_pList = NULL;
		}break;
	}
//		DrawRuler(nFlags,point,TRUE);
}

void CWaterProprocessor::OnRButtonDown(UINT nFlags, CPoint point)
{
	if((nFlags & MK_CONTROL) > 0)
	{
		CClLinkList * pList,*pSel;
		pList = m_pSelArrange->GetTailArrangeLink();
		if(pList)
		{
			pList->glPlotHidden(GetViewHDC(),GetViewHGLRC(),m_pView,0);
			pSel = m_pDArray->GetAtProductCLName(pList->GetNameLink());
			if(pSel)
			{
				pSel->DecreaseWaterAmount();
			}
			m_pSelArrange->ExtractAt_ArrangeLink(pList);
			delete pList;
		}
		else
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
	}
	else
		SelectGroup();

}

