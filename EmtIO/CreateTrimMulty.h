#pragma once
#include "createselect.h"
class EMTIO_EXPORT CCreateTrimMulty :	public CCreateSelect
{
public:
	CCreateTrimMulty(void);
	CCreateTrimMulty(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode=TRIM_ONE);
	virtual ~CCreateTrimMulty(void);
protected:
	CDPoint ptTrim;
	CPtrList	m_ArrTrim;
	BOOL m_bAll;

	void SetMessageNo(int mode);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessInput(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn,BOOL Rbtn = FALSE);
	void ProcessInput_Zoom(CDPoint pt1,CDPoint pt2);
	bool SelectEntity(UINT nFlags, CPoint point,CPtrList * pList);
	void SelectZoomEntity(UINT nFlags, CPoint point,CPtrList * pList);
	bool Escape(int mode=RT_ESC);
	void SetType(int type);
	int GetType(){return m_mode;}
	CDraw * ProcessTrimOutMulti(CDrawLinkProperty * pUndo,CDPoint pt,CDraw * pTrim,BOOL bKeyIn);
	CDraw * ProcessTrimInMulti(CDrawLinkProperty * pUndo,CDPoint pt,CDraw * pTrim,BOOL bKeyIn);
	BOOL SplitArc(double ba1, double ba2, double ta1, double ta2, double pa1);
	BOOL TrimNear(CPtrList* pArrBnd,CDraw * pTrim, CDPoint pt,BOOL& bInt1st,BOOL& bInt2nd,CDPoint& pt1st,CDPoint& pt2nd);
	BOOL SetInput(UINT nChar,LPCTSTR str);

};

class EMTIO_EXPORT CCreateExtendMulty :	public CCreateSelect
{
public:
	CCreateExtendMulty(void);
	CCreateExtendMulty(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCreateExtendMulty(void);
protected:
	CDPoint ptTrim;
	CPtrList	m_ArrTrim;
	BOOL m_bAll;

	void SetMessageNo();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessInput(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn,BOOL Rbtn = FALSE);
	void ProcessInput_Zoom(CDPoint pt1,CDPoint pt2);
	bool SelectEntity(UINT nFlags, CPoint point,CPtrList * pList);
	void SelectZoomEntity(UINT nFlags, CPoint point,CPtrList * pList);
	bool Escape(int mode=RT_ESC);
	int GetType(){return m_mode;}
	CDraw * ProcessExtendMulti(CDrawLinkProperty * pUndo,CDPoint pt,CDraw * pTrim,BOOL bKeyIn);
	BOOL ExtendNear(CPtrList* pArrBnd,CDraw * pTrim, CDPoint pt,BOOL& bInt1st,CDPoint& pt1st);
	BOOL SetInput(UINT nChar,LPCTSTR str);

};

