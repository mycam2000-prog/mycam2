#include "StdAfx.h"
#include "resource.h"

#include "../mydraw/polyline.h"
#include "../mydraw/polylineoffset.h"
#include "../mydraw/polylineoffsetseries.h"
#include "../mydraw/PolyLineOffsetChain.h"
#include "../mydraw/PolyLineholesplit.h"
#include "../mydraw/line.h"
#include "../mydraw/arc.h"
#include "CreateOffset.h"
#include <set>

void DumpPolyLine(LPCTSTR szTitle, CPolyLine* pPoly);   // 전역 함수 선언
enum ARRAY_TYPE {_NORMAL,_BOTH,_CONTINUE,_MOVE};
#define NO_POINT_DIG 7

// Clip pPath at the escape circle (ptCenter, dRadius).
// All segments inside the circle are removed; gaps are bridged by arcs on the
// circle perimeter.  No-op when dRadius <= 0.
static int LineCircleIsect2(
    double p1x, double p1y, double p2x, double p2y,
    double cx,  double cy,  double R,
    double& t1, double& t2)
{
    double dx = p2x-p1x, dy = p2y-p1y;
    double fx = p1x-cx,  fy = p1y-cy;
    double A  = dx*dx + dy*dy;
    if(A < 1e-20) return 0;
    double B  = 2.0*(fx*dx + fy*dy);
    double C  = fx*fx + fy*fy - R*R;
    double D  = B*B - 4.0*A*C;
    if(D < 0.0) return 0;
    D = sqrt(D);
    double ra = (-B - D) / (2.0*A);
    double rb = (-B + D) / (2.0*A);
    const double eps = 1e-9;
    t1 = t2 = 0.0;
    int n = 0;
    if(ra > -eps && ra < 1.0+eps) { t1 = (ra<0.0?0.0:(ra>1.0?1.0:ra)); n++; }
    if(rb > -eps && rb < 1.0+eps) {
        double tb = (rb<0.0?0.0:(rb>1.0?1.0:rb));
        if(n==0) t1 = tb; else t2 = tb;
        n++;
    }
    if(n==2 && t1 > t2) { double tmp=t1; t1=t2; t2=tmp; }
    return n;
}

static void AppendBridgeArc(std::vector<CDraw*>& out, CDPoint c, double R,
                              CDPoint ptA, CDPoint ptB)
{
    const double dPI = 3.14159265358979323846;
    if(ptA.Length(ptB) < 1e-6) return;
    double angA = atan2(ptA.y - c.y, ptA.x - c.x);
    double angB = atan2(ptB.y - c.y, ptB.x - c.x);
    double dAng = angB - angA;
    while(dAng <  0.0)      dAng += 2.0*dPI;
    while(dAng > 2.0*dPI)    dAng -= 2.0*dPI;
    int dir = (dAng <= dPI) ? DIR_CCW : DIR_CW;
    CArc* pArc = new CArc(c, R, angA, angB, dir);
    pArc->m_pNext = pArc->m_pPre = NULL;
    out.push_back((CDraw*)pArc);
}

