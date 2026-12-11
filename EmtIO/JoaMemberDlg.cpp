// JoaMemberDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "JoaMemberDlg.h"
#include "afxdialogex.h"
#include "Global.h"
#include "Joa_Grid.h"
#include "JoaList.h"

// CJoaMemberDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CJoaMemberDlg, CDialogEx)

CJoaMemberDlg::CJoaMemberDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CJoaMemberDlg::IDD, pParent)
{
	m_sName = "";
	m_sPhone = "";
	m_sClub = "";
	m_noID = m_noLicense = 0;
	m_grid_Name.RegisterWindowClass(g_hInstanceEmt);
	m_grid.RegisterWindowClass(g_hInstanceEmt);
}

CJoaMemberDlg::~CJoaMemberDlg()
{
}

void CJoaMemberDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_JOA_ID, m_noID);
	DDX_Text(pDX, IDC_JOA_NAME, m_sName);
	DDX_Text(pDX, IDC_JOA_PHONE, m_sPhone);
	DDX_Text(pDX, IDC_JOA_LICENSE, m_noLicense);
	DDX_Text(pDX, IDC_JOA_CLUB, m_sClub);
	DDX_GridControl(pDX, IDC_GRID_NAME, m_grid_Name);
	DDX_GridControl(pDX, IDC_GRID_NAME2, m_grid);
}


BEGIN_MESSAGE_MAP(CJoaMemberDlg, CDialogEx)
	ON_BN_CLICKED(IDC_JOA_SAVE, &CJoaMemberDlg::OnClickedSave)
	ON_BN_CLICKED(IDC_JOA_NAME_UPDATE, &CJoaMemberDlg::OnClickedJoaNameUpdate)
	ON_EN_KILLFOCUS(IDC_JOA_NAME, &CJoaMemberDlg::OnKillfocusJoaName)
	ON_EN_SETFOCUS(IDC_JOA_NAME, &CJoaMemberDlg::OnSetfocusJoaName)
END_MESSAGE_MAP()


// CJoaMemberDlg 메시지 처리기입니다.


BOOL CJoaMemberDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	GetDlgItem(IDC_JOA_SAVE)->EnableWindow(FALSE);
	DrawGrid();
	DrawGrid2();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CJoaMemberDlg::DrawGrid2()
{
	m_grid.SetEditable(FALSE);   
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
		m_grid.SetRowCount(13);
		m_grid.SetColumnCount(3);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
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
	item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

	item.row = 0;
	item.col = 1;
	item.strText = _T("성명");
	m_grid.SetItem(&item);
	item.col = 2;
	item.strText = _T("인원");
	m_grid.SetItem(&item);

	m_grid.SetColumnWidth(0,20);
	m_grid.SetColumnWidth(1,240);
	m_grid.SetColumnWidth(2,40);

	m_grid.MergeCells(4,0,5,0);
//	m_grid.MergeCells(4,1,5,1);
	m_grid.MergeCells(4,2,5,2);

	int no,i;
	CPtrArray arr;
	for(i = 0; i < 11; i++)
	{
		item.nFormat |= DT_CENTER;
		item.col = 0;
		item.row = i+1;
		if(i >= 4)
			item.row++;
		if(i < 10)
		{
			item.strText.Format(_T("%d"),i);
			m_grid.SetItem(&item);
		}

		no = m_pList->Find_Grade_Name(i,&arr);
		item.col = 2;
		item.strText.Format(_T("%d"),no);
		m_grid.SetItem(&item);

		item.col = 1;
		item.nFormat ^= DT_CENTER;
		CString strtemp;
		str.Empty();
		int cnt = arr.GetSize();;
		if(cnt > 0)
		{
			NAME_TT* pData;
			pData = (NAME_TT*)arr.GetAt(0);
			item.strText = pData->name;
			for(int j=1; j < cnt; j++)
			{
				pData = (NAME_TT*)arr.GetAt(j);
				if(j < 6)
				{
					item.strText = item.strText + _T(",") + pData->name;
				}
				else if(j == 6)
				{
					m_grid.SetItem(&item);
					item.strText = pData->name;
					item.row++;
				}
				else if(j > 6)
				{
					item.strText = item.strText + _T(",") + pData->name;
				}
			}
			m_grid.SetItem(&item);
			arr.RemoveAll();
			if(cnt == 6)
			{
				item.row++;
				item.strText.Empty();
				m_grid.SetItem(&item);
			}
		}
		else
		{
			item.strText.Empty();
			m_grid.SetItem(&item);
		}
	}

	int male,female;
	male = m_pList->GetNoSex(MALE);
	female = m_pList->GetNoSex(FEMALE);
	item.col = 1;
	item.row = i+1;
	item.nFormat |= DT_CENTER;
	item.strText.Format(_T("남자 = %d  여자 =  %d   총인원"),male,female);
	m_grid.SetItem(&item);

	no = m_pList->m_Name.GetCount();
	item.col = 2;
	item.row = i+1;
	item.strText.Format(_T("%d"),no);
	m_grid.SetItem(&item);

  POSITION pos = m_pList->m_Name.GetHeadPosition();
}

