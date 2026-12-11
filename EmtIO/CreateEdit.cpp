#include "StdAfx.h"
#include "..\mydraw\line.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\circle.h"
#include "CreateEdit.h"


CCreateEdit::CCreateEdit(void)
{
	InitSet();
}

CCreateEdit::CCreateEdit(CView * pMainView,CDrawLinkArray * pArr,VIEW * pView)
{
	InitSet();
	m_pMainView = pMainView;
	m_pDArray = pArr;
	m_pView = pView;
	m_pUndo = NULL;
	m_bTrim = true;
	m_modeOffset = 0;
	m_offlng = m_offlng2 = 0;
}

CCreateEdit::~CCreateEdit(void)
{
	CWinApp *pApp = AfxGetApp();
	switch(m_mode)
	{
		case _FILLET:
			pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("FILLET"),m_stDefault);break;
		case _OFFSET:
			pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("OFFSET"),m_stDefault);break;
		case _CHAMFER:
			pApp->WriteProfileString(_T("DEFAULT_VALUE"),_T("CHAMFER"),m_stDefault);break;
	}
}

void CCreateEdit::CalcuAngle(double & angStart,double & angEnd)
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

void CCreateEdit::ChamferL2L()
{
	CDrawLinkProperty * pGrp,* pRem;
	CDPoint ptNew1,ptNew2;
	int rt;
	ELEMENT ele;
	double lng;
	CDPoint ptInt,pt1,pt2,pt;
	m_pEle1st->IsPtOnLine(m_pt1st,pt1,lng);
	m_pEle2nd->IsPtOnLine(m_pt2nd,pt2,lng);
	rt = m_pEle1st->Intersection(m_pEle2nd,pt1,ptInt,ele);
	if(rt)
	{
		CDraw * pDraw;
		double l2 = pt1.Length(m_pEle1st->GetPoint());
		double l1 = ptInt.Length(m_pEle1st->GetPoint());
		double ang1 = ptInt.Angle(pt1);
		pDraw = m_pEle1st->CreateEle();
		if(l1 > l2)
		{
			double d3 = pDraw->GetPoint().Angle(pDraw->GetPoint(FALSE));
			ptNew1 = ptInt.Rotate(ang1,m_offlng);
			if(fabs(ang1-d3) > 0.01)
				pDraw->SetPoint(ptNew1,FALSE);
			else
				pDraw->SetPoint(ptNew1);
		}
		else
		{
			ptNew1 = ptInt.Rotate(ang1,m_offlng);
			pDraw->SetPoint(ptNew1);
		}
		m_pEle1st->PlotEntity(m_pView,m_pDArray->m_hDC,0);
		pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
		pGrp = m_pDArray->m_pUndo->SaveUndo(pDraw);
		pRem = m_pDArray->GetAt(m_pEle1st->GetLayer());
		pRem->GetHead()->ExtractDraw(m_pEle1st);
		pGrp->GetHead()->AddUndoDelete(m_pEle1st);

		l2 = m_pEle2nd->GetPoint().Length(pt2);
		l1 = ptInt.Length(m_pEle2nd->GetPoint());
		ang1 = ptInt.Angle(pt2);
		pDraw = m_pEle2nd->CreateEle();
		if(l1 > l2)
		{
			double d3 = pDraw->GetPoint().Angle(pDraw->GetPoint(FALSE));
			ptNew2 = ptInt.Rotate(ang1,m_offlng);
			if(fabs(ang1-d3) > 0.01)
				pDraw->SetPoint(ptNew2,FALSE);
			else
				pDraw->SetPoint(ptNew2);
		}
		else
		{
			ptNew2 = ptInt.Rotate(ang1,m_offlng2);
			pDraw->SetPoint(ptNew2);
		}
		m_pEle2nd->PlotEntity(m_pView,m_pDArray->m_hDC,0);
		pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
		pGrp->GetHead()->AddUndo(pDraw);
		pRem = m_pDArray->GetAt(m_pEle2nd->GetLayer());
		pRem->GetHead()->ExtractDraw(m_pEle2nd);
		pGrp->GetHead()->AddUndoDelete(m_pEle2nd);

		pDraw = new CLine(m_pView,ptNew1,ptNew2);
		pGrp->GetHead()->AddUndo(pDraw);
		m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
		pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
	}
	else
		::	PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_NOTFOUND_INT);
	return;
}
void CCreateEdit::FilletL2L()
{
	int rt;
	BOOL rt2,rt1;
	CDPoint ip1,ip2;
	double lng,sa,ea;
	CLine off1,off2;
	ELEMENT ele;
	((CLine*)m_pEle1st)->Offset(m_pt2nd,m_offlng,off1);
	((CLine*)m_pEle2nd)->Offset(m_pt1st,m_offlng,off2);
	rt = off1.Intersection(&off2,m_pt1st,m_ptCen,ele);
	if(rt)
	{
		CDraw * pArc = NULL;
	  if(m_offlng != 0)
		{
			rt1 = ((CLine*)m_pEle1st)->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = ((CLine*)m_pEle2nd)->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);
			CalcuAngle(sa,ea);
			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
			pArc->PlotEntity(m_pView,m_pDArray->m_hDC,pArc->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);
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
			m_pUndo->GetHead()->AddUndoDelete(m_pEle1st);
			m_pUndo->GetHead()->AddUndoDelete(m_pEle2nd);
			m_pDArray->GetAt(m_pEle1st->GetLayer())->GetHead()->ExtractDraw(m_pEle1st);
			m_pDArray->GetAt(m_pEle2nd->GetLayer())->GetHead()->ExtractDraw(m_pEle2nd);
			m_pEle1st->PlotEntity(m_pView,m_pDArray->m_hDC,COLOR_REMOVE);
			m_pEle2nd->PlotEntity(m_pView,m_pDArray->m_hDC,COLOR_REMOVE);

			CDraw * pDraw;
			pDraw = new CLine();
			pDraw->DuplicateTrim(m_pEle1st,m_pt1st,ip1);
			pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
			m_pUndo->GetHead()->AddUndo(pDraw);

			pDraw = new CLine();
			pDraw->DuplicateTrim(m_pEle2nd,m_pt2nd,ip2);
			pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
			m_pUndo->GetHead()->AddUndo(pDraw);
		}
		if(pArc)
			pArc->PlotEntity(m_pView,m_pDArray->m_hDC,pArc->GetColorRGB());
	}
	else
		::	PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_NOTFOUND_INT);

	return;
}
void CCreateEdit::FilletC2C()
{
	int rt;
	BOOL rt2,rt1;
	CDPoint ip1,ip2;
	double lng,sa,ea;
	ELEMENT ele;
	CCircle off1,off2;
	((CCircle*)m_pEle1st)->Offset(m_pt2nd,m_offlng,off1);
	((CCircle*)m_pEle2nd)->Offset(m_pt1st,m_offlng,off2);
	rt = off1.Intersection(&off2,m_pt1st,m_ptCen,ele);
	if(rt)
	{
#ifdef _DEBUG
	m_ptCen.PlotEntity(m_pView,m_pDArray->m_hDC,255);
#endif
	  if(m_offlng != 0)
		{
			rt1 = m_pEle1st->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = m_pEle2nd->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);
			CalcuAngle(sa,ea);
			CArc * pArc;
			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
			pArc->PlotEntity(m_pView,m_pDArray->m_hDC,pArc->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);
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
			if(m_pEle1st->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(m_pEle1st);
				m_pDArray->GetAt(m_pEle2nd->GetLayer())->GetHead()->ExtractDraw(m_pEle1st);
				m_pEle1st->PlotEntity(m_pView,m_pDArray->m_hDC,COLOR_REMOVE);
				CDraw * pDraw;
				pDraw = new CArc();
				pDraw->DuplicateTrim(m_pEle1st,m_pt1st,ip1);
				pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				m_pUndo->GetHead()->AddUndo(pDraw);

			}
			if(m_pEle2nd->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(m_pEle2nd);
				m_pDArray->GetAt(m_pEle2nd->GetLayer())->GetHead()->ExtractDraw(m_pEle2nd);
				m_pEle2nd->PlotEntity(m_pView,m_pDArray->m_hDC,COLOR_REMOVE);
				CDraw * pDraw;
				pDraw = new CArc();
				pDraw->DuplicateTrim(m_pEle2nd,m_pt2nd,ip2);
				pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
		}
	}
	else
		::	PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_NOTFOUND_INT);
	return;
}

