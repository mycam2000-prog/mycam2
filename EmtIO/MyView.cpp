#include "StdAfx.h"

#include "global.h"

#include "MyView.h"
#include "Memorydc.h"

#include "..\Interface\VC\drawingdef.h"
#include "..\Mypoint\pointdef.h"

#include "CreateLine.h"
#include "CreateLineExt.h"
#include "CreateCircle.h"
#include "CreateText.h"
#include "CreatePolygon.h"
#include "CreateRectangle.h"
#include "Createarc.h"
#include "removeelement.h"
#include "deleteelement.h"
#include "ElementInfo.h"
#include "Edit_Explode.h"
#include "createfillet.h"
#include "createeditarray.h"
#include "createtrim.h"
#include "CreateChamfer.h"
#include "CreateOffset.h"
#include "CreateWireClose.h"
#include "CutPropertychange.h"
#include "Clinsert_delete.h"
#include "CreateEdit_Copy.h"

#include "resource.h"
#include "..\mycam2\resource.h"

CMyView::CMyView(void)
{
	m_bIsRuler = true;
	m_bZoom = false;
	m_pTransferThread = NULL;
	m_pThreadBmp = NULL;
}

CMyView::CMyView(CWnd* pWnd, CDrawLinkArray * pDArray,PVIEW pView)
{
	m_pWnd = pWnd;
	this->m_hWnd = pWnd->GetSafeHwnd();
	m_pDataArr = pDArray;
//	m_pDataArr->SetHDC(pWnd->GetDC()->GetSafeHdc());
	m_pView = pView;
	g_pCreateDraw = NULL;
	m_ptLastCursor = CPoint(-10,-10);
	m_pView->CenterX = 0;
	m_pView->CenterY = 0;
	m_pView->Origin_X = 0.;
	m_pView->Origin_Y = 0.;
	m_pView->Pi= 0.;
	m_pView->Theta = -PI/2.;
	m_pView->ZoomLevel = 1.;
	m_pView->layer = 1;
	m_pView->snap = m_noSnap = 0;
	m_pView->itemmask = MY_MASK_ALL;
	m_pView->WindowLeft = m_pView->WindowTop = 0;
	m_pView->color = COLOR_WHITE;
	m_pView->linetype = LINETYPE_CONTINUOS;
	m_pView->linewidth = 0;
	m_pView->PPU = 20;
	m_pView->LineTypeScale = 10;
	m_ptCurrentCursor = CPoint(0,0);
	m_bIsRuler = true;
	m_bZoomFirst = m_bZoom = m_bIsMyPrinting = false;

	m_pOrgDC = new CDC();
  m_pbitmap = new CBitmap();
	m_ptPanBaseOld = CPoint(0,0);
	m_noCreateno = -1;
	g_pDCBackGround = m_pOrgDC;
	g_pBitmapBackGround = m_pbitmap;
	m_pTransferThread = m_pThreadBmp = NULL;
}

CMyView::~CMyView(void)
{
	if(GetCreateDraw())
		delete GetCreateDraw();
	g_pCreateDraw = NULL;
	DWORD nExitCode = NULL;
	if(m_pTransferThread)
	{
		GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
		TerminateThread(m_pTransferThread->m_hThread,nExitCode);
		m_pTransferThread = NULL;
	}
	if(m_pThreadBmp)
	{
		GetExitCodeThread(m_pThreadBmp->m_hThread,&nExitCode);
		TerminateThread(m_pThreadBmp->m_hThread,nExitCode);
		m_pThreadBmp = NULL;
	}

  m_pbitmap->DeleteObject();
  m_pOrgDC->DeleteDC();
	delete m_pOrgDC;
	delete m_pbitmap;
}

BEGIN_MESSAGE_MAP(CMyView, CView)
	ON_MESSAGE(WM_USER_MESSAGE_INFO, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnMessageInfo)
END_MESSAGE_MAP()


void CMyView::DoDataExchange(CDataExchange* pDX)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	CView::DoDataExchange(pDX);
}

void CMyView::ThreadCreateBipmap(CDC* pDC)
{
//	m_hTransferAbortEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
//	ASSERT(m_hTransferAbortEvent);
	if(m_pTransferThread == NULL)
	{
		m_pTransferThread = AfxBeginThread(ThreadFunction, this);
		ASSERT(m_pTransferThread);
//		CloseHandle(m_pTransferThread);
	}
}

