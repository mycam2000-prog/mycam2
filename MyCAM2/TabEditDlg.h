// TabEditDlg.h : 탭 텍스트 에디터 다이얼로그
#pragma once

#include <afxcmn.h>
#include <richedit.h>

struct TAB_FILE
{
	CString  strPath;
	CString  strText;
	BOOL     bModified;
};

class CTabEditDlg : public CDialog
{
	DECLARE_DYNAMIC(CTabEditDlg)

public:
	CTabEditDlg(CWnd* pParent = NULL);
	virtual ~CTabEditDlg();

	enum { IDD = IDD_TAB_EDIT };

	void     AddFile(LPCTSTR lpszPath);
	int      GetCurTab() const;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	virtual void OnOK() {}
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnTcnSelchange(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedOpen();
	afx_msg void OnBnClickedSave();
	afx_msg void OnBnClickedSaveAll();
	afx_msg void OnBnClickedClose();
	afx_msg void OnEnChangeEdit();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* pMMI);

	DECLARE_MESSAGE_MAP()

private:
	void LoadTab(int nTab);
	void SaveTab(int nTab);
	BOOL SaveFile(int nTab);
	void UpdateTabTitle(int nTab);
	void UpdateButtons();
	void Layout();

	// NC 코드 색 강조
	void ResetColor();
	void HighlightPrefix(LPCTSTR lpszPrefix, COLORREF cr);
	void HighlightAll(LPCTSTR lpszFind, COLORREF cr, BOOL bExact = FALSE);

	CTabCtrl        m_wndTab;
	CRichEditCtrl   m_wndEdit;
	CButton         m_btnOpen;
	CButton         m_btnSave;
	CButton         m_btnSaveAll;
	CButton         m_btnClose;

	CArray<TAB_FILE, TAB_FILE&> m_aTabs;

	int  m_nCurTab;
	BOOL m_bChanging;
};
