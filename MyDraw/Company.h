#pragma once
#include "resource.h"

#include "GridCompany.h"
#include "CompanyList.h"

class DRAW_EXPORT CCompany : public CDialogEx
{
	DECLARE_DYNAMIC(CCompany)

public:
	CCompany(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CCompany();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_COMPANY };
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
protected:
	CCompanyList * m_pList;
	int m_nMaxCol,m_nMaxRow;
	HWND m_hwncount;
public:
	CGridCompany m_grid;
public:
	void SetWindowCompany(HWND wnd){m_hwncount = wnd;}
	void SetData(int row);
	void SaveData();
	void AddData();
	virtual BOOL OnInitDialog();
	void SetList(CCompanyList * pList){m_pList = pList;}
	afx_msg void OnRepelaceItem(WPARAM wParam, LPARAM lParam);
	afx_msg void OnClickedAddCmy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClose();
	afx_msg void OnClickedAddCmy2();
};
