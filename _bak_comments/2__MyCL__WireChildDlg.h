#pragma once
#include "resource.h"
#include "LangManager.h"
#include "EditableListBox.h"

#define		WM_APP_SET_CUT_MODE			( WM_APP + 04110 )
enum MAIN_MAGNET { MAIN_NULL, MAIN_TOP, MAIN_RIGHT, MAIN_LEFT, MAIN_BOTTOM };
enum NO_WCHD_MSG { CHANGE_THICK, SAVE_CND, SAVEAS_CND, CHANGE_CND,COPY_CND,PASTE_CND,LBUTTON_DLCLICK,OVERWRITE_CND};
// CWireChildDlg ��ȭ �����Դϴ�.

class CWireChildDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CWireChildDlg)

public:
	CPoint m_ptOld;
	CRect m_rect;

	int m_nMagnetType,m_noRepeat;
	TCHAR  *** m_pCutName;
	CWireChildDlg(CWnd* pParent = NULL);   // ǥ�� �������Դϴ�.
	virtual ~CWireChildDlg();

// ��ȭ ���� �������Դϴ�.
	enum { IDD = IDD_WIRE_NAME_LIST };
	CEditableListBox m_ListEditable;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV �����Դϴ�.

	DECLARE_MESSAGE_MAP()
	int m_ncombo;

public:
	CString m_NameCopy;
	bool m_bCopy;

	void SetCchangeList(CString str);
	void SetSelectItem(int noCut,int noMat,int noThk,BOOL balways = FALSE);
	void SetListBox(int no);
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();
//	afx_msg void OnWindowPosChanging(WINDOWPOS* lpwndpos);
//	afx_msg void OnWindowPosChanged(WINDOWPOS* lpwndpos);
	afx_msg LRESULT OnListBoxItemEdited(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnChangeItem(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLButtonDbClick(WPARAM wParam, LPARAM lParam);
	afx_msg void OnSelchangeList();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
//	virtual void OnOK();
	CComboBox m_ListInw;
	CButton m_btn_Copy;
	afx_msg void OnClickedCndCopy();
	afx_msg void OnClickedWsetchdSaveas();
	afx_msg void OnClickedWsetchdSave();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnClickedCndPaste();
	afx_msg void OnClose();
	afx_msg void OnDestroy();

	CString GetNameCondition();
	CString GetNameGroup();
};
