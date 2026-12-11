//############################################################################

//  Author:	Sharjith Nair
//  Email:	sharjith_ssn@hotmail.com

// Program:	OpenGL, C++ MFC Surface Modeler Demo Application

//							Important Notice:

//	This Idea and the Application is Copyright(c) Sharjith Nair 2002, 2003.
//	You can freely use it as long as you credit me for it.

//	No guarantee/warranty is given on this app and I will not be responsible 
//	for any damage to you, your property or any other person from using it.
//	USE IT ON YOUR OWN RISK.

//	Thankyou
//	Sharjith Nair.

//#############################################################################

#if !defined(AFX_GLVIEW_H__859711F8_BE5E_4EFB_9EAB_84708FB5E343__INCLUDED_)
#define AFX_GLVIEW_H__859711F8_BE5E_4EFB_9EAB_84708FB5E343__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GLView.h : header file
//
#pragma warning(disable : 4244)
#pragma warning(disable : 4305)
#include "stdafx.h"
/*
#include "GLDisplayContext.h"
#include "GLObject.h"
#include "GLGrid.h"

#include "Point3D.h"
*/

#include "SnapCursor.h"  // MUST ADD FOR SNAPCURSOR

#include "GLCamera.h"
#include "../mydraw/GLTrihedron.h"

#include "../mydraw/drawlinkarray.h"
//#include "../emtio/CreateDraw.h"

#include <vector>

#define NUM_COLORS (sizeof(colorv) / sizeof(colorv[0]))
#define SCALE_PRINT 0.1
/////////////////////////////////////////////////////////////////////////////
// CGLView view

class CDrawLinkArray;
class CCreateWire;
class CCreateDraw;
class CGLView
{
public:
	enum GLProjectionType {GLORTHOGRAPHIC, GLPERSPECTIVE};
public:
	CGLView(CWnd* pWnd, CDrawLinkArray* aContext,PVIEW pview);
	~CGLView();

// Attributes
public:
	CPalette m_GLPalette;	// Logical Palette
	HPALETTE	m_hPalette,
	m_hPalette2;
	HGLRC m_hRC;			// Rendering Context
	HDC m_hDC;				// Device Context
	CPoint m_ptCurrentCursor,m_ptLastCursor;
private:
	UINT m_modeDraw;
	CPoint m_PrintCenterPoint;
	CStringArray m_strCmdList;
	PVIEW m_pView;
	HWND m_HwndMsgDlg,m_HwndView,m_hwndCommand;
	CWnd* m_pWnd;
	CDrawLinkArray* m_pDataArr;
	CGLCamera * myCamera;
	GLViewType myViewType;
	GLProjectionType myProjType;
	CCreateDraw * m_pCreateDraw;
	CCreateWire * m_pCreateWire;
	GLUtriangulatorObj * m_pTess;

	GLdouble nRange;
	GLdouble xRot;
	GLdouble yRot;
	GLdouble zRot;
	GLdouble xTrans;
	GLdouble yTrans;
	GLdouble zTrans;
	GLfloat m_bkRed;
	double m_bkGreen;
	GLfloat m_bkBlue;
	GLDisplayMode displayMode;
	bool m_antialias;

	bool m_lbutdown;
	bool m_mbutdown;
	bool m_rbutdown;

	CPoint m_lDownPnt;
	CPoint m_mDownPnt;
	CPoint m_rDownPnt;

	CGLTrihedron *myTrihedron;
//	CGLGrid* myGrid;

	// Color Indexes
	struct colorIndexState 
	{
		GLfloat amb[3];		/* ambient color / bottom of ramp */
		GLfloat diff[3];	/* diffuse color / middle of ramp */
		GLfloat spec[3];	/* specular color / top of ramp */
		GLfloat ratio;		/* ratio of diffuse to specular in ramp */
		GLint indexes[3];	/* where ramp was placed in palette */
	};

	colorIndexState colorv[3];

//	CCreateDraw * GetCreateDraw();
	CPoint m_ptPanBaseOrg,m_ptPanBase;
	BOOL m_bIsMyPrinting,m_bPrintWindow;
	GLuint m_ListFont;


protected:
	void CopyHard2USB();
	void SendMessageGL_VIEW(int mode,PVOID pVoid);
// 
public:
	void ExecCutSummary();
	void SetViewWnd(HWND hwnd){m_HwndView = hwnd;}
	void  SendMessageCommand(int mode,int n,PVOID pVoid);
	void  SetSnapMode();
	void SetOrthoMode();
	void LoadDirectCommand();
	void ProcessInputs(UINT nChar ,LPCTSTR str);
	void OnKeyDown(UINT nChar);
	bool DirectCommand(CString cmd);
	bool DirectCommandZoom(CString cmd);
	CCreateDraw * GetCreateDraw(){return m_pCreateDraw;}
	CCreateWire * GetCreateWire(){return m_pCreateWire;}
	void SetCreateDraw(CCreateDraw * pCCreateDraw){m_pCreateDraw = pCCreateDraw;}
	void SetCreateWire(CCreateWire * pCCreateWire){m_pCreateWire = pCCreateWire;}
	void TraceGoto(void* pEle);
	CDrawLinkArray * GetDrawLinkArray() {return m_pDataArr;}
	HWND GetMessageWnd(){return m_HwndMsgDlg;}
	void SetMessageWnd(HWND hwnd){m_HwndMsgDlg = hwnd;}
	void BeginSetPrint(BOOL mode);
	void SetPrintPaperSize(double px,double py,double scale);
	void ResetPrintPaperSize(double x1,double y1,double x2,double y2);
	void EndSetPrint(){m_bIsMyPrinting = m_bPrintWindow = FALSE;}
//  void CursorShapeRect(CPoint point, BOOL bIsFirst = FALSE);
	void Undo();
	void Redo();
	bool SetLayer(int lay);
	void ZoomExtend();
	void SetZoomFlag(bool bz);
	void CreateEntities(UINT nID);
	void ToolIni_Hide(UINT nID);
	void ToolMisc(UINT nID);
	bool ToolSnapHotKey(UINT nID);
	void ToolSnap(UINT nID);
	void ToolItemMask(UINT nID);
	void ToolMode(UINT nID);
	void ToolSelect(UINT nID);
	void ToolEdit(UINT nID);
	void ToolTrim(UINT nID);
	void ToolDim(UINT nID);
	void ToolWire(UINT nID);
	void ToolTrace(UINT nID);
	void ToolWireEdit(UINT nID);
	void ToolWireInsert(UINT nID);
	void ToolWireModify(UINT nID);
///////////////////////

//	void BuildFont();
	void DrawTryAngle();
	void ClipCopy(CPtrList * pClipBoard);
	void ClipPaste(CPtrList * pClipBoard);

