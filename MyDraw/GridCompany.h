#pragma once

#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"

#include "CompanyList.h"
#define WM_USER_REPLEACE (WM_APP+111)

class CGridCompany :	public CGridCtrl
{
public:
	CGridCompany(void);
	virtual ~CGridCompany(void);
	afx_msg void OnDestroy();

protected:
		CCompanyList * m_pList;
		HWND m_hwnd;

public:
	void SetHandle(HWND hwnd){m_hwnd = hwnd;}
	void SetCell(int nRow, int nCol, CString value);
	void SetListData(CCompanyList * pList){m_pList = pList;}
	virtual void  OnEndEditCell(int nRow, int nCol, CString str);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

class CGridStAccount :	public CGridCtrl
{
public:
	CGridStAccount(void);
	virtual ~CGridStAccount(void);
protected:
		CCompanyList * m_pList;
		HWND m_hwnd;
public:
	afx_msg void OnDestroy();
	void SetCell(int nRow, int nCol, CString value);
	void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);
	void SetListData(CCompanyList * pList){m_pList = pList;}
	void SetHandle(HWND hwnd){m_hwnd = hwnd;}
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

