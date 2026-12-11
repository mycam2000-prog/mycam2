#if !defined(AFX_WIREPOSTPARAMPAGE_H__006B5A56_5164_43AE_AD6D_24E9994FA2F5__INCLUDED_)
#define AFX_WIREPOSTPARAMPAGE_H__006B5A56_5164_43AE_AD6D_24E9994FA2F5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WirepostParamPage.h : header file
//
#include "wiredef.h"
#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CWirepostParamPage dialog

class CWirePostParamPage : public CDialogEx
{
// Construction
public:
	CWirePostParamPage(CWnd* pParent = NULL);   // standard constructor

	void UpDate(BOOL bSave = FALSE);
// Dialog Data
	//{{AFX_DATA(CWirepostParamPage)
	enum { IDD = IDD_WIREPOST_PARAM_PAGE };
	BOOL	m_bParamOrigin;
	int		m_iParamEleNo;
	int		m_iParamOffNo;
	int		m_iParamSqcNo;
	int		m_iParamPgmNo;
	BOOL	m_bParamPoint;
	int		m_iParamPointNo;
	int		m_iMachType;
	BOOL	m_bParamSamePosi;
	BOOL	m_bRapidSqcOutput;
	BOOL	m_bHomeReturn;
	BOOL	m_bToolagre;
	double	m_dMaxRad;
	BOOL	m_bPunchCutoff;
	BOOL	m_bWriteCircleInfo;
	BOOL	m_bSplitNumber;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWirepostParamPage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	afx_msg void OnLoadPostName(UINT nID);

	// Generated message map functions
	//{{AFX_MSG(CWirepostParamPage)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	MACH_LIST * m_pList;
	HWND m_hwndParent;
	void SetHWNDParent(HWND hwnd){m_hwndParent = hwnd;}
	BOOL m_bWriteCurLayer;
	BOOL m_b4AxisSplit;
	BOOL m_bRemoveBlank;
	CString m_sRapid_code;
	CString m_sRapid_code_rct;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIREPOSTPARAMPAGE_H__006B5A56_5164_43AE_AD6D_24E9994FA2F5__INCLUDED_)
