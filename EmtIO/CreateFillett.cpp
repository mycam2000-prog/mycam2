#include "StdAfx.h"
#include "resource.h"
#include "LangApply.h"

#include "createdraw.h"

#include "..\mydraw\line.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\circle.h"
#include "..\mydraw\polyline.h"
#include "..\mydraw\lwpolyline.h"
#include "..\mydraw\DrawPattern.h"
#include "..\mydraw\Spline_NURBS.h"
#include "Createfillet.h"

#define FIL_EPS	1.e-9

CCreateFillet::CCreateFillet(void)
{
//	InitSet();
}

CCreateFillet::CCreateFillet(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	CString str= _T("**Fillet-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
//	InitSet();
	m_pUndo = NULL;
	m_bTrim = true;
	m_mode = mode;
	m_modeOffset = 0;
	m_offlng = m_offlng2 = 0;
	m_offlng = g_GetDefaultValue(FIL_RAD);
 	SetType(mode);
	SetCreateMessage(0,IDS_MESSAGE_4);
	SetCreateMessage(1,IDS_MESSAGE_9);
	SetCreateMessage(2,IDS_MESSAGE_10);
//	g_SendMessageGL_VIEW(EMT_SNAP,(PVOID)FIND_NEAR);
	g_SetSnapMode(FALSE);
	FindThreadStart(SEL_ENT_FILLET);
	if(mode == _FILLET)
	{
//		ThreadSuspend();
		SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
	}
	else if((mode == _JOIN) || (mode == _JOIN_CONTINUE))
	{
		m_iLBtnCount = 1;
		m_offlng = m_offlng2 = 0;
		SetItemMask(SEL_ENT_FILLET|MY_SPLINE);
		SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
	}
	else if(mode == _ROUND)
	{
		SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
		m_bTrim = false;
	}
}

CCreateFillet::~CCreateFillet(void)
{
//	LogWrite(_T("CCreateFillet"),_T("End - first"));
//	CWinApp *pApp = AfxGetApp();
//	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("FILLET"),m_stDefault);
	CString str= _T("**Fillet-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

BOOL CCreateFillet::CalcuAngle(double & angStart,double & angEnd)
{
	BOOL bRvs = FALSE;
	double aa1,aa2,aa3 = 0;
	if(angStart >= (PI + PI))
		aa1 = angStart - PI + PI;
  else aa1 = angStart;
  if(angEnd >= (PI + PI))
		aa2 = angEnd - (PI + PI);
  else aa2 = angEnd;
  aa3 = aa2 - aa1;
  if(aa3 < 0) aa3 = aa3 + PI + PI;
  if(aa3 > PI)
	{
		aa1 = angStart;
		angStart = angEnd;
		angEnd = aa1;
		bRvs = TRUE;
	}
	return bRvs;
}

BOOL CCreateFillet::FilletSpline2L(CSpline_NURBS * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd)
{
	CSpline_NURBS * sp1;
	sp1 = NULL;
	std::vector<CDPoint> ptsOut;
	int size = pEle1st->IntersectLine(pEle2nd->GetPoint(),pEle2nd->GetPoint(FALSE),ptsOut);
	if(size == 0)
	{
		bool rt;
		int nolast = pEle1st->GetNoCtrlPoint();
		sp1 = pEle1st->ExtendToLine(pt1st,pEle2nd->GetPoint(),pEle2nd->GetPoint(FALSE));
		if(sp1)
		{
			pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
			sp1->SetEntityHeader(pEle1st->GetEntityHeader());
			sp1->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,sp1->GetColorRGB());
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Extract(pEle1st);
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(sp1);
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pEle1st);
		}
	}
	else
	{
#ifdef _DEBUG
ptsOut[0].glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
#endif
		pEle1st->SplitAt(pt1st,ptsOut[0],&sp1);
		if(sp1 == NULL) return FALSE;
		pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,0);
		sp1->SetEntityHeader(pEle1st->GetEntityHeader());
		sp1->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,sp1->GetColorRGB());
		m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Extract(pEle1st);
		m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(sp1);
		m_pUndo = m_pDArray->m_pUndo->SaveUndo(pEle1st);
	}
	sp1 = NULL;
	return TRUE;
}

BOOL CCreateFillet::FilletL2L(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd)
{
	//LogWrite(_T("CCreateFillet"),_T("Done-L2L"));
	int rt;
	BOOL rt2,rt1,brvs;
	CDPoint ip1,ip2,ptInt;
	double lng,sa,ea;
	CLine off1,off2;
	ELEMENT ele;
	CArc * pArc  = NULL;
	rt = pEle1st->Intersection(pEle2nd,pt1st,ptInt,ele);
	if(rt)
	{
		if(m_bTrim)
		{
			pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
			pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		}

		((CLine*)pEle1st)->Offset(pt2nd,m_offlng,off1);
		((CLine*)pEle2nd)->Offset(pt1st,m_offlng,off2);
		rt = off1.Intersection(&off2,pt1st,m_ptCen,ele);
	  if(m_offlng != 0)
		{
			rt1 = ((CLine*)pEle1st)->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = ((CLine*)pEle2nd)->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);
			brvs = CalcuAngle(sa,ea);
			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
			pArc->SetLayer(pEle1st->GetLayer());
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pArc);
			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
		}
		else
		{
			pArc = NULL;
			ip1 = m_ptCen;
			ip2 = m_ptCen;
			m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		}

		if(m_bTrim)
		{
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Extract(pEle1st);
			m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Extract(pEle2nd);
			m_pUndo->GetHead()->AddUndoDelete(pEle1st);
			m_pUndo->GetHead()->AddUndoDelete(pEle2nd);
			double aa;
			CDraw * pDraw;
			pDraw = pEle1st->CreateEle();
			if(pArc)
			{
				if(brvs == FALSE)
					aa = pArc->GetAngleTangentUnderCut(TRUE);
				else
					aa = pArc->GetAngleTangentUnderCut(FALSE);
			
				pDraw->TrimByTangent(aa,ip1,brvs,TRUE);
			}
			else
				pDraw->DuplicateTrim(pEle1st,pt1st,ip1,ptInt);
//			pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);

			pDraw->SetRect();
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pDraw);
			m_pUndo->GetHead()->AddUndo(pDraw);

			pDraw = pEle2nd->CreateEle();
			if(pArc)
			{
				if(brvs == FALSE)
					aa = pArc->GetAngleTangentUnderCut(FALSE);
				else
					aa = pArc->GetAngleTangentUnderCut(TRUE);
				pDraw->TrimByTangent(aa,ip2,brvs,FALSE);
			}
			else
				pDraw->DuplicateTrim(pEle2nd,pt2nd,ip2,ptInt);
//			pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);
			pDraw->SetRect();
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Add(pDraw);
			m_pUndo->GetHead()->AddUndo(pDraw);
		}
		rt = TRUE;
	}
	else
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
			rt = FALSE;
	}

	//LogWrite(_T("CCreateFillet"),_T("Done-L2LEnd"));
	return rt;
}
BOOL CCreateFillet::FilletC2C(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd)
{
	//LogWrite(_T("CCreateFillet"),_T("Done-C2C"));
	int rt,rtint;
	BOOL rt2,rt1;
	CDPoint ip1,ip2,ptInt2,ptInt3;
	double lng,sa,ea;
	ELEMENT ele;
	CCircle off1,off2;
	CLine linetemp;
	rtint = pEle1st->Intersection(pEle2nd,pt1st,ptInt2,ele);
	if(rtint != 0)
	{
		ptInt3 = ptInt2;
	}
	else
	{
		linetemp.SetPoint(pEle1st->GetOriginPoint());
		linetemp.SetPoint(pEle2nd->GetOriginPoint(),FALSE);
		rtint = pEle1st->Intersection(&linetemp,pt1st,ptInt2,ele);
		rtint = pEle2nd->Intersection(&linetemp,pt2nd,ptInt3,ele);
	}
	((CCircle*)pEle1st)->Offset(pt2nd,m_offlng,off1);
	((CCircle*)pEle2nd)->Offset(pt1st,m_offlng,off2);
	rt = off1.Intersection(&off2,pt1st,m_ptCen,ele);
	if(rt)
	{
#ifdef _DEBUG
	m_ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,255);
#endif
		if(rtint == 0)
		{
			ptInt2 = m_ptCen;
			ptInt3 = m_ptCen;
		}
		if(m_offlng != 0)
		{
			rt1 = pEle1st->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = pEle2nd->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);
			CalcuAngle(sa,ea);
			CDraw * pArc;
			pArc = new CArc (m_pView,m_ptCen,m_offlng,sa,ea);
			pArc->SetLayer(pEle1st->GetLayer());
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pArc);
//			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
//			pArc->SetLTypeAndLayer(&m_pDArray->m_Table);
			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
		}
		else
		{
			ip1 = m_ptCen;
			ip2 = m_ptCen;
			m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		}

		if(m_bTrim)
		{
			if(pEle1st->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(pEle1st);
				m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Extract(pEle1st);
				pEle1st->ClearSelect();
				pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				CDraw * pDraw;
				pDraw = pEle1st->CreateEle();
				pDraw->DuplicateTrim(pEle1st,pt1st,ip1,ptInt2);
				pDraw->SetRect();
//				pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);
				m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
			else
			{
				pEle1st->ClearSelect();
				pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle1st->GetColor(0));
			}

			if(pEle2nd->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(pEle2nd);
				m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Extract(pEle2nd);
				pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				CDraw * pDraw;
				pDraw = pEle2nd->CreateEle();
				pDraw->DuplicateTrim(pEle2nd,pt2nd,ip2,ptInt3);
				pDraw->SetRect();
				m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
		}
		rt = TRUE;
	}
	else
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
			rt = FALSE;
	}
	return rt;
}

