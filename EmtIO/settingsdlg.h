#if !defined(AFX_SETTINGSDLG_H__7462EC16_9762_11D3_B2FD_00001CD3E917__INCLUDED_)
#define AFX_SETTINGSDLG_H__7462EC16_9762_11D3_B2FD_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SettingsDlg.h : header file
//

#include "DNCComm.h"
#include "MachineArray.h"
#include "../GridCtrl_src/GridCtrl.h"

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CSettingsDlg dialog
/*
class  EMTIO_EXPORT CSettingGridCtrl : public CGridCtrl
{
public:
	CSettingGridCtrl();
	virtual ~CSettingGridCtrl();
};
*/
class  CSettingsDlg : public CDialog
{
// Construction
public:
	void UpdateGridItem(int nRow, CDNCComm& comm);
	void UpdateControls(int nRow);
	CSettingsDlg(CMachineArray& machines, CWnd* pParent = NULL);   // standard constructor

	CMachineArray& m_machines; 

// Dialog Data
	//{{AFX_DATA(CSettingsDlg)
	enum { IDD = IDD_SETTINGS };
	CComboBox	m_bufferSize;
	CComboBox	m_baudrate;
	BOOL	m_bWait;
	int		m_nStartCode;
	int		m_nDelay;
	int		m_nEOT;
	int		m_nParity;
	int		m_nStopBits;
	int		m_nDataBits;
	int		m_nFlowControl;
	CString	m_ext;
	CString	m_name;
	BOOL	m_bRepeat;
	BOOL	m_bFinishWait;
	BOOL m_bParityon;
	//}}AFX_DATA
	CGridCtrl m_grid;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSettingsDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSettingsDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSettingsApply();
	//}}AFX_MSG
	afx_msg void OnItemChangedGrid(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
public:
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SETTINGSDLG_H__7462EC16_9762_11D3_B2FD_00001CD3E917__INCLUDED_)
