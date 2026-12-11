#pragma once
#include "createclgroup_wire.h"
class WIRE_EXPORT CCreateWireTrace : public CCreateCLGroup_Wire
{
public:
	CCreateWireTrace(void);
	~CCreateWireTrace(void);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
//	void OnLButtonDblClk(UINT nFlags, CPoint point);
	bool ReDraw(int mode=0);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void ResetCondition();
private:
	void DrawTrace();
	CCl_Ele * m_pEleLast;
	BOOL m_bAppend,m_bAddTail;

protected:
	CDPoint m_ptLast;
	CCl_Ele * m_pClAdd;
	CCl_Group * m_pGroup;
	CString m_inwFileName,m_nameTitle,m_stLand,m_stClearance,m_szComment;
	int m_noMach,m_noMatrial,m_noThick;
	double m_dHt_PD,m_Ht_Z1,m_Ht_Z2,m_Ht_Z5;
};