BOOL CCreateFillet::FilletL2C(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd,BOOL rvs)
{
	//LogWrite(_T("CCreateFillet"),_T("Done-L2C"));
	CLine off1;
	CCircle off2;
	int rt,rtint;
	BOOL rt2,rt1;
	CDPoint ip1,ip2,ptInt2,ptInt3;
	double lng,sa,ea;
	ELEMENT ele;
	CArc * pArc = NULL;
	BOOL brvs;
	CLine linetemp;

	rtint = pEle1st->Intersection(pEle2nd,pt1st,ptInt2,ele);
	if(rtint == 0)
	{
		pEle1st->IsPtOnLine(pEle2nd->GetOriginPoint(),ptInt2,lng);
		linetemp.SetPoint(ptInt2);
		linetemp.SetPoint(pEle2nd->GetOriginPoint(),FALSE);
		rtint = pEle2nd->Intersection(&linetemp,ptInt2,ptInt3,ele);
	}
	else if(rtint == 1)
	{
		ptInt3 = ptInt2;
	}
	else
	{
		if(pt2nd.Length(ele.Strp) < pt2nd.Length(ele.Endp))
			ptInt3 = ele.Strp;
		else
			ptInt3 = ele.Endp;
	}

	((CLine*)pEle1st)->Offset(pt2nd,m_offlng,off1);
	((CCircle*)pEle2nd)->Offset(pt1st,m_offlng,off2);
	rt = off1.Intersection(&off2,pt2nd,m_ptCen,ele);
	if(rt)
	{
#ifdef _DEBUG
	m_ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,255);
#endif
		if(rtint == 0)
		{
			ptInt2 = m_ptCen;
			ptInt3 = m_ptCen;
		}
		if(m_offlng != 0)
		{
			rt1 = ((CLine*)pEle1st)->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = ((CArc*)pEle2nd)->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);

			brvs = CalcuAngle(sa,ea);
			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
			pArc->SetLayer(pEle1st->GetLayer());
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pArc);
			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
		}
		else
		{
			pArc = NULL;
			ip1 = m_ptCen;
			ip2 = m_ptCen;
			m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		}

		if(m_bTrim)
		{
			m_pUndo->GetHead()->AddUndoDelete(pEle1st);
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Extract(pEle1st);
			pEle1st->ClearSelect();
			pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
			CDraw * pDraw;
			pDraw = pEle1st->CreateEle();
			if(pArc)
			{
				double aa;
				if(brvs == FALSE)
					aa = pArc->GetAngleTangentUnderCut(TRUE);
				else
					aa = pArc->GetAngleTangentUnderCut(FALSE);
				pDraw->TrimByTangent(aa,ip1,brvs,TRUE);
			}
			else
				pDraw->DuplicateTrim(pEle1st,pt1st,ip1,ptInt2);

			pDraw->SetRect();
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pDraw);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			m_pUndo->GetHead()->AddUndo(pDraw);

			if(pEle2nd->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(pEle2nd);
				m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Extract(pEle2nd);
				pEle2nd->ClearSelect();
				pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);

				CDraw * pDraw;
				pDraw = pEle2nd->CreateEle();
				pDraw->DuplicateTrim(pEle2nd,pt2nd,ip2,ptInt3);
				pDraw->SetRect();
				m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
			else
			{
				pEle2nd->ClearSelect();
//				pEle2nd->PlotEntity(m_pView,GetViewHDC(),pEle1st->GetColor(0));
			}
			if(rvs == TRUE)
			{
				CDraw * pTemp;
				pTemp = m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->GetTail()->GetPre();
				m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Extract(pTemp);
				m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Add(pTemp);
#ifdef _DEBUG
//			pTemp = m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->GetTail();
//			pTemp->GetPre()->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,00));
//			pTemp->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(2550,0,00));
#endif
			}
		}
////////////  라운딩 원호의 시작각을 얻어낸다.
		rt = TRUE;
	}
	else
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
			rt = FALSE;
	}
	//LogWrite(_T("CCreateFillet"),_T("Done-L2CEnd"));
	return rt;
}

BOOL CCreateFillet::FilletPLINE2L(CDraw * pEle1st,CDraw * pEle2nd,CDPoint pt1st,CDPoint pt2nd)
{
	//LogWrite(_T("CCreateFillet"),_T("Done-L2C"));
	CDraw * pLine;
	CLine off2;
	int rt,rtint;
	BOOL rt2,rt1;
	CDPoint ip1,ip2,ptInt2,ptInt3;
	double lng,sa,ea;
	ELEMENT ele;

	CLine linetemp;

	rtint = pEle1st->Intersection(pEle2nd,pt1st,ptInt2,ele);
#ifdef _DEBUG
	ptInt2.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,255);
#endif
	if(rtint != 0)
	{
		ptInt3 = ptInt2;
	}
	else
	{
		pEle1st->IsPtOnLine(pEle2nd->GetOriginPoint(),ptInt2,lng);
		linetemp.SetPoint(ptInt2);
		linetemp.SetPoint(pEle2nd->GetOriginPoint(),FALSE);
		rtint = pEle2nd->Intersection(&linetemp,ptInt2,ptInt3,ele);
	}
	pLine = ((CLWPolyLine*)pEle1st)->Offset(pt2nd,m_offlng);
	((CLine*)pEle2nd)->Offset(pt1st,m_offlng,off2);
	rt = pLine->Intersection(&off2,pt2nd,m_ptCen,ele);
	if(rt)
	{
#ifdef _DEBUG
	m_ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,255);
#endif
		if(rtint == 0)
		{
			ptInt2 = m_ptCen;
			ptInt3 = m_ptCen;
		}
		if(m_offlng != 0)
		{
			rt1 = ((CLine*)pEle1st)->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = ((CArc*)pEle2nd)->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);

			CalcuAngle(sa,ea);
			CDraw * pArc;
			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
			pArc->SetLayer(pEle1st->GetLayer());
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pArc);
			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
		}
		else
		{
			ip1 = m_ptCen;
			ip2 = m_ptCen;
			m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		}

		if(m_bTrim)
		{
			m_pUndo->GetHead()->AddUndoDelete(pEle1st);
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Extract(pEle1st);
			pEle1st->ClearSelect();
			pEle1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);

			CDraw * pDraw;
			pDraw = pEle1st->CreateEle();
			pDraw->DuplicateTrim(pEle1st,pt1st,ip1,ptInt2);
			pDraw->SetRect();
			m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pDraw);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			m_pUndo->GetHead()->AddUndo(pDraw);

			if(pEle2nd->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(pEle2nd);
				m_pDArray->GetAt(pEle2nd->GetLayer())->GetHead()->Extract(pEle2nd);
				pEle2nd->ClearSelect();
				pEle2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);

				CDraw * pDraw;
				pDraw = pEle2nd->CreateEle();
				pDraw->DuplicateTrim(pEle2nd,pt2nd,ip2,ptInt3);
				pDraw->SetRect();
				m_pDArray->GetAt(pEle1st->GetLayer())->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
			else
			{
				pEle2nd->ClearSelect();
				pEle2nd->PlotEntity(m_pView,GetViewHDC(),pEle1st->GetColor(0));
			}
		}
//		delete pLine;
////////////  라운딩 원호의 시작각을 얻어낸다.
		rt = TRUE;
	}
	else
	{
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
			rt = FALSE;
	}
	//LogWrite(_T("CCreateFillet"),_T("Done-L2CEnd"));
	return rt;
}

//////////////////////////////////////////////////////////////////////////
//
//  [ 알고리즘 ]
//   1) 두 요소를 각각 ±rad 오프셋한다.
//      - 직선   -> 평행선 2개
//      - 원/원호 -> 반경 r+rad, |r-rad| 의 동심원 2개
//   2) 오프셋끼리 교차시킨 점이 필렛 원의 중심 후보(최대 8개).
//   3) 각 후보에 대해 요소 위 접점을 구하고
//      - 접선 조건
//      - 원호 각도 범위(원호 요소일 때)
//      를 검사해 걸러낸다.
//   4) 남은 후보 중 선택 좌표에 가장 가까운 해를 채택한다.
//   5) 회전방향은 1차 -> 2차 순서로 도는 작은 호(180도 이하)로 정한다.
//      클릭 위치는 4)에만 관여하고 5)에는 관여하지 않으므로
//      요소의 어느 지점을 클릭해도 같은 호가 나온다.
//
//  MyCAM2 제약에 맞춰 std::sort 를 쓰지 않고 선형 최소 탐색을 사용하며,
//  후보는 std::vector 가 아닌 고정 배열로 처리한다.
//
//////////////////////////////////////////////////////////////////////////

//======================================================================
//  저수준 기하
//======================================================================

CDPoint CCreateFillet::MakePt(double x, double y, double z)
{
	return CDPoint(x, y, z);
}

double CCreateFillet::Dist(CDPoint a, CDPoint b)
{
	double dx = b.x - a.x;
	double dy = b.y - a.y;
	return sqrt(dx * dx + dy * dy);
}

double CCreateFillet::NormAng(double a)
{
	while (a <  0.0)		a += 2.0 * PI;
	while (a >= 2.0 * PI)	a -= 2.0 * PI;
	return a;
}

double CCreateFillet::AngleAt(CDPoint ptCen, CDPoint pt)
{
	return NormAng(atan2(pt.y - ptCen.y, pt.x - ptCen.x));
}

BOOL CCreateFillet::UnitVec(CDPoint a, CDPoint b, double & ux, double & uy)
{
	double dx = b.x - a.x;
	double dy = b.y - a.y;
	double d  = sqrt(dx * dx + dy * dy);
	if (d < FIL_EPS) { ux = 0.0; uy = 0.0; return FALSE; }
	ux = dx / d;
	uy = dy / d;
	return TRUE;
}

CDPoint CCreateFillet::FootOnLine(CDPoint a, CDPoint b, CDPoint p)
{
	double dx = b.x - a.x;
	double dy = b.y - a.y;
	double dd = dx * dx + dy * dy;
	if (dd < FIL_EPS) return a;

	double t = ((p.x - a.x) * dx + (p.y - a.y) * dy) / dd;
	return MakePt(a.x + dx * t, a.y + dy * t, a.z);
}

BOOL CCreateFillet::IntLineLine(CDPoint p1, CDPoint p2, CDPoint p3, CDPoint p4, CDPoint & ptInt)
{
	double den = (p2.x - p1.x) * (p4.y - p3.y) - (p2.y - p1.y) * (p4.x - p3.x);
	if (fabs(den) < FIL_EPS) return FALSE;		// 평행

	double t = ((p3.x - p1.x) * (p4.y - p3.y) - (p3.y - p1.y) * (p4.x - p3.x)) / den;
	ptInt = MakePt(p1.x + (p2.x - p1.x) * t, p1.y + (p2.y - p1.y) * t, p1.z);
	return TRUE;
}

