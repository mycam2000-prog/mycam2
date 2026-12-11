#pragma once
#include "createselect.h"
enum ARRAY_TYPE {_COPY,_MIRROR,_ROTATE,_SCALE,_ARR_RECT,_ARR_POLAR,_ARR_ANGLE};

class EMTIO_EXPORT CCreateEditArray :	public CCreateSelect
{
public:
	CCreateEditArray(void);
	CCreateEditArray(int mode);
	CCreateEditArray(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave=true);
	virtual ~CCreateEditArray(void);
protected:
//	CDraw * m_pDraw2nd;
	double m_ang,m_dist;
	int m_cntx,m_cnty,m_cnt;
	BOOL m_bIsDrawLast,m_pNextPcs;
	bool m_bSave;
	CDPoint m_ptWin1st,m_ptWin2nd,m_ptAng1st;
public:
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual void OnLButtonDown(UINT nFlags, CPoint point);
	virtual bool ReDraw(int mode=0);

	void NextProcess(int no=3);
	void SetInitMessage(int mode);
	virtual void OnMouseMove(UINT nFlags, CPoint point);
	void ProcessInput(UINT nFlags,CDPoint pt,BOOL bKeyIn,BOOL Rbtn = FALSE);
	void ProcessArrRect_Polar(UINT nFlags,CDPoint pt,BOOL bKeyIn);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
	virtual BOOL SetInput(UINT nChar,LPCTSTR str);
	void DoExec(bool bSave = true);
	void Initial();
	virtual bool Escape(int mode=RT_ESC);
	CDPoint GetEnent(UINT nFlags,CDPoint pt,BOOL bKeyIn,int & cnt);
	void SendMessageSelCount();
	void DoArrRect(bool bSave);
	void DoArrPolar(bool bSave);
	void DoArrAngle(int cnt,double ang,double lng,bool bSave);
};

