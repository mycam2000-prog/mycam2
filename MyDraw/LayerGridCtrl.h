#if !defined(AFX_LAYERGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
#define AFX_LAYERGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LayerGridCtrl.h : header file
//
#include "ImageSelBar.h"
#include "../GridCtrl_src/GridCtrl.h"
#define NO_MAX_COL 12

#define NO_COL_NO 0
#define NO_COL_NAME 1
#define NO_COL_VIEW 2
#define NO_COL_SELECT 3
#define NO_COL_CL_VIEW 4
#define NO_COL_DIM_HT 5
#define NO_COL_DIM_SCALE 6
#define NO_COL_CIRCLE 7
#define NO_COL_TOL 8
#define NO_COL_DRILL_NO 9
#define NO_COL_SIZE 10
#define NO_COL_REMARK 11
enum _TYPE {DRAW_VIEW=1,DRAW_HIDE,DRAW_RVS,SEL_ALL,SEL_NONE,SEL_RVS,CL_VIEW,CL_HIDE,CL_RVS};
/////////////////////////////////////////////////////////////////////////////
// CLayerGridCtrl window
class CDrawLinkProperty;
class CDrawLinkArray;
class  CImageSelBar;
class DRAW_EXPORT CLayerGridCtrl : public CGridCtrl
{
// Construction
public:
	CLayerGridCtrl();
	CLayerGridCtrl(CImageSelBar * pSelBar);

// Attributes
public:
//	int m_nCurrentRow;
	int m_nClickRow;
protected:
	CImageSelBar * m_pImageSelBar;
  virtual void CreateInPlaceEditControl(CRect& rect, DWORD dwStyle, UINT nID,
                                          int nRow, int nCol, LPCTSTR szText, int nChar);
// Operations
public:
	void ShowImageSelBar(CPoint point);
	void OnSelectModeAllChange(int type, CDrawLinkProperty * list);
	void OnDrawModeAllChange(int type, CDrawLinkArray * list);
	void SetImageSelBar(CImageSelBar * pBar){m_pImageSelBar = pBar;}
// Overrides
protected:

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerGridCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLayerGridCtrl();
	virtual void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);

	// Generated message map functions
protected:
	//{{AFX_MSG(CLayerGridCtrl)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	afx_msg void OnImageSel(UINT nID);

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
