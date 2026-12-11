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
#include "TrackerLine.h"

#include "../mydraw/GlobalSet_Draw.h"

#define BAR_SNAP 1
#define BAR_SELECT 2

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
#define COLOR_TEMP_RULER RGB(255,0,0)
#define COLOR_RULER_GRAY RGB(128,128,128)
#define COLOR_TEMP_PICK RGB(255,0,0)
#define COLOR_GREEN_RGB RGB(0,255,0)
#define COLOR_BLUE_RGB RGB(0,0,255)
#define COLOR_THD_INT RGB(82,54,27)
#define INPUT_MODE_ABS 0
#define INPUT_MODE_INC 1
#define INPUT_MODE_ANG 2
#define DRAW_SNAP_SIZE 8

#define SELECT_POINT MY_LINE|MY_CIRCLE|MY_ARC
#define SELECT_LINE MY_LINE|MY_CIRCLE|MY_ARC|MY_POINT
#define SELECT_MASK_DIM MY_LINE|MY_CIRCLE|MY_ARC|MY_POINT|MY_LWPOLYLINE|MY_POLYLINE

#define IsTRUEING(x, dig) (((x & dig) > 0) ? TRUE : FALSE)
#define CIRCULATE_0(x, max) ((x + 1) % max);
#define CIRCULATE_1(x, max) ((x % max) + 1);

class CTrackerLine;
class EMTIO_EXPORT CCreateDraw : public CObject
{
public:
	CCreateDraw();
	virtual ~CCreateDraw();

public:
	enum PICK_RESULT
	{
		PICK_FAIL    = 0,	// 못 찾음 / 에러      -> 상태 유지, 재시도
		PICK_OK      = 1,	// ptOut 확정          -> 다음 상태로
		PICK_PENDING = 2,	// 교점 첫 요소만 선택 -> 상태 유지 (두 번째 요소 대기)
		PICK_MULTI   = 3	// 중복요소 선택 대기  -> 상태 유지
	};

public:
	bool m_bIsRulerFlag,m_bWheelDown;
	int m_iLBtnCount;
	int m_ZoomCnt;
	CDrawLinkArray * m_pDArray;
	CPoint m_ptCurrentCursor,m_ptLastCursor,m_ptPreviouPoint;
	CPoint m_ptScreen1st;
	CPoint m_ptScreen2nd,m_ptScreen3rd;
	CDPoint * m_pPointThread,* m_pPointThread_1,* m_pPointThread_2,* m_pPointThread_3;
	CDPoint m_pt1st,m_pt2nd,m_pt3rd,m_ptMulti,m_ptPick,m_ptThread;
	CDraw * m_pDraw,* m_pSel,*m_pSnapInt;
  CDraw * m_pFindThread,* m_pFind1st,* m_pFind2nd,* m_pFind3rd,*m_pDrawInt;
// Thread 전용 GL 컨텍스트
	HGLRC   m_hglrcThread;      // wglCreateContext로 생성, UI RC와 share
	bool    m_bThreadSnapDrawn; // Thread가 현재 스냅 마커를 그렸는지
	CDPoint m_ptThreadSnapOld;  // 직전에 그린 스냅점 (XOR 지우기용)
	CDraw * volatile m_pHiLightThreadDrawn; // Thread가 그린 하이라이트 (XOR 지우기용)

void DrawSnapPoint_Thread(HDC hdc, HGLRC hRC,
                          CDPoint ptNew, bool bValid);  // Thread 전용 스냅 드로우
	void DrawHiLight_Thread(HDC hdc, HGLRC hRC, CDraw* pNew); // Thread 전용 하이라이트 드로우
	CDraw * m_pThreadEle;
	CDraw * m_pFistTan;

	UINT m_mask,m_itemmask,m_snap;
	UINT m_snap1st,m_snap2nd,m_snap3rd;
	CPtrList	m_Arr;
	CPtrArray m_ArrSel,m_Arrmulti,m_Arrcolor;
	CPtrArray m_ArrSnap;
	VIEW * m_pView;
	PICK_RESULT rtpick;
	CDraw * pEntPick;
	CDPoint ptPick;
	bool m_bThreadNextSearch; //true일때만 per,tan 등등 점을 찾는다.
		
	PICK_RESULT AcquirePoint(UINT nFlags, CPoint point, CDPoint& ptOut,
	                         CDraw** ppEnt = NULL, BOOL bOrtho = FALSE,
	                         UINT nSnapOffMask = (MK_SHIFT | MK_CONTROL),BOOL bSnap = TRUE);
	void ResetPickState();
private:
	short m_modeSelect;

public:
//	BOOL IsSnapMode();
//	BOOL IsOrthoMode();
	CDPoint m_ptOldSnap;
	BOOL m_bDrawSnap,m_bSnapModeOrigin;
protected:
	CDraw * m_pHiLightEle;		// element under the cursor, set by the finder thread
	CDraw * m_pHiLightDrawn;	// element currently XOR-highlighted (owned by the UI thread)
	CDraw * m_pSelelctThread;
	CWinThread* m_pFinderThread;
	HANDLE m_hFinderAbortEvent;
	HANDLE m_hFinderRunEvent;
	HANDLE m_hFinderPausedEvent;
	HANDLE m_hFinderDelayRestartEvent;
	CDraw* volatile m_pJustCreated;

