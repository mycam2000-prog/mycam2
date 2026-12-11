#pragma once
#include "ToolModify.h"
#define WM_MODI_SQC 0
#define WM_MODI_COPY 1
#define WM_MODI_LINE2RAPID 2
#define WM_MODI_CHG 3
#define WM_MODI_INS 4
#define WM_MODI_END 5

class WIRE_EXPORT CClModifyProperty : public CToolModify
{
public:
	CClModifyProperty(int mode);
	virtual ~CClModifyProperty(void);

protected:
	CClLinkList * m_pLink;
	CCl_Group * m_pGroup;
	int m_mode;
	bool m_bFind;

protected:
	void InitSetCreateMessage(int mode);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint pt);
};

/////////////////////////////////////////////////////////////////
class WIRE_EXPORT CCl_AutoZOOMIN : public CToolModify
{
public:
	CCl_AutoZOOMIN();
	virtual ~CCl_AutoZOOMIN(void);

protected:
	CClLinkList * m_pLink;
	CCl_Group * m_pGroup;

protected:
	void InitSetCreateMessage(int mode);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint pt);
	void ExecZoom(REALRECT * rect);
};

