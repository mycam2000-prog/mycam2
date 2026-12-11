#pragma once
#include "createselect.h"
class EMTIO_EXPORT CChangeLayer :	public CCreateSelect
{
public:
	CChangeLayer(void);
	CChangeLayer(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CChangeLayer(void);

public:
	int m_layer;
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);

	bool DoChangeLayer(int no);
};

//////////////////////////////////////////////////////////////////////////////
// CChangeLineType
//////////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CChangeLineType :	public CCreateSelect
{
public:
	CChangeLineType(void);
	CChangeLineType(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CChangeLineType(void);

public:
	int m_ltype,m_lwidth;
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);

	bool DoChangeLineType(int ltype,int lwidth);
};

