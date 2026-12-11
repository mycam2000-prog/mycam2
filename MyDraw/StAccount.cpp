// StAccount.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "StAccount.h"
#include "afxdialogex.h"

#include "global_draw.h"

 #include "XLEzAutomation.h"

// CStAccount 대화 상자입니다.

IMPLEMENT_DYNAMIC(CStAccount, CDialogEx)

CStAccount::CStAccount(CWnd* pParent /*=NULL*/)
	: CDialogEx(CStAccount::IDD, pParent)
{
	m_grid.RegisterWindowClass(g_hInstance);
	m_grid_unit.RegisterWindowClass(g_hInstance);
	m_noTax = _T("");
	m_pElement = NULL;
	m_hg = 0;
	m_dlngShort = 0.0f;
	//  m_Date = COleDateTime::GetCurrentTime();
}

CStAccount::~CStAccount()
{
}

void CStAccount::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_GridControl(pDX, IDC_GRID_ACT, m_grid);
	DDX_GridControl(pDX, IDC_GRID_UNIT, m_grid_unit);
	DDX_Control(pDX, IDC_CPY_LIST, m_NameList);
	DDX_Text(pDX, IDC_CPY_NOTAX, m_noTax);
	DDX_Text(pDX, IDC_CPY_HEIGHT, m_hg);
	DDX_Text(pDX, IDC_LNG_SHORT, m_dlngShort);
	DDX_Control(pDX, IDC_DATETIMEPICKER1, m_CtDate);
	DDX_Control(pDX, IDC_CUT_ITEMLIST, m_szItemList);
}


BEGIN_MESSAGE_MAP(CStAccount, CDialogEx)
	ON_WM_DESTROY()
	ON_CBN_SELCHANGE(IDC_CPY_LIST, &CStAccount::OnSelchangeCpyList)
	ON_MESSAGE(WM_USER_STACOUNT, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnAddCompany)
	ON_MESSAGE(WM_USER_REPLEACE, (LRESULT (CWnd::* )(WPARAM,LPARAM))OnRepelaceItem)
	ON_BN_CLICKED(IDC_LOAD_CL, &CStAccount::OnClickedLoadCl)
	ON_BN_CLICKED(IDC_RECALCU, &CStAccount::OnClickedRecalcu)
	ON_BN_CLICKED(IDC_SENDDATA, &CStAccount::OnClickedSenddata)
	ON_WM_MOVE()
	ON_WM_SIZE()
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_DATETIMEPICKER1, &CStAccount::OnDatetimechangeDatetimepicker1)
	ON_BN_CLICKED(IDC_GRID_PRINT, &CStAccount::OnClickedGridPrint)
	ON_CBN_SELCHANGE(IDC_CUT_ITEMLIST, &CStAccount::OnSelchangeCutItemlist)
	ON_BN_CLICKED(IDC_EXCEL_SEND, &CStAccount::OnClickedExcelSend)
END_MESSAGE_MAP()


// CStAccount 메시지 처리기입니다.


