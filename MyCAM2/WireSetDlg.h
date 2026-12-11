#if !defined(AFX_WIRESETDLG_H__1EF50CE1_F1BF_11D3_B398_00C026DD1A86__INCLUDED_)
#define AFX_WIRESETDLG_H__1EF50CE1_F1BF_11D3_B398_00C026DD1A86__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// WireSetDlg.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CWireSetDlg dialog
#include "WireGridCtrl.h"
#include "../mydraw/Wiresetinfor.h"
#include "colorbtn.h"
//#include "MFECToolTip.h"
//#include "ImageSelBar.h"
//#include "ToolbarDialog.h"
//#include "resource.h"

class CWireSetDlg : public CDialogEx
{
// Construction
public:
	CWireSetDlg(CWireSetInfor * pInfor,CString sName, int iMode, BOOL bSave, int nClose ,CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWireSetDlg)
	enum { IDD = IDD_WIRESET };
	CComboBox	m_nComboCutNo;
	CComboBox	m_nComboThick;
	CComboBox	m_nComboMach;
	double	m_dPause;
	int		m_Path;
	BOOL	m_bSaveAs;
	BOOL	m_bCoreless;
	double	m_dCoreStep;
	double	m_dCoreTotal;
	double	m_dCoreTol;
	BOOL	m_bAppRotate;
	double	m_dLand;
	int		m_Offset;
	CString	m_strPrint;
	int		m_nRad_InOut_Method;
	CString	m_s2ndEle;
	CString	m_s3rdEle;
	BOOL	m_bReturnHome;
	int		m_nSqcType;//가공순서
	BOOL	m_bSplit;
	BOOL	m_bCutoffApp;
	BOOL	m_bApp2nd;
	BOOL	m_bCutoffStop;
	BOOL	m_bUnderCut;
	BOOL	m_bCutoffLast;
	BOOL	m_bAppAngle;
	//}}AFX_DATA
	CColorButton	m_ColorBtn;
	CWireGridCtrl m_grid;
	CWireSetInfor * m_pWireSetInfor;
	CImageList m_ImageList;
	CString m_sName,m_strCornerIn,m_strCornerOut,m_strRepeat;
	int m_color;
	int m_iMode; // 0=close,1=open,2=eidt
	BOOL m_bSave,m_bTwoBlock;
	int m_Repeat,m_nClose;
	int m_noGrid;
	double m_dRadPlus,m_dRemoveRadBolok,m_dAutoOverCut;
//	int m_nMachMode;
//	CImageSelBar& GetImageSelBar() { return m_imageSelBar; }
//	BOOL CreateImageSelBar();

private:
//	CImageSelBar m_imageSelBar;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWireSetDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;
	COLORREF G_arrRGB[64];
	// Generated message map functions
	//{{AFX_MSG(CWireSetDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnPathOneway();
	afx_msg void OnPathZigzag();
	afx_msg void OnRZigzagrest();
	afx_msg void OnChkCoreless();
	afx_msg void OnKillfocusRestDist2();
	virtual void OnOK();
	afx_msg void OnAppLeft();
	afx_msg void OnAppRight();
	afx_msg void OnPaint();
	afx_msg void OnColorBtn();
	afx_msg void OnPathAutoZigzag();
	afx_msg void OnPathAutoOneway();
	afx_msg void OnSelchangeComboWireinfoMach();
	afx_msg void OnSelchangeComboWireinfoThick();
	afx_msg void OnSelchangeComboCutno();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnChkApprotate();
	afx_msg void OnBtnApprycnd();
	afx_msg void OnApp2nd();
	afx_msg void OnBtnLoad1st();
	//}}AFX_MSG
//	void SetRow();
	void SetGridData();
	void SetHeaderData();
	void SetColumn(int nRow);
	void HeadUpdate();
	void OnInitDialogButton();
	void Reset();
	void SetComboThickData();
	void SelchangeMachineGrid(int nRow);
	void OnInitCondition(BOOL bAll = FALSE);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIRESETDLG_H__1EF50CE1_F1BF_11D3_B398_00C026DD1A86__INCLUDED_)
