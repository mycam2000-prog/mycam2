#pragma once
#include "CreateWire.h"

class CInsert;
class WIRE_EXPORT CWireInforSummary :	public CCreateWire
{
public:
	CWireInforSummary(void);
	~CWireInforSummary(void);

	CStringArray m_arrStr;
	int m_mode;
	double m_ht;
	double m_x,m_y;
	CInsert * m_pIns;
public:
	void Done();
	bool ReDraw(int mode=0);
	bool Escape(int mode=RT_ESC);
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnMouseMove(UINT nFlags, CPoint point);
	void SetData();
	void DrawPrintRect(CPoint point,bool bReset = false);
	void Move(double x,double y,double z=0);
	BOOL SetInput(UINT nChar,LPCTSTR str);

};
