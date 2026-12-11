// Generic picker - modelled after CColorPicker by C Maunder, Some code ripped off, most new,

#pragma once

// include a few macros from windowx.h - which sadly does not work with MFC if you include it wholesale
#ifndef _INC_WINDOWSX
#define GET_X_LPARAM(lp)                        ((int)(short)LOWORD(lp))
#define GET_Y_LPARAM(lp)                        ((int)(short)HIWORD(lp))
#endif

#define LPARAMFROMPOINTS(l)       (*((LPARAM *)&(l)))

class CGenericPickerWire : public CButton
{
public:
	CGenericPickerWire();
    DECLARE_DYNAMIC(CGenericPickerWire);

protected:
	POINTS GetCurSel () const;
	void SetCurSel (POINTS ptCurSel);


	struct DrawItemSubStruct
	{
		CRect	rcItem;
		CDC		*pDC;
		int		nRow;
		int		nColumn;
		BOOL	bSelected;
		DrawItemSubStruct ()	{ memset (this, 0, sizeof (DrawItemSubStruct)); }
	};

	// Must implement these
	virtual void MeasureSubItem(CSize &mis) = 0;
	virtual void DrawSubItem(const DrawItemSubStruct &dis) = 0;
	virtual void	DrawSubItemTxt (CDC * pDC,CRect rect,UINT state,POINTS ptCur,CString strText){};
	virtual BOOL ShowDefaultItem () const = 0;
	virtual int	GetColumns () const = 0;
	virtual int	GetRows () const = 0;
	virtual BOOL IsCellValid (int nCol, int nRow) const { return TRUE; }
	void SetWindowSize();

	void NotifyParent (WORD wCode);


	COLORREF m_col_text;;
  CRect   m_ArrowRect;
	BOOL	m_bActive;
	POINTS	m_ptCurrent;

public:
		COLORREF CalcComplemental(COLORREF clr);
    afx_msg BOOL OnClicked();
		void SetTextColor(COLORREF clr){m_col_text = clr;}
    virtual void PreSubclassWindow();

protected:
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);

    afx_msg LONG OnSelEndOK(UINT lParam, LONG wParam);
    afx_msg LONG OnSelEndCancel(UINT lParam, LONG wParam);
    afx_msg LONG OnSelChange(UINT lParam, LONG wParam);
//    afx_msg BOOL OnClicked();
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

    DECLARE_MESSAGE_MAP();

	friend class CGenericPickerPopupWire;
};


////////////////////////////////////////////////
////
////
/////////////////////////////////////////////////
class CGenericPickerPopupWire : public CWnd
{
	// Construction
public:
	CGenericPickerPopupWire(void);
	CGenericPickerPopupWire (CPoint p, POINTS ptCurSel, /*POINTS ptDefaultSelection,*/ CGenericPickerWire* pParent, LPARAM lCallback);
	virtual ~CGenericPickerPopupWire(void);
	//virtual void Initialise();
	
protected:
	CGenericPickerWire *m_pParent;
	POINTS			m_ptCurSel;
	LPARAM			m_lCallback;
	CRect			m_WindowRect;
	CSize			m_szSubItem;
	CSize			m_Margins;
	
    BOOL Create(CPoint p, POINTS ptCurSel, CGenericPickerWire* pParentWnd, LPARAM lCallback); // nCtrlID added by Iain Clarke
    void SetWindowSize();
    void EndSelection(int nMessage);
	
    DECLARE_MESSAGE_MAP();
	
    afx_msg void OnNcDestroy();
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnPaint();
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
//	afx_msg void OnActivateApp(BOOL bActive, HTASK hTask);
#if    _MFC_VER <= 0x0600
afx_msg void OnActivateApp(BOOL bActive, HTASK hTask);
#else
afx_msg void OnActivateApp( BOOL bActive, DWORD dwThreadID );
#endif
 
	
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

