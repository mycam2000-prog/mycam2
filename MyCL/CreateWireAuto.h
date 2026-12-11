#pragma once
#include "CreateWireClose.h"

class CAutoCutDlg;
class WIRE_EXPORT CCreateWireAuto : public CCreateWireClose
{
public:
	CCreateWireAuto(void);
	virtual ~CCreateWireAuto(void);


public:
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void ProcessInput();
	void CircleCut(CDPoint pt,CDraw * pCir,CCl_Group * pGrp);
	bool ReDraw(int mode=0);
private:
	void Make_CL();
	CDrawLinkGroup m_grpAdd;
	int m_color,m_nCutType,m_cirtype,m_path;
	bool m_bColor;
	double m_lngmax,m_wdt,m_radmin,m_radmax;
};

