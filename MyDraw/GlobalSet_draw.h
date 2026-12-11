#pragma once

//#include "global.h"

#include "StdAfx.h"
#include "Global_draw.h"

class CCl_Group;
class DRAW_EXPORT CGlobalSet_Draw
{
public:
	CGlobalSet_Draw(void);
	~CGlobalSet_Draw(void);
/*double GetRateAcute(){return g_RateAcute;}
double GetRateObtuse(){return g_RateObtuse;}
double GetRateApproach(){return g_RateAppHole;}

void SetRateAcute(double rate){g_RateAcute = rate;}
void SetRateObtuse(double rate){g_RateObtuse = rate;}
void SetRateApproach(double rate){g_RateAppHole = rate;}
*/
	CDrawLinkArray * CreateDrawLinkArray(CDocument * pDoc);
	void RemoveDrawLinkArray();
	void SetHandleCommandWindow(HWND hwnd);
	void SetViewProperty(VIEW * pView);
	CCl_Group * CreateCl_Group();
	CCl_Ele * CreateCl_Ele(int mode);
	CCl_Ele * CreateCl_Ele(CDPoint pt1,CDPoint pt2);
	CCl_Ele * CreateCl_Ele(CDPoint pt);
	CCl_Ele * CreateCl_Ele(CCl_Ele * pSrc);
	void SetHDCView(HDC hdc,HGLRC hrc);
	void SetOffsetData(double * pArr);
	void SetDrawLinkArray(CDrawLinkArray * pArr);
	void SetVersion(int ver);
	int  GetSizeLineType();
	void g_SaveIni();
	void InitSet();

};

