#pragma once
#include "CreateWire.h"
#include "ToolModify.h"

// CCutPropertyChange
class WIRE_EXPORT CCutPropertyChange : public CToolModify
{
public:
	CCutPropertyChange();
	virtual ~CCutPropertyChange();

protected:
	unsigned short int m_nCurSel;
	CWireSetInfor * m_pInforOrg;
	double m_lng,m_lngdlg,m_lngNor,m_lngMain;
	CString m_stDefault;
public:
	void AdjustBridge(int no);
	BOOL LoadDlgMain(CClLinkList * pList);
	void ChangeProperty(CClLinkList * pList);
	BOOL LoadDlgBridge(int no);
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
//	void OnRButtonDown(UINT nFlags, CPoint pt);
};

/////////////////////////////////////////////////////////////////////////
// CCreate4Axis  4축 가공경로를 생성 합니다
/////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CCreate4Axis : public CToolModify
{
public:
	CCreate4Axis();
	virtual ~CCreate4Axis();

protected:
	unsigned short int m_nCurSel;
	double m_tol,m_dAbove,m_dBelow,m_dThick;
	CCl_Group * m_pGrp1st,* m_pGrp2nd;
	BOOL m_bSamePt;
public:
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
//	void OnRButtonDown(UINT nFlags, CPoint pt);
	bool Make4Axis();
	bool Escape(int mode=RT_ESC);
};

/////////////////////////////////////////////////////////////////////////
////  가공 경로 삭제
/////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CCutDelete : public CToolModify
{
public:
	CCutDelete();
	CCutDelete(int mode);
	virtual ~CCutDelete();

protected:
	unsigned short int m_nCurSel;
	CCl_Group * m_pGpFirst,* m_pGpTail;
	CPtrArray  * m_ptrArr;
	int m_mode;
protected:
	void InitCondition();
	void InitSetCreateMessage(int mode);
	void Remove();
	void RemoveAll();
	void Add(UINT nFlags, CCl_Group * pSel);
	CCl_Group * AddArray(short bAdd,CCl_Group * pGp);
	BOOL SetInput(UINT nChar,LPCTSTR str);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint pt);
};

/////////////////////////////////////////////////////////////////////////
////  가공 경로의 한 요소의 속성을 수정 한다
/////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CCutPropertyChange_Indi : public CToolModify
{
public:
	CCutPropertyChange_Indi();
	virtual ~CCutPropertyChange_Indi();

protected:
	unsigned short int m_nCurSel;
	CCl_Ele * m_CurEle;
	CCl_Group * m_pGroup;
	unsigned int m_count;
	bool m_bShow;
public:
	void CheckAnglePosition(CCl_Group * pGroup,BOOL bFirst,BOOL bContinu,CCl_Ele ** pArrEle);
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnRButtonDown(UINT nFlags, CPoint pt);
	void SetMode(bool bshow){m_bShow = bshow;}
	void DrawRuler(CCl_Group * pGroup, BOOL reset = FALSE);
	void DrawElement(float wd,CDraw * pDraw);
	bool ReDraw(int mode=0);
};

/////////////////////////////////////////////////////////////////////////
// CCreateCornerDig  가공경로의 한 코너를 파다
/////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CCreateCornerCtrl : public CToolModify
{
public:
	CCreateCornerCtrl();
	virtual ~CCreateCornerCtrl();

protected:
	unsigned short int m_nCurSel;
	CClLinkList * m_pList;
	CCl_Group * m_pGroup;
	CCl_Ele * m_pEle;
	bool m_bExtent,m_bFirst;
	short int m_mode;
	CString m_strArr[NO_SEL_MAX];
	BOOL m_bSplit;
	CDPoint m_ptPick1st;
protected:
	void InitSetCreateMessage(int mode);
	void Do(short int mode,CDPoint ptPick,CCl_Ele ** pArr = NULL);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint pt);
};

///////////////////////////////////////////////////////////////////////////
// CReversePath  가공경로의 방향을 반대로 바꾼다 
//////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CReversePath : public CToolModify
{
public:
	CReversePath(int mode);
	virtual ~CReversePath();
	void OnLButtonDown(UINT nFlags, CPoint pt);
};

/////////////////////////////////////////////////////////////////////////
////  펀치 가공 경로의 리드 위치를 변경 합니다
/////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CChangeLeadPoint : public CToolModify
{
public:
	CChangeLeadPoint();
	virtual ~CChangeLeadPoint();
protected:
	unsigned short int m_nCurSel;
	CCl_Group * m_pGroup;
	unsigned int m_count,m_sizeBrg;
	int m_noBridge;
	bool m_bShow;
	CCl_Ele * m_pBrgChg;
public:
	void Exec(bool bchgNor,CDPoint ptPick);
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

/////////////////////////////////////////////////////////////////////////
////  가공 경로의 시작점을 변경 합니다
/////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CChangeStartPoint : public CToolModify
{
public:
	CChangeStartPoint();
	virtual ~CChangeStartPoint();

protected:
	unsigned short int m_nCurSel;
	CCl_Group * m_pGroup;
	unsigned int m_count;
	bool m_bShow;
public:
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void SetStartPt(CDPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

#if 0


/////////////////////////////////////////////////////////////////////////
////  가공 경로 삭제
/////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCutLength : public CToolModify
{
public:
	CCutLength();
	CCutLength(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode=0);
	virtual ~CCutLength();

protected:
	unsigned short int m_nCurSel;
	CCl_Group * m_pGpFirst,* m_pGpTail;
	CPtrArray  * m_ptrArr;
	CClLinkList * m_pList;
	int m_mode;
protected:
	void InitCondition();
	void ResetCondition();
	void Print();
	void Add(UINT nFlags, CCl_Group * pSel);
	CCl_Group * AddArray(short bAdd,CCl_Group * pGp);
	BOOL SetInput(UINT nChar,LPCTSTR str);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
//	void OnRButtonDown(UINT nFlags, CPoint pt);
};

/////////////////////////////////////////////////////////////////////////
////  가공 경로에 블록을 삽입합니다
/////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CInsertBlock : public CToolModify
{
public:
	CInsertBlock();
	CInsertBlock(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CInsertBlock();

protected:
	unsigned short int m_nCurSel;
	CCl_Group * m_pGroup;
	CDPoint m_ptPick;

public:
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};


/////////////////////////////////////////////////////////////////////////
// CCreate4Axis  4축 가공경로를 생성 합니다
/////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CAngle_EjectPin : public CToolModify
{
public:
	CAngle_EjectPin();
	CAngle_EjectPin(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CAngle_EjectPin();

protected:
	unsigned short int m_nCurSel;
	double m_dAngle[7];
	CCl_Group * m_pGpFirst,* m_pGpTail;
	CPtrArray  * m_ptrArr;

public:
	void Apply();
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	bool ChangleAngle(CCl_Group * pCl);
	void Add(UINT nFlags, CCl_Group * pSel);
	CCl_Group * AddArray(short bAdd,CCl_Group * pGp);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

#endif