#include "StdAfx.h"
#include "MyCam2.h"

#include "MyView.h"

#include "..\Interface\VC\drawingdef.h"
#include "..\Mypoint\pointdef.h"


#include "..\EmtIO\CreateLine.h"
#include "..\EmtIO\CreateLineExt.h"
#include "..\EmtIO\CreateCircle.h"
#include "..\EmtIO\CreateText.h"
#include "..\EmtIO\CreatePolygon.h"
#include "..\EmtIO\CreateRectangle.h"
#include "..\EmtIO\Createarc.h"
#include "..\EmtIO\removeelement.h"
#include "..\EmtIO\ElementInfo.h"
#include "..\EmtIO\Edit_Explode.h"
#include "..\EmtIO\createfillet.h"
#include "..\EmtIO\createeditarray.h"
#include "..\EmtIO\createtrim.h"
#include "..\EmtIO\CreateChamfer.h"
#include "..\EmtIO\CreateOffset.h"
#include "..\EmtIO\CreateWireClose.h"
#include "..\EmtIO\CutPropertychange.h"

//#include "wiresetdlg.h"
//#include "../mydraw/wiresetInfor.h"

//extern "C" __declspec(dllimport) HWND g_hwndParentView;
//extern "C" __declspec(dllimport) HWND g_hwndView;
//extern "C" __declspec(dllimport) HDC g_hdcView;

CMyView::CMyView(void)
{
	m_bIsRuler = true;
	m_bZoom = false;
}

CMyView::CMyView(CWnd* pWnd, CDrawLinkArray * pDArray,PVIEW pView)
{
	m_pWnd = pWnd;
	m_pDataArr = pDArray;
//	m_pDataArr->SetHDC(pWnd->GetDC()->GetSafeHdc());
	m_pView = pView;
	m_pCreateDraw = NULL;
	m_ptLastCursor = CPoint(-10,-10);
	m_bIsRuler = false;
	m_pView->CenterX = 0;
	m_pView->CenterY = 0;
	m_pView->Origin_X = 0.;
	m_pView->Origin_Y = 0.;
	m_pView->Pi= 0.;
	m_pView->Theta = -PI/2.;
	m_pView->ZoomLevel = 1.;
	m_pView->layer = 1;
	m_pView->snap = m_noSnap = 0;
	m_pView->WindowLeft = m_pView->WindowTop = 0;
	m_pView->color = COLOR_WHITE;
	m_pView->linetype = LINETYPE_CONTINUOS;
	m_pView->linewidth = 0;
	m_pView->PPU = 20;
	m_pView->LineTypeScale = 10;
	m_ptCurrentCursor = CPoint(0,0);
	m_bIsRuler = true;
	m_bZoomFirst = m_bZoom = false;
}

CMyView::~CMyView(void)
{
	if(m_pCreateDraw)
		delete m_pCreateDraw;
}

void CMyView::SetMessageDlgWnd(HWND hwnd)
{
	m_HwndMsgDlg = hwnd;
//	hwnd = g_hwndCommand;
}

void CMyView::OnDraw() 
{
	CDC * pDC = m_pWnd->GetDC();
	m_pDataArr->Paint(NULL,pDC->GetSafeHdc());
	DrawRuler(0,m_ptCurrentCursor);
	m_pWnd->ReleaseDC(pDC);
}

void CMyView::ReSize(int cx, int cy) 
{
	m_pView->WindowRight = cx;
	m_pView->WindowBottom = cy;
	m_pView->WindowCen_X = m_pView->WindowRight / 2;
	m_pView->WindowCen_Y = m_pView->WindowBottom / 2;

	m_pView->ViewBottom = cy - ((m_pView->WindowBottom-m_pView->WindowTop)/(m_pView->ZoomLevel*m_pView->PPU) - cy)/2;
	m_pView->ViewLeft = cx - ((m_pView->WindowRight-m_pView->WindowLeft)/(m_pView->ZoomLevel*m_pView->PPU) - cx)/2;

	m_pView->ViewTop = m_pView->ViewBottom + (m_pView->WindowBottom-m_pView->WindowTop)/m_pView->ZoomLevel/m_pView->PPU;
	m_pView->ViewRight = m_pView->ViewLeft + (m_pView->WindowRight-m_pView->WindowLeft)/m_pView->ZoomLevel/m_pView->PPU;
}

