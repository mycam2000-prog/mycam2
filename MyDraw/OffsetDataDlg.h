#if !defined(AFX_OFFSETDATADLG_H__CFA7F35E_F616_45B3_A5EC_F3F1768D3B92__INCLUDED_)
#define AFX_OFFSETDATADLG_H__CFA7F35E_F616_45B3_A5EC_F3F1768D3B92__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OffsetDataDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// COffsetDataDlg dialog
#include "../gridctrl_src/GridCtrl.h"

#include "resource.h"

#define OFF_MAX_COLUMN 10
#define OFF_MAX_ROW 100  /*NO_OFFSET_ARR / OFF_MAX_COLUMN*/
class DRAW_EXPORT COffsetDataDlg : public CDialog
{
// Construction
public:
	COffsetDataDlg(double * pd,BOOL bView,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(COffsetDataDlg)
	enum { IDD = IDD_OFFSET_DATA };
	BOOL	m_bView;
	BOOL	m_bSave;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COffsetDataDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
private:
	CGridCtrl m_grid;
	double * m_poffdata;	
public:
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COffsetDataDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	void SetRowTitle();
	void SetColumnTitle();
	void SetColumn(int nCol);
	void CreateRow(int n);
	void SaveData();
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OFFSETDATADLG_H__CFA7F35E_F616_45B3_A5EC_F3F1768D3B92__INCLUDED_)