int CCreateFillet::IntLineCircle(CDPoint a, CDPoint b, CDPoint ptC, double r, CDPoint * pInt2)
{
	double ux, uy;
	if (!UnitVec(a, b, ux, uy)) return 0;

	double t = (ptC.x - a.x) * ux + (ptC.y - a.y) * uy;
	CDPoint f = MakePt(a.x + ux * t, a.y + uy * t, a.z);

	double d = Dist(ptC, f);
	if (d > r + ZERO) return 0;

	double h2 = r * r - d * d;
	if (h2 < 0.0) h2 = 0.0;
	double h = sqrt(h2);

	if (h < ZERO)
	{
		pInt2[0] = f;
		return 1;
	}
	pInt2[0] = MakePt(f.x + ux * h, f.y + uy * h, a.z);
	pInt2[1] = MakePt(f.x - ux * h, f.y - uy * h, a.z);
	return 2;
}

int CCreateFillet::IntCircleCircle(CDPoint c1, double r1, CDPoint c2, double r2, CDPoint * pInt2)
{
	double d = Dist(c1, c2);
	if (d < FIL_EPS) return 0;					// 동심
	if (d > r1 + r2 + ZERO) return 0;			// 떨어짐
	if (d < fabs(r1 - r2) - ZERO) return 0;		// 포함

	double a = (d * d + r1 * r1 - r2 * r2) / (2.0 * d);
	double h2 = r1 * r1 - a * a;
	if (h2 < 0.0) h2 = 0.0;
	double h = sqrt(h2);

	double ux = (c2.x - c1.x) / d;
	double uy = (c2.y - c1.y) / d;
	CDPoint m = MakePt(c1.x + ux * a, c1.y + uy * a, c1.z);

	if (h < ZERO)
	{
		pInt2[0] = m;
		return 1;
	}
	pInt2[0] = MakePt(m.x - uy * h, m.y + ux * h, c1.z);
	pInt2[1] = MakePt(m.x + uy * h, m.y - ux * h, c1.z);
	return 2;
}

//======================================================================
//  요소 정보 추출
//======================================================================
BOOL CCreateFillet::GetElem(CDraw * pDraw, CDPoint ptPick, FILELEM & ele)
{
	if (pDraw == NULL) return FALSE;

	UINT bits = pDraw->GetShapeTypeBits();

	ele.ptPick = ptPick;
	ele.rad    = 0.;
	ele.dir    = DIR_CCW;

	if (bits & MY_LINE)
	{
		CLine * pLine = (CLine *)pDraw;
		ele.type = MY_LINE;
		ele.ptS  = pLine->GetStartPoint();
		ele.ptE  = pLine->GetEndPoint();
		return (Dist(ele.ptS, ele.ptE) > FIL_EPS) ? TRUE : FALSE;
	}

	if (bits & MY_ARC)
	{
		CArc * pArc = (CArc *)pDraw;
		ele.type = MY_ARC;
		ele.ptC  = pArc->GetOriginPoint();
		ele.rad  = pArc->GetRadius();
		ele.ptS  = pArc->GetStartPoint();
		ele.ptE  = pArc->GetEndPoint();
		ele.dir  = pArc->GetDir();
		return (ele.rad > FIL_EPS) ? TRUE : FALSE;
	}

	if (bits & MY_CIRCLE)
	{
		CCircle * pCir = (CCircle *)pDraw;
		ele.type = MY_CIRCLE;
		ele.ptC  = pCir->GetOriginPoint();
		ele.rad  = pCir->GetRadius();
		ele.ptS  = ele.ptC;
		ele.ptE  = ele.ptC;
		return (ele.rad > FIL_EPS) ? TRUE : FALSE;
	}

	return FALSE;		// 지원하지 않는 요소
}

//======================================================================
//  pt 가 요소의 어느 쪽에 있는가
//    직선   : +1 / -1 (외적 부호),  0 = 직선 위
//    원,원호: +1 = 바깥, -1 = 안쪽, 0 = 원주 위
//
//  필렛 반경과 무관한 판정이므로 중심 후보를 고르는 기준으로 쓴다.
//======================================================================
int CCreateFillet::SideOf(const FILELEM & ele, CDPoint pt)
{
	if (ele.type == MY_LINE)
	{
		double dx = ele.ptE.x - ele.ptS.x;
		double dy = ele.ptE.y - ele.ptS.y;
		double dl = sqrt(dx * dx + dy * dy);
		if (dl < FIL_EPS) return 0;

		double cr = (dx * (pt.y - ele.ptS.y) - dy * (pt.x - ele.ptS.x)) / dl;

		if (cr >  ZERO_3) return  1;
		if (cr < -ZERO_3) return -1;
		return 0;
	}

	double d = Dist(ele.ptC, pt) - ele.rad;

	if (d >  ZERO_3) return  1;
	if (d < -ZERO_3) return -1;
	return 0;
}

//======================================================================
//  요소의 양 끝점을 한 번에 지정
//    SetPoint(pt, bStart) 는 클래스마다 시작/끝 해석이 다를 수 있으므로
//    타입별 전용 함수를 쓴다.
//======================================================================
BOOL CCreateFillet::SetElemEnds(CDraw * pDraw, CDPoint ptStart, CDPoint ptEnd)
{
	if (pDraw == NULL) return FALSE;

	UINT bits = pDraw->GetShapeTypeBits();

	if (bits & MY_LINE)
	{
		CLine * pLine = (CLine *)pDraw;
		pLine->SetStartPoint(ptStart);
		pLine->SetEndPoint(ptEnd);
	}
	else if (bits & MY_ARC)
	{
		CArc * pArc = (CArc *)pDraw;
		pArc->SetAngle(ptStart, ptEnd);		// 중심/반경/방향은 그대로
	}
	else
	{
		return FALSE;						// 완전 원 등은 대상 아님
	}

	pDraw->SetRect();
	pDraw->SetDisplayDirty();				// 캐시된 표시 리스트 무효화
	return TRUE;
}

//======================================================================
//  pt 가 요소의 현재 구간 안에 있는가
//    트림 결과가 선택한 쪽을 남겼는지 검증하는 데 쓴다.
//======================================================================
BOOL CCreateFillet::ElemContains(CDraw * pDraw, CDPoint pt)
{
	FILELEM ele;
	if (!GetElem(pDraw, pt, ele)) return FALSE;

	if (ele.type == MY_CIRCLE) return TRUE;

	if (ele.type == MY_LINE)
	{
		double ux, uy;
		if (!UnitVec(ele.ptS, ele.ptE, ux, uy)) return FALSE;

		double len = Dist(ele.ptS, ele.ptE);
		double t   = (pt.x - ele.ptS.x) * ux + (pt.y - ele.ptS.y) * uy;

		return (t >= -ZERO_3 && t <= len + ZERO_3) ? TRUE : FALSE;
	}

	double sw  = ArcSweep(ele);
	double tol = ZERO_3 / (ele.rad * sw + FIL_EPS);
	if (tol < 1.e-9) tol = 1.e-9;

	return (ArcParam(ele, pt) <= 1.0 + tol) ? TRUE : FALSE;
}

//======================================================================
//  pt 에서 요소까지의 거리 (직선은 무한직선, 원호는 전체 원 기준)
//======================================================================
double CCreateFillet::DistToElem(const FILELEM & ele, CDPoint pt)
{
	if (ele.type == MY_LINE)
		return Dist(pt, FootOnLine(ele.ptS, ele.ptE, pt));

	return fabs(Dist(ele.ptC, pt) - ele.rad);
}

//======================================================================
//  접점을 쓰려면 요소를 얼마나 연장해야 하는가 (범위 안이면 0)
//    직선 : 선분 끝에서 접점까지의 거리
//    원호 : 원호 끝에서 접점까지의 호 길이 (가까운 쪽)
//    원   : 항상 0
//======================================================================
double CCreateFillet::ExtendAmount(const FILELEM & ele, CDPoint pt)
{
	if (ele.type == MY_CIRCLE) return 0.;

	if (ele.type == MY_LINE)
	{
		double ux, uy;
		if (!UnitVec(ele.ptS, ele.ptE, ux, uy)) return 0.;

		double len = Dist(ele.ptS, ele.ptE);
		double t   = (pt.x - ele.ptS.x) * ux + (pt.y - ele.ptS.y) * uy;

		if (t < 0.)    return -t;
		if (t > len)   return t - len;
		return 0.;
	}

	double sw = ArcSweep(ele);
	double u  = ArcParam(ele, pt);
	if (u <= 1.) return 0.;

	double dFwd = (u - 1.) * sw * ele.rad;			// 끝점 너머로 연장
	double dBwd = (2. * PI - u * sw) * ele.rad;		// 시작점 앞으로 연장
	return (dFwd <= dBwd) ? dFwd : dBwd;
}

//======================================================================
//  원호 파라미터 (각도 단위에 의존하지 않고 시작점/끝점/dir 로 계산)
//======================================================================
double CCreateFillet::ArcSweep(const FILELEM & ele)
{
	if (ele.type == MY_CIRCLE) return 2.0 * PI;

	double a0 = AngleAt(ele.ptC, ele.ptS);
	double a1 = AngleAt(ele.ptC, ele.ptE);

	double sw = (ele.dir == DIR_CCW) ? NormAng(a1 - a0) : NormAng(a0 - a1);
	if (sw < 1.e-12) sw = 2.0 * PI;		// 시작 = 끝 이면 완전 원으로 간주
	return sw;
}

double CCreateFillet::ArcParam(const FILELEM & ele, CDPoint pt)
{
	double sw = ArcSweep(ele);
	if (sw < FIL_EPS) return 0.0;

	double a0 = AngleAt(ele.ptC, ele.ptS);
	double ap = AngleAt(ele.ptC, pt);

	double d = (ele.dir == DIR_CCW) ? NormAng(ap - a0) : NormAng(a0 - ap);
	if (d > 2.0 * PI - 1.e-12) d = 0.0;
	return d / sw;
}

BOOL CCreateFillet::ArcInRange(const FILELEM & ele, CDPoint pt)
{
	if (ele.type != MY_ARC) return TRUE;

	double sw  = ArcSweep(ele);
	double tol = ZERO_7 / (ele.rad * sw + FIL_EPS);		// 호길이 공차 -> 파라미터 공차
	if (tol < 1.e-9) tol = 1.e-9;

	return (ArcParam(ele, pt) <= 1.0 + tol) ? TRUE : FALSE;
}

//  선택 좌표가 원호 범위 밖이면 가까운 끝으로 보정
double CCreateFillet::ClampParam(const FILELEM & ele, double u)
{
	if (u <= 1.0) return u;

	double sw   = ArcSweep(ele);
	double dFwd = u - 1.0;
	double dBwd = (2.0 * PI / sw) - u;
	return (dFwd <= dBwd) ? 1.0 : 0.0;
}

