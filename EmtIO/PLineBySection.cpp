#include "StdAfx.h"

#include "global.h"
#include "..\mydraw\Line.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\polyLine.h"

#include "resource.h"

#include "PLineBySection.h"
#define SEARCH_FRONT 0
#define SEARCH_SIDE 1
#define SEARCH_FRONT_SIDE 2
CPLineBySection::CPLineBySection(void)
{
	Initial();
}

CPLineBySection::CPLineBySection(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView)
{
//	//LogWrite(_T("Line"),_T("Start"));
	CString str= _T("**CPLineBySection-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = pView;
	Initial();
}


CPLineBySection::~CPLineBySection(void)
{
	ClearSel();
	CString str = _T("**CPLineBySection-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CPLineBySection::ClearSel()
{
	if(m_pOutLine)
	{
		m_pOutLine->ClearSelect(TRUE);
		m_pOutLine->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		delete m_pOutLine;
		m_pOutLine = NULL;
	}
	if(m_pFrontBaseLine)
	{
		m_pFrontBaseLine->ClearSelect(TRUE);
		m_pFrontBaseLine->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pFrontBaseLine = NULL;
	}
	if(m_pFrontSectionLine)
	{
		m_pFrontSectionLine->ClearSelect(TRUE);
		m_pFrontSectionLine->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		delete m_pFrontSectionLine;
		m_pFrontSectionLine = NULL;
	}
	if(m_pSideBaseLine)
	{
		m_pSideBaseLine->ClearSelect(TRUE);
		m_pSideBaseLine->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		m_pSideBaseLine = NULL;
	}
	if(m_pSideSectionLine)
	{
		m_pSideSectionLine->ClearSelect(TRUE);
		m_pSideSectionLine->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		delete m_pSideSectionLine;
		m_pSideSectionLine = NULL;
	}
}
void CPLineBySection::Initial()
{
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
//	m_bRbutton_tool = TRUE;
	m_pOutLine = NULL;
	m_pFrontBaseLine = NULL;
	m_pFrontSectionLine = NULL;
	m_pSideBaseLine = NULL;
	m_pSideSectionLine = NULL;;
	SetCreateMessage(0,IDS_MESSAGE_165);
	SetCreateMessage(1,IDS_MESSAGE_158);
	SetCreateMessage(4,IDS_MESSAGE_152);
	SetCreateMessage(2,IDS_MESSAGE_153);
	SetCreateMessage(3,IDS_MESSAGE_154);
	SetCreateMessage(7,IDS_MESSAGE_152);
	SetCreateMessage(5,IDS_MESSAGE_155);
	SetCreateMessage(6,IDS_MESSAGE_156);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

bool CPLineBySection::Escape(int mode)
{
	bool rt=false;
	return rt;
	if(m_iLBtnCount >= 1)
	{
		switch(mode)
		{
			case RT_ESC:
			{
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}break;
		}
		rt = true;
	}
	return rt;
}

BOOL CPLineBySection::SetInput(UINT nChar,LPCTSTR str)
{
	if(str == NULL) return FALSE;
	switch(m_iLBtnCount)
	{
		case 1:
		{
			if(wcscmp(str,_T("1")) == 0)
			{
					m_iLBtnCount = 2;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					m_mode = SEARCH_FRONT;
			}
			else if(wcscmp(str,_T("2")) == 0)
			{
					m_iLBtnCount = 5;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					m_mode = SEARCH_SIDE;
			}
			else if(wcscmp(str,_T("3")) == 0)
			{
					m_iLBtnCount = 2;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					m_mode = SEARCH_FRONT_SIDE;
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 0:
		{
			if(str != NULL)
			{
				const TCHAR * ch;
				ch = _tcsstr(str,_T(",")); 
				if(ch !=  NULL)
				{
					if(IsNumeric_XY(str,m_ang,m_angEnd,false))
					{
						m_iLBtnCount++;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
				}
				else
				{
					if(IsNumeric(str,m_ang,true))
					{
						m_angEnd = m_ang;
						m_iLBtnCount++;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
		}break;
/*		case 5:
		{
			if((wcscmp(str,_T("y")) == 0) || (wcscmp(str,_T("Y")) == 0))
			{
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else if((wcscmp(str,_T("n")) == 0) || (wcscmp(str,_T("N")) == 0))
			{
				SplitOutLine(SEARCH_FRONT);
				if(Do(SEARCH_FRONT) == TRUE)
				{
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
		}break;
*/
	}
	return TRUE;
}

bool CPLineBySection::ReDraw(int mode)
{
	bool rt=false;
	if(m_iLBtnCount >= 1)
	{
		if(m_pOutLine)
			m_pOutLine->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		rt = true;
	}
	return rt;
}

CDraw * CPLineBySection::MakeSpline(CDraw * pBase,CDPoint * ptPick)
{
	CDraw * pLine = NULL;
	switch(pBase->GetShapeType())
	{
		case ENT_LINE:
		case ENT_ARC:
		case ENT_CIRCLE:
		{
			pLine = new CPolyLine();
			CDraw * pNew;
			pNew = pBase->CreateEle();
			((CPolyLine*)pLine)->AddVertex(pNew);
			((CPolyLine*)pLine)->SetClosed(FALSE);
			pLine->SetRect();
		}break;
		case ENT_POLYLINE:
		case ENT_LWPOLYLINE:
		{
			pLine = pBase->CreateEle();
		}break; 
	}
	return pLine;
}
void CPLineBySection::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	CDraw * pDraw = NULL;
	CDPoint ptPick;
	switch(m_iLBtnCount)
	{
		case 0:
		{
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
		}break;
		case 2:
		{
			pDraw =	FindItem(FIND_NEAR,point,ptPick,m_cnt,MY_LINE,NULL);
			if(m_cnt == 1)
			{
				m_pFrontBaseLine = pDraw;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 3:
		{
			pDraw =	FindItem(FIND_NEAR,point,ptPick,m_cnt,MY_LINE|MY_ARC|MY_CIRCLE|MY_POLYLINE,NULL);
			if(m_cnt == 1)
			{
				m_pFrontSectionLine = MakeSpline(pDraw,&ptPick);
				pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				pDraw = NULL;
				if(m_mode == SEARCH_FRONT)
					m_iLBtnCount = 7;
				else
					m_iLBtnCount = 5;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
/*
		case 4:
		{
			pDraw =	FindItem(FIND_NEAR,point,m_ptPickOut,m_cnt,MY_LINE|MY_ARC|MY_CIRCLE|MY_POLYLINE);
			if(m_cnt == 1)
			{
				m_pOutLine = MakeSpline(pDraw);
				SplitOutLine(SEARCH_FRONT);
					if(Do(SEARCH_FRONT) == TRUE)
					{
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
					{
						RemoveLine();
						SendMessageCommand(MSG_ERROR,IDS_ERR_OUT_BND);
						ClearSel();
						m_iLBtnCount = 0;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					pDraw = NULL;
			}
		}break;
*/
		case 5:
		{
			pDraw =	FindItem(FIND_NEAR,point,ptPick,m_cnt,MY_LINE,NULL);
			if(m_cnt == 1)
			{
				m_pSideBaseLine = pDraw;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 6:
		{
			pDraw =	FindItem(FIND_NEAR,point,ptPick,m_cnt,MY_LINE|MY_ARC|MY_CIRCLE|MY_POLYLINE,NULL);
			if(m_cnt == 1)
			{
				m_pSideSectionLine = MakeSpline(pDraw,&ptPick);
				pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
				pDraw = NULL;
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
		}break;
		case 7:
		{
			pDraw =	FindItem(FIND_NEAR,point,m_ptPickOut,m_cnt,MY_LINE|MY_ARC|MY_CIRCLE|MY_POLYLINE,NULL);
			if(m_cnt == 1)
			{
				m_pOutLine = MakeSpline(pDraw,&m_ptPickOut);
				m_pOutLine->SetSelected(TRUE);
				SplitOutLine(m_mode,&m_ptPickOut);
				if(Do(m_mode) == TRUE)
				{
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
					RemoveLine();
					SendMessageCommand(MSG_ERROR,IDS_ERR_OUT_BND);
					ClearSel();
					m_iLBtnCount = 0;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
			}
		}break;
	}
	if(pDraw)
	{
		pDraw->glDefineBlinked(GetViewHDC(),GetViewHGLRC());
	}
}

void CPLineBySection::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
	 		g_SendMessageGL_VIEW(EMT_DONE_BREAK,NULL);
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

BOOL CPLineBySection::FindSectionPosi(wchar_t dir,double posi,CPolyLine * pSec,double & lng)
{
	BOOL rt;
	CLine line;
	CDPoint ptint;
	if(dir == 'x')
	{
		line.SetPoint(CDPoint(posi,1e10));
		line.SetPoint(CDPoint(posi,-1e10),FALSE);
		rt = pSec->IntersectionBOth(&line,CDPoint(0,0),ptint);
		lng = ptint.y;
	}
	else
	{
		line.SetPoint(CDPoint(1e10,posi));
		line.SetPoint(CDPoint(-1e10,posi),FALSE);
		rt = pSec->IntersectionBOth(&line,CDPoint(0,0),ptint);
		lng = ptint.x;
	}
	return rt;
}

BOOL CPLineBySection::FindSectionPosi_Line(CLine * pOut,double front_ht,CPolyLine * pFrontSec,double side_ht,CPolyLine * pSideSec,double tanStart,double tanEnd)
{
	double ang,lng_sec,hts,hte,wdts,wdte,posi,base_ht;
	CDPoint pts,pte;
	ang = pOut->GetAngle() - (PI/2);
	pts = pOut->GetPoint();
	CPolyLine * pSec;
	wchar_t dir;
	if((m_mode == SEARCH_FRONT) || (m_mode == SEARCH_FRONT_SIDE))
	{
		dir = 'x';
		pSec = pFrontSec;
		base_ht = front_ht;
	}
	else if((pFrontSec == NULL) && pSideSec)
	{
		dir = 'y';
		pSec = pSideSec;
		base_ht = side_ht;
	}
	if(dir == 'x')	posi = pts.x;	else	posi = pts.y;
	if(FindSectionPosi(dir,posi,pSec,lng_sec) == FALSE)
		return FALSE;
	hts = base_ht - lng_sec;
	if(m_mode == SEARCH_FRONT_SIDE)
	{
		if(FindSectionPosi('y',pts.y,pSideSec,lng_sec) == TRUE)
		{
			double lngx = lng_sec - side_ht;
			hts += lngx;
		}
		else
			return FALSE;
	}

	tanStart *= (PI / 180);
	tanEnd *= (PI / 180);

	wdts = tan(tanStart) * hts;

	m_pt1st = pts.Rotate(ang,wdts);

	pte = pOut->GetPoint(FALSE);
	if(dir == 'x')	posi = pte.x;	else	posi = pte.y;
	if(FindSectionPosi(dir,posi,pSec,lng_sec) == FALSE)
		return FALSE;
	hte = base_ht - lng_sec;
	if(m_mode == SEARCH_FRONT_SIDE)
	{
		if(FindSectionPosi('y',pte.y,pSideSec,lng_sec) == TRUE)
		{
			double lngx = lng_sec - side_ht;
			hte += lngx;
		}
		else
			return FALSE;
	}

	wdte = tan(tanEnd) * hte;
	m_pt2nd = pte.Rotate(ang,wdte);
	Add();
	return TRUE;
}

BOOL CPLineBySection::FindSectionPosi_Arc(CArc * pOut,double front_ht,CPolyLine * pFrontSec,double side_ht,CPolyLine * pSideSec,double tanStart,double tanEnd)
{
	double angInc = 0.;
	double angIndi,lng_sec;
	CDPoint ptxyold,ptxy;
	ptxyold = pOut->GetPoint();
	double hts,hte,wdts,wdte,ang1,base_ht,posi;
	CPolyLine * pSec;
	wchar_t dir;
	if((m_mode == SEARCH_FRONT) || (m_mode == SEARCH_FRONT_SIDE))
	{
		dir = 'x';
		pSec = pFrontSec;
		base_ht = front_ht;
	}
	else if((pFrontSec == NULL) && pSideSec)
	{
		dir = 'y';
		pSec = pSideSec;
		base_ht = side_ht;
	}
	if(dir == 'x')	posi = ptxyold.x;	else	posi = ptxyold.y;


	if(FindSectionPosi(dir,posi,pSec,lng_sec) == FALSE)
		return FALSE;
	hts = base_ht - lng_sec;
	if(m_mode == SEARCH_FRONT_SIDE)
	{
		if(FindSectionPosi('y',ptxyold.y,pSideSec,lng_sec) == TRUE)
		{
			double lngx = lng_sec - side_ht;
			hts += lngx;
		}
		else
			return FALSE;
	}
	tanStart *= (PI / 180);
	tanEnd *= (PI / 180);
	double tanang,ang_div;
	double ang_val = tanEnd - tanStart;
	wdts = tan(tanStart) * hts;
	int kk = SplitArc((CArc*)pOut,wdts,0.01,ang1);
	if(ang_val != 0)
		ang_div = ang_val / double(kk);
	else 
		ang_div = 0;

	tanang = tanStart;
	m_pt1st = ptxyold.Rotate(((CArc*)pOut)->GetAngleTangent(TRUE)-(PI/2),wdts);
	for(int i=0; i< kk-1; i++)
	{
		angInc += ang1;
		ptxy = ((CArc*)pOut)->GetPointAngleInc(angInc,angIndi);
		if(dir == 'x')	posi = ptxy.x;	else	posi = ptxy.y;
		if(FindSectionPosi(dir,posi,(CPolyLine*)pSec,lng_sec) == FALSE)
			return FALSE;
		hte = base_ht - lng_sec;
		if(m_mode == SEARCH_FRONT_SIDE)
		{
			if(FindSectionPosi('y',ptxy.y,pSideSec,lng_sec) == TRUE)
			{
				double lngx = lng_sec - side_ht;
				hte += lngx;
			}
			else
				return FALSE;
		}

		tanang += ang_div;
		angIndi = ptxyold.Angle(ptxy) - (PI/2);
		wdte = tan(tanang) * hte;
		m_pt2nd = ptxy.Rotate(angIndi,wdte);
		Add();

		ptxyold = ptxy;
		hts = hte;
		m_pt1st = m_pt2nd;
	}
	ptxy = ((CArc*)pOut)->GetPoint(FALSE);
	if(dir == 'x')	posi = ptxy.x;	else	posi = ptxy.y;
	if(FindSectionPosi(dir,posi,(CPolyLine*)pSec,lng_sec) == FALSE)
		return FALSE;
	hte = base_ht - lng_sec;
	if(m_mode == SEARCH_FRONT_SIDE)
	{
		if(FindSectionPosi('y',ptxy.y,pSideSec,lng_sec) == TRUE)
		{
			double lngx = lng_sec - side_ht;
			hte += lngx;
		}
		else
			return FALSE;
	}
	wdte = tan(tanEnd) * hte;
	m_pt2nd = ptxy.Rotate(((CArc*)pOut)->GetAngleTangent(FALSE)-(PI/2),wdte);
	Add();
	return TRUE;
}

int CPLineBySection::SplitArc(CArc * pArcxy,double addRad,double dTol,double & ang1)
{
	int no=0;
	double angxy,abx;
	angxy	= g_GetTolerance(pArcxy->GetRadius()+addRad,dTol);
	abx = pArcxy->GetBetweenAng();
	abx /= angxy;
	no = int(abx) + 1;
	ang1 = pArcxy->GetBetweenAng() / no;
	return no;
}

BOOL CPLineBySection::Do(int axis)
{
	BOOL rt = TRUE;
	double ang,baseht_x,baseht_y;
	CDPoint pts,ptm,pte,pttemp;
	CDraw * pOut;
	CLine line;
	if(axis == SEARCH_FRONT)
		baseht_y = m_pFrontBaseLine->GetPoint().y;
	else if(axis == SEARCH_SIDE)
		baseht_x = m_pSideBaseLine->GetPoint().x;
	else if(axis == SEARCH_FRONT_SIDE)
	{
		baseht_x = m_pSideBaseLine->GetPoint().x;
		baseht_y = m_pFrontBaseLine->GetPoint().y;
	}
	else return FALSE;

	BOOL bClode =	((CPolyLine*)m_pOutLine)->IsClosed();
	CDraw * pFirst;
	pFirst = ((CPolyLine*)m_pOutLine)->FindElement(m_ptPickOut,pttemp,ang);
	if(pFirst->GetPoint().Length(m_ptPickOut) > pFirst->GetPoint(FALSE).Length(m_ptPickOut))
	{
		((CPolyLine*)m_pOutLine)->Reverse();
	}

	pOut = ((CPolyLine*)m_pOutLine)->GetHead();
	ELEMENT ele;
	while(pOut)
	{
		switch(axis)
		{
			case SEARCH_FRONT:
			{
				if(pOut->GetShapeType() == ENT_LINE)
				{
					if(FindSectionPosi_Line((CLine*)pOut,baseht_y,(CPolyLine*)m_pFrontSectionLine,0,NULL,m_ang,m_angEnd) == FALSE)
						return FALSE;
				}
				else if(pOut->GetShapeType() == ENT_ARC)
				{
					if(FindSectionPosi_Arc((CArc*)pOut,baseht_y,(CPolyLine*)m_pFrontSectionLine,0,NULL,m_ang,m_angEnd) == FALSE)
					{
						return FALSE;
					}
				}
			}break;
			case SEARCH_SIDE:
			{
				CDPoint ptint;
				if(pOut->GetShapeType() == ENT_LINE)
				{
					if(FindSectionPosi_Line((CLine*)pOut,0,NULL,baseht_x,(CPolyLine*)m_pSideSectionLine,m_ang,m_angEnd) == FALSE)
						return FALSE;
				}
				else if(pOut->GetShapeType() == ENT_ARC)
				{
					if(FindSectionPosi_Arc((CArc*)pOut,0,NULL,baseht_x,(CPolyLine*)m_pSideSectionLine,m_ang,m_angEnd) == FALSE)
					{
						return FALSE;
					}
				}
			}break;
			case SEARCH_FRONT_SIDE:
			{
				CDPoint ptint;
				if(pOut->GetShapeType() == ENT_LINE)
				{
					if(FindSectionPosi_Line((CLine*)pOut,baseht_y,(CPolyLine*)m_pFrontSectionLine,baseht_x,(CPolyLine*)m_pSideSectionLine,m_ang,m_angEnd) == FALSE)
						return FALSE;
				}
				else if(pOut->GetShapeType() == ENT_ARC)
				{
					if(FindSectionPosi_Arc((CArc*)pOut,baseht_y,(CPolyLine*)m_pFrontSectionLine,baseht_x,(CPolyLine*)m_pSideSectionLine,m_ang,m_angEnd) == FALSE)
						return FALSE;
				}
			}break;
		}
		pOut = pOut->m_pNext;
	}
	AddPolyLine();

	m_pOutLine->ClearSelect(TRUE);
	m_pOutLine->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
	delete m_pOutLine;
	m_pOutLine = NULL;
//	ClearSel();
	return rt;
}

bool CPLineBySection::FindSection(CPolyLine * pSec,CDraw * pOut,CDPoint pts,CDPoint & ptint)
{
	bool rt = true;
	int ii;
	ii = pSec->IntersectionBOth(pOut,pts,ptint);
	if(ii == 0)
	{
		RemoveLine();
		SendMessageCommand(MSG_ERROR,IDS_ERR_OUT_BND);
		ClearSel();
		rt = false;
	}
	return rt;
}

void CPLineBySection::SplitOutLine(int axis,CDPoint * ptPick)
{
	CDraw * pOut;
	CDPoint ptEnd;
	double lng;
	if(axis == SEARCH_FRONT)
		pOut = ((CPolyLine*)m_pFrontSectionLine)->FindElement(*ptPick,ptEnd,lng);
	else
		pOut = ((CPolyLine*)m_pSideSectionLine)->FindElement(*ptPick,ptEnd,lng);
	CLine line;
	CDPoint pt;
	double temp;
	while(pOut)
	{
		pt = pOut->GetPoint();
		switch(axis)
		{
			case SEARCH_FRONT:// x axis
			{
				line.SetPoint(CDPoint(pt.x,1e10));
				line.SetPoint(CDPoint(pt.x,-1e10),FALSE);
				((CPolyLine*)m_pOutLine)->Break((CDraw*)&line);
				if(pOut->GetShapeType() == ENT_ARC)
				{
					double ang1,angInc;
					angInc = 0;
					int kk = SplitArc((CArc*)pOut,0,0.1,ang1);
					CDPoint ptxy;
					for(int i=0; i< kk-1; i++)
					{
						angInc += ang1;
						ptxy = ((CArc*)pOut)->GetPointAngleInc(angInc,temp);
						line.SetPoint(CDPoint(ptxy.x,1e10));
						line.SetPoint(CDPoint(ptxy.x,-1e10),FALSE);
						((CPolyLine*)m_pOutLine)->Break((CDraw*)&line);
					}
				}
			}break;
			case SEARCH_SIDE:// y axis
			{
				line.SetPoint(CDPoint(1e10,pt.y));
				line.SetPoint(CDPoint(-1e10,pt.y),FALSE);
				((CPolyLine*)m_pOutLine)->Break((CDraw*)&line);
				if(pOut->GetShapeType() == ENT_ARC)
				{
					double ang1,angInc;
					double temp;
					angInc = 0;
					int kk = SplitArc((CArc*)pOut,0,0.1,ang1);
					CDPoint ptxy;
					for(int i=0; i< kk-1; i++)
					{
						angInc += ang1;
						ptxy = ((CArc*)pOut)->GetPointAngleInc(angInc,temp);
						line.SetPoint(CDPoint(1e10,ptxy.y));
						line.SetPoint(CDPoint(-1e10,ptxy.y),FALSE);
						((CPolyLine*)m_pOutLine)->Break((CDraw*)&line);
					}
				}
			}break;
		}
		pOut = pOut->m_pNext;
	}
}

void CPLineBySection::RemoveLine()
{
	POSITION pos = m_Arr.GetHeadPosition();
	CDraw * pDraw;
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		delete pDraw;
	}
	m_Arr.RemoveAll();
}
void CPLineBySection::AddPolyLine()
{
	CPolyLine * pLine;
	CDraw * pDraw;
	pLine = new CPolyLine(m_pView);
	((CPolyLine*)pLine)->SetFlag(((CPolyLine*)m_pOutLine)->GetFlag());
	POSITION pos = m_Arr.GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)m_Arr.GetNext(pos);
		pLine->AddVertex(pDraw);
	}
	pLine->Join();
	pLine->SetRect();
	m_Arr.RemoveAll();
	pLine->glPlotEntity(m_hdcView,m_hglrc,m_pView,pLine->GetColorRGB());
	m_pDArray->GetAt(GetACtiveLayer())->GetHead()->Add(pLine);
	m_pDArray->m_pUndo->SaveUndo(pLine);
}
void CPLineBySection::Add()
{
	double lng;
	lng = m_pt1st.Length(m_pt2nd);
	if(lng > ZERO)
	{
		CDraw * line;
		line = new CLine (m_pView,m_pt1st,m_pt2nd,FALSE);
		m_Arr.AddTail(line);
	}
}