static void ApplyEscapeRadiusToPath(CPolyLine* pPath, CDPoint ptCenter, double dRadius)
{
    if(pPath == NULL || dRadius < 1e-9) return;
    CDraw* p = pPath->GetHead();
    if(p == NULL) return;

    std::vector<CDraw*> inSeg;
    while(p) { CDraw* pn=p->m_pNext; p->m_pNext=p->m_pPre=NULL; inSeg.push_back(p); p=pn; }
    pPath->SetHead(NULL);

    std::vector<CDraw*> out;
    const double R   = dRadius;
    const double tol = 1e-3;

    CDPoint ptGapStart, ptFirstExit;
    bool    bInGap = false, bHaveFirst = false;

    for(int si = 0; si < (int)inSeg.size(); si++)
    {
        CDraw*  seg = inSeg[si];
        CDPoint ptS = seg->GetPoint(TRUE);
        CDPoint ptE = seg->GetPoint(FALSE);
        bool    bSin = (ptS.Length(ptCenter) < R - tol);
        bool    bEin = (ptE.Length(ptCenter) < R - tol);

        if(bSin && bEin)
        {
            delete seg;
        }
        else if(!bSin && !bEin)
        {
            double t1=0.0, t2=0.0;
            int n = LineCircleIsect2(ptS.x,ptS.y,ptE.x,ptE.y,
                                     ptCenter.x,ptCenter.y, R, t1, t2);
            if(n == 2 && (t2-t1) > tol)
            {
                CDPoint ptA(ptS.x + t1*(ptE.x-ptS.x), ptS.y + t1*(ptE.y-ptS.y));
                CDPoint ptB(ptS.x + t2*(ptE.x-ptS.x), ptS.y + t2*(ptE.y-ptS.y));
                if(bInGap) { AppendBridgeArc(out,ptCenter,R,ptGapStart,ptS); bInGap=false; }
                if(ptS.Length(ptA) > tol) {
                    CLine* pL=new CLine(ptS,ptA); pL->m_pNext=pL->m_pPre=NULL; out.push_back((CDraw*)pL);
                }
                AppendBridgeArc(out, ptCenter, R, ptA, ptB);
                if(ptB.Length(ptE) > tol) {
                    CLine* pL=new CLine(ptB,ptE); pL->m_pNext=pL->m_pPre=NULL; out.push_back((CDraw*)pL);
                }
                delete seg;
            }
            else
            {
                if(bInGap) { AppendBridgeArc(out,ptCenter,R,ptGapStart,ptS); bInGap=false; }
                out.push_back(seg);
            }
        }
        else if(!bSin && bEin)
        {
            double t1=0.0, t2=0.0;
            int n = LineCircleIsect2(ptS.x,ptS.y,ptE.x,ptE.y,
                                     ptCenter.x,ptCenter.y, R, t1, t2);
            double tEntry = (n >= 1) ? t1 : 0.0;
            CDPoint ptEntry(ptS.x + tEntry*(ptE.x-ptS.x), ptS.y + tEntry*(ptE.y-ptS.y));
            if(bInGap) { AppendBridgeArc(out,ptCenter,R,ptGapStart,ptS); bInGap=false; }
            if(ptS.Length(ptEntry) > tol) {
                CLine* pL=new CLine(ptS,ptEntry); pL->m_pNext=pL->m_pPre=NULL; out.push_back((CDraw*)pL);
            }
            ptGapStart = ptEntry;
            bInGap     = true;
            delete seg;
        }
        else
        {
            double t1=0.0, t2=0.0;
            int n = LineCircleIsect2(ptS.x,ptS.y,ptE.x,ptE.y,
                                     ptCenter.x,ptCenter.y, R, t1, t2);
            double tExit = (n >= 2) ? t2 : (n==1 ? t1 : 1.0);
            CDPoint ptExit(ptS.x + tExit*(ptE.x-ptS.x), ptS.y + tExit*(ptE.y-ptS.y));
            if(bInGap) { AppendBridgeArc(out,ptCenter,R,ptGapStart,ptExit); bInGap=false; }
            if(!bHaveFirst) { ptFirstExit=ptExit; bHaveFirst=true; }
            if(ptExit.Length(ptE) > tol) {
                CLine* pL=new CLine(ptExit,ptE); pL->m_pNext=pL->m_pPre=NULL; out.push_back((CDraw*)pL);
            }
            delete seg;
        }
    }

    if(bInGap && bHaveFirst && ptGapStart.Length(ptFirstExit) > tol)
        AppendBridgeArc(out, ptCenter, R, ptGapStart, ptFirstExit);

    for(int i = 0; i < (int)out.size(); i++)
        pPath->AddVertex(out[i], FALSE);

    pPath->SetCount();
    pPath->SetRect();
}
CCreateOffset::CCreateOffset(void)
{
	InitSet();
//	m_bRbutton_tool = TRUE;
}

CCreateOffset::CCreateOffset(CWnd * pMainWnd,CDrawLinkArray * pArr)
{
	CString str= _T("**Offset-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	InitSet();
	m_pUndo = NULL;
	m_bAbs = true;
	m_modeOffset = _NORMAL;
	m_iLBtnCount = 0;
	m_offlng = g_GetDefaultValue(OFF_DIST);
	SetCreateMessage(0,IDS_MESSAGE_14);
//	SetCreateMessage(1,IDS_MESSAGE_274);
	SetCreateMessage(1,IDS_MESSAGE_7);
	SetCreateMessage(2,IDS_MESSAGE_19);
	SetCreateMessage(3,IDS_MESSAGE_40);
	SetCreateMessage(4,IDS_MESSAGE_41);
	m_itemmask = MY_LINE | MY_ARC | MY_CIRCLE | MY_POLYLINE | MY_ELLIPSE | MY_INSERT | MY_LWPOLYLINE | MY_SPLINE;
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
}

CCreateOffset::~CCreateOffset(void)
{
	CString str= _T("**Offset-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateOffset::CalcuAngle(double & angStart,double & angEnd)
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


void CCreateOffset::Add()
{
	CDraw * pEle;
	if(m_modeOffset == _NORMAL)
	{
		m_pFind1st->ClearSelect(TRUE);
		m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
		pEle = m_pFind1st->Offset(m_pt2nd,m_offlng);
		if(pEle)
		{
			pEle->SetRect();
			pEle->SetColor(m_pView->color);
			m_pDArray->GetAt(pEle->GetLayer())->GetHead()->Add(pEle);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
			m_pDArray->m_pUndo->SaveUndo(pEle);		
		}
		m_pFind1st = NULL;
	}
	if(m_modeOffset == _MOVE)
	{
		CDrawLinkProperty * pUndoGrp;
		m_pFind1st->glPlotHidden(GetViewHDC(),GetViewHGLRC());
		m_pFind1st->ClearSelect(TRUE);
		pEle = m_pFind1st->Offset(m_pt2nd,m_offlng);
		if(pEle)
		{
			pEle->SetRect();
			pEle->SetColor(m_pView->color);
			m_pDArray->GetAt(pEle->GetLayer())->GetHead()->Add(pEle);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
			pUndoGrp = m_pDArray->m_pUndo->SaveUndo(pEle);		
			CDrawLinkProperty * pDel;
			pDel = m_pDArray->GetAt(m_pFind1st->GetLayer());
			pDel->GetHead()->Extract(m_pFind1st);
			pUndoGrp->GetHead()->AddUndoDelete(m_pFind1st);
		}
		m_pFind1st = NULL;
	}
	else if(m_modeOffset == _BOTH)
	{
		CDrawLinkProperty * pUndoGrp;
		m_pFind1st->ClearSelect(TRUE);
		m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColorRGB());
		pEle = m_pFind1st->Offset(m_pt2nd,m_offlng/2);
		if(pEle)
		{
			pEle->SetRect();
			pEle->SetColor(m_pView->color);
			m_pDArray->GetAt(pEle->GetLayer())->GetHead()->Add(pEle);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
			pUndoGrp = m_pDArray->m_pUndo->SaveUndo(pEle);		
		}
		pEle = m_pFind1st->Offset(m_pt2nd,-m_offlng/2);
		if(pEle)
		{
			pEle->SetRect();
			pEle->SetColor(m_pView->color);
			m_pDArray->GetAt(pEle->GetLayer())->GetHead()->Add(pEle);
			pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
			pUndoGrp->GetHead()->AddUndo(pEle);
		}
		m_pFind1st = NULL;
	}
	else if(m_modeOffset == _CONTINUE)
	{
		pEle = m_pFind1st->Offset(m_pt2nd,m_offlng);
		pEle->SetRect();
		pEle->ClearSelect(TRUE);
		pEle->SetColor(m_pView->color);
		m_pDArray->GetAt(pEle->GetLayer())->GetHead()->Add(pEle);
		pEle->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pEle->GetColorRGB());
		m_pDArray->m_pUndo->SaveUndo(pEle);		
		if(m_bAbs == false)
		{
			CDPoint pt;
			pt = pEle->GetOriginPoint() - m_pFind1st->GetOriginPoint(); 
			m_pt2nd += pt;
			m_pFind1st->ClearSelect(TRUE);
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColorRGB());
			m_pFind1st = pEle;
			m_pFind1st->SetSelected(FLAG_SELECT);
			m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColor(0));
		}
	}
}

