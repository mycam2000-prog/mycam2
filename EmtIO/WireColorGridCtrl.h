#if !defined(AFX_WIRECOLORGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
#define AFX_WIRECOLORGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// 
//


#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
#include "../mydraw/Global_draw.h"
/////////////////////////////////////////////////////////////////////////////
// 
class CWireColorGridCtrl : public CGridCtrl
{
// Construction
public:
	CWireColorGridCtrl();
	virtual ~CWireColorGridCtrl();

// Attributes
public:
//	int m_nCurrentRow;
	int m_nClickRow,m_nClickColumn;
	CStringArray m_aTaper;
	CStringArray m_aszName;
	int m_iMode,m_noMach;
	int m_nCurrentRow;
	CInPlaceImageList * m_pInPlaceImg;
// Operations
	private:
		WIRE_COLOR_DATA * m_pArrCndData;
		WIRE_COLOR_DATA * m_pCurData;
//	CToolBar *m_toolbar;


// Overrides
public:
	void SetTaperMode(int col,int dir,int mach);
	void SetColor(int col);
	void SetDisableColor(int mode,int nRow);
	BOOL Initial(int nomach);
	void SetInitialCnd();
	void SetCndData(WIRE_COLOR_DATA * pData){m_pArrCndData = pData;}
	void DrawGridData(int nomach);

protected:
  virtual void CreateInPlaceEditControl(CRect& rect, DWORD dwStyle, UINT nID,
                                          int nRow, int nCol, LPCTSTR szText, int nChar);

// Implementation
	virtual void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);
	void SetCellColor(int nRow, int nCol, int i);
	void SetCell(int nomach,WIRE_COLOR_DATA * pData);
	CString SetItemDouble(int nRow,int nCol,double value);
	void SetItemTextInt(int nRow,int nCol,int value);
	CString GetCellText(int nRow, int nCol);
	void Redraw();


	// Generated message map functions
protected:
	//{{AFX_MSG(CLayerGridCtrl)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIRECOLORGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