BOOL CStAccount::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_nItem= m_nID_Cpy = 0;
	m_CtDate.GetTime(m_Date);
	CRect rect;
	GetClientRect(&rect);

	m_nMaxRow = m_pList->m_arrBusiness.GetSize();
	DrawUnitBase();
	COMPANYHEADER *  pCpy;
	pCpy = m_pList->GetCompanyData(m_nID_Cpy);
	DrawUnitList(pCpy);

	m_szItemList.SetCurSel(m_nItem);
	m_grid.SetListData(m_pList);
	HWND hwnd = GetSafeHwnd();
	m_grid.SetHandle(hwnd);

	CString str;
	m_NameList.ResetContent();
	int cnt = m_pList->m_arrAdd.GetSize();
	for(int i =0; i < cnt; i++)
	{
		str=m_pList->GetNameCompany(i);
		m_NameList.AddString(str);
	}
	m_NameList.SetCurSel(m_nID_Cpy);
	if(m_pList->GetSizeCompany() > 0)
		SetBaseInfo(m_pList->GetCompanyData(m_nID_Cpy));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CStAccount::DrawUnitList(COMPANYHEADER * pCpy)
{

	m_grid.SetEditable(TRUE);   
	m_grid.SetListMode(FALSE);  // selected line
	m_grid.EnableDragAndDrop(FALSE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid.SetFont(&font);

	BUSINESS_TABLE * pdata;

	pdata = m_pList->GetBusinessSize(&pCpy->notax);
	m_nMaxRow = m_pList->GetRegidtSize(pdata,m_Date.GetMonth());

	const int maxcol = 10;
	m_grid.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid.SetSingleRowSelection(FALSE);
	try {
		m_grid.SetRowCount(m_nMaxRow+2);
		m_grid.SetColumnCount(maxcol);
		m_grid.SetFixedRowCount(1);
		m_grid.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}
  CString strarr;
	strarr.LoadString(IDS_MESSAGE_1001);
	CString stri;
	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

//	const char *headers[MAX_ROW_GRID-1] = strarr;
	int sz[maxcol] = {40,30,30,200,50,50,60,120,115,100};
	int i,j;
	for(i = 0; i < maxcol-1; i++)
	{
		item.row = 0;
		item.col = i+1;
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
		m_grid.SetColumnWidth(i,sz[i]);
	}
//	m_grid.Refresh();

	int size = m_pList->m_arrBusiness.GetSize();
	int no=0;
	double tm = 0.f;
	while(pdata)
	{
		if(m_Date.GetMonth() != pdata->Month)
		{
			pdata = pdata->pNext;
			continue;
		}
		item.row = ++no;
		item.col = 0;
		item.strText.Format(_T("%d"), no);
		m_grid.SetItem(&item);


		item.col = 1;
		item.strText.Format(_T("%d"), pdata->Month);
		m_grid.SetItem(&item);

		item.col = 2;
		item.strText.Format(_T("%d"), pdata->Day);
		m_grid.SetItem(&item);

		item.col = 3;
		item.strText = pdata->item;
		m_grid.SetItem(&item);

		item.col = 7;
		stri.Format(_T("%0.1f"), pdata->mny_total);
		tm += pdata->mny_total;
		stri = ChangeNumber2Money(stri);
		item.strText = stri;
		m_grid.SetItem(&item);

		item.col = 8;
		stri.Format(_T("%0.1f"), (pdata->mny_total/10.));
		stri = ChangeNumber2Money(stri);
		item.strText = stri;
		m_grid.SetItem(&item);

		pdata = pdata->pNext;
	}

	item.row = ++no;

// 합계 빈공간 청소
	item.col = 1;
	item.strText = _T("");
	m_grid.SetItem(&item);
	item.col = 2;
	m_grid.SetItem(&item);
	item.col = 4;
	m_grid.SetItem(&item);
	item.col = 5;
	m_grid.SetItem(&item);
	item.col = 6;
	m_grid.SetItem(&item);
//
	item.col = 3;
	item.strText = _T("Total amount");
	m_grid.SetItem(&item);

	item.col = 7;
	stri.Format(_T("%0.1f"), tm);
	stri = ChangeNumber2Money(stri);
	item.strText = stri;
	m_grid.SetItem(&item);

	item.col = 8;
	stri.Format(_T("%0.1f"), (tm/10.));
	stri = ChangeNumber2Money(stri);
	item.strText = stri;
	m_grid.SetItem(&item);

	COLORREF clr;
	clr = RGB(245,235,245);
	for(i=0; i < m_nMaxRow; i++)
	{
		if((i & 1) == 1)
		{
			for(int col = 1; col < maxcol; col++)
				m_grid.SetItemBkColour(i+1, col, clr);
		}
	}

	clr = RGB(235,245,235);
	for(int col = 1; col < maxcol; col++)
		m_grid.SetItemBkColour(m_nMaxRow+1, col, clr);

//	m_grid.AutoSize();
//	m_grid.Invalidate();
	m_grid.Refresh();
	return TRUE;
}

BOOL CStAccount::DrawUnitBase()
{
	int no_row =NO_MAX_RATE+2;
	m_grid_unit.SetEditable(TRUE);   
	m_grid_unit.SetListMode(FALSE);  // selected line
	m_grid_unit.EnableDragAndDrop(FALSE);
	CString strFontName = _T("MS Sans Serif");
  CFont font;
	font.CreateFont(18, 0,0,0, FW_NORMAL, 0,0,0, DEFAULT_CHARSET,
                             OUT_CHARACTER_PRECIS, CLIP_CHARACTER_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, strFontName);
	m_grid_unit.SetFont(&font);

	m_grid_unit.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_grid_unit.SetSingleRowSelection(FALSE);
	try {
		m_grid_unit.SetRowCount(4);
		m_grid_unit.SetColumnCount(no_row);
		m_grid_unit.SetFixedRowCount(1);
		m_grid_unit.SetFixedColumnCount(1);
	}
	catch (CMemoryException* e)
	{
		e->ReportError();
		e->Delete();
		return FALSE;
	}

	CString str;

	GV_ITEM item;
	item.row = 0;
	item.col = 0;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;

//	const char *headers[MAX_ROW_GRID-1] = strarr;
	int i;
	for(i = 0; i < 11; i++)
	{
		item.row = 0;
		item.col = i+1;
		item.strText.Format(_T("%d"), i+1);
		m_grid_unit.SetItem(&item);
		m_grid_unit.SetColumnWidth(i,38);
	}
	i=11;
	item.col = i;
	item.strText.Format(_T("Tap"));
	m_grid_unit.SetItem(&item);
	m_grid_unit.SetColumnWidth(item.col,40);

	item.col += 1;
	item.strText.Format(_T("Idle"));
	m_grid_unit.SetItem(&item);
	m_grid_unit.SetColumnWidth(item.col,50);

	item.col += 1;
	item.strText.Format(_T("No_S"));
	m_grid_unit.SetItem(&item);
	m_grid_unit.SetColumnWidth(item.col,50);

	item.col += 1;
	item.strText.Format(_T("Super"));
	m_grid_unit.SetItem(&item);
	m_grid_unit.SetColumnWidth(item.col,50);

	item.col += 1;
	item.strText.Format(_T("Set"));
	m_grid_unit.SetItem(&item);
	m_grid_unit.SetColumnWidth(item.col,55);

	item.col += 1;
	item.strText.Format(_T("etc"));
	m_grid_unit.SetItem(&item);
	m_grid_unit.SetColumnWidth(item.col,55);

	item.col += 1;
	item.strText.Format(_T("Total"));
	m_grid_unit.SetItem(&item);
	m_grid_unit.SetColumnWidth(item.col,55);


	item.row = 1;
	item.col = 0;
	item.strText.Format(_T("단가"));
	m_grid_unit.SetItem(&item);

	item.row += 1;
	item.strText.Format(_T("길이"));
	m_grid_unit.SetItem(&item);

	item.row += 1;
	item.strText.Format(_T("금액"));
	m_grid_unit.SetItem(&item);

	COLORREF clr;
	clr = RGB(245,235,245);
	for(i=0; i < NO_MAX_RATE; i++)
		m_grid_unit.SetItemBkColour(2, i+1, clr);

	m_grid_unit.SetItemBkColour(3,NO_MAX_RATE+1, clr);
	return TRUE;
}

void CStAccount::OnRepelaceItem(WPARAM wParam, LPARAM lParam) 
{
	int mode = (int)wParam;
	switch(mode)
	{
		case 0:  // change
		{
			GV_ITEM * pitem;
			pitem = (GV_ITEM *)lParam;
			int nCol = pitem->col;
			BUSINESS_TABLE * pData;
			COMPANYHEADER * pCpy;
			pCpy = m_pList->GetCompanyData(m_nID_Cpy);
			pData = m_pList->GetAtBusiness(&pCpy->notax,pitem->row-1,m_Date.GetMonth());
			switch(nCol)
			{
				case 1:
				{
					CString str = pitem->strText;
					pData->Month = (UINT)_tstoi(str);
					DrawUnitList(pCpy);
				}break;
				case 2:
				{
					CString str = pitem->strText;
					pData->Day = (UINT)_tstoi(str);
				}break;
				case 3:
				{
					int len = pitem->strText.GetLength() + 1;
					CString str = pitem->strText;
					_tcscpy_s(pData->item, len, str);
				}break;
			}
		}break;
		case 1: // delete
		{
			int no = (int)lParam;
			COMPANYHEADER * pCpy;
			pCpy = m_pList->GetCompanyData(m_nID_Cpy);
			if((m_grid.GetRowCount()-2) == no)
				return;
			m_pList->RemoveAtBuss(&pCpy->notax,no);
			DrawUnitList(pCpy);
		}break;
	}
}

void CStAccount::OnAddCompany(WPARAM wParam, LPARAM lParam) 
{
	int mode = wParam;
	switch(mode)
	{
		case COMPANY_ADD:
		{
			PCOMPANYHEADER pdata;
			pdata = (PCOMPANYHEADER)lParam;
			m_pList->Add(pdata);

			CString str;
			str=pdata->name_cpm;
			m_NameList.AddString(str);
			m_NameList.SetCurSel(0);

			BUSINESS_TABLE  * pbuss;
			pbuss = new BUSINESS_TABLE;
			memset(pbuss,0,sizeof(BUSINESS_TABLE));
			memcpy(&pbuss->notax,&pdata->notax,sizeof(NO_TAX));
			m_pList->m_arrBusiness.Add(pbuss);
		}break;
		case COMPANY_DELETE:
		{
			int index;
//			index = m_NameList.GetCount();
			int * no = (int*)lParam;
			index = m_NameList.DeleteString(*no);
			m_NameList.SetCurSel(0);
		}break;
	}
}
void CStAccount::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

void CStAccount::SetList(CCompanyList * pList,CDrawLinkArray * pEle)
{
	m_pList = pList;
	m_pElement = pEle;
}
void CStAccount::SetBaseInfo(COMPANYHEADER  * data)
{
	GV_ITEM item;
	item.row = 1;
	item.col = 1;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	for(int i =0 ; i< NO_MAX_RATE; i++)
	{
		item.col = i+1;
		item.strText.Format(_T("%0.1f"), data->unit.addRate[i]);
		m_grid_unit.SetItem(&item);
	}
	m_noTax.Format(_T("%d-%d-%d"),data->notax.noTax,data->notax.noTax_2,data->notax.noTax_5);

	m_dlngShort = data->unit.lngsmall;

	m_grid_unit.Refresh();
	UpdateData(FALSE);
}

void CStAccount::OnSelchangeCpyList()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();

	m_nID_Cpy = m_NameList.GetCurSel();
	COMPANYHEADER  * data;
	data = m_pList->GetCompanyData(m_nID_Cpy);
	DrawUnitBase();
	SetBaseInfo(data);
	COMPANYHEADER *  pCpy;
	pCpy = m_pList->GetCompanyData(m_nID_Cpy);
	DrawUnitList(pCpy);
	OnClickedLoadCl();
}

