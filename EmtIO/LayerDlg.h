#pragma once

#include "resource.h"
#include "layerGridCtrl.h"
#include "CustomButton.h"
#include "LayerComboBox.h"
#include "drawlinkarray.h"
// CLayerDlg 대화 상자입니다.
class DRAW_EXPORT CLayerDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLayerDlg)

public:
	CLayerDlg(CDrawLinkArray * pArr,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLayerDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LAYER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	CDrawLinkArray * m_pArr;
	HWND m_hParent;
	DECLARE_MESSAGE_MAP()
public:

protected:
	afx_msg void OnClose();
	CLayerGridCtrl m_grid;
//	CCustomButton m_custButton;
	CImageList m_ImageList;
	CLayerComboBox m_combo;
	int m_noLay;


public:
	virtual BOOL OnInitDialog();
	int GetLayer();
	void AddLayerInfo(int nRow, CDrawLinkProperty * pGrp);
	afx_msg void OnDestroy();
	afx_msg void OnCbnSelchangeLayerFilter();
	afx_msg void OnClickedLayerNew();
	afx_msg void OnClickedLayerDel();
	virtual void OnOK();
};