BOOL CCreateOffset::SetInput(UINT nChar,LPCTSTR str)
{
	double x;
//	if(str.IsEmpty()) return FALSE;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(str == NULL)
			{
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				ProcessInput(CDPoint(m_offlng,m_offlng),NULL,true);
			}
			else if((wcscmp(str,_T("o")) == 0) || (wcscmp(str,_T("O")) == 0))
			{
				m_modeOffset = _NORMAL;
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(3),(PVOID)&m_offlng);
			}
			else if((wcscmp(str,_T("m")) == 0) || (wcscmp(str,_T("M")) == 0))
			{
				m_modeOffset = _MOVE;
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(3),(PVOID)&m_offlng);
			}
			else if((wcscmp(str,_T("b")) == 0) || (wcscmp(str,_T("B")) == 0))
			{
				m_modeOffset = _BOTH;
//				SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
			//	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(3),(PVOID)&m_offlng);
			}
			else if((wcscmp(str,_T("c")) == 0) || (wcscmp(str,_T("C")) == 0))
			{
				m_modeOffset = _CONTINUE;
				m_iLBtnCount = 3;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(4));
				SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
			}
			else if(IsNumeric(str,x,true))
			{
				m_stDefault = str;
				ProcessInput(CDPoint(x,x),NULL,true);
			}
		}break;
		case 3:
		{
			if(str == NULL)
			{
				ProcessInput(CDPoint(m_offlng,m_offlng),NULL,true);
			}
			else if(IsNumeric(str,x,true))
			{
				m_stDefault = str;
				ProcessInput(CDPoint(x,x),NULL,true);
			}
		}break;
		default:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);break;
	}
	return TRUE;
}

void CCreateOffset::ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn)
{
	switch(m_iLBtnCount)
	{
		case 0:
		{
			m_offlng = pt.x;
			g_SetDefaultValue(OFF_DIST,m_offlng,NO_POINT_DIG);
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			g_SetSnapMode(FALSE);
			FindThreadStart();
			ClearBits(MY_POINT|MY_DIM|MY_TEXT|MY_INSERT|MY_LEADER|MY_SOLID);
		}break;
		case 1:
		{
			if(m_modeOffset == _BOTH)
			{
				m_pFind1st = pDraw;
				m_pt2nd = pt;
				Add();
			}
			else
			{
//				pDraw->plotEntityScreen(m_pView,pDC,COLOR_INFO);
				m_pFind1st = pDraw;
				m_pFind1st->SetSelected(FLAG_SELECT);
				m_pt1st = pt;
				m_ptScreen1st = m_ptCurrentCursor;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
		}break;
		case 2:
		{
			if((m_modeOffset == _NORMAL) || (m_modeOffset == _MOVE))
			{
				m_pt2nd = pt.Screen2Real(m_pView);
				Add();
				m_iLBtnCount = 1;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
			{
				m_pt2nd = pt.Screen2Real(m_pView);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(3));
				m_iLBtnCount++;
			}
		}break;
		case 3:
		{
			m_offlng = pt.x;
			Add();
			SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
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
}

void CCreateOffset::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 0)
			{
					ProcessInput(CDPoint(m_offlng,m_offlng),NULL,true);
//					m_iLBtnCount = 1;
//					m_bAbs = false;
//					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else if(m_iLBtnCount == 1)
			{
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
			}
			else if(m_iLBtnCount == 2)
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(--m_iLBtnCount));
				if(m_pFind1st)
				{
			//		m_pFind1st->SetSelected(FLAG_SELECT);
					m_pFind1st->ClearSelect(TRUE);
					m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColorRGB());
				}
			}
			else if((m_iLBtnCount == 3) && (m_modeOffset == _CONTINUE))
			{
					m_iLBtnCount = 1;
					m_bAbs = false;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
					CString str= _T("Pressed right button");
					SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			}
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

