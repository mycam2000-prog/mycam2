// JoaGameDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "JoaGameDlg.h"
#include "afxdialogex.h"
#include "Global.h"
#include "JoaList.h"


// CJoaGameDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CJoaGameDlg, CDialogEx)

CJoaGameDlg::CJoaGameDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CJoaGameDlg::IDD, pParent)
{
	m_grid.RegisterWindowClass(g_hInstanceEmt);
	m_pGroup = NULL;
	col_extend = 5;
}

CJoaGameDlg::~CJoaGameDlg()
{
	if(m_pGroup == NULL)
		delete m_pGroup;
}

void CJoaGameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_JOA_DATETIMEPICKER, m_CtDate);
	DDX_GridControl(pDX, IDC_GRID_NAME, m_grid);
	DDX_Control(pDX, IDC_JOA_GAMEMODE, m_Com_GameMode);
	DDX_Control(pDX, IDC_COM_NO_TEAM, m_Com_NoTeam);
	DDX_Control(pDX, IDC_COM_NO_TEAM2, m_Com_NoPlayer);
	DDX_Control(pDX, IDC_COM_NO_TEAM3, m_Com_Method);
	DDX_Control(pDX, IDC_COM_PLAY_0, m_ComPlayer[0]);
	DDX_Control(pDX, IDC_COM_PLAY_1, m_ComPlayer[1]);
	DDX_Control(pDX, IDC_COM_PLAY_2, m_ComPlayer[2]);
	DDX_Control(pDX, IDC_COM_PLAY_3, m_ComPlayer[3]);
	DDX_Control(pDX, IDC_COM_PLAY_4, m_ComPlayer[4]);
	DDX_Control(pDX, IDC_COM_PLAY_5, m_ComPlayer[5]);
	DDX_Control(pDX, IDC_COM_PLAY_6, m_ComPlayer[6]);
	DDX_Control(pDX, IDC_COM_PLAY_7, m_ComPlayer[7]);
	DDX_Control(pDX, IDC_COM_PLAY_8, m_ComPlayer[8]);
	DDX_Control(pDX, IDC_COM_PLAY_9, m_ComPlayer[9]);
	
}


BEGIN_MESSAGE_MAP(CJoaGameDlg, CDialogEx)
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_JOA_DATETIMEPICKER, &CJoaGameDlg::OnDatetimechangeJoaDatetimepicker)
	ON_BN_CLICKED(IDC_GAME_APPLY, &CJoaGameDlg::OnClickedGameRegist)
	ON_BN_CLICKED(IDC_GAME_CUMPUT, &CJoaGameDlg::OnClickedGameComput)
	ON_CBN_SELCHANGE(IDC_COM_NO_TEAM3, &CJoaGameDlg::OnSelchangeComNoTeam3)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_COM_NO_TEAM, &CJoaGameDlg::OnSelchangeComNoTeam)
	ON_BN_CLICKED(IDC_GAME_SAVE, &CJoaGameDlg::OnClickedGameSave)
END_MESSAGE_MAP()


// CJoaGameDlg 메시지 처리기입니다.

void CJoaGameDlg::ResetGrid(int noTeam,int row,NAME_TT_GAME_GROUP * pGroup)
{
	m_grid.SaveLeague_Data(noTeam,row,pGroup);
	m_grid.ResetGrid(noTeam,row,pGroup);
}

