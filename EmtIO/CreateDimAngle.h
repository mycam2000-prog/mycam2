#pragma once
#include "createdim.h"
//////////////////////////////////////////////////////
// °¢µµ
//////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateDimAngle :	public CCreateDim
{
public:
	CCreateDimAngle(void);
	CCreateDimAngle(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateDimAngle(void);

public:
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	void DrawRuler(CPoint tail, BOOL reset = FALSE);
	BOOL GetAngle();
	void AddAngle();
	BOOL GetLeadPont(BOOL bStart,double lngExt,CDPoint * ptBase,CDPoint &p1,CDPoint &p2);
	void CreateLeadPoint(CDrawLinkProperty * pGroup,CDraw * pEle,double lngExt,CDPoint pt1);
	void CreateLeadElement(CDrawLinkProperty * pGroup,double lngExt,CArc * pArc);
protected:
	double m_arr[4],m_bang[4];
	CArc m_arc1,m_arc2;
	CDraw * m_pText;
	double m_ang1st,m_ang2nd,m_ang,m_DimAngle,m_lngTxt;
	void Add(CDPoint pt);
	bool m_bIsInside;
	short m_nQuadrant;
};