	CDPoint m_ptThreadNear;
	int m_nMaxGap;
	int m_mode,m_cnt,m_cntMulti,m_noIntClick;
	int m_absInc; //line정의시 절대 증분 각도
	UINT m_cntSel;
	HDC m_hdcView,m_oldhDC;
  HGLRC m_hglrc,m_oldhglRC;

	HWND m_hwndView,m_hwndCommand;;
	CDrawLinkProperty * m_pUndo;
//	CDPoint m_ptDraw[5];
	BOOL bSnapSpecial;  //  SNAP mode를 P/G가 지정한데로 TRUE이면 snapmode FALSE이면 G_Snap
  BOOL bFindedEnt;   //  반드시 요소를 선택해야 된다.
	BOOL m_bZoom;
	int m_noMsg[15];


	CWnd * m_pMainWnd;
	CString m_stDefault;
	CTrackerLine tracker;
//	__forceinline HMODULE get_my_module_handle( void );
public:
	bool IsSearchPer_Tan(){return m_bThreadNextSearch;}
	void SetSearchPer_Tan(bool rt){m_bThreadNextSearch = rt;}
	void ClearBits(UINT mask);
	CDPoint GetThreadNearPoint(){return m_ptThreadNear;}
	CWinThread* GetThread(){return m_pFinderThread;}
	CDraw * GetSelectThread(){return m_pSelelctThread;}
	void SetSelectThread(CDraw * pDraw){m_pSelelctThread = pDraw;}
	void ThreadSuspend();
	void ThreadResume();
	void FindThreadEnd();
	void FindThreadStart(UINT mask=0);
	void TriggerFinderDelayedRestart();
	void ThreadCreateFinder();
	static UINT ThreadFunction(LPVOID pParam); 
	void AddSnapCenterPoint(CDraw * pCircle);
	void glPlotSnapEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	CDraw * FindSnapCenterPoint(CDPoint ptPick,double gap);
	CDraw * GetThreadEle();
	CDraw * GetThreadFind(CDPoint & pt);
	CDPoint GetThreadPoint(){return m_ptThread;}
	CDPoint * GetSnapPoint(){return &m_ptOldSnap;}
	void DrawSnapPoint();
	CPoint GetOrthoPoint(CDPoint ptbase,CPoint ptcur) ;
	BOOL IsPointSnap();
	void SetPointSnap(BOOL rt);
	void SetSnapMode(BOOL rt);
	double GetAngleBetweenSmall(double bs,double ms,double me);
	void DrawOriginColor(CDraw * pDraw);

	CDPoint GetPickPoint_UCS();
	CDPoint GetCurrentPoint_UCS();
	CDPoint GetCurrentPoint_Screen();
	CDPoint * GetFirstPoint(){return &m_pt1st;}
	void Add(CDraw * pDraw);
	void SetItemMask_Minus(UINT mask);
	void SetItemMask(UINT mask);
	UINT GetItemMask(){return m_itemmask;}
	void SetItemMaskUI();
	CDraw * GetSnapIntersectEnt() {return m_pSnapInt;}
	void SetSnapIntersectEnt(CDraw * pDraw) {m_pSnapInt = pDraw;}
	UINT GetSnap();
	UINT GetSnapLocal(){return m_pView->snap & 0x0000ffff;}
	void SetSnapZero();
	BOOL IsSnapCircleOnly();
	BOOL IsSnapArcOnly();
	void ExecSelectMode(short mode);
	void SetSelectMode(short mode);
	short GetSelectMode();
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
	CWnd * GetWindow(){return g_pCWnd;}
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
	int FindDuplicateItem(HDC hdc,HGLRC hglrc,CPtrList * pList);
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
	void RemoveAll_Arr(CPtrList * pArr,BOOL bRemove = TRUE);
	double  StrSlash2double(CString str,double drad,double & srad);
	void	RedrawArray();
	BOOL IsValidIntersectPoint(CDPoint pt);
	BOOL GetSnapModeOrigin(){return m_bSnapModeOrigin;}
public:
	virtual void OnChar(UINT nChar){};
	virtual void OnKeyDown(UINT nChar){};
	virtual void OnMButtonUp(UINT nFlags, CPoint point);
	virtual void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void OnLButtonDblClk(UINT nFlags, CPoint point){};
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual void OnMouseMove(UINT nFlags, CPoint point);
	virtual void OnInput(CString str){};
	virtual void RemoveRuler(bool bdiscount = true){};
	virtual BOOL SetInput(UINT nChar,LPCTSTR str){return TRUE;}
	virtual BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	virtual bool Escape(int mode=0);
	virtual bool ReDraw(int mode=0);
	virtual void SetType(int type){m_mode = type;}
	virtual void DrawSpecialElement(CPoint pt){};
	virtual void DrawHiLight(BOOL bStart = FALSE);
	void ResetHiLight();

};


#endif __CCreateDraw__

