#pragma once
//#include "createclgroup_wire.h"
#include "cl_copy.h"
#define MULTI_COPY 0
#define MULTI_ARRAY 1
#define MULTI_ARRAY_POLAR 2
#define MULTI_ROTATE 3
#define BOX_ARRAY 4

class WIRE_EXPORT CCreateToolMultyCopy :	public CCl_Multi_Select
{
public:
	CCreateToolMultyCopy(int mode);
	virtual ~CCreateToolMultyCopy(void);
protected:
	BOOL m_bDel;

public:
	int m_nCutMode;
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void Rotate(CPtrList	* pListGroup,CDPoint ptCen,double ang);
	void Copy(CPtrList	* pListGroup,double mx,double my);
	void Add(CDPoint pt1,CDPoint pt2);
	void Array(CPtrList	* pListGroup,CPtrList	* pListDraw,int cntx,double mx,int cnty,double my);
	void Array_Polar(CPtrList	* pListGroup,CPtrList	* pListDraw,CDPoint ptCen,int cnt,double ang);
/*	CCl_Group * AddArray(short bAdd,CCl_Group * pGp);
	void Add(UINT nFlags, CCl_Group * pSel);
*/
};