void CJoaGameDlg::DrawGrid()
{
	int no_row =NO_MAX_RATE+2;
	m_grid.SetEditable(TRUE);   
	m_grid.SetListMode(FALSE);  // selected line
	m_grid.EnableDragAndDrop(FALSE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid.SetFont(&font);

	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	try {
		m_grid.SetRowCount(5+1);
		m_grid.SetColumnCount(7);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return ;
	}
	CString title[] = {_T("ID"),_T("성  명 "),_T("전화번호"),_T("소  속"),_T("  부 수"),_T("성별")}; 
	CString str;

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

	for(int i = 0; i < 6; i++)
	{
		item.row = 0;
		item.col = i+1;
		item.strText = title[i];
		m_grid.SetItem(&item);
		m_grid.SetColumnWidth(i,38);
	}
	m_grid.AutoSizeColumns();
//	const char *headers[MAX_ROW_GRID-1] = strarr;
}


BOOL CJoaGameDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_grid.SetListData(m_pList);
	m_CtDate.GetTime(m_Date);
/*
	NAME_TT* pData;
  POSITION pos = m_pList->m_Name.GetHeadPosition();
	int row = 1;
	int col = 2;
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_pList->m_Name.GetNext(pos);
		for(int i=0; i < 10; i++)
		{
			if(m_pList->IsAttend(pData))
			{
				m_ComPlayer[i].AddString(pData->name);
			}
		}
	}
	m_Com_GameMode.SetCurSel(0);
	m_Com_NoTeam.SetCurSel(0);
	m_Com_Method.SetCurSel(0);

	m_Com_NoPlayer.SetCurSel(4);
	for(int i=0; i < 10; i++)
		m_ComPlayer[i].SetCurSel(0);
*/
	m_Com_GameMode.SetCurSel(0);
	m_Com_NoTeam.SetCurSel(0);
	m_Com_Method.SetCurSel(0);
	m_Com_NoPlayer.SetCurSel(4);
	DrawGrid();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CJoaGameDlg::OnDatetimechangeJoaDatetimepicker(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
	m_CtDate.GetTime(m_Date);
	int year,month,day;
	year= m_Date.GetYear();
	month = m_Date.GetMonth();
	day = m_Date.GetDay();
	if(m_pGroup)
	{
		delete m_pGroup;
		m_pGroup = NULL;
	}
		m_pGroup = m_pList->FindLeague(year,month,day);
		if(m_pGroup)
		{
			m_Com_NoTeam.SetCurSel(0);
			m_grid.LoadPersonalData(&m_pList->m_Game,m_pGroup);
			m_grid.ResetGrid(m_Com_NoTeam.GetCurSel(),-1,m_pGroup);
		}
	*pResult = 0;
}


void CJoaGameDlg::OnClickedGameRegist()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nPlayer = m_Com_NoPlayer.GetCurSel(); 
	m_nPlayer++;
	m_nMethod = m_Com_Method.GetCurSel();
	if(m_nMethod == SEL_DIRECT)
	{
		if(m_pGroup == NULL)
		{
			m_pGroup = new NAME_TT_GAME_GROUP;
			memset(m_pGroup,0,sizeof(NAME_TT_GAME_GROUP)); // 울회사 최기화
			m_pGroup->Year = (unsigned short)m_Date.GetYear();
			m_pGroup->Month = (unsigned short)m_Date.GetMonth();
			m_pGroup->Day = (unsigned short)m_Date.GetDay();
			m_pGroup->Game_No = m_pList->GetLeagueCount() + 1;
		}
		NAME_TT * pData;
		CString temp;
		m_pGroup->no_Team++;
		for(int i=0; i < m_nPlayer; i++)
		{
			m_ComPlayer[i].GetLBText(m_ComPlayer[i].GetCurSel(),temp);
			pData = m_pList->GetID_NAME((LPCTSTR*)temp.GetBuffer());
			m_pList->SetPlaying(pData,TRUE);
			m_pGroup->Player_List_ID[m_Com_NoTeam.GetCurSel()][i] = pData->ID;
		}
	}
	else
	{
		m_pList->FillterPlayer(m_nMethod,&m_pArrName);
		m_pGroup = m_pList->Regist_Group(m_nMethod,m_nPlayer,&m_pArrName);
		m_pGroup->Year = m_Date.GetYear();
		m_pGroup->Month = m_Date.GetMonth();
		m_pGroup->Day = m_Date.GetDay();
		m_pGroup->Game_No = m_pList->GetLeagueCount() + 1;
	}
	ResetGrid(m_Com_NoTeam.GetCurSel(),m_nPlayer,m_pGroup);
	m_pArrName.RemoveAll();
}

void CJoaGameDlg::OnClickedGameComput()
{
	m_grid.GameComput();
}

void CJoaGameDlg::OnSelchangeComNoTeam3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	for(int i=0; i < 10; i++)
		m_ComPlayer[i].ResetContent();
	NAME_TT* pData;
  POSITION pos = m_pList->m_Name.GetHeadPosition();
	int row = 1;
	int col = 2;
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_pList->m_Name.GetNext(pos);
		for(int i=0; i < 10; i++)
		{
			if(m_pList->IsAttend(pData) && (m_pList->IsPlaying(pData) == FALSE))
			{
				m_ComPlayer[i].AddString(pData->name);
			}
		}
	}
	for(int i=0; i < 10; i++)
		m_ComPlayer[i].SetCurSel(0);
}


void CJoaGameDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CJoaGameDlg::OnSelchangeComNoTeam()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	ResetGrid(m_Com_NoTeam.GetCurSel(),-1,m_pGroup);
}

BOOL CJoaGameDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
/*	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN)
		{
			pMsg->wParam = VK_TAB;
		}
	}
	*/
	return CDialogEx::PreTranslateMessage(pMsg);
}


void CJoaGameDlg::OnClickedGameSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_pList->SaveLeague(m_pGroup);
	m_grid.SavePersonalData(&m_pList->m_Game,m_pGroup);
}
