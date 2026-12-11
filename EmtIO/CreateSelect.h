#pragma once
#include "createdraw.h"
class EMTIO_EXPORT CCreateSelect :	public CCreateDraw
{
public:
	CCreateSelect(void);
	virtual ~CCreateSelect(void);

public:

protected:
	BOOL m_bSel;
	BOOL m_bIsDone;
	GLuint m_ngenList;
	double m_sel_rad;
	BOOL m_bsnap; 
public:

	virtual void OnMouseMove(UINT nFlags, CPoint point);
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual void OnLButtonDown(UINT nFlags, CPoint pt);
	virtual BOOL SetInput(UINT nChar,LPCTSTR str);
	void SetSnapModeTemp(BOOL rt);
	void SetSelect_Rad(double rad){m_sel_rad = rad;}
	double GetSelect_Rad(){return m_sel_rad;}
	void SelectZoom(UINT nFlags, CPoint point);
	void SelectZoomColor(UINT nFlags, CPoint point);
	bool SelectSingle(UINT nFlags, CPoint point);
	void SendMessageSelCount();
	BOOL IsFinishSelect(){return m_bIsDone;}
	void SetFinishSelect(BOOL rt);
	void SetZoonCnt(int cnt){m_ZoomCnt = cnt;}
	void AddColor(int col);
};

