#pragma once
#include "createeditarray.h"
#include "createselect.h"
class EMTIO_EXPORT CCreateEdit_Copy :	public CCreateSelect
{
public:
	CCreateEdit_Copy(void);
	CCreateEdit_Copy(int mode,bool bSave);
	CCreateEdit_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave);
	virtual ~CCreateEdit_Copy(void);

protected:
	CDPoint m_ptOld,m_ptCen;
	double m_dRotate;
	bool m_bCtrl,m_bCtrl_1st,m_bSave;
	CDraw * m_pLast;

public:
	void InitialCopy();
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
//	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);

	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
	void ProcessCopy(UINT nFlags,CDPoint pt,BOOL bKeyIn);
	void DoCopy(bool bSave);
	void DrawOriginSelect(UINT nFlags, CDPoint point);
	void DrawTemp(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point, BOOL reset = FALSE);
	void DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawSpecialElement(CPoint pt);
};

class EMTIO_EXPORT CCreateEdit_Rotate :	public CCreateSelect
{
public:
	CCreateEdit_Rotate(void);
	CCreateEdit_Rotate(int mode,bool bSave);
	CCreateEdit_Rotate(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave);
	virtual ~CCreateEdit_Rotate(void);

protected:
	CDPoint m_ptOld,m_ptCen;
	double m_dRotate;
	bool m_bCtrl,m_bCtrl_1st,m_bSave;
	CDraw * m_pLast;

public:
	void InitialRotate();
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessRotate(bool bSave);
	void DoRotate(bool bSave);
	void DrawOriginSelect(UINT nFlags, CDPoint point);
	void DrawTemp(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point, BOOL reset = FALSE);
	void DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawSpecialElement(CPoint pt);
};

class EMTIO_EXPORT CCalculateLength :	public CCreateSelect
{
public:
	CCalculateLength(void);
	CCalculateLength(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCalculateLength(void);

protected:
	CDraw * m_pLast;
public:
	void InitialCopy();
	void Calculate();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
};

//////////////////////////////////////////////////////
// 치수 업데이트
//////////////////////////////////////////////////////
class EMTIO_EXPORT CDimAUpdate :	public CCreateSelect
{
public:
	CDimAUpdate(void);
	CDimAUpdate(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CDimAUpdate(void);

public:
	void Initial();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	BOOL DoUpdate(CPtrList * pList,double ht);
protected:
	double m_dscale;

};