UINT CMyView::ThreadFunction(LPVOID pParam) 
{
	CMyView* pMyView = (CMyView*)pParam;
	ASSERT(pMyView);
	 pMyView->m_bResultDraw = pMyView->GetData()->Paint(NULL,pMyView->m_pDCCurrent->GetSafeHdc());
	return 0;
}
/*
UINT CMyView::ThreadFunction(LPVOID pParam) 
{
	CMyView* pMyView = (CMyView*)pParam;
	ASSERT(pMyView);
	CDC * pDC;
	pDC = pMyView->GetDC();
	if(pMyView->m_pOrgDC->m_hDC != 0)
	{
		pMyView->m_pOrgDC->SelectObject(pMyView->m_poldBitmap);
		pMyView->m_pbitmap->DeleteObject();
//			m_pOrgDC->Detach();
		pMyView->m_pOrgDC->DeleteDC();
		delete pMyView->m_pOrgDC;
		delete pMyView->m_pbitmap;
		pMyView->m_pOrgDC = new CDC();
		pMyView->m_pbitmap = new CBitmap();
		g_pDCBackGround = pMyView->m_pOrgDC;
		g_pBitmapBackGround = pMyView->m_pbitmap;
	}

		CRect rectOrg;
		pMyView->GetClientRect(&pMyView->m_image_rect);

		rectOrg.left = rectOrg.top = 0;
		rectOrg.right = pMyView->m_image_rect.right*g_backgrpund_scale;
		rectOrg.bottom = pMyView->m_image_rect.bottom*g_backgrpund_scale;

		pMyView->m_ptPanBaseOrg.x = pMyView->m_image_rect.right * (g_backgrpund_scale / 2);
		pMyView->m_ptPanBaseOrg.y = pMyView->m_image_rect.bottom * (g_backgrpund_scale / 2);
		VIEW OrgView;
		memcpy(&OrgView,pMyView->m_pView,sizeof(VIEW));
		OrgView.WindowRight *= g_backgrpund_scale;
		OrgView.WindowBottom *= g_backgrpund_scale;
		OrgView.WindowCen_X = OrgView.WindowRight / 2;
		OrgView.WindowCen_Y = OrgView.WindowBottom / 2;

		pMyView->m_pbitmap->CreateCompatibleBitmap(pDC, rectOrg.Width(), rectOrg.Height());
		pMyView->m_pOrgDC->CreateCompatibleDC(pDC);
//		m_pbitmap->GetBitmap(&bmpinfo);
		pMyView->m_poldBitmap = pMyView->m_pOrgDC->SelectObject(pMyView->m_pbitmap);

//	memdc.DeleteDC();
//	cBmp->DeleteObject();
//		pMyView->m_pDataArr->Paint(&OrgView,pMyView->m_pOrgDC->m_hDC,false);

//	pMyView->ReleaseDC(pDC);

	return 0;
}
*/
void CMyView::RemoveCreateDraw()
{
	m_bZoomFirst = false;
	if(GetCreateDraw())
	{
		delete GetCreateDraw();
		g_pCreateDraw = NULL;
	}
}

void CMyView::OnMessageInfo(WPARAM wParam, LPARAM lParam) 
{
	switch(wParam)
	{
		case 0:m_bIsMyPrinting ^= m_bIsMyPrinting;break;
	}
}


void CMyView::BitMapCopy( BITMAP *nDest, BITMAP *nSrc, int nStartX, int nStartY, int nWidth, int nHeight )
{
 int i, j, p;
 unsigned char *TDestP = ( unsigned char* )nDest->bmBits;
 unsigned char *TSrcP  = ( unsigned char* )nSrc->bmBits;
int TPixelBitC = ( nSrc->bmBitsPixel / 8 );
 
 if( TDestP == NULL ) // 비트맵 데이터 영역이 할당이 안되어 있다면 할당해 준다.
 {
  nDest->bmBits = new unsigned char[ ( nWidth * nHeight ) * ( TPixelBitC / 8 ) ];
  nDest->bmWidth = nWidth;
  nDest->bmHeight = nHeight;
  nDest->bmBitsPixel = nSrc->bmBitsPixel;
  nDest->bmType = nSrc->bmType;
  
  TDestP = ( unsigned char* )nDest->bmBits;
 }
 
 // 잘라서 저장 한다.
 for( i = 0 ; i < nHeight ; i++ )  // 복사할 세로 크기 
 {
  for( j = 0 ; j < nWidth ; j++ )  // 복사할 가로 크기 
  {
   // 읽어올 위치 저장할 위치를 구한다. (비트맵은 선형이다.)
   int TLoadPos = ( ( ( nStartY + i ) * nSrc->bmWidth ) + ( nStartX + j ) ) * TPixelBitC;
   int TSavePos = ( ( i * nWidth ) + j ) * TPixelBitC;
 
   // 한 픽셀씩 바이트 단위로 복사 한다. 
   for( p = 0 ; p < TPixelBitC ; p++ )
   {
       TDestP[ TSavePos+p ] = TSrcP[ TLoadPos+p ];
    }
  }
 } 
}
 

