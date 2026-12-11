#ifndef __CCreateDraw__
#define __CCreateDraw__

#define TOL 1.e-5
#include "stdafx.h"
#include "global.h"
#include "..\mypoint\pointdef.h"
#include "..\mydraw\draw.h"
#include "..\mydraw\drawlinkarray.h"
#include "..\mydraw\undo.h"

#include "..\Interface\VC\messagedef.h"

#include "../mydraw/GlobalSet_Draw.h"

#define BAR_SNAP 1
#define BAR_SELECT 2

#define RULER_ON 0
#define RULER_OFF 1
#define EMT_REDRAW 2
#define EMT_ZOOM_EXT 3
#define EMT_ZOOM_WINDOW_RECT 4
#define EMT_ZOOM_WINDOW_CEN 5
#define EMT_DONE_BREAK 6  // createdraw삭제
#define SAVE_DONE 7
#define SEND_COMMAND 8
#define RE_COMMAND 9
#define BOOL_RULER_ON 10

#define SEL_MODE_NONE -1
#define SEL_MODE_INT -2
#define SEL_MODE_MULTI -3  //요소가 두 개 이상일때

#define SEL_MODE_INDI 0
#define SEL_MODE_COLOR 1
#define SEL_MODE_CHAIN 2
#define SEL_MODE_POLYGON 3
#define SEL_MODE_WINDOW 4
#define SEL_MODE_OVERLAP 5
#define SEL_MODE_NEXTPCS 7
#define SEL_MODE_NEXT_NEXTPCS 8
#define SEL_MODE_CHAIN_NEXT 9
#define SEL_EDIT_DONE 10
#define SEL_ANGLE_SEL 11

#define SEL_COLOR_MSG 9
#define SEL_COLOR_MSG_NEXT 10

#define MSG_INFO_ADD_PROMPT 0
#define MSG_INFO_MINUS_PROMPT 1
#define COLOR_TEMP_PICK RGB(255,0,0)

#define INPUT_MODE_ABS 0
#define INPUT_MODE_INC 1
#define INPUT_MODE_ANG 2

#define DRAW_SNAP_SIZE 8
class WIRE_EXPORT CCreateDraw : public CObject
{
public:
	CCreateDraw();
	virtual ~CCreateDraw();

public:
	bool m_bIsRulerFlag,m_bWheelDown;
	int m_iLBtnCount;
	CDrawLinkArray * m_pDArray;
	CPoint m_ptCurrentCursor,m_ptLastCursor,m_ptPreviouPoint;
	UINT m_itemmask,m_snap;
	CPoint m_ptScreen1st;
	CPoint m_ptScreen2nd,m_ptScreen3rd;
	CDPoint * m_pPointThread,* m_pPointThread_1,* m_pPointThread_2,* m_pPointThread_3;
	CDPoint m_pt1st,m_pt2nd,m_pt3rd,m_ptMulti,m_ptPick,m_ptThread;
	CDraw * m_pDraw,* m_pSel;
  CDraw * m_pFindThread,* m_pFind1st,* m_pFind2nd,* m_pFind3rd,*m_pDrawInt;
	CDraw * m_pThreadEle;

	UINT m_mask,m_snap1st,m_snap2nd,m_snap3rd;
	CPtrList	m_Arr;
	CPtrArray m_ArrSel,m_Arrmulti,m_ArrSnap;
	VIEW * m_pView;

public:
	BOOL IsSnapMode();
	BOOL IsOrthoMode();
	CWinThread* m_pFinderThread;
	HANDLE m_hFinderAbortEvent;
	CDPoint m_ptOldSnap;
//	bool m_bresume,m_bDone,m_bIsExit;
	BOOL m_bDrawSnap;
protected:
	int m_nMaxGap;
	int m_mode,m_cnt,m_cntMulti,m_noIntClick;
	int m_absInc; //line정의시 절대 증분 각도
	UINT m_cntSel;
	HDC m_hdcView,m_oldhDC;
  HGLRC m_hglrc,m_oldhglRC;

	HWND m_hwndView,m_hwndCommand;;
	CDrawLinkProperty * m_pUndo;
	short m_modeSelect;
//	CDPoint m_ptDraw[5];
	BOOL bSnapSpecial;  //  SNAP mode를 P/G가 지정한데로 TRUE이면 snapmode FALSE이면 G_Snap
  BOOL bFindedEnt;   //  반드시 요소를 선택해야 된다.
	BOOL m_bZoom;
	int m_noMsg[15];


	CWnd * m_pMainWnd;
	CString m_stDefault;
//	__forceinline HMODULE get_my_module_handle( void );
public:
	CWinThread* GetThread(){return m_pFinderThread;}
	void FindThreadEnd();
	void FindThreadStart();
	void ThreadCreateFinder();
	static UINT ThreadFunction(LPVOID pParam); 
	void AddSnapCenterPoint(CDraw * pCircle);
	void glPlotSnapEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	CDraw * FindSnapCenterPoint(CDPoint ptPick,double gap);
	CDraw * GetThreadEle(){return m_pThreadEle;}
	CDPoint GetThreadPoint(){return m_ptThread;}
	CDPoint * GetSnapPoint(){return &m_ptOldSnap;}
	void DrawSnapPoint();
	BOOL IsPointSnap();
	void SetPointSnap(BOOL rt){m_bDrawSnap = rt;}


