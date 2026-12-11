#include "StdAfx.h"
#include "joa_Grid.h"
#include <vector>
CJoa_Grid_Name::CJoa_Grid_Name(void)
{
}
BEGIN_MESSAGE_MAP(CJoa_Grid_Name, CGridCtrl)
	ON_WM_DESTROY()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

CJoa_Grid_Name::~CJoa_Grid_Name(void)
{
}

void CJoa_Grid_Name::SetCell(int nRow, int nCol, CString value)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(value);
	SetItem(&item);

//	SetItemText(nRow,nCol,str);
}

void CJoa_Grid_Name::OnEndEditCell(int nRow, int nCol, CString str)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

	item.strText.Format(str);
	SetItem(&item);
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
//	AutoSize();
}

void CJoa_Grid_Name::OnRButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	if((nFlags & MK_CONTROL) > 0)
	{
		if((cell.col == -1) && (cell.row > 0))
		{
			int i= (cell.row / 2)-1;
//			::SendMessage(m_hwnd,WM_USER_REPLEACE,COMPANY_DELETE,(LPARAM)&i);
		}
	}
	else
	{
		if((cell.col == -1) && (cell.row > 0))
		{
//			COMPANYHEADER * pCpy;
			int i= (cell.row / 2)-1;
//			pCpy = m_pList->GetCompanyData(i);
//			::SendMessage(m_hwnd,WM_USER_REPLEACE,COMPANY_ADD,(LPARAM)pCpy);
		}
	}
}

void CJoa_Grid_Name::OnDestroy()
{
	CGridCtrl::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

///////////////////////////////////////////////////////////////
//////CJoa_Grid_Game
///////////////////////////////////////////////////////////////
CJoa_Grid_Game::CJoa_Grid_Game(void)
{
	m_bRepleace = TRUE;
	memset(m_league,0,sizeof(m_league));
	m_noTeam = 0;
	col_extend = 5;
	m_WinScore = 3;
}
BEGIN_MESSAGE_MAP(CJoa_Grid_Game, CGridCtrl)
	ON_WM_DESTROY()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()



CJoa_Grid_Game::~CJoa_Grid_Game(void)
{
}

void CJoa_Grid_Game::OnRButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	if((nFlags & MK_CONTROL) > 0)
	{
		if((cell.col == -1) && (cell.row > 0))
		{
			if(MessageBox(_T("Are yor sure?"),_T("Delete"),MB_YESNO) == IDYES)
				::SendMessage(m_hwnd,WM_USER_REPLEACE,1,(LPARAM)cell.row-1);
		}
	}
}
void CJoa_Grid_Game::SetCell(int nRow, int nCol, CString value)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(value);
	SetItem(&item);

//	SetItemText(nRow,nCol,str);
}

void CJoa_Grid_Game::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.strText.Format(str);
	SetItem(&item);
	m_league[m_noTeam].league[nRow-1][nCol-1] = _ttoi(item.strText);
	if(m_bRepleace)
		SetFocusCell(nCol,nRow);
	else
	{
		int nMaxrow = GetRowCount();
		if((nRow+1) != nMaxrow)
			SetFocusCell(nCol,nRow+1);
		else
		{
			int nMaxcol = GetColumnCount();
			if(nMaxrow != (nMaxcol + 1))
				SetFocusCell(nCol+1,nCol+2);
		}
	}
	m_bRepleace ^= 1;
	//	AutoSize();
}

void CJoa_Grid_Game::SaveLeague_Data(int noTeam,int row,NAME_TT_GAME_GROUP * pGroup)
{
	if(row < 0)
		row = pGroup->Player_List_ID[m_noTeam][MAX_PLAYER-1];
	else
		pGroup->Player_List_ID[m_noTeam][MAX_PLAYER-1] = row;
	for(int i=0; i < row; i++)
	{
		for(int c=0; c < row; c++)
		{
			m_league[m_noTeam].league[i][c] = _ttoi(GetItemText(i+1,c+1));
		}
	}
	m_noTeam = noTeam;
}

void CJoa_Grid_Game::ResetGrid(int noTeam,int row,NAME_TT_GAME_GROUP * pGroup)
{
	DeleteAllItems();
	SetSingleRowSelection(FALSE);
	m_noTeam = noTeam;
	if(row < 0)
		row = pGroup->Player_List_ID[noTeam][MAX_PLAYER-1];
	else
		pGroup->Player_List_ID[noTeam][MAX_PLAYER-1] = row;

	int col = row+col_extend;
	try {
		SetRowCount(row+1);
		SetColumnCount(col+1);
		SetFixedRowCount(1);
		SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return ;
	}

	CString str;
	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	NAME_TT * pData;
	int id;
	for(int i = 0; i < row; i++)
	{
		item.row = 0;
		item.col = i+1;
		id = pGroup->Player_List_ID[noTeam][i];
		pData = m_pList->GetID(id);
		item.strText = pData->name;
		SetItem(&item);

		item.row = i+1;
		item.col = 0;
		SetItem(&item);
		SetColumnWidth(i+1,60);
	}
	CString title[] = {_T(" 승/패 "),_T(" 승/패 "),_T("승률"),_T("득실"),_T("순위")}; 
	int j=0;
	for(int i = row; i < col; i++)
	{
		item.row = 0;
		item.col = i+1;
		item.strText = title[j];
		SetItem(&item);
		SetColumnWidth(i+1,40);
		j++;
	}

	COLORREF clr;
	clr = RGB(255,235,245);
	for(int i=0; i < row; i++)
	{
		SetItemBkColour(i+1, i+1, clr);
	}

	for(int i=0; i < row; i++)
	{
		for(int c=0; c < row; c++)
		{
			item.row = i+1;
			item.col = c+1;
			if(i != c)
			{
				item.strText.Format(_T("%d"),m_league[m_noTeam].league[i][c]);
				SetItem(&item);
			}
		}
	}
//	m_grid.AutoSizeColumns();
}

