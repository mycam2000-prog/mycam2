// InforWireSummary.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "InforWireSummaryDlg.h"
#include "afxdialogex.h"

#include "global_draw.h"

// CInforWireSummaryDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CInforWireSummaryDlg, CDialogEx)

CInforWireSummaryDlg::CInforWireSummaryDlg(CDrawLinkArray * pArr,int no,CWnd* pParent /*=NULL*/)
	: CDialogEx(CInforWireSummaryDlg::IDD, pParent),m_pArray(pArr),m_nLayer(no)
{
	m_grid.RegisterWindowClass(g_hInstance);
	m_nType = 0;
}

CInforWireSummaryDlg::~CInforWireSummaryDlg()
{
}

void CInforWireSummaryDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWireSetDlg)
	DDX_GridControl(pDX, IDC_INFOSUM_GRID, m_grid);
	DDX_Text(pDX, IDC_SUMM_HT, m_ht);
	DDX_Text(pDX, IDC_SUMM_HT2, m_sOff);
	DDX_Text(pDX, IDC_SUMM_HT3, m_sEle);
	DDX_Radio(pDX, IDC_SUMM_0, m_nType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CInforWireSummaryDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CInforWireSummaryDlg::OnBnClickedOk)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_SUMM_0, IDC_SUMM_1, OnLoadData)
END_MESSAGE_MAP()