	CDPoint * GetFirstPoint(){return &m_pt1st;}

	UINT GetSnap();
	void SetSnapZero();
	void SetSelectMode(short mode);
	short GetSelectMode(){return m_modeSelect;}
	int GetSnapMode(UINT nFlags);
//	short GetToolRButton(){return m_bRbutton_tool;}
//	void SetToolRButton(short rt){m_bRbutton_tool = rt;}
	void BDLL_SetHandle(HWND hWnd, int MessageID);
	HDC GetViewHDC(){return m_hdcView;}
	HGLRC GetViewHGLRC(){return m_hglrc;}
	HWND GetCommandWnd(){return g_hwndCommand;}
	HWND GetViewWnd(){return m_hwndView;}
	PVIEW GetViewProperty(){return m_pView;}
	void SetViewProperty(PVIEW pview){m_pView = pview;}
//	CWnd * GetWindow(){return g_pCWnd;}
	void DisplaySelected_List();
	void DisplayCL_Offset(CCl_Group * pGrp);
	void RemoveSequence(CCl_Group * pGroup,bool bOne);
	void RegenSequence(int no,CCl_Group * pGroup,bool bOne = true);
	void Clear();
	void SetWindowHandle();
	int GetACtiveLayer();
	int GetLayer(){return m_pView->layer;}
	int GetColor(){return m_pView->color;}
	void ClearAllSelected(CPtrArray * pArr);
	void OnZoomIn(CPoint pt,bool in = true);
	int GetLButtonNo(){return m_iLBtnCount;}
	void SetCommandWnd(HWND wnd);
	void SetCreateMessage(int n,int no){m_noMsg[n] = no;}
	int GetCreateMessage(int n){return m_noMsg[n];}
	inline LPTSTR  LoadStringFromDLL(HMODULE hInst, int ids);
	CString GetMessageErrorStr(int mode,int n);
	CString GetMessageStr(int mode,int n,double valDefault=0.);
	void SendMessageCommand(int mode,int n,PVOID pVoid=NULL);
	void InitSet();
	void SendInitCommand();
	void SendMessagePrevious();
	CString GetDefaultStr(){return m_stDefault;}
	int GetMode(){return m_mode;}
	CString GetStringComma(const CString& strSource,int no = 0);
	BOOL IsNumeric_XY_Quite(CString strSource,double & xx,double & yy,BOOL bOrigin=TRUE);
	BOOL IsNumeric_XY(CString strSource,double & xx,double & yy,BOOL bOrigin=TRUE);
	BOOL IsNumeric(const CString& strSource,double & val,bool bMsg=false);
	void DrawArc03Screen(CDPoint pt1, double radius, double angS, double angE,COLORREF Color);
	void DrawLine01Screen(CDC * pDC,CDPoint pt1, CDPoint pt2,COLORREF Color,  int nMode);
	void DrawScaleRect(UINT nFlags,CDPoint pivot,CDPoint tail,BOOL reset = FALSE);
	void SetContext(HDC hdc,HGLRC hglrc);

protected:
	void SwapPoint(CDPoint & pt1,CDPoint & pt2);
	BOOL FindMultiEntities(int mode,CPtrArray * pArr,CDraw ** pSel);
	CDraw * FindItemReal(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CPtrArray * pList,CDPoint * ptBase);
	CDraw * FindItem(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase = NULL);
	BOOL FindItemSel(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase = NULL);
	CClLinkList * FindItemCL(CDPoint pt,CCl_Group ** pClGroup,CCl_Ele ** pEle);
	void PostFind(int cnt,CDraw * pDraw);
	BOOL  GetCenptRad(CDPoint pt1,CDPoint pt2, CDPoint pt3,CDPoint & pt,double &rad);
	void RemoveNoneSel();
	void RemoveAtArr(CPtrList * pList,CDraw * pRemove);
	void Add_RemoveAtArr(CPtrList * pList,CDraw * pRemove);
	void RemoveAll_PointData(CPtrList * pList);
	void RemoveAll_MultiData();
	void RemoveAll_Arr(CPtrList * pArr);
	double  StrSlash2double(CString str,double drad,double & srad);
	void	RedrawArray();

public:
	virtual void OnChar(UINT nChar){};
	virtual void OnKeyDown(UINT nChar){};
	virtual void OnMButtonUp(UINT nFlags, CPoint point){}
	virtual void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void OnLButtonDblClk(UINT nFlags, CPoint point){};
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual void OnMouseMove(UINT nFlags, CPoint point);
	virtual void OnInput(CString str){};
	virtual void RemoveRuler(bool bdiscount = true){};
	virtual BOOL SetInput(UINT nChar,LPCTSTR str){return TRUE;}
	virtual BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	virtual bool Escape(int mode=0);
	virtual bool ReDraw(int mode=0){return 0;}
	virtual void SetType(int type){m_mode = type;}
	virtual void DrawSpecialElement(CPoint pt){};
};


#endif __CCreateDraw__