void CMyView::OnMButtonUp(UINT nFlags, CPoint point)
{
	if(m_pCreateDraw)
		m_pCreateDraw->OnMButtonUp(nFlags, point);
}

void CMyView::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(m_pCreateDraw)
	{
		RemoveRuler();
		m_pCreateDraw->OnLButtonDown(nFlags, point);
		if(m_noCreateno == ID_MISC_ORG)
			m_pWnd->Invalidate();
		DrawRuler(nFlags,point);
	}
	if(m_bZoomFirst)
	{
		RemoveRuler();
		CursorShapeRect(point);  // 사각 커서를 만든다.
		m_bZoomFirst = m_bIsRuler = false;
		m_bZoom = true;
	}
	else if(m_bZoom)
	{
		CursorShapeRect(point);  // 사각 커서를 만든다.
		m_bIsRuler = true;
		m_bZoom = false;
		DrawRuler(nFlags,point);
		HWND hwnd = m_pWnd->GetSafeHwnd();
		::SendMessage(hwnd,NO_ZOOM_WINDOW,(WPARAM)&m_ptPreviouPoint,(LPARAM)&m_ptLastCursor);
	}
	else if(m_bIsRuler)
	{
		RemoveRuler();
		DrawRuler(nFlags,point);
	}
}


void CMyView::CursorShapeRect(CPoint point,BOOL bIsFirst)
{
//	CUsual* pUsual = GetDocument()->m_pUsual;
	if(m_bZoomFirst)
		{
			m_ptPreviouPoint = point;
			DrawScaleRect(point,FALSE);
			m_bIsRuler = FALSE;//사용자 스케일 정의 상태면 항상 십자커서가 
      m_bZoom = TRUE;
//		  m_pFrame->m_pMDlg->OnMessage(IDS_MESSAGE_46);
		}
		else
		{
			m_bIsRuler = TRUE;		
//			m_ptLastCursor = point;
      m_bZoom = FALSE;
			DrawScaleRect(point,FALSE);
		}
}


void CMyView::DrawScaleRect(CPoint point,BOOL reset /* TRUE */)
{
	CDC * pDC = m_pWnd->GetDC();
	CPen pen(PS_SOLID, 1, RGB(128,128,128)), *pOldPen;
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);

	if(reset)
	{
		CRect rect(m_ptPreviouPoint.x,m_ptPreviouPoint.y,m_ptLastCursor.x,m_ptLastCursor.y);
		pDC->Rectangle(&rect);	
	}

	CRect rect(m_ptPreviouPoint.x,m_ptPreviouPoint.y,point.x,point.y);
	pDC->Rectangle(&rect);	

	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);	
	m_ptLastCursor = point;
	m_pWnd->ReleaseDC(pDC);
}



BOOL CMyView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{

	if(nFlags == 0)
	{
//		if(m_pCreateDraw)
//			m_pCreateDraw->OnMouseWheel(nFlags,zDelta,pt);
		if(zDelta > 0)
			m_pDataArr->OnZoomIn(m_ptCurrentCursor,false);
		else
			m_pDataArr->OnZoomIn(m_ptCurrentCursor);
		m_pWnd->Invalidate();

		if(m_pCreateDraw)
			m_pCreateDraw->OnMouseWheel(nFlags,zDelta,pt);
	}
	return TRUE;
}
BOOL CMyView::OnIdle()
{
	BOOL rt = TRUE;
	return rt;
}

void CMyView::OnMouseMove(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(nFlags == MK_MBUTTON)
	{
		static CPoint lastptS;
		CDPoint pt1st,pt2nd;
		::SetCursor(LoadCursor(NULL, MAKEINTRESOURCE(32649)));
		if(m_bWheelDown)
		{
			pt1st = point;
			pt2nd = lastptS;
			pt1st = pt1st.Screen2Real(m_pView);
			pt2nd = pt2nd.Screen2Real(m_pView);
			m_pView->CenterX += (pt2nd.x - pt1st.x);
			m_pView->CenterY  += (pt2nd.y - pt1st.y);
			m_pWnd->Invalidate();
		}
		m_bWheelDown = TRUE;
		lastptS = point;
	}
	else
	{
		m_bWheelDown = FALSE;
	}

	if(m_bIsRuler)
	{
		RemoveRuler();
		DrawRuler(nFlags, point);
	}
	else
		 DrawScaleRect(point);

	if(m_pCreateDraw)
		m_pCreateDraw->OnMouseMove(nFlags, point);

	m_ptLastCursor = point;
}
void CMyView::OnRButtonUp(UINT  nFlags , CPoint point)
{
}

