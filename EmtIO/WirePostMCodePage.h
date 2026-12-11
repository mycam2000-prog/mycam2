#if !defined(AFX_WIREPOSTMCODEPAGE_H__7157534C_0720_4257_837C_0B72FA0E2436__INCLUDED_)
#define AFX_WIREPOSTMCODEPAGE_H__7157534C_0720_4257_837C_0B72FA0E2436__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WirePostMCodePage.h : header file
//
#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CWirePostMCodePage dialog

class EMTIO_EXPORT CWirePostMCodePage : public CDialogEx
{
// Construction
public:
	void UpDate(BOOL bSave = FALSE);
	CWirePostMCodePage(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWirePostMCodePage)
	enum { IDD = IDD_WIREPOST_MCODE_PAGE };
	CString	m_strPause_1;
	CString	m_strPause_2;
	CString	m_strPause_3;
	CString	m_strAutoCut;
	CString	m_strPunchCut;
	CString	m_strManualCut;
	CString	m_strManualThread;
	CString	m_strAutoThread;
	CString	m_strAuto1st;
	CString	m_strAutoCut_2;
	CString	m_strAutoThread_2;
	CString	m_str4AxisApply;
	CString	m_str4AxisRemove;
	CString	m_strWaterJetApply;
	CString	m_strWaterJetRemove;
	CString	m_strAgieSShead;
	CString	m_strAgieSSTail;
	CString	m_strAgieSwap;
	CString	m_strMCodeDefHead;
	CString	m_strMCodeDefMid;
	CString	m_strMCodeDefTail;
	CString	m_strBlockHead;
	CString	m_strBlockTail;
	CString	m_sNameDrill;
	CString	m_sNameNC;
	CString	m_sAngleHead;
	CString	m_sAngleTail;
	CString	m_sInitCode;
	CString	m_sInitCode2nd;
	int		m_iAngPosi;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWirePostMCodePage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWirePostMCodePage)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIREPOSTMCODEPAGE_H__7157534C_0720_4257_837C_0B72FA0E2436__INCLUDED_)
