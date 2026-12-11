#pragma once
#include "createdraw.h"
#include "../mydraw/Spline_NURBS.h"

class CCreateSpline_NURBS :	public CCreateDraw
{
public:
	CCreateSpline_NURBS(void);
	virtual ~CCreateSpline_NURBS(void);
/*
	protected:
	CSpline_NURBS * m_pSplineNURBS;
public:
	void OnLButtonDown(UINT nFlags, CDPoint pt, BOOL bIsKeyIn);
	void Generate(CDrawLinkArray * pArr,COLORREF col);
	void GetData(CDPoint pt[],int Count);
	void SetKnotVector(double dou[],int Count);
	CDPoint * CV_calc_nurb(double u);
	void DrawControlPoint(CDrawLinkArray * pArr,COLORREF col);
	void SetDataPara(int style,int ctrl,int fit,int deg,int knots);
	void GenerateNurb(CDrawLinkArray * pArr,COLORREF col);
	void Draw_Spline(CDrawLinkArray * pArr,COLORREF col);

	CDPoint GetCtrlPoint(int i){return m_pSplineNURBS->m_ControlPoints.GetAt(i);}
	int GetNoCtrlPoint(){return m_pSplineNURBS->m_noCtrls-1;}
	int GetNoDegree(){return m_pSplineNURBS->m_noDeg;}
	int GetNURBSFlag(){return m_pSplineNURBS->m_noStyle;}
	double GetKnotVector(int i){return m_pSplineNURBS->m_KnotsVector.GetAt(i);}
	int GetNoKnots(){return m_pSplineNURBS->m_noKnots;}
	void AddPoint(CDPoint * pt){m_pSplineNURBS->m_pArrPt->Add(pt);}
	CDPoint * GetAtPoint(int no){return (CDPoint *)m_pSplineNURBS->m_pArrPt->GetAt(no);}
	int GetPointSize(){return m_pSplineNURBS->m_pArrPt->GetSize();}
	double GetLength();
*/

};

