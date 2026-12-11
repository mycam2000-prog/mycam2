#pragma once

#include "resource.h"
#include "joagamedlg.h"
#include "JoaList.h"

// CJoaGameBase 대화 상자입니다.
class CJoaList;
class CJoaGameBase : public CDialogEx
{
	DECLARE_DYNAMIC(CJoaGameBase)

public:
	CJoaGameBase(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CJoaGameBase();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_GOA_GAME_TAB };

protected:
	CWnd * m_pwndShow;
	CJoaList * m_pList;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	CJoaGameDlg m_Dlg_Game;

	DECLARE_MESSAGE_MAP()
public:
	 CTabCtrl m_TabGame;
	void SetList(CJoaList * pList){m_pList = pList;}
	virtual BOOL OnInitDialog();
};
