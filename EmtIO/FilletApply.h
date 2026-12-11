#pragma once

class CArc;
class CDraw;
class CDPoint;
class CDrawLinkArray;
class CDrawLinkProperty;

///////////////////////////////////////////////////////////
//
// CFilletApply
//  두 요소(직선 또는 원호) 사이에 필렛 원호를 삽입하고
//  양쪽을 트림한다.
//
//  사용 예)
//    CFilletApply fa(pArr, pView, hDC, hGLRC);
//    double rad = discDiam * 0.2;   // 원반지름*0.2
//    CArc* pArc = fa.Apply(p1st, pt1st, p2nd, pt2nd, rad);
//
///////////////////////////////////////////////////////////
class EMTIO_EXPORT CFilletApply
{
public:
    CFilletApply(CDrawLinkArray* pArr, VIEW* pView, HDC hDC, HGLRC hGLRC);
    ~CFilletApply();

    // 필렛 적용
    //  p1st, pt1st : 첫번째 요소(직선/원호)와 클릭 위치
    //  p2nd, pt2nd : 두번째 요소(직선/원호)와 클릭 위치
    //  rad         : 필렛 반지름 (원반지름 * 0.2)
    //  bTrim       : TRUE = 트림 수행 (기본값)
    // 반환: 생성된 CArc*, 실패 시 NULL (pErr 에 FILLET_ERR_xxx)
    CArc* Apply(CDraw* p1st, CDPoint pt1st,
                CDraw* p2nd, CDPoint pt2nd,
                double rad, int* pErr = NULL, BOOL bTrim = TRUE);

private:
    CDrawLinkArray*     m_pArr;
    VIEW*               m_pView;
    HDC                 m_hDC;
    HGLRC               m_hGLRC;
    CDrawLinkProperty*  m_pUndo;
};