//======================================================================
//  오프셋 생성
//======================================================================
int CCreateFillet::BuildOffset(const FILELEM & ele, double rad, FILOFS * pOfs2)
{
	int n = 0;

	if (ele.type == MY_LINE)
	{
		double ux, uy;
		if (!UnitVec(ele.ptS, ele.ptE, ux, uy)) return 0;

		double nx = -uy;
		double ny =  ux;

		int i;
		for (i = 0; i < 2; i++)
		{
			double s = (i == 0) ? rad : -rad;
			pOfs2[n].type = 0;
			pOfs2[n].a = MakePt(ele.ptS.x + nx * s, ele.ptS.y + ny * s, ele.ptS.z);
			pOfs2[n].b = MakePt(ele.ptE.x + nx * s, ele.ptE.y + ny * s, ele.ptE.z);
			n++;
		}
		return n;
	}

	if (ele.rad < FIL_EPS) return 0;

	pOfs2[n].type = 1;
	pOfs2[n].c    = ele.ptC;
	pOfs2[n].r    = ele.rad + rad;
	n++;

	double rin = fabs(ele.rad - rad);
	if (rin > FIL_EPS)
	{
		pOfs2[n].type = 1;
		pOfs2[n].c    = ele.ptC;
		pOfs2[n].r    = rin;
		n++;
	}
	return n;
}

//======================================================================
//  후보 중심 -> 요소 위 접점
//======================================================================
BOOL CCreateFillet::TangentPoint(const FILELEM & ele, CDPoint ptCen, CDPoint & ptTan)
{
	if (ele.type == MY_LINE)
	{
		ptTan = FootOnLine(ele.ptS, ele.ptE, ptCen);
		return TRUE;
	}

	double vx = ptCen.x - ele.ptC.x;
	double vy = ptCen.y - ele.ptC.y;
	double vl = sqrt(vx * vx + vy * vy);
	if (vl < FIL_EPS) return FALSE;			// 동심 -> 접점 결정 불가

	ptTan = MakePt(ele.ptC.x + vx / vl * ele.rad,
				   ele.ptC.y + vy / vl * ele.rad, ele.ptC.z);
	return TRUE;
}

//======================================================================
//  두 요소의 교점 (직선은 무한직선, 원호는 전체 원 기준)
//======================================================================
int CCreateFillet::IntersectElem(const FILELEM & e1, const FILELEM & e2, CDPoint * pOut2)
{
	if (e1.type == MY_LINE && e2.type == MY_LINE)
	{
		if (IntLineLine(e1.ptS, e1.ptE, e2.ptS, e2.ptE, pOut2[0])) return 1;
		return 0;
	}

	if (e1.type == MY_LINE)
		return IntLineCircle(e1.ptS, e1.ptE, e2.ptC, e2.rad, pOut2);

	if (e2.type == MY_LINE)
		return IntLineCircle(e2.ptS, e2.ptE, e1.ptC, e1.rad, pOut2);

	return IntCircleCircle(e1.ptC, e1.rad, e2.ptC, e2.rad, pOut2);
}

//======================================================================
//  회전방향 결정
//    선택 순서에 따라 ptTan1 -> ptTan2 로 진행하는 원호를 만든다.
//    두 접점 사이에는 CCW 호와 CW 호가 하나씩 있는데
//    기본은 180도 이하인 쪽(작은 호)을 쓴다.
//
//    ※ 클릭 위치는 중심 후보를 고르는 데에만 쓰고 방향에는 쓰지 않는다.
//       (요소의 어느 지점을 클릭해도 같은 호가 나오도록)
//======================================================================
int CCreateFillet::ArcDirection(CDPoint ptCen, CDPoint ptTan1, CDPoint ptTan2, BOOL bLargeArc)
{
	double a1 = AngleAt(ptCen, ptTan1);
	double a2 = AngleAt(ptCen, ptTan2);

	double swCCW = NormAng(a2 - a1);		// CCW 로 돌 때의 스윕각

	BOOL bCCWisSmall = (swCCW <= PI) ? TRUE : FALSE;

	if (bLargeArc)	return bCCWisSmall ? DIR_CW  : DIR_CCW;
	return            bCCWisSmall ? DIR_CCW : DIR_CW;
}

//======================================================================
//  필렛 계산
//======================================================================
int CCreateFillet::Solve(CDraw * p1st, CDPoint pt1st,
				   CDraw * p2nd, CDPoint pt2nd, double rad,
				   CDPoint & ptCen, CDPoint & ptTan1, CDPoint & ptTan2, int & dir,
				   BOOL bLargeArc)
{
	// 반경 0 : 원호 없이 교점에서 잇는다
	if (rad < FIL_EPS)
	{
		int nRet = Connect(p1st, pt1st, p2nd, pt2nd, ptCen, FALSE);
		ptTan1 = ptCen;
		ptTan2 = ptCen;
		dir    = DIR_CCW;
		return nRet;
	}

	FILELEM e1, e2;
	if (!GetElem(p1st, pt1st, e1)) return FILLET_ERR_ELEMENT;
	if (!GetElem(p2nd, pt2nd, e2)) return FILLET_ERR_ELEMENT;

	//--------------------------------------------------
	//  1) 오프셋 생성
	//--------------------------------------------------
	FILOFS o1[2], o2[2];
	int n1 = BuildOffset(e1, rad, o1);
	int n2 = BuildOffset(e2, rad, o2);
	if (n1 == 0 || n2 == 0) return FILLET_ERR_ELEMENT;

	//--------------------------------------------------
	//  2) 오프셋 교차 -> 중심 후보 (최대 8개)
	//--------------------------------------------------
	CDPoint cand[8];
	int nCand = 0;

	int i, j, k;
	for (i = 0; i < n1; i++)
	{
		for (j = 0; j < n2; j++)
		{
			CDPoint ptHit[2];
			int nHit = 0;

			if (o1[i].type == 0 && o2[j].type == 0)
			{
				if (IntLineLine(o1[i].a, o1[i].b, o2[j].a, o2[j].b, ptHit[0])) nHit = 1;
			}
			else if (o1[i].type == 0 && o2[j].type == 1)
			{
				nHit = IntLineCircle(o1[i].a, o1[i].b, o2[j].c, o2[j].r, ptHit);
			}
			else if (o1[i].type == 1 && o2[j].type == 0)
			{
				nHit = IntLineCircle(o2[j].a, o2[j].b, o1[i].c, o1[i].r, ptHit);
			}
			else
			{
				nHit = IntCircleCircle(o1[i].c, o1[i].r, o2[j].c, o2[j].r, ptHit);
			}

			for (k = 0; k < nHit; k++)
			{
				if (nCand < 8) cand[nCand++] = ptHit[k];
			}
		}
	}

	if (nCand == 0)
	{
		if (e1.type == MY_LINE && e2.type == MY_LINE) return FILLET_ERR_PARALLEL;
		return FILLET_ERR_NOSOLUTION;
	}

	//--------------------------------------------------
	//  3) 후보 검증 + 4) 최적 후보 선택
	//     (std::sort 미사용 - 선형 최소 탐색)
	//--------------------------------------------------
	double tolT = ZERO * 10.0 * (1.0 + rad);

	int     nBest = -1;
	double  dBest = 0.;
	CDPoint ptBest1, ptBest2;

	// 상대 요소의 클릭 좌표가 놓인 쪽 (반경과 무관)
	int nSide1 = SideOf(e1, e2.ptPick);
	int nSide2 = SideOf(e2, e1.ptPick);

	// nPass 0 : 쪽 판정을 만족하는 해만
	// nPass 1 : (해가 하나도 없을 때) 쪽 판정을 뺀 폴백
	//
	//   점수 = 클릭 좌표까지의 거리 + 요소를 연장해야 하는 길이
	//   범위 안 해를 선호하되, 가까운 해를 멀리 있는 해가 이기지는 못한다.
	int nPass;
	for (nPass = 0; nPass < 2 && nBest < 0; nPass++)
	{
		for (i = 0; i < nCand; i++)
		{
			CDPoint t1, t2;
			if (!TangentPoint(e1, cand[i], t1)) continue;
			if (!TangentPoint(e2, cand[i], t2)) continue;

			// 접선 조건
			if (fabs(Dist(cand[i], t1) - rad) > tolT) continue;
			if (fabs(Dist(cand[i], t2) - rad) > tolT) continue;

			// 중심이 놓인 쪽이 클릭 좌표가 가리키는 쪽과 같아야 한다
			if (nPass == 0)
			{
				int nc1 = SideOf(e1, cand[i]);
				int nc2 = SideOf(e2, cand[i]);
				if (nSide1 != 0 && nc1 != 0 && nc1 != nSide1) continue;
				if (nSide2 != 0 && nc2 != 0 && nc2 != nSide2) continue;
			}

			double sc = Dist(t1, e1.ptPick) + Dist(t2, e2.ptPick)
					  + ExtendAmount(e1, t1) + ExtendAmount(e2, t2);

			if (nBest < 0 || sc < dBest)
			{
				nBest   = i;
				dBest   = sc;
				ptBest1 = t1;
				ptBest2 = t2;
			}
		}
	}

	if (nBest < 0) return FILLET_ERR_NOSOLUTION;

	double z = p1st->GetOriginPoint().z;

	ptCen  = MakePt(cand[nBest].x, cand[nBest].y, z);
	ptTan1 = MakePt(ptBest1.x, ptBest1.y, z);
	ptTan2 = MakePt(ptBest2.x, ptBest2.y, z);
	dir    = ArcDirection(ptCen, ptTan1, ptTan2, bLargeArc);

	return FILLET_OK;
}

//======================================================================
//  필렛 원호 생성
//======================================================================
CArc * CCreateFillet::Create(CDraw * p1st, CDPoint pt1st,
					   CDraw * p2nd, CDPoint pt2nd,
					   double rad, int & dir,
					   CDPoint & ptTan1, CDPoint & ptTan2,
					   int * pErr, BOOL bLargeArc)
{
	CDPoint ptCen;
	dir = DIR_CCW;

	int nRet = Solve(p1st, pt1st, p2nd, pt2nd, rad, ptCen, ptTan1, ptTan2, dir, bLargeArc);
	if (pErr) *pErr = nRet;
	if (nRet != FILLET_OK) return NULL;		// 반경 0 이면 FILLET_OK_NOARC + NULL

	CArc * pArc = new CArc(p1st->GetColorNo(), (int)p1st->GetLayer(),
						   ptCen, rad, ptTan1, ptTan2, dir);
	if (pArc == NULL) return NULL;

	pArc->SetLineType(p1st->GetLineType());
	pArc->SetRect();
	return pArc;
}

