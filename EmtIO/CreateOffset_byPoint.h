#pragma once
#include "createdraw.h"

class EMTIO_EXPORT CCreateOffset_byPoint :	public CCreateDraw
{
public:
	CCreateOffset_byPoint(void);
	CCreateOffset_byPoint(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCreateOffset_byPoint(void);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	bool Escape(int mode=RT_ESC);
	void Add(CDraw * pDraw ,CDPoint pt);
};

