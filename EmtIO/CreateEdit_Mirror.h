#pragma once
#include "createselect.h"
class EMTIO_EXPORT CCreateEdit_Mirror :	public CCreateSelect
{
public:
	CCreateEdit_Mirror(void);
	CCreateEdit_Mirror(int mode,bool bSave);
	CCreateEdit_Mirror(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode,bool bSave);
	virtual ~CCreateEdit_Mirror(void);

protected:
	CDPoint m_ptOld,m_ptCen;
	double m_dRotate;
	bool m_bCtrl,m_bCtrl_1st,m_bSave;
	CDraw * m_pLast;
private:
    // ── 스냅 마커 잔상 제거용 ──────────────────────
    BOOL     m_bMirrorSnapDrawn;   // 현재 마커가 화면에 그려져 있는가
    CDPoint  m_ptMirrorSnapOld;    // 직전에 그린 스냅점 (XOR 지우기용)

    void DrawMirrorSnapPoint();    // Mirror 전용 스냅 마커 드로우
    void EraseMirrorSnapPoint();   // 강제 지우기
public:
	void InitialMirror();
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void DrawRuler(CDPoint pivot, CPoint tail, BOOL reset = FALSE);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void ProcessCopy(UINT nFlags,CDPoint pt,BOOL bKeyIn);
	void ProcessMirror(bool bSave);
	void DoMirror(bool bSave);
	void DrawOriginSelect(UINT nFlags, CDPoint point);
	void DrawCopy(HDC hdc, HGLRC hRC,UINT nFlags, CDPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
//	void DrawSpecialElement(CPoint pt);
};
