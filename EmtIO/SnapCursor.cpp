//////////////////////////////////////////////////////////////////////////////
//
// SnapCursor.cpp: implementation of the CSnapCursor class.
// 
// Code James P. Hawkins
// Mail: jim@jphawkins.com
// Web:  www.jphawkins.com
//
//////////////////////////////////////////////////////////////////////////////
//
// This code is free for personal and commercial use, providing this 
// notice remains intact in the source files and all eventual changes are
// clearly marked with comments.
//
// No warrantee of any kind, express or implied, is included with this
// software; use at your own risk, responsibility for damages (if any) to
// anyone resulting from the use of this software rests entirely with the
// user.
//
//////////////////////////////////////////////////////////////////////////////
//
// History
// --------
// #v1.0
//	10/18/02:	Created
//
// #v1.01
//	mm/dd/yy:	None
//
// Note(s)
// -----
//
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SnapCursor.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSnapCursor::CSnapCursor() :
     m_nSnapIncrement(1),
     m_bSnapOn(TRUE),
     m_bEraseOnMove(FALSE),
     m_nX_offset(0),
     m_nY_offset(0)
{
}

CSnapCursor::~CSnapCursor()
{

}

//
// Call this function to Disable or Enable Snap
// Default is Enabled
// Enable = TRUE
// Disable = FALSE
//
void CSnapCursor::Enable(BOOL bOn)
{
    m_bSnapOn = bOn;
}

//
// Call this function to set the snap-to-grid increment
// Default is 10 units
//
void CSnapCursor::SetSnapIncrement(int nIncrement)
{
    m_nSnapIncrement = nIncrement;
}

//
// Set snap offset.
// Used to align cursor snap to
// various grid configurations.
// For example, if snap increment is set to 50, major
// Grid marks start at something other than 50, the cursor
// is not going to line up with the major grid lines unless
// an offset is used.  This is tricky, because if you set
// an offset of 40, 40 and your increment is 5 or 10, its just
// going to make the cursor follow 50 units away from the Windows
// cursor.  These values default to 0, 0.
//
void CSnapCursor::SetSnapOffset(int nX_offset, int nY_offset)
{
    m_nX_offset = nX_offset;
    m_nY_offset = nY_offset;
}

//
// Call this function from OnLButtonDown() or OnRButtonDown() to compute the
// initial, "Snapped-to" coordinate to begin drawing an object
// such as a line, circle, etc.
//
void CSnapCursor::GetFirstSnapPos(CPoint *point)
{
    if(!m_bSnapOn)
        return;

    point->x = ((int)(point->x/m_nSnapIncrement) * m_nSnapIncrement) + m_nX_offset;
    point->y = ((int)(point->y/m_nSnapIncrement) * m_nSnapIncrement) + m_nY_offset;
}

void CSnapCursor::Draw(CDC *pDC, CPoint *point,const CRect rect,BOOL bReset)
{
	if(bReset)
	{
	}
	CPen pen(PS_SOLID, 1, RGB(255,0,0)), *pOldPen;
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&pen);
	pOldBrush = pDC->SelectObject(&brush);
	pDC->Ellipse(point->x- CURSOR_DIA, point->y-CURSOR_DIA,	point->x+CURSOR_DIA, point->y+CURSOR_DIA);

	CPen ppen(PS_SOLID, 1, RGB(128,128,128));
	CBrush bbrush;
	bbrush.CreateStockObject(NULL_BRUSH);
	pDC->SetROP2(R2_XORPEN);
	pOldPen = pDC->SelectObject(&ppen);
	pOldBrush = pDC->SelectObject(&bbrush);

	pDC->MoveTo(rect.left,point->y);
	pDC->LineTo(rect.right,point->y);
	pDC->MoveTo(point->x,rect.bottom);
	pDC->LineTo(point->x,rect.top);
	if(!bReset)
	{
		pOldPen = pDC->SelectObject(&pen);
		pOldBrush = pDC->SelectObject(&brush);
		pDC->Ellipse(m_OldSnapPoint.x- CURSOR_DIA, m_OldSnapPoint.y-CURSOR_DIA,	m_OldSnapPoint.x+CURSOR_DIA, m_OldSnapPoint.y+CURSOR_DIA);
		pOldPen = pDC->SelectObject(&ppen);
		pOldBrush = pDC->SelectObject(&bbrush);
		pDC->MoveTo(rect.left,m_OldSnapPoint.y);
		pDC->LineTo(rect.right,m_OldSnapPoint.y);
		pDC->MoveTo(m_OldSnapPoint.x,rect.bottom);
		pDC->LineTo(m_OldSnapPoint.x,rect.top);
	}
