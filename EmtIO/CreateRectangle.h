#pragma once
#include "createcircle.h"
////////////////////////////////////////////////////////////////
//// Rectangle corner
////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateRectangle :	public CCreateDraw
{
public:
	CCreateRectangle(void);
	CCreateRectangle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateRectangle(void);

protected:
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void Initial();

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
};

////////////////////////////////////////////////////////////////
//// Rectangle corner
////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateRectangle_Center :	public CCreateDraw
{
public:
	CCreateRectangle_Center(void);
	CCreateRectangle_Center(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateRectangle_Center(void);

protected:
	double m_width,m_height,m_ang;
	CString m_strAng;
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void Initial();

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};

////////////////////////////////////////////////////////////////
//// 전개도 원뿔
////////////////////////////////////////////////////////////////
#define UNFOLD_CONE 0
#define UNFOLD_ELLIPSE 1
class EMTIO_EXPORT CCreatePlabar_Fg_Cone :	public CCreateDraw
{
public:
	CCreatePlabar_Fg_Cone(void);
	CCreatePlabar_Fg_Cone(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode);
	~CCreatePlabar_Fg_Cone(void);

protected:
	int m_mode;
	double m_dia1st,m_dia2nd,m_height,m_BottomX,m_BottomY;
	CPtrArray m_arrbtm,m_arrtop;
	CString m_strAng;
	void Add(CDPoint ptCen);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void Initial();
	void Make_Ellipse();
	void Make_Cone();
	void SplitArcAndArc(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr);
	CArc * Join_Unfold(CDrawLinkProperty * pGrp,CPtrArray * pArr);
	void Join_Unfold_Bottom_Top(CDrawLinkProperty * pGrp,CPtrArray * pBottom,CPtrArray * pTop);
	void RemoveAllPoint();

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};

////////////////////////////////////////////////////////////////
//// 전개도 다각형
////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateUnFold_Fg_PolyGon :	public CCreateDraw
{
public:
	CCreateUnFold_Fg_PolyGon(void);
	CCreateUnFold_Fg_PolyGon(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateUnFold_Fg_PolyGon(void);

protected:
	#define COL_BEGIN 1
	#define COL_END 2
	#define COL_LINE 4
	#define COL_ARC 8
	#define COL_LINEARC 0x10
	#define COL_ARCLINE 0x20
	double m_height;
	CDraw * m_pPoly1st,* m_pPoly2nd;
	CString m_strAng;
	CPtrArray m_arrbtm,m_arrtop;
	void Add(CDPoint ptCen);
	void Initial();
	void SplitArcAndArc(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr);
	void SplitLineAndArc(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr);
	void SplitArcAndLine(CDrawLinkProperty * pGrp,CDraw * pbottom,CDraw * pTop,CPtrArray * pArr);
	void RemoveAllPoint();
	void Join_Unfold(CDrawLinkProperty * pGrp,CPtrArray * pArr);
	void Join_Unfold_Bottom_Top(CDrawLinkProperty * pGrp,CPtrArray * pBottom,CPtrArray * pTop);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};

