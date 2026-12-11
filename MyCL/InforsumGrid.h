#if !defined(AFX_WIREGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
#define AFX_INFORSUMGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// 
//
#include "../GridCtrl_src/GridCtrl.h"

/////////////////////////////////////////////////////////////////////////////
// 
class CInforsumGrid : public CGridCtrl
{
// Construction
public:
	CInforsumGrid();

// Attributes
public:
//	int m_nCurrentRow;
	UINT m_nClickRow,m_nClickCol,m_nMaxRow;
	int m_iMode;
	int m_nCurrentRow;
	int m_nCol;

// Operations
	private:

public:

// Overrides
protected:

// Implementation
public:
	virtual ~CInforsumGrid();
	virtual void  OnEndEditCell(int nRow, int nCol, CString str);

	void Redraw();
	void DrawEnable(int nRow,BOOL bDis);
	void DrawEnableRow(int nCel,BOOL bDis);
	void SetMaxRow(int nRow){m_nMaxRow = nRow+1;}
	CString GetCellText(int nRow, int nCol);
	// Generated message map functions
protected:
	//{{AFX_MSG(CLayerGridCtrl)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INFORSUMGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
