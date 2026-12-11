#include "StdAfx.h"
#include "BlockDraw.h"

#include "..\mydraw\drawlinkProperty.h"

CBlockDraw::CBlockDraw(void)
{
	m_pBlock = NULL;
}


CBlockDraw::~CBlockDraw(void)
{
	m_pBlock = NULL;
}
BEGIN_MESSAGE_MAP(CBlockDraw, CStatic)
	ON_WM_PAINT()
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()

void CBlockDraw::SetBlock(CDrawLinkProperty * pBlock)
{
	m_pBlock = pBlock;
}

void CBlockDraw::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CStatic::OnPaint()을(를) 호출하지 마십시오.
	if(m_pBlock)
	{
			CDC tempdc;
			CBitmap tempbitmap;
			RECT rect;
			GetClientRect(&rect);
			tempdc.CreateCompatibleDC(&dc);
			tempbitmap.CreateCompatibleBitmap(&dc, rect.right-rect.left, rect.bottom-rect.top);
			tempdc.SelectObject(&tempbitmap);
			m_pBlock->GetHead()->PaintBlock(tempdc.m_hDC,&rect);
			dc.BitBlt(rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, &tempdc, rect.left, rect.top, SRCCOPY);
	}
	else
	{
		CRect r;
		GetClientRect(r);
		dc.SelectObject(GetStockObject(BLACK_BRUSH));
		dc.Rectangle(r);
	}
}


void CBlockDraw::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CStatic::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