UINT CMyView::ThreadMake_BMP(LPVOID pParam) 
{
	CMyView* pMyView = (CMyView*)pParam;
	ASSERT(pMyView);
	CDC * pDC;
	pDC = pMyView->GetDC();
	if(pMyView->m_pOrgDC->m_hDC != 0)
	{
		pMyView->m_pOrgDC->SelectObject(pMyView->m_poldBitmap);
		pMyView->m_pbitmap->DeleteObject();
		pMyView->m_pOrgDC->Detach();
		pMyView->m_pOrgDC->DeleteDC();
//		delete pMyView->m_pOrgDC;
//		delete pMyView->m_pbitmap;
//		pMyView->m_pOrgDC = new CDC();
//		ASSERT(pMyView->m_pOrgDC);
//		pMyView->m_pbitmap = new CBitmap();
		g_pDCBackGround = pMyView->m_pOrgDC;
		g_pBitmapBackGround = pMyView->m_pbitmap;
	}

	CRect rectOrg;
	pMyView->GetClientRect(&pMyView->m_image_rect);

	rectOrg.left = rectOrg.top = 0;
	rectOrg.right = pMyView->m_image_rect.right*g_backgrpund_scale;
	rectOrg.bottom = pMyView->m_image_rect.bottom*g_backgrpund_scale;

	pMyView->m_ptPanBaseOrg.x = pMyView->m_image_rect.right * (g_backgrpund_scale / 2);
	pMyView->m_ptPanBaseOrg.y = pMyView->m_image_rect.bottom * (g_backgrpund_scale / 2);
	VIEW OrgView;
	memcpy(&OrgView,pMyView->m_pView,sizeof(VIEW));
	OrgView.WindowRight *= g_backgrpund_scale;
	OrgView.WindowBottom *= g_backgrpund_scale;
	OrgView.WindowCen_X = OrgView.WindowRight / 2;
	OrgView.WindowCen_Y = OrgView.WindowBottom / 2;
	pMyView->m_pbitmap->CreateCompatibleBitmap(pDC, rectOrg.Width(), rectOrg.Height());
	pMyView->m_pOrgDC->CreateCompatibleDC(pDC);
	pMyView->m_poldBitmap = pMyView->m_pOrgDC->SelectObject(pMyView->m_pbitmap);

	pMyView->m_pDataArr->Paint(&OrgView,pMyView->m_pOrgDC->m_hDC,false);

	pMyView->ReleaseDC(pDC);
	return 0;
}

void CMyView::RestoreBackground_BMP(CDC* pDC) 
{
	if(m_pThreadBmp == NULL)
	{
		m_pThreadBmp = AfxBeginThread(ThreadMake_BMP, this);
		ASSERT(ThreadMake_BMP);
	}
}

void CMyView::OnDraw(CDC* pDC) 
{
	TRACE("CMyView::OnDraw(CDC* pDC)\n");
//	m_bIsRuler = false;
//		if(m_pOrgDC->m_hDC == 0)
//		{
//			RestoreBackground_BMP(pDC);
//		}
//		pDC->BitBlt(0, 0, m_image_rect.Width(), m_image_rect.Height(),m_pOrgDC,m_ptPanBaseOrg.x,m_ptPanBaseOrg.y, SRCCOPY);
//	}
	m_pDataArr->Paint(NULL,pDC->GetSafeHdc());
/*
	m_pDCCurrent = pDC;
//	Sleep(100);
	DWORD nExitCode = NULL;
	if(m_pTransferThread)
	{
		GetExitCodeThread(m_pTransferThread->m_hThread,&nExitCode);
		TerminateThread(m_pTransferThread->m_hThread,nExitCode);
		m_pTransferThread = NULL;
	}
	Sleep(200);
	ThreadCreateBipmap(pDC);
	if(m_pThreadBmp)
	{
		DWORD nExitCode = NULL;
		GetExitCodeThread(m_pThreadBmp->m_hThread,&nExitCode);
		TerminateThread(m_pThreadBmp->m_hThread,nExitCode);
		m_pThreadBmp = NULL;
	}
	Sleep(200);
	RestoreBackground_BMP(pDC);
*/
	DrawRuler(0, m_ptCurrentCursor);
	if(GetCreateDraw())
		GetCreateDraw()->DrawSpecialElement(m_ptCurrentCursor);

//	m_bIsRuler = true;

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

	GetClientRect(&m_image_rect);
	Invalidate();

}

void CMyView::OnMButtonUp(UINT nFlags, CPoint point)
{
	m_bPan = false;
	DrawRuler(nFlags,point);
	m_ptPanBaseOld = point;
	if(GetCreateDraw())
		GetCreateDraw()->OnMButtonUp(nFlags, point);
//TRACE(_T("Middle button Up ps %d.%d \n"),point.x,point.y);
}

void CMyView::OnMButtonDown(UINT nFlags, CPoint point)
{
	m_bPan = true;
	m_ptPanBase = point;
}

void CMyView::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_ptCurrentCursor = point;
	if(GetCreateDraw())
	{
		RemoveRuler();
		GetCreateDraw()->OnLButtonDown(nFlags, point);
		if(m_noCreateno == ID_MISC_ORG)
			m_pWnd->Invalidate();
		DrawRuler(nFlags, m_ptCurrentCursor);
	}
	if(m_bIsMyPrinting && (m_bPrintWindow == 0))
	{//프린터 상태이고 사용자 스케일 정의 상태이면.
		if(!m_bPrintWindow)
		{//마우스를 움직이며 사각형을 그리지 않도록 되어 있으면.
			CursorShapeRect(point);  // 사각 커서를 만든다.
		}
		else//마우스를 움직이며 사각형을 그리도록 되어 있으면.
		{
			CursorShapeRect(point);  // 사각 커서를 만든다.
			m_bIsRuler = TRUE;		
			::SendMessage(m_pWnd->GetSafeHwnd(),WM_USER_RUNCOMMAND,-2,0);
			Invalidate();
		}		
	}	
	else if(m_bIsMyPrinting && (m_bPrintWindow == 1))
	{
		m_PrintCenterPoint = point;
//		SetPrintArea();
		CDPoint pt = point;
		pt = pt.Screen2Real(m_pView);
		m_prtSize.right = pt.x;
		m_prtSize.top = pt.y;
		::SendMessage(m_pWnd->GetSafeHwnd(),WM_USER_RUNCOMMAND,-1,(LPARAM)&m_prtSize);
		m_bIsRuler = TRUE;		
		m_pWnd->Invalidate();
	}
	else
	{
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
			m_bZoomFirst = m_bIsRuler = true;
			m_bZoom = false;
			DrawRuler(nFlags, m_ptCurrentCursor);
			g_pDArray->DefCenterPt(m_pView,&m_ptPreviouPoint,&m_ptCurrentCursor);
			CDC * pDC;
			pDC = GetDC();
			OnDraw(pDC);
			RestoreBackground_BMP(pDC);
			ReleaseDC(pDC);
		}
		else if(m_bIsRuler)
		{
			RemoveRuler();
			DrawRuler(nFlags, m_ptCurrentCursor);
		}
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
		CRect rect(m_ptPreviouPoint.x,m_ptPreviouPoint.y,m_ptCurrentCursor.x,m_ptCurrentCursor.y);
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
//		if(GetCreateDraw())
//				GetCreateDraw()->OnMouseWheel(nFlags,zDelta,pt);
//TRACE("CMyView::OnMouseMove m_pView->CenterX %0.3f,%0.3f\n",m_pView->CenterX ,m_pView->CenterY);
//		if(zDelta > 0)
//			m_pDataArr->OnZoomIn(m_ptCurrentCursor,false);
//		else
//			m_pDataArr->OnZoomIn(m_ptCurrentCursor);

