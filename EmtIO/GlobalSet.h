#pragma once

#include "StdAfx.h"
//#include "global.h"

#include "createdraw.h"

class EMTIO_EXPORT CGlobalSet
{
public:
	CGlobalSet(void);
	~CGlobalSet(void);

	void IniSet();
	void SaveReg();
	void Reset();
	CCreateDraw * CreateEntities(int mode);

	void SetHandleCommandWindow(HWND hwnd);
	void SetDrawLinkArrar(CDrawLinkArray * pArr);
	void SetDrawView(CView * pView,CDC * pDC,HGLRC hglrc);
	void SetViewProperty(PVIEW  pView,HWND hWnd);
};

