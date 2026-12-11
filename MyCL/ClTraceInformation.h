#pragma once
#include "CreateWire.h"
#include "ToolModify.h"

class WIRE_EXPORT CClTraceInformation: public CToolModify
{
public:
	CClTraceInformation(void);
	virtual ~CClTraceInformation(void);
protected:
	CCl_Ele * m_CurEle;
	int m_nCurSel;
	bool m_bShow;
public:
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnKeyDown(UINT nChar);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawRuler(CCl_Ele * pivot, BOOL reset = FALSE);
	void DrawElement(float wd,CDraw * pDraw);
	bool ReDraw(int mode=0);
};

class WIRE_EXPORT CClTraceInformation_2: public CToolModify
{
public:
	CClTraceInformation_2(void);
	virtual ~CClTraceInformation_2(void);
protected:
	CCl_Ele * m_CurEle;
	int m_nCurSel;
	bool m_bShow;
public:
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnKeyDown(UINT nChar);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void DrawRuler(CCl_Ele * pivot, BOOL reset = FALSE);
	void DrawElement(float wd,CDraw * pDraw);
	bool ReDraw(int mode=0);
};

