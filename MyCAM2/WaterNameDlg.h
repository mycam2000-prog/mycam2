#pragma once


#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
// CWaterNameDlg 대화 상자입니다.

class CWaterNameDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CWaterNameDlg)

public:
	CWaterNameDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWaterNameDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WATER_NAME };
	CGridCtrl m_grid;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};
