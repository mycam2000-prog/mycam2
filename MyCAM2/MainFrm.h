// MainFrm.h : CMainFrame
//

#pragma once

#include "FileView.h"
#include "ClassView.h"
#include "MyBarView.h"

#include "DefaultColourPicker.h"
#include "MyComboLineButton.h"
#include "MessageBoxDlg.h"

#include "ImageSelBar.h"

#include "MachineArray.h"
#include "MyToolBar.h"
#include "MyMainToolBar.h"
#include "nclistbar.h"

extern CString g_strNewVerMsg;

#define NO_COMBO_LINETYPE 0
#define NO_COMBO_LINEWIDTH 1
#define NO_COMBO_LAYER 2
#define NO_COMBO_LINCOLOR 3
// 0 linetype,1 = linewidth, 2 = layer 3 = color
class CMyCAM2View;
class CMyCAM2Doc;
class CMyToolBar;

class CMainFrame : public CMDIFrameWndEx
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame();

public:

public:
	HWND m_hwndMessage;
	int m_autosavetime;
	DWORD m_dwLastCrashSave;
	CMachineArray m_machines;
	CPtrList m_pClipBoard;
	BOOL m_bItemMaskTools;
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL);
	virtual BOOL OnEraseMDIClientBackground(CDC* pDC);

	virtual void GetMessageString(UINT nID, CString& rMessage) const;
// MainFrm.h  (public ¶Ç´Â protected)
// Provide English tooltip text for toolbar buttons (incl. flyout popups)
	// when a non-Korean language is active.
	virtual BOOL GetToolbarButtonToolTipText(CMFCToolBarButton* pButton, CString& strTTText);
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
	void CMainFrame::SetItemMaskUI(BOOL rt);

public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
	CMyCAM2Doc * m_pDoc;
//	CMyCAM2View * m_pView;

public:
	CMyBarView        m_wndMyBarView;
	CPtrList m_listChild;
	CMessageBoxDlg  * m_pMsgBoxDlg;
	CNcListBar m_wndNcListBar;

private:
	CBitmap m_bitmap;             // The background bitmap
	CSize m_sizeImage;            // Cache the image size;
protected:  
	CMFCMenuBar          m_wndMenuBar;
	CMyToolBar        m_wndToolBar;
	CMFCStatusBar     m_wndStatusBar;
	CMFCToolBarImages m_UserImages;
//	CFileView         m_wndFileView;
//	CClassView        m_wndClassView;
	CMyToolBar        m_wndLayerBar;
	CMyToolBar        m_wndToolBarDraw;
	CMyMainToolBar    m_wndMainDraw;
	CMyMainToolBar    m_wndEditMain;
	CMyMainToolBar    m_wndWireMain;

	CMyToolBar        m_wndToolBarEdit;
	CMyToolBar        m_wndToolBarArray;
	CMyToolBar        m_wndToolBarTrim;
	CMyToolBar        m_wndToolBarMisc;
	CMyToolBar        m_wndToolItemMask;
//	CMyToolBar        m_wndToolDim;
	CMyToolBar        m_wndTool_tool;

	CMyToolBar        m_wndToolBarSnap;
	CMyToolBar        m_wndToolSelect;

	CMyToolBar        m_wndToolBarWire;
	CMyToolBar        m_wndToolTrace;
	CMyToolBar        m_wndToolWireEdit;
	CMyToolBar        m_wndToolWireModify;

#ifdef _WIRE_
	CMyToolBar        m_wndToolWireInsert;
#endif


//	CImageSelBar			m_wndSubTool;
	CPickerDefaultColour m_ColorBtn;

public:
// multi lang
	void OnInitMenuPopup(CMenu* pPopupMenu, UINT nIndex, BOOL bSysMenu);
	afx_msg void OnLangSelect();
	void ApplyLanguageToUI();
//	afx_msg LRESULT OnLangApply(WPARAM wParam, LPARAM lParam);
///////////////////////////////
	CMFCToolBar*	GetToolBar(int mode);
	void RemoveClipBoard();

	BOOL SetBitMap(LPCTSTR lpszFileName);
	BOOL SetBitMap(CBitmap* bmIn);
	BOOL SetBitMap(UINT nBitmapID);
//	CImageSelBar& GetImageSelBar() { return m_wndSubTool; }
//void DockControlBar(CControlBar* pBar, CControlBar* pBarBase = NULL);
	void HideButton(CMFCToolBar* pToolBar, int nID, bool bHide);

	void SetMessageHandleWnd(HWND hwnd){m_hwndMessage = hwnd;}
	void SetInputWnd(HWND hwnd);
	HWND GetMessageHandleWnd(){return m_hwndMessage;}
	CPickerDefaultColour * GetColorButton(){return & m_ColorBtn;}
////////////////////
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnWindowManager();
	afx_msg void OnViewCustomize();
	afx_msg LRESULT OnToolbarCreateNew(WPARAM wp, LPARAM lp);
	afx_msg LRESULT OnToolbarReset(WPARAM,LPARAM);
	afx_msg LRESULT OnMyActivateView(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnMyDrawGroupCopy(WPARAM wParam, LPARAM lParam);

	afx_msg LRESULT OnMyViewHandle(WPARAM wParam, LPARAM lParam);
	afx_msg void OnApplicationLook(UINT id);
	afx_msg void OnUpdateApplicationLook(CCmdUI* pCmdUI);
	afx_msg void OnUpdateItemMaskTools(CCmdUI* pCmdUI);
  afx_msg LRESULT OnNewVersionNotify(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCloseSplash(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnRestoreFiles(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

	BOOL CreateDockingWindows();
	void SetDockingWindowIcons(BOOL bHiColorIcons);
	afx_msg void OnCbnSelchangeMyCombo_LineType();
	afx_msg void OnCbnSelchangeMyCombo_LineWidth();
	afx_msg void OnCbnSelchangeMyCombo_Layer();

	BOOL CreateImageSelBar();
	void LocateToolBar(CFrameWnd *pFW, CToolBar *pBar1, CToolBar *pBar2);

private :
  void DockControlBarLeftOf(CToolBar* Bar,CToolBar* LeftOf);
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnClose();
	void OnChangeLayerCombo(int no);
	void ResetLayer();
	afx_msg void OnLayerSet();
	afx_msg void OnFileSaveAll();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPrintColorSet();
	virtual HMENU GetWindowMenuPopup(HMENU hMenuBar);
};


