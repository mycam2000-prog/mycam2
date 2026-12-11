#pragma once


// CJoaGameDlg 대화 상자입니다.
#include "resource.h"
#include "joa_Grid.h"
#include "joalist.h"

class CJoaList;
class CJoaGameDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CJoaGameDlg)

public:
	CJoaGameDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CJoaGameDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_GOA_GAME };

protected:
	CPtrArray m_pArrName;
	COleDateTime m_Date;
	CDateTimeCtrl m_CtDate;
	CJoa_Grid_Game m_grid;
	CJoaList * m_pList;
	CComboBox m_Com_GameMode,m_Com_NoTeam,m_Com_NoPlayer,m_Com_Method;
	CComboBox m_ComPlayer[10];
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	int m_nMethod,m_nPlayer,col_extend;
	NAME_TT_GAME_GROUP * m_pGroup;
	DECLARE_MESSAGE_MAP()
public:
	void ResetGrid(int noTeam,int row,NAME_TT_GAME_GROUP * pGroup);
	void SetList(CJoaList * pList){m_pList = pList;}
	void DrawGrid();
	virtual BOOL OnInitDialog();
	afx_msg void OnDatetimechangeJoaDatetimepicker(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnClickedGameRegist();
	afx_msg void OnClickedGameComput();
	afx_msg void OnSelchangeComNoTeam3();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeComNoTeam();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnClickedGameSave();
};
