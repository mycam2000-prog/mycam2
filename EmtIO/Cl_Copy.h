#pragma once
#include "toolmodify.h"
class EMTIO_EXPORT CCl_Multi_Select :	public CToolModify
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
};

class EMTIO_EXPORT CCl_Copy :	public CCl_Multi_Select
{
public:
	CCl_Copy(void);
	CCl_Copy(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCl_Copy(void);

protected:
	void InitSetCreateMessage(int mode);
	void ChangeCondition(CPtrList	* pListGroup);
public:
	virtual void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
};
/////////////////////////////////////////////////////////////
//창을 이용해서 선택
/////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCl_Delete :	public CCl_Multi_Select
{
public:
	CCl_Delete(void);
	CCl_Delete(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCl_Delete(void);

protected:
	void InitSetCreateMessage(int mode);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
};

/////////////////////////////////////////////////////////////
//창을 이용해서 선택
/////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCl_Exchange_Bridge :	public CToolModify
{
public:
	CCl_Exchange_Bridge(void);
	CCl_Exchange_Bridge(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCl_Exchange_Bridge(void);

protected:
	int m_no1st,m_no2nd;
	void InitSetCreateMessage(int mode);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	int Change(int src,int dest);
};