void CCreateOffset::OnLButtonDown(UINT nFlags, CPoint pt)
{
	int cnt;
	CDPoint ptPick;
	ptPick = pt;
	ptPick = ptPick.Screen2Real(m_pView);
	CDraw * pDraw = NULL;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(m_modeOffset == _CONTINUE)
			{
				m_iLBtnCount = 1;
				m_bAbs = true;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
		}break;
		case 1:
		{
			pDraw =	GetThreadEle();
			if(pDraw)
			{
				ThreadSuspend();
				DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
				ProcessInput(ptPick,pDraw);
			}
			else
				SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_NOTFOUND);
		}break;
		case 2:
		{
			ptPick = pt;
			ptPick.Screen2Real(m_pView);
			ProcessInput(ptPick,NULL);
			ThreadResume();
		}break;
		case 3:
		{
			if(m_modeOffset == _CONTINUE)
			{
				m_iLBtnCount = 1;
				m_bAbs = true;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				CString str= _T("Pressed left button");
				SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
				ThreadResume();
			}
		}break;
		default: SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);break;
	}
	return;
}
void CCreateOffset::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

bool CCreateOffset::Escape(int mode)
{
	bool rt=true;
//	RemoveRuler();
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount == 0)
			{
				rt = false;
			}
			else if(m_iLBtnCount == 2)
			{
				m_pFind1st->ClearSelect(TRUE);
				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				rt = true;
			}
			else if(m_iLBtnCount == 3)
			{
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				rt = true;
			}
			else
			{
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				rt = true;
			}
		}break;
	}
	return rt;
}

///////////////////////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////////////////////
CCreateOffsetPoly::CCreateOffsetPoly(void)
{
	InitSet();
//	m_bRbutton_tool = TRUE;
}

CCreateOffsetPoly::CCreateOffsetPoly(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode)
{
	CString str= _T("**CCreateOffsetPoly-Start");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	m_pMainWnd = pMainWnd;
	m_pDArray = pArr;
	m_pView = m_pDArray->GetViewProperty();
	m_modeCorner = mode;
	InitSet();
	m_pUndo = NULL;
	m_bAbs = true;
	m_iLBtnCount = 0;
	m_dEscapeRadius = 0.0;
	m_offlng = g_GetDefaultValue(OFF_DIST);
	SetCreateMessage(0,IDS_MESSAGE_137);
	SetCreateMessage(1,IDS_MESSAGE_274);
	SetCreateMessage(2,IDS_MESSAGE_7);
	SetCreateMessage(3,IDS_MESSAGE_19);
	m_itemmask = MY_LINE | MY_ARC ;//| MY_CIRCLE | MY_POLYLINE | MY_ELLIPSE | MY_LWPOLYLINE | MY_SPLINE;
	SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
}

CCreateOffsetPoly::~CCreateOffsetPoly(void)
{
	CString str= _T("**CCreateOffsetPoly3-End");
	SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
}

void CCreateOffsetPoly::CalcuAngle(double & angStart,double & angEnd)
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


BOOL CCreateOffsetPoly::SetInput(UINT nChar,LPCTSTR str)
{
	double x;
//	if(str.IsEmpty()) return FALSE;
	switch(m_iLBtnCount)
	{
		case 0:
		{
			if(str == NULL)
			{
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				g_SetDefaultValue(OFF_DIST,m_offlng);
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
				FindThreadStart(MY_ARC|MY_LINE);
				g_SetSnapMode(FALSE);
			}
			else if(IsNumeric(str,x,true))
			{
				m_offlng = x;
				m_stDefault = str;
				m_iLBtnCount = 2;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				FindThreadStart(MY_ARC|MY_LINE);
				g_SetSnapMode(FALSE);
			}
		}break;
		case 1:
		{
			if(str == NULL)
			{
				m_dEscapeRadius = 0.0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
			else if(IsNumeric(str,x,true))
			{
				m_dEscapeRadius = (x > 0) ? x : 0.0;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(++m_iLBtnCount));
			}
		}break;
		default:
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_SYNTAX);break;
	}
	return TRUE;
}


