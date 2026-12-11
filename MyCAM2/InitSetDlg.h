#pragma once

#include "IniWireSetDlg.h"
#include "IniDrawSetDlg.h"
#include "IniWirepost.h"
#include "hotkeydlg.h"
#include <map>
//#include <vector>

// CInitSetDlg 대화 상자입니다.
class m_pWInfor;
class CInitSetDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CInitSetDlg)

public:
	CInitSetDlg(CWireSetInfor * pWInfor,double * pArr,TCHAR ** pChar,CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CInitSetDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_INITSET };

protected:
	CIniWireSetDlg m_dlgWire;
	CIniDrawSetDlg m_dlgDraw;
	CIniWirePost m_dlgPost;
	CHotkeyDlg m_dlgHotkey;

//	map<CString,int> m_mapCommand;
	CWireSetInfor * m_pWInfor;
	double * m_pIniArr;
	TCHAR ** m_pIni_chArr;
	CTabCtrl m_wndTab;
protected:
	void OnUpdateDialog(BOOL bSave);
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSelchangeIniTab(NMHDR *pNMHDR, LRESULT *pResult);
//	afx_msg void OnSelchangingIniTab(NMHDR *pNMHDR, LRESULT *pResult);
	CGridCtrl * GetHotkeyGridCtrl(){return &m_dlgHotkey.m_grid;}
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	UINT GetRegularSnapNo(){return m_dlgDraw.m_nSnap;}
	BOOL m_bSave;
};
