#pragma once
#include "ToolModify.h"
class WIRE_EXPORT CChangePropertyRapid : public CToolModify
{
public:
	CChangePropertyRapid(void);
	virtual ~CChangePropertyRapid(void);
protected:
	CCl_Group * m_pGroup;
	BOOL m_bFirst;
	int m_nGCode,m_nBreak,m_nPauseCode;
	CString m_szMisc;
protected:
	void InitSetCreateMessage();
	void ChangeProperty();
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
//	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

