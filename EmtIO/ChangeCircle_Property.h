#pragma once
#include "createselect.h"

class EMTIO_EXPORT CChangeCircle_Property :	public CCreateSelect
{
public:
	CChangeCircle_Property(void);
	CChangeCircle_Property(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CChangeCircle_Property(void);
protected:
	double m_dia,m_inc;
	int m_nColor;
	void Initial();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void ChangeProperty(int mode,int No);
	void ChangeLayer(int no);
	void ChangeRadius(double inc);
	void LoadDlg();
};


