#pragma once
#include "createdraw.h"

#include "..\mydraw\cl_group.h"

class EMTIO_EXPORT CToolModify :	public CCreateDraw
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
	virtual void OnLButtonDown(UINT nFlags, CPoint point){}
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual void OnMouseMove(UINT nFlags, CPoint point){};
	int FindItemRectCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle,UINT nFlags,CPtrList	* pListGroup);
	CClLinkList * FindItemRealCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle);
	int FindIPunchBirdgeCL(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle);
	CClLinkList * FindItemRealCLRapid(int snap,int iMask,CDPoint pt,CDPoint & ptPick,int & noFindEnt,CCl_Group ** pClGroup,CCl_Ele ** pEle);
	void InitEleArr();
	void ResetCondition();
	virtual bool Escape(int mode=RT_ESC);
	void RemoveAll_Group(CPtrList * pList);
	void Remove_Group(CPtrList * pSrc,CPtrList * pList);
	void Remove_List(CPtrList * pList,CCl_Group * pDel);
	CCl_Ele * GetAr_FirstSelect_Ele();
};

/////////////////////////////////////////////////////////////////////////
// CCL_InsertRapidPoint  가공경로에 급속 이송점을 삽입 합니다
/////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCL_InsertRapidPoint : public CToolModify
{
public:
	CCL_InsertRapidPoint();
	CCL_InsertRapidPoint(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCL_InsertRapidPoint();

protected:
	unsigned short int m_nCurSel;
	CCl_Group * m_pGroup;
	CCl_Ele * m_pEle;
	bool m_bFind;

protected:
	void InitSetCreateMessage(int mode);

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void Add(double x,double y);
};

///////////////////////////////////////////////////////////////////////////
// CClModifyProperty  가공경로를 가공 순서및 이송 방법을 바꾼다
//////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CClModifyProperty : public CToolModify
{
public:
	CClModifyProperty();
	CClModifyProperty(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CClModifyProperty();

protected:
	CClLinkList * m_pLink;
	CCl_Group * m_pGroup;
	int m_mode;
	bool m_bFind;

protected:
	void InitSetCreateMessage(int mode);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
};

///////////////////////////////////////////////////////////////////////////
// CClLine2Rapid  
//////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CClLine2Rapid : public CToolModify
{
public:
	CClLine2Rapid();
	CClLine2Rapid(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CClLine2Rapid();

protected:
	CCl_Group * m_pGroup;

protected:
	void InitSetCreateMessage();
	void Done(CCl_Group * pGroup,int sqc);
	void CheckArr(CCl_Ele ** pArr);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

///////////////////////////////////////////////////////////////////////////
// CClLine2Rapid  
//////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT PropertyRapid : public CToolModify
{
public:
	PropertyRapid();
	PropertyRapid(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~PropertyRapid();

protected:
	CCl_Group * m_pGroup;

protected:
	void InitSetCreateMessage();

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
//	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};


