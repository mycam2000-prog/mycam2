#pragma once
#include "CreateDraw.h"
class EMTIO_EXPORT CPLineBySection : public CCreateDraw
{
public:
	CPLineBySection(void);
	CPLineBySection(CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CPLineBySection(void);
protected:
	CDraw * m_pOutLine,* m_pFrontBaseLine,*m_pFrontSectionLine,*m_pSideBaseLine,*m_pSideSectionLine;
	double m_ang,m_angEnd;
	int m_mode;
	CDPoint m_ptPickOut;

	void AddPolyLine();
	void Add();
	BOOL Do(int axis);
	void SplitOutLine(int axis,CDPoint * ptPick);
	void RemoveLine();
	void ClearSel();
	int SplitArc(CArc * pArcxy,double addRad,double dTol,double & ang1);
//	void ProcessInput(int no,CDPoint pt,CDraw * pDraw,BOOL bKeyIn = FALSE);
	bool Escape(int mode=RT_ESC);
	bool ReDraw(int mode=0);
	CDraw * CPLineBySection::MakeSpline(CDraw * pBase,CDPoint * ptPick);
	void Initial();
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool FindSection(CPolyLine * pSec,CDraw * pOut,CDPoint pttemp, CDPoint & ptint);
	BOOL FindSectionPosi(wchar_t dir,double posi,CPolyLine * pSec,double & lng);
	BOOL FindSectionPosi_Arc(CArc * pOut,double front_ht,CPolyLine * pFrontSec,double side_ht,CPolyLine * pSideSec,double tanStart,double tanEnd);
	BOOL FindSectionPosi_Line(CLine * pOut,double front_ht,CPolyLine * pFrontSec,double side_ht,CPolyLine * pSideSec,double tanStart,double tanEnd);
};

