#pragma once

#include "../GridCtrl_src/GridCtrl.h"
#include "../NewCellTypes/GridCellCombo.h"
#include "JoaList.h"
#define WM_USER_REPLEACE (WM_APP+111)

class CJoa_Grid_Name :	public CGridCtrl
{
public:
	CJoa_Grid_Name(void);
	virtual ~CJoa_Grid_Name(void);
	afx_msg void OnDestroy();

protected:
		HWND m_hwnd;
		CPtrList * m_pList;

public:
	void SetHandle(HWND hwnd){m_hwnd = hwnd;}
	void SetCell(int nRow, int nCol, CString value);
	void SetListData(CPtrList * pList){m_pList = pList;}
	virtual void  OnEndEditCell(int nRow, int nCol, CString str);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

class CJoa_Grid_Game :	public CGridCtrl
{
public:
	CJoa_Grid_Game(void);
	virtual ~CJoa_Grid_Game(void);
protected:
		CJoaList * m_pList;
		HWND m_hwnd;
		BOOL m_bRepleace;
		TT_LEAGUE m_league[10];
		int m_noTeam,col_extend;
		int m_WinScore;
public:
	afx_msg void OnDestroy();
	void SetWinScore(int score){m_WinScore = score;}
	void GameComput();
	void LoadPersonalData(CPtrList * pGame,NAME_TT_GAME_GROUP * pLeague);
	void SaveLeague_Data(int noTeam,int row,NAME_TT_GAME_GROUP * pGroup);
	void ResetGrid(int noTeam,int row,NAME_TT_GAME_GROUP * pGroup);
	void SetCell(int nRow, int nCol, CString value);
	void  OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo);
	void SetListData(CJoaList * pList){m_pList = pList;}
	void SetHandle(HWND hwnd){m_hwnd = hwnd;}
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	void SavePersonalData(CPtrList * pGame,NAME_TT_GAME_GROUP * pLeague);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_MESSAGE_MAP()
};

