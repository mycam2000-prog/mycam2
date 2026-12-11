#pragma once
#include "createdraw.h"

class EMTIO_EXPORT CEditDivide :	public CCreateDraw
{
public:
	CEditDivide(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CEditDivide(void);
protected:
	int m_iDiv;
	void Initial();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void Do();
};

