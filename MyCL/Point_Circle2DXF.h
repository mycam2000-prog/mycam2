#pragma once
#include "createselect.h"

class WIRE_EXPORT CPoint_Circle2DXF :	public CCreateSelectWire
{
public:
	CPoint_Circle2DXF(void);
	virtual ~CPoint_Circle2DXF(void);

protected:
	CDPoint m_ptBase,m_ptBend;
	CString m_filename;
	int m_mode,m_noFind;
	double m_ang1st,m_ang2nd,m_ang,m_DimAngle,m_lngTxt;

	CPtrList	m_ListGroup;
	CClLinkList * m_pList;
	CCl_Group * m_pGroupSel[NO_SEL_MAX];
	CCl_Ele * m_pEleSel[NO_SEL_MAX];
	void DrawSel(CPtrList	* pListGroup);
public:

	BOOL PickBasePoint(UINT nFlags, CPoint point);
	void RemoveAll_Group();
	void Remove_Group(CPtrList * pSrc,CPtrList * pList);
	void RemoveArray();
	void Remove_List(CPtrList * pList,CCl_Group * pDel);
	bool Select(UINT nFlags, CPoint point);
	void RemovePoint_In_Circle();
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void Initial();
	void SetFileName();
	void MakeDim();
	BOOL DoSaveCL2DXF(int mode);
	BOOL DoSaveDXF();
	BOOL DoSaveCoreNC();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool Escape(int mode=RT_ESC);
	void MoveData(double x,double y);
	void MoveData_CL(double x,double y);
};

