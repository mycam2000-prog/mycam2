#pragma once

#include "SnapCursor.h"  // MUST ADD FOR SNAPCURSOR

#include "..\MyDraw\DrawLinkArray.h"
#include "..\EmtIO\CreateDraw.h"


//#include "..\mydraw\Undo.h"
//#include "..\Mydraw\line.h"

#define NO_ZOOM_WINDOW WM_APP+901

class CMyView    //: public CView
{
public:
	CMyView(void);
	CMyView(CWnd* pWnd,CDrawLinkArray * pDArray,PVIEW pView);
	virtual ~CMyView(void);

public:
	CPoint m_ptLastCursor,m_ptCurrentCursor,m_ptPreviouPoint;
//	DECLARE_MESSAGE_MAP()
public:
	void OnMButtonUp(UINT nFlags, CPoint point);
	void OnRButtonUp(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMButtonDown(UINT nFlags, CPoint point);
	void SetMessageDlgWnd(HWND hwnd);
	HWND GetMessageDlgWnd(){return m_HwndMsgDlg;}
	void ReSize(int cx, int cy);
	void SetZoomFlag(bool bz);
	void DrawRuler(UINT nFlags, CPoint point);
	void RemoveRuler();
	void OnDraw();
	void CreateEntities(UINT nID);
	void ToolMisc(UINT nID);
	void ToolSnap(UINT nID);
	void ToolEdit(UINT nID);
	void ToolTrim(UINT nID);
	void ToolWire(UINT nID);
	void ProcessInputs(int mode ,LPCTSTR str);
	void DirectCommand(CString cmd);
  void CursorShapeRect(CPoint point, BOOL bIsFirst = FALSE);
	void DrawScaleRect(CPoint point,BOOL reset = TRUE);
	BOOL OnIdle();
private:
//  CSnapCursor m_SnapCursor; // MUST ADD FOR SNAPCURSOR
	CWnd* m_pWnd;
	CDrawLinkArray * m_pDataArr;
	PVIEW m_pView;
	HWND m_HwndMsgDlg;
	CCreateDraw * m_pCreateDraw;
	bool m_bIsRuler,m_bWheelDown,m_bZoom,m_bZoomFirst;
	int m_noCreateno,m_noSnap;
};

