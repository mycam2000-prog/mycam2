#pragma once
#include "createdraw.h"
#include "..\mydraw\circle.h"


struct CDCircle2D {
    CDPoint center;
    double radius;
    CDCircle2D() : radius(0) {}
    CDCircle2D(const CDPoint& c, double r) : center(c), radius(r) {}
};


class EMTIO_EXPORT CCreateCircle :	public CCreateDraw
{
public:
	CCreateCircle(void);
	CCreateCircle(int mode);
	CCreateCircle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode);
	 ~CCreateCircle(void);

protected:
	double m_rad;
	CDPoint m_ptCen;
protected:
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void Initial(int mode);
private:
	int m_ii,m_iMax;
	BOOL m_bIsOk;
	BOOL m_bIsExist;
	void DrawRuler(CDPoint ptCnt, CDPoint ptS, CDPoint ptE, BOOL reset = FALSE);
public:
//	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnMButtonUp(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
  void DrawRulerFixedCenter(CDPoint ptCnt, CPoint pt, BOOL reset = FALSE);
	void SetType(int type);
};

/////////////////////////////////////////////////////////////
// 접원
class EMTIO_EXPORT CCreateCircleTangent :	public CCreateDraw
{
public:
	CCreateCircleTangent(void);
	CCreateCircleTangent(int mode);
	CCreateCircleTangent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode);
	 ~CCreateCircleTangent(void);

protected:
	double m_rad;
protected:
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void Initial(int mode);
private:
	std::vector<CDCircle2D> m_sols;
	int m_ii,m_iMax;

public:
	void Get3Element();
	void Done();
	void DrawTemp(BOOL reset = FALSE);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnMButtonUp(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
	void SetType(int type);
};
/*
///////////////////////////////////////////////////////////
*/
///////////////////////////////////////////////////////////
//  직선산위에 원은 중심이 있고 다른 요소에 접하는 원
class EMTIO_EXPORT CCreateTangent_On :	public CCreateDraw
{
public:
	CCreateTangent_On(void);
	CCreateTangent_On(int mode);
	CCreateTangent_On(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	 ~CCreateTangent_On(void);

protected:
	double m_rad;
	CDPoint m_ptCen;
protected:
	void Add(double rad,CDPoint ptOff,CDraw * pDrawOn,CDraw * pDrawTan);
	void Initial();
private:
	int m_ii,m_iMax;
	BOOL m_bIsOk;
	BOOL m_bIsExist;
public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};

