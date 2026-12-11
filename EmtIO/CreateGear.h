#pragma once
#include "createdraw.h"
#include "GearDrawer.h"
#include "GearDlg.h"
#include "../mydraw/polyline.h"

class EMTIO_EXPORT CCreateGear :	public CCreateDraw
{
public:
	CCreateGear(void);
	CCreateGear(HDC hdc,HGLRC hglrc,CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateGear(void);

protected:
	CPolyLine pLine;
	InvGearSpec spec;
//	GearSpec gspec;
  CGearDrawer drawer;
public:
	void LoadDlg(void);
	bool ReDraw(int mode=0);
	void OnLButtonDown(UINT nFlags, CPoint point);
	bool Escape(int mode=RT_ESC);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawGear(CDPoint pt);
	void DrawSpecs(CDPoint pt);
};

