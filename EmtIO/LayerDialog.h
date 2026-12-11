#pragma once


// CLayerDialog 대화 상자입니다.
#include "layerGridCtrl.h"
#include "LayerComboBox.h"
#include "..\mydraw\drawlinkarray.h"
#include "resource.h"

class EMTIO_EXPORT CLoadLayerDialog : public CObject
{
public:
	void LoadDlg(CDrawLinkArray * pArr);
};

class CLayerDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CLayerDialog)

public:
	CLayerDialog(CDrawLinkArray * pArr,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLayerDialog();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LAYER };
public:
	CLayerGridCtrl m_Grid;

protected:
	CImageList m_ImageList;
	CLayerComboBox m_combo;
	HICON m_hIcon;
	CDrawLinkArray * m_pArr;

	int m_noLay;
	int		m_nFixCols;
	int		m_nFixRows;
	int		m_nCols;
	int		m_nRows;

	CSize m_OldSize;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
public:

	DECLARE_MESSAGE_MAP()
public:
	void AddLayerInfo(int nRow, CDrawLinkProperty * pGrp);
	void Redraw();

	virtual BOOL OnInitDialog();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	int GetLayer();
	afx_msg void OnCbnSelchangeLayerFilter();
	afx_msg void OnClickedLayerNew();
	afx_msg void OnClickedLayerDel();
	virtual void OnOK();

};