//======================================================================
//  필렛 원호 생성 + 두 요소 트림
//======================================================================
CArc * CCreateFillet::CreateTrim(CDraw * p1st, CDPoint pt1st,
						   CDraw * p2nd, CDPoint pt2nd,
						   double rad, int & dir,
						   CDPoint & ptTan1, CDPoint & ptTan2,
						   int * pErr, BOOL bLargeArc)
{
	CDPoint ptCen;
	dir = DIR_CCW;

	// 반경 0 : 원호 없이 교점까지 연장/트림
	if (rad < FIL_EPS)
	{
		int nCon = Connect(p1st, pt1st, p2nd, pt2nd, ptCen, TRUE);
		ptTan1 = ptCen;
		ptTan2 = ptCen;
		dir    = DIR_CCW;
		if (pErr) *pErr = nCon;
		return NULL;
	}

	int nRet = Solve(p1st, pt1st, p2nd, pt2nd, rad, ptCen, ptTan1, ptTan2, dir, bLargeArc);
	if (pErr) *pErr = nRet;
	if (nRet != FILLET_OK) return NULL;

	CArc * pArc = new CArc(p1st->GetColorNo(), (int)p1st->GetLayer(),
						   ptCen, rad, ptTan1, ptTan2, dir);
	if (pArc == NULL) return NULL;

	pArc->SetLineType(p1st->GetLineType());
	pArc->SetRect();

	TrimBoth(p1st, p2nd, ptTan1, ptTan2);

	return pArc;
}

//======================================================================
//  요소 트림 (AutoCAD 방식)
//
//    필렛 원호는 코너를 대체한다. 따라서 각 요소에서 버려야 할 부분은
//    "접점에서 코너를 향한 쪽" 이고, 남겨야 할 부분은 그 반대쪽이다.
//
//    코너 방향은 상대 요소의 접점이 어느 쪽에 있는지로 판정한다.
//      d = (상대접점 - 내접점) . (내 요소의 진행방향)
//      d > 0 이면 코너는 진행방향 쪽 -> 그 반대쪽(앞부분)을 남긴다
//
//    접점이 요소 범위 밖이어도 그대로 적용해 요소를 연장한다.
//    클릭 위치, 선택 순서, 원호 회전방향에 의존하지 않는다.
//======================================================================
BOOL CCreateFillet::Trim(CDraw * pDraw, CDPoint ptTan, CDPoint ptTanOther)
{
	FILELEM ele;
	if (!GetElem(pDraw, ptTan, ele)) return FALSE;
	if (ele.type == MY_CIRCLE) return FALSE;		// 완전 원은 자를 기준이 없음

	double ux, uy;

	//--------------------------------------------------
	//  접점이 요소 범위 밖이면 "가까운 끝" 을 연장한다.
	//  먼 끝을 교체하면 원호가 한 바퀴 감겨버린다.
	//--------------------------------------------------
	if (ele.type == MY_LINE)
	{
		if (!UnitVec(ele.ptS, ele.ptE, ux, uy)) return FALSE;

		double len = Dist(ele.ptS, ele.ptE);
		double t   = (ptTan.x - ele.ptS.x) * ux + (ptTan.y - ele.ptS.y) * uy;

		if (t < 0. || t > len)
		{
			// 시작점 앞이면 시작점을, 끝점 너머면 끝점을 접점으로
			if (t < 0.)	return SetElemEnds(pDraw, ptTan, ele.ptE);
			else		return SetElemEnds(pDraw, ele.ptS, ptTan);
		}
	}
	else
	{
		double sw = ArcSweep(ele);
		double u  = ArcParam(ele, ptTan);

		if (u > 1.)
		{
			double dFwd = u - 1.;						// 끝점 너머
			double dBwd = (2. * PI / sw) - u;			// 시작점 앞

			if (dFwd <= dBwd)	return SetElemEnds(pDraw, ele.ptS, ptTan);
			else				return SetElemEnds(pDraw, ptTan, ele.ptE);
		}
	}

	//--------------------------------------------------
	//  범위 안이면 코너가 어느 쪽인지로 남길 부분을 정한다
	//--------------------------------------------------
	if (ele.type != MY_LINE)
	{
		// 원호의 진행방향(접점 위치에서의 접선)
		ux = -(ptTan.y - ele.ptC.y);
		uy =  (ptTan.x - ele.ptC.x);
		double ul = sqrt(ux * ux + uy * uy);
		if (ul < FIL_EPS) return FALSE;
		ux /= ul;
		uy /= ul;

		if (ele.dir != DIR_CCW) { ux = -ux; uy = -uy; }
	}

	double d = (ptTanOther.x - ptTan.x) * ux + (ptTanOther.y - ptTan.y) * uy;

	if (fabs(d) < FIL_EPS)
	{
		// 두 접점이 정확히 마주보는 경우(스윕 180도) - 코너에서 먼 끝을 남긴다
		double d1 = Dist(ele.ptS, ptTanOther);
		double d2 = Dist(ele.ptE, ptTanOther);
		d = (d1 >= d2) ? 1.0 : -1.0;
	}

	// d > 0 : 코너가 진행방향 쪽 -> 시작점 쪽(앞부분)을 남기고 끝점을 접점으로
	// d < 0 : 코너가 반대쪽     -> 끝점 쪽(뒷부분)을 남기고 시작점을 접점으로
	if (d > 0.0)	return SetElemEnds(pDraw, ele.ptS, ptTan);

	return SetElemEnds(pDraw, ptTan, ele.ptE);
}

//======================================================================
//  두 요소를 한 번에 트림
//======================================================================
BOOL CCreateFillet::TrimBoth(CDraw * p1st, CDraw * p2nd,
							 CDPoint ptTan1, CDPoint ptTan2)
{
	// 접점이 서로 바뀌어 들어온 경우 교정
	FILELEM e1, e2;
	if (GetElem(p1st, ptTan1, e1) && GetElem(p2nd, ptTan2, e2))
	{
		double dKeep = DistToElem(e1, ptTan1) + DistToElem(e2, ptTan2);
		double dSwap = DistToElem(e1, ptTan2) + DistToElem(e2, ptTan1);

		if (dSwap < dKeep)
		{
			CDPoint ptTmp = ptTan1;
			ptTan1 = ptTan2;
			ptTan2 = ptTmp;
		}
	}

	BOOL b1 = Trim(p1st, ptTan1, ptTan2);
	BOOL b2 = Trim(p2nd, ptTan2, ptTan1);

	return (b1 && b2) ? TRUE : FALSE;
}

//======================================================================
//  두 요소를 한 번에 트림 (선택 좌표까지 받는 형태)
//    반경 0 이면 두 접점이 같은 교점이라 접점만으로는 방향을 알 수 없다.
//    이 경우 선택 좌표로 남길 쪽을 정한다.
//======================================================================
BOOL CCreateFillet::TrimBoth(CDraw * p1st, CDPoint pt1st,
							 CDraw * p2nd, CDPoint pt2nd,
							 CDPoint ptTan1, CDPoint ptTan2)
{
	if (Dist(ptTan1, ptTan2) < ZERO_3)
	{
		// 반경 0 - 교점에서 잇는 경우
		BOOL b1 = TrimToPoint(p1st, pt1st, ptTan1);
		BOOL b2 = TrimToPoint(p2nd, pt2nd, ptTan1);
		return (b1 && b2) ? TRUE : FALSE;
	}

	return TrimBoth(p1st, p2nd, ptTan1, ptTan2);
}

//======================================================================
//  요소를 지정점까지 트림/연장
//    선택 좌표가 있는 쪽이 남는다. 지정점이 요소 범위 밖이면 연장한다.
//======================================================================
BOOL CCreateFillet::TrimToPoint(CDraw * pDraw, CDPoint ptPick, CDPoint ptCut)
{
	FILELEM ele;
	if (!GetElem(pDraw, ptPick, ele)) return FALSE;
	if (ele.type == MY_CIRCLE) return FALSE;		// 완전 원은 자를 기준이 없음

	BOOL bKeepStart;		// TRUE = 시작점 쪽을 남기고 끝점을 절단점으로

	if (ele.type == MY_LINE)
	{
		double ux, uy;
		if (!UnitVec(ele.ptS, ele.ptE, ux, uy)) return FALSE;

		double tc = (ptCut.x  - ele.ptS.x) * ux + (ptCut.y  - ele.ptS.y) * uy;
		double tp = (ptPick.x - ele.ptS.x) * ux + (ptPick.y - ele.ptS.y) * uy;

		// 선택 좌표가 절단점보다 앞이면 앞부분(시작점 쪽)을 남긴다
		bKeepStart = (tp <= tc) ? TRUE : FALSE;
	}
	else
	{
		double sw = ArcSweep(ele);
		double uc = ArcParam(ele, ptCut);

		if (uc > 1.)
		{
			// 절단점이 원호 범위 밖 - 가까운 끝을 연장한다
			double dFwd = uc - 1.;
			double dBwd = (2. * PI / sw) - uc;

			if (dFwd <= dBwd)	return SetElemEnds(pDraw, ele.ptS, ptCut);

			return SetElemEnds(pDraw, ptCut, ele.ptE);
		}

		double up = ClampParam(ele, ArcParam(ele, ptPick));
		bKeepStart = (up <= uc) ? TRUE : FALSE;
	}

	//--------------------------------------------------
	//  적용 후 검증
	//    선택 좌표가 남은 구간 밖이면 반대쪽을 남긴다.
	//    요소 클래스의 시작/끝 해석이 달라도 결과가 뒤집히지 않는다.
	//--------------------------------------------------
	if (bKeepStart)	SetElemEnds(pDraw, ele.ptS, ptCut);
	else			SetElemEnds(pDraw, ptCut, ele.ptE);

	if (!ElemContains(pDraw, ptPick))
	{
		if (bKeepStart)	SetElemEnds(pDraw, ptCut, ele.ptE);
		else			SetElemEnds(pDraw, ele.ptS, ptCut);
	}

	return TRUE;
}