void CJoa_Grid_Game::LoadPersonalData(CPtrList * pGame,NAME_TT_GAME_GROUP * pLeague)
{
	NAME_TT_GAME * pResult;
	POSITION pos;
	pos = pGame->GetHeadPosition();
	int nRow,win;
	while (pos != NULL)
	{
		pResult = (NAME_TT_GAME*)pGame->GetNext(pos);
		if(pResult->Game_No == pLeague->Game_No)
		{
			int no = pLeague->no_Team;
			for(int i=0; i < no; i++)
			{
				nRow = pLeague->Player_List_ID[i][MAX_PLAYER-1];
				for(int row = 0; row < nRow; row++)
				{
					int shift = 0;
					for(int col = 0; col < nRow-1; col++)
					{
						if(col == row)
						{
							shift = 1;;
						}
						win = pResult->Score & 0xf;
						m_league[i].league[row][col+shift] = win;
						if(pos == NULL) 
							return;
						pResult = (NAME_TT_GAME*)pGame->GetNext(pos);
					}
				}
			}
		}
	}
}

void CJoa_Grid_Game::SavePersonalData(CPtrList * pGame,NAME_TT_GAME_GROUP * pLeague)
{
	NAME_TT_GAME * pResult;
	POSITION pos,posDel;
	if(pGame != NULL)
	{
		pos = pGame->GetHeadPosition();
		while (pos != NULL)
		{
			posDel = pos;
			pResult = (NAME_TT_GAME*)pGame->GetNext(pos);
			if(pLeague->Game_No == pResult->Game_No)
			{
				delete pResult;
				pGame->RemoveAt(posDel);
			}
		}
	}
	int nRow,win,lose;
	int no = pLeague->no_Team;
	for(int i=0; i < no; i++)
	{
		nRow = pLeague->Player_List_ID[i][MAX_PLAYER-1];
		for(int row = 0; row < nRow; row++)
		{
			for(int col = 0; col < nRow; col++)
			{
				if(col != row)
				{
					pResult = new NAME_TT_GAME;
					memset(pResult,0,sizeof(NAME_TT_GAME));
					pResult->Game_No = pLeague->Game_No;
					pResult->no_Team = i;

					pResult->My_ID = pLeague->Player_List_ID[i][row];
					pResult->Partner_ID = pLeague->Player_List_ID[i][col];
					win = m_league[i].league[row][col];
					lose = m_league[i].league[col][row];
					pResult->Score = (lose << 4) | win;
					pGame->AddTail(pResult);
				}
			}
		}
	}
}

void CJoa_Grid_Game::GameComput()
{
	int nMaxcol = GetColumnCount();
	int nMaxrow = GetRowCount();
	int win ,lose,winset,loseset,score;
//	double rank[MAX_PLAYER]={999};
	CString str1;
	for(int i=0; i < (nMaxcol - col_extend -1); i++)
	{
		win = lose = winset = loseset = 0;
		for(int col=0; col < (nMaxcol - col_extend - 1); col++)
		{ //승줄
			score = m_league[m_noTeam].league[i][col];
			if(score == m_WinScore)
				win++;
			winset += score;
		}	

		for(int row=0; row < (nMaxcol - col_extend-1); row++)
		{//패줄
			score = m_league[m_noTeam].league[row][i];
			if(score == m_WinScore)
				lose++;
			loseset += score;
		}	
		double rate;

		GV_ITEM item;
		item.mask = GVIF_TEXT | GVIF_FORMAT;
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		item.row = i+1;
		item.col = nMaxcol - col_extend;
		item.strText.Format(_T("%d/%d"),win,lose);
		SetItem(&item);
		RedrawCell(item.row,item.col);

		item.col = nMaxcol - col_extend  + 1;
		item.strText.Format(_T("%d/%d"),winset,loseset);
		SetItem(&item);
		RedrawCell(item.row,item.col);

		if(win == 0)
			rate = 0;
		else if(lose == 0)
			rate = win;
		else
			rate = (double)win/(double)lose;
//		rank[i] = rate;

		item.row = i+1;
		item.col = nMaxcol - col_extend  + 2;
		item.strText.Format(_T("%0.3f"),rate);
		SetItem(&item);
		RedrawCell(item.row,item.col);

		if(winset == 0)
			rate = 0;
		else if(loseset == 0)
			rate = winset;
		else
			rate = (double)winset/(double)loseset;
		item.row = i+1;
		item.col = nMaxcol - col_extend  + 3;
		item.strText.Format(_T("%0.3f"),rate);
		SetItem(&item);
		RedrawCell(item.row,item.col);
	}
	AutoSizeColumns();
}



void CJoa_Grid_Game::OnDestroy()
{
	CGridCtrl::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

BOOL CJoa_Grid_Game::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	return CGridCtrl::PreTranslateMessage(pMsg);
}
