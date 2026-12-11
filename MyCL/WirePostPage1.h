#if !defined(AFX_WIREPOSTPAGE1_H__76D5147D_6FC5_4550_8961_3F32D4BA9945__INCLUDED_)
#define AFX_WIREPOSTPAGE1_H__76D5147D_6FC5_4550_8961_3F32D4BA9945__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WirePostPage1.h : header file
//

#define NO_MAX_MACHINE 5
#define MACH_NORMAL 0
#define MACH_CHARMILL_CMD 1
#define MACH_DRILL 3

#include "wiredef.h"
#include "resource.h"
#include <math.h>

/////////////////////////////////////////////////////////////////////////////
// CWirePostPage1 dialog

class CWirePostPage1 : public CDialogEx
{
// Construction
public:
	void UpDate(BOOL bSave = FALSE);
	CWirePostPage1(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWirePostPage1)
	enum { IDD = IDD_WIREPOST_PAGE1 };
	int		m_iAbs;
	int		m_iSqc;
//	BOOL	m_bAutoCut;
	int		m_iHeader;
	CString	m_strCmt;
	CString	m_sCutHgt;
	BOOL	m_bCutLength;
	BOOL	m_bModal;
	double	m_dMoldHgt;
	BOOL	m_bOptStop;
//	BOOL	m_bPauseGrp;
//	BOOL	m_bPauseLast;
	double	m_dPgmHgt;
	BOOL	m_bOneAxis;
	int		m_iPrgNo;
	CString	m_sRpdHgt;
	BOOL	m_bSplit;
	int		m_iSqcInc;
	int		m_iSqcNo;
	BOOL	m_bChkCompansation;
	BOOL	m_b1stcut;
	BOOL m_bPrint_ZHeight;
	BOOL m_bCutpnh;
	//}}AFX_DATA
	int m_iMachType,m_nMode;
	CString m_strFile,m_strHead;
  CStringArray * m_psHeaderArr;
	MACH_LIST * m_pList;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWirePostPage1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	int GetSequeanceNo(){return m_iSqcNo;} 
	int GetSequeanceIncrNo(){return m_iSqcInc;} 
	int GetCutOutputMode(){return m_iSqc;} 
	BOOL IsOptionalStop(){return m_bOptStop;}
	BOOL IsAbsolutMode(){return (m_iAbs == 0) ? TRUE : FALSE;}
	void SetMachineName();

	double GetHeightZ1(){return m_dMoldHgt;}
	double GetHeightZ5(){return m_dPgmHgt;}
	double GetProductHeight(){return m_dMoldHgt;}
	double GetCutHeight(){return m_dMoldHgt + _tstof(m_sCutHgt);}
	double GetMoveHeight(){return m_dMoldHgt + _tstof(m_sRpdHgt);}
	double GetRapidMoveHeight(){return _tstof(m_sRpdHgt);}
	double GetCutMoveHeight(){return _tstof(m_sCutHgt);}
//	double GetMinAngle(){return m_dMoldHgt;}
//	double GetMaxAngle(){return m_dPgmHgt;}
	double GetDecreaseLength();
	double GetDecreaseFeed(){return fabs(_tstof(m_sCutHgt));}
	int GetDecreaseStep(){return int(fabs(m_dMoldHgt));}
	double GetWaterSkipRadius(){return m_dPgmHgt;}
	double GetReferenceHeight(){return m_dPgmHgt;}
	int GetDecreaseRadius(int type, double dfeed, double rad);

	CString GetAppString(){return m_sRpdHgt;}
	CString GetRetractString(){return m_sCutHgt;}
	double GetFeedControlMaxRadius(){return m_dMoldHgt;}
	BOOL IsIncreaseMode(){return (m_iAbs == 0) ? TRUE : FALSE;}
	void OnUpdateDialog();
	void OnEnableWindowMachType();

	BOOL IsInsertCompansationCode(){return (m_bChkCompansation == 1) ? TRUE : FALSE;}
	BOOL IsSplitOutput(){return (m_bSplit == 1) ? TRUE : FALSE;}
	BOOL IsCoreCutAfterPunchCut(){return m_bCutpnh;}

protected:

	// Generated message map functions
	//{{AFX_MSG(CWirePostPage1)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeComboHeader();
	afx_msg void OnKillfocusCutHgt();
	afx_msg void OnChangeCutHgt();
	afx_msg void OnMachSel(UINT nID);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	void CWirePostPage1::SetParameter();

public:
	int m_nThread;
	afx_msg void OnDestroy();
	afx_msg void OnClose();
	BOOL m_bWindow_Only;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIREPOSTPAGE1_H__76D5147D_6FC5_4550_8961_3F32D4BA9945__INCLUDED_)
