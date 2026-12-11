#pragma once
#include "createdraw.h"

class EMTIO_EXPORT CCreateBlock:	public CCreateDraw
{
public:
	CCreateBlock(void);
	CCreateBlock(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	virtual ~CCreateBlock(void);

protected:
	CString m_name;
	void LoadDlg();
	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void InitSetCreateMessage();
};

//////////////////////////////////////////////////////////////////
// 블록을 삽입한다
/////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCreateBlockInsert :	public CCreateDraw
{
public:
	CCreateBlockInsert(void);
	CCreateBlockInsert(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateBlockInsert(void);

protected:
	bool m_bOk;
	CDrawLinkProperty * m_pBlock;
	double m_mx,m_my,m_mz,m_xScale,m_yScale,m_zScale,m_Rotate;

	void ProcessInput(CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	void LoadDlg();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
};