#pragma once
#include "createdraw.h"
#include "..\mydraw\polyline.h"


class EMTIO_EXPORT CElementInfo : public CCreateDraw
{
public:
	CElementInfo(void);
	CElementInfo(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CElementInfo(void);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	bool ReDraw(int mode=0);
};
//////////////////////////////////////////////////////
//// 원점을 설정 한다
///////////////////////////////////////////////////////
class EMTIO_EXPORT CSetOriginPoint : public CCreateDraw
{
public:
	CSetOriginPoint(void);
	CSetOriginPoint(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CSetOriginPoint(void);
protected:
	int currentLayer;
	CDPoint m_ptOrg;
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
};

//////////////////////////////////////////////////////
//// 두점 사이의 길이를 측정 한다
///////////////////////////////////////////////////////
class EMTIO_EXPORT CMeasureLength : public CCreateDraw
{
public:
	CMeasureLength(void);
	CMeasureLength(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CMeasureLength(void);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
};

//////////////////////////////////////////////////////
//// 두직선 사이의 길이를 측정 한다
///////////////////////////////////////////////////////
class EMTIO_EXPORT CMeasureLineLength : public CCreateDraw
{
public:
	CMeasureLineLength(void);
	CMeasureLineLength(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CMeasureLineLength(void);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
};
