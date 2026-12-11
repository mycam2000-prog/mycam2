#pragma once
#include "createwire.h"

class CCl_Group;
class CCl_Ele;
class CClLinkList;
class CToolModify :	public CCreateWire
{
public:
	CToolModify(void);
	virtual ~CToolModify(void);

protected:
	int m_noSelGrp;
	CClLinkList * m_pList;

	CCl_Group * m_pGroupSel[NO_SEL_MAX];
	CCl_Ele * m_pEleSel[NO_SEL_MAX];
	CCl_Group * m_pGroup;
	CPtrList	m_ListGroup;

protected:
	void DrawSel(CPtrList	* pListGroup);
public:
//	virtual void OnLButtonDown(UINT nFlags, CPoint point){}
//	virtual void OnRButtonDown(UINT nFlags, CPoint point);
//	virtual void OnMouseMove(UINT nFlags, CPoint point);
//	virtual bool Escape(int mode=RT_ESC);
	BOOL IsSelectEle();
	int FindItemRectCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle,UINT nFlags,CPtrList	* pListGroup);
	CClLinkList * FindItemRealCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle);
	int FindIPunchBirdgeCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle);
	CClLinkList * FindItemRealCLRapid(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle);
	void InitEleArr();
	void ResetCondition();
	void RemoveAll_Group(CPtrList * pList);
	void Remove_Group(CPtrList * pSrc,CPtrList * pList);
	void Add_Group(CPtrList * pSrc,CPtrList * pList);
	void Remove_List(CPtrList * pList,CCl_Group * pDel);
	CCl_Ele * GetAr_FirstSelect_Ele();
};

class WIRE_EXPORT CCl_Multi_Select :	public CToolModify
{
public:
	CCl_Multi_Select(void);
	virtual ~CCl_Multi_Select(void);

protected:
	int m_ZoomCnt,m_nMsg;

public:
	void Remove(CPtrList	* pListGroup);
	bool Select(UINT nFlags, CPoint point);
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual void OnMouseMove(UINT nFlags, CPoint point);
	virtual bool Escape(int mode=0);
};