void CMyView::OnRButtonDown(UINT  nFlags , CPoint point)
{
	if(m_pCreateDraw)
		m_pCreateDraw->OnRButtonDown(nFlags,point);
}
void CMyView::OnMButtonDown(UINT nFlags, CPoint point)
{
	TRACE(_T("CMyView::OnMButtonDown\n"));
}

void CMyView::DrawRuler(UINT nFlags, CPoint point)
{
//	if (!m_bIsRuler) return;
	CDC* pDC = m_pWnd->GetDC();
	/*
// 수직 줄자 표시...
	CBrush* pOld = pDC->SelectObject(pDC->GetHalftoneBrush());
	CRect rectCli;
	GetClientRect(rectCli);

	pDC->PatBlt(0, point.y, rectCli.right, 1, PATINVERT);
	pDC->PatBlt(point.x, 0, 1, rectCli.bottom, PATINVERT);
	pDC->SelectObject(pOld);
*/
// 원 그리기... 나중에 커서로 대치할까 고민중...
	CPen pen(PS_SOLID, 1, RGB(255,0,0)), *pOldPen;
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);
	pDC->Ellipse(point.x- CURSOR_DIA, point.y-CURSOR_DIA,	point.x+CURSOR_DIA, point.y+CURSOR_DIA);

	CPen ppen(PS_SOLID, 1, RGB(128,128,128));
	CBrush bbrush;
	bbrush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&ppen);
	pOldBrush = pDC->SelectObject(&bbrush);

	pDC->MoveTo(point.x - MAX_TOL,point.y);
	pDC->LineTo(point.x + MAX_TOL,point.y);
	pDC->MoveTo(point.x,point.y - MAX_TOL);
	pDC->LineTo(point.x,point.y + MAX_TOL);
/*
	pDC->MoveTo(point.x-50,point.y);
	pDC->LineTo(point.x+50,point.y);
	pDC->MoveTo(point.x,point.y+50);
	pDC->LineTo(point.x,point.y-50);
*/

	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
	m_ptLastCursor = point;	
	m_pWnd->ReleaseDC(pDC);
}


void CMyView::RemoveRuler()
{
	if(!m_bIsRuler)	return;
	CDC* pDC = m_pWnd->GetDC();

/*	
// 수직 줄자 표시...
	CBrush* pOld = pDC->SelectObject(pDC->GetHalftoneBrush());
	CRect rectCli;
	GetClientRect(rectCli);
	pDC->PatBlt(0, m_ptLastCursor.y, rectCli.right, 1, PATINVERT);
	pDC->PatBlt(m_ptLastCursor.x, 0, 1, rectCli.bottom, PATINVERT);
	pDC->SelectObject(pOld);
*/
// 원 그리기...
	CPen pen(PS_SOLID, 1, RGB(255,0,0)), *pOldPen;
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);
	pDC->Ellipse(m_ptLastCursor.x-CURSOR_DIA, m_ptLastCursor.y-CURSOR_DIA,
		m_ptLastCursor.x+CURSOR_DIA, m_ptLastCursor.y+CURSOR_DIA);

	CPen ppen(PS_SOLID, 1, RGB(128,128,128));
	CBrush bbrush;
	bbrush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&ppen);
	pOldBrush = pDC->SelectObject(&bbrush);

	pDC->MoveTo(m_ptLastCursor.x - MAX_TOL,m_ptLastCursor.y);
	pDC->LineTo(m_ptLastCursor.x + MAX_TOL,m_ptLastCursor.y);
	pDC->MoveTo(m_ptLastCursor.x,m_ptLastCursor.y - MAX_TOL);
	pDC->LineTo(m_ptLastCursor.x,m_ptLastCursor.y + MAX_TOL);
/*
	pDC->MoveTo(m_ptPreviouPoint.x-50,m_ptPreviouPoint.y);
	pDC->LineTo(m_ptPreviouPoint.x+50,m_ptPreviouPoint.y);
	pDC->MoveTo(m_ptPreviouPoint.x,m_ptPreviouPoint.y+50);
	pDC->LineTo(m_ptPreviouPoint.x,m_ptPreviouPoint.y-50);
*/

	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);

	m_ptLastCursor = CPoint(-10,-10);
	m_pWnd->ReleaseDC(pDC);
}