/*
	pDC->MoveTo(point.x-50,point.y);
	pDC->LineTo(point.x+50,point.y);
	pDC->MoveTo(point.x,point.y+50);
	pDC->LineTo(point.x,point.y-50);
*/

	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
	m_OldSnapPoint = *point;
}

//
// Call this function in OnMouseMove() before the point values are used.
// Use the passed in mouse position in "point.x point.y" to determine
// If the cursor needs to be redrawn at a new position.
// The calling function then uses the modified position for drawing.
// "Snap" a cursor to the next grid position.
// 
/*
void CSnapCursor::Draw(CDC *pDC, CPoint *point,const CRect rect)
{
    int old_mode;
    CPen cursorPen, oldPen;
    if(!m_bSnapOn)
        return;
                                                                                                                
   CPen* pOldPen = pDC->GetCurrentPen();
	DWORD style[] = {15,5,5,5}; //사용자 정의 스타일 배열 3,3
	LOGBRUSH lb;
	lb.lbStyle = BS_SOLID;
	lb.lbColor = RGB(192,0,0);
	CPen NewPen;
	NewPen.CreatePen( PS_SOLID ,1,&lb); //PS_JOIN_MITER가 추가되었다.[추가코드]
//	NewPen.CreatePen(PS_GEOMETRIC | PS_USERSTYLE | PS_ENDCAP_FLAT |PS_JOIN_MITER, 1, &lb, 4, style);
	//선 속성 설정, 굵기 3의 색은 빨간색인, 유저스타일 실선, 끝부분 처리는 뾰족함.
	CBrush brush, *pOldBrush;
	brush.CreateStockObject(NULL_BRUSH);

		pOldPen = pDC->SelectObject(&NewPen);
		pOldBrush = pDC->SelectObject(&brush);

    // Snap the x,y if needed.
    point->x = ((int)(point->x/m_nSnapIncrement) * m_nSnapIncrement) + m_nX_offset;
    point->y = ((int)(point->y/m_nSnapIncrement) * m_nSnapIncrement) + m_nY_offset;

    //
    // Erase the old cursor and draw the new cursor 
    // The SetROP2(R2_XORPEN)
    // R2_NOT - Pixel is Inverted screen color
    //

    // Cross part
    old_mode = pDC->SetROP2(R2_NOT);

if(m_bEraseOnMove)
    {
			pDC->Ellipse(m_OldSnapPoint.x-CURSOR_PI, m_OldSnapPoint.y-CURSOR_PI,m_OldSnapPoint.x+CURSOR_PI, m_OldSnapPoint.y+CURSOR_PI);

			pDC->MoveTo(rect.left,m_OldSnapPoint.y);
			pDC->LineTo(rect.right,m_OldSnapPoint.y);
			pDC->MoveTo(m_OldSnapPoint.x,rect.bottom);
			pDC->LineTo(m_OldSnapPoint.x,rect.top);

		}
			pDC->Ellipse(point->x-CURSOR_PI, point->y-CURSOR_PI,point->x+CURSOR_PI, point->y+CURSOR_PI);

			pDC->MoveTo(rect.left,point->y);
			pDC->LineTo(rect.right,point->y);
			pDC->MoveTo(point->x,rect.bottom);
			pDC->LineTo(point->x,rect.top);
    pDC->SetROP2(old_mode);

    //
    // Save the current cursor position as the old one,
    // so it can be erased on the next call if this function
    // if the cursor has to be moved.
    //
    m_OldSnapPoint = *point;
    m_bEraseOnMove = TRUE;
	pDC->SelectObject(&pOldBrush);
	pDC->SelectObject(&pOldPen);
}
*/

void CSnapCursor::Reset()
{
    m_bEraseOnMove = FALSE;
}