//TRACE("CMyView::OnMouseMove m_pView->CenterX %0.3f,%0.3f\n",m_ptCurrentCursor.x-pt.x,m_ptCurrentCursor.y-pt.y);
		CDC * pDC;
		pDC = GetDC();
//		RestoreBackground_BMP(pDC);
		OnDraw(pDC);
//			DrawRuler(0,pt);
		ReleaseDC(pDC);
//		m_pWnd->Invalidate();

		if(GetCreateDraw())
			GetCreateDraw()->OnMouseWheel(nFlags,zDelta,pt);
	}
	return TRUE;
}
BOOL CMyView::OnIdle()
{
	BOOL rt = TRUE;
	return rt;
}

////////////////////////////////////////////////////////////////////////////
// print
void CMyView::OnPrintMove(CPoint point) 
{

		if(m_bIsRuler)
			RemoveRuler();
//////////  프린터 종이 사이즈 커서를 움직인다.
		CDC * pDC = GetDC();
		PrintRect(pDC,point,m_bIsRuler,&(m_ptLastCursor));
		m_bIsRuler = FALSE;
//		PrintRect(pDC,point,pFrame->m_pView->m_bIsRuler,&m_ptLastCursor);
		ReleaseDC(pDC);
/////////////////////////////////////////////
}
void CMyView::PrintRect(CDC * pDC,CPoint point,BOOL bFlags,CPoint * ptLastCursor)
{
	RemovePrintRect(bFlags,pDC,ptLastCursor);
	DrawPrintRect(point,pDC);
}

void CMyView::RemovePrintRect(BOOL bIsRuler, CDC * pDC,CPoint* ptLastCursor)
{
	if (bIsRuler) return;

	int Width,Height;	

	Width = (int)(m_prtSize.right * m_pView->ZoomLevel);
	Height = (int)(m_prtSize.top * m_pView->ZoomLevel);
	
	CPen pen(PS_SOLID, 1, RGB(128,128,128)), *pOldPen;
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);
	
	pDC->Rectangle(ptLastCursor->x - (Width/2), ptLastCursor->y - (Height/2), ptLastCursor->x + (Width/2), ptLastCursor->y + (Height/2));
// 중앙에 십자가를 그린다.
  pDC->MoveTo(ptLastCursor->x,ptLastCursor->y-(Height/2));
  pDC->LineTo(ptLastCursor->x,ptLastCursor->y+(Height/2));

  pDC->MoveTo(ptLastCursor->x - (Width/2),ptLastCursor->y);
  pDC->LineTo(ptLastCursor->x + (Width/2),ptLastCursor->y);
//	

 	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}

void CMyView::DrawPrintRect(CPoint point,CDC * pDC)
{

	int Width,Height;
	CPoint pt;
	
	Width = (int)(m_prtSize.right * m_pView->ZoomLevel);
	Height = (int)(m_prtSize.top * m_pView->ZoomLevel);
	
	CPen pen(PS_SOLID, 1, RGB(128,128,128)), *pOldPen;
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);
// 중앙에 십자가를 그린다.
	pDC->Rectangle(point.x - (Width/2), point.y - (Height/2), point.x + (Width/2), point.y + (Height/2));
// 중앙에 십자가를 그린다.
  pDC->MoveTo(point.x,point.y-(Height/2));
  pDC->LineTo(point.x,point.y+(Height/2));

  pDC->MoveTo(point.x - (Width/2),point.y);
  pDC->LineTo(point.x + (Width/2),point.y);

	m_PrintCenterPoint = point;
		
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);	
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
//TRACE("CMyView::OnMouseMove m_pView->CenterX %0.3f,%0.3f\n",m_pView->CenterX ,m_pView->CenterY);
//		m_pWnd->Invalidate();
		int dx,dy;
		dx = lastptS.x - point.x + m_ptPanBaseOrg.x;
		dy = lastptS.y - point.y + m_ptPanBaseOrg.y;

