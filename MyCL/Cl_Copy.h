#pragma once
#include "toolmodify.h"
class WIRE_EXPORT CCl_Copy_Property :	public CCl_Multi_Select
{
public:
	CCl_Copy_Property(void);
	virtual ~CCl_Copy_Property(void);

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
class WIRE_EXPORT CCl_Delete :	public CCl_Multi_Select
{
public:
	CCl_Delete(void);
	virtual ~CCl_Delete(void);

protected:
	void InitSetCreateMessage(int mode);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

/////////////////////////////////////////////////////////////
//창을 이용해서 선택
/////////////////////////////////////////////////////////////
class WIRE_EXPORT CCl_Exchange_Bridge :	public CToolModify
{
public:
	CCl_Exchange_Bridge(void);
	virtual ~CCl_Exchange_Bridge(void);

protected:
	int m_no1st,m_no2nd;
	void InitSetCreateMessage(int mode);
public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
	int Change(int src,int dest);
};

