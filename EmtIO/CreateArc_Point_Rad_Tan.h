#pragma once
#include "createarc.h"
enum ARC_TYPE_TAN{ARC_PTAN_R,ARC_2PR_TAN,ARC_2PR};

class EMTIO_EXPORT CCreateArc_Point_Rad_Tan :	public CCreateArc_TanTanRad
{
public:
	CCreateArc_Point_Rad_Tan(void);
	CCreateArc_Point_Rad_Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int type);
	~CCreateArc_Point_Rad_Tan(void);
protected:

public:
	int Calculate_Tangent_CC(CDraw * p1st,CDraw * p2nd,double rad);
	CDPoint GetCenterPoint(CDPoint ptNear);
	void Initial(BOOL bAll);
	void Add();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawTemp(BOOL reset = FALSE);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
};