/*
		CRect rect;
		GetClientRect(&rect);
		CDC * pDC = GetDC();
		pDC->BitBlt(0, 0, rect.Width(), rect.Height(),m_pOrgDC, dx,dy, SRCCOPY);
		ReleaseDC(pDC);
*/
		m_ptPanBase = point;
		m_ptPanBaseOrg.x = dx;
		m_ptPanBaseOrg.y = dy;
		}
		lastptS = point;
		m_bWheelDown = TRUE;
	}
	else
	{
		m_bWheelDown = FALSE;
	}

	if(!m_bIsMyPrinting && m_bIsRuler)
	{
		RemoveRuler();
		DrawRuler(nFlags, point);
	}
	else if(!m_bIsMyPrinting && !m_bIsRuler)
	{  // zoom 
		 DrawScaleRect(point);
	}
	else if(m_bIsMyPrinting)
	{
		if((m_bPrintWindow == 0) && (m_bIsRuler))
		{
			RemoveRuler();
			DrawRuler(nFlags, point);
		}
		else if((m_bPrintWindow == 0) && (!m_bIsRuler))
			DrawScaleRect(point);
		else if(m_bPrintWindow == 1)
		{
			OnPrintMove(point);
		}
	}

	if((GetCreateDraw() != NULL) && (m_bZoomFirst == false))
		GetCreateDraw()->OnMouseMove(nFlags, point);
	m_ptLastCursor = point;

}
void CMyView::OnRButtonUp(UINT  nFlags , CPoint point)
{
}

void CMyView::OnRButtonDown(UINT  nFlags , CPoint point)
{
	if(m_bZoomFirst == true)
	{
		m_bZoomFirst = false;
		m_bZoom = false;
		CString str= _T("**Zoom Cancel");
		g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
	}
	else
	{
		if(m_bIsMyPrinting)
		{
			m_bIsRuler = TRUE;
			m_bPrintWindow = m_bIsMyPrinting = false;
			OnPrintMove(point);
			DrawRuler(nFlags, point);
			DrawRuler(nFlags, point);
			m_bIsRuler = TRUE;
		}
		if(GetCreateDraw())
			GetCreateDraw()->OnRButtonDown(nFlags,point);
	}
}

void CMyView::SetZoomFlag(bool bz)
{
	m_bZoomFirst = bz;
}

void CMyView::DirectCommand(CString cmd)
{
	m_bZoomFirst = false;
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
	else if((m_noCreateno != -1) && (cmd.IsEmpty()))
	{
		if((m_noCreateno >= ID_DRAW_POINT) && (m_noCreateno <= ID_DRAW_EXPLODE))
			CreateEntities(m_noCreateno);
		else if((m_noCreateno >= ID_EDIT_DUPLICATE) && (m_noCreateno <= ID_BLOCKINS))
			ToolEdit(m_noCreateno);
		else if((m_noCreateno >= ID_EDIT_FILLET) && (m_noCreateno <= ID_TRIM_OUT))
			ToolTrim(m_noCreateno);
		else if((m_noCreateno >= ID_W_LINK_START) && (m_noCreateno <= ID_ELE_PROPERTY_CHANGE))
			ToolWire(m_noCreateno);
		else if((m_noCreateno >= ID_MISC_ORG) && (m_noCreateno <= ID_ZOOM_WINDOW))
			ToolMisc(m_noCreateno);
		else if((m_noCreateno >= ID_WIRE_CLEARALL) && (m_noCreateno <= ID_DELETE_CL))
			ToolWireEdit(m_noCreateno);
		else if((m_noCreateno >= ID_W_INS_TRY) && (m_noCreateno <= ID_W_INS_RAPID))
			ToolWireInsert(m_noCreateno);
		else if((m_noCreateno >= ID_W_MODI_REVERSE) && (m_noCreateno <= ID_RESET_ST_POINT))
			ToolWireModify(m_noCreateno);
	}
}


void CMyView::ProcessInputs(int mode,LPCTSTR str)
{
	switch(mode)
	{
		case VK_ESCAPE:
		{
			CString str = _T("**escape key**");
			::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_ESCAPE,(LPARAM)&(CString)str);
			if(m_bZoomFirst == true)
			{
				m_bZoomFirst = false;
				m_bIsRuler = true;
				CString str= _T("**Zoom Cancel");
				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			}
			else if(m_bZoom == true)
			{
				m_bZoom = false;
				m_bIsRuler = true;
				CString str= _T("**Zoom Cancel");
				g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			}
			else if(GetCreateDraw())
			{
				if(!GetCreateDraw()->Escape())
				{
					delete g_pCreateDraw;
					g_pCreateDraw = NULL;
					::SendMessage(GetMessageWnd(),WM_USER_PROMPT,MSG_CALL_DIRECT,IDS_COMMAND_PROMPT);
				}
			}
		}break;
		case VK_SPACE:
		case VK_RETURN:
		{
			if(GetCreateDraw() != NULL)
				GetCreateDraw()->SetInput(str);
			else
				DirectCommand(str);
		}break;
	}

	// Notify all the views to refresh
	//CCadDoc *pDoc = GetDocument();
	//pDoc->UpdateAllViews(NULL, 0L, NULL);
}

void CMyView::ZoomExtend()
{
	m_bZoomFirst = false;
	m_pDataArr->ZoomExtend();
	m_ptPanBaseOld = CPoint(0,0);
	CDC * pDC;
	pDC = GetDC();
	RestoreBackground_BMP(pDC);
	ReleaseDC(pDC);
}

