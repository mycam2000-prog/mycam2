#pragma once
#include "createeditarray.h"
class EMTIO_EXPORT CCreateEdit_Copy :	public CCreateEditArray
{
public:
	CCreateEdit_Copy(void);
	CCreateEdit_Copy(int mode,bool bSave);
	CCreateEdit_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave);
	virtual ~CCreateEdit_Copy(void);

protected:
	CDPoint m_ptOld,m_ptCen;
	double m_dRotate;
	bool m_bCtrl,m_bCtrl_1st;
	CDraw * m_pLast;
	GLuint m_ngenList;

public:
	void InitialCopy();
	bool Escape(int mode=RT_ESC);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessCopy(UINT nFlags,CDPoint pt,BOOL bKeyIn);
	void DoCopy(int mode,bool bSave);
	void DrawOriginSelect(UINT nFlags, CDPoint point);
	void DrawTemp(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point, BOOL reset = FALSE);
	void DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point);
	void SetInput(CString str);
	void DrawSpecialElement(CPoint pt);
};

class EMTIO_EXPORT CCalculateLength :	public CCreateEditArray
{
public:
	CCalculateLength(void);
	CCalculateLength(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCalculateLength(void);

protected:
	CDraw * m_pLast;
public:
	void InitialCopy();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
};

