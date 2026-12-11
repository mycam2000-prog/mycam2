#pragma once


class CMmDC : public CDC
{
public:

    // constructor sets up the memory DC
    inline CMmDC(CDC* pDC, CRect *rcClip = NULL) : CDC()
    {
        ASSERT(pDC != NULL);

        m_pDC = pDC;
        m_pOldBitmap = NULL;
        m_bMemDC = !pDC->IsPrinting();
              
        if (m_bMemDC)    // Create a Memory DC
        {
			if (rcClip)
				m_rect = *rcClip;
			else
	            pDC->GetClipBox(&m_rect);
            CreateCompatibleDC(pDC);
            m_bitmap.CreateCompatibleBitmap(pDC, m_rect.Width(), m_rect.Height());
            m_pOldBitmap = SelectObject(&m_bitmap);
//            SetWindowOrg(m_rect.left, m_rect.top);
             // 아래 부분들이 잘 처리한 경우입니다. 즉, 생성자로 전달 받은 CDC 의 매핑모드와,
             // 화면 비율, 그리고, 원점을 전달 받은 매개변수 그대로 적용하는 것이죠.
             SetMapMode(pDC->GetMapMode());
 
             // 실제 물리적 윈도우 크기
             SetWindowExt(pDC->GetWindowExt());
             // 물리적 위도우에 대한 실제 보이는 영역의 크기 비율
             SetViewportExt(pDC->GetViewportExt());
 
             // Device 좌표를 논리 좌표로 변경하고, 원점을 논리좌표로 화면을 나타낼 영역의 좌측 상단으로 지정한다.
             pDC->DPtoLP(&m_rect);
             SetWindowOrg(m_rect.left, m_rect.top);
        }
        else        // Make a copy of the relevent parts of the current DC for printing
        {
            m_bPrinting = pDC->m_bPrinting;
            m_hDC       = pDC->m_hDC;
            m_hAttribDC = pDC->m_hAttribDC;
        }
        // Fill background, 배경을 전달 받은 매개변수 DC 의 배경색으로 채운다.
        FillSolidRect(m_rect, pDC->GetBkColor());
    }
    
    // Destructor copies the contents of the mem DC to the original DC
    inline ~CMmDC()
    {
        if (m_bMemDC) 
        {    
            // Copy the offscreen bitmap onto the screen.
            m_pDC->BitBlt(m_rect.left, m_rect.top, m_rect.Width(), m_rect.Height(),
                          this, m_rect.left, m_rect.top, SRCCOPY);

            //Swap back the original bitmap.
            SelectObject(m_pOldBitmap);
        } else {
            // All we need to do is replace the DC with an illegal value,
            // this keeps us from accidently deleting the handles associated with
            // the CDC that was passed to the constructor.
            m_hDC = m_hAttribDC = NULL;
        }
    }

    // Allow usage as a pointer
    inline CMmDC* operator->() {return this;}
        
    // Allow usage as a pointer
    inline operator CMmDC*() {return this;}

private:
    CBitmap  m_bitmap;      // Offscreen bitmap
    CBitmap* m_pOldBitmap;  // bitmap originally found in CMmDC
    CDC*     m_pDC;         // Saves CDC passed in constructor
    CRect    m_rect;        // Rectangle of drawing area.
    BOOL     m_bMemDC;      // TRUE if CDC really is a Memory DC.
};



