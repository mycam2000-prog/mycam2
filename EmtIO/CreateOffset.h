#pragma once
#include "createdraw.h"
#define TYPE_CORNER_ARC 0
#define TYPE_CORNER_SHARP 1
class EMTIO_EXPORT CCreateOffset :	public CCreateDraw
{
public:
	CCreateOffset(void);
	CCreateOffset(CWnd * pMainWnd,CDrawLinkArray * pArr);
	~CCreateOffset(void);

protected:
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	double m_offlng,m_dirAng;
	CDPoint m_pt2nd,m_ptCen;
	bool m_bAbs;
	int m_modeOffset;
	void Add();
	void FilletL2L();
	void FilletC2C();
	void FilletL2C();

	void CalcuAngle(double & angStart,double &angEnd);
public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};

//////////////////////////////////////////////////////////////////////
//
///////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateOffsetPoly :	public CCreateDraw
{
public:
	CCreateOffsetPoly(void);
	CCreateOffsetPoly(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode = TYPE_CORNER_ARC);
	~CCreateOffsetPoly(void);

protected:
	double m_offlng,m_dirAng;
	CDPoint m_pt2nd,m_ptCen;
	bool m_bAbs;
	int m_modeCorner;
	double m_dEscapeRadius;
	CPtrList m_list;

	void CalcuAngle(double & angStart,double &angEnd);

public:
	void ConvertPoly(CDPoint pt,double rad = 0);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
};
