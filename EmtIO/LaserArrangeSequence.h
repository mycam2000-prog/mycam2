#pragma once
#include "CreateDraw.h"
class CClLinkList;
class EMTIO_EXPORT CLaserArrangeSequence :	public CCreateDraw
{
public:
	CLaserArrangeSequence(void);
	CLaserArrangeSequence(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CLaserArrangeSequence(void);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void DrawRuler();
	void Reset();
	bool ReDraw(int mode=0);

protected:
	CClLinkList * m_pList1st,* m_pList2nd;
	CDrawLinkProperty * m_pSelArrange;

};

