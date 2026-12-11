#pragma once

#define TOL 1.e-5
#include "stdafx.h"
#include "..\mypoint\pointdef.h"
#include "..\mydraw\drawlinkarray.h"
#include "..\mydraw\undo.h"

#include "..\Interface\VC\messagedef.h"

#define MSG_INFO_ADD_PROMPT 0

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

#define COLOR_TEMP_PICK RGB(255,0,0)
#define COLOR_LEFT_OFFSET RGB(255,0,0)
#define COLOR_RIGHT_OFFSET RGB(0,255,0)

#define INPUT_MODE_ABS 0
#define INPUT_MODE_INC 1
#define INPUT_MODE_ANG 2

#define DRAW_SNAP_SIZE 8


#define FILE_CUT 0
#define COLOR_CUT 1
#define COPY_CUT 2
#define CUT_OPEN 3
#define CUT_AUTO 4
#define CUT_OPEN_PER 5
#define AXIS_4_C 6
#define AXIS_4_O 7

#define IsTRUEING(x, dig) (((x & dig) > 0) ? TRUE : FALSE)

class CWireSetInfor;
class WIRE_EXPORT CCreateWire : public CObject
{
public:
	CCreateWire();
	virtual ~CCreateWire();
	enum PICK_RESULT
	{
		PICK_FAIL    = 0,	// 못 찾음 / 에러      -> 상태 유지, 재시도
		PICK_OK      = 1,	// ptOut 확정          -> 다음 상태로
		PICK_PENDING = 2,	// 교점 첫 요소만 선택 -> 상태 유지 (두 번째 요소 대기)
		PICK_MULTI   = 3	// 중복요소 선택 대기  -> 상태 유지
	};
public:
    enum { FINDER_TYPE_1 = 1, FINDER_TYPE_2 = 2 };

    BOOL ThreadCreateFinder(int nType);
		UINT GetSnapLocal(){return m_pView->snap & 0x0000ffff;}
		void SetThreadBit(int bit,bool byctl = false);
		UINT GetThreadBit();
		void FindThreadEnd();
		void FindThreadStart(int nType = FINDER_TYPE_1);
		void SuspendThread();
		void ResumeThread();
		void SetItemMask_ByControl(bool rt){m_bContolMask = rt;}

		CDraw * GetThreadEle();
		CDPoint GetThreadPoint(){return m_ptThread;}
		CDPoint GetThreadNearPoint(){return m_ptThreadNear;}

protected:
		static UINT ThreadFindElement(LPVOID pParam); 
    static UINT ThreadFunction_2(LPVOID pParam);

    CWinThread* m_pFinderThread;
    HANDLE      m_hFinderAbortEvent;
		HANDLE m_hFinderRunEvent;
		HANDLE m_hFinderPausedEvent;
		int         m_nFinderType;      // 스레드 안에서 타입을 알아야 할 경우

public:
	int m_iLBtnCount;
	CDrawLinkArray * m_pDArray;
	CDPoint m_pt1st,m_pt2nd,m_pt3rd,m_ptMulti,m_ptPick,m_ptThread,m_ptOldSnap;
	CDraw * m_pDraw,* m_pSel;
  CDraw * m_pFind1st,* m_pFind2nd,* m_pFind3rd,*m_pDrawInt;
	CPoint m_ptCurrentCursor,m_ptLastCursor;
	UINT m_mask,m_snap1st,m_snap2nd,m_snap3rd;
	CPtrList	m_Arr;
	CPtrArray m_ArrSel,m_Arrmulti,m_ArrSnap;
	VIEW * m_pView;
	CDraw * m_pThreadEle;
	BOOL m_bDrawSnap;
	UINT m_itemmask;
	CDPoint m_ptThreadNear;
	CDraw * m_pHiLightEle;		// element under the cursor, set by the finder thread
	CDraw * m_pHiLightDrawn;	// element currently XOR-highlighted (owned by the UI thread)
	CDraw * m_pHiLightThreadDrawn;	// last element drawn by the finder thread

	PICK_RESULT rtpick;
	CDraw * pEntPick;
	CDPoint ptPick;

	PICK_RESULT AcquirePoint(UINT nFlags, CPoint point, CDPoint& ptOut,
	                         CDraw** ppEnt = NULL, BOOL bOrtho = FALSE,
	                         UINT nSnapOffMask = (MK_SHIFT | MK_CONTROL),BOOL bSnap = TRUE);

protected:
	CWireSetInfor * m_pInforOrg;
	CString m_sName;
	int m_thread_bit;
	bool m_bContolMask;
	int m_nMaxGap;
	int m_mode,m_cnt,m_cntMulti,m_noIntClick;
	int m_absInc; //line정의시 절대 증분 각도
	UINT m_cntSel;
	HDC m_hdcView,m_oldhDC;
  HGLRC m_hglrc,m_oldhglRC;
	HGLRC m_hglrcThread;