void CCreateOffsetPoly::OnRButtonDown(UINT nFlags, CPoint point)
{
	if(g_isRButton_Enter() == TRUE)
	{
		CDraw * pDraw=NULL;
		if(FindMultiEntities(MK_RBUTTON,&m_Arrmulti,&pDraw) == FALSE)
		{
			if(m_iLBtnCount == 0)
			{
					m_iLBtnCount = 1;
					m_bAbs = false;
					SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			}
			else if(m_iLBtnCount == 1)
			{
				m_iLBtnCount = 0;
				SendMessageCommand(MSG_COMMAND_DEFAULT,GetCreateMessage(m_iLBtnCount),(PVOID)&m_offlng);
			}
		else if(m_iLBtnCount == 2)
		{
			m_iLBtnCount = 1;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
		}
		else if(m_iLBtnCount == 3)
			{
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(--m_iLBtnCount));
				if(m_pFind1st)
				{
			//		m_pFind1st->SetSelected(FLAG_SELECT);
					m_pFind1st->ClearSelect(TRUE);
					m_pFind1st->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,m_pFind1st->GetColorRGB());
				}
			}
		}
	}
	else
		::SendMessage(g_pCWnd->GetSafeHwnd(),WM_USER_LOADTOOLBAR,(WPARAM)&point,(LPARAM)BAR_SNAP);
}

void CCreateOffsetPoly::OnLButtonDown(UINT nFlags, CPoint pt)
{
	BOOL bChain;
	CDraw * pDraw = NULL;
	switch(m_iLBtnCount)
	{
		case 3:
		{
			m_pt2nd = pt;
			m_pt2nd = m_pt2nd.Screen2Real(m_pView);
			g_pDArray->ChainSelectAll(2,NULL,NULL,m_pFind1st,m_pSel,&m_list,bChain);
			if(bChain == TRUE)
				ConvertPoly(CDPoint(0,0));
			m_list.RemoveAll();
			m_iLBtnCount = 2;
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
			ThreadResume();
		}break;
		case 2:
		{
			m_pFind1st =  GetThreadEle();
			if(m_pFind1st)
			{
				m_iLBtnCount++;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				ThreadSuspend();
				DrawHiLight_Thread(m_hdcView, m_hglrcThread, NULL);
//				DrawHiLight(TRUE);
			}
		}break;
		default: 
			SendMessageCommand(MSG_ERROR,IDS_MESSAGE_ERR_STX_NO);
			break;
	}
	return;
}

#if 0
void CCreateOffsetPoly::ConvertPoly(CDPoint pt)
{
	CDraw * pPoly, * pDraw,* pNew,* pPolyoff;
	pPoly = new CPolyLine(m_pView);
	m_pUndo = m_pDArray->m_pUndo->SaveUndo();
	POSITION pos;
	pos = m_list.GetHeadPosition();
//	pDraw = (CDraw*)m_list.GetHead();
	int lay = GetLayer();
	while (pos != NULL)
	{
		pDraw = (CDraw*)m_list.GetNext(pos);
		pDraw->ClearSelect();
		pNew = pDraw->CreateEle();
		pNew->SetColor(m_pView->color);
		pNew->SetLayer(lay);
		((CPolyLine*)pPoly)->AddVertex(pNew);
	}
	((CPolyLine*)pPoly)->Adjust(pt);
	pPoly->SetRect();

	pPolyoff = pPoly->Offset(pt,m_offlng);
	if(pPolyoff == NULL)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_84);
		delete pPoly;
		return;
	}
	pPolyoff->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pPoly->GetColorRGB());
	m_pDArray->GetAt(lay)->GetHead()->AddPolyLine((CPolyLine*)pPolyoff);
	pDraw = ((CPolyLine*)pPolyoff)->GetHead();
	while(pDraw)
	{
		m_pUndo->GetHead()->AddUndo(pDraw);
		pDraw = pDraw->m_pNext;
	}
	((CPolyLine*)pPolyoff)->SetHead(NULL);
	delete pPoly;
	delete pPolyoff;
}
#endif


