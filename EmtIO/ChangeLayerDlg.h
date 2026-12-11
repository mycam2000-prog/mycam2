#pragma once
#include "resource.h"


// CChangeLayerDlg 대화 상자입니다.

class CDrawLinkArray;
class CChangeLayerDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CChangeLayerDlg)

public:
	CChangeLayerDlg(CDrawLinkArray * pArr,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CChangeLayerDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_CHANGE_LAYER };

protected:
	CDrawLinkArray * m_pArr;
	CComboBox m_Combo_layer;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	DECLARE_MESSAGE_MAP()
public:
	int m_nLayer;

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
};
