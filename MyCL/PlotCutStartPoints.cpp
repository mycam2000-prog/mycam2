#include "StdAfx.h"
#include "PlotCutStartPoints.h"

#include "../mydraw/mytext.h"
#include "../mydraw/drawpattern.h"
#include "../mydraw/global_draw.h"

#include "global_wire.h"
#include "resource.h"

CPlotCutStartPoints::CPlotCutStartPoints(void)
{
	CString str= _T("**CPlotCutStartPoints-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	InitSetCreateMessage();
	GetData(m_pDArray->GetAtCL(m_pView->layer));
	FindThreadStart();
}


CPlotCutStartPoints::~CPlotCutStartPoints(void)
{
	CString str= _T("**CPlotCutStartPoints-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}


void CPlotCutStartPoints::InitSetCreateMessage()
{
	m_iLBtnCount = 0;
	SetCreateMessage(0,IDS_MESSAGE_CL_23);
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

#define FONT_SIZE_HT 5
#define FONT_LINE_HT 7
void CPlotCutStartPoints::GetData(CClLinkList * pList)
{
	m_bIsDrawLast = TRUE;
	pList->SetUsedCompensation(0,0);
	CString strWrite;
	int no,size;
	double lng_1,lng_2,lng_3,lng_4,pos_top,pos_bottom,step,ht,margin,wf;
	CCl_Group * pGrp;
	pGrp = pList->GetAt(0);
	m_pPoly = new CPolyLine();
	m_pPoly->SetProperty(m_pView);
	((CPolyLine*)m_pPoly)->SetClosed(FALSE);
	((CPolyLine*)m_pPoly)->SetCountinue(FALSE);
	lng_1 = lng_2 = lng_3 = lng_4 = 0;
	CDraw * pDraw;
	CString str;

	size = pList->GetSize();
	size++;
	pos_top = 0;
	ht = 3.5;
	margin = 0.5;
	wf = 0.8;
	step = ht + margin + margin;
	pos_bottom = -size*step;

	pDraw = new CLine();
	pDraw->SetProperty(m_pView);
	pDraw->SetOriginPoint(0,pos_top);
	((CLine*)pDraw)->SetEndPoint(0,pos_bottom);
	((CPolyLine*)m_pPoly)->AddVertex(pDraw);

	no = 1;
	CDPoint pt;
	while(pGrp)
	{ // ¹øÈ£
		str.Format(_T("%d"),no);
		g_RemoveTail_Str(str);
		pDraw = new CMyText(m_pView->color,m_pView->layer);
		pDraw->SetProperty(m_pView);
		pt = CDPoint(0.5,-(no*step) - margin);
		pDraw->SetOriginPoint(pt);
		((CMyText*)pDraw)->SetSecondAlignmentPoint(pt);
		((CMyText*)pDraw)->SetHeight(ht);
		((CMyText*)pDraw)->SetRotationAngle(0);
		((CMyText*)pDraw)->SetWidthFactor(wf);
		((CMyText*)pDraw)->SetJustification(TJ_TOPLEFT);
		((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		pDraw->SetRect();
		((CPolyLine*)m_pPoly)->AddVertex(pDraw);
		if(((CMyText*)pDraw)->GetLngRect_X() > lng_1)
			lng_1 = pDraw->GetLngRect_X();

		no++;
		pGrp = pGrp->m_pNext;
	}
	lng_1 += 2;
	pDraw = new CLine();
	pDraw->SetProperty(m_pView);
	pDraw->SetOriginPoint(lng_1,pos_top);
	((CLine*)pDraw)->SetEndPoint(lng_1,pos_bottom);
	((CPolyLine*)m_pPoly)->AddVertex(pDraw);

	pGrp = pList->GetAt(0);
	no = 1;
	while(pGrp)
	{// X ÁÂÇ¥
		pt = pGrp->GetHomeStartPoint();
		g_Double2Str(3,pt.x,&str);
		pDraw = new CMyText(0,0);
		pDraw->SetProperty(m_pView);
		pt = CDPoint(lng_1+0.5,-(no*step) - margin);
		pDraw->SetOriginPoint(pt);
		((CMyText*)pDraw)->SetSecondAlignmentPoint(CDPoint(lng_1+0.5,-no*3));
		((CMyText*)pDraw)->SetHeight(ht);
		((CMyText*)pDraw)->SetRotationAngle(0);
		((CMyText*)pDraw)->SetWidthFactor(wf);
		((CMyText*)pDraw)->SetJustification(TJ_TOPLEFT);
		((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		pDraw->SetRect();
		((CPolyLine*)m_pPoly)->AddVertex(pDraw);
		if(((CMyText*)pDraw)->GetLngRect_X() > lng_2)
			lng_2 = pDraw->GetLngRect_X();
		no++;
		pGrp = pGrp->m_pNext;
	}

	lng_2 += 2;
	pDraw = new CLine();
	pDraw->SetProperty(m_pView);
	pDraw->SetOriginPoint(lng_1+lng_2,pos_top);
	((CLine*)pDraw)->SetEndPoint(lng_1+lng_2,pos_bottom);
	((CPolyLine*)m_pPoly)->AddVertex(pDraw);

	pGrp = pList->GetAt(0);
	no = 1;
	while(pGrp)
	{
		pt = pGrp->GetHomeStartPoint();
		g_Double2Str(3,pt.y,&str);
		pDraw = new CMyText(0,0);
		pDraw->SetProperty(m_pView);
		pt = CDPoint(lng_1+lng_2+0.5,-(no*step) - margin);
		pDraw->SetOriginPoint(pt);
		((CMyText*)pDraw)->SetSecondAlignmentPoint(pt);
		((CMyText*)pDraw)->SetHeight(ht);
		((CMyText*)pDraw)->SetRotationAngle(0);
		((CMyText*)pDraw)->SetWidthFactor(wf);
		((CMyText*)pDraw)->SetJustification(TJ_TOPLEFT);
		((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		((CMyText*)pDraw)->SetRect();
		((CPolyLine*)m_pPoly)->AddVertex(pDraw);
		if(((CMyText*)pDraw)->GetLngRect_X() > lng_3)
			lng_3 = pDraw->GetLngRect_X();
		no++;
		pGrp = pGrp->m_pNext;
	}

	for(int i=0; i <= 2; i++)
	{
		double posx;
		if(i == 0)
		{
			str = "X";
			posx = lng_1+(lng_2/2);
		}
		else
		{
			str = "Y";
			posx = lng_1+lng_2+(lng_3/2);
		}

		pDraw = new CMyText(m_pView->color,m_pView->layer);
		pDraw->SetProperty(m_pView);
		pDraw->SetOriginPoint(CDPoint(posx,pos_top-margin));
		((CMyText*)pDraw)->SetSecondAlignmentPoint(CDPoint(posx,pos_top-0.25));
		((CMyText*)pDraw)->SetHeight(ht);
		((CMyText*)pDraw)->SetRotationAngle(0);
		((CMyText*)pDraw)->SetWidthFactor(wf);
		((CMyText*)pDraw)->SetJustification(TJ_TOPCENTER);
		((CMyText*)pDraw)->SetText(GetViewHDC(),m_pView,(LPTSTR)(LPCTSTR)str);
		pDraw->SetRect();
		((CPolyLine*)m_pPoly)->AddVertex(pDraw);
		if(((CMyText*)pDraw)->GetLngRect_X() > lng_1)
			lng_1 = pDraw->GetLngRect_X();
	}

	lng_3 += 2.;
	pDraw = new CLine();
	pDraw->SetProperty(m_pView);
	pDraw->SetOriginPoint(lng_1+lng_2+lng_3,pos_top);
	((CLine*)pDraw)->SetEndPoint(lng_1+lng_2+lng_3,pos_bottom);
	((CPolyLine*)m_pPoly)->AddVertex(pDraw);

	for(int i=0; i <= size; i++)
	{
		pDraw = new CLine();
		pDraw->SetProperty(m_pView);
		pDraw->SetOriginPoint(0,-(i*step));
		((CLine*)pDraw)->SetEndPoint(lng_1+lng_2+lng_3,-(i*step));
		((CPolyLine*)m_pPoly)->AddVertex(pDraw);
	}
	m_pDArray->GetAt(m_pPoly->GetLayer())->GetHead()->Add(m_pPoly);
	m_pDArray->m_pUndo->SaveUndo(m_pPoly);
return;
}

void CPlotCutStartPoints::OnLButtonDown(UINT nFlags, CPoint point)
{ 
	if(m_pPoly == NULL) return;
	CDPoint ptPick,ptReal;
	ptReal = point;
	ptReal = ptReal.Screen2Real(m_pView);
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
	m_pPoly->Move(ptPick);
	m_pPoly->SetRect();
	m_pPoly->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pPoly->GetColorRGB());
/*	int cnt,snap;
	if((nFlags & MK_CONTROL) > 0)
		snap = 0;
	else
		snap = m_pView->snap;

	pDraw =	FindItem(snap,point,ptPick,cnt,g_GetDrawItemMask());
	if(cnt >= 0)
	{
		SetROP2(GetViewHDC(),R2_COPYPEN);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
		ptPick.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_TEMP_PICK);
		m_pPoly->Move(ptPick);
		m_pPoly->SetRect();
		m_pPoly->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pPoly->GetColorRGB());
	}
	else
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_CL_ERR_INT);
*/

}
void CPlotCutStartPoints::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	DrawSnapPoint();
	m_ptLastCursor = point;
	glPlotSnapEntity(GetViewHDC(),GetViewHGLRC(),GetViewProperty(),RGB(128,0,0));
}
