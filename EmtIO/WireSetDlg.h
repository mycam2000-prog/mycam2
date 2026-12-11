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
#include "../mydraw/cl_group.h"
//#include "colorbtn.h"
//#include "EjectPinDlg.h"
#include "DefaultColourPicker.h"
#include "WireChildDlg.h"


class EMTIO_EXPORT CWireSetDlg : public CDialogEx
{
// Construction
public:
	CRect m_rect;
	CPoint m_ptOld;
	CWireChildDlg * m_pChild;

	CWireSetDlg(CWireSetInfor * pOrigin, CWireData * pData,CString sName, int iMode, int nClose ,CWnd* pParent = NULL);   // standard constructor
//	virtual ~CWireSetDlg();

// Dialog Data
	//{{AFX_DATA(CWireSetDlg)
	enum { IDD = IDD_WIRESET };
	CComboBox	m_nComboCutNo;
	CComboBox	m_nComboThick;
	CComboBox	m_nComboMach;
	CComboBox m_nComboMatrial;

	CWireSetInfor * m_pInforOrg;
	CWireData * m_pWireData;//,* m_pBackup;
	CString m_inwFileName,m_nameTitle;

	double	m_dPause;
	int		m_Path,m_noMach,m_noMatrial,m_noThick,m_noCut;
	int		m_noOldCut,m_noOldMach,m_noOldMatrial,m_nOldThick;
	BOOL	m_bCoreless,m_bMouse,m_bApply;
	double	m_dCoreStep;
	double	m_dCoreTotal;
	double	m_dCoreTol;
	BOOL	m_bAppRotate;
	int		m_Offset;
	CString	m_szPauseCode;
	int		m_nRad_InOut_Method;
	CString	m_s2ndEle,m_slng2ndEle;
	CString	m_s3rdEle,m_slng3rdEle;
	BOOL	m_bReturnHome;
	int		m_nSqcType;//가공순서
	int	m_nCutoffApp;
	BOOL	m_bApp2nd;
	BOOL	m_bUnderCut;
	BOOL	m_bSplit;
	BOOL m_bSave;
	CString m_stLand,m_stClearance,m_szComment;
	BOOL m_bReturn_Zero;
//	BOOL	m_bAppAngle;
	BOOL m_bPunchStart,m_bBridgeEnd;
	BOOL	m_bApplyOff;
	//}}AFX_DATA
//	CColorButton	m_ColorBtn;
	CPickerDefaultColour m_ColorButton;
	CWireGridCtrl m_grid;
	CImageList m_ImageList;
	CString m_sName,m_strCornerIn,m_strCornerOut,m_strRepeat;
	int m_color;
	int m_iMode; // 0=close,1=open,2=eidt
	BOOL m_bTwoBlock;
	int m_Repeat,m_nClose;
	int m_noGrid;
	double m_dRadPlus,m_dRemoveRadBolok,m_dAutoOverCut;
	double m_dDist_Off;
	double m_dDist_Join;
	double m_Ht_Z1;
	double m_Ht_Z2;
	double m_Ht_Z5;
	double m_dHt_PD;
	double m_dLngBrg;
	int m_nCodeBefor_Rct;
	int m_nThread,m_bPause;
//	int m_nMachMode;
//	CImageSelBar& GetImageSelBar() { return m_imageSelBar; }
//	BOOL CreateImageSelBar();

private:
//	CImageSelBar m_imageSelBar;
	int ResetColor(COLORREF color);
	CString  FilterMachineName(int no,CString str);
	NO_CUT m_noCutData;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWireSetDlg)
	public:

	BOOL InitChildWnd();
	void			AdjustChildWndPos();

	CPickerDefaultColour * GetColorButton(){return & m_ColorButton;}
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;
//	COLORREF G_arrRGB[64];
	// Generated message map functions
	//{{AFX_MSG(CWireSetDlg)

	virtual BOOL OnInitDialog();
	afx_msg void OnChkCoreless();
	afx_msg void OnKillfocusRestDist2();
	virtual void OnOK();
	afx_msg void OnSetColor();
	afx_msg void OnAppLeft(UINT nID);
	afx_msg void OnPunchStart();
	afx_msg void OnSetPause();
	afx_msg void OnPunchOffset();
	afx_msg void OnPunchNormalZero();
	afx_msg void OnPaint();
	afx_msg void OnSelchangeComboWireinfoMach();
	afx_msg void OnSelchangeComboWireinfoThick();
	afx_msg void OnSelchangeComboWireinfoMatrial();
	afx_msg void OnSelchangeComboCutno();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnChkApprotate();
	afx_msg void OnBtnApprycnd();
	afx_msg void OnBtnOffsetRevsers();
	afx_msg void OnBtnLoadEjectPinDlg();
	afx_msg void OnApp2nd();
	afx_msg void OnCutoffApp();
	afx_msg void OnStopBeforHome();
	afx_msg void OnReturnHome();
	afx_msg void OnUnderCut();
	afx_msg void OnBtnLoad1st();
	afx_msg void OnSplitPunch();
//	afx_msg void OnApplyAngle();
	afx_msg void OnEdge_Per(UINT ID);
	afx_msg void OnPath(UINT ID);
	afx_msg void OnClickedRadSqcall(UINT ID);
	afx_msg void OnThreadType(UINT ID);
	afx_msg void OnReturn_BeforeHome(UINT ID);
	afx_msg LRESULT OnSetMode(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
//	void SetRow();
	void AutoCutBotton();
	void CorelessBotton(BOOL bOn);
	void RepleaceData(NO_CUT source,NO_CUT target);
	void OnPathOneway();
	void OnPathZigzag();
	void OnRZigzagrest();
	void OnPathAutoZigzag();
	void OnPathAutoOneway();
	void SetGridData();
	void SetHeaderData();
	void SetColumn(int nRow);
	void HeadUpdate();
//	void OnInitDialogButton();
	void Reset();
	void SetComboThickData();
	void SetComboMachineData();
	void SetComboMatrialData();
	void SelchangeMachineGrid(int nRow);
	void Reset_GUI(BOOL bRedraw = TRUE);
	BOOL InitGridSet();

public:
	virtual void OnCancel();
	afx_msg void OnWindowPosChanged(WINDOWPOS* lpwndpos);
	afx_msg void OnKillfocusHeightZ1();
	afx_msg void OnKillfocusLngMBrg();
	afx_msg void OnClickedApplyOffset();
	afx_msg void OnClickedLoadOffset();
	afx_msg void OnClickedChgColorBnt();
	afx_msg void OnDestroy();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIRESETDLG_H__1EF50CE1_F1BF_11D3_B398_00C026DD1A86__INCLUDED_)
