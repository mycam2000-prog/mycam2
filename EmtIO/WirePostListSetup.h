#if !defined(AFX_WIREPOSTLISTSETUP_H__C2839BFF_0D5E_4F2C_87E2_BDAFAE08DF66__INCLUDED_)
#define AFX_WIREPOSTLISTSETUP_H__C2839BFF_0D5E_4F2C_87E2_BDAFAE08DF66__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wirepostPage1.h"
#include "WirePostMCodePage.h"
#include "WirepostParamPage.h"
#include "wiredef.h"

#include "resource.h"

#define NOPRECMT 44
#define NO_ARR_2 20

#define WM_RESET_POST (WM_APP+1001)

// WirePostListSetup.h : header file
//
// This are some small helper macros to manage CDialogs as tab pages

// put this in the header file with numDialog = number of cdialogs pages
#define GfxTabSupport(numDialog)	CDialog * __gfxTabDialog[numDialog];

// used to set up the array of CDialog * with the pages pointer; see OnInitDialog for sample
#define GfxSetTabDialog(numDialog, pDialog)	__gfxTabDialog[numDialog] = (CDialog *) pDialog;

// used to insert tabs in the control; m_ctlTab is the tab control, nId the index of page
// and pText the label of the page; see OnInitDialog for sample
#define GfxAddTabItem(m_ctlTab, nId, pText)\
{\
	TC_ITEM TabCtrlItem;\
	TabCtrlItem.mask = TCIF_TEXT;\
	TabCtrlItem.pszText = pText;\
	m_ctlTab.InsertItem( nId, &TabCtrlItem );\
}

// called in the CTabCtrl OnSelChange to switch between pages
#define GfxSwitchTabDialog(numDialog, maxDialog)\
{\
	for (int __gfxT = 0; __gfxT < maxDialog; __gfxT++)\
	{\
		if (__gfxT == numDialog) \
			__gfxTabDialog[__gfxT]->ShowWindow(SW_SHOW); \
		else \
			__gfxTabDialog[__gfxT]->ShowWindow(SW_HIDE); \
	}\
}



/////////////////////////////////////////////////////////////////////////////
// CWirePostListSetup dialog

class EMTIO_EXPORT CWirePostListSetup : public CDialogEx
{
// Construction
public:
	CWirePostListSetup(int mode,CString strFile,CWnd* pParent=NULL);   // standard constructor

	enum { iNumDialog = 3};
	GfxTabSupport(iNumDialog);