void CStAccount::SetLoadData(HEADER_UNIT & data,bool bunit)
{
	CString str;
	memset(&data,0,sizeof(HEADER_UNIT));
	int row;
	if(bunit == true) row = 1; else row = 2;
	for(int i=0 ; i< NO_MAX_RATE; i++)
	{
		str = m_grid_unit.GetItemText(row,i+1);
		data.addRate[i] = _tstof(str);
	}
}

void CStAccount::DrawLength(HEADER_UNIT arrlng)
{
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	for(int i=0 ; i< NO_MAX_RATE; i++)
	{
		item.row = 2;
		item.col = i+1;
		if(arrlng.addRate[i] > 0)
		{
			item.strText.Format(_T("%0.1f"), arrlng.addRate[i]);
			m_grid_unit.SetItem(&item);
		}
	}
}

void CStAccount::Apply()
{
	HEADER_UNIT  cost,data,arrlng;
	GV_ITEM item;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	double arrunti[NO_MAX_RATE];

	memset(&arrunti,0,sizeof(arrunti));
	memset(&cost,0,sizeof(HEADER_UNIT));
	memset(&arrlng,0,sizeof(HEADER_UNIT));
	memset(&data,0,sizeof(HEADER_UNIT));

	SetLoadData(data,true); // load unit d data
	SetLoadData(arrlng,false); // load length data


	arrunti[0] = data.addRate[0] * m_hg;
	arrunti[10] = data.addRate[0] * m_hg * data.addRate[10] / 100.;
	arrunti[11] = data.addRate[11];
	arrunti[12] = data.addRate[12];
	arrunti[13] = data.addRate[13] * m_hg;;
	arrunti[14] = data.addRate[14];
	arrunti[15] = data.addRate[15];
	double valadd=0;
	for(int j=1; j < 10; j++)
	{
		valadd += data.addRate[j] / 100.f * arrunti[0];
		arrunti[j] = valadd;
	}

	int i;
	CString str;
	for(i=0 ; i< 14; i++)
	{
		item.row = 3;
		item.col = i+1;
		if(arrlng.addRate[i])
		{
			cost.addRate[i] = arrunti[i] * arrlng.addRate[i];
			str.Format(_T("%0.1f"), cost.addRate[i]);
			str = ChangeNumber2Money(str);
			item.strText = str;
			m_grid_unit.SetItem(&item);
		}
	}

	for(i=14 ; i< NO_MAX_RATE; i++)
	{
		item.row = 3;
		item.col = i+1;
		cost.addRate[i] = arrunti[i];
		str.Format(_T("%0.1f"), cost.addRate[i]);
		str = ChangeNumber2Money(str);
		item.strText = str;
		m_grid_unit.SetItem(&item);
	}

	double total=0;
	for(int j =0 ; j< NO_MAX_RATE; j++)
		total += cost.addRate[j];

	item.row = 3;
	item.col = NO_MAX_RATE+1;
	str.Format(_T("%0.1f"), total);
	str = ChangeNumber2Money(str);
	item.strText = str;
	m_grid_unit.SetItem(&item);

//	m_grid_unit.AutoSize();
//	m_grid_unit.Refresh();
}

