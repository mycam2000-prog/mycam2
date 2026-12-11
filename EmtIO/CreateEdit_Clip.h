#pragma once
#include "createeditarray.h"
class EMTIO_EXPORT CCreate_Clip_Copy :	public CCreateSelect
{
public:
	CCreate_Clip_Copy(void);
	CCreate_Clip_Copy(int mode,bool bSave);
//	CCreate_Clip_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave);
	CCreate_Clip_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr,CPtrList * pClipBoard);
	virtual ~CCreate_Clip_Copy(void);

protected:
	CDPoint m_ptOld,m_ptCen;
	double m_dRotate;
	bool m_bCtrl,m_bCtrl_1st,m_bSave;
	CDraw * m_pLast;
	GLuint m_ngenList;
	CPtrList * m_pClipList;
public:
	void InitialCopy();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void DoCopy(CDPoint ptCen);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

///////////////////////////////////////////////////////////////////
///// Paste
//////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreate_Clip_Paste :	public CCreateDraw
{
public:
	CCreate_Clip_Paste(void);
	CCreate_Clip_Paste(int mode,bool bSave);
//	CCreate_Clip_Paste(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave);
	CCreate_Clip_Paste(CWnd * pMainWnd,CDrawLinkArray * pArr,CPtrList * pClipBoard);
	virtual ~CCreate_Clip_Paste(void);

protected:
	CDPoint m_ptOld,m_ptCen;
	double m_dRotate;
	bool m_bCtrl,m_bCtrl_1st;
	CDraw * m_pLast;
	GLuint m_ngenList;
	CPtrList * m_pClipList;
	REALRECT m_rect;
	bool m_bfirst;
public:
	void InitialCopy();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void DoCopy(CDPoint pt);
	void DrawRuler(CDPoint pivot, BOOL reset = FALSE);
	void Drawrect(COLORREF rgbcolor, double mx, double my);
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);

	REALRECT GetRect();
	BOOL SetInput(UINT nChar,LPCTSTR str);
};
