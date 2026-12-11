#if !defined(AFX_WIREGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
#define AFX_WIREGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// 
//

typedef struct tag_CUTNO {
	TCHAR sName[40];
	unsigned short noCutGrid;
	unsigned short noCut;
	unsigned short Matrial;
	unsigned short Thick;
	unsigned short Mach;
}NO_CUT;



#define GRID_NOT_USED 6

#define WIRE_GRID_OFFADD 1
#define WIRE_GRID_OFFVAL 2
#define WIRE_GRID_OFFSET 3
#define WIRE_GRID_ANGLE 4
#define WIRE_GRID_TAPER 5
#define WIRE_GRID_FEED 6
#define WIRE_GRID_ELEC 7
#define WIRE_GRID_HEIGHT 8
#define WIRE_GRID_CUTMODE 9

#define WIRE_GRID_APP_TYPE 10
#define WIRE_GRID_APP_RADIUS 11
#define WIRE_GRID_APP_EXT_LNG 12
#define WIRE_GRID_APP_NOR_LNG 13
#define WIRE_GRID_APP_CODE 14
#define WIRE_GRID_RETRACT_TYPE 15
#define WIRE_GRID_RCT_RADIUS 16
#define WIRE_GRID_RCT_EXT_LNG 17
#define WIRE_GRID_RCT_NOR_LNG 18
#define WIRE_GRID_RCT_CODE 19
#define WIRE_GRID_INCONER_TYPE 20
#define WIRE_GRID_OUTCONER_TYPE 22
#define WIRE_GRID_STRIPER_TYPE 24


#define NO_MAX_APP_TYPE 6
#define NO_MAX_RCT_TYPE 6
#define NO_MAX_INCONER_TYPE 7
#define NO_MAX_OUTCONER_TYPE 5
#define NO_RELATION 5

#define FIX_COLOR RGB(0,0,50)
#define APP_COLOR RGB(0,0x80,0)
#define APP_COLOR_ANGLE RGB(0x80,0,0)
#define RCT_COLOR RGB(0x80,0x80,0)
#define NO_ROW_DOUBLE 13
#define NO_ROW_STR 11
#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
#include "../mydraw/WireSetInfor.h"

/////////////////////////////////////////////////////////////////////////////
// 
class CWireSetInfor;
class  EMTIO_EXPORT CWireGridCtrl : public CGridCtrl
{
// Construction
public:
	CWireGridCtrl();

// Attributes
public:
//	int m_nCurrentRow;
	int m_nClickRow;
	CStringArray m_aOffset;
	CStringArray m_aTaper;
	CStringArray m_aCutMode;
	int m_iMode;
	int m_nCurrentRow;
	CWireSetInfor * m_pWireInfor;
	CInPlaceImageList * m_pInPlaceImg;
// Operations
	private:
//	CToolBar *m_toolbar;

public:
	BOOL ShowImageSelBar(CPoint point);

// Overrides
protected:
  virtual void CreateInPlaceEditControl(CRect& rect, DWORD dwStyle, UINT nID,
                                          int nRow, int nCol, LPCTSTR szText, int nChar);

// Implementation
public:
	virtual ~CWireGridCtrl();
	virtual void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);

	void SetCell(int nRow, int nCol, double value);
	void SetCell(int nRow, int nCol, CString str);
	void SetCellColor(int nRow, int nCol, int i);
	CString SetItemDouble(int nRow,int nCol,double value);
	void SetDisableColor(int nNo);
	void SetItemTextInt(int nRow,int nCol,int value);
	CString GetCellText(int nRow, int nCol);
	void Redraw();
	void RepleaceData(NO_CUT source,NO_CUT target);
	void Load1stData(int cnt,int no,int mt,int th,int mch);
	void Adjust1stBase(int nRow,int nCol);
	void AdjustInOutStrip(int no);


	// Generated message map functions
protected:
	//{{AFX_MSG(CLayerGridCtrl)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	afx_msg void OnImageSel(UINT nID);

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIREGRIDCTRL_H__974DC857_7805_11D3_B2E8_00001CD3E917__INCLUDED_)
