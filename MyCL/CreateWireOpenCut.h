#pragma once
#include "createclgroup_wire.h"

class WIRE_EXPORT CCreateWireOpenCut : 	public CCreateCLGroup_Wire
{
public:
	CCreateWireOpenCut(void);
	CCreateWireOpenCut(int type);
	virtual ~CCreateWireOpenCut(void);

protected:
	bool m_b1stpt;
	double m_z1,m_z2,m_z5,m_htPd;
public:
	void InitSetCreateMessage();
	int SetDiaCompensation(CDPoint ptBase,CDraw * pDraw1st);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	BOOL LoadParameter();
	int MakeClGroup(CDPoint * pts,CDPoint * pte);

	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
};

