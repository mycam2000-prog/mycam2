#include "StdAfx.h"

#include "createdraw.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\line.h"
#include "CreateFillet.h"
#include "FilletApply.h"

CFilletApply::CFilletApply(CDrawLinkArray* pArr, VIEW* pView, HDC hDC, HGLRC hGLRC)
    : m_pArr(pArr), m_pView(pView), m_hDC(hDC), m_hGLRC(hGLRC), m_pUndo(NULL)
{
}

CFilletApply::~CFilletApply()
{
}

///////////////////////////////////////////////////////////
//
// Apply
//  [알고리즘]
//  1. CCreateFillet::Create() 로 필렛 원호 계산
//  2. 원호를 p1st 레이어에 추가, 화면에 그림
//  3. bTrim == TRUE 이면:
//     a. 원본 두 요소를 배열에서 제거
//     b. 각각 복사 후 접선점까지 트림하여 다시 추가
//  4. Undo 로 묶음
//
///////////////////////////////////////////////////////////
CArc* CFilletApply::Apply(CDraw* p1st, CDPoint pt1st,
                           CDraw* p2nd, CDPoint pt2nd,
                           double rad, int* pErr, BOOL bTrim)
{
    if (!p1st || !p2nd) { if (pErr) *pErr = FILLET_ERR_ELEMENT; return NULL; }

    int    dir   = DIR_CCW;
    int    err   = FILLET_OK;
    CDPoint ptTan1, ptTan2;

    CArc* pArc = CCreateFillet::Create(p1st, pt1st, p2nd, pt2nd,
                                        rad, dir, ptTan1, ptTan2, &err);
    if (pErr) *pErr = err;

    if (!pArc) return NULL;

    int layer = (int)p1st->GetLayer();

    m_pUndo = m_pArr->m_pUndo->SaveUndo(pArc);

    m_pArr->GetAt(layer)->GetHead()->Add(pArc);
    pArc->glPlotEntity(m_hDC, m_hGLRC, m_pView, pArc->GetColorRGB());
    m_pUndo->GetHead()->AddUndo(pArc);

    if (bTrim)
    {
        // --- p1st 트림 ---
        p1st->glPlotEntity(m_hDC, m_hGLRC, m_pView, COLOR_REMOVE);
        m_pArr->GetAt(p1st->GetLayer())->GetHead()->Extract(p1st);
        m_pUndo->GetHead()->AddUndoDelete(p1st);

        CDraw* pNew1 = p1st->CreateEle();
        CCreateFillet::TrimToPoint(pNew1, pt1st, ptTan1);
        pNew1->SetRect();
        m_pArr->GetAt(layer)->GetHead()->Add(pNew1);
        pNew1->glPlotEntity(m_hDC, m_hGLRC, m_pView, pNew1->GetColorRGB());
        m_pUndo->GetHead()->AddUndo(pNew1);

        // --- p2nd 트림 ---
        p2nd->glPlotEntity(m_hDC, m_hGLRC, m_pView, COLOR_REMOVE);
        m_pArr->GetAt(p2nd->GetLayer())->GetHead()->Extract(p2nd);
        m_pUndo->GetHead()->AddUndoDelete(p2nd);

        CDraw* pNew2 = p2nd->CreateEle();
        CCreateFillet::TrimToPoint(pNew2, pt2nd, ptTan2);
        pNew2->SetRect();
        m_pArr->GetAt(p2nd->GetLayer())->GetHead()->Add(pNew2);
        pNew2->glPlotEntity(m_hDC, m_hGLRC, m_pView, pNew2->GetColorRGB());
        m_pUndo->GetHead()->AddUndo(pNew2);
    }

    return pArc;
}
