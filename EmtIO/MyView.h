#pragma once

#include "SnapCursor.h"  // MUST ADD FOR SNAPCURSOR

#include "..\MyDraw\DrawLinkArray.h"
#include "CreateDraw.h"
#include "memorydc.h"

#include "global.h"

//#include "..\mydraw\Undo.h"
//#include "..\Mydraw\line.h"

#define NO_ZOOM_WINDOW WM_APP+901
#define SCALE_PRINT 0.1

typedef void (*MYCALLBACKFUNC) (LPSTR, int ,LPVOID);

class EMTIO_EXPORT CMyView : public CView
{
public:
	CMyView(void);
	CMyView(CWnd* pWnd,CDrawLinkArray * pDArray,PVIEW pView);
	virtual ~CMyView(void);

public:
	REALRECT m_prtSize;
	DECLARE_MESSAGE_MAP()

  MYCALLBACKFUNC m_pCallbackFunc;

  LPVOID m_pCallbackParam;

  void SetCallback(MYCALLBACKFUNC pCallbackFunc, LPVOID lpParam)
	{ 
		m_pCallbackFunc = pCallbackFunc; 
		m_pCallbackParam = lpParam;
	}

  void fun1(){ m_pCallbackFunc("클래스 A에서 호출이다", 0,m_pCallbackParam); }


//	CMemoryDC m_OrgDC;

	CDC * m_pOrgDC,* m_pDCCurrent;
	CBitmap * m_pbitmap,* m_poldBitmap;
	CRect m_image_rect;
	CWinThread* m_pTransferThread,* m_pThreadBmp;
	HANDLE m_hTransferAbortEvent;

public:
	virtual void DoDataExchange(CDataExchange* pDX);
	void BeginSetPrint(BOOL mode ){m_bPrintWindow = mode;m_bIsMyPrinting = TRUE;}
	void EndSetPrint(){m_bIsMyPrinting = m_bPrintWindow = FALSE;}
	void RemoveCreateDraw();
	void ZoomExtend();
	void BitMapCopy( BITMAP *nDest, BITMAP *nSrc, int nStartX, int nStartY, int nWidth, int nHeight );
	CDC * GetDC_BackGround(){return m_pOrgDC;}
	CCreateDraw * GetCreateDraw(){return g_pCreateDraw;}
	void OnMButtonUp(UINT nFlags, CPoint point);
	void OnRButtonUp(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMButtonDown(UINT nFlags, CPoint point);
	void DrawRuler(UINT nFlags, CPoint point);
	void RemoveRuler();
	void ThreadCreateBipmap(CDC* pDC);
	static UINT ThreadFunction(LPVOID pParam);
	static UINT ThreadMake_BMP(LPVOID pParam);
	void ReSize(int cx, int cy);
	void SetZoomFlag(bool bz);
	void OnDraw(CDC* pDC);
	void CreateEntities(UINT nID);
	void ToolMisc(UINT nID);
	void ToolSnap(UINT nID);
	void ToolSelect(UINT nID);
	void ToolEdit(UINT nID);
	void ToolTrim(UINT nID);
	void ToolWire(UINT nID);
	void ToolWireEdit(UINT nID);
	void ToolWireInsert(UINT nID);
	void ToolWireModify(UINT nID);
	void ProcessInputs(int mode ,LPCTSTR str);
	void DirectCommand(CString cmd);
  void CursorShapeRect(CPoint point, BOOL bIsFirst = FALSE);
	void DrawScaleRect(CPoint point,BOOL reset = TRUE);
	void RestoreBackground_BMP(CDC* pDC);
	CDrawLinkArray * GetData(){return m_pDataArr;}
	BOOL OnIdle();

private:
//  CSnapCursor m_SnapCursor; // MUST ADD FOR SNAPCURSOR
	afx_msg void OnMessageInfo(WPARAM wParam, LPARAM lParam);
	BOOL m_bIsMyPrinting,m_bPrintWindow;
	bool m_bResultDraw;

	CWnd* m_pWnd;
	CDrawLinkArray * m_pDataArr;
	PVIEW m_pView;
	HWND m_HwndMsgDlg;
	bool m_bIsRuler,m_bWheelDown,m_bZoom,m_bZoomFirst,m_bPan;
	int m_noCreateno,m_noSnap;
	CPoint m_ptCurrentCursor,m_ptLastCursor,m_ptPreviouPoint;
	CPoint m_PrintCenterPoint,m_ptPanBase,m_ptPanBaseOld,m_ptPanBaseOrg;

	void OnPrintMove(CPoint point);
	void PrintRect(CDC * pDC,CPoint point,BOOL bFlags,CPoint * ptLastCursor);
	void RemovePrintRect(BOOL bIsRuler, CDC * pDC,CPoint* ptLastCursor);
	void DrawPrintRect(CPoint point,CDC * pDC);


public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};