void CMyView::CreateEntities(UINT nID)
{
	m_noCreateno = nID;
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_DRAW_POINT:
			g_pCreateDraw = new CCreatePoint(m_pWnd,m_pDataArr);
			break;
		case ID_DRAW_LINE:
			g_pCreateDraw = new CCreateLine(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_LINE_HORI:
			g_pCreateDraw = new CCreateLineExt(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_CIR_CEN:
			g_pCreateDraw = new CCreateCircle(m_pWnd,m_pDataArr,m_pView,CIR_CEN);break;
		case ID_DRAW_CIR_3P:
			g_pCreateDraw = new CCreateCircle(m_pWnd,m_pDataArr,m_pView,CIR_3P);break;
		case ID_DRAW_ARC_CEN: 
			g_pCreateDraw = new CCreateArc(m_pWnd,m_pDataArr,m_pView,ARC_CEN);break;
		case ID_DRAW_ARC_3P: // #define CIR_CEN 3
			g_pCreateDraw = new CCreateArc(m_pWnd,m_pDataArr,m_pView,ARC_3P);break;
		case ID_DRAW_RECT:
			g_pCreateDraw = new CCreateRectangle_Center(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_RECT2:
			g_pCreateDraw = new CCreateRectangle(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_TEXT:
			g_pCreateDraw = new CCreateText(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_ELLIPSE:
			g_pCreateDraw = new CCreateEllipse(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_JANG_TAN:
			g_pCreateDraw = new CCreateJanggongTangent(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_JANG_INT:
			g_pCreateDraw = new CCreateJanggongInt_Lift(m_pWnd,m_pDataArr,m_pView,MY_JANG_INT);break;
		case ID_DRAW_LIFT:
			g_pCreateDraw = new CCreateJanggongInt_Lift(m_pWnd,m_pDataArr,m_pView,MY_JANG_LIFT);break;
		case ID_DRAW_PLOYGON:
			g_pCreateDraw = new CCreatePolygonCircle(m_pWnd,m_pDataArr,m_pView);break;
		case ID_DRAW_EXPLODE:
			g_pCreateDraw = new CEdit_Explode(m_pWnd,m_pDataArr,m_pView);break;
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
		m_pView->snap = 1 << n;
	}

	if(GetCreateDraw())
	{
		CString str;
		str.LoadStringW(g_hInstanceEmt,IDS_MESSAGE_251 + n);
		GetCreateDraw()->SendMessageCommand(MSG_COMMAND_STR,0,(PVOID)&str);
	}
}


void CMyView::ToolSelect(UINT nID)
{
	if(GetCreateDraw())
	{
		GetCreateDraw()->SetSelectMode(nID - ID_SEL_CLICK);
/*		switch(nID)
		{
			case ID_SEL_OVERLAP:
			{
				g_pDArray->FindDuplicateItem();
			}break;
			default:GetCreateDraw()->SetSelectMode(nID - ID_SEL_CLICK);break;
		}
		*/
	}
}

void CMyView::ToolMisc(UINT nID)
{
	m_noCreateno = nID;
	if((nID != ID_ZOOM_WINDOW) && (nID != ID_ZOOM_EXT))
		RemoveCreateDraw();
	switch(nID)
	{
		case ID_ZOOM_WINDOW:
		{
			CString str= _T("**Zoom Window");
			g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			SetZoomFlag(true);
		}break;
		case ID_ZOOM_EXT:
		{
			CString str;
			str = _T("**Zoom Extend");
			g_SendMessageCommand(MSG_COMMAND_STR,MSG_INFO_MINUS_PROMPT,(PVOID)&str);
			ZoomExtend();
		}break;
		case ID_SUM_LENGTH:
			g_pCreateDraw = new CCalculateLength(m_pWnd,m_pDataArr);break;
		case ID_MISC_DEL:
			g_pCreateDraw = new CDeleteElement(m_pWnd,m_pDataArr);break;
//			g_pCreateDraw = new CRemoveElement(m_pWnd,m_pDataArr);break;
		case ID_MISC_INFO:
			g_pCreateDraw = new CElementInfo(m_pWnd,m_pDataArr);break;
	  case ID_MISC_ORG:
		{
			g_pCreateDraw = new CSetOriginPoint(m_pWnd,m_pDataArr);
//			GetCreateDraw()->SetCreateMessage(0,IDS_MESSAGE_8);
//			GetCreateDraw()->SendInitCommand();
		}break;
		case ID_WORKAREA:
			g_pCreateDraw = new CSetWorkArea(m_pWnd,m_pDataArr);break;
	}
}

void CMyView::ToolEdit(UINT nID)
{
	m_noCreateno = nID;
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_EDIT_DUPLICATE:
			g_pCreateDraw = new CCreateEdit_Copy(m_pWnd,m_pDataArr,_COPY,true);break;
		case ID_EDIT_MOVE:
			g_pCreateDraw = new CCreateEdit_Copy(m_pWnd,m_pDataArr,_COPY,false);break;
		case ID_EDIT_MIRROR:
			g_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_MIRROR);break;
		case ID_EDIT_ROTATE:
			g_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ROTATE);break;
		case ID_EDIT_SCALE:
			g_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_SCALE);break;
		case ID_EDIT_ARR_RECT:
			g_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_RECT);break;
		case ID_EDIT_ARR_POLAR:
			g_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_POLAR);break;
		case ID_EDIT_ARR_ANGLE:
			g_pCreateDraw = new CCreateEditArray(m_pWnd,m_pDataArr,_ARR_ANGLE);break;
		case ID_BLOCKINS:
			g_pCreateDraw = new CCreateBlockInsert(m_pWnd,m_pDataArr,m_pView);break;
	}
}