// --- Coreless path builder ---
static void NearEndOfPoly(CPolyLine* pSrc, CDPoint ptRef, BOOL& bRev)
{
	CDPoint ptS = pSrc->GetPoint(TRUE);
	CDPoint ptE = pSrc->GetPoint(FALSE);
	bRev = (ptRef.Length(ptE) < ptRef.Length(ptS)) ? TRUE : FALSE;
}
static CDPoint AppendPolyToPath(CPolyLine* pOut, CPolyLine* pSrc, CDPoint ptFrom)
{
	if(!pSrc || !pSrc->GetHead()) return ptFrom;
	BOOL bRev = FALSE;
	NearEndOfPoly(pSrc, ptFrom, bRev);
	CDPoint ptStart = bRev ? pSrc->GetPoint(FALSE) : pSrc->GetPoint(TRUE);
	CDPoint ptEnd   = bRev ? pSrc->GetPoint(TRUE)  : pSrc->GetPoint(FALSE);
	if(ptFrom.Length(ptStart) > 1e-6)
	{
		CLine* pLnk = new CLine(ptFrom, ptStart);
		pLnk->m_pNext = pLnk->m_pPre = NULL;
		pOut->AddVertex((CDraw*)pLnk, FALSE);
	}
	if(!bRev)
	{
		CDraw* p = pSrc->GetHead();
		while(p){ CDraw* c = p->CreateEle(); c->m_pNext = c->m_pPre = NULL; pOut->AddVertex(c, FALSE); p = p->m_pNext; }
	}
	else
	{
		std::vector<CDraw*> sv;
		CDraw* p = pSrc->GetHead();
		while(p){ sv.push_back(p); p = p->m_pNext; }
		for(int i = (int)sv.size()-1; i >= 0; i--)
		{ CDraw* c = sv[i]->CreateEle(); c->Reverse(); c->m_pNext = c->m_pPre = NULL; pOut->AddVertex(c, FALSE); }
	}
	return ptEnd;
}
static CDPoint DfsCoreless(CPolyLine* pOut, const CPolyLineOffsetSeries& ser, int idx, CDPoint ptCur)
{
	const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(idx);
	if(!nd || !nd->pPoly) return ptCur;
	ptCur = AppendPolyToPath(pOut, nd->pPoly, ptCur);
	for(int i = 0; i < (int)nd->child.size(); i++)
		ptCur = DfsCoreless(pOut, ser, nd->child[i], ptCur);
	return ptCur;
}
static CPolyLine* BuildCorelessPath(const CPolyLineOffsetSeries& ser, VIEW* pView)
{
	if(!ser.GetNodeCount()) return NULL;
	CPolyLine* pOut = new CPolyLine(pView);
	CDPoint ptCur(0.0, 0.0);
	bool bFirst = true;
	for(int i = 0; i < ser.GetNodeCount(); i++)
	{
		const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(i);
		if(!nd || nd->nParent != -1) continue;
		if(bFirst && nd->pPoly){ ptCur = nd->pPoly->GetPoint(TRUE); bFirst = false; }
		ptCur = DfsCoreless(pOut, ser, i, ptCur);
	}
	if(!pOut->GetHead()){ delete pOut; return NULL; }
	pOut->SetCount(); pOut->SetRect();
	return pOut;
}
static const COLORREF s_branchClr[8] = {
	RGB(255, 80, 80), RGB( 80,200, 80), RGB( 80,120,255), RGB(255,160,  0),
	RGB(  0,200,200), RGB(200,  0,200), RGB(200,200,  0), RGB(180,100,255)
};
static void DrawBranch(const CPolyLineOffsetSeries& ser, int idx, int branchCol,
                       int& nextCol, HDC hdc, HGLRC hRC, VIEW* pView)
{
	const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(idx);
	if(!nd || !nd->pPoly) return;
	nd->pPoly->glPlotEntity(hdc, hRC, pView, s_branchClr[branchCol % 8]);
	int nc = (int)nd->child.size();
	if(nc == 1)
	{
		DrawBranch(ser, nd->child[0], branchCol, nextCol, hdc, hRC, pView);
	}
	else
	{
		for(int i = 0; i < nc; i++)
		{ int col = nextCol++; DrawBranch(ser, nd->child[i], col, nextCol, hdc, hRC, pView); }
	}
}
static int FindLCA(const CPolyLineOffsetSeries& ser, int a, int b)
{
	std::set<int> setA;
	int cur = a;
	while(cur >= 0)
	{
		setA.insert(cur);
		const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(cur);
		if(!nd) break;
		cur = nd->nParent;
	}
	cur = b;
	while(cur >= 0)
	{
		if(setA.count(cur)) return cur;
		const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(cur);
		if(!nd) break;
		cur = nd->nParent;
	}
	return -1;
}

static double PolyNearDistSq(CPolyLine* pPoly, CDPoint pt)
{
	double minD = 1e36;
	CDraw* p = pPoly->GetHead();
	while(p)
	{
		CDPoint ps = p->GetPoint(TRUE), pe = p->GetPoint(FALSE);
		double d1x=ps.x-pt.x, d1y=ps.y-pt.y, d2x=pe.x-pt.x, d2y=pe.y-pt.y;
		double d1=d1x*d1x+d1y*d1y, d2=d2x*d2x+d2y*d2y;
		if(d1<minD) minD=d1;
		if(d2<minD) minD=d2;
		p = p->m_pNext;
	}
	return minD;
}
static void CollectPostOrder(const CPolyLineOffsetSeries& ser, int idx, CDPoint pt, std::vector<int>& out)
{
	const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(idx);
	if(!nd || !nd->pPoly) return;
	if(nd->child.size() > 1)
	{
		// Sort children nearest-to-pt first
		std::vector<int> ch(nd->child.begin(), nd->child.end());
		for(int i = 0; i < (int)ch.size()-1; i++)
		{
			int best = i;
			for(int j = i+1; j < (int)ch.size(); j++)
			{
				const CPolyLineOffsetSeries::CPassNode* nj = ser.GetNode(ch[j]);
				const CPolyLineOffsetSeries::CPassNode* nb = ser.GetNode(ch[best]);
				if(nj&&nj->pPoly&&nb&&nb->pPoly &&
				   PolyNearDistSq(nj->pPoly,pt) < PolyNearDistSq(nb->pPoly,pt))
					best = j;
			}
			if(best!=i) { int tmp=ch[i]; ch[i]=ch[best]; ch[best]=tmp; }
		}
		for(int i = 0; i < (int)ch.size(); i++)
			CollectPostOrder(ser, ch[i], pt, out);
	}
	else
	{
		for(int i = 0; i < (int)nd->child.size(); i++)
			CollectPostOrder(ser, nd->child[i], pt, out);
	}
	out.push_back(idx);
}