//======================================================================
//  반경 0 - 두 요소를 교점까지 연장/트림해서 잇는다
//    AutoCAD 의 FILLET 반경 0 과 같은 동작.
//    선택 좌표에 가장 가까운 교점을 코너로 삼고, 선택한 쪽을 남긴다.
//======================================================================
int CCreateFillet::Connect(CDraw * p1st, CDPoint pt1st,
						   CDraw * p2nd, CDPoint pt2nd,
						   CDPoint & ptCorner, BOOL bTrim)
{
	FILELEM e1, e2;
	if (!GetElem(p1st, pt1st, e1)) return FILLET_ERR_ELEMENT;
	if (!GetElem(p2nd, pt2nd, e2)) return FILLET_ERR_ELEMENT;

	CDPoint ptInt[2];
	int nInt = IntersectElem(e1, e2, ptInt);

	if (nInt == 0)
	{
		if (e1.type == MY_LINE && e2.type == MY_LINE) return FILLET_ERR_PARALLEL;
		return FILLET_ERR_NOSOLUTION;
	}

	// 선택 좌표에 가장 가까운 교점 (요소를 적게 연장하는 쪽을 선호)
	int    nBest = 0;
	double dBest = 0.;

	int i;
	for (i = 0; i < nInt; i++)
	{
		double sc = Dist(ptInt[i], pt1st) + Dist(ptInt[i], pt2nd)
				  + ExtendAmount(e1, ptInt[i]) + ExtendAmount(e2, ptInt[i]);

		if (i == 0 || sc < dBest)
		{
			nBest = i;
			dBest = sc;
		}
	}

	double z = p1st->GetOriginPoint().z;
	ptCorner = MakePt(ptInt[nBest].x, ptInt[nBest].y, z);

	if (bTrim)
	{
		TrimToPoint(p1st, pt1st, ptCorner);
		TrimToPoint(p2nd, pt2nd, ptCorner);
	}

	return FILLET_OK_NOARC;
}

BOOL CCreateFillet::AddKindOf()
 {
	 BOOL rt = FALSE;
	 if((m_mode == _FILLET) || (m_mode == _ROUND))
		 rt = AddFillet();
	 else
	 {
		 m_offlng = 0.;
		 rt = AddFillet();
	 }
	 return rt;
 }

void CCreateFillet::ExecTrim(CDPoint ptTan1,CDPoint ptTan2)
{
			m_pFind1st->ClearSelect();
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
			if(m_pUndo == NULL)
				m_pUndo = m_pDArray->m_pUndo->SaveUndo(NULL);
			m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
			m_pFind2nd->ClearSelect();
			m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
			m_pDArray->GetAt(m_pFind2nd->GetLayer())->GetHead()->Extract(m_pFind2nd);
			m_pUndo->GetHead()->AddUndoDelete(m_pFind2nd);

			CDraw * p1,* p2;
			p1 = m_pFind1st->CreateEle();
			p2 = m_pFind2nd->CreateEle();
			TRACE(_T("p2 x1=%0.3f,y1=%0.3f => x2=%0.3f,y2=%0.3f\n"),p2->GetPoint().x,p2->GetPoint().y,
																				p2->GetPoint(FALSE).x,p2->GetPoint(FALSE).y);
			int rt1 = TrimBoth(p1,m_pt1st,p2,m_pt2nd,ptTan1,ptTan2);

			TRACE(_T("p2 x1=%0.3f,y1=%0.3f => x2=%0.3f,y2=%0.3f\n"),p2->GetPoint().x,p2->GetPoint().y,
																				p2->GetPoint(FALSE).x,p2->GetPoint(FALSE).y);

			p1->SetRect();
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(p1);
			p1->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,p1->GetColorRGB());
			m_pUndo->GetHead()->AddUndo(p1);

			p2->SetRect();
			m_pDArray->GetAt(m_pFind2nd->GetLayer())->GetHead()->Add(p2);
			p2->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,p2->GetColorRGB());
			m_pUndo->GetHead()->AddUndo(p2);
}

 BOOL CCreateFillet::AddFillet()
{
	BOOL rt = TRUE;
	CArc * pArc = NULL;
	int err,dir;
	CDPoint ptTan1,ptTan2;
	pArc = Create(m_pFind1st,m_pt1st,m_pFind2nd,m_pt2nd,m_offlng,dir,ptTan1,ptTan2,&err);
	if(pArc)
	{
		pArc->SetWidth(m_pView->linewidth + 1);
		m_pUndo = m_pDArray->m_pUndo->SaveUndo(NULL);
	}
#ifdef _DEBUG
	if(pArc)
	{
		pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
		ptTan1.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,255));
		ptTan2.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
	}
#endif

	if(pArc)
	{
		if(m_bTrim)
		{
			ExecTrim(ptTan1,ptTan2);
		}
		m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(pArc);
		pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
		m_pUndo->GetHead()->AddUndo(pArc);
	}
	else if(err == FILLET_OK_NOARC)
	{
		if(m_bTrim)
		{
			ExecTrim(ptTan1,ptTan2);
		}
	}
	else
	{
		switch(err)
		{
		case FILLET_ERR_PARALLEL:
			SendMessageCommand(MSG_ERROR,IDS_ERR_FILLET_PARALLEL);
			break;
		case FILLET_ERR_NOSOLUTION:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
			break;
		}
	}
	return rt;
}
/////////////////////////////////////////////////////////////////////////////

BOOL CCreateFillet::AddTrim()
{
	//LogWrite(_T("CCreateFillet"),_T("Done-Add"));
	CDPoint ptint;
	BOOL rt = TRUE;
	if(m_pFind1st == m_pFind2nd)
		return FALSE;
	switch(m_pFind1st->GetShapeType())
	{
		case ENT_LINE:
		{
			switch(m_pFind2nd->GetShapeType())
			{
				case ENT_LINE:
				{
					rt = FilletL2L(m_pFind1st,m_pFind2nd,m_pt1st,m_pt2nd);
				}break;
				case ENT_ARC:
				case ENT_CIRCLE:
				{
					rt = FilletL2C(m_pFind1st,m_pFind2nd,m_pt1st,m_pt2nd);
				}break;
				case ENT_LWPOLYLINE:
				{
					rt = FilletPLINE2L(m_pFind2nd,m_pFind1st,m_pt2nd,m_pt1st);
				}break;
				case ENT_SPLINE:
				{
					FilletSpline2L((CSpline_NURBS*)m_pFind2nd,m_pFind1st,m_pt2nd,m_pt1st);
				}break;
			}
		}break;
		case ENT_ARC:
		case ENT_CIRCLE:
		{
			switch(m_pFind2nd->GetShapeType())
			{
				case ENT_LINE:
				{
					rt = FilletL2C(m_pFind2nd,m_pFind1st,m_pt2nd,m_pt1st,TRUE);
				}break;
				case ENT_ARC:
				case ENT_CIRCLE:
				{
					rt = FilletC2C(m_pFind1st,m_pFind2nd,m_pt1st,m_pt2nd);
				}break;
				case ENT_LWPOLYLINE:
				{
				}break;
			}
		}break;
		case ENT_LWPOLYLINE:
		{
			switch(m_pFind2nd->GetShapeType())
			{
				case ENT_LINE:
				{
					rt = FilletPLINE2L(m_pFind1st,m_pFind2nd,m_pt1st,m_pt2nd);
				}break;
				case ENT_ARC:
				case ENT_CIRCLE:
				{
				}break;
				case ENT_LWPOLYLINE:
				{
				}break;
			}
		}break;
	}
	return rt;
}

BOOL CCreateFillet::SetInput(UINT nChar,LPCTSTR str)
{
	//LogWrite(_T("CCreateFillet"),_T("SetInput"));
	double x;
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 0)
	{
		if((GetMode() == _OFFSET) && (m_modeOffset == _CHAMFER))
		{
			m_modeOffset = _JOIN;
			m_iLBtnCount = 1;
			m_offlng = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else if(str == NULL)
		{
			ProcessInput(CDPoint(m_offlng,m_offlng2),NULL,true);
		}
		else if(IsNumeric(str,x,true))
		{
			m_stDefault = str;
			ProcessInput(CDPoint(x,x),NULL,true);
		}
	}
	else if((m_iLBtnCount == 3) && IsNumeric(str,x))
	{
			ProcessInput(CDPoint(x,x),NULL,true);
	}
	else
		::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	return TRUE;
}

void CCreateFillet::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_offlng = pt.x;
			m_offlng2 = pt.y;
			g_SetDefaultValue(FIL_RAD,m_offlng);
			ThreadResume();
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}break;
		case 1:
		{
			if(pDraw->GetShapeTypeBits() == MY_POLYLINE)
			{
					CDraw * pPoly;
					double lng;
					CDraw * pInner;
					pPoly = pDraw->CreateEle();
					pPoly->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
					pInner = ((CPolyLine*)pPoly)->FindItemPoint(FIND_NEAR,m_pView,FIND_RADIUS,pt,pt,MAX_TOL,lng);
					if(((CPolyLine*)pPoly)->Fillet(pInner,pt,m_offlng) == false)
					{
						SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_INT);
						pDraw->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
						delete pPoly;
					}
					else
					{
						m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pPoly);
						pPoly->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pPoly->GetColorRGB());
						m_pDArray->GetAt(m_pView->layer)->GetHead()->Extract(pDraw);
						m_pUndo = m_pDArray->m_pUndo->SaveUndo(pPoly);
						m_pUndo->GetHead()->AddUndoDelete(pDraw);
					}
			}
			else
			{
				m_pFind1st = pDraw;
				m_pt1st = pt;
				m_ptScreen1st = m_ptCurrentCursor;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
		}break;
		case 2:
		{
			if(m_pFind1st != pDraw)
			{
				m_pFind2nd = pDraw;
				DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
				DrawOriginColor(m_pFind2nd);
				m_ptScreen2nd = m_ptCurrentCursor;
				m_pt2nd = pt;
				if(AddKindOf() == TRUE)
				{
					m_iLBtnCount = 1;
					if(m_mode == _JOIN_CONTINUE)
					{
						m_pFind1st = m_pDArray->GetAt(m_pView->layer)->GetHead()->GetTail();
						m_pFind2nd = NULL;
						m_pt1st = m_pt2nd;
#ifdef _DEBUG
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
			m_pFind1st->GetPre()->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,0,255));
			m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(0,255,0));
#endif
						m_iLBtnCount = 2;
					}
					else
					{
						m_pFind1st = NULL;
						m_pFind2nd = NULL;
					}
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
		}break;
	}
/*				m_pt3rd = pt;
				m_ptScreen3rd = m_pt3rd.Real2Screen(m_pView);
				m_angStart = m_pt1st.Angle(m_pt2nd);
				m_angEnd = m_pt1st.Angle(m_pt3rd);
				m_iLBtnCount = 0;
				Add();
*/
//			case 1: ::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_NOTFOUND,IDS_MESSAGE_ERR_NOTFOUND);break;
//			case 2: ::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_INPUT,FLG_NEXT);;break;
//			case 3: ::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_NOTFOUND,IDS_MESSAGE_ERR_SAME_ELE);break;
	//LogWrite(_T("CCreateFillet"),_T("ProcessInputEnd"));
}