void CMyView::ToolTrim(UINT nID)
{
	m_noCreateno = nID;
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_EDIT_BREAK:
			g_pCreateDraw = new CCreateBreak(m_pWnd,m_pDataArr);break;
		case ID_EDIT_EXTEND:
			g_pCreateDraw = new CCreateExtend(m_pWnd,m_pDataArr);break;
		case ID_EDIT_ARC2CIR:
			g_pCreateDraw = new CCreateArc2Circle(m_pWnd,m_pDataArr);break;
		case ID_EDIT_FILLET:
			g_pCreateDraw = new CCreateFillet(m_pWnd,m_pDataArr);break;
		case ID_EDIT_OFFSET:
			g_pCreateDraw = new CCreateOffset(m_pWnd,m_pDataArr);break;
		case ID_EDIT_CHAMFER:
			g_pCreateDraw = new CCreateChamfer(m_pWnd,m_pDataArr);break;
		case ID_TRIM_ONE:	
			g_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_ONE);break;
		case ID_TRIM_TWO:	
			g_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_TWO);break;
		case ID_TRIM_OUT:	
			g_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_OUT);break;
		case ID_TRIM_IN:	
			g_pCreateDraw = new CCreateTrim(m_pWnd,m_pDataArr,TRIM_IN);break;
	}
}

void CMyView::ToolWireInsert(UINT nID)
{
 	m_noCreateno = nID;
	RemoveCreateDraw();
TRACE("CMyView::OnToolWireInsert ID = %u \n",nID);
	switch(nID)
	{
		case ID_W_OFFSET:g_pCreateDraw = new CPlotCutInfo(m_pWnd,m_pDataArr);break;
		case ID_W_INS_TRY:g_pCreateDraw = new CCreateCornerDig(m_pWnd,m_pDataArr);break;
		case ID_W_SPLIT_PUNCH:g_pCreateDraw = new CClInsertPunchLead(m_pWnd,m_pDataArr);break;
		case ID_W_INS_RAPID:g_pCreateDraw = new CCL_InsertRapidPoint(m_pWnd,m_pDataArr);break;
	}
}

void CMyView::ToolWireModify(UINT nID)
{
 	m_noCreateno = nID;
	RemoveCreateDraw();
TRACE("CMyView::OnToolWireModify ID = %u \n",nID);
	switch(nID)
	{
		case ID_W_MODI_LEAD:g_pCreateDraw = new CChangeLeadPoint(m_pWnd,m_pDataArr);break;
		case ID_RESET_ST_POINT:g_pCreateDraw = new CChangeStartPoint(m_pWnd,m_pDataArr);break;
		case ID_W_MODI_COPY:g_pCreateDraw = new CClModifyProperty(m_pWnd,m_pDataArr,WM_MODI_COPY);break;
		case ID_W_MODI_SEQUENCE:g_pCreateDraw = new CClModifyProperty(m_pWnd,m_pDataArr,WM_MODI_SQC);break;
		case ID_W_MODI_LINE2RAPID:g_pCreateDraw = new CClLine2Rapid(m_pWnd,m_pDataArr);break;
	}
}

void CMyView::ToolWireEdit(UINT nID)
{
TRACE("CMyView::ToolWireEdit ID = %u \n",nID);
 	m_noCreateno = nID;
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_WIRE_CLEARALL:
			g_pCreateDraw = new CCutDelete(m_pWnd,m_pDataArr,WIRE_CLEARALL);break;
		case ID_W_REMOVEAT:g_pCreateDraw = new CCutDeleteElement(m_pWnd,m_pDataArr);break;
		case ID_DELETE_CL:g_pCreateDraw = new CCutDelete(m_pWnd,m_pDataArr);
	}
}

void CMyView::ToolWire(UINT nID)
{
TRACE("CMyView::ToolWire ID = %u \n",nID);
 	m_noCreateno = nID;
	RemoveCreateDraw();
	switch(nID)
	{
		case ID_MACRO_SIMULATE:
			g_pCreateDraw = new CAngle_EjectPin(m_pWnd,m_pDataArr);break;
		case ID_CUT_4AXIS:
			g_pCreateDraw = new CCreate4Axis(m_pWnd,m_pDataArr);break;
		case ID_ELE_PROPERTY_CHANGE:
			g_pCreateDraw = new CCutPropertyChange_Indi(m_pWnd,m_pDataArr);break;
		case ID_W_PROPERTY_LIST:
			g_pCreateDraw = new CCutPropertyChange_Indi(m_pWnd,m_pDataArr);
			((CCutPropertyChange_Indi*)GetCreateDraw())->SetMode(true);
			break;
		case ID_W_LINK_START:
			g_pCreateDraw = new CSetLinkOriginPoint(m_pWnd,m_pDataArr,m_pView);break;
		case ID_W_MODI_PROPERTY:
			g_pCreateDraw = new CCutPropertyChange(m_pWnd,m_pDataArr);break;
		case ID_GLUE_OPEN:
			g_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);break;
		case ID_GLUE_SET:
		{
			g_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);
			GetCreateDraw()->SetType(GLUE_SET);
		}break;
		case ID_WIRE_SAVE:
		{
			g_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);
			GetCreateDraw()->SetType(WIRE_SAVE);
		}break;
		case ID_WIRE_MACH_SET:
		{
			g_pCreateDraw = new CCreateGlueOpen(m_pWnd,m_pDataArr);
			GetCreateDraw()->SetType(WIRE_MACH_SET);
		}break;
		case ID_CUT_CLOSE_COLOR:
			g_pCreateDraw = new CCreateWireClose(m_pWnd,m_pDataArr,MODE_CUT::COLOR_CUT);break;
		case ID_CUT_CLOSE:g_pCreateDraw = new CCreateWireClose(m_pWnd,m_pDataArr,MODE_CUT::FILE_CUT);break;
		case ID_CUT_CLOSE_COPY:g_pCreateDraw = new CCreateWireClose(m_pWnd,m_pDataArr,MODE_CUT::COPY_CUT);break;
	}
}