void CCreateEdit::FilletL2C()
{
	CLine off1;
	CCircle off2;
	int rt;
	BOOL rt2,rt1;
	CDPoint ip1,ip2;
	double lng,sa,ea;
	ELEMENT ele;

	((CLine*)m_pEle1st)->Offset(m_pt2nd,m_offlng,off1);
	((CCircle*)m_pEle2nd)->Offset(m_pt1st,m_offlng,off2);
	rt = off1.Intersection(&off2,m_pt2nd,m_ptCen,ele);
	if(rt)
	{
#ifdef _DEBUG
	m_ptCen.PlotEntity(m_pView,m_pDArray->m_hDC,255);
#endif
	  if(m_offlng != 0)
		{
			rt1 = ((CLine*)m_pEle1st)->IsPtOnLine(m_ptCen,ip1,lng);
			sa = m_ptCen.Angle(ip1);
			rt2 = ((CLine*)m_pEle2nd)->IsPtOnLine(m_ptCen,ip2,lng);
			ea = m_ptCen.Angle(ip2);

			CalcuAngle(sa,ea);
			CArc * pArc;
			pArc = new CArc(m_pView,m_ptCen,m_offlng,sa,ea);
			pArc->PlotEntity(m_pView,m_pDArray->m_hDC,pArc->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pArc);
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
			m_pUndo->GetHead()->AddUndoDelete(m_pEle1st);
			m_pDArray->GetAt(m_pEle1st->GetLayer())->GetHead()->ExtractDraw(m_pEle1st);
			m_pEle1st->PlotEntity(m_pView,m_pDArray->m_hDC,COLOR_REMOVE);

			CDraw * pDraw;
			pDraw = new CLine();
			pDraw->DuplicateTrim(m_pEle1st,m_pt1st,ip1);
			pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
			m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
			m_pUndo->GetHead()->AddUndo(pDraw);

			if(m_pEle2nd->GetShapeType() == ENT_ARC)
			{
				m_pUndo->GetHead()->AddUndoDelete(m_pEle2nd);
				m_pDArray->GetAt(m_pEle2nd->GetLayer())->GetHead()->ExtractDraw(m_pEle2nd);
				m_pEle2nd->PlotEntity(m_pView,m_pDArray->m_hDC,COLOR_REMOVE);

				CDraw * pDraw;
				pDraw = new CArc();
				pDraw->DuplicateTrim(m_pEle2nd,m_pt2nd,ip2);
				pDraw->PlotEntity(m_pView,m_pDArray->m_hDC,pDraw->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pDraw);
				m_pUndo->GetHead()->AddUndo(pDraw);
			}
		}
////////////  라운딩 원호의 시작각을 얻어낸다.
	}
	else
		::	PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_NOTFOUND_INT);
	return;
}