/*
#ifndef _MEMDC_H_
#define _MEMDC_H_
 
//////////////////////////////////////////////////
// CMemDC - memory DC
//
// Author: Keith Rule
// Email:  keithr@europa.com
// Copyright 1996-2002, Keith Rule
//
// You may freely use or modify this code provided this
// Copyright is included in all derived versions.
//
// History - 10/3/97 Fixed scrolling bug.
//               Added print support. - KR
//
//       11/3/99 Fixed most common complaint. Added
//            background color fill. - KR
//
//       11/3/99 Added support for mapping modes other than
//            MM_TEXT as suggested by Lee Sang Hun. - KR
//
//       02/11/02 Added support for CScrollView as supplied
//             by Gary Kirkham. - KR
//
// This class implements a memory Device Context which allows
// flicker free drawing.
 
class CMemDC : public CDC 
{
private:       
    CBitmap    m_bitmap;             // Offscreen bitmap (실제 화면에 나타낼 비트맵)
    CBitmap*  m_oldBitmap;         // bitmap originally found in CMemDC
    CDC*        m_pDC;                // Saves CDC passed in constructor
    CRect       m_rect;                 // Rectangle of drawing area.
    BOOL       m_bMemDC;         // TRUE if CDC really is a Memory DC.

public:
    
    CMemDC(CDC* pDC, const CRect* pRect = NULL) : CDC()
    {
        ASSERT(pDC != NULL); 
 
        // Some initialization
        m_pDC = pDC;
        m_oldBitmap = NULL;
        m_bMemDC = !pDC->IsPrinting();    // 프린팅의 경우, FALSE 로 처리
 
        // Get the rectangle to draw
        if (pRect == NULL) 
       {
             pDC->GetClipBox(&m_rect);     // 메모리 DC 로 처리할 다시그릴 영역을 얻습니다.
        } 
        else 
        {
             m_rect = *pRect;                     // 전달 받은 매개변수 영역을 더블 버퍼링합니다.
        }
 
        if (m_bMemDC) 
       {
             // Create a Memory DC, 메모리 DC 를 만들고, 영역을 논리 좌표에서 Device 좌표로 변경합니다.
             CreateCompatibleDC(pDC);
             pDC->LPtoDP(&m_rect);
 
             // 메모리 비트맵을 화면 표시할 영역으로 만들고, 이를 선택합니다.
             m_bitmap.CreateCompatibleBitmap(pDC, m_rect.Width(), m_rect.Height());
             m_oldBitmap = SelectObject(&m_bitmap);
 
             // 아래 부분들이 잘 처리한 경우입니다. 즉, 생성자로 전달 받은 CDC 의 매핑모드와,
             // 화면 비율, 그리고, 원점을 전달 받은 매개변수 그대로 적용하는 것이죠.
             SetMapMode(pDC->GetMapMode());
 
             // 실제 물리적 윈도우 크기
             SetWindowExt(pDC->GetWindowExt());
             // 물리적 위도우에 대한 실제 보이는 영역의 크기 비율
             SetViewportExt(pDC->GetViewportExt());
 
             // Device 좌표를 논리 좌표로 변경하고, 원점을 논리좌표로 화면을 나타낼 영역의 좌측 상단으로 지정한다.
             pDC->DPtoLP(&m_rect);
             SetWindowOrg(m_rect.left, m_rect.top);
        } 
        else 
        {
             // Make a copy of the relevent parts of the current 
             // DC for printing
             // 프린터 출력의 경우
             m_bPrinting = pDC->m_bPrinting;
             m_hDC       = pDC->m_hDC;
             m_hAttribDC = pDC->m_hAttribDC;
        }
 
        // Fill background, 배경을 전달 받은 매개변수 DC 의 배경색으로 채운다.
        FillSolidRect(m_rect, pDC->GetBkColor());
    }
    
    ~CMemDC()      
    {          
        if (m_bMemDC) 
        {
             // Copy the offscreen bitmap ont　　　　　o the screen. 화면을 만든 비트맵으로 나타낸다.
             m_pDC->BitBlt(m_rect.left, m_rect.top, m_rect.Width(),  m_rect.Height(), this, m_rect.left, m_rect.top, SRCCOPY);            
             
             // Swap back the original bitmap. 이전 비트맵으로 복귀 시킨다.
             SelectObject(m_oldBitmap);        
        } 
        else 
        {
             // All we need to do is replace the DC with an illegal
             // value, this keeps us from accidentally deleting the 
             // handles associated with the CDC that was passed to 
             // the constructor.              
             m_hDC = m_hAttribDC = NULL;
        }       
    }
    
    // Allow usage as a pointer    
    CMemDC* operator->() 
    {
        return this;
    }       
 
    // Allow usage as a pointer    
    operator CMemDC*() 
    {
        return this;
    }
};
 
#endif
*/