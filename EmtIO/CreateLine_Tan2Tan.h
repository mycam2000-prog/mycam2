#pragma once
#include "createdraw.h"
class EMTIO_EXPORT CCreateLine_Tan2Tan :	public CCreateDraw
{
public:
	CCreateLine_Tan2Tan(void);
	CCreateLine_Tan2Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateLine_Tan2Tan(void);
	double m_rad1st;
public:
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	BOOL GetTangentPoint();
};
////////////////////////////////////////////////
class EMTIO_EXPORT CCreateLine_Point2Tan :	public CCreateDraw
{
public:
	CCreateLine_Point2Tan(void);
	CCreateLine_Point2Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateLine_Point2Tan(void);
	double m_rad;
	int m_no;
	CDPoint m_ptTan;
	std::vector<CDPoint> m_tangentPts;
public:
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
//	void OnRButtonDown(UINT nFlags, CPoint point);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
	void OnMouseMove(UINT nFlags, CPoint point);
	bool ReDraw(int mode=0);
	void Add();
};