void CCreateEdit::Add()
{
	CDPoint ptint;
	switch(m_mode)
	{
		case _FILLET:
		{
			if((m_pEle1st->GetShapeType() == ENT_LINE) && (m_pEle2nd->GetShapeType() == ENT_LINE))
				FilletL2L();
			else if((m_pEle1st->GetShapeType() != ENT_LINE) && (m_pEle2nd->GetShapeType() != ENT_LINE))
			{
				FilletC2C();
			}
			else if((m_pEle1st->GetShapeType() == ENT_LINE) && (m_pEle2nd->GetShapeType() != ENT_LINE))
			{
				FilletL2C();
			}
			else if((m_pEle1st->GetShapeType() != ENT_LINE) && (m_pEle2nd->GetShapeType() == ENT_LINE))
			{
				CDraw * ptmp;
				ptmp = m_pEle1st;
				m_pEle1st = m_pEle2nd;
				m_pEle2nd = ptmp;
				CDPoint ptz;
				ptz = m_pt1st;
				m_pt1st = m_pt2nd;
				m_pt2nd = ptz;
				FilletL2C();
			}
		}break;
		case _OFFSET:
		{
			CDraw * pEle;
			if(m_modeOffset == 1)
			{
				CDrawLinkProperty * pUndoGrp;
				pEle = m_pEle1st->Offset(m_pt2nd,m_offlng/2);
				pEle->PlotEntity(m_pView,m_pDArray->m_hDC,pEle->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
				pUndoGrp = m_pDArray->m_pUndo->SaveUndo(pEle);		
				pEle = m_pEle1st->Offset(m_pt2nd,-m_offlng/2);
				pEle->PlotEntity(m_pView,m_pDArray->m_hDC,pEle->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
				pUndoGrp->GetHead()->AddUndo(pEle);
			}
			else
			{
				pEle = m_pEle1st->Offset(m_pt2nd,m_offlng);
				pEle->PlotEntity(m_pView,m_pDArray->m_hDC,pEle->GetColorRGB());
				m_pDArray->GetAt(m_pView->layer)->GetHead()->Add(pEle);
				m_pDArray->m_pUndo->SaveUndo(pEle);		
			}
		}break;
		case _CHAMFER:
		{
			ChamferL2L();
		}break;
	}
}

void CCreateEdit::SetInput(CString str)
{
	double x,y;
	str.Trim();
	if(m_iLBtnCount == 0)
	{
		if(IsNumeric(str,x))
		{
			ProcessInput(CDPoint(x,x),NULL,true);
		}
		else if(str.GetLength() == 0)
			ProcessInput(CDPoint(m_offlng,m_offlng2),NULL,true);
		else if(IsNumeric_XY(str,x,y,FALSE))
			ProcessInput(CDPoint(x,y),NULL,true);
		else
		{
			if(GetMode() == _OFFSET)
			{
				if((str == 'b') || (str == 'B'))
				{
					m_modeOffset = 1;
					::SendMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(3));
				}
				else if((str == 'c') || (str == 'C'))
				{
					m_modeOffset = 2;
					::SendMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(4));
				}
//				::SendMessage(m_hwndView, WM_APP+101, MSG_COMMAND_DEFAULT,(LPARAM)this);
 			}
			else
				::PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_SYNTAX_ERR);
		}
	}
	else if((m_iLBtnCount == 3) && IsNumeric(str,x))
	{
			ProcessInput(CDPoint(x,x),NULL,true);
	}
	else
		::PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_SYNTAX_ERR);
}

