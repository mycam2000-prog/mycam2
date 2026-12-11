#pragma once
#include "createselect.h"
class EMTIO_EXPORT CExChangeProperty :	public CCreateSelect
{
public:
	CExChangeProperty(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CExChangeProperty(void);
protected:
	int m_col,m_ltype;
	UINT m_mask_temp;
	void Initial();
//	void SelectZoom(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void Do();
};