void CCreateFillet::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			switch(m_iLBtnCount)
			{
				case 0:
					if((GetMode() == _OFFSET) && (m_modeOffset == 2))
					{
						m_modeOffset = 3;
						m_iLBtnCount = 1;
						m_offlng = 0;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
						SetInput(NULL,NULL);
				break;
				case 1:
					m_iLBtnCount--;
					SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
				break;
				case 2:
					m_pFind1st->ClearSelect(TRUE);
					m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_iLBtnCount--;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				break;
			}
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

void CCreateFillet::OnLButtonDown(UINT nFlags, CPoint point)
{
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			CString str;
			pDraw = GetThreadEle();
			if(pDraw)
			{
				m_offlng = m_offlng2 = ((CArc*)pDraw)->GetRadius();
				g_SetDefaultValue(FIL_RAD,m_offlng);
				str.Format(_T("R%0.3f"),m_offlng);
				SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				SetItemMask(SEL_ENT_FILLET);
			}
			else
			{
				str = EmtLoadString(IDS_MESSAGE_98);
				SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			}
		}break;
		case 1:
		case 2:
		{
			pDraw = GetThreadFind(ptPick);
			if(pDraw)
			{
				ProcessInput(ptPick,pDraw);
			}
		}break;
	}
	return;
}
void CCreateFillet::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

bool CCreateFillet::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount > 0)
		{
			m_iLBtnCount--;
			if(m_iLBtnCount == 0)
			{
				if(m_mode == _FILLET)
				{
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				}
				else
					return false;
			}
			else
			{
				if(m_pFind1st)
				{
					m_pFind1st->ClearSelect();
					SetSelectThread(NULL);
					m_pFind1st = NULL;
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			rt = true;
		}
		else
			rt = false;
	}
	return rt;
}

///////////////////////////////////////////////////////////
//
// CCreateFillet_Adjust
//  필렛의 요소가 떨어져 있을때
///////////////////////////////////////////////////////////
CCreateFillet_Adjust::CCreateFillet_Adjust(void)
{
}

CCreateFillet_Adjust::CCreateFillet_Adjust(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	CString str= _T("**Fillet_Adjust-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
//	InitSet();
	m_pUndo = NULL;
	m_bTrim = true;
	m_modeOffset = 0;
	m_offlng = m_offlng2 = 0;
	m_offlng = g_GetDefaultValue(FIL_RAD);
	SetType(mode);
	g_SetSnapMode(FALSE);
	FindThreadStart(MY_ARC);
	SetCreateMessage(1,IDS_MESSAGE_9);
	SetCreateMessage(2,IDS_MESSAGE_185);
	SetCreateMessage(3,IDS_MESSAGE_98);
	SetCreateMessage(4,IDS_MESSAGE_4);
	m_iLBtnCount = 3;
	SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
}

CCreateFillet_Adjust::~CCreateFillet_Adjust(void)
{
//	LogWrite(_T("CCreateFillet"),_T("End - first"));
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("FILLET"),m_stDefault);
	CString str= _T("**Fillet_Adjust-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateFillet_Adjust::Do(UINT nFlags,BOOL bAdd)
{
	m_pFind3rd->ClearSelect();
	if((nFlags & MK_CONTROL) == 0)
	{
		m_pFind3rd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
		Sleep(100);
	}
	if(bAdd)
		AddFillet();
	if((nFlags & MK_CONTROL) == 0)
	{
		m_pDArray->GetAt(m_pFind3rd->GetLayer())->GetHead()->Extract(m_pFind3rd);
		ASSERT(m_pUndo);
		m_pUndo->GetHead()->AddUndoDelete(m_pFind3rd);
	}
	SetItemMask(MY_ARC);
	m_pFind1st = m_pFind2nd = m_pFind3rd = NULL;
}

BOOL CCreateFillet_Adjust::SetInput(UINT nChar,LPCTSTR str)
{
	//LogWrite(_T("CCreateFillet"),_T("SetInput"));
	double x;
	if(str == NULL) return FALSE;
	if(m_iLBtnCount == 1)
	{
		if(IsNumeric(str,x,true))
		{
			m_offlng = x;
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
		}
	}
	return TRUE;
}

void CCreateFillet_Adjust::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}


void CCreateFillet_Adjust::OnLButtonDown(UINT nFlags, CPoint point)
{
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw = NULL;
	switch(m_iLBtnCount)
	{
		case 1:
		{
			m_pFind1st = GetThreadFind(m_pt1st);
			if(m_pFind1st)
			{
				if(m_pFind3rd != m_pFind1st)
				{
	#ifdef _DEBUG
					m_pt1st.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,0,0));
	#endif
					m_pFind1st->SetSelected(FALSE);
					m_iLBtnCount = 2;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		case 2:
		{
			m_pFind2nd = GetThreadEle();
			if(m_pFind2nd)
			{
				if(m_pFind3rd != m_pFind2nd)
				{
					Do(nFlags,TRUE);
					m_iLBtnCount = 3;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				}
				else
				{
					m_pFind2nd->SetSelected(FALSE);
					m_iLBtnCount = 2;
					SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					return;
				}
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		case 3:
		{
			pDraw = GetThreadEle();
//			pDraw =	FindItem(FIND_NEAR,point,ptPick,cnt,MY_ARC);
			if(pDraw)
			{
				m_iLBtnCount = 1;
				m_pFind3rd = pDraw;
				m_offlng = ((CArc*)pDraw)->GetRadius();
				g_SetDefaultValue(FIL_RAD,m_offlng);
				SetItemMask(SEL_ENT_FILLET);
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}	break;
	}
	return;
}

void CCreateFillet_Adjust::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(m_iLBtnCount == 4)
		SetInput(0,NULL);
}

bool CCreateFillet_Adjust::Escape(int mode)
{
	if(mode == RT_ESC)
	{
		if(m_pFind1st)
		{
			m_pFind1st->ClearSelect();
			m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
			m_pFind1st = NULL;
		}
	}
	return false;
}
///////////////////////////////////////////////////////////
//
// CCreateQuadrant
//  두 요소를 와이어 가공시 
//  에지를 보장하기 위한 원호 생성
///////////////////////////////////////////////////////////

CCreateQuadrant::CCreateQuadrant(void)
{
	InitSet();
}

CCreateQuadrant::CCreateQuadrant(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**CCreateQuadrant-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
//	InitSet();
	m_pUndo = NULL;
	m_bTrim = true;
	m_modeOffset = 0;
	m_offlng = m_offlng2 = 0;
	CWinApp *pApp = AfxGetApp();
	m_stDefault = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("FILLET"),_T(""));
	m_offlng = _wtof(m_stDefault);
	SetType(_FILLET);
	SetCreateMessage(0,IDS_MESSAGE_4);
	SetCreateMessage(1,IDS_MESSAGE_9);
	SetCreateMessage(2,IDS_MESSAGE_10);
	SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
}

CCreateQuadrant::~CCreateQuadrant(void)
{
//	LogWrite(_T("CCreateQuadrant"),_T("End - first"));
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("FILLET"),m_stDefault);
	CString str= _T("**CCreateQuadrant-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateQuadrant::CalcuAngle(double & angStart,double & angEnd)
{
	double aa1,aa2,aa3 = 0;
	if(angStart >= (PI + PI))
		aa1 = angStart - PI + PI;
  else aa1 = angStart;
  if(angEnd >= (PI + PI))
		aa2 = angEnd - (PI + PI);
  else aa2 = angEnd;
  aa3 = aa2 - aa1;
  if(aa3 < 0) aa3 = aa3 + PI + PI;
  if(aa3 > PI)
	{
		aa1 = angStart;
		angStart = angEnd;
		angEnd = aa1;
	}
}

void CCreateQuadrant::FilletL2L()
{
	//LogWrite(_T("CCreateQuadrant"),_T("Done-L2L"));
	int rt;
	BOOL rt2,rt1;
	CDPoint ip1,ip2,ptInt;
	double lng,sa,ea;
	CLine off1,off2;
	ELEMENT ele;
	rt = m_pFind1st->Intersection(m_pFind2nd,m_pt1st,ptInt,ele);
	if(rt)
	{
		((CLine*)m_pFind1st)->Offset(m_pt2nd,-m_offlng,off1);
		((CLine*)m_pFind2nd)->Offset(m_pt1st,-m_offlng,off2);
		rt = off1.Intersection(&off2,m_pt1st,m_ptCen,ele);
		CDraw * pArc  = NULL;
	  if(m_offlng != 0)
		{
			rt1 = ((CLine*)m_pFind1st)->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = ((CLine*)m_pFind2nd)->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);
			CalcuAngle(sa,ea);
			pArc = new CArc(m_pView,m_ptCen,m_offlng,ea,sa);
			pArc->SetLayer(m_pFind1st->GetLayer());
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(pArc);
//			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
//			pArc->SetLTypeAndLayer(&m_pDArray->m_Table);
//			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColor(0));
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
		}
		else
		{
			pArc = NULL;
			ip1 = m_ptCen;
			ip2 = m_ptCen;
			m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		}

		if(m_bTrim)
		{
			m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
			m_pUndo->GetHead()->AddUndoDelete(m_pFind2nd);
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
			m_pDArray->GetAt(m_pFind2nd->GetLayer())->GetHead()->Extract(m_pFind2nd);
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
			m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);

			CDraw * pDraw;
			pDraw = m_pFind1st->CreateEle();
			pDraw->DuplicateTrim(m_pFind1st,m_pt1st,ip1,ptInt);
//			pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);

			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
			m_pUndo->GetHead()->AddUndo(pDraw);

			pDraw = m_pFind2nd->CreateEle();
			pDraw->DuplicateTrim(m_pFind2nd,m_pt2nd,ip2,ptInt);
//			pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
			m_pUndo->GetHead()->AddUndo(pDraw);
		}
		if(pArc)
			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
	}
	else
		::	PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_INT);

	//LogWrite(_T("CCreateQuadrant"),_T("Done-L2LEnd"));
	return;
}
void CCreateQuadrant::FilletC2C()
{
	//LogWrite(_T("CCreateQuadrant"),_T("Done-C2C"));
	int rt;
	BOOL rt2,rt1;
	CDPoint ip1,ip2,ptInt;
	double lng,sa,ea;
	ELEMENT ele;
	CCircle off1,off2;
	rt = ((CCircle*)m_pFind1st)->Intersection((CCircle*)m_pFind2nd,m_pt1st,ptInt,ele);
	if(rt)
	{
		((CCircle*)m_pFind1st)->Offset(m_pt2nd,-m_offlng,off1);
		((CCircle*)m_pFind2nd)->Offset(m_pt1st,-m_offlng,off2);
		rt = off1.Intersection(&off2,m_pt1st,m_ptCen,ele);
#ifdef _DEBUG
	m_ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,255);
#endif
	  if(m_offlng != 0)
		{
			rt1 = m_pFind1st->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = m_pFind2nd->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);
			CalcuAngle(sa,ea);
			CDraw * pArc;
			pArc = new CArc (m_pView,m_ptCen,m_offlng,ea,sa);
			pArc->SetLayer(m_pFind1st->GetLayer());
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(pArc);
//			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
//			pArc->SetLTypeAndLayer(&m_pDArray->m_Table);
			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
		}
		else
		{
			ip1 = m_ptCen;
			ip2 = m_ptCen;
			m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		}

		if(m_bTrim)
		{
			if(m_pFind1st->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
				m_pDArray->GetAt(m_pFind2nd->GetLayer())->GetHead()->Extract(m_pFind1st);
				m_pFind1st->ClearSelect();
				m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				CDraw * pDraw;
				pDraw = m_pFind1st->CreateEle();
				pDraw->DuplicateTrim(m_pFind1st,m_pt1st,ip1,ptInt);
//				pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
			else
			{
				m_pFind1st->ClearSelect();
				m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColor(0));
			}

			if(m_pFind2nd->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(m_pFind2nd);
				m_pDArray->GetAt(m_pFind2nd->GetLayer())->GetHead()->Extract(m_pFind2nd);
				m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);
				CDraw * pDraw;
				pDraw = m_pFind2nd->CreateEle();
				pDraw->DuplicateTrim(m_pFind2nd,m_pt2nd,ip2,ptInt);
//				pDraw->SetLTypeAndLayer(&m_pDArray->m_Table);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
		}
	}
	else
		::	PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_INT);
	//LogWrite(_T("CCreateQuadrant"),_T("Done-C2CEnd"));
	return;
}