	void DrawRuler(CPoint point,bool bReset=false);
	void DrawRulerCurrent(bool bReset=false);
	void DrawScaleRect(CDPoint pivot,CDPoint tail,BOOL reset = FALSE);
	void DrawPrintRect(CPoint point,bool bReset=false);
	void RemoveRuler();
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnLButtonUp(UINT nFlags, CPoint point);
	void OnMButtonDown(UINT nFlags, CPoint point);
	void OnMButtonUp(UINT nFlags, CPoint point);
	void OnRButtonUp(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDblClk(UINT nFlags, CPoint point);

	CDPoint m_pt1st,m_pt2nd;
	CPoint DownPoint;
	bool ZoomON;
	bool PanON;
	bool RotON;

	bool gridOn;
	int m_noCreateno;
	REALRECT m_prtSize;
	bool m_bIsRuler,m_bWheelDown,m_bZoom,m_bZoomFirst,m_bPan;


// Operations
public:


	void InitGL();
	int InitGLTess();
	BOOL EnableRC(HDC m_hDC, HGLRC m_hRC, BOOL bEnable);
	void RenderScene(GLenum mode);
	void InitializePalette(void);

	void OnZoomIn(CPoint pt,bool in = true);
	void ZoomView(CPoint, CPoint);
	void PanView(CPoint, CPoint);
	void MoveView(CPoint, CPoint);
	void RotateView(CPoint, CPoint);
	void RotateView_Z(CPoint dPoint, CPoint mPoint);
	void RotateViewStep(int dx, int dy);
	void TraceStep();

	void StopZooming(){ ZoomON = false; }
	void StopPanning(){ PanON = false; }
	void StopRotation(){ RotON = false; }

	void TopView();
	void BottomView();
	void FrontView();
	void BackView();
	void LeftView();
	void RightView();
	void AxonView();

	GLViewType GetViewType() const { return myViewType; }

	void SetProjectionType(const GLProjectionType& aType);
	GLProjectionType GetProjectionType() const { return myProjType; }

	void RemoveCreateDraw();
	void RemoveCreateWire();


	void FitAll();
	void ZoomWindow(CDPoint pt1,CDPoint pt2);
	void ResetView();

	void PointToScreen(const CDPoint& P, int& x, int& y);
	void ScreenToPoint(const int& x, const int& y, CDPoint&  P);
	void FitView();
	void Fit3d(CRect zcRect);

	void SetBackgroundColor(GLfloat, GLfloat, GLfloat);
	void GetBackgroundColor(GLfloat&, GLfloat&, GLfloat&);
	void SetDisplayMode(const GLDisplayMode& aMode);

	void SetAntiAliasing(const bool& mode);

	void SetGridOn(const bool& mode);
//	void SetGridPara(const CPlane& plane, const double& size, const double& step);

	void Select(const int& x, const int& y);
	void MultiSelect(const int& x, const int& y);
	void SweepSelect(const CRect& swRect);

	int  ProcessSelection(const int& x, const int& y, const int& sensitivity = 5);
	int  ProcessSweepSelection(const CRect& rect, unsigned long int* id);

	void OnPrintMove(CPoint point);
	void PrintRect(CDC * pDC,CPoint point,BOOL bFlags,CPoint * ptLastCursor);
	void RemovePrintRect(BOOL bIsRuler, CDC * pDC,CPoint* ptLastCursor);


	virtual void Draw(UINT nFlags = 0);
	void ReSize(int cx, int cy);
	void Refresh();

	BOOL QueryNewPalette();
	void PaletteChanged();

private:
    // Zoom Previous 스택
    struct ZoomState {
        CDPoint center;
        double  scale;
    };
    std::vector<ZoomState> m_zoomStack;  // zoom 이력
    static const int MAX_ZOOM_STACK = 20; // 최대 저장 개수
    
public:
  void ZoomPrevious();  // 추가
  void PushZoomState(); // 추가
	void SetZoomCenterPoint(CDPoint ptcen,double scale);
	CDPoint GetZoomCenterPoint();
	double GetZoomScale();

};


#endif // !defined(AFX_GLVIEW_H__859711F8_BE5E_4EFB_9EAB_84708FB5E343__INCLUDED_)
