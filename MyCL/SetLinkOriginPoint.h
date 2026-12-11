#pragma once

#include "createwire.h"
class CDrawLinkArray;
class WIRE_EXPORT CSetLinkOriginPoint :	public CCreateWire
{
public:
	CSetLinkOriginPoint(void);
	 ~CSetLinkOriginPoint(void);

protected:
	int m_layer;
public:
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	bool Escape(int mode=RT_ESC);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);

};
//////////////////////////////////////////////
//원점,와이어 출발점 이동및 생성,
//////////////////////////////////////////////
class WIRE_EXPORT CSetLinkOriginPoint_UCS :	public CCreateWire
{
public:
	CSetLinkOriginPoint_UCS(void);
	 ~CSetLinkOriginPoint_UCS(void);

protected:
	int m_layer,m_snap;
	CDPoint m_ptOrg;
	double m_dia;
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessInput(CDPoint ptOrg,CDPoint ptDir);
	bool Escape(int mode=RT_ESC);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void  SetOriginPoint (CDPoint ptOrg,CDPoint ptCL);
};

