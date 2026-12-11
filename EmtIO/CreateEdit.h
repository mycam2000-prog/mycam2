#pragma once
#include "createdraw.h"
enum EDIT_TYPE {_FILLET,_OFFSET,_CHAMFER};

class EMTIO_EXPORT CCreateEdit :	public CCreateDraw
{
public:
	CCreateEdit(void);
	CCreateEdit(CView * pMainView,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateEdit(void);

protected:
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	double m_offlng,m_offlng2;
	CDraw * m_pEle1st, * m_pEle2nd;
	CDPoint m_pt2nd,m_ptCen;
	BOOL m_bTrim;
	CDrawLinkProperty * m_pUndo;
	int m_modeOffset;
	void Add();
	void FilletL2L();
	void FilletC2C();
	void FilletL2C();
	void ChamferL2L();

	void CalcuAngle(double & angStart,double &angEnd);
public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void SetInput(CString str);
	void SetMode(int i);
	bool Escape();
};

