#pragma once
#include "createeditarray.h"
class EMTIO_EXPORT CEdit_Explode :	public CCreateSelect
{
public:
	CEdit_Explode(void);
	CEdit_Explode(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CEdit_Explode(void);

		
public:
	void Initial();
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void DoExplode();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void ExplodeElementDraw(HDC hdc, HGLRC hRC,CDrawLinkGroup * pGrp);
};

class EMTIO_EXPORT CPolyLine2Circle :	public CCreateEditArray
{
public:
	CPolyLine2Circle(void);
	CPolyLine2Circle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CPolyLine2Circle(void);

		
public:
	void Initial();
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void Make();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void ExplodeElementDraw(HDC hdc, HGLRC hRC,CDrawLinkGroup * pGrp);
};

