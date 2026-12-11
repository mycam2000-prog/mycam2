#pragma once
#include "toolmodify.h"
#include "Insertcommand.h"

class EMTIO_EXPORT CClInsertCommand :	public CToolModify
{
public:
	CClInsertCommand(void);
	CClInsertCommand(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CClInsertCommand(void);

protected:
	bool m_bfirst;
	CString m_strArr[MAX_MACHINE_NO][NO_SEL_MAX_1];
	unsigned short int m_nCurSel;

	CCl_Ele * m_pEle;
	bool m_bExtent;
	void InitSetCreateMessage(int mode);
	void Reset();
	void Insert(CCl_Group * pGrp,CDPoint pt);

public:
	void SetMode(int mode);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void Insert(CDPoint pt);
};


class EMTIO_EXPORT CClChangeBreakType :	public CToolModify
{
public:
	CClChangeBreakType(void);
	CClChangeBreakType(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CClChangeBreakType(void);

protected:
	BOOL m_bAll;
	void InitSetCreateMessage();

public:
	void SetMode(int mode,BOOL bAll);
	void OnLButtonDown(UINT nFlags, CPoint pt);
};


class EMTIO_EXPORT CClInsert :	public CToolModify
{
public:
	CClInsert(void);
	CClInsert(CWnd * pMainWnd,CDrawLinkArray * pArr,int mode);
	virtual ~CClInsert(void);

protected:
	unsigned short int m_nCurSel;
	CCl_Ele * m_pEle;
	bool m_bExtent;
	int m_mode;
	CString m_str;
	void InitSetCreateMessage(int mode);
	void Reset();
	void Insert(CCl_Group * pGrp,CDPoint pt);
	void InsertBlock(CCl_Group * pGrp,double lng);

public:
	void SetMode(int mode);
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void Insert(CDPoint pt);
};

/////////////////////////////////////////////////////////////////////////
// CCutDeleteElement  가공경로의 한 요소를 삭제 합니다
/////////////////////////////////////////////////////////////////////////
class EMTIO_EXPORT CCutDeleteElement : public CToolModify
{
public:
	CCutDeleteElement();
	CCutDeleteElement(CWnd * pMainWnd,CDrawLinkArray * pArr);
	virtual ~CCutDeleteElement();

protected:
	unsigned short int m_nCurSel;
	CCl_Ele * m_pEle;
	bool m_bExtent;

protected:
	void InitSetCreateMessage(int mode);
	void Remove();
	void Reset();

public:
	void OnLButtonDown(UINT nFlags, CPoint pt);
	void OnRButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
};

