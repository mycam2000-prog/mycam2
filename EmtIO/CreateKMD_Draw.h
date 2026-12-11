#pragma once

#include "createdraw.h"
class CDraw;
class EMTIO_EXPORT CCreateKMD_Draw :	public CCreateDraw
{
public:
	CCreateKMD_Draw(void);
	CCreateKMD_Draw(HDC hdc,HGLRC hglrc,CWnd * pMainWnd,CDrawLinkArray * pArr,VIEW * pView);
	~CCreateKMD_Draw(void);
protected:
	CDraw * m_p1st_s,* m_p1st_e,* m_p2nd_s,* m_p2nd_e,* m_p3rd_s,* m_p3rd_e;
	CDraw * m_p1st_ms,* m_p1st_me,* m_p2nd_ms,* m_p2nd_me,* m_p3rd_ms,* m_p3rd_me;
	int m_cnt_0,m_cnt_1;
	double m_wd,m_ht,m_ht_org;
	CCl_Group * m_pGrp;

public:
	void ChangeRapidPosition(BOOL bAdd,int NoChg = 0);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void LoadDlg(void);
	void MakeBody(int mode,double * pData);
	void MakeGuide(int mode,int presstype,double * pData);
	void MakePress(int mode,double * pData,CDPoint & pts);
	void MakePressSpecial(int mode,double * pData,CDPoint & pt3);
	void MakePressSpecial_2(int mode,double * pData,CDPoint & pt3);
	CDPoint PressTanLine(CDPoint ptCen,double ang ,double ht_bottom,CDraw * pArc_r,CDraw * pArc_l,CDraw ** pDraw1st,CDraw ** pDraw2nd);

	CDPoint DrawUpBreak(BOOL both,CDPoint pts,double wd_l,double wd_r,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd);
	void DrawBrest(CDPoint ptCen,double rad,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd);
	int DrawEscapeArc(double rad,double wd,CDraw * parc1st,CDraw * parc2nd,CDraw * p1st,CDraw * p2nd);
	int DrawEscapeLine(double rad,double wd,CDraw * ptrim1st,CDraw * ptrim2nd,CDraw * p1st,CDraw * p2nd);
	CDPoint DrawAngle(CDPoint pts,double ang,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd,BOOL dir = 1);
	CDPoint DrawAngleWidth(CDPoint pts,double ang,double width,CDraw ** pDraw1st,CDraw ** pDraw2nd,BOOL dir = 1);
	CDPoint DrawTanArc(CDPoint pts,double ang,double rad,double ht,CDraw ** pDraw1st,CDraw ** pDraw2nd);
	void DrawFillet(int dir,CDraw * p1st,CDraw * p2nd,double rad,CDraw ** pDraw1st);
	void PressBaseWing(double rad,double ang,double ht, CDPoint ptCen,CDPoint & pts,CDPoint & pte,CDraw ** pDraw1st,CDraw ** pDraw2nd);
	CDPoint CreateType_1(CDPoint pts,double ang,double rad,CDraw * pDraw1st,CDraw * pDraw2nd);
	CDPoint CreateDoubleAng(CDPoint pts,double ht_2,double ang1,double ang2);
};