	HWND m_hwndView,m_hwndCommand;;
	CDrawLinkProperty * m_pUndo;
	short m_modeSelect;
//	CDPoint m_ptDraw[5];
	BOOL bSnapSpecial;  //  SNAP mode를 P/G가 지정한데로 TRUE이면 snapmode FALSE이면 G_Snap
  BOOL bFindedEnt;   //  반드시 요소를 선택해야 된다.
	BOOL m_bZoom;
	int m_noMsg[15];
	BOOL FindMultiEntities(int mode,CPtrArray * pArr,CDraw ** pSel);
	CString m_stDefault;

public:
	CDPoint * GetSnapPoint(){return &m_ptOldSnap;}
	void DrawSnapPoint();
	BOOL IsPointSnap();
	BOOL IsSnapMode();
	void SetPointSnap(BOOL rt){m_bDrawSnap = rt;}
	void glPlotSnapEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor,  double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);
	void AddSnapCenterPoint(CDraw * pCircle);
	CDraw * FindSnapCenterPoint(CDPoint ptPick,double gap);
	CDPoint * GetFirstPoint(){return &m_pt1st;}
	int GetLButtonNo(){return m_iLBtnCount;}
	void RegenSequence(int no,CCl_Group * pGroup,bool bOne = true);
	int GetMode(){return m_mode;}
	int GetACtiveLayer();
	bool m_bIsRulerFlag;
	void RemoveSequence(CCl_Group * pGroup,bool bOne);
	void PostFind(int cnt,CDraw * pDraw);
//	__forceinline HMODULE get_my_module_handle( void );
public:
	CDraw * FindArray(CPtrArray * pArr, CDPoint pt,int & cnt);
	CWireSetInfor * GetWireSetInfor(){return m_pInforOrg;}
	void Clear();
	void RemoveAll_PointData(CPtrList * pList);
	void ClearAllSelected(CPtrArray * pArr);
	BOOL IsNumeric_XY(CString strSource,double & xx,double & yy,BOOL bOrigin=TRUE);
	BOOL IsNumeric(const CString& strSource,double & val,bool bMsg=false);
	void SetCreateMessage(int n,int no){m_noMsg[n] = no;}
	int GetCreateMessage(int n){return m_noMsg[n];}
	CString GetMessageStr(int mode,int n,double valDefault=0.);
	void SendMessagePrevious();
	void DrawScaleRect(UINT nFlags,CDPoint pivot,CDPoint tail,BOOL reset = FALSE);
	CClLinkList * FindItemCL(CDPoint pt,CCl_Group ** pClGroup,CCl_Ele ** pEle);

	CWinThread* GetThread(){return m_pFinderThread;}

	UINT GetSnap();
	void SetSnapZero();
	BOOL IsSnapCircleOnly();
	BOOL IsSnapArcOnly();

public:
	HDC GetViewHDC(){return m_hdcView;}
	HGLRC GetViewHGLRC(){return m_hglrc;}

	HWND GetWireCommandWnd();
	HWND GetViewWnd(){return m_hwndView;}
	PVIEW GetViewProperty(){return m_pView;}

	void SetSelectMode(short mode);
	short GetSelectMode(){return m_modeSelect;}
	int GetLayer(){return m_pView->layer;}
	int GetColor(){return m_pView->color;}
	void DisplayCL_Offset(CCl_Group * pGrp);
	CDraw * FindItem(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase = NULL);
	CDraw * FindItemReal(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CPtrArray * pList,CDPoint * ptBase);
	BOOL FindItemSel(int snap,CDPoint pt,CDPoint & ptPick,int & noFindEnt,UINT iMask,CDPoint * ptBase = NULL);
	void Add_RemoveAtArr(CPtrList * pList,CDraw * pRemove);


	virtual void OnChar(UINT nChar){};
	virtual void OnKeyDown(UINT nChar){};
	virtual void OnMButtonUp(UINT nFlags, CPoint point){}
	virtual void OnLButtonDown(UINT nFlags, CPoint point){}
	virtual void OnLButtonDblClk(UINT nFlags, CPoint point){}
	virtual void OnRButtonDown(UINT nFlags, CPoint point){}
	virtual void OnMouseMove(UINT nFlags, CPoint point);
	virtual void OnInput(CString str){}
	virtual void RemoveRuler(bool bdiscount = true){}
	virtual BOOL SetInput(UINT nChar,LPCTSTR str);
	virtual BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	virtual bool Escape(int mode=0);
	virtual bool ReDraw(int mode=0){m_pHiLightDrawn = NULL;return false;}
	virtual void OnNcListGoto(void* pEle){}
	virtual void SetType(int type){m_mode = type;}
	virtual void DrawHiLight(BOOL bStart = FALSE);
	void DrawHiLight_Thread(HDC hdc, HGLRC hRC, CDraw* pNew);
};



