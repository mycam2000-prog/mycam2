#pragma once

// CNcListBar : right-docked pane that lists the loaded NC file, one row per
// CL element. During an NC trace the current element is highlighted here, and
// clicking a row jumps the 3D trace to that element (two-way sync).

class CCl_Ele;

#define IDC_NC_LISTBOX 1

// Owner-drawn list box: colors an NC block by its G-code ??G02 (arc CW) red,
// G03 (arc CCW) green, everything else the default text color. Color is
// derived from the row text, so item-data stays free for the CCl_Ele* map.
class CNcColorListBox : public CListBox
{
public:
	CNcColorListBox(){}
	virtual ~CNcColorListBox(){}
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
};

class CNcListBar : public CDockablePane
{
	DECLARE_DYNAMIC(CNcListBar)

public:
	CNcListBar();
	virtual ~CNcListBar();

protected:
	CNcColorListBox m_list;   // one row per CL element, G-code colored
	CPtrArray m_eleArr;       // row index -> CCl_Ele*
	bool m_bSelfSelect;       // guard so programmatic SetCurSel does not echo back

public:
	void AdjustLayout();
	void FillFromHead(CCl_Ele * pHead);   // rebuild list from the element chain
	void SelectByEle(CCl_Ele * pEle);     // highlight the row for pEle
	void ClearList();
	void SetTitle(LPCTSTR lpszPath);      // append the NC file name to the caption

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnSelChange();
	afx_msg void OnDblClk();
};
