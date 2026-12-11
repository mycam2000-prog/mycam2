#pragma once
#include "CreateDraw.h"

class EMTIO_EXPORT CCreatePerpendicular :	public CCreateDraw
{
public:
	CCreatePerpendicular(void);
	CCreatePerpendicular(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode = -1);
	virtual ~CCreatePerpendicular(void);
	void Initial();

protected:
	CDPoint m_ptMove;
	void Add();
	void DrawRuler(CDPoint pivot, CDPoint tail, BOOL reset = FALSE);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	bool ReDraw(int mode);
	bool Escape(int mode=RT_ESC);
};
///////////////////////////////////////////////////////////////
///CCreatePerpendicular_Full
/////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreatePerpendicular_Full :	public CCreateDraw
{
public:
	CCreatePerpendicular_Full(void);
	CCreatePerpendicular_Full(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode = -1);
	virtual ~CCreatePerpendicular_Full(void);
	void Initial();

protected:
	double m_ang;
	void Add();
	void DrawRuler(CDPoint pivot, double ang, BOOL reset = FALSE);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	bool ReDraw(int mode);
	bool Escape(int mode=RT_ESC);
};

