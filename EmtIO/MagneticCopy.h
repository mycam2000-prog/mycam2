#pragma once
#include "magneticthread.h"
class CDrawLinkArray;
class EMTIO_EXPORT CMagneticCopy :	public CMagneticThread
{
public:
	CMagneticCopy(void);
	CMagneticCopy(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CMagneticCopy(void);

protected:
	REALNEWS  m_org_news;
	double m_lng_search;
	CPoint m_ptPrevious;
	CDPoint m_ptLB,m_ptRT;
	double m_lngx,m_lngy;
	BOOL m_bAxis_One;
	CDraw * m_pBase,* m_p1stMove;

public:
	void Add(CDPoint point);
	BOOL MoveNear(UINT nFlags,CDPoint point);
	void SetCenterPoint();
	void Initial();
	void OnKeyDown(UINT nChar);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void DrawRuler(UINT nFlags, CDPoint point, BOOL reset = FALSE);
	bool ReDraw(int mode=0);

	void Rotate_F1();
	void Rotate_F2();
	void Rotate_F3();
	void PrintAngleMessage(int mode);
};

class EMTIO_EXPORT CMagneticVerify :	public CCreateDraw
{
public:
	CMagneticVerify(void);
	CMagneticVerify(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CMagneticVerify(void);

public:
	bool ReDraw(int mode=0);

protected:
	CDrawLinkGroup * m_pGroup;
	CPtrList m_List;
	void Exec();
	void CheckCrossPoint(CDPoint * ip,CDraw * pCur,CDraw * pNext);
};