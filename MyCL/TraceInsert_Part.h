#pragma once
#include "toolmodify.h"
class WIRE_EXPORT CTraceInsert_Part :	public CToolModify
{
public:
	CTraceInsert_Part(BOOL bArray);
	virtual ~CTraceInsert_Part(void);

protected:
	CCl_Ele * m_pEle1st,* m_pEle2nd,* m_pAddStart;
	CPtrList m_List;
	double m_lng_x,m_lng_y;
	BOOL m_bArray;
	int m_no1st,m_nopitch;
public:
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnRButtonDown(UINT nFlags, CPoint pt);
	void DrawRuler(BOOL b1st,BOOL b2nd);
	bool ReDraw(int mode=0);
	void AddCopy(double x,double y);
	void OnKeyDown(UINT nChar);
	bool Escape(int mode=0);
	void ResetCondition();
};

///////////////////////////////////////////////////////////
// CTraceInsert_Pitch
////////////////////////////////////////////////////////
class WIRE_EXPORT CTraceInsert_Pitch :	public CToolModify
{
public:
	CTraceInsert_Pitch(BOOL bArray);
	virtual ~CTraceInsert_Pitch(void);

protected:
	CCl_Ele * m_pEle1st,* m_pEle2nd,* m_pAddStart;
	CPtrList m_List;
	double m_lng_x,m_lng_y;
	BOOL m_bArray;
	int m_no1st,m_no2nd,m_nopitch;
public:
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnRButtonDown(UINT nFlags, CPoint pt);
	void DrawRuler(BOOL b1st,BOOL b2nd);
	bool ReDraw(int mode=0);
	void AddCopy(double x,double y);
	void OnKeyDown(UINT nChar);
	bool Escape(int mode=0);
	void ResetCondition();
	void GetElement(CDPoint ptReal);
	void ExecArray(double x,double y);
	CCl_Ele * MoveFor_BackWard(BOOL bForward,CCl_Ele * pMove);
};

