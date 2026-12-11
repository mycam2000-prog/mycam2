#pragma once

#include "resource.h"
#include "Joa_Grid.h"

// CJoaMemberDlg 대화 상자입니다.
class CJoaList;
class CJoaMemberDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CJoaMemberDlg)

public:
	CJoaMemberDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CJoaMemberDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_JOA_MEMBER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	CJoaList * m_pList;
	DECLARE_MESSAGE_MAP()
public:
	CGridCtrl m_grid_Name;
	CGridCtrl m_grid;
	int m_noID,m_noLicense,m_size;
	CString m_sName,m_sPhone,m_sClub;

	virtual BOOL OnInitDialog();
	void DrawGrid();
	void DrawGrid2();
	void SetList(CJoaList * pList){m_pList = pList;}
	afx_msg void OnClickedSave();
	afx_msg void OnClickedJoaNameUpdate();
	afx_msg void OnKillfocusJoaName();
	afx_msg void OnSetfocusJoaName();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