void CMyView::SetZoomFlag(bool bz)
{
	m_bZoomFirst = bz;
}

void CMyView::DirectCommand(CString cmd)
{
//	int noCmd = _wtoi(cmd);
	cmd.MakeUpper();
	if(cmd == "L") // line
		CreateEntities(ID_DRAW_LINE);
	else if(cmd == "C") // circle
		CreateEntities(ID_DRAW_CIR_CEN);
	else if(cmd == "W") // circle
		ToolWire(ID_CUT_CLOSE);
/*	else if(cmd == "F")  // fillet
		OnToolTrim(ID_EDIT_FILLET);
	else if(cmd == "O") // offset
		OnToolTrim(ID_EDIT_OFFSET);
	else if(cmd == "D") // remove
		OnToolMisc(ID_MISC_DEL);
*/
}


void CMyView::ProcessInputs(int mode,LPCTSTR str)
{
	switch(mode)
	{
		case VK_ESCAPE:
		{
			if(m_pCreateDraw)
			{
				if(!m_pCreateDraw->Escape())
				{
					delete m_pCreateDraw;
					m_pCreateDraw = NULL;
					::SendMessage(GetMessageDlgWnd(),WM_USER_PROMPT,1,IDS_COMMAND_PROMPT);
				}
			}
		}break;
		case VK_SPACE:
		case VK_RETURN:
		{
			if(m_pCreateDraw != NULL)
				m_pCreateDraw->SetInput(str);
			else
				DirectCommand(str);
		}break;
	}

	// Notify all the views to refresh
	//CCadDoc *pDoc = GetDocument();
	//pDoc->UpdateAllViews(NULL, 0L, NULL);
}


void CMyView::CreateEntities(UINT nID)
{
	m_noCreateno = nID;
	if(m_pCreateDraw)
	{
		delete m_pCreateDraw;
		m_pCreateDraw = NULL;
	}
//			HWND wnd = m_pWnd->GetSafeHwnd();
//			CDC * hdc = m_pWnd->GetDC();
//			HDC xx = 		hdc->m_hDC;
		switch(nID)
	{
		case ID_DRAW_POINT:
			m_pCreateDraw = new CCreatePoint(m_pWnd,m_pDataArr);
			break;
		case ID_DRAW_LINE:
			m_pCreateDraw = new CCreateLine();break;
		case ID_DRAW_LINE_HORI:
			m_pCreateDraw = new CCreateLineExt();break;
		case ID_DRAW_CIR_CEN:
			m_pCreateDraw = new CCreateCircle(CIR_CEN);break;
		case ID_DRAW_CIR_3P:
			m_pCreateDraw = new CCreateCircle(CIR_3P);break;
		case ID_DRAW_ARC_CEN: 
			m_pCreateDraw = new CCreateArc(ARC_CEN);break;
		case ID_DRAW_ARC_3P: // #define CIR_CEN 3
			m_pCreateDraw = new CCreateArc(ARC_3P);break;
		case ID_DRAW_RECT:
			m_pCreateDraw = new CCreateRectangle_Center();break;
		case ID_DRAW_RECT2:
			m_pCreateDraw = new CCreateRectangle();break;
		case ID_DRAW_TEXT:
			m_pCreateDraw = new CCreateText();break;
		case ID_DRAW_ELLIPSE:
			m_pCreateDraw = new CCreateEllipse();break;
		case ID_DRAW_JANG_TAN:
			m_pCreateDraw = new CCreateJanggongTangent();break;
		case ID_DRAW_JANG_INT:
			m_pCreateDraw = new CCreateJanggongInt_Lift(MY_JANG_INT);break;
		case ID_DRAW_LIFT:
			m_pCreateDraw = new CCreateJanggongInt_Lift(MY_JANG_LIFT);break;
		case ID_DRAW_EXPLODE:
			m_pCreateDraw = new CEdit_Explode();break;
		default: m_noCreateno = -1;break;
	}
}

void CMyView::ToolSnap(UINT nID)
{
	m_noSnap = nID;
	int n = nID - ID_SNAP_FREE;
	if(n == 0)
		m_pView->snap = 0;
	else
	{
		int sum = 1;
		for(int i = 0; i < n; i++)
			sum = sum * 2;
		m_pView->snap = sum;
	}
	if(m_pCreateDraw)
		m_pCreateDraw->SetSnapMode(m_pView->snap);
//	m_view.snap = m_view.snap ^ sum;
}

