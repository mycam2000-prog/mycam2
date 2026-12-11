#pragma once
#include "toolmodify.h"

#define INS_ELE 0  //경로요소추가
#define INS_BLOCK 1
#define INS_BLOCK_CMD 2
/////////////////////////////////////////////////////////////////////////
// CCutDeleteElement  가공경로의 한 요소를 삭제 합니다
/////////////////////////////////////////////////////////////////////////
class WIRE_EXPORT CCutDeleteElement : public CToolModify
{
public:
	CCutDeleteElement();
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

class WIRE_EXPORT CClChangeBreakType :	public CToolModify
{
public:
	CClChangeBreakType(void);
	virtual ~CClChangeBreakType(void);

protected:
	BOOL m_bAll;
	void InitSetCreateMessage();

public:
	void SetMode(int mode,BOOL bAll);
	void OnLButtonDown(UINT nFlags, CPoint pt);
};

/////////////////////////////////////////////////
///수동삽입
/////////////////////////////////////////
class WIRE_EXPORT CClInsertCommand :	public CToolModify
{
public:
	CClInsertCommand(void);
	virtual ~CClInsertCommand(void);

protected:
	bool m_bfirst;
	CString m_strArr[MAX_MACHINE_NO][10];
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

class WIRE_EXPORT CClInsert :	public CToolModify
{
public:
	CClInsert(int mode);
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
	void OnLButtonDown(UINT nFlags, CPoint pt);
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void Insert(CDPoint pt);
};

///////////////////////////////////////////////////////////////
//CClInsert_Main
//////////////////////////////////////////////////////////////
class WIRE_EXPORT CClInsert_Main :	public CToolModify
{
public:
	CClInsert_Main(void);
	virtual ~CClInsert_Main(void);

protected:
	unsigned short int m_nCurSel;
	CCl_Ele * m_pEle;
	CString m_str;
	void InitSetCreateMessage(int mode);
	void Reset();
	void Insert(CCl_Group * pGrp,CDPoint pt);
	void InsertBlock(CCl_Group * pGrp,double lng);

public:
	BOOL SetInput(UINT nChar,LPCTSTR str);
	void OnLButtonDown(UINT nFlags, CPoint point);
};


///////////////////////////////////////////////////////////////
//CClInsert_Main
//////////////////////////////////////////////////////////////
class WIRE_EXPORT CClDelete_Main :	public CToolModify
{
public:
	CClDelete_Main(void);
	virtual ~CClDelete_Main(void);

protected:
	unsigned short int m_nCurSel;
	CCl_Ele * m_pEle;
	CString m_str;
	void Reset();
	BOOL Verify_JoinCondition(CCl_Ele * pEle);

public:
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnRButtonDown(UINT nFlags, CPoint point);
};