void CStAccount::OnClickedLoadCl()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	if(m_hg == 0)
	{
		CString str;
		str.LoadString(IDS_MESSAGE_1003);
		AfxMessageBox(str);
		return;
	}
	HEADER_UNIT data,unit;
	memset(&data,0,sizeof(HEADER_UNIT));
	memset(&unit,0,sizeof(HEADER_UNIT));
	SetLoadData(unit,true);
	unit.lngsmall = m_dlngShort;
	m_pElement->CalculateData_Transaction(&unit,&data);
	DrawLength(data);
	Apply();
/*
for(int i=NO_MAX_RATE-1; i == 0; i--)
	{
		if(m_pdata->addRate[i] == 0)
		{
			m_grid_unit.DeleteColumn(i+1);
		}
	}
*/
	//	m_grid_unit.DeleteColumn(2);
	m_grid_unit.AutoSize();
	m_grid_unit.Refresh();
}


void CStAccount::OnClickedRecalcu()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData();
	Apply();
	m_grid_unit.AutoSize();
	m_grid_unit.Refresh();
}


CString CStAccount::ChangeNumber2Money(CString & str)
{
	CString szTemp;
	int cnt = str.GetLength();
	szTemp = str.Left(cnt -2);
	cnt -= 2;
	if(cnt < 4)
		return szTemp;
	for(;;)
	{
		cnt -= 3;
		szTemp.Insert(cnt,',');
		if(cnt <= 3) break;
	}
	return szTemp;
}

