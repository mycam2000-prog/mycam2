#pragma once

#include "createdraw.h"
class CDrawLinkArray;
class EMTIO_EXPORT CSetLinkOriginPoint :	public CCreateDraw
{
public:
	CSetLinkOriginPoint(void);
	CSetLinkOriginPoint(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	 ~CSetLinkOriginPoint(void);

protected:
	int m_layer;
public:
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	bool Escape(int mode=RT_ESC);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

};

//////////////////////////////////////////////
//원점,와이어 출발점 이동및 생성,
//////////////////////////////////////////////
class EMTIO_EXPORT CSetLinkOriginPoint_UCS :	public CCreateDraw
{
public:
	CSetLinkOriginPoint_UCS(void);
	CSetLinkOriginPoint_UCS(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	 ~CSetLinkOriginPoint_UCS(void);

protected:
	int m_layer,m_snap;
	CDPoint m_ptOrg;
	double m_lng,m_dia;
public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void ProcessInput(CDPoint ptOrg,CDPoint ptDir);
	bool Escape(int mode=RT_ESC);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

};