extern "C" void g_EnterGLFront();   // [crosshair-ghost fix] defined in CreateDraw.cpp
extern "C" void g_LeaveGLFront();

// [crosshair-ghost fix] OpenGL cross-cursor geometry. The caller must have the
// GL context current and GL_XOR logic-op enabled. Sizes are screen-constant:
// screen offsets are converted to real coords so zoom does not scale the cursor.
static void glDrawCrossCursor(PVIEW pView, CPoint pt)
{
	CDPoint c0(pt.x-CURSOR_DIA, pt.y-CURSOR_DIA);
	CDPoint c1(pt.x+CURSOR_DIA, pt.y-CURSOR_DIA);
	CDPoint c2(pt.x+CURSOR_DIA, pt.y+CURSOR_DIA);
	CDPoint c3(pt.x-CURSOR_DIA, pt.y+CURSOR_DIA);
	c0 = c0.Screen2Real(pView);
	c1 = c1.Screen2Real(pView);
	c2 = c2.Screen2Real(pView);
	c3 = c3.Screen2Real(pView);
	glColor3ub(255, 0, 0);
	glBegin(GL_LINE_LOOP);
		glVertex3d(c0.x, c0.y, 0.0);
		glVertex3d(c1.x, c1.y, 0.0);
		glVertex3d(c2.x, c2.y, 0.0);
		glVertex3d(c3.x, c3.y, 0.0);
	glEnd();

	CDPoint h0(0, pt.y);
	CDPoint h1(pView->WindowRight, pt.y);
	CDPoint v0(pt.x, 0);
	CDPoint v1(pt.x, pView->WindowBottom);
	h0 = h0.Screen2Real(pView);
	h1 = h1.Screen2Real(pView);
	v0 = v0.Screen2Real(pView);
	v1 = v1.Screen2Real(pView);
	glColor3ub(128, 128, 128);
	glBegin(GL_LINES);
		glVertex3d(h0.x, h0.y, 0.0);
		glVertex3d(h1.x, h1.y, 0.0);
		glVertex3d(v0.x, v0.y, 0.0);
		glVertex3d(v1.x, v1.y, 0.0);
	glEnd();
}

void CMyView::DrawRuler(UINT nFlags, CPoint point)
{
	if(m_bPan == true) return;
	if(g_hdcView == NULL || g_hglrc == NULL) return;

	// [crosshair-ghost fix] Draw the cross cursor with OpenGL. Use GL_FRONT_AND_BACK
	// (like DrawHiLight) so the overlay survives DWM recomposition from the back
	// buffer - GL_FRONT-only draws get wiped and leave a trail. Also serialize
	// against the finder thread's snap drawing on the shared window DC.
	HDC   oldDC = wglGetCurrentDC();
	HGLRC oldRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(g_hdcView, g_hglrc);

	glDrawBuffer(GL_FRONT_AND_BACK);
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	glDrawCrossCursor(m_pView, point);

	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldDC, oldRC);
	g_LeaveGLFront();

	m_ptLastCursor = point;
}


void CMyView::RemoveRuler()
{
	if(m_bPan == true) return;
	if(g_hdcView == NULL || g_hglrc == NULL) return;

	// [crosshair-ghost fix] Erase the previous cross cursor by re-drawing the
	// same GL XOR geometry at m_ptLastCursor (GL_FRONT_AND_BACK, serialized).
	HDC   oldDC = wglGetCurrentDC();
	HGLRC oldRC = wglGetCurrentContext();
	g_EnterGLFront();
	wglMakeCurrent(g_hdcView, g_hglrc);

	glDrawBuffer(GL_FRONT_AND_BACK);
	glEnable(GL_COLOR_LOGIC_OP);
	glLogicOp(GL_XOR);

	glDrawCrossCursor(m_pView, m_ptLastCursor);

	glFlush();
	glDisable(GL_COLOR_LOGIC_OP);
	glDrawBuffer(GL_BACK);
	wglMakeCurrent(oldDC, oldRC);
	g_LeaveGLFront();

	m_ptLastCursor = CPoint(-10,-10);
}





BOOL CMyView::PreTranslateMessage(MSG* pMsg)
{  
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
TRACE("BOOL CMyView::PreTranslateMessage(MSG* pMsg)\n");
	return CView::PreTranslateMessage(pMsg);
}
