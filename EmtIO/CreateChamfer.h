#pragma once
class CCreateDraw;

class EMTIO_EXPORT CCreateChamfer :	public CCreateDraw
{
public:
	CCreateChamfer(void);
	CCreateChamfer(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCreateChamfer(void);

protected:
	BOOL m_bTrim;
	double m_offlng,m_offlng2;
	int m_modeOffset;

	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void ChamferL2L(CDraw * p1st,CDPoint pt1st,CDraw * p2nd,CDPoint pt2nd);
	void Add();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	void Initial();

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
};
