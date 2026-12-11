#pragma once
#include "ToolModify.h"
class WIRE_EXPORT CRapid2Line :	public CToolModify
{
public:
	CRapid2Line(void);
	virtual ~CRapid2Line(void);
protected:
	BOOL m_bSel;
	CClLinkList * m_pList;
	CCl_Group * m_pGrp;
	CCl_Ele m_ele;
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	bool LoadDlg();
};

