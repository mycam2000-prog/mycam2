#pragma once
#include "createdraw.h"

class EMTIO_EXPORT CCreate_Nurbs :	public CCreateDraw
{
public:
	CCreate_Nurbs(void);
	CCreate_Nurbs(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreate_Nurbs(void);

protected:
	CDPoint m_ptOrg;
	void Initial();

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
};

