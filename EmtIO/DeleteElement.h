#pragma once

#include "createeditarray.h"
#include "createselect.h"
class EMTIO_EXPORT CDeleteElement :	public CCreateSelect
{
public:
	CDeleteElement(void);
	CDeleteElement(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CDeleteElement(void);
public:
	void OnRButtonDown(UINT nFlags, CPoint point);
	void Initial();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	bool DoDel();
};

///////////////////////////////////////////////////////////////////////
// 작업 영역 설정
// 선택된 영역을 0번 층으로 이동 시키고 Area 플래그 On
////////////////////////////////////////////////////////////////////////
class CWorkArea :	public CCreateEditArray
{
public:
	CWorkArea(void);
	CWorkArea(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CWorkArea(void);
public:
	void Initial();
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

///////////////////////////////////////////////////////////////////////
// 
//  선택된 영역을 치수및 문자를 숨긴다
////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CHiddenDimText :	public CCreateSelect
{
public:
	CHiddenDimText(void);
	CHiddenDimText(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CHiddenDimText(void);
private:
	bool m_bAll;
public:
	void Initial();
	BOOL SetInput(UINT nChar,LPCTSTR str);
	UINT m_maskOld;
};

///////////////////////////////////////////////////////
// 요소를 PolyLine으로 생선한다.
/////////////////////////////////////////////////////
class EMTIO_EXPORT CCreatePolyEdit :	public CCreateSelect
{
public:
	CCreatePolyEdit(void);
	CCreatePolyEdit(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCreatePolyEdit(void);

protected:
	CPtrList	m_List;
	bool Escape(int mode=RT_ESC);
	void Initial();
	void Do();

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
};