void CCreateEdit::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	CDC * pDC;
	pDC = m_pMainView->GetDC();
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_offlng = pt.x;
			m_offlng2 = pt.y;
			m_stDefault.Format(_T("%f"),m_offlng);
			::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(++m_iLBtnCount));
		}break;
		case 1:
		{
			if((GetMode() == _OFFSET) && (m_modeOffset == 1))
			{
				m_pEle1st = pDraw;
				m_pt2nd = pt;
				Add();
			}
			else
			{
				pDraw->plotEntityScreen(m_pView,pDC,COLOR_INFO);
				m_pEle1st = pDraw;
				m_pt1st = pt;
				m_ptScreen1st = m_ptCurrentCursor;
				::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(++m_iLBtnCount));
			}
		}break;
		case 2:
		{
			if(GetMode() == _FILLET)
			{
				if(pDraw)
					pDraw->plotEntityScreen(m_pView,pDC,COLOR_INFO);
				m_pEle2nd = pDraw;
				m_ptScreen2nd = m_ptCurrentCursor;
				m_pt2nd = pt;
				Add();
				m_iLBtnCount = 1;
				::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
			}
			else if(GetMode() == _OFFSET)
			{
				m_pt2nd = pt.Screen2Real(m_pView);
				if(m_modeOffset >= 2)
				{
					m_iLBtnCount = 3;
					::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
				}
				else
				{
					Add();
					m_iLBtnCount = 1;
					::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
				}
			}
			else if(GetMode() == _CHAMFER)
			{
				m_pt2nd = pt;
				m_pEle2nd = pDraw;
				Add();
				m_iLBtnCount = 1;
				::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
			}
		}break;
		case 3:
		{
			if(m_modeOffset == 3)
				m_offlng = m_offlng + pt.x;
			else
				m_offlng = pt.x;

			Add();
			::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
		}break;
	}
	m_pMainView->ReleaseDC(pDC);
