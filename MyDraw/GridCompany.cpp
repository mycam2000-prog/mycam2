#include "StdAfx.h"
#include "GridCompany.h"

CGridCompany::CGridCompany(void)
{
}
BEGIN_MESSAGE_MAP(CGridCompany, CGridCtrl)
	ON_WM_DESTROY()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

CGridCompany::~CGridCompany(void)
{
}

void CGridCompany::SetCell(int nRow, int nCol, CString value)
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

void CGridCompany::OnEndEditCell(int nRow, int nCol, CString str)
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

void CGridCompany::OnRButtonDown(UINT nFlags, CPoint point) 
{
	CCellID cell = GetCellFromPt(point, FALSE);
	if((nFlags & MK_CONTROL) > 0)
	{
		if((cell.col == -1) && (cell.row > 0))
		{
			int i= (cell.row / 2)-1;
			::SendMessage(m_hwnd,WM_USER_REPLEACE,COMPANY_DELETE,(LPARAM)&i);
		}
	}
	else
	{
		if((cell.col == -1) && (cell.row > 0))
		{
			COMPANYHEADER * pCpy;
			int i= (cell.row / 2)-1;
			pCpy = m_pList->GetCompanyData(i);
			::SendMessage(m_hwnd,WM_USER_REPLEACE,COMPANY_ADD,(LPARAM)pCpy);
		}
	}
}

void CGridCompany::OnDestroy()
{
	CGridCtrl::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

///////////////////////////////////////////////////////////////
//////CGridStAccount
///////////////////////////////////////////////////////////////
CGridStAccount::CGridStAccount(void)
{
}
BEGIN_MESSAGE_MAP(CGridStAccount, CGridCtrl)
	ON_WM_DESTROY()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()



CGridStAccount::~CGridStAccount(void)
{
}

void CGridStAccount::OnRButtonDown(UINT nFlags, CPoint point) 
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
void CGridStAccount::SetCell(int nRow, int nCol, CString value)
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

void CGridStAccount::OnEndEditCell(int nRow, int nCol, CString str,GV_DISPINFO *pgvDispInfo)
{
	GV_ITEM item;
	item.row = nRow;
	item.col = nCol;
	item.mask = GVIF_TEXT | GVIF_FORMAT;
	item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
	switch(nCol)
	{
		case 3:
			break;
		case 6:
		case 7:
		case 8:
			item.nFormat = DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
			break;
		default:
		item.nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
		break;
	}

	item.strText.Format(str);
	SetItem(&item);
	CGridCtrl::OnEndEditCell(nRow, nCol, str,NULL);
	::SendMessage(m_hwnd,WM_USER_REPLEACE,0,(LPARAM)&item);
//	AutoSize();
}


void CGridStAccount::OnDestroy()
{
	CGridCtrl::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}
