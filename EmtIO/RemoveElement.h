#pragma once
#include "createdraw.h"
class EMTIO_EXPORT CRemoveElement :	public CCreateDraw
{
public:
	CRemoveElement(void);
	CRemoveElement(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode=MISC_DEL);
	virtual ~CRemoveElement(void);

protected:
	CDraw * m_pDraw2nd;
	int m_ZoomCnt;
	BOOL m_bSel;
public:

 //static void CallbackFunc(LPSTR lpszText, LPVOID lpData)
//            { TRACE("%s", lpszText); }
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	CDrawLinkProperty * Chain(int type,CDraw * pDraw1st,CDPoint pt1st,CDraw * pDraw2nd,CDPoint pt2nd);
	void ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL Rbtn = FALSE);
	void ProcessDel(UINT nFlags,CDPoint pt,BOOL bKeyIn);
	void ProcessOpen(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL bRbt = FALSE);
	void ProcessClearAll();
	void DoDel();
	void DoExplode();
	void SetInput(CString str);
	void SetType(int type);
	void ClConvert(CDrawLinkProperty * pCl);
	void SaveNC(CString stfile);
};

//////////////////////////////////////////////////////////////////
////////   작업 영역을 설정한다
//////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CSetWorkArea :	public CCreateDraw
{
public:
	CSetWorkArea(void);
	CSetWorkArea(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CSetWorkArea(void);

protected:
	CDraw * m_pDraw2nd;
	int m_ZoomCnt;
	BOOL m_bSel;
public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn);
	void SetInput(CString str);
};


