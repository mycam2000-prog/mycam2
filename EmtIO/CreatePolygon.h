#pragma once
#include "createcircle.h"

class EMTIO_EXPORT CCreatePolygon :	public CCreateDraw
{
public:
	CCreatePolygon(void);
	CCreatePolygon(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreatePolygon(void);

protected:
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);

};
////////////////////////////////////////////////////////////////
//// 원의 내,외접 다각형
////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreatePolygonCircle :	public CCreateDraw
{
public:
	CCreatePolygonCircle(void);
	CCreatePolygonCircle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreatePolygonCircle(void);

protected:
	int m_noPoly;
	double m_rad;
	void Add(CDPoint ptCen,double rad);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);

};
////////////////////////////////////////////////////////////////
//// Ellipse
////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateEllipse :	public CCreateDraw
{
public:
	CCreateEllipse(void);
	CCreateEllipse(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateEllipse(void);

protected:
	void Init();
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);

};

///////////////////////////////////////////////////////
/////////   CCreateJanggongTangent
////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateJanggongTangent :	public CCreateDraw
{
public:
	CCreateJanggongTangent(void);
	CCreateJanggongTangent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateJanggongTangent(void);

protected:
	void Init();
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void SetData(CDrawLinkProperty * pGrp ,CDPoint ptCen,double wd,double ht,double rot);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);

};

///////////////////////////////////////////////////////
/////////   CCreateJanggongIntersection
////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateJanggongInt_Lift :	public CCreateDraw
{
public:
	CCreateJanggongInt_Lift(void);
	CCreateJanggongInt_Lift(int mode);
	CCreateJanggongInt_Lift(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode);
	~CCreateJanggongInt_Lift(void);

protected:
	double m_rad;

protected:
	void Init();
	void Add(CDPoint ptang);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void SetData_Lift(CDrawLinkProperty * pGrp ,CDPoint ptCen,double wd,double ht,double rot);
	void SetData_Int(CDrawLinkProperty * pGrp ,CDPoint ptCen,double wd,double ht,double rot);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);

};