void CCreateQuadrant::FilletL2C()
{
	//LogWrite(_T("CCreateQuadrant"),_T("Done-L2C"));
	CLine off1;
	CCircle off2;
	int rt;
	BOOL rt2,rt1;
	CDPoint ip1,ip2,ptInt;
	double lng,sa,ea;
	ELEMENT ele;

	rt = m_pFind1st->Intersection((CCircle*)m_pFind2nd,m_pt2nd,ptInt,ele);
	if(rt)
	{
		((CLine*)m_pFind1st)->Offset(m_pt2nd,-m_offlng,off1);
		((CCircle*)m_pFind2nd)->Offset(m_pt1st,-m_offlng,off2);
		rt = off1.Intersection(&off2,m_pt2nd,m_ptCen,ele);
#ifdef _DEBUG
	m_ptCen.glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,255);
#endif
	  if(m_offlng != 0)
		{
			rt1 = ((CLine*)m_pFind1st)->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = ((CLine*)m_pFind2nd)->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);

			CalcuAngle(sa,ea);
			CDraw * pArc;
			pArc = new CArc(m_pView,m_ptCen,m_offlng,ea,sa);
			pArc->SetLayer(m_pFind1st->GetLayer());
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Add(pArc);
			pArc->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pArc->GetColorRGB());
			m_pUndo = m_pDArray->m_pUndo->SaveUndo(pArc);
		}
		else
		{
			ip1 = m_ptCen;
			ip2 = m_ptCen;
			m_pUndo = m_pDArray->m_pUndo->SaveUndo();
		}

		if(m_bTrim)
		{
			m_pUndo->GetHead()->AddUndoDelete(m_pFind1st);
			m_pDArray->GetAt(m_pFind1st->GetLayer())->GetHead()->Extract(m_pFind1st);
			m_pFind1st->ClearSelect();
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);

			CDraw * pDraw;
			pDraw = m_pFind1st->CreateEle();
			pDraw->DuplicateTrim(m_pFind1st,m_pt1st,ip1,ptInt);
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
			pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			m_pUndo->GetHead()->AddUndo(pDraw);

			if(m_pFind2nd->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(m_pFind2nd);
				m_pDArray->GetAt(m_pFind2nd->GetLayer())->GetHead()->Extract(m_pFind2nd);
				m_pFind2nd->ClearSelect();
				m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,COLOR_REMOVE);

				CDraw * pDraw;
				pDraw = m_pFind2nd->CreateEle();
				pDraw->DuplicateTrim(m_pFind2nd,m_pt2nd,ip2,ptInt);
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				pDraw->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
			else
			{
				m_pFind2nd->ClearSelect();
				m_pFind2nd->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pDraw->GetColorRGB());
			}
		}
////////////  라운딩 원호의 시작각을 얻어낸다.
	}
	else
		::	PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_INT);
	//LogWrite(_T("CCreateQuadrant"),_T("Done-L2CEnd"));
	return;
}


void CCreateQuadrant::Add()
{
	//LogWrite(_T("CCreateQuadrant"),_T("Done-Add"));
	CDPoint ptint;
	if((m_pFind1st->GetShapeType() == ENT_LINE) && (m_pFind2nd->GetShapeType() == ENT_LINE))
		FilletL2L();
	else if((m_pFind1st->GetShapeType() != ENT_LINE) && (m_pFind2nd->GetShapeType() != ENT_LINE))
	{
		FilletC2C();
	}
	else if((m_pFind1st->GetShapeType() == ENT_LINE) && (m_pFind2nd->GetShapeType() != ENT_LINE))
	{
		FilletL2C();
	}
	else if((m_pFind1st->GetShapeType() != ENT_LINE) && (m_pFind2nd->GetShapeType() == ENT_LINE))
	{
		CDraw * ptmp;
		ptmp = m_pFind1st;
		m_pFind1st = m_pFind2nd;
		m_pFind2nd = ptmp;
		CDPoint ptz;
		ptz = m_pt1st;
		m_pt1st = m_pt2nd;
		m_pt2nd = ptz;
		FilletL2C();
	}
	m_pFind1st = NULL;
	m_pFind2nd = NULL;
	//LogWrite(_T("CCreateQuadrant"),_T("Done-AddEnd"));
}

BOOL CCreateQuadrant::SetInput(UINT nChar,LPCTSTR str)
{
	//LogWrite(_T("CCreateQuadrant"),_T("SetInput"));
	double x;
//	if(str.IsEmpty()) return FALSE;
	if(m_iLBtnCount == 0)
	{
		if((GetMode() == _OFFSET) && (m_modeOffset == 2))
		{
			m_modeOffset = 3;
			m_iLBtnCount = 1;
			m_offlng = 0;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else if(str == NULL)
		{
			IsNumeric(m_stDefault,x,true);
			ProcessInput(CDPoint(m_offlng,m_offlng2),NULL,true);
		}
		else if(IsNumeric(str,x,true))
		{
			m_stDefault = str;
			ProcessInput(CDPoint(x,x),NULL,true);
		}
	}
	else if((m_iLBtnCount == 3) && IsNumeric(str,x))
	{
			ProcessInput(CDPoint(x,x),NULL,true);
	}
	else
		::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);
	return TRUE;
}

void CCreateQuadrant::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_offlng = pt.x;
			m_offlng2 = pt.y;
			FindThreadStart(MY_LINE|MY_ARC);
			g_SetSnapMode(FALSE);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}break;
		case 1:
		{
			m_pFind1st = pDraw;
			m_pFind1st->SetSelected(FLAG_SELECT);
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColor(0));
			m_pt1st = pt;
			m_ptScreen1st = m_ptCurrentCursor;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
		}break;
		case 2:
		{
			if(m_pFind1st != pDraw)
			{
				m_pFind2nd = pDraw;
				m_ptScreen2nd = m_ptCurrentCursor;
				m_pt2nd = pt;
				Add();
				m_iLBtnCount = 1;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SAME_ELE);
		}break;
	}
/*				m_pt3rd = pt;
				m_ptScreen3rd = m_pt3rd.Real2Screen(m_pView);
				m_angStart = m_pt1st.Angle(m_pt2nd);
				m_angEnd = m_pt1st.Angle(m_pt3rd);
				m_iLBtnCount = 0;
				Add();
*/
//			case 1: ::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_NOTFOUND,IDS_MESSAGE_ERR_NOTFOUND);break;
//			case 2: ::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_INPUT,FLG_NEXT);;break;
//			case 3: ::PostMessage(m_hwndView, WM_USER_MESSAGE, MSG_NOTFOUND,IDS_MESSAGE_ERR_SAME_ELE);break;
	//LogWrite(_T("CCreateQuadrant"),_T("ProcessInputEnd"));
}

void CCreateQuadrant::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			switch(m_iLBtnCount)
			{
				case 0:
					if((GetMode() == _OFFSET) && (m_modeOffset == 2))
					{
						m_modeOffset = 3;
						m_iLBtnCount = 1;
						m_offlng = 0;
						SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					}
					else
						SetInput(NULL,NULL);
				break;
				case 1:
					m_iLBtnCount--;
					SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				break;
				case 2:
					m_pFind1st->ClearSelect(TRUE);
					m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
					m_iLBtnCount--;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				break;
			}
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

void CCreateQuadrant::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			break;
		case 1:
		{
			pDraw =	FindItem(FIND_NEAR,pt,ptPick,cnt,SEL_ENT_FILLET);
			if(pDraw)
				ProcessInput(ptPick,pDraw);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		case 2:
		{
			pDraw =	FindItem(FIND_NEAR,pt,ptPick,cnt,SEL_ENT_FILLET);
			if(pDraw)
				ProcessInput(ptPick,pDraw);
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
	}
	//LogWrite(_T("CCreateQuadrant"),_T("OnLButtonDownEnd"));
	return;
}
void CCreateQuadrant::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

bool CCreateQuadrant::Escape(int mode)
{
	bool rt=true;
	if(mode == RT_ESC)
	{
		if(m_iLBtnCount > 0)
		{
			m_iLBtnCount--;
			if(m_iLBtnCount == 0)
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
			else
			{
				if(m_pFind1st)
				{
					m_pFind1st->ClearSelect();
					m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColor(0));
					m_pFind1st = NULL;
				}
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			rt = true;
		}
		else
			rt = false;
	}
	return rt;
}
