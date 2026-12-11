#pragma once

#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
#include "../mydraw/drawlinkarray.h"

#define		WM_APP_CELL_ID			( WM_APP + 04110 )
#define		WM_APP_CELL_ID_ARR			( WM_APP + 04111 )

// CWaterGrid
class CDrawLinkArray;
class CLaserSetGrid : public CGridCtrl
{
//	DECLARE_DYNAMIC(CWaterGrid)

public:
	CLaserSetGrid();
	virtual ~CLaserSetGrid();

	BOOL SetMaxRow(int nRow);
	BOOL LoadNameGroup(int nRow,CDrawLinkArray * pLink);
	void SetCell(int nRow, int nCol, CString str);
	void SetLinkArray(CDrawLinkArray * pLink){m_pLink = pLink;};
public:
	int m_sel,m_cntCol;
	CDrawLinkArray * m_pLink;
protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);
	DECLARE_MESSAGE_MAP()
};

class CWaterGrid : public CGridCtrl
{
//	DECLARE_DYNAMIC(CWaterGrid)

public:
	CWaterGrid();
	virtual ~CWaterGrid();

	void Init();
	BOOL SetMaxRow(int nRow);
	BOOL LoadNameGroup(int nRow,CDrawLinkArray * pLink);
	void SetCell(int nRow, int nCol, CString str);
	void SetLinkArray(CDrawLinkArray * pLink){m_pLink = pLink;};
public:
	int m_sel;
	CDrawLinkArray * m_pLink;
protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);
	DECLARE_MESSAGE_MAP()
};

class CWaterArrangeGrid : public CGridCtrl
{
//	DECLARE_DYNAMIC(CWaterArrangeGrid)

public:
	CWaterArrangeGrid();
	virtual ~CWaterArrangeGrid();

	void Init();
	BOOL SetMaxRow(int nRow);
	BOOL LoadNameGroup(int nRow,CDrawLinkArray * pLink);
	void SetCell(int nRow, int nCol, CString str);
	void SetLinkArray(CDrawLinkArray * pLink){m_pLink = pLink;};
public:
	int m_sel;
	CDrawLinkArray * m_pLink;
protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);
	DECLARE_MESSAGE_MAP()
};



