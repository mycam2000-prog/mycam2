#pragma once
#include "createclgroup.h"
#include "cl_copy.h"

class EMTIO_EXPORT CCreateToolMultyCopy :	public CCl_Multi_Select
{
public:
	CCreateToolMultyCopy(void);
	CCreateToolMultyCopy(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CCreateToolMultyCopy(void);
protected:
	BOOL m_bDel;

public:
	int m_nCutMode;
	void InitSetCreateMessage();
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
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

class EMTIO_EXPORT CRapid2Line :	public CToolModify
{
public:
	CRapid2Line(void);
	CRapid2Line(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CRapid2Line(void);
protected:
	BOOL m_bSel;
	CClLinkList * m_pList;
	CCl_Group * m_pGrp;
	CCl_Ele m_ele;
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	bool LoadDlg();
};