void CJoaMemberDlg::DrawGrid()
{
	int no_row =NO_MAX_RATE+2;
	m_grid_Name.SetEditable(TRUE);   
	m_grid_Name.SetListMode(FALSE);  // selected line
	m_grid_Name.EnableDragAndDrop(FALSE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid_Name.SetFont(&font);

	m_grid_Name.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid_Name.SetSingleRowSelection(FALSE);
	m_size = m_pList->m_Name.GetCount();
	try {
		m_grid_Name.SetRowCount(m_size+1);
		m_grid_Name.SetColumnCount(7);
		m_grid_Name.SetFixedRowCount(1);
		m_grid_Name.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return ;
	}
	CString title[] = {_T("ID"),_T("성  명 "),_T("전화번호"),_T("불참"),_T("  부 수"),_T("성별")}; 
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
		m_grid_Name.SetItem(&item);
		m_grid_Name.SetColumnWidth(i,38);
	}
	NAME_TT* pData;
  POSITION pos = m_pList->m_Name.GetHeadPosition();
	int row = 1;
	int col = 2;
	while (pos != NULL)
	{
		pData = (NAME_TT*)m_pList->m_Name.GetNext(pos);
		item.row = row;
		item.col = 0;
		item.strText.Format(_T("%d"),row);
		m_grid_Name.SetItem(&item);

		item.col = 1;
		item.strText.Format(_T("%d"),pData->ID);
		m_grid_Name.SetItem(&item);

		item.col = 2;
		item.strText = pData->name;
		m_grid_Name.SetItem(&item);

		item.col = 3;
		item.strText = pData->mobile;
		m_grid_Name.SetItem(&item);

		item.col = 4;
		if(m_pList->IsAttend(pData) == FALSE)
		item.strText = _T("불참");
		m_grid_Name.SetItem(&item);

		item.col = 5;
		item.strText.Format(_T("%d"),pData->Grade);
		m_grid_Name.SetItem(&item);

		item.col = 6;
		item.strText = m_pList->GetSexName(pData);
		m_grid_Name.SetItem(&item);
		row++;
	}

	m_grid_Name.AutoSizeColumns();
//	const char *headers[MAX_ROW_GRID-1] = strarr;
}

void CJoaMemberDlg::OnClickedSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	NAME_TT* pData;
	pData = new NAME_TT;
	memset(pData,0,sizeof(NAME_TT));
	memcpy(pData->name,m_sName.GetBuffer(), m_sName.GetLength()*2);
	m_pList->m_Name.AddTail(pData);
	m_size++;
	m_grid_Name.SetRowCount(m_size+1);

	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	item.row = m_size;
	item.col = 2;
	item.strText = pData->name;
	m_grid_Name.SetItem(&item);
	m_grid_Name.UpdateData(FALSE);
	m_grid_Name.RedrawRow(m_size+1);

	m_sName.Empty();
	m_sPhone.Empty();
	m_sClub.Empty();
	m_noLicense = 0;

	GetDlgItem(IDC_JOA_SAVE)->EnableWindow(FALSE);
	GetDlgItem(IDC_JOA_NAME)->SetFocus();
	UpdateData(FALSE);
}


void CJoaMemberDlg::OnClickedJoaNameUpdate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_grid_Name.UpdateData();
	NAME_TT  * data;
	POSITION pos = m_pList->m_Name.GetHeadPosition();
	int row = 1;
	CString str;
	while (pos != NULL)
	{
		data = (NAME_TT*)m_pList->m_Name.GetNext(pos);
		str = m_grid_Name.GetItemText(row,1);
		data->ID = _ttoi(str);
		str = m_grid_Name.GetItemText(row,3);
		memcpy(data->mobile,str.GetBuffer(), str.GetLength()*2);

		str = m_grid_Name.GetItemText(row,4);
		m_pList->SetAttend(data,_ttoi(str));

		str = m_grid_Name.GetItemText(row,5);
		data->Grade = _ttoi(str);

		str = m_grid_Name.GetItemText(row,6);
		if((str == "남") || (str == "1"))
			m_pList->SetSex(data,MALE);
		else
			m_pList->SetSex(data,FEMALE);
		row++;
	}
	DrawGrid2();
}


void CJoaMemberDlg::OnKillfocusJoaName()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetDlgItem(IDC_JOA_SAVE)->EnableWindow(TRUE);
}


void CJoaMemberDlg::OnSetfocusJoaName()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetDlgItem(IDC_JOA_SAVE)->EnableWindow(TRUE);
}


BOOL CJoaMemberDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN)
		{
			pMsg->wParam = VK_TAB;
		}
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}