void CCreateOffsetPoly::ConvertPoly(CDPoint pt,double rad)
{
	CDraw * pPoly, * pDraw,* pNew,* pPolyoff;
	pPolyoff = NULL;
	pPoly = new CPolyLine(m_pView);
	m_pUndo = m_pDArray->m_pUndo->SaveUndo();
	POSITION pos;
	pos = m_list.GetHeadPosition();
//	pDraw = (CDraw*)m_list.GetHead();
	int lay = GetLayer();
	while (pos != NULL)
	{
		pDraw = (CDraw*)m_list.GetNext(pos);
		pDraw->ClearSelect();
		pNew = pDraw->CreateEle();
		pNew->SetColor(m_pView->color);
		pNew->SetLayer(lay);
		((CPolyLine*)pPoly)->AddVertex(pNew);
	}
	((CPolyLine*)pPoly)->Adjust(pt);
	pPoly->SetRect();
	CDPoint ptEnd;
	ptEnd = pt;

/*  옶세한 데이타로 함 (
	CPolyLineOffsetSeries ser;
	ser.SetCornerType(CPolyLineOffset::CORNER_ARC);
	ser.SetRemoveInterference(TRUE);
	ser.SetMinSegRate(0.5);  // 불필요한 요소가 있으면 + 필요한 요소가 없어지면 -
	ser.SetDistanceMargin(0.02);   // 거리검사 여유 비율
	ser.SetMiterLimit(1.0);        // 변곡점 연장 기준
	ser.SetUseDistanceCheck(TRUE); // 거리검사 ON/OFF
	int n = ser.OffsetsBranch((CPolyLine*)pPoly, m_offlng, pt, arr,50);
*/


#ifdef _DEBUG
	CPolyLineOffsetSeries ser;
	ser.SetCornerType(CPolyLineOffset::CORNER_ARC);
	ser.SetRemoveInterference(TRUE);
	ser.SetStart(0.2);
	ser.SetMinSegRate(0.5);
	ser.SetDistanceMargin(0.02);
	ser.SetMiterLimit(1.0);
	ser.SetUseDistanceCheck(TRUE);
	int n = ser.OffsetsSegmentTree((CPolyLine*)pPoly, m_offlng, pt, 50);

	// Coreless: sort roots nearest-to-pt first, then post-order per branch
	std::vector<int> roots;
	for(int i = 0; i < n; i++)
	{
		const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(i);
		if(nd && nd->nParent == -1) roots.push_back(i);
	}
	for(int i = 0; i < (int)roots.size()-1; i++)
	{
		int best = i;
		for(int j = i+1; j < (int)roots.size(); j++)
		{
			const CPolyLineOffsetSeries::CPassNode* nj = ser.GetNode(roots[j]);
			const CPolyLineOffsetSeries::CPassNode* nb = ser.GetNode(roots[best]);
			if(nj&&nj->pPoly&&nb&&nb->pPoly &&
			   PolyNearDistSq(nj->pPoly,pt) < PolyNearDistSq(nb->pPoly,pt))
				best = j;
		}
		if(best!=i) { int tmp=roots[i]; roots[i]=roots[best]; roots[best]=tmp; }
	}
	std::vector<int> orderedIdx;
	for(int i = 0; i < (int)roots.size(); i++)
		CollectPostOrder(ser, roots[i], pt, orderedIdx);

	CDPoint prevEndPt = pt;
	int total = (int)orderedIdx.size();
	for(int k = 0; k < total; k++)
	{
		const CPolyLineOffsetSeries::CPassNode* nd = ser.GetNode(orderedIdx[k]);
		if(!nd || !nd->pPoly) continue;

		// ReorderStart reorders the linked list so the segment nearest pt comes first
		((CPolyLine*)nd->pPoly)->ReorderStart(pt);
		((CPolyLine*)nd->pPoly)->Adjust(prevEndPt);
		CDPoint startPt = nd->pPoly->GetHead()->GetPoint(TRUE);

		// When crossing to a sibling branch, follow the LCA (parent) polyline
		if(k > 0)
		{
			int lcaIdx = FindLCA(ser, orderedIdx[k-1], orderedIdx[k]);
			if(lcaIdx >= 0 && lcaIdx != orderedIdx[k-1] && lcaIdx != orderedIdx[k])
			{
				const CPolyLineOffsetSeries::CPassNode* lcaNd = ser.GetNode(lcaIdx);
				if(lcaNd && lcaNd->pPoly)
				{
					CPolyLine* lcaPoly = (CPolyLine*)lcaNd->pPoly;
					lcaPoly->Adjust(prevEndPt);
					CDraw* pw = lcaPoly->GetHead();
					// Find element endpoint nearest to startPt
					int nearIdx = 0, ci = 0;
					double minD2 = 1e36;
					for(CDraw* p2 = pw; p2; p2 = p2->m_pNext, ci++)
					{
						CDPoint pe2 = p2->GetPoint(FALSE);
						double dx2=pe2.x-startPt.x, dy2=pe2.y-startPt.y;
						if(dx2*dx2+dy2*dy2 < minD2) { minD2=dx2*dx2+dy2*dy2; nearIdx=ci; }
					}
					// Build path polyline following parent segments
					CPolyLine* pPath = new CPolyLine(m_pView);
					CDPoint pPrev = pw->GetPoint(TRUE);
					ci = 0;
					for(CDraw* p2 = pw; p2 && ci <= nearIdx; p2 = p2->m_pNext, ci++)
					{
							CDraw* pSeg = p2->CreateEle();
							pSeg->m_pNext = pSeg->m_pPre = NULL;
							pSeg->SetColor(m_pView->color);
							pSeg->SetLayer(lay);
							pPath->AddVertex(pSeg, FALSE);
							pPrev = p2->GetPoint(FALSE);
						}
					pPath->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,255,0));
					m_pDArray->GetAt(lay)->GetHead()->AddPolyLine(pPath);
					pDraw = pPath->GetHead();
					while(pDraw) { m_pUndo->GetHead()->AddUndo(pDraw); pDraw = pDraw->m_pNext; }
					pPath->SetHead(NULL);
					delete pPath;
					// Re-adjust current polyline with updated prevEndPt
					prevEndPt = pPrev;
					((CPolyLine*)nd->pPoly)->Adjust(prevEndPt);
					startPt = nd->pPoly->GetHead()->GetPoint(TRUE);
				}
			}
		}

		// Connecting straight line from prevEndPt to startPt (yellow)
		{
			CPolyLine* pLink = new CPolyLine(m_pView);
			CLine* pLnk = new CLine(prevEndPt, startPt);
			pLnk->m_pNext = pLnk->m_pPre = NULL;
			pLnk->SetColor(m_pView->color);
			pLnk->SetLayer(lay);
			((CPolyLine*)pLink)->AddVertex((CDraw*)pLnk, FALSE);
			pLink->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,RGB(255,255,0));
			m_pDArray->GetAt(lay)->GetHead()->AddPolyLine(pLink);
			pDraw = pLink->GetHead();
			while(pDraw) { m_pUndo->GetHead()->AddUndo(pDraw); pDraw = pDraw->m_pNext; }
			pLink->SetHead(NULL);
			delete pLink;
		}

		prevEndPt = startPt;

		// green(closest to pt) -> blue -> red(outermost)
		COLORREF col;
		if(k * 3 < total)
			col = RGB(80,200,80);
		else if(k * 3 < total * 2)
			col = RGB(80,120,255);
		else
			col = RGB(255,80,80);

		pPolyoff = nd->pPoly;
		((CPolyLine*)pPolyoff)->ReorderStart(ptEnd);
		ptEnd = ((CPolyLine*)pPolyoff)->GetHead()->GetPoint();
		pPolyoff->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,col);
		m_pDArray->GetAt(lay)->GetHead()->Add((CPolyLine*)pPolyoff);
		m_pUndo->GetHead()->AddUndo(pPolyoff);
		// ser owns the shell; do not delete here
	}