// CInforWireSummaryDlg 메시지 처리기입니다.
void CInforWireSummaryDlg::SetGrid()
{
	m_grid.SetMaxRow(m_nCnt);
	m_grid.SetEditable(TRUE);
	m_grid.SetListMode(FALSE);
	m_grid.EnableDragAndDrop(TRUE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid.SetFont(&font);
//	m_grid.SetTextBkColor(G_arrRGB[15]);
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	try {
		m_grid.SetRowCount(m_nCnt+1);
		m_grid.SetColumnCount(m_grid.m_nCol);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
	}
}

BOOL CInforWireSummaryDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CWinApp *pApp = AfxGetApp();
	m_sOff = pApp->GetProfileString(_T("INITIAL"), _T("STR_OFFSET"),_T("D"));
	m_sEle = pApp->GetProfileString(_T("INITIAL"), _T("STR_ELE"),_T("S"));


	m_pList = m_pArray->GetAtCL(m_nLayer);
	m_pList->SearchCondition(m_listCnd);
//	m_nCnt = m_pList->SetUsedCompensation(0,0);
	m_ht = g_GetHeightText();
	m_nCnt = 0;
	m_nType = 1;
	m_grid.m_nCol = 7;
	SetGrid();
	// fill rows/cols with text
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
  CString strarr;
	strarr.LoadString(IDS_MESSAGE_1083);
	CString stri;

//	const char *headers[MAX_ROW_GRID-1] = strarr;
	int j;
	for(int i = 0; i < m_grid.m_nCol; i++)
	{
		item.col = i;
		item.row = 0;
		j = strarr.Find(_T(","));
		if(j < 0)
		{
			stri = strarr;
			strarr.Empty();
		}
		else
		{
			stri = strarr.Left(j);
			strarr = strarr.Mid(j+1);
		}
//		item.strText.Format(_T("%s"), stri);
		item.strText.Format(_T("%s"), stri);
		m_grid.SetItem(&item);
	}
	ShowGrid_Group();
/*	for(int i = 0; i < m_nCnt-2; i++)
	{
		item.col = 0;
		item.row = i+1;
		item.strText.Format(_T("%d"), i+1);
		m_grid.SetItem(&item);
		for(j=0;j < MAXARRAYHEAD_SUB; j++)
		{
			item.col = j+1;
			item.row = i+1;
			doubleToStr(3,m_pList->m_offValue[i][j],&item.strText);
			m_grid.SetItem(&item);
		}
	}
	item.col = 0;
	item.row = m_nCnt-1;
	item.strText.Format(_T("Add(1)"));
	m_grid.SetItem(&item);
	item.col = 0;
	item.row = m_nCnt;
	item.strText.Format(_T("Add(2)"));
	m_grid.SetItem(&item);
*/
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CInforWireSummaryDlg::ShowGrid_Indi()
{
	m_nCnt = m_listCnd.GetCount();
	m_nCnt += 3;
	SetGrid();
}
void CInforWireSummaryDlg::ShowGrid_Group()
{
//	m_nCnt = m_listCnd.GetCount();
	m_nCnt = 0;
	POSITION pos = m_listCnd.GetHeadPosition();
	double angMin = fabs(g_GetAngleTaperMin());
	while (pos != NULL)
	{
		CWireData* pData = (CWireData*)m_listCnd.GetNext(pos);
		m_nCnt += pData->GetCutNoGrid() + 1;
		if(fabs(pData->GetTaperAngle_Max()) > angMin)
			m_nCnt++;
	}
	m_nCnt += 3;
	SetGrid();
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
//	item.strText.Format(_T("No"));
  CString strarr;
	strarr.LoadString(IDS_MESSAGE_1083);
	CString stri;

//	const char *headers[MAX_ROW_GRID-1] = strarr;
	int j;
	CString  pName;
	for(int i = 0; i < m_grid.m_nCol; i++)
	{
		item.col = i;
		item.row = 0;
		j = strarr.Find(_T(","));
		if(j < 0)
		{
			stri = strarr;
			strarr.Empty();
		}
		else
		{
			stri = strarr.Left(j);
			strarr = strarr.Mid(j+1);
		}
//		item.strText.Format(_T("%s"), stri);
		item.strText.Format(_T("%s"), stri);
		m_grid.SetItem(&item);
	}
	CWireData* pData;
	pos = m_listCnd.GetHeadPosition();
	int row = 0;
	int cnt = 0;
	int noGrp = 0;
	while (pos != NULL)
	{
		pData = (CWireData*)m_listCnd.GetNext(pos);
		pName = pData->GetFileName();
//		item.crFgClr = CadColor[pData->GetColor()];
		item.col = 0;
		item.row = row+1;
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		item.strText.Format(_T("No %d"), noGrp+1);
		m_grid.SetItem(&item);
		item.col = 1;
		item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		item.strText.Format(_T("<%s>%d"), pName,pData->GetColor());
		m_grid.SetItem(&item);
		m_grid.MergeCells(row+1,1,row+1,5);
		int size = pData->GetCutNoGrid();
		for(int i=0; i < size; i++)
		{
			row++;
			item.col = 0;
			item.row = row+1;
			item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
			item.strText.Format(_T("%d"), i+1);
			m_grid.SetItem(&item);
			for(j=0;j < MAXARRAYHEAD_SUB; j++)
			{
				item.col = j+1;
				item.row = row+1;
				g_DoubleToStr(3,m_pList->m_offValue[cnt][j],&item.strText);
				m_grid.SetItem(&item);
			}
			cnt++;
		} // for
		if(fabs(pData->GetTaperAngle_Max()) > angMin)
		{
			row++;
			m_grid.MergeCells(row+1,1,row+1,5);
			CString str = pData->GetLandHeight_Str();
			double ang = pData->GetLandHeight();
			item.nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
			item.col = 1;
			item.row = row+1;
//			g_DoubleToStr(3,ang,&str);
			item.strText.Format(_T("Land Ht. = %s"),str);
			m_grid.SetItem(&item);
		}
		row++;
		noGrp++;
	}
	item.col = 0;
	item.row = m_nCnt-1;
	item.strText.Format(_T("Add(1)"));
	m_grid.SetItem(&item);

	item.col = 0;
	item.row = m_nCnt;
	item.strText.Format(_T("Add(2)"));
	m_grid.SetItem(&item);
	m_grid.MergeCells(m_nCnt-2,1,m_nCnt-2,5);
	m_grid.MergeCells(m_nCnt-1,1,m_nCnt-1,5);
	m_grid.MergeCells(m_nCnt,1,m_nCnt,5);

	HEADER_UNIT data,unit;
	CWinApp *pApp = AfxGetApp();
	CString str;
	BOOL rt = 	pApp->GetProfileInt(_T("PRINT"), _T("DIANO"), 0);
	if(rt == 1)
	{
		str = pApp->GetProfileString(_T("PRINT"), _T("LESSRAD"), _T("0"));
		unit.lngsmall = _ttof(str);
	}

	memset(&data,0,sizeof(HEADER_UNIT));
	memset(&unit,0,sizeof(HEADER_UNIT));
	rt = 	pApp->GetProfileInt(_T("PRINT"), _T("DIANO"), 0);
	if(rt == 1)
	{
		str = pApp->GetProfileString(_T("PRINT"), _T("LESSRAD"), _T("0"));
		unit.lngsmall = _ttof(str);
	}
	m_pArray->CalculateData_Transaction(&unit,&data);


	item.nFormat = DT_LEFT | DT_VCENTER;
	item.col = 1;
	item.row = m_nCnt-2;
	CString szFile;
	item.strText.Format(_T("%0.1fmm 보다 작은형상 = %d"),unit.lngsmall,(int)data.addRate[UNIT_SHORT]);
	m_grid.SetItem(&item);

	item.nFormat = DT_LEFT | DT_VCENTER;
	item.col = 1;
	item.row = m_nCnt-1;
	szFile = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
	szFile = _T("FileName = ") + szFile;
	item.strText.Format(szFile);
	m_grid.SetItem(&item);

	item.col = 1;
	item.row = m_nCnt;
	szFile.Format(_T("Length = %0.2fmm"),data.addRate[UNIT_LNG]/*m_pList->GetLinkLength1st(LNG_CL)*/);
	item.strText.Format(szFile);
	m_grid.SetItem(&item);
	
	m_grid.SetColumnWidth(0,70);
	m_grid.SetColumnWidth(1,70);
	m_grid.SetColumnWidth(2,70);
	m_grid.SetColumnWidth(3,70);
	m_grid.SetColumnWidth(4,70);
	m_grid.SetColumnWidth(5,70);
}
void CInforWireSummaryDlg::OnLoadData(UINT nID)
{
	int nold;
	nold = nID - IDC_SUMM_0;
	if(nold != m_nType)
	{
		m_nType = nold;
		switch(m_nType)
		{
			case 0:
			{
				ShowGrid_Indi();
			}break;
			case 1:
			{
				ShowGrid_Group();
			}break;
		}
		UpdateData(FALSE);
	}
}

void CInforWireSummaryDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	CWinApp *pApp = AfxGetApp();
	pApp->WriteProfileString(_T("INITIAL"), _T("STR_OFFSET"),m_sOff);
	pApp->WriteProfileString(_T("INITIAL"), _T("STR_ELE"),m_sEle);
	g_Arr_Ini[g_ini_HT_TEXT] = m_ht;
	g_SaveTextHeight();
	CString str,szTemp;
	if(m_nType == 0)
	{
		for(int j=1; j <= m_nCnt-2; j++)
		{
			str.Empty();
			str.Format(_T("%s=%s"),m_sOff,m_grid.GetCellText(j,1));
			if(m_grid.m_nClickCol & 2)
			{
				szTemp.Format(_T("  %s"),m_grid.GetCellText(j,2));
				str += szTemp;
			}
			if(m_grid.m_nClickCol & 4)
			{
				szTemp.Format(_T(" %s=%s"),m_sEle,m_grid.GetCellText(j,3));
				str += szTemp;
			}
			if(m_grid.m_nClickCol & 8)
			{
				szTemp.Format(_T(" %s=%s"),"F",m_grid.GetCellText(j,4));
				str += szTemp;
			}
			if(m_grid.m_nClickCol & 0x10)
			{
				szTemp.Format(_T(" %s"),m_grid.GetCellText(j,5));
				str += szTemp;
			}
			m_arrStr.Add(str);
		}
		for(int j=m_nCnt-1; j <= m_nCnt; j++)
		{
			str.Empty();
			for(int i =1; i <= 5; i++)
			{
				if(m_grid.GetCellText(j,i).GetLength() > 0)
				{
					szTemp.Format(_T("%s"),m_grid.GetCellText(j,i));
					str += szTemp;
				}
			}
			if(str.GetLength() > 0)
				m_arrStr.Add(str);
		}
	}
	else
	{
		BOOL bMerge;
		CRect rect;
		int row,col,cnt;
		for(int j=1; j <= m_nCnt-2; j++)
		{
			row = j;col = 1;
			bMerge = m_grid.GetTopLeftMergedCell(row,col,rect);
			if(bMerge == TRUE)
			{
				str.Empty();
				str.Format(_T("%s"),m_grid.GetCellText(j,1));
				m_arrStr.Add(str);
				cnt = 1;
				continue;
			}
			else
			{
				str.Empty();
				str.Format(_T("%s=%s"),m_sOff,m_grid.GetCellText(j,1));
			}

			if(m_grid.m_nClickCol & 2)
			{
				szTemp.Format(_T("(%s)"),m_grid.GetCellText(j,2));
				str += szTemp;
			}
			if(m_grid.m_nClickCol & 4)
			{
				szTemp.Format(_T(" %s=%s"),m_sEle,m_grid.GetCellText(j,3));
				str += szTemp;
			}
			if(m_grid.m_nClickCol & 8)
			{
				szTemp.Format(_T(" %s=%s"),"F",m_grid.GetCellText(j,4));
				str += szTemp;
			}
			if(m_grid.m_nClickCol & 0x10)
			{
				szTemp.Format(_T(" T=%s"),m_grid.GetCellText(j,5));
				str += szTemp;
			}
			cnt++;
			m_arrStr.Add(str);
		}
		for(int j=m_nCnt-1; j <= m_nCnt; j++)
		{
			str.Empty();
			for(int i =1; i <= 5; i++)
			{
				if(m_grid.GetCellText(j,i).GetLength() > 0)
				{
					szTemp.Format(_T("%s"),m_grid.GetCellText(j,i));
					str += szTemp;
				}
			}
			if(str.GetLength() > 0)
				m_arrStr.Add(str);
		}
	}
	CDialogEx::OnOK();
}


