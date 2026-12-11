#pragma once
#include "createwire.h"
class WIRE_EXPORT CCreateSelectWire :	public CCreateWire
{
public:
	CCreateSelectWire(void);
	virtual ~CCreateSelectWire(void);

public:
	int m_ZoomCnt;

private:
	BOOL m_bSel;
	BOOL m_bIsDone;
	CPtrArray m_color;

public:

	virtual void OnMouseMove(UINT nFlags, CPoint point);
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual void OnLButtonDown(UINT nFlags, CPoint pt);
	virtual BOOL SetInput(UINT nChar,LPCTSTR str);
	virtual bool Escape(int mode=RT_ESC);
	void SelectZoom(UINT nFlags, CPoint point);
	bool SelectSingle(UINT nFlags, CPoint point);
	void SendMessageSelCount();
	BOOL IsFinishSelect(){return m_bIsDone;}
	void SetFinishSelect(BOOL rt);
	void SetZoonCnt(int cnt){m_ZoomCnt = cnt;}
};

