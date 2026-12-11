#pragma once
#include "CreateDraw.h"
class EMTIO_EXPORT CLaserArangeCopy :	public CCreateDraw
{
public:
	CLaserArangeCopy(void);
	CLaserArangeCopy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CLaserArangeCopy(void);

	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	bool Escape(int mode=RT_ESC);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void Calculate_Matrix(CDPoint point);
	bool ReDraw(int mode=0);
	int FindItemRectCL(CDPoint pt1,CDPoint pt2,CPtrList	* pListGroup);
	void Add(CDPoint pt);
	void RemoveSelect();
protected:
	int m_mode;
	CPtrList m_ListSel;
	REALNEWS  m_org_news;
	double m_ang;
	BOOL m_bAttach;
	REALRECT m_Rect;
	CDPoint m_ptCenCl;
	CDrawLinkProperty * m_pSelArrange;
	SGLMatrix44 * m_pMat;
	void DrawRuler(UINT nFlags, CDPoint point, BOOL reset = FALSE);
	void DrawRuler_Arrange();
	void PrintAngleMessage(int mode);
	void SetRect();
public:
};

