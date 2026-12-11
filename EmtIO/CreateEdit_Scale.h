#pragma once
#include "createselect.h"

class EMTIO_EXPORT CCreateEdit_Scale :	public CCreateSelect
{
public:
	CCreateEdit_Scale(void);
	CCreateEdit_Scale(int mode,bool bSave);
	CCreateEdit_Scale(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave);
	virtual ~CCreateEdit_Scale(void);

protected:
	CDPoint m_ptOld,m_ptCen;
	bool m_bCtrl,m_bCtrl_1st,m_bSave;
	CDraw * m_pLast;

public:
	void InitialScale();
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessScale(bool bSave);
	void DoScale(bool bSave);
	void DrawOriginSelect(UINT nFlags, CDPoint point);
	void DrawTemp(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point, BOOL reset = FALSE);
	void DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};
