#pragma once

#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
#include "../mydraw/drawlinkarray.h"

#define		WM_APP_CELL_ID			( WM_APP + 04110 )
#define		WM_APP_CELL_ID_ARR			( WM_APP + 04111 )

// CWaterGrid
class CDrawLinkArray;
class CDrawLinkProperty;
class CWaterPrintGrid : public CGridCtrl
{
//	DECLARE_DYNAMIC(CWaterPrintGrid)

public:
	CWaterPrintGrid();
	virtual ~CWaterPrintGrid();

	BOOL SetMaxRow(int nRow);
	BOOL LoadNameGroup();
	void SetCell(int nRow, int nCol, CString str);
	void SetLinkProperty(CDrawLinkProperty * pLink);
public:
	int m_sel;
	int m_size;
	CDrawLinkProperty * m_pLink;
protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

class CWaterPringArrangeGrid : public CGridCtrl
{
//	DECLARE_DYNAMIC(CWaterPringArrangeGrid)

public:
	CWaterPringArrangeGrid();
	virtual ~CWaterPringArrangeGrid();

	CDrawLinkProperty * SetGrid();
	BOOL LoadNameGroup(int nRow,CDrawLinkArray * pLink);
	void SetCell(int nRow, int nCol, CString str);
	void SetLinkArray(CDrawLinkArray * pLink){m_pLink = pLink;};
public:
	int m_sel;
	int m_size;
	CDrawLinkArray * m_pLink;
protected:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);
	DECLARE_MESSAGE_MAP()
};



