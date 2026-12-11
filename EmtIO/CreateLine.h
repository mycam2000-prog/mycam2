#pragma once
#include "CreateDraw.h"

class  EMTIO_EXPORT CCreateLine : public CCreateDraw
{
public:
	CCreateLine(void);
	CCreateLine(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateLine(void);

protected:
	CDPoint m_ptOrg;//,m_ptOldSnap;
//	BOOL m_bDrawSnap;

protected:
	void Add(UINT mode);
	void ProcessInput(int no,CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	void Initial();
	BOOL GetTangentPoint();

public:
	CPoint GetOrthoPoint(CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
//	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
};

///////////////////////////////////////////////////////////////
/////////  CCreateLineExt
////////////////////////////////////////////////////////////////
class  EMTIO_EXPORT CCreateLineExt :	public CCreateDraw
{
public:
	CCreateLineExt(void);
	~CCreateLineExt(void);
	CCreateLineExt(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode = -1);

protected:
	CDPoint m_pt2nd;
	int m_mode;
	double m_ang;
	BOOL m_bMiddleBt;
protected:
	void Add(CDraw * pAdd = NULL);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	bool Escape(int mode=RT_ESC);
	void Initial();
public:
	bool ReDraw(int mode);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawRuler(CDPoint pivot, BOOL reset = FALSE);
};

///////////////////////////////////////////////////////////////
/////////  CCreateLineAngle_Tan_St
////////////////////////////////////////////////////////////////
class  EMTIO_EXPORT CCreateLineAngle_Tan_St :	public CCreateDraw
{
public:
	CCreateLineAngle_Tan_St(void);
	~CCreateLineAngle_Tan_St(void);
	CCreateLineAngle_Tan_St(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);

protected:
	double m_ang,m_rad,m_angdeg;
	CLine m_line;
protected:
	void Add(CDPoint ptCen);
	void Initial();
public:
	double GetAngle(){return m_ang;}
	bool ReDraw(int mode);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
	bool Escape(int mode=RT_ESC);
};

///////////////////////////////////////////////////////////////
/////////  CCreateLineAngle_Tan
////////////////////////////////////////////////////////////////
class  EMTIO_EXPORT CCreateLineAngle_Tan :	public CCreateDraw
{
public:
	CCreateLineAngle_Tan(void);
	~CCreateLineAngle_Tan(void);
	CCreateLineAngle_Tan(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);

protected:
	double m_ang,m_angdeg;
protected:
	void Add(CDPoint ptCen,double rad);
	void Initial();
public:
	double GetAngle(){return m_ang;}
	bool ReDraw(int mode);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawRuler(CDPoint pivot, BOOL reset = FALSE);
	bool Escape(int mode=RT_ESC);
};

////////////////////////////////////////////////////////////
////  Point
///////////////////////////////////////////////////////////
#define MODE_ABS 0
#define MODE_INC 1
#define MODE_MID 2
#define MODE_PER 3
#define MODE_CIR 4

class  EMTIO_EXPORT CCreatePoint : public CCreateDraw
{
public:
	CCreatePoint(void);
	CCreatePoint(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode);
	~CCreatePoint(void);

protected:
	CString m_stDefault;
	double m_delta_x,m_delta_y;
	int m_mode;
	void Add(double x,double y);
	void ProcessInput(CDPoint pt,BOOL bKeyIn = FALSE);
	bool Escape(int mode=RT_ESC);
//	bool ReDraw(int mode);
	void Initial(int mode);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

