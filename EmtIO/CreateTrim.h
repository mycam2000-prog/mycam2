#pragma once
#include "createdraw.h"
class EMTIO_EXPORT CCreateTrim :	public CCreateDraw
{
public:
	CCreateTrim(void);
	CCreateTrim(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode=TRIM_ONE);
	virtual ~CCreateTrim(void);

protected:
	CDPoint ptTrim;

public:
	void SetMessageNo(int mode);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void ProcessInput(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn,BOOL Rbtn = FALSE);
	bool Escape(int mode=RT_ESC);
	void SetType(int type);
	int GetType(){return m_mode;}
	bool ProcessTrimJoin(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn);
	void ProcessTrimOne(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn);
	void ProcessTrimTwo(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn);
	void ProcessTrimInRemain(UINT nFlags,CDPoint pt,CDraw * pTrim,BOOL bKeyIn);
	void ProcessTrimCopy(UINT nFlags,CDPoint pt,CDraw * pDraw,BOOL bKeyIn);
	BOOL SplitArc(double ba1, double ba2, double ta1, double ta2, double pa1);

};
//////////////////////////////////////////////////////////
//// Extend
////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateExtend :	public CCreateDraw
{
public:
	CCreateExtend(void);
	CCreateExtend(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCreateExtend(void);

protected:
	CDPoint ptTrim;
	int m_modeExt;
	double m_lng;
public:
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void ProcessInput(CDPoint pt,CDraw * pSel,BOOL bKeyIn);
	bool Escape(int mode=RT_ESC);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

//////////////////////////////////////////////////////////
//// Arc2Circle
////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateArc2Circle :	public CCreateDraw
{
public:
	CCreateArc2Circle(void);
	CCreateArc2Circle(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCreateArc2Circle(void);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	bool Escape(int mode=RT_ESC);
};

//////////////////////////////////////////////////////////
//// Arc2Circle
////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateSpline2Arc :	public CCreateDraw
{
public:
	CCreateSpline2Arc(void);
	CCreateSpline2Arc(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCreateSpline2Arc(void);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	bool Escape(int mode=RT_ESC);
};

////////////////////////////////////////////////////////////
//  요소를 자릅니다
/////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateBreak :	public CCreateDraw
{
public:
	CCreateBreak(void);
	CCreateBreak(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CCreateBreak(void);
	enum{BREAK_DETAIL,BREAK_BOTH};
protected:
	CDPoint ptTrim;

public:
	void Exec(CDraw * pOrigin,CDPoint ptPick);
	void SetMessageNo();
	void OnLButtonDown(UINT nFlags, CPoint point);
	bool Escape(int mode=RT_ESC);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnMouseMove(UINT nFlags, CPoint point);
};

