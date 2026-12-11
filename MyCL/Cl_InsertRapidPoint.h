#pragma once
#include "toolmodify.h"
class WIRE_EXPORT CCl_InsertRapidPoint : public CToolModify
{
public:
	CCl_InsertRapidPoint(void);
	virtual ~CCl_InsertRapidPoint(void);
protected:
	unsigned short int m_nCurSel;
	CCl_Group * m_pGroup;
	CCl_Ele * m_pEle;
	bool m_bFind;

protected:
	void InitSetCreateMessage(int mode);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnMouseMove(UINT nFlags, CPoint point);
	void Add(double x,double y);
};