/*				m_pt3rd = pt;
				m_ptScreen3rd = m_pt3rd.Real2Screen(m_pView);
				m_angStart = m_pt1st.Angle(m_pt2nd);
				m_angEnd = m_pt1st.Angle(m_pt3rd);
				m_iLBtnCount = 0;
				Add();
*/
//			case 1: ::PostMessage(m_hwndView, WM_APP+101, MSG_NOTFOUND,FLG_NONE);break;
//			case 2: ::PostMessage(m_hwndView, WM_APP+101, MSG_INPUT,FLG_NEXT);;break;
//			case 3: ::PostMessage(m_hwndView, WM_APP+101, MSG_NOTFOUND,FLG_SAME);break;
}

void CCreateEdit::OnRButtonDown(UINT nFlags, CPoint point)
{
	if((m_iLBtnCount == 0) && (GetMode() == _OFFSET) && (m_modeOffset == 2))
	{
		m_modeOffset = 3;
		m_iLBtnCount = 1;
		m_offlng = 0;
		::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
	}
}

void CCreateEdit::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int cnt;
	CDPoint ptPick;
	CDraw * pDraw = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if((GetMode() == _OFFSET) && (m_modeOffset == 2))
			{
				m_iLBtnCount = 1;
				::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
			}
		}break;
		case 1:
		{
			pDraw =	FindItem(FIND_NEAR,pt,ptPick,cnt);
			if(pDraw)
				ProcessInput(ptPick,pDraw);
			else
			::PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_NONE);
		}break;
		case 2:
		{
			switch(m_mode)
			{
				case _FILLET:
				case _CHAMFER:
				{
					pDraw =	FindItem(FIND_NEAR,pt,ptPick,cnt);
					if(pDraw)
					{
						if(pDraw != m_pEle1st)
							ProcessInput(ptPick,pDraw);
						else
						::PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_SAME);
					}
					else
					::PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_NONE);
				}break;
				case  _OFFSET:
				{
					ptPick = pt;
					ptPick.Screen2Real(m_pView);
					ProcessInput(ptPick,NULL);
				}break;
			}
		}break;
		default: ::PostMessage(m_hwndView, WM_APP+101, MSG_ERROR,FLG_SYNTAX_ERR_NO);break;
	}
	return;
}
void CCreateEdit::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

void CCreateEdit::SetMode(int type)
{
	m_mode = type;
	CWinApp *pApp = AfxGetApp();
	switch(m_mode)
	{
		case _FILLET:
		{
			m_stDefault = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("FILLET"),_T(""));
			m_offlng = _wtof(m_stDefault);
		}break;
		case _OFFSET:
		{
			m_stDefault = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("OFFSET"),_T(""));
			m_offlng = _wtof(m_stDefault);
		}break;
		case _CHAMFER:
		{
			m_stDefault = pApp->GetProfileString(_T("DEFAULT_VALUE"),_T("CHAMFER"),_T(""));
//			m_offlng = _wtof(m_stDefault);
		}break;
	}
	::SendMessage(m_hwndView, WM_APP+101, MSG_COMMAND_DEFAULT,(LPARAM)this);
}

bool CCreateEdit::Escape()
{
	bool rt;
//	RemoveRuler();
	if(m_iLBtnCount == 0)
	{
		if((GetMode() == _OFFSET) && (m_modeOffset != 0))
		{
			::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
			m_modeOffset = 0;
			rt = true;
		}
		else rt = false;
	}
	else
	{
		if(m_iLBtnCount == 3)
			m_offlng = 0;
		m_iLBtnCount--;
		::PostMessage(m_hwndView, WM_APP+101, MSG_COMMAND,GetMessage(m_iLBtnCount));
		rt = true;
	}
	return rt;
}

