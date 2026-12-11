#pragma once
#include "createdraw.h"
#include "..\mydraw\cl_group.h"
#include "cl_copy.h"
#include "../mydraw/global_draw.h"

class CWaterProprocessor : public CCl_Multi_Select 
{
public:
	CWaterProprocessor(void);
	CWaterProprocessor(CWnd * pMainWnd,CDrawLinkArray * pArr,BOOL bLoadDlg);
	virtual ~CWaterProprocessor(void);


protected:
	BOOL m_bAttach;
	REALNEWS  m_org_news;
	double m_lng_search;
	SGLMatrix44 * m_pMat;
	CClLinkList	* m_pChoiceGrp,* m_pSelLinkList;
	CDrawLinkProperty * m_pSelArrange;
	BOOL m_bWork,m_bLoadDlg,m_Mirror_X,m_Mirror_Y;
	bool m_bIsExit,m_bAdd;
	CDPoint m_ptOld,m_ptCenCl,m_ptLB,m_ptRT;
	double m_ang,m_margin,m_lngx,m_lngy;
	int m_corner,m_Selgrp;;
	CString m_name;
	CPtrList m_pListBound;
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void InitSetCreateMessage();
	bool Escape(int mode=RT_ESC);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void SelectGroup();
protected:
	void Add(CDPoint & ptCur);
	void PrintAngleMessage(int mode);
	void DrawMatrial();
	void DrawRuler_Arrange();
	void Calculate_Matrix(CDPoint point);
	void DrawRuler(UINT nFlags, CDPoint point, BOOL reset = FALSE);
	void SetCenterPoint();
	BOOL MakeCL(int nFlags,CDPoint ptCur);
	void SetLink(CClLinkList * pLink);
	void MakeOutLine();
	BOOL Make(int no);
	bool ReDraw(int mode=0);
	void AddOutLine(double margin,CDPoint ptlb,CDPoint ptrt,int vec_x,int vec_y);

};

