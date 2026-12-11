#pragma once
#include "createdraw.h"
#define MODE_TEXT_MODEFY 0
#define MODE_TEXT_CREATE 1
class  EMTIO_EXPORT CCreateText :	public CCreateDraw
{
public:
	CCreateText(void);
	CCreateText(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView,int mode=MODE_TEXT_CREATE);
	~CCreateText(void);

private:
	CPoint m_ptMouse;
	double m_height,m_ang;
	wchar_t m_angch[SIZE_MAX_CHAR];
	bool m_bFirst;
	int m_mode,m_Align;
public:
	void LoadDlg();
	void Add(LPCTSTR str);
	void Initial();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);

	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
};

