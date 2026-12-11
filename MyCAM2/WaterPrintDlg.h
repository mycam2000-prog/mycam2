#pragma once
#include "waterprintgrid.h"
#include "../mydraw/drawlinkarray.h"


// CWaterPrintDlg 대화 상자입니다.
class CDrawLinkArray;
class CWaterPrintDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CWaterPrintDlg)

public:
	CWaterPrintDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWaterPrintDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WATERPRINT_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
	CWaterPrintGrid m_grid;
	CWaterPringArrangeGrid m_gridArrange;
	CDrawLinkArray * m_pLink;
	CDrawLinkProperty * m_pSelProperty;
public:
	CStatic m_Picture;
	CComboBox m_wndComboPrinters;
	CString m_strPrinterName;
	int m_selGrp,m_selArg;
public:
	void SetDrawArray(CDrawLinkArray * pArr){m_pLink = pArr;};
	void DisplayPrinter();
	BOOL GetDefault(CString& strDefault);
	void DrawImageProperty(CDrawLinkProperty * pList);
	afx_msg LRESULT OnCell_ID_ARR(WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnSelchangePrintList();
	afx_msg void OnBnClickedAddArrange();
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	afx_msg void OnClose();
};
