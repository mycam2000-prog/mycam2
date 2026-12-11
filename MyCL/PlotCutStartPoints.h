#pragma once
#include "CreateWire.h"
class  CDraw;
class CClLinkList;
class WIRE_EXPORT CPlotCutStartPoints : public CCreateWire
{
public:
	CPlotCutStartPoints(void);
	virtual ~CPlotCutStartPoints(void);

protected:
	BOOL m_bIsDrawLast;
	unsigned long m_count;
	CDraw * m_pPoly;

protected:
	void InitSetCreateMessage();
	void GetData(CClLinkList * pList);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
};



