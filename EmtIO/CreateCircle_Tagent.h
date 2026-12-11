#pragma once
#include "createarc.h"
#include <vector>

class EMTIO_EXPORT CCreateCircle_Tagent : public CCreateArc_TanTanRad
{
public:
	CCreateCircle_Tagent(void);
	CCreateCircle_Tagent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateCircle_Tagent(void);


protected:
	double m_rad;
	std::vector<CDPoint> centers;

	void Initial();
	void Add();
	int m_ii,m_iMax;
public:
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void DrawTemp(BOOL reset = FALSE);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	void OnRButtonDown(UINT nFlags, CPoint point);
/*	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	*/
};

class EMTIO_EXPORT CCreateArc_Tagent : public CCreateCircle_Tagent
{
public:
	CCreateArc_Tagent(void);
	CCreateArc_Tagent(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateArc_Tagent(void);

	std::vector<ARC_CEN_2A> m_centers;

	void DrawTemp(BOOL reset = FALSE);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	bool ReDraw(int mode=0);
	void Add();
	void GetAngleTan_Tan(double rad,CDPoint ptc1,CDraw * p2nd,std::vector<CDPoint>& centers);
	bool Escape(int mode=RT_ESC);

};