	CWirePostPage1 m_dlgGeneral;
	CWirePostMCodePage m_dlgMCode;
	CWirePostParamPage m_dlgParamSheet;

// Dialog Data
	//{{AFX_DATA(CWirePostListSetup)
	enum { IDD = IDD_WIRE_POST };
	CTabCtrl	m_wndTab;
	BOOL	m_bEdit;
	BOOL m_bDBLoad;
	//}}AFX_DATA
	CString m_strFile;
	CString m_strcmt[NOPRECMT][NO_ARR_2][3];
	MACH_LIST m_List;
	BOOL m_bThread;
	int m_nMode,m_noPgm;;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWirePostListSetup)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CWirePostListSetup)
	afx_msg void OnSelchangeTab1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnPostsave();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnResetFile(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG
public:
	virtual BOOL OnInitDialog();
	void DefaultSave(CString fname);
	void OnUpdateDialog(BOOL bSave = FALSE);
	void OnUpDateDlg2Data();
	BOOL ReadParameterFile(CString sFineName);
	CString GetPostFileName(int no);
	int GetNoCheckPostName(){return m_List.Select;}
	void LoadPostFiles();
	void SetParameter(MACH_LIST *_mList);
	void SetParameterGeneral();
	void SetParameterMCode();
	void SetPostParamter();

	CString GetProgramCode()								{return m_strcmt[0][0][1];}
	CString GetSubProgramCode()							{return m_strcmt[0][3][1];}
	CString GetSubPGCallCode()							{return m_strcmt[0][2][1];}
	CString GetSubPGReturnCode()						{return m_strcmt[0][2][2];}
	CString GetSubPGReturnCodeInit()				{return m_strcmt[0][3][2];}
	CString GetMainSubSplitCode()						{return m_strcmt[0][4][1];}
	CString GetToolChangeReset(){return m_strcmt[0][5][0]+m_strcmt[0][5][1]+m_strcmt[0][5][2];}
	CString GetPreSetHeadCode()									{return m_strcmt[0][5][1];}
	CString GetMainInitialCode()									{return m_strcmt[23][5][1];}

	CString GetEOTCode()										{return m_strcmt[1][1][1];}
	CString GetToolHeadCode()								{return m_strcmt[1][2][1];}
	CString GetToolTailCode()								{return m_strcmt[1][2][0];}
	CString GetCommentHeadCode()						{return m_strcmt[1][3][1];}
	CString GetCommentTailCode()						{return m_strcmt[1][3][0];}
	CString GetTaperModeCode()								{return m_strcmt[1][4][1];}
	CString Get4AxisModeCode()								{return m_strcmt[1][4][2];}

	BOOL Is1stCuttingCode(){return m_dlgGeneral.m_b1stcut;}
	BOOL IsPrintZHeight(){return m_dlgGeneral.m_bPrint_ZHeight;}
	BOOL IsWriteCurLayer();
	BOOL IsRemoveBlank();


	CString GetUnitAbsIncr();
	CString GetPauseFirstCode()							{return m_dlgMCode.m_strPause_1;}
	CString GetPunchPauseCode()							{return m_strcmt[21][0][1];}
	CString GetPunchResStopCode()							{return m_dlgMCode.m_strPunchCut;}
	CString GetPauseStopCode()							{return m_dlgMCode.m_strPause_2;}
	CString GetLastStopCode()								{return m_dlgMCode.m_strPause_3;}
	CString GetEndStopCode()								{return m_strcmt[21][3][0];}
	int GetOutputMode()								{return _tstoi(m_strcmt[21][3][1]);}
	int GetAgieOutputMode()								{return _tstoi(m_strcmt[21][3][2]);}
	int IsWriteSamePosition()								{return _tstoi(m_strcmt[21][5][2]);}

	BOOL IsPeriodAngle()									  {return m_strcmt[21][4][2] == "1" ? TRUE : FALSE;}

	CString GetDefHeadOffCode(){return m_dlgMCode.m_strMCodeDefHead;}
	CString GetDefHeadEqualCode(){return m_dlgMCode.m_strMCodeDefMid;}
	CString GetDefHeadTailCode(){return m_dlgMCode.m_strMCodeDefTail;}

	int GetAnglePosiMode(){return m_dlgMCode.m_iAngPosi;}
	CString GetAngleHeadCode(){return m_dlgMCode.m_sAngleHead;}
	CString GetAngleTailCode(){return m_dlgMCode.m_sAngleTail;}
	CString GetInitialCode(){return m_dlgMCode.m_sInitCode;}
	CString GetInitialCode2nd(){return m_dlgMCode.m_sInitCode2nd;}

	BOOL IsLengthCut(){return (m_strcmt[21][6][1] == "1") ? TRUE : FALSE;}
	BOOL IsReturnSetPoint(){return (m_strcmt[21][18][1] == "1") ? FALSE : TRUE;}
	BOOL IsWriteRapidSequence(){return (m_strcmt[21][8][2] == "1") ? TRUE : FALSE;}
	BOOL IsWriteCircleInfo(){return (m_strcmt[20][5][2] == "1") ? FALSE : TRUE;}
	int GetControlID();
	BOOL IsWriteOriginPoint()									 {return m_dlgParamSheet.m_bParamOrigin;}
	BOOL IsSplit2File()									 {return m_dlgParamSheet.m_bSplitNumber;}
	BOOL IsHomeReturn()									 {return m_dlgParamSheet.m_bHomeReturn;}
	BOOL IsPunchCutoff()									 {return m_dlgParamSheet.m_bPunchCutoff;}
	int IsByConditionAutoCut()									 {return m_dlgGeneral.m_nThread == 0 ? FALSE : TRUE;}
	int IsAutoCut()				 {return m_dlgGeneral.m_nThread;}
	int GetProgramFormatNo()						 {return m_dlgParamSheet.m_iParamPgmNo;}
	int GetOffsetFormatNo()							 {return m_dlgParamSheet.m_iParamOffNo;}
	int GetElectronicFormatNo()					 {return m_dlgParamSheet.m_iParamEleNo;}
	int GetPeriodSize()									 {return m_dlgParamSheet.m_iParamPointNo;}
	BOOL GetZeroRelease()									  {return m_dlgParamSheet.m_bParamPoint == 1 ? TRUE : FALSE;}

	int GetSequanceFormatNo()								{return m_dlgParamSheet.m_iParamSqcNo;}
	CString GetSequanceSymbolHead()					{return m_strcmt[22][0][1];}
	CString GetSequanceSymbolTail()					{return m_strcmt[22][0][2];}
//	double GetDouble2211()									{return atof(_T(m_strcmt[22][1][1]));}
	BOOL IsRad2Line()									{return _tstoi(m_strcmt[22][1][1]);}
	double GetToleranceSplit()							{return _tstof(m_strcmt[22][1][2]);}
	CString GetOptionalStopCode()									{return m_strcmt[22][3][1];}
	BOOL Is4AxisArcNonSplit()									 {return m_strcmt[22][4][1] == "1" ? TRUE : FALSE;}
	CString GetNoMaxCutting()									 {return m_strcmt[22][5][2];}
	BOOL IsPeriod()									 {return (m_strcmt[22][6][1]) == "1" ? TRUE : FALSE;}
	CString GetAppendHeadBlock();
	CString GetAppendTailBlock() 								 {return m_strcmt[22][7][2];}
	int GetAgieWirtePeriode()									 {return _tstoi(m_strcmt[22][8][1]);}
	int GetAgieWirteMode()									 {return _tstoi(m_strcmt[22][8][2]);}
	CString GetInitName()							{CString str = m_strcmt[22][9][0]; str.TrimLeft(); return str;}
	CString GetRouterDrillTailCode() 								 {return m_strcmt[22][10][2];}
	BOOL GetRouterExellon(){return m_strcmt[21][19][1] == "0" ? TRUE : FALSE;}
	CString GetPresetData() {return (m_strcmt[22][9][1] == _T(" ") ? _T("") : m_strcmt[22][9][1]);}

	CString GetEOBCode()										{return m_strcmt[22][11][1];}
	BOOL GetNoReturnOriginPoint()					{return m_strcmt[22][15][1] == "1" ? TRUE : FALSE;}
	CString GetAgieAdjustSqcCode()					{return (m_strcmt[22][16][1]);}
	CString GetAgieAddBlockSkip()						{return (m_strcmt[22][16][2]);}
	CString GetCharmillDrvierName()					{return (m_strcmt[22][17][1]);}
	int GetMiscMode()										{return m_dlgGeneral.m_iMachType;}
	BOOL GetCornerControl()									{return GetMiscMode() == 2 ? TRUE : FALSE;}
	BOOL IsOneAxis() {return m_dlgGeneral.m_bOneAxis;}

/////////////////////////// Waterjet


/////////////////////////////
	double GetOriginPoint_X(){return _tstof(m_strcmt[23][6][1]);}
	double GetOriginPoint_Y(){return _tstof(m_strcmt[24][6][1]);}

	CString GetAutoCutStopCode()										{return m_dlgMCode.m_strAuto1st;}
	CString Get4AxisAttach()										{return m_dlgMCode.m_str4AxisApply;}
	CString Get4AxisDettach()										{return m_dlgMCode.m_str4AxisRemove;}


	CString GetHeadCommand(int row,int col)										{return m_strcmt[row][col][0];}
	CString GetPreCommand(int row,int col)										{return m_strcmt[row][col][1];}
	CString GetCommand(int row,int col)										{return m_strcmt[row][col][2];}

	CString GetBreakCode(int mode = -1);	
	CString GetThreadCode(int mode = -1);
	
	CString GetToolChangeCode(int toolNo);

	CString GetExtentionName()							{return m_dlgMCode.m_sNameNC;}
	CString GetDrillExtentionName()							{return m_dlgMCode.m_sNameDrill == _T("") ? _T(".nc"): m_dlgMCode.m_sNameDrill;}

	BOOL IsEdit(){return m_bEdit;}
	BOOL IsDBLoad(){return m_bDBLoad;}

//	CString GetExtentionName()							{return (m_strcmt[22][9][2]) == "" ? ".nc": _T(m_strcmt[22][9][2]);}
//	CString GetDrillExtentionName()							{return (m_strcmt[22][11][2]) == "" ? ".nc": _T(m_strcmt[22][11][2]);}

	DECLARE_MESSAGE_MAP()
	afx_msg void OnClose();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WIREPOSTLISTSETUP_H__C2839BFF_0D5E_4F2C_87E2_BDAFAE08DF66__INCLUDED_)