void CStAccount::OnClickedSenddata()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	BUSINESS_TABLE data;
	memset(&data,0,sizeof(BUSINESS_TABLE));
	data.Year = m_Date.GetYear();
	data.Month = m_Date.GetMonth();
	data.Day = m_Date.GetDay();
	CString str;
	int len;
	str = m_grid_unit.GetItemText(3,NO_MAX_RATE+1);
	str.Replace(_T(","),NULL);
	data.mny_total = _tstof(str);

	m_szItemList.GetLBText(m_nItem,str);
	len = str.GetLength()+1;
	_tcscpy_s(data.item, len, str);

	COMPANYHEADER * pCpy;
	pCpy = m_pList->GetCompanyData(m_nID_Cpy);
	memcpy(&data.notax,&pCpy->notax,sizeof(NO_TAX));
	m_pList->AddBusiness(&data);
	DrawUnitList(pCpy);
}


void CStAccount::OnDatetimechangeDatetimepicker1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMDATETIMECHANGE pDTChange = reinterpret_cast<LPNMDATETIMECHANGE>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_CtDate.GetTime(m_Date);
	*pResult = 0;
	COMPANYHEADER * pCpy;
	pCpy = m_pList->GetCompanyData(m_nID_Cpy);
	DrawUnitList(pCpy);
}


void CStAccount::OnClickedGridPrint()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
#if !defined(WCE_NO_PRINTING) && !defined(GRIDCONTROL_NO_PRINTING)
	m_grid.Print();
#endif
}


void CStAccount::OnSelchangeCutItemlist()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nItem = m_szItemList.GetCurSel();
}