#else
	CPolyLineOffset off;
	CPtrArray arr;
	if(m_modeCorner == TYPE_CORNER_ARC)
		off.SetCornerType(CPolyLineOffset::CORNER_ARC);
	else
		off.SetCornerType(CPolyLineOffset::CORNER_SHARP);

	off.SetRemoveInterference(TRUE);
	off.SetMiterLimit(1.0);
	int n = off.ExecuteMulti((CPolyLine*)pPoly, m_offlng, pt, arr);
	for(int i = 0; i < arr.GetSize(); i++)
	{
		pPolyoff= (CPolyLine*)arr.GetAt(i);
		pPolyoff->glPlotEntity(GetViewHDC(),GetViewHGLRC(),m_pView,pPoly->GetColorRGB());
		m_pDArray->GetAt(lay)->GetHead()->AddPolyLine((CPolyLine*)pPolyoff);
		pDraw = ((CPolyLine*)pPolyoff)->GetHead();
		while(pDraw)
		{
			m_pUndo->GetHead()->AddUndo(pDraw);
			pDraw = pDraw->m_pNext;
		}
		((CPolyLine*)pPolyoff)->SetHead(NULL);
		delete pPolyoff;
	}
#endif

	if(pPolyoff == NULL)
	{
		SendMessageCommand(MSG_ERROR,IDS_MESSAGE_84);
		delete pPoly;
		return;
	}
	delete pPoly;
}

void CCreateOffsetPoly::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
}

bool CCreateOffsetPoly::Escape(int mode)
{
	bool rt=true;
//	RemoveRuler();
	switch(mode)
	{
		case RT_ESC:
		{
			if(m_iLBtnCount == 0)
			{
				rt = false;
			}
			else if(m_iLBtnCount == 3)
			{
				m_pFind1st->ClearSelect(TRUE);
				m_pFind1st->glDefineDisplay(GetViewHDC(),GetViewHGLRC(),m_pView);
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND,GetCreateMessage(m_iLBtnCount));
				rt = true;
			}
			else
			{
				m_iLBtnCount--;
				SendMessageCommand(MSG_COMMAND_DEFAULT_STR,GetCreateMessage(m_iLBtnCount),(PVOID)&m_stDefault);
				rt = true;
			}
		}break;
	}
	return rt;
}