void CMyView::ToolMisc(UINT nID)
{
	m_noCreateno = nID;
	if(m_pCreateDraw)
	{
		delete m_pCreateDraw;
		m_pCreateDraw = NULL;
	}
	switch(nID)
	{
		case ID_MISC_DEL:
			m_pCreateDraw = new CRemoveElement(m_pWnd,m_pDataArr);break;
		case ID_MISC_INFO:
			m_pCreateDraw = new CElementInfo(m_pWnd,m_pDataArr);break;
	  case ID_MISC_ORG:
		{
			m_pCreateDraw = new CSetOriginPoint(m_pWnd,m_pDataArr);
//			m_pCreateDraw->SetMessage(0,IDS_MESSAGE_8);
//			m_pCreateDraw->SendInitCommand();
		}break;
		case ID_WORKAREA:
			m_pCreateDraw = new CSetWorkArea(m_pWnd,m_pDataArr);break;
	}
}

void CMyView::ToolEdit(UINT nID)
{
	m_noCreateno = nID;
	if(m_pCreateDraw)
	{
		delete m_pCreateDraw;
		m_pCreateDraw = NULL;
	}
	switch(nID)
	{
		case ID_EDIT_DUPLICATE:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_COPY);break;
		case ID_EDIT_MIRROR:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_MIRROR);break;
		case ID_EDIT_ROTATE:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ROTATE);break;
		case ID_EDIT_SCALE:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_SCALE);break;
		case ID_EDIT_ARR_RECT:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_RECT);break;
		case ID_EDIT_ARR_POLAR:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_POLAR);break;
		case ID_EDIT_ARR_ANGLE:
			m_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_ANGLE);break;
	}
}

void CMyView::ToolTrim(UINT nID)
{
	m_noCreateno = nID;
	if(m_pCreateDraw)
	{
		delete m_pCreateDraw;
		m_pCreateDraw = NULL;
	}
	switch(nID)
	{
		case ID_EDIT_FILLET:
			m_pCreateDraw = new CCreateFillet(m_pWnd,m_pDataArr);break;
		case ID_EDIT_OFFSET:
			m_pCreateDraw = new CCreateOffset(m_pWnd,m_pDataArr);break;
		case ID_EDIT_CHAMFER:
			m_pCreateDraw = new CCreateChamfer(m_pWnd,m_pDataArr);break;
		case ID_TRIM_ONE:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_ONE);break;
		case ID_TRIM_TWO:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_TWO);break;
		case ID_TRIM_OUT:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_OUT);break;
		case ID_TRIM_IN:	
			m_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_IN);break;
	}
}

void CMyView::ToolWire(UINT nID)
{
 	m_noCreateno = nID;
	if(m_pCreateDraw)
	{
		delete m_pCreateDraw;
		m_pCreateDraw = NULL;
	}
	switch(nID)
	{
		case ID_W_MODI_PROPERTY:
			m_pCreateDraw = new CCutPropertyChange(m_pWnd,m_pDataArr);break;
		case ID_WIRE_CLEARALL:
		{
			m_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);
			m_pCreateDraw->SetType(WIRE_CLEARALL);
		}break;
		case ID_GLUE_OPEN:
			m_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);break;
		case ID_GLUE_SET:
		{
			m_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);
			m_pCreateDraw->SetType(GLUE_SET);
		}break;
		case ID_WIRE_SAVE:
		{
			m_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);
			m_pCreateDraw->SetType(WIRE_SAVE);
		}break;
		case ID_CUT_CLOSE:
		{
/*			CString stName;
			CWireSetInfor wInfor;
			int nVer;
			stName = wInfor.FileLoad(_T("mycam"),TRUE,nVer);
			if(!stName.IsEmpty())
			{
					CWireSetDlg dlg(&wInfor,stName,0,TRUE,CLOSE_CUT);
					if(dlg.DoModal() == IDOK)
					{
						m_pCreateDraw = new CCreateWireClose(m_pWnd,m_pDataArr);
						((CCreateWireClose*)m_pCreateDraw)->SetWireInfor(wInfor);
					}
			}
*/
		m_pCreateDraw = new CCreateWireClose(m_pWnd,m_pDataArr);
		}break;
	}
}