void CStAccount::OnClickedExcelSend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	wchar_t chThisPath[_MAX_PATH];
	GetCurrentDirectory( _MAX_PATH, chThisPath);
 
	CString strPath,strFile,newFile;
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	strPath = strPath.Left(strPath.ReverseFind('\\')+1);
	strFile = strPath + _T("db\\")+_T("master_sale_a.xls");
	newFile = strPath + _T("db\\")+_T("type_a1.xls");


	// 엑셀파일이 있는 경로 지정
	//CString strThisPath ;
	//strThisPath.Format(_T("%s\\%s.xlsx")
	//                          ,_T("C:\\Work\\Basketball\\Season 1"),m_city);
 
	GetModuleFileName( NULL, chThisPath, _MAX_PATH);
	CXLEzAutomation XL(FALSE); // FALSE: 처리 과정을 화면에 보이지 않는다
 
	XL.OpenExcelFile(strFile);             // 엑셀 파일 열기
 
	COMPANYHEADER * pCpy;
	pCpy = m_pList->GetCompanyData(m_nID_Cpy);
	int xlrow,rowshift,colshift,fixcol;
	rowshift = 20;
	CString str[7];
	fixcol = 14;
//공급받는자자
	colshift = 0;

for(int i=0; i < 2; i++)
{
	str[0].Format(_T("%d-%d-%d"),pCpy->notax.noTax,pCpy->notax.noTax_2,pCpy->notax.noTax_5);
	str[1].Format(_T("%s"),pCpy->name_cpm);
	str[2].Format(_T("%s"),pCpy->address);
	str[3].Format(_T("%s"),pCpy->busiStatus);
	str[4].Format(_T("%s"),pCpy->tel_pst);
	str[5].Format(_T("%s"),pCpy->szevent);
	str[6].Format(_T("%s"),pCpy->name_pst);

	XL.SetCellValue(colshift + fixcol, 4,str[0]); //사업자 번호
	XL.SetCellValue(colshift + fixcol, 5,str[1]); // 회사명
	XL.SetCellValue(colshift + fixcol, 6,str[2]); // 주소
	XL.SetCellValue(colshift + fixcol, 7,str[3]); // 업태
	XL.SetCellValue(colshift + fixcol, 8,str[4]); //  회사 전화번호
	XL.SetCellValue(colshift + fixcol + 4, 7,str[5]); // 종목
	XL.SetCellValue(colshift + fixcol + 4, 5,str[6]);  // 대표자명

	XL.SetCellValue(colshift + fixcol, 4 + rowshift,str[0]); 
	XL.SetCellValue(colshift + fixcol, 5 + rowshift,str[1]); 
	XL.SetCellValue(colshift + fixcol, 6 + rowshift,str[2]); // 주소
	XL.SetCellValue(colshift + fixcol, 7 + rowshift,str[3]); // 업태
	XL.SetCellValue(colshift + fixcol, 8 + rowshift,str[4]); //  회사 전화번호
	XL.SetCellValue(colshift + fixcol + 4, 7 + rowshift,str[5]); // 종목
	XL.SetCellValue(colshift + fixcol + 4, 5 + rowshift,str[6]);  // 대표자명
	colshift = -9;
	pCpy = &m_pList->m_MyCmp;
}
//공급자

	xlrow = 10;
	for(int i =0; i < m_nMaxRow; i++)
	{
		XL.SetCellValue(2, xlrow,m_grid.GetItemText(i+1,2)); 
		XL.SetCellValue(4, xlrow,m_grid.GetItemText(i+1,3)); 
		XL.SetCellValue(15, xlrow,m_grid.GetItemText(i+1,7)); 
		XL.SetCellValue(17, xlrow,m_grid.GetItemText(i+1,8)); 

		XL.SetCellValue(2, xlrow + rowshift,m_grid.GetItemText(i+1,2)); 
		XL.SetCellValue(4, xlrow + rowshift,m_grid.GetItemText(i+1,3)); 
		XL.SetCellValue(15, xlrow + rowshift,m_grid.GetItemText(i+1,7)); 
		XL.SetCellValue(17, xlrow + rowshift,m_grid.GetItemText(i+1,8)); 

		xlrow++;
	}

	XL.SaveFileAs(newFile);                  //  엑셀 파일 저장 
 
	XL.ReleaseExcel();                             // 엑셀 파일 해제
	MessageBox(_T("전송완료"), _T("엑셀"), MB_OK | MB_ICONSTOP);
}